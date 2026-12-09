#include "display.hpp"

#include <Arduino.h>
#include <array>
#include <cstddef>
#include <cstdint>

namespace display {

namespace {

const uint32_t kRefreshIntervalMs = 3;

constexpr std::array<uint8_t, kSegmentCount> kSegmentPins = {
  4, 5, 6, 7, 8, 9, 10
};

constexpr std::array<uint8_t, kDigitCount> kDigitPins = {
  2, 3
};

constexpr std::array<uint8_t, 10> kDigitMasks = {
  0b00111111,
  0b00000110,
  0b01011011,
  0b01001111,
  0b01100110,
  0b01101101,
  0b01111101,
  0b00000111,
  0b01111111,
  0b01101111
};

uint8_t currentNumber = 0;
bool displayEnabled = false;
uint8_t activeDigit = 0;
uint32_t lastRefreshMs = 0;

void disableAllDigits() {
  for (uint8_t digitPin : kDigitPins) {
    digitalWrite(digitPin, HIGH);
  }
}

void writeSegments(uint8_t mask) {
  for (std::size_t i = 0; i < kSegmentCount; ++i) {
    const bool bitSet = ((mask >> i) & 0x01U) != 0U;
    digitalWrite(kSegmentPins[i], bitSet ? HIGH : LOW);
  }
}

uint8_t digitValueFor(uint8_t number, uint8_t digitIndex) {
  if (digitIndex == 0) {
    return static_cast<uint8_t>((number / 10U) % 10U);
  }
  return static_cast<uint8_t>(number % 10U);
}

} // namespace

void configure() {
  for (uint8_t segPin : kSegmentPins) {
    pinMode(segPin, OUTPUT);
    digitalWrite(segPin, LOW);
  }

  for (uint8_t digPin : kDigitPins) {
    pinMode(digPin, OUTPUT);
    digitalWrite(digPin, HIGH);
  }
}

void setNumber(uint8_t value, bool enabled) {
  currentNumber = value % 100;
  displayEnabled = enabled;
  if (!displayEnabled) {
    disableAllDigits();
  }
}

void update(uint32_t nowMs) {
  if (!displayEnabled) {
    disableAllDigits();
    return;
  }

  if ((nowMs - lastRefreshMs) < kRefreshIntervalMs) {
    return;
  }
  lastRefreshMs = nowMs;

  disableAllDigits();
  const uint8_t digit = digitValueFor(currentNumber, activeDigit);
  writeSegments(kDigitMasks[digit]);
  digitalWrite(kDigitPins[activeDigit], LOW);

  activeDigit = static_cast<uint8_t>((activeDigit + 1U) % kDigitCount);

}

} // namespace display
