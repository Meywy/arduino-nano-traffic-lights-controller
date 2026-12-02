#include "sequence.hpp"

#include <Arduino.h>

namespace traffic {

namespace {

constexpr uint16_t kBaseDelayMs = 2500;
constexpr uint16_t kClearanceMs = 1000;
constexpr uint16_t kPedWalkMs = 3000;

constexpr std::array<uint16_t, kStepCount> kDurations{{
    kBaseDelayMs,
    kBaseDelayMs / 2,
    kBaseDelayMs,
    kBaseDelayMs / 2,
}};

constexpr std::array<Step, kStepCount> kStepSequence{{
    {{1, 0, 0}},
    {{1, 1, 0}},
    {{0, 0, 1}},
    {{0, 1, 0}},
}};

}  // namespace

void waitStep(uint16_t duration_ms) {
  const uint32_t start = millis();
  while (millis() - start < duration_ms) {
    pollCrosswalkButton();
    delay(5);
  }
}

void serveCrosswalk() {
  applyTrafficStates({1, 0, 0});
  delay(kClearanceMs);
  setPedestrianWalk(true);
  delay(kPedWalkMs);
  setPedestrianWalk(false);
  crosswalkRequested = false;
}

void applyStep(std::size_t index) {
  const Step& step = kStepSequence[index];
  applyTrafficStates(step.states);
  waitStep(kDurations[index]);
}

void runSequence() {
  for (std::size_t i = 0; i < kStepCount; ++i) {
    setPedestrianWalk(false);
    applyStep(i);
  }
  if (crosswalkRequested) {
    serveCrosswalk();
  }
}

}  // namespace traffic
