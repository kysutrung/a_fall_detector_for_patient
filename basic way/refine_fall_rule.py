"""Fit causal two-stage IMU rules and compare them with the original baseline."""

import hashlib
import json
from dataclasses import asdict, dataclass
from itertools import product

import numpy as np
from sklearn.model_selection import StratifiedKFold

from infer_fall_rule import (
    HERE, MAX_GAP_MS, OUTPUT, PROCESSED, REFRACTORY_MS, Rule, evaluate,
    load_recordings, read_csv,
)

REPORT = HERE / "fall_rule_refined.json"
SEED = 42
FOLDS = 3
PRE_START_MS = 550
PRE_END_MS = 150
POST_START_MS = 100
GYRO_BEFORE_MS = 250
GYRO_AFTER_MS = 100
ACCEL_GRID = (1.25, 1.45, 1.65, 1.85, 2.05, 2.3, 2.6)
GYRO_GRID = (0, 50, 90, 130, 180, 240)
DELAY_GRID = (250, 400, 550, 700)
ANGLE_GRID = (15, 25, 40, 55, 75)
QUIET_GRID = ((20, 0.10), (35, 0.18), (55, 0.28), (80, 0.40))


@dataclass(frozen=True)
class RuleV2:
    accel_g: float
    gyro_dps: int
    confirm_ms: int
    min_angle_deg: int = 0
    max_post_gyro_rms_dps: int | None = None
    max_post_accel_rms_g: float | None = None


@dataclass
class Candidates:
    impact: np.ndarray
    confirmed: np.ndarray
    accel: np.ndarray
    gyro: np.ndarray
    angle: np.ndarray
    post_gyro: np.ndarray
    post_accel: np.ndarray


def rms(values):
    return np.sqrt(np.mean(np.square(values, dtype=float)))


def build_candidates(recording, delay):
    """Compute features at the first available sample at or after the deadline."""
    t = recording.times
    seg = recording.segments
    vectors = recording.accel_xyz
    rows = []
    for impact in np.flatnonzero(recording.accel >= min(ACCEL_GRID)):
        stamp = t[impact]
        confirmed = np.searchsorted(t, stamp + delay)
        if confirmed == len(t) or seg[confirmed] != seg[impact]:
            continue
        pre_start, pre_end, post_start, gyro_start, gyro_end = np.searchsorted(
            t, stamp + np.array([-PRE_START_MS, -PRE_END_MS, POST_START_MS,
                                  -GYRO_BEFORE_MS, GYRO_AFTER_MS])
        )
        if pre_end - pre_start < 3 or confirmed + 1 - post_start < 3:
            continue
        if seg[pre_start] != seg[impact] or seg[gyro_start] != seg[impact]:
            continue
        before = vectors[pre_start:pre_end].mean(axis=0)
        post = vectors[post_start:confirmed + 1]
        after = post.mean(axis=0)
        denom = np.linalg.norm(before) * np.linalg.norm(after)
        angle = np.degrees(np.arccos(np.clip(np.dot(before, after) / denom, -1, 1))) if denom > 0.01 else -1
        rows.append((
            impact, confirmed, recording.accel[impact], recording.gyro[gyro_start:gyro_end].max(),
            angle, rms(recording.gyro[post_start:confirmed + 1]),
            rms(np.linalg.norm(post - after, axis=1)),
        ))
    matrix = np.asarray(rows, dtype=float).reshape(-1, 7)
    return Candidates(matrix[:, 0].astype(int), matrix[:, 1].astype(int), *matrix[:, 2:].T)


def decide(recording, candidates, rule):
    keep = (candidates.accel >= rule.accel_g) & (candidates.gyro >= rule.gyro_dps)
    if rule.min_angle_deg:
        keep &= candidates.angle >= rule.min_angle_deg
    if rule.max_post_gyro_rms_dps is not None:
        keep &= candidates.post_gyro <= rule.max_post_gyro_rms_dps
        keep &= candidates.post_accel <= rule.max_post_accel_rms_g

    alerts = []
    for index in np.flatnonzero(keep):
        start, end = candidates.impact[index], candidates.confirmed[index]
        # After an alert, discard pending candidates and ignore new ones during cooldown.
        if not alerts or recording.times[start] - recording.times[alerts[-1]] >= REFRACTORY_MS:
            alerts.append(end)
    return alerts


