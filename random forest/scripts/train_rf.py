"""Train and evaluate the SmartFall Random Forest from the fixed recording split."""

import csv
import hashlib
import json
from collections import Counter
from pathlib import Path

import joblib
import numpy as np
import sklearn
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import confusion_matrix

from prepare_data import (
    ACTIVITIES, FEATURES, OUT, RAW, STRIDE, WORKBENCH, feature_values, iter_windows,
    read_events, read_recording, window_label, write_csv,
)

ARTIFACTS = WORKBENCH / "artifacts"
PARAMETERS = {
    "n_estimators": 32,
    "max_depth": 6,
    "class_weight": "balanced",
    "random_state": 42,
}
WINDOW_COLUMNS = (
    "recording", "activity", "split", "start_sample", "end_sample",
    "start_ms", "end_ms", "FALL", *FEATURES,
)


def sha256(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def read_rows(path):
    with path.open(encoding="utf-8-sig", newline="") as source:
        return list(csv.DictReader(source))


def load_inputs():
    recordings = {}
    for row in read_rows(OUT / "recording_split.csv"):
        name = row["recording"]
        directory, filename = Path(name).parts
        if directory != row["activity"] or directory not in ACTIVITIES or not filename.lower().endswith(".csv"):
            raise ValueError(f"Invalid recording path: {name}")
        if name in recordings or row["split"] not in ("train", "test"):
            raise ValueError(f"Invalid or duplicate split entry: {name}")
        if sha256(RAW / name) != row["raw_sha256"]:
            raise ValueError(f"Raw CSV has changed: {name}. Re-run prepare_data.py.")
        recordings[name] = row

    with (OUT / "windows.csv").open(encoding="utf-8-sig", newline="") as source:
        reader = csv.DictReader(source)
        if tuple(reader.fieldnames or ()) != WINDOW_COLUMNS:
            raise ValueError("Unexpected windows.csv schema")
        windows = list(reader)
    subsets = {"train": [], "test": []}
    seen = set()
    for row in windows:
        name = row["recording"]
        entry = recordings[name]
        key = (name, int(row["start_sample"]), int(row["end_sample"]))
        if key in seen or (row["split"], row["activity"]) != (entry["split"], entry["activity"]):
            raise ValueError(f"Duplicate window or inconsistent recording split: {key}")
        seen.add(key)
        subsets[entry["split"]].append(row)
    return recordings, subsets


def as_arrays(rows):
    x = np.asarray([[float(row[key]) for key in FEATURES] for row in rows], dtype=np.float32)
    y = np.asarray([int(row["FALL"]) for row in rows], dtype=int)
    if not np.isfinite(x).all() or set(y) != {0, 1}:
        raise ValueError("Expected finite features and both binary classes in each split")
    return x, y


def ratio(numerator, denominator):
    return numerator / denominator if denominator else None


def evaluate_windows(rows, expected, predicted):
    matrix = confusion_matrix(expected, predicted, labels=[0, 1])
    negatives = Counter(row["activity"] for row, label in zip(rows, expected) if label == 0)
    false_positives = Counter(
        row["activity"]
        for row, label, decision in zip(rows, expected, predicted)
        if label == 0 and decision == 1
    )
    return {
        "confusion_matrix_labels": [0, 1],
        "confusion_matrix_rows_true_columns_predicted": matrix.tolist(),
        "fall_recall": ratio(int(matrix[1, 1]), int(matrix[1].sum())),
        "fall_precision": ratio(int(matrix[1, 1]), int(matrix[:, 1].sum())),
        "false_positives_by_activity": {
            activity: {
                "positive_predictions_on_negative_windows": false_positives[activity],
                "negative_windows": negatives[activity],
                "false_positive_rate": ratio(false_positives[activity], negatives[activity]),
            }
            for activity in ACTIVITIES
        },
    }


def replay_recording(model, name, event):
    ids, timestamps, imu = read_recording(RAW / name)
    candidates = list(iter_windows(ids, timestamps))
    valid = [(first, last) for first, last, eligible in candidates if eligible]
    predictions = iter(model.predict(np.asarray([
        feature_values(imu[first:last + 1]) for first, last in valid
    ], dtype=np.float32))) if valid else iter(())

    rows = []
    episodes = 0
    active = False
    first_hit_ms = None
    last_end_id = None
    for first, last, eligible in candidates:
        if last_end_id is not None and int(ids[last]) - last_end_id != STRIDE:
            active = False
        last_end_id = int(ids[last])
        if not eligible:
            active = False
            continue
        start, end, end_ms = int(ids[first]), int(ids[last]), int(timestamps[last])
        label = window_label(start, end, event)
        decision = int(next(predictions))
        episodes += decision == 1 and not active
        active = decision == 1
        rows.append((name, start, end, int(timestamps[first]), end_ms, label, decision))
        if label == 1 and decision == 1 and first_hit_ms is None:
            first_hit_ms = end_ms

    latency = None
    if event is not None and first_hit_ms is not None:
        impact_ms = int(timestamps[np.searchsorted(ids, event[1])])
        latency = first_hit_ms - impact_ms
    return rows, {
        "replayed_windows": len(rows),
        "duration_rejected_windows": len(candidates) - len(rows),
        "positive_predictions": sum(row[-1] for row in rows),
        "alert_episodes": episodes,
        "false_positive_windows": sum(row[-2:] == (0, 1) for row in rows),
        "ambiguous_positive_windows": sum(row[-2:] == (None, 1) for row in rows),
        "event_window_available": any(row[-2] == 1 for row in rows) if event else None,
        "fall_detected": first_hit_ms is not None if event else None,
        "delay_from_impact_ms": latency,
    }


def evaluate_replay(model, recordings, test_rows, test_predictions):
    events = read_events()
    expected = {
        (row["recording"], int(row["start_sample"]), int(row["end_sample"])):
        (int(row["FALL"]), int(decision))
        for row, decision in zip(test_rows, test_predictions)
    }
    traces, per_recording, replay_scored = [], [], {}
    for name, entry in recordings.items():
        if entry["split"] != "test":
            continue
        if entry["activity"] == "fall" and name not in events:
            raise ValueError(f"Missing fall annotation for {name}")
        rows, results = replay_recording(model, name, events.get(name))
        traces.extend(rows)
        replay_scored.update({row[:3]: row[-2:] for row in rows if row[-2] is not None})
        per_recording.append({"recording": name, "activity": entry["activity"], **results})
    if replay_scored != expected:
        raise ValueError("Raw replay differs from windows.csv. Re-run prepare_data.py.")

    falls = [row for row in per_recording if row["activity"] == "fall"]
    normal = [row for row in per_recording if row["activity"] != "fall"]
    hits = sum(row["fall_detected"] for row in falls)
    return traces, {
        "fall_recordings": len(falls),
        "fall_recordings_with_eligible_event_windows": sum(row["event_window_available"] for row in falls),
        "fall_recordings_detected": hits,
        "fall_event_recall": ratio(hits, len(falls)),
        "fall_detection_delays_ms": [
            row["delay_from_impact_ms"] for row in falls if row["fall_detected"]
        ],
        "normal_recordings": len(normal),
        "normal_recordings_with_false_alerts": sum(row["alert_episodes"] > 0 for row in normal),
        "false_alert_episodes_on_normal_recordings": sum(row["alert_episodes"] for row in normal),
        "per_recording": per_recording,
    }


def main():
    recordings, subsets = load_inputs()
    x_train, y_train = as_arrays(subsets["train"])
    x_test, y_test = as_arrays(subsets["test"])
    model = RandomForestClassifier(**PARAMETERS)
    model.fit(x_train, y_train)
    predicted = model.predict(x_test)
    traces, replay = evaluate_replay(model, recordings, subsets["test"], predicted)

    report = {
        "estimator": type(model).__name__,
        "parameters": PARAMETERS,
        "feature_names": FEATURES,
        "scikit_learn_version": sklearn.__version__,
        "numpy_version": np.__version__,
        "joblib_version": joblib.__version__,
        "recordings": dict(Counter(row["split"] for row in recordings.values())),
        "window_counts": {
            "train": {str(label): int((y_train == label).sum()) for label in (0, 1)},
            "test": {str(label): int((y_test == label).sum()) for label in (0, 1)},
        },
        "input_sha256": {
            name: sha256(OUT / name)
            for name in ("windows.csv", "recording_split.csv", "fall_events.csv")
        },
        "window_evaluation": evaluate_windows(subsets["test"], y_test, predicted),
        "replay_evaluation": replay,
    }
    ARTIFACTS.mkdir(exist_ok=True)
    model_path = ARTIFACTS / "fall_rf.joblib"
    joblib.dump(model, model_path, compress=3)
    np.testing.assert_array_equal(joblib.load(model_path).predict(x_test), predicted)

    write_csv(ARTIFACTS / "test_replay.csv", (
        "recording", "start_sample", "end_sample", "start_ms", "end_ms", "FALL_true", "FALL_pred",
    ), traces)
    (ARTIFACTS / "training_report.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8",
    )
    print(json.dumps({
        "recordings": report["recordings"],
        "window_counts": report["window_counts"],
        "window_evaluation": report["window_evaluation"],
        "replay_evaluation": {key: val for key, val in replay.items() if key != "per_recording"},
    }, indent=2))


if __name__ == "__main__":
    main()
