#include "sequence.hpp"
#include "crosswalk.hpp"
#include "display.hpp"

#include <Arduino.h>
#include <array>
#include <cstdint>

namespace traffic {

namespace {

constexpr uint16_t kBaseDelayMs = 2500;
constexpr uint16_t kClearanceMs = 1000;
constexpr uint32_t kSecondMs = 1000U;

enum class SequenceMode : uint8_t {
  Cycle,
  Clearance,
  ServingCrosswalk
};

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

SequenceMode mode = SequenceMode::Cycle;
std::size_t stepIndex = 0;
uint32_t stepStartMs = 0;
uint32_t clearanceStartMs = 0;

bool countdownRunning = false;
uint8_t countdownSeconds = 0;
uint32_t lastCountdownTickMs = 0;

void resetWalkCountdown() {
  countdownRunning = false;
  countdownSeconds = 0;
  display::setNumber(0, false);
}

void startWalkCountdown(uint32_t nowMs) {
  countdownRunning = true;
  countdownSeconds = static_cast<uint8_t>((crosswalk::kTotalWalkMs + (kSecondMs - 1U)) / kSecondMs);
  lastCountdownTickMs = nowMs;
  display::setNumber(countdownSeconds, true);
}

void updateWalkCountdown(uint32_t nowMs) {
  if (!countdownRunning) {
    display::setNumber(0, false);
    return;
  }

  display::setNumber(countdownSeconds, true);

  if (countdownSeconds > 0 && (nowMs - lastCountdownTickMs) >= kSecondMs) {
    lastCountdownTickMs += kSecondMs;
    --countdownSeconds;
    display::setNumber(countdownSeconds, true);
  }
}

}  // namespace

void updateSequence(uint32_t nowMs) {
  updateButtonDebounce(nowMs);
  if (consumeButtonPress()) {
    crosswalk::request();
  }

  switch (mode) {
    case SequenceMode::Cycle:
      setPedestrianWalk(false);
      applyTrafficStates(kStepSequence[stepIndex].states);

      if (nowMs - stepStartMs < kDurations[stepIndex]) {
        return;
      }

      stepIndex = (stepIndex + 1) % kStepCount;
      stepStartMs = nowMs;

      if (stepIndex == 0 && crosswalk::isActive()) {
        applyTrafficStates({1, 0, 0});
        clearanceStartMs = nowMs;
        mode = SequenceMode::Clearance;
      }
      return;

    case SequenceMode::Clearance:
      applyTrafficStates({1, 0, 0});
      if (nowMs - clearanceStartMs < kClearanceMs) {
        return;
      }
      startWalkCountdown(nowMs);
      mode = SequenceMode::ServingCrosswalk;
      return;

    case SequenceMode::ServingCrosswalk:
      applyTrafficStates({1, 0, 0});
      crosswalk::serve(nowMs);
      updateWalkCountdown(nowMs);
      if (!crosswalk::isActive()) {
        resetWalkCountdown();
        stepIndex = 0;
        stepStartMs = nowMs;
        mode = SequenceMode::Cycle;
      }
      return;
  }
}

void runSequence() {
  updateSequence(millis());
}

}  // namespace traffic