def outcome(recording, alerts):
    if not recording.event:
        return (0, int(bool(alerts)), len(alerts), 0, 0, 0)
    onset, impact, end = recording.event
    ids = recording.ids[alerts]
    hits = np.flatnonzero((ids >= impact) & (ids <= end))
    first_delay = 0
    if hits.size:
        i = np.searchsorted(recording.ids, impact)
        first_delay = int(recording.times[alerts[hits[0]]] - recording.times[i])
    outside = int(np.count_nonzero((ids < onset) | (ids > end)))
    early = int(np.count_nonzero((ids >= onset) & (ids < impact)))
    return (int(bool(hits.size)), 0, 0, outside, early, first_delay)


def build_grid():
    for accel, gyro, delay in product(ACCEL_GRID, GYRO_GRID, DELAY_GRID):
        for angle in ANGLE_GRID:
            yield "posture", RuleV2(accel, gyro, delay, angle)
        for gyro_rms, accel_rms in QUIET_GRID:
            yield "settling", RuleV2(accel, gyro, delay, 0, gyro_rms, accel_rms)
        for angle, (gyro_rms, accel_rms) in product(ANGLE_GRID, QUIET_GRID):
            yield "posture_and_settling", RuleV2(accel, gyro, delay, angle, gyro_rms, accel_rms)


def rank(matrix, indices, is_fall, delays):
    total = matrix[:, indices].sum(axis=1)
    falls = int(is_fall[indices].sum())
    normal = len(indices) - falls
    # Exact integer version of recall - false recording rate, then tie breakers.
    balanced = total[:, 0] * normal - total[:, 1] * falls
    return np.lexsort((-delays, -total[:, 5], -total[:, 4], -total[:, 3],
                       -total[:, 2], total[:, 0], balanced))


def metrics(matrix, is_fall):
    falls = int(is_fall.sum())
    normal = len(is_fall) - falls
    hit, false_record, false_alert, outside, early, _ = matrix.sum(axis=0).tolist()
    return {
        "fall_events_detected": hit,
        "fall_events_total": falls,
        "fall_event_recall": hit / falls,
        "normal_recordings_with_false_alert": false_record,
        "normal_recordings_total": normal,
        "false_alerts_on_normal_recordings": false_alert,
        "alerts_outside_fall_intervals": outside,
        "alerts_before_impact_inside_fall_intervals": early,
        "detection_delays_ms": [int(v) for v in matrix[matrix[:, 0] == 1, 5]],
        "balanced_recording_score": (hit / falls + 1 - false_record / normal) / 2,
    }


def evaluate_rules(train, grid):
    cache = {
        delay: [build_candidates(recording, delay) for recording in train]
        for delay in DELAY_GRID
    }
    return np.asarray([
        [outcome(recording, decide(recording, candidates, rule))
         for recording, candidates in zip(train, cache[rule.confirm_ms])]
        for _, rule in grid
    ])


def select(train, grid, scores):
    groups = np.asarray([recording.activity for recording in train])
    is_fall = groups == "fall"
    folds = list(StratifiedKFold(FOLDS, shuffle=True, random_state=SEED).split(groups, groups))
    results = {}
    for family in ("posture", "settling", "posture_and_settling"):
        indices = np.array([i for i, item in enumerate(grid) if item[0] == family])
        options = scores[indices]
        delays = np.array([grid[i][1].confirm_ms for i in indices])
        out_of_fold = np.empty_like(scores[0])
        for fit, validation in folds:
            best = rank(options, fit, is_fall, delays)[-1]
            out_of_fold[validation] = options[best, validation]
        best = rank(options, np.arange(len(train)), is_fall, delays)[-1]
        results[family] = {
            "out_of_fold": metrics(out_of_fold, is_fall),
            "full_train": metrics(options[best], is_fall),
            "rule": asdict(grid[indices[best]][1]),
        }
    def family_rank(entry):
        cv = entry["out_of_fold"]
        return (cv["balanced_recording_score"], cv["fall_events_detected"],
                -cv["false_alerts_on_normal_recordings"], -entry["rule"]["confirm_ms"])
    return max(results, key=lambda key: family_rank(results[key])), results


