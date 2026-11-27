"""Export the trained forest and assemble the single-file Arduino sketch."""

import json
from importlib.metadata import version

import emlearn
import joblib
import numpy as np

from prepare_data import (
    AXES, FEATURES, MAX_DURATION_MS, MIN_DURATION_MS, ROOT, STATS, STRIDE, WINDOW, WORKBENCH,
)

FIRMWARE = WORKBENCH / "firmware" / "esp32"
SKETCH = WORKBENCH / "result" / "SmartFall" / "SmartFall.ino"
HEADER = FIRMWARE / "generated" / "fall_model.h"
TEMPLATE = FIRMWARE / "SmartFall.ino.in"


def export_model(model):
    # sklearn tests x <= threshold on float32 features. emlearn emits x < threshold.
    # Use the next double as the exclusive bound and exact-roundtrip C literals.
    for estimator in model.estimators_:
        tree = estimator.tree_
        splits = tree.feature >= 0
        tree.threshold[splits] = np.nextafter(tree.threshold[splits], np.inf)
    forest = emlearn.convert(model, method="inline", dtype="double", leaf_bits=8)
    generated = forest.save(name="fall_model", include_proba=True)
    return (
        "#ifndef SMARTFALL_MODEL_H\n#define SMARTFALL_MODEL_H\n"
        f"// emlearn {version('emlearn')}, inline, 8-bit leaf probabilities\n"
        f"{generated.strip()}\n#endif\n"
    )


def main():
    base = WORKBENCH / "artifacts"
    report = json.loads((base / "training_report.json").read_text(encoding="utf-8"))
    model = joblib.load(base / "fall_rf.joblib")
    if tuple(report["feature_names"]) != FEATURES or model.n_features_in_ != len(FEATURES):
        raise ValueError("Model feature order does not match prepare_data.py")
    if not np.array_equal(model.classes_, [0, 1]):
        raise ValueError("Expected model labels [0, 1]")
    if STATS != ("min", "max", "mean", "mean_abs_diff"):
        raise ValueError("Model statistics do not match the sketch")

    generated = export_model(model)
    constants = (
        "enum {\n"
        f"  WINDOW_SAMPLES = {WINDOW}, STRIDE_SAMPLES = {STRIDE},\n"
        f"  IMU_AXES = {len(AXES)}, FEATURE_COUNT = {len(FEATURES)},\n"
        f"  MIN_DURATION_MS = {MIN_DURATION_MS}, MAX_DURATION_MS = {MAX_DURATION_MS},\n"
        "  NO_PREDICTION = -1\n};"
    )
    # The model takes double features for exact threshold literals. Adapt at the
    # boundary so inference starts with the same float32 features as sklearn.
    embedded_model = generated + (
        "\nstatic int predictFall(const float features[FEATURE_COUNT]) {\n"
        "  double input[FEATURE_COUNT];\n"
        "  for (unsigned i = 0; i < FEATURE_COUNT; ++i) input[i] = features[i];\n"
        "  return fall_model_predict(input, FEATURE_COUNT);\n"
        "}\n"
    )
    source = TEMPLATE.read_text(encoding="utf-8")
    source = source.replace("/* @MODEL@ */", embedded_model.strip())
    source = source.replace("/* @PIPELINE_CONSTANTS@ */", constants)
    SKETCH.parent.mkdir(parents=True, exist_ok=True)
    HEADER.parent.mkdir(parents=True, exist_ok=True)
    HEADER.write_text(generated, encoding="utf-8", newline="\n")
    SKETCH.write_text(source, encoding="utf-8", newline="\n")
    print(SKETCH.relative_to(ROOT))
    print(HEADER.relative_to(ROOT))


if __name__ == "__main__":
    main()
