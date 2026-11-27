"""Replay raw recordings through the compiled sketch and compare with sklearn."""

import argparse
import json
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

import joblib
import numpy as np

from prepare_data import FEATURES, OUT, RAW, WORKBENCH, feature_values, iter_windows, read_recording
from train_rf import read_rows

ARTIFACTS = WORKBENCH / "artifacts"
SKETCH_DIR = WORKBENCH / "result" / "SmartFall"
ADC_SCALE = np.array([4096, 4096, 4096, 32.8, 32.8, 32.8])
CSV_RESOLUTION = np.array([1e-5, 1e-5, 1e-5, 1e-3, 1e-3, 1e-3])


def replay_input(recordings, use_adc):
    lines, windows = [], []
    sample_count = 0
    for entry in recordings:
        name = entry["recording"]
        ids, timestamps, imu = read_recording(RAW / name)
        words = np.rint(imu * ADC_SCALE).astype(int)
        if words.min() < -32768 or words.max() > 32767:
            raise ValueError(f"IMU value is out of range: {name}")
        if np.any(np.abs(words / ADC_SCALE - imu) > CSV_RESOLUTION * 0.50001):
            raise ValueError(f"IMU values do not match the configured ADC scale: {name}")
        inputs = words if use_adc else imu
        for i, (stamp, row) in enumerate(zip(timestamps, inputs)):
            if i == 0 or ids[i] - ids[i - 1] != 1:
                lines.append("R")
            op = "I" if use_adc else "D"
            lines.append(f"{op} {stamp} " + " ".join(map(str, row)))
        for i, j, eligible in iter_windows(ids, timestamps):
            if eligible:
                key = (name, int(ids[i]), int(ids[j]))
                windows.append((sample_count + j, key, feature_values(imu[i:j + 1])))
        sample_count += len(imu)
    return "\n".join(lines) + "\n", sample_count, windows


def run_replay(executable, model, recordings, use_adc):
    source, sample_count, windows = replay_input(recordings, use_adc)
    result = subprocess.run([str(executable)], input=source, check=True,
                            capture_output=True, text=True)
    outputs = [line.split() for line in result.stdout.splitlines()]
    if len(outputs) != sample_count:
        raise ValueError("Unexpected number of firmware replay outputs")
    indices = [i for i, fields in enumerate(outputs) if fields[0] != "-1"]
    if indices != [i for i, _, _ in windows]:
        raise ValueError("Firmware and Python emit windows on different samples")

    x = np.array([values for _, _, values in windows], dtype=np.float32)
    c_features = np.array([outputs[i][1:] for i in indices], dtype=np.float32)
    if use_adc:
        # The log rounds raw samples to 5 or 3 decimals. The feature
        # statistics preserve that bound, with twice the bound for differences.
        abs_tol = np.outer(CSV_RESOLUTION * 0.5, [1, 1, 1, 2]).ravel()
        np.testing.assert_array_less(np.abs(c_features - x), np.broadcast_to(abs_tol + 1e-4, x.shape))
    else:
        np.testing.assert_allclose(c_features, x, rtol=1e-6, atol=1e-7)
    python = model.predict(x)
    firmware = np.asarray([outputs[i][0] for i in indices], dtype=int)
    differences = [
        {"recording": key[0], "start_sample": key[1], "end_sample": key[2],
         "python": int(python_prediction), "firmware": int(c_prediction)}
        for (_, key, _), python_prediction, c_prediction in zip(windows, python, firmware)
        if python_prediction != c_prediction
    ]
    predictions = {key: int(prediction) for (_, key, _), prediction in zip(windows, firmware)}
    return {"samples": sample_count, "windows": len(windows), "mismatches": differences}, predictions


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cc", nargs="+", default=["cc"], help="C compiler and optional subcommand")
    args = parser.parse_args()
    model = joblib.load(ARTIFACTS / "fall_rf.joblib")
    if model.n_features_in_ != len(FEATURES):
        raise ValueError("Model feature count does not match the current pipeline")
    recordings = read_rows(OUT / "recording_split.csv")

    with TemporaryDirectory(prefix="smartfall-replay-") as directory:
        executable = Path(directory) / "replay.exe"
        subprocess.run([
            *args.cc, "-std=c11", "-O2", "-ffp-contract=off", "-I", str(SKETCH_DIR),
            str(WORKBENCH / "tests" / "firmware_replay.c"), "-o", str(executable), "-lm",
        ], check=True)
        csv_report, predictions = run_replay(executable, model, recordings, use_adc=False)
        adc_report, _ = run_replay(executable, model, recordings, use_adc=True)

    expected_test = read_rows(ARTIFACTS / "test_replay.csv")
    test_mismatches = sum(
        predictions.get((row["recording"], int(row["start_sample"]), int(row["end_sample"])))
        != int(row["FALL_pred"])
        for row in expected_test
    )
    report = {
        "recordings": len(recordings),
        "csv_feature_replay": csv_report,
        "reconstructed_adc_replay": adc_report,
        "test_replay_windows": len(expected_test),
        "test_replay_mismatches": test_mismatches,
    }
    output = json.dumps(report, indent=2) + "\n"
    (ARTIFACTS / "firmware_verification.json").write_text(output, encoding="utf-8")
    print(output)
    if test_mismatches or csv_report["mismatches"] or adc_report["mismatches"]:
        raise SystemExit("Firmware decisions differ from the original sklearn model")


if __name__ == "__main__":
    main()