def replay(recordings, rule):
    details, scores = [], []
    for recording in recordings:
        candidates = build_candidates(recording, rule.confirm_ms)
        alerts = decide(recording, candidates, rule)
        score = outcome(recording, alerts)
        scores.append(score)
        details.append({
            "recording": recording.name,
            "activity": recording.activity,
            "fall_detected": bool(score[0]) if recording.event else None,
            "first_detection_delay_ms": score[5] if score[0] else None,
            "alerts": [{"sample": int(recording.ids[i]), "t_ms": int(recording.times[i])} for i in alerts],
        })
    return {
        **metrics(np.asarray(scores), np.array([r.event is not None for r in recordings])),
        "per_recording": details,
    }


def main():
    split_path = PROCESSED / "recording_split.csv"
    event_path = PROCESSED / "fall_events.csv"
    entries = read_csv(split_path)
    events = {
        row["recording"]: tuple(int(row[key]) for key in ("start_sample", "impact_sample", "end_sample"))
        for row in read_csv(event_path)
    }
    if len({row["recording"] for row in entries}) != len(entries):
        raise ValueError("Recording appears more than once in the split")
    train = load_recordings([row for row in entries if row["split"] == "train"], events)
    grid = list(build_grid())
    chosen, results = select(train, grid, evaluate_rules(train, grid))
    rule = RuleV2(**results[chosen]["rule"])
    test = load_recordings([row for row in entries if row["split"] == "test"], events)

    baseline = json.loads(OUTPUT.read_text(encoding="utf-8-sig"))["rule"]
    baseline_rule = Rule(
        baseline["accel_norm_g_at_least"], baseline["gyro_norm_dps_at_least"],
        baseline["max_separation_ms"],
    )
    report = {
        "rule_family": chosen,
        "rule": asdict(rule),
        "timing_ms": {
            "pre_accel_mean_window_relative_to_impact": [-PRE_START_MS, -PRE_END_MS],
            "local_gyro_peak_window_relative_to_impact": [-GYRO_BEFORE_MS, GYRO_AFTER_MS],
            "post_window_relative_to_impact": [POST_START_MS, rule.confirm_ms],
            "minimum_samples_per_pre_and_post_window": 3,
            "refractory": REFRACTORY_MS,
            "reset_on_gap_over": MAX_GAP_MS,
        },
        "procedure": [
            "Start a candidate on each sample with acceleration norm >= accel_g.",
            "At the first sample at or after confirm_ms, compare local gyro peak and the enabled confirmation thresholds.",
            "Posture is the angle between pre- and post-window mean acceleration vectors.",
            "Settling requires both post gyro magnitude RMS and post acceleration residual-vector magnitude RMS below their maxima.",
            "The pre and local gyro windows are left-inclusive and right-exclusive; the post window includes the confirmation sample.",
            "Require continuous sample IDs with no timestamp gap over the limit across evidence and confirmation.",
            "On alert, discard pending candidates and ignore candidates started during the refractory period.",
        ],
        "evaluation": {
            "event_hit": "Alert sample from annotated impact through event end, inclusive.",
            "test_status": "Fixed comparison split, previously used for the baseline; no fresh recordings.",
            "selection_scope": "Only train recordings. Rank thresholds inside each fold, choose family by out-of-fold balanced recording score, refit thresholds on all train.",
            "folds": FOLDS,
            "seed": SEED,
            "candidate_count": len(grid),
            "train_by_family": results,
            "held_out_test": replay(test, rule),
            "original_rule_test": evaluate(test, baseline_rule),
        },
        "input_sha256": {
            path.name: hashlib.sha256(path.read_bytes()).hexdigest()
            for path in (split_path, event_path)
        },
    }
    REPORT.write_text(json.dumps(report, indent=2, allow_nan=False) + "\n", encoding="utf-8")
    print(json.dumps({"family": chosen, "rule": report["rule"],
                      "train_cv": results[chosen]["out_of_fold"],
                      "test": {k: v for k, v in report["evaluation"]["held_out_test"].items() if k != "per_recording"}},
                     indent=2))


if __name__ == "__main__":
    main()

