// SmartFall basic way. Thresholds from basic way/fall_rule_refined.json.
#include <math.h>
#include <stdint.h>
#ifdef ARDUINO
#include <Arduino.h>
#include <Wire.h>
#endif

constexpr unsigned IMU_AXES = 6;
constexpr unsigned HISTORY_CAPACITY = 64;
constexpr uint32_t CONFIRM_MS = 400;
constexpr uint32_t MAX_GAP_MS = 250;
constexpr uint32_t COOLDOWN_MS = 1500;
constexpr int32_t PRE_START_MS = -550;
constexpr int32_t PRE_END_MS = -150;
constexpr int32_t GYRO_START_MS = -250;
constexpr int32_t GYRO_END_MS = 100;
constexpr int32_t POST_START_MS = 100;
constexpr unsigned MIN_WINDOW_SAMPLES = 3;
constexpr double IMPACT_G = 1.65;
constexpr double ROTATION_DPS = 130.0;
constexpr double POSTURE_DEG = 25.0;
static const double POSTURE_COS = cos(POSTURE_DEG * 3.14159265358979323846 / 180.0);

struct FallSample {
  uint32_t timeMs;
  double accel[3];
  double gyroSquared;
};

static FallSample history[HISTORY_CAPACITY];
static unsigned oldest = 0, count = 0;
static uint32_t previousTime = 0, beforeSegment = 0, lastAlert = 0;
static bool havePrevious = false, haveBeforeSegment = false, haveAlert = false;

static const FallSample &sampleAt(unsigned offset);
static const FallSample &sampleAt(unsigned offset) {
  return history[(oldest + offset) % HISTORY_CAPACITY];
}

static double normSquared(const double xyz[3]) {
  return xyz[0] * xyz[0] + xyz[1] * xyz[1] + xyz[2] * xyz[2];
}

static void breakSegment() {
  if (havePrevious) {
    beforeSegment = previousTime;
    haveBeforeSegment = true;
  }
  count = 0;
  oldest = 0;
  havePrevious = false;
}

static void decodeImu(const int16_t words[IMU_AXES], double imu[IMU_AXES]) {
  for (unsigned axis = 0; axis < 3; ++axis) {
    imu[axis] = words[axis] / 4096.0;
    imu[axis + 3] = words[axis + 3] / 32.8;
  }
}

static bool confirmCandidate(uint32_t anchorMs, uint32_t now) {
  if (haveBeforeSegment && anchorMs - beforeSegment <= uint32_t(-PRE_START_MS)) {
    return false;
  }
  double before[3] = {0.0, 0.0, 0.0}, after[3] = {0.0, 0.0, 0.0};
  unsigned beforeCount = 0, afterCount = 0;
  bool rotated = false;
  for (unsigned i = 0; i < count; ++i) {
    const FallSample &sample = sampleAt(i);
    // Subtract ages to keep relative timestamps correct when millis() wraps.
    const int32_t delta = int32_t(now - anchorMs) - int32_t(now - sample.timeMs);
    if (delta >= GYRO_START_MS && delta < GYRO_END_MS &&
        sample.gyroSquared >= ROTATION_DPS * ROTATION_DPS) {
      rotated = true;
    }
    if (delta >= PRE_START_MS && delta < PRE_END_MS) {
      ++beforeCount;
      for (unsigned axis = 0; axis < 3; ++axis) before[axis] += sample.accel[axis];
    }
    if (delta >= POST_START_MS) {
      ++afterCount;
      for (unsigned axis = 0; axis < 3; ++axis) after[axis] += sample.accel[axis];
    }
  }
  if (!rotated || beforeCount < MIN_WINDOW_SAMPLES || afterCount < MIN_WINDOW_SAMPLES) {
    return false;
  }
  for (unsigned axis = 0; axis < 3; ++axis) {
    before[axis] /= beforeCount;
    after[axis] /= afterCount;
  }
  const double denom = sqrt(normSquared(before) * normSquared(after));
  if (denom <= 0.01) return false;
  const double dot = before[0] * after[0] + before[1] * after[1] + before[2] * after[2];
  return dot / denom <= POSTURE_COS;
}

