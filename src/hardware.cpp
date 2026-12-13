#include "hardware.hpp"
#include "crosswalk.hpp"

#include <Arduino.h>
#include <cstdint>

namespace traffic {

namespace {

constexpr uint32_t kDebounceMs = 35;

bool lastRawPressed = false;
bool debouncedPressed = false;
bool pressEdgePending = false;
uint32_t lastDebounceChangeMs = 0;

constexpr uint8_t toPin(Pin pin) noexcept {
  return static_cast<uint8_t>(pin);
}

bool readRawButtonPressed() {
  return digitalRead(toPin(Pin::Button)) == LOW;
}

}  // namespace

extern constexpr std::array<Pin, kLedCount> kLeds{{
    Pin::Red,
    Pin::Yellow,
    Pin::Green,
    Pin::PedGreen,
    Pin::PedRed,
}};

extern constexpr std::array<Pin, kTrafficPinCount> kTrafficPins{{
    Pin::Red,
    Pin::Yellow,
    Pin::Green,
}};

void writePin(Pin pin, bool active) {
  digitalWrite(toPin(pin), active ? HIGH : LOW);
}

bool isButtonPressed() {
  return debouncedPressed; 
}

void updateButtonDebounce(uint32_t nowMs) {
  const bool rawPressed = readRawButtonPressed();

  if (rawPressed != lastRawPressed) {
    lastRawPressed = rawPressed;
    lastDebounceChangeMs = nowMs;
    return;
  }

  if (nowMs - lastDebounceChangeMs < kDebounceMs) {
    return;
  }

  if (rawPressed == debouncedPressed) {
    return;
  }

  debouncedPressed = rawPressed;
  if (debouncedPressed) {
    pressEdgePending = true;
  }
}

bool consumeButtonPress() {
  if (!pressEdgePending) {
    return false;
  }
  pressEdgePending = false;
  return true;
}

void pollCrosswalkButton() {
  updateButtonDebounce(millis());
  if (consumeButtonPress()) {
    crosswalk::request();
  }
}

void configurePins() {
  pinMode(toPin(Pin::Button), INPUT_PULLUP);
  pinMode(toPin(Pin::Buzzer), OUTPUT);
  noTone(toPin(Pin::Buzzer));

  const uint32_t nowMs = millis();
  lastRawPressed = readRawButtonPressed();
  debouncedPressed = lastRawPressed;
  lastDebounceChangeMs = nowMs;
  pressEdgePending = false;

  for (Pin led : kLeds) {
    pinMode(toPin(led), OUTPUT);
    writePin(led, false);
  }
  setPedestrianWalk(false);
}

void applyTrafficStates(const StateRow& states) {
  for (std::size_t i = 0; i < kTrafficPinCount; ++i) {
    writePin(kTrafficPins[i], states[i]);
  }
}

void setPedestrianWalk(bool walk) {
  writePin(Pin::PedGreen, walk ? HIGH : LOW);
  writePin(Pin::PedRed, !walk ? HIGH : LOW);
}

void setPedestrianGreen(bool on) {
  writePin(Pin::PedGreen, on ? HIGH : LOW);
}

void beepBuzzer(uint16_t frequencyHz, uint32_t durationMs) {
  tone(toPin(Pin::Buzzer), frequencyHz, durationMs);
}

void stopBuzzer() {
  noTone(toPin(Pin::Buzzer));
}

}  // namespace traffic
