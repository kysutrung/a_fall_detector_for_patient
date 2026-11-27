"""Prepare the SmartFall baseline from the repository root."""

import csv
import hashlib
import json
from collections import Counter
from pathlib import Path

import numpy as np
from sklearn.model_selection import train_test_split

WORKBENCH = Path(__file__).resolve().parents[1]
ROOT = WORKBENCH.parent
RAW = ROOT / "data" / "raw"
OUT = ROOT / "data" / "processed"
ACTIVITIES = ("fall", "idle", "run", "sit_down", "walk")
AXES = ("ax_g", "ay_g", "az_g", "gx_dps", "gy_dps", "gz_dps")
STATS = ("min", "max", "mean", "mean_abs_diff")
FEATURES = tuple(f"{axis}_{stat}" for axis in AXES for stat in STATS)
WINDOW = 40
STRIDE = 10
MIN_DURATION_MS = 1750
MAX_DURATION_MS = 2150


def read_recording(path):
    with path.open(encoding="utf-8-sig", newline="") as source:
        rows = list(csv.DictReader(source))
    ids = np.array([int(row["sample"]) for row in rows])
    timestamps = np.array([int(row["t_ms"]) for row in rows])
    imu = np.array([[float(row[axis]) for axis in AXES] for row in rows])
    if not len(ids) or not np.isfinite(imu).all() or np.any(np.diff(ids) <= 0) or np.any(np.diff(timestamps) <= 0):
        raise ValueError(f"Invalid recording: {path}")
    return ids, timestamps, imu


def read_events():
    events = {}
    with (OUT / "fall_events.csv").open(encoding="utf-8-sig", newline="") as source:
        for row in csv.DictReader(source):
            name = row["recording"]
            event = tuple(int(row[key]) for key in ("start_sample", "impact_sample", "end_sample"))
            if name in events or not event[0] < event[1] < event[2]:
                raise ValueError(f"Invalid or duplicate annotation: {name}")
            events[name] = event
    return events


def window_label(start, end, event):
    if event is None:
        return 0
    onset, impact, recovery = event
    if start <= impact <= end <= recovery:
        return 1
    if start <= recovery and end >= onset:
        return None
    return 0


def iter_windows(ids, timestamps):
    boundaries = [0, *(np.flatnonzero(np.diff(ids) != 1) + 1), len(ids)]
    for first, stop in zip(boundaries, boundaries[1:]):
        for index in range(first, stop - WINDOW + 1, STRIDE):
            last = index + WINDOW - 1
            duration = int(timestamps[last] - timestamps[index])
            yield index, last, MIN_DURATION_MS <= duration <= MAX_DURATION_MS


def feature_values(imu):
    return np.column_stack((
        imu.min(axis=0), imu.max(axis=0), imu.mean(axis=0),
        np.abs(np.diff(imu, axis=0)).mean(axis=0),
    )).ravel().tolist()


def write_csv(path, columns, rows):
    with path.open("w", encoding="utf-8", newline="") as destination:
        writer = csv.writer(destination)
        writer.writerow(columns)
        writer.writerows(rows)


def main():
    files = [
        (path.relative_to(RAW).as_posix(), activity, path)
        for activity in ACTIVITIES
        for path in sorted((RAW / activity).iterdir())
        if path.is_file() and path.suffix.lower() == ".csv"
    ]
    events = read_events()
    if set(events) != {name for name, activity, _ in files if activity == "fall"}:
        raise ValueError("Fall annotations must match the recordings in data/raw/fall")

    names = [name for name, _, _ in files]
    train, test = train_test_split(
        names, test_size=0.30, stratify=[activity for _, activity, _ in files], random_state=42,
    )
    train, test = set(train), set(test)
    if train & test or train | test != set(names):
        raise RuntimeError("Invalid recording split")

    splits, windows = [], []
    coverage = {}
    counts = Counter()
    rejected = Counter()
    fingerprints = {}
    for name, activity, path in files:
        ids, timestamps, imu = read_recording(path)
        digest = hashlib.sha256(imu.astype("<f8").tobytes()).hexdigest()
        split = "train" if name in train else "test"
        if fingerprints.setdefault(digest, split) != split:
            raise ValueError(f"Identical IMU recording crosses the split: {name}")
        splits.append((name, activity, split, hashlib.sha256(path.read_bytes()).hexdigest()))
        event = events.get(name)
        if event and not set(event).issubset(set(ids)):
            raise ValueError(f"Annotation references unavailable samples: {name}")
        positive = 0
        for index, last, eligible in iter_windows(ids, timestamps):
            if not eligible:
                rejected["duration"] += 1
                continue
            label = window_label(ids[index], ids[last], event)
            if label is None:
                rejected["ambiguous"] += 1
                continue
            values = feature_values(imu[index:last + 1])
            windows.append((name, activity, split, ids[index], ids[last],
                            timestamps[index], timestamps[last], label, *values))
            counts[(split, label)] += 1
            positive += label == 1
        if event:
            coverage[name] = positive

    if min(counts[(split, label)] for split in ("train", "test") for label in (0, 1)) == 0:
        raise ValueError("Both recording splits must contain both window labels")

    write_csv(OUT / "recording_split.csv", ("recording", "activity", "split", "raw_sha256"), splits)
    write_csv(OUT / "windows.csv", (
        "recording", "activity", "split", "start_sample", "end_sample",
        "start_ms", "end_ms", "FALL", *FEATURES,
    ), windows)
    report = {
        "recordings": {"train": len(train), "test": len(test)},
        "windows": {f"{split}_FALL_{label}": count for (split, label), count in sorted(counts.items())},
        "excluded_windows": dict(rejected),
        "positive_windows_per_fall_recording": coverage,
        "window_samples": WINDOW,
        "stride_samples": STRIDE,
        "window_duration_ms": [MIN_DURATION_MS, MAX_DURATION_MS],
        "split_seed": 42,
    }
    summary = json.dumps(report, indent=2) + "\n"
    (OUT / "preparation_report.json").write_text(summary, encoding="utf-8")
    print(summary)


if __name__ == "__main__":
    main()
