"""Select an IMU threshold rule on the shared SmartFall training recordings."""

import csv
import hashlib
import itertools
import json
from dataclasses import dataclass
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
DATA = HERE.parent / "data"
RAW = DATA / "raw"
PROCESSED = DATA / "processed"
OUTPUT = HERE / "fall_rule.json"
ACCEL = ("ax_g", "ay_g", "az_g")
GYRO = ("gx_dps", "gy_dps", "gz_dps")
ACCEL_THRESHOLDS = [i / 10 for i in range(13, 36)]
GYRO_THRESHOLDS = list(range(40, 301, 20))
PAIR_WINDOWS_MS = [100, 200, 350, 500]
REFRACTORY_MS = 1500
MAX_GAP_MS = 250


@dataclass(frozen=True)
class Rule:
    accel_g: float
    gyro_dps: int
    pair_ms: int


@dataclass
class Recording:
    name: str
    activity: str
    ids: np.ndarray
    times: np.ndarray
    accel: np.ndarray
    gyro: np.ndarray
    segments: np.ndarray
    event: tuple[int, int, int] | None
    accel_xyz: np.ndarray


def read_csv(path):
    with path.open(encoding="utf-8-sig", newline="") as source:
        return list(csv.DictReader(source))


def load_recordings(entries, events):
    recordings = []
    for entry in entries:
        name, activity = entry["recording"], entry["activity"]
        path = RAW / name
        if path.resolve().parent != (RAW / activity).resolve():
            raise ValueError(f"Invalid path or activity: {name}")
        if hashlib.sha256(path.read_bytes()).hexdigest() != entry["raw_sha256"]:
            raise ValueError(f"Raw recording differs from the shared split: {name}")
        rows = read_csv(path)
        ids = np.asarray([int(row["sample"]) for row in rows], dtype=np.int64)
        times = np.asarray([int(row["t_ms"]) for row in rows], dtype=np.int64)
        imu = np.asarray([[float(row[axis]) for axis in ACCEL + GYRO] for row in rows])
        if not len(ids) or not np.isfinite(imu).all() or min(ids[0], times[0]) < 0:
            raise ValueError(f"Invalid samples: {name}")
        if np.any(np.diff(ids) <= 0) or np.any(np.diff(times) <= 0):
            raise ValueError(f"Non-increasing sample IDs or timestamps: {name}")

        event = events.get(name)
        if (activity == "fall") != (event is not None):
            raise ValueError(f"Fall annotation does not match the activity: {name}")
        if event and (not event[0] < event[1] < event[2] or not set(event).issubset(ids)):
            raise ValueError(f"Invalid fall annotation: {name}")

        gaps = (np.diff(ids) != 1) | (np.diff(times) > MAX_GAP_MS)
        segments = np.r_[0, np.cumsum(gaps)]
        recordings.append(Recording(
            name, activity, ids, times, np.linalg.norm(imu[:, :3], axis=1),
            np.linalg.norm(imu[:, 3:], axis=1), segments, event, imu[:, :3],
        ))
    return recordings


def detect(recording, rule):
    """Return causal alert indices. Either sensor condition may happen first."""
    impact = recording.accel >= rule.accel_g
    rotation = recording.gyro >= rule.gyro_dps
    last_impact = last_rotation = None
    last_alert = None
    segment = -1
    alerts = []
    for index in np.flatnonzero(impact | rotation):
        now = int(recording.times[index])
        current_segment = recording.segments[index]
        if current_segment != segment:
            last_impact = last_rotation = None
            segment = current_segment
        if last_alert is not None and now - last_alert < REFRACTORY_MS:
            continue
        if impact[index]:
            last_impact = now
        if rotation[index]:
            last_rotation = now
        if last_impact is None or last_rotation is None:
            continue
        if abs(last_impact - last_rotation) <= rule.pair_ms:
            alerts.append(int(index))
            last_alert = now
            last_impact = last_rotation = None
    return alerts


def evaluate(recordings, rule, details=False):
    falls = detected = normal = false_records = false_alerts = outside_events = 0
    delays, per_recording = [], []
    for recording in recordings:
        alerts = detect(recording, rule)
        if recording.event is None:
            normal += 1
            false_records += bool(alerts)
            false_alerts += len(alerts)
            found = None
            delay = None
        else:
            falls += 1
            onset, impact, end = recording.event
            hits = [i for i in alerts if impact <= recording.ids[i] <= end]
            found = bool(hits)
            detected += found
            outside_events += sum(not onset <= recording.ids[i] <= end for i in alerts)
            delay = None
            if found:
                impact_index = np.searchsorted(recording.ids, impact)
                delay = int(recording.times[hits[0]] - recording.times[impact_index])
                delays.append(delay)

        if details:
            per_recording.append({
                "recording": recording.name,
                "activity": recording.activity,
                "alerts": [
                    {"sample": int(recording.ids[i]), "t_ms": int(recording.times[i])}
                    for i in alerts
                ],
                "fall_detected": found,
                "first_detection_delay_ms": delay,
            })

    result = {
        "recordings": len(recordings),
        "fall_events_detected": detected,
        "fall_events_total": falls,
        "fall_event_recall": detected / falls,
        "normal_recordings_with_false_alert": false_records,
        "normal_recordings_total": normal,
        "false_alerts_on_normal_recordings": false_alerts,
        "alerts_outside_fall_intervals": outside_events,
        "detection_delays_ms": delays,
    }
    if details:
        result["per_recording"] = per_recording
    return result


