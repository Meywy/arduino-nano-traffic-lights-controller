#include "crosswalk.hpp"
#include "hardware.hpp"

namespace {

constexpr uint32_t kSolidWalkMs = 3000;
constexpr uint32_t kTotalWalkMs = 5000;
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
      if (!requested) {
        return;
      }
      requested = false;
      traffic::setPedestrianWalk(true);
      greenOn = true;
      phaseStartMs = nowMs;
      stage = CrosswalkStage::SolidWalk;
      return;

    case CrosswalkStage::SolidWalk:
      if (nowMs - phaseStartMs < kSolidWalkMs) {
        return;
      }
      lastBlinkMs = nowMs;
      stage = CrosswalkStage::FlickerWalk;
      return;

    case CrosswalkStage::FlickerWalk:
      if (nowMs - phaseStartMs >= kTotalWalkMs) {
        traffic::setPedestrianWalk(false);
        stage = CrosswalkStage::Idle;
        return;
      }
      if (nowMs - lastBlinkMs >= kBlinkHalfPeriodMs) {
        lastBlinkMs = nowMs;
        greenOn = !greenOn;
        traffic::setPedestrianGreen(greenOn);
      }
      return;
  }
}

}  // namespace crosswalk
