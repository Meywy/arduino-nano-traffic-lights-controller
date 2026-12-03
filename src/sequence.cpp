#include "sequence.hpp"
#include "crosswalk.hpp"

#include <Arduino.h>
#include <array>
#include <cstdint>

namespace traffic {

namespace {

constexpr uint16_t kBaseDelayMs = 2500;
constexpr uint16_t kClearanceMs = 1000;
constexpr uint16_t kPollIntervalMs = 5;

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
    delay(kPollIntervalMs);
  }
}

void serveCrosswalk() {
  applyTrafficStates({1, 0, 0});
  delay(kClearanceMs);

  crosswalk::request();
  while (crosswalk::isActive()) {
    crosswalk::serve(millis());
    delay(kPollIntervalMs);
  }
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
  if (crosswalk::isActive()) {
    serveCrosswalk();
  }
}

}  // namespace traffic
