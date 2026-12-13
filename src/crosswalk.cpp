#include "crosswalk.hpp"
#include "hardware.hpp"

#include <cstdint>

namespace {

constexpr uint32_t kSolidWalkMs = 3000;
constexpr uint32_t kBlinkHalfPeriodMs = 250;

constexpr uint32_t kSolidTickIntervalMs = 600;
constexpr uint32_t kFlickerTickIntervalMs = 250;
constexpr uint16_t kSolidTickFreqHz = 300;
constexpr uint16_t kFlickerTickFreqHz = 450;
constexpr uint32_t kTickDurationMs = 40;

enum class CrosswalkStage : uint8_t {
  Idle,
  SolidWalk,
  FlickerWalk,
};

CrosswalkStage stage = CrosswalkStage::Idle;
bool requested = false;
uint32_t phaseStartMs = 0;
uint32_t lastBlinkMs = 0;
uint32_t lastTickMs = 0;
bool greenOn = false;

void beginSolidWalk(uint32_t nowMs) {
  requested = false;
  stage = CrosswalkStage::SolidWalk;
  phaseStartMs = nowMs;
  lastBlinkMs = nowMs;
  lastTickMs = nowMs;
  greenOn = true;
  traffic::setPedestrianWalk(true);
  traffic::beepBuzzer(kSolidTickFreqHz, kTickDurationMs);
}

void beginFlickerWalk(uint32_t nowMs) {
  stage = CrosswalkStage::FlickerWalk;
  lastBlinkMs = nowMs;
  lastTickMs = nowMs;
  greenOn = false;
  traffic::setPedestrianGreen(greenOn);
  traffic::beepBuzzer(kFlickerTickFreqHz, kTickDurationMs);
}

void finishWalk() {
  stage = CrosswalkStage::Idle;
  traffic::setPedestrianWalk(false);
  traffic::stopBuzzer();
}

void updateSolidWalk(uint32_t nowMs) {
  if (nowMs - lastTickMs >= kSolidTickIntervalMs) {
    lastTickMs = nowMs;
    traffic::beepBuzzer(kSolidTickFreqHz, kTickDurationMs);
  }
}

void updateFlicker(uint32_t nowMs) {
  if (nowMs - lastBlinkMs >= kBlinkHalfPeriodMs) {
    lastBlinkMs = nowMs;
    greenOn = !greenOn;
    traffic::setPedestrianGreen(greenOn);
  }

  if (nowMs - lastTickMs >= kFlickerTickIntervalMs) {
    lastTickMs = nowMs;
    traffic::beepBuzzer(kFlickerTickFreqHz, kTickDurationMs);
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
      updateSolidWalk(nowMs);
      if (nowMs - phaseStartMs >= kSolidWalkMs) {
        beginFlickerWalk(nowMs);
      }
      return;

    case CrosswalkStage::FlickerWalk:
      if (nowMs - phaseStartMs >= kTotalWalkMs) {
        finishWalk();
        return;
      }
      updateFlicker(nowMs);
      return;
  }
}

}  // namespace crosswalk
