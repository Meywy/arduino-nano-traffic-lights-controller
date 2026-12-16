#include "photoresistor.hpp"

#include <Arduino.h>

namespace photoresistor {

namespace {

constexpr uint8_t kSensorPin = A5;
constexpr uint32_t kSampleIntervalMs = 50;

constexpr uint8_t kSmoothingShift = 2;  // 1/4 of each new sample

constexpr uint8_t kConfirmSamples = 20;

constexpr int kNightBelow = 300;
constexpr int kDayAbove = 500;

constexpr bool kLightIsHighInDay = true;

bool night = false;
uint16_t filteredRaw = 0;
uint32_t lastSampleMs = 0;
uint8_t sampleCount = 0;

#ifdef PHOTORESISTOR_DEBUG
constexpr uint32_t kDebugIntervalMs = 500;
uint32_t lastDebugMs = 0;
#endif

bool candidateNight(uint16_t raw) {
  return kLightIsHighInDay ? raw < kNightBelow : raw > kDayAbove;
}

bool candidateDay(uint16_t raw) {
  return kLightIsHighInDay ? raw > kDayAbove : raw < kNightBelow;
}

}  // namespace

void configure() {
  pinMode(kSensorPin, INPUT);
  filteredRaw = static_cast<uint16_t>(analogRead(kSensorPin));
  night = candidateNight(filteredRaw);
  lastSampleMs = millis();

#ifdef PHOTORESISTOR_DEBUG
  Serial.begin(9600);
  Serial.println(F("photoresistor: raw/mode"));
#endif
}

void update(uint32_t nowMs) {
  if (nowMs - lastSampleMs < kSampleIntervalMs) {
    return;
  }
  lastSampleMs = nowMs;

  const uint16_t raw = static_cast<uint16_t>(analogRead(kSensorPin));
  const int32_t delta =
      static_cast<int32_t>(raw) - static_cast<int32_t>(filteredRaw);
  filteredRaw = static_cast<uint16_t>(static_cast<int32_t>(filteredRaw) +
                                      delta / (1 << kSmoothingShift));

  const bool targetNight = candidateNight(filteredRaw);
  if (!candidateDay(filteredRaw) && !targetNight) {
    sampleCount = 0;  // inside the hysteresis band: keep the current mode
    return;
  }

  if (targetNight == night) {
    sampleCount = 0;
    return;
  }

  if (++sampleCount >= kConfirmSamples) {
    night = targetNight;
    sampleCount = 0;
  }

#ifdef PHOTORESISTOR_DEBUG
  if (nowMs - lastDebugMs >= kDebugIntervalMs) {
    lastDebugMs = nowMs;
    Serial.print(F("photoresistor raw "));
    Serial.print(filteredRaw);
    Serial.print(F(" mode "));
    Serial.println(night ? F("night") : F("day"));
  }
#endif
}

bool isNight() {
  return night;
}

}  // namespace photoresistor
