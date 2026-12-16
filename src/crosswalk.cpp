#include "crosswalk.hpp"
#include "hardware.hpp"

#include <cstdint>

namespace {

constexpr uint32_t kSolidWalkMs = 3000;
constexpr uint32_t kBlinkHalfPeriodMs = 125;
constexpr uint32_t kSecondMs = 1000;

constexpr uint16_t kSecondTickFreqHz = 300;
constexpr uint16_t kBlinkTickFreqHz = 450;
constexpr uint32_t kTickDurationMs = 40;

enum class CrosswalkStage : uint8_t {
  Idle,
  SolidWalk,
  FlickerWalk,
};

CrosswalkStage stage = CrosswalkStage::Idle;
bool requested = false;
uint32_t walkStartMs = 0;
uint32_t blinkStartMs = 0;
uint32_t lastSecondIndex = 0;
uint32_t lastBlinkIndex = 0;
bool greenOn = false;

// Time since the walk began; both the countdown and the end-of-walk check use
// it so the display keeps counting 3,2,1 straight through the flash phase.
uint32_t elapsedMs(uint32_t nowMs) {
  return nowMs - walkStartMs;
}

// One tick per whole second of walk time, so the beep lands on the same
// instant the countdown display drops to the next number.
void updateSecondTick(uint32_t nowMs) {
  const uint32_t secondIndex = elapsedMs(nowMs) / kSecondMs;
  if (secondIndex == lastSecondIndex) {
    return;
  }
  lastSecondIndex = secondIndex;
  traffic::beepBuzzer(kSecondTickFreqHz, kTickDurationMs);
}

void beginSolidWalk(uint32_t nowMs) {
  requested = false;
  stage = CrosswalkStage::SolidWalk;
  walkStartMs = nowMs;
  lastSecondIndex = 0;
  greenOn = true;
  traffic::setPedestrianWalk(true);
  traffic::beepBuzzer(kSecondTickFreqHz, kTickDurationMs);
}

void beginFlickerWalk(uint32_t nowMs) {
  stage = CrosswalkStage::FlickerWalk;
  blinkStartMs = nowMs;
  lastBlinkIndex = 0;
  greenOn = true;
  traffic::setPedestrianGreen(greenOn);
  traffic::beepBuzzer(kBlinkTickFreqHz, kTickDurationMs);
}

void finishWalk() {
  stage = CrosswalkStage::Idle;
  traffic::setPedestrianWalk(false);
  traffic::stopBuzzer();
}

// Blink phase: the green LED and the buzzer share one index derived from the
// blink clock, so every flash is marked by a beep and neither can drift.
void updateFlicker(uint32_t nowMs) {
  const uint32_t blinkIndex = (nowMs - blinkStartMs) / kBlinkHalfPeriodMs;
  if (blinkIndex == lastBlinkIndex) {
    return;
  }
  lastBlinkIndex = blinkIndex;
  greenOn = (blinkIndex % 2U) == 0U;
  traffic::setPedestrianGreen(greenOn);
  if (greenOn) {
    traffic::beepBuzzer(kBlinkTickFreqHz, kTickDurationMs);
  }
}

}  // namespace

namespace crosswalk {

void request() {
  requested = true;
}

bool isActive() {
  return requested || stage != CrosswalkStage::Idle;
}

void serve(uint32_t nowMs) {
  switch (stage) {
    case CrosswalkStage::Idle:
      if (requested) {
        beginSolidWalk(nowMs);
      }
      return;

    case CrosswalkStage::SolidWalk:
      if (elapsedMs(nowMs) >= kSolidWalkMs) {
        beginFlickerWalk(nowMs);
        return;
      }
      updateSecondTick(nowMs);
      return;

    case CrosswalkStage::FlickerWalk:
      if (elapsedMs(nowMs) >= kTotalWalkMs) {
        finishWalk();
        return;
      }
      updateFlicker(nowMs);
      return;
  }
}

uint8_t remainingSeconds(uint32_t nowMs) {
  if (stage == CrosswalkStage::Idle) {
    return 0;
  }

  const uint32_t elapsed = elapsedMs(nowMs);
  if (elapsed >= kTotalWalkMs) {
    return 0;
  }

  return static_cast<uint8_t>(
      (kTotalWalkMs - elapsed + (kSecondMs - 1U)) / kSecondMs);
}

}  // namespace crosswalk
