#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace traffic {

enum Pin : uint8_t {
  Green = 2,
  Yellow = 3,
  Red = 4,
  Buzzer = 5,
  Button = 7,
  PedGreen = 8,
  PedRed = 9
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
void beepBuzzer(uint16_t frequencyHz, uint32_t durationMs);
void stopBuzzer();

}  // namespace traffic
