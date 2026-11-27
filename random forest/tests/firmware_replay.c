#include <inttypes.h>
#include <stdio.h>

/* Compile the exact same implementation used by the Arduino sketch. */
#include "SmartFall.ino"

int main(void) {
  char operation;
  while (scanf(" %c", &operation) == 1) {
    if (operation == 'R') {
      resetDetector();
      continue;
    }

    uint32_t timestamp;
    if (scanf("%" SCNu32, &timestamp) != 1) return 1;
    double imu[IMU_AXES];
    if (operation == 'D') {
      for (unsigned axis = 0; axis < IMU_AXES; ++axis) {
        if (scanf("%lf", &imu[axis]) != 1) return 2;
      }
    } else if (operation == 'I') {
      int16_t raw[IMU_AXES];
      for (unsigned axis = 0; axis < IMU_AXES; ++axis) {
        if (scanf("%" SCNd16, &raw[axis]) != 1) return 3;
      }
      decodeImu(raw, imu);
    } else {
      return 4;
    }

    float features[FEATURE_COUNT];
    const int prediction = pushSample(imu, timestamp, features);
    printf("%d", prediction);
    if (prediction != NO_PREDICTION) {
      for (unsigned i = 0; i < FEATURE_COUNT; ++i) printf(" %.9g", features[i]);
    }
    putchar('\n');
  }
  return ferror(stdin) != 0;
}
