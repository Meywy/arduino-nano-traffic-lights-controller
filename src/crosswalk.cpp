#include "crosswalk.hpp"
#include "hardware.hpp"

#include <cstdint>

namespace {

constexpr uint32_t kSolidWalkMs = 3000;
constexpr uint32_t kBlinkHalfPeriodMs = 250;

enum class CrosswalkStage : uint8_t {
  Idle,
  SolidWalk,
  FlickerWalk,
};

CrosswalkStage stage = CrosswalkStage::Idle;
bool requested = false;
uint32_t phaseStartMs = 0;
uint32_t lastBlinkMs = 0;
bool greenOn = false;

void beginSolidWalk(uint32_t nowMs) {
  requested = false;
  stage = CrosswalkStage::SolidWalk;
  phaseStartMs = nowMs;
  lastBlinkMs = nowMs;
  greenOn = true;
  traffic::setPedestrianWalk(true);
}

void beginFlickerWalk(uint32_t nowMs) {
  stage = CrosswalkStage::FlickerWalk;
  lastBlinkMs = nowMs;
  greenOn = false;
  traffic::setPedestrianGreen(greenOn);
}

void finishWalk() {
  stage = CrosswalkStage::Idle;
  traffic::setPedestrianWalk(false);
}

void updateFlicker(uint32_t nowMs) {
  if (nowMs - lastBlinkMs >= kBlinkHalfPeriodMs) {
    lastBlinkMs = nowMs;
    greenOn = !greenOn;
    traffic::setPedestrianGreen(greenOn);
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
