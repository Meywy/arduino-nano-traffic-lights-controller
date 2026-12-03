#include "crosswalk.hpp"
#include "hardware.hpp"

namespace {

constexpr uint32_t kSolidWalkMs = 3000;
constexpr uint32_t kTotalWalkMs = 5000;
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
      traffic::beepBuzzer(kSolidTickFreqHz, kTickDurationMs);
      greenOn = true;
      phaseStartMs = nowMs;
      lastBlinkMs = nowMs;
      lastTickMs = nowMs;
      stage = CrosswalkStage::SolidWalk;
      return;

    case CrosswalkStage::SolidWalk:
      if (nowMs - lastTickMs >= kSolidTickIntervalMs) {
        lastTickMs = nowMs;
        traffic::beepBuzzer(kSolidTickFreqHz, kTickDurationMs);
      }
      if (nowMs - phaseStartMs < kSolidWalkMs) {
        return;
      }
      greenOn = false;
      traffic::setPedestrianGreen(greenOn);
      traffic::beepBuzzer(kFlickerTickFreqHz, kTickDurationMs);
      lastBlinkMs = nowMs;
      lastTickMs = nowMs;
      stage = CrosswalkStage::FlickerWalk;
      return;

    case CrosswalkStage::FlickerWalk:
      if (nowMs - phaseStartMs >= kTotalWalkMs) {
        traffic::setPedestrianWalk(false);
        traffic::stopBuzzer();
        stage = CrosswalkStage::Idle;
        return;
      }
      if (nowMs - lastBlinkMs >= kBlinkHalfPeriodMs) {
        lastBlinkMs = nowMs;
        greenOn = !greenOn;
        traffic::setPedestrianGreen(greenOn);
      }
      if (nowMs - lastTickMs >= kFlickerTickIntervalMs) {
        lastTickMs = nowMs;
        traffic::beepBuzzer(kFlickerTickFreqHz, kTickDurationMs);
      }
      return;
  }
}

}  // namespace crosswalk