static bool pushSample(const double imu[IMU_AXES], uint32_t now) {
  if (havePrevious && (now == previousTime || now - previousTime > MAX_GAP_MS)) {
    breakSegment();
  }
  const uint32_t elapsed = havePrevious ? now - previousTime : 0;
  previousTime = now;
  havePrevious = true;

  constexpr uint32_t RETAIN_MS = CONFIRM_MS + MAX_GAP_MS + uint32_t(-PRE_START_MS);
  while (count && now - sampleAt(0).timeMs > RETAIN_MS) {
    oldest = (oldest + 1) % HISTORY_CAPACITY;
    --count;
  }
  if (count == HISTORY_CAPACITY) {
    // If sampled faster than expected, never accept a truncated evidence window.
    beforeSegment = sampleAt(0).timeMs;
    haveBeforeSegment = true;
    oldest = (oldest + 1) % HISTORY_CAPACITY;
    --count;
  }
  history[(oldest + count) % HISTORY_CAPACITY] = {
      now, {imu[0], imu[1], imu[2]}, normSquared(imu + 3)};
  ++count;
  if (haveBeforeSegment && now - beforeSegment > RETAIN_MS) haveBeforeSegment = false;
  if (haveAlert && now - lastAlert >= COOLDOWN_MS + CONFIRM_MS + MAX_GAP_MS) {
    haveAlert = false;
  }

  for (unsigned i = 0; i < count; ++i) {
    const FallSample &anchor = sampleAt(i);
    const uint32_t age = now - anchor.timeMs;
    if (age < CONFIRM_MS) break;
    // Evaluate at the first available sample reaching this candidate's deadline.
    if (age >= CONFIRM_MS + elapsed) continue;
    if (haveAlert && now - lastAlert < age + COOLDOWN_MS) continue;
    if (normSquared(anchor.accel) < IMPACT_G * IMPACT_G) continue;
    if (!confirmCandidate(anchor.timeMs, now)) continue;
    lastAlert = now;
    haveAlert = true;
    return true;
  }
  return false;
}


#ifdef ARDUINO
// Defaults for a classic ESP32 Dev Module. Edit for boards with different pins.
constexpr int SDA_PIN = 21;
constexpr int SCL_PIN = 22;
constexpr unsigned SERIAL_BAUD = 115200;

constexpr uint8_t REG_SAMPLE_DIVIDER = 0x19;
constexpr uint8_t REG_GYRO_FILTER = 0x1A;
constexpr uint8_t REG_GYRO_RANGE = 0x1B;
constexpr uint8_t REG_ACCEL_RANGE = 0x1C;
constexpr uint8_t REG_ACCEL_FILTER = 0x1D;
constexpr uint8_t REG_INTERRUPT_ENABLE = 0x38;
constexpr uint8_t REG_INTERRUPT_STATUS = 0x3A;
constexpr uint8_t REG_SENSOR_DATA = 0x3B;
constexpr uint8_t REG_POWER = 0x6B;
constexpr uint8_t REG_WHO_AM_I = 0x75;
constexpr uint8_t MPU6500_ID = 0x70;

static uint8_t imuAddress = 0x68;
static bool haveSample = false;
static bool imuReady = false;

static bool writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(imuAddress);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

static bool readRegisters(uint8_t reg, uint8_t *out, size_t length) {
  Wire.beginTransmission(imuAddress);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(imuAddress, length) != length) return false;
  for (size_t i = 0; i < length; ++i) out[i] = (uint8_t)Wire.read();
  return true;
}

static int16_t readWord(const uint8_t *data) {
  const uint16_t bits = (uint16_t(data[0]) << 8) | data[1];
  return bits <= INT16_MAX ? (int16_t)bits : (int16_t)(int32_t(bits) - 65536);
}

static bool beginImu(void) {
  uint8_t id = 0;
  imuAddress = 0x68;
  if (!readRegisters(REG_WHO_AM_I, &id, 1) || id != MPU6500_ID) {
    imuAddress = 0x69;
    if (!readRegisters(REG_WHO_AM_I, &id, 1) || id != MPU6500_ID) return false;
  }
  if (!writeRegister(REG_POWER, 0x01)) return false;
  delay(100);
  return writeRegister(REG_GYRO_FILTER, 0x03) &&
         writeRegister(REG_GYRO_RANGE, 0x10) &&    // +/-1000 degrees/s
         writeRegister(REG_ACCEL_RANGE, 0x10) &&   // +/-8 g
         writeRegister(REG_ACCEL_FILTER, 0x03) &&
         writeRegister(REG_SAMPLE_DIVIDER, 49) &&  // 1000 Hz / (1 + 49)
         writeRegister(REG_INTERRUPT_ENABLE, 0x01);
}

static void handleReadError(void) {
  if (haveSample) Serial.println("ERROR=IMU_READ");
  haveSample = false;
  breakSegment();
  delay(5);
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  imuReady = Wire.begin(SDA_PIN, SCL_PIN, 400000) && beginImu();
  if (!imuReady) Serial.println("ERROR=MPU6500_INIT");
}

void loop() {
  if (!imuReady) {
    delay(1000);
    return;
  }

  uint8_t status;
  if (!readRegisters(REG_INTERRUPT_STATUS, &status, 1)) {
    handleReadError();
    return;
  }
  if ((status & 0x01) == 0) {
    delay(2);
    return;
  }

  uint8_t data[14];  // accel XYZ, temperature, gyro XYZ
  if (!readRegisters(REG_SENSOR_DATA, data, sizeof(data))) {
    handleReadError();
    return;
  }
  const uint32_t now = millis();
  haveSample = true;

  int16_t words[IMU_AXES];
  for (unsigned axis = 0; axis < 3; ++axis) {
    words[axis] = readWord(data + 2 * axis);
    words[axis + 3] = readWord(data + 8 + 2 * axis);
  }
  double imu[IMU_AXES];
  decodeImu(words, imu);
  const bool fall = pushSample(imu, now);
  Serial.printf("FALL=%d\n", fall ? 1 : 0);
}
#endif
