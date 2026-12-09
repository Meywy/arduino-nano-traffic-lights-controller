#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace traffic {

enum Pin : uint8_t {
  TrafficGround = 14,
  Green = 15,
  Yellow = 16,
  Red = 17,
  Button = 19,
  PedGreen = 13,
  PedRed = 12
};

constexpr std::size_t kLedCount = 5;
constexpr std::size_t kTrafficPinCount = 3;

using StateRow = std::array<bool, kTrafficPinCount>;

extern const std::array<Pin, kLedCount> kLeds;
extern const std::array<Pin, kTrafficPinCount> kTrafficPins;

void configurePins();
void writePin(Pin pin, bool active);
void applyTrafficStates(const StateRow& states);
void setPedestrianWalk(bool walk);
void setPedestrianGreen(bool on);
bool isButtonPressed();
void updateButtonDebounce(uint32_t nowMs);
bool consumeButtonPress();
void pollCrosswalkButton();

}  // namespace traffic