def selection_key(result, rule):
    recall = result["fall_event_recall"]
    false_rate = result["normal_recordings_with_false_alert"] / result["normal_recordings_total"]
    # Give the event recall and the normal-recording specificity equal weight.
    return (
        recall - false_rate,
        recall,
        -result["false_alerts_on_normal_recordings"],
        -result["alerts_outside_fall_intervals"],
        -sum(result["detection_delays_ms"]),
        -rule.pair_ms,
    )


def choose_rule(train):
    options = (
        Rule(accel, gyro, pair)
        for accel, gyro, pair in itertools.product(
            ACCEL_THRESHOLDS, GYRO_THRESHOLDS, PAIR_WINDOWS_MS,
        )
    )
    return max(options, key=lambda rule: selection_key(evaluate(train, rule), rule))


def main():
    entries = read_csv(PROCESSED / "recording_split.csv")
    names = [row["recording"] for row in entries]
    if len(set(names)) != len(names) or {row["split"] for row in entries} != {"train", "test"}:
        raise ValueError("Expected unique recordings and a train/test split")
    annotated = read_csv(PROCESSED / "fall_events.csv")
    events = {
        row["recording"]: tuple(int(row[key]) for key in ("start_sample", "impact_sample", "end_sample"))
        for row in annotated
    }
    if len(events) != len(annotated) or set(events) != {row["recording"] for row in entries if row["activity"] == "fall"}:
        raise ValueError("Expected one annotation per fall recording")

    train = load_recordings([row for row in entries if row["split"] == "train"], events)
    rule = choose_rule(train)
    test = load_recordings([row for row in entries if row["split"] == "test"], events)
    report = {
        "method": "Accel and gyro threshold pairing",
        "rule": {
            "accel_norm_g_at_least": rule.accel_g,
            "gyro_norm_dps_at_least": rule.gyro_dps,
            "max_separation_ms": rule.pair_ms,
            "refractory_ms": REFRACTORY_MS,
            "reset_pair_on_gap_over_ms": MAX_GAP_MS,
            "reset_pair_on_nonconsecutive_sample_ids": True,
            "accel_norm": "sqrt(ax_g^2 + ay_g^2 + az_g^2)",
            "gyro_norm": "sqrt(gx_dps^2 + gy_dps^2 + gz_dps^2)",
            "procedure": (
                "Track the latest time each magnitude crosses or meets its threshold. "
                "Emit FALL=1 when both conditions have been observed no more than "
                "max_separation_ms apart, in either order. Emit at the time of the second condition. "
                "After an alert, clear both timestamps and ignore new evidence during refractory_ms. "
                "Clear the pending evidence across gaps. Emit FALL=0 at other samples."
            ),
        },
        "selection": {
            "recordings": "train only",
            "objective": "Maximize mean of event recall and normal-recording specificity",
            "tie_breakers_in_order": [
                "higher event recall", "fewer false alerts on normal recordings",
                "fewer alerts outside fall intervals", "smaller total detection delay",
                "shorter pairing time", "first candidate in ascending grid order",
            ],
            "candidate_accel_norm_g": ACCEL_THRESHOLDS,
            "candidate_gyro_norm_dps": GYRO_THRESHOLDS,
            "candidate_pairing_ms": PAIR_WINDOWS_MS,
        },
        "evaluation": {
            "event_hit": "At least one alert from impact_sample through end_sample, inclusive.",
            "fall_labels": "Provisional IMU annotations shared with Random Forest.",
            "train": evaluate(train, rule),
            "held_out_test": evaluate(test, rule, details=True),
        },
    }
    OUTPUT.write_text(json.dumps(report, indent=2, allow_nan=False) + "\n", encoding="utf-8")
    print(f"Wrote {OUTPUT.relative_to(HERE.parent)}")
    print(json.dumps({"rule": report["rule"], "test": {
        key: value for key, value in report["evaluation"]["held_out_test"].items()
        if key != "per_recording"
    }}, indent=2))


if __name__ == "__main__":
    main()

