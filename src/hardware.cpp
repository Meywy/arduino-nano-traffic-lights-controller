#include "hardware.hpp"

#include <Arduino.h>

namespace traffic {

namespace {

constexpr uint8_t toPin(Pin pin) noexcept {
  return static_cast<uint8_t>(pin);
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

bool crosswalkRequested = false;

void writePin(Pin pin, bool active) {
  digitalWrite(toPin(pin), active ? HIGH : LOW);
}

bool isButtonPressed() {
  return digitalRead(toPin(Pin::Button)) == LOW;
}

void pollCrosswalkButton() {
  if (isButtonPressed()) {
    crosswalkRequested = true;
  }
}

void configurePins() {
  pinMode(toPin(Pin::Button), INPUT_PULLUP);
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

}  // namespace traffic
