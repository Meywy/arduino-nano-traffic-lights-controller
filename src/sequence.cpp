#include "sequence.hpp"

#include <Arduino.h>

#include <array>
#include <cstdint>

#include "crosswalk.hpp"
#include "display.hpp"
#include "photoresistor.hpp"

namespace traffic {

namespace {

constexpr uint16_t kBaseDelayMs = 2500;
constexpr uint16_t kClearanceMs = 1000;
constexpr uint16_t kNightClearanceMs = 1500;
constexpr uint32_t kNightBlinkHalfMs = 500;

enum class SequenceMode : uint8_t {
  Cycle,
  Clearance,
  ServingCrosswalk,
  NightIdle,
  NightClearance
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
uint32_t nightClearanceStartMs = 0;

bool countdownRunning = false;

void resetWalkCountdown() {
  countdownRunning = false;
  display::setNumber(0, false);
}

void updateWalkCountdown(uint32_t nowMs) {
  if (!countdownRunning) {
    display::setNumber(0, false);
    return;
  }

  display::setNumber(crosswalk::remainingSeconds(nowMs), true);
}

void setNightIdleOutputs(uint32_t nowMs) {
  setPedestrianWalk(false);
  const bool yellowOn = ((nowMs / kNightBlinkHalfMs) % 2U) == 0U;
  applyTrafficStates({0, yellowOn, 0});
}

void enterNightIdle(uint32_t nowMs) {
  mode = SequenceMode::NightIdle;
  resetWalkCountdown();
  setNightIdleOutputs(nowMs);
}

void enterDayCycle(uint32_t nowMs) {
  mode = SequenceMode::Cycle;
  stepIndex = 0;
  stepStartMs = nowMs;
  setPedestrianWalk(false);
  applyTrafficStates(kStepSequence[0].states);
}

void enterServing() {
  countdownRunning = true;
  mode = SequenceMode::ServingCrosswalk;
  applyTrafficStates({1, 0, 0});
}

}  // namespace

void updateSequence(uint32_t nowMs) {
  photoresistor::update(nowMs);

  updateButtonDebounce(nowMs);
  if (consumeButtonPress()) {
    crosswalk::request();
  }

  switch (mode) {
    case SequenceMode::Cycle:
      if (photoresistor::isNight()) {
        enterNightIdle(nowMs);
        return;
      }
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
      enterServing();
      return;

    case SequenceMode::ServingCrosswalk:
      applyTrafficStates({1, 0, 0});
      crosswalk::serve(nowMs);
      if (!crosswalk::isActive()) {
        resetWalkCountdown();
        if (photoresistor::isNight()) {
          enterNightIdle(nowMs);
        } else {
          enterDayCycle(nowMs);
        }
        return;
      }
      updateWalkCountdown(nowMs);
      return;

    case SequenceMode::NightIdle:
      if (!photoresistor::isNight()) {
        enterDayCycle(nowMs);
        return;
      }
      if (crosswalk::isActive()) {
        nightClearanceStartMs = nowMs;
        mode = SequenceMode::NightClearance;
        return;
      }
      setNightIdleOutputs(nowMs);
      return;

    case SequenceMode::NightClearance:
      if (!photoresistor::isNight()) {
        // Daylight came back mid-delay: the pending request is served by the
        // normal day cycle instead of the night one.
        enterDayCycle(nowMs);
        return;
      }
      setNightIdleOutputs(nowMs);
      if (nowMs - nightClearanceStartMs < kNightClearanceMs) {
        return;
      }
      enterServing();
      return;
  }
}

void runSequence() {
  updateSequence(millis());
}

}  // namespace traffic
