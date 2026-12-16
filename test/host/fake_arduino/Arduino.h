#pragma once

#include <cstdint>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2

// A5 on the Nano is digital pin 19.
constexpr uint8_t A5 = 19;

namespace fake {

inline uint32_t nowMs = 0;
inline int analogRaw = 0;
inline int pinLevels[32] = {};

inline void reset() {
  nowMs = 0;
  analogRaw = 0;
  for (int& level : pinLevels) {
    level = LOW;
  }
}

inline int pin(uint8_t pinNumber) {
  return pinLevels[pinNumber];
}

}  // namespace fake

inline void pinMode(uint8_t pinNumber, uint8_t mode) {
  (void)mode;
  if (pinNumber == 17) {  // Button, INPUT_PULLUP idles high.
    fake::pinLevels[pinNumber] = HIGH;
  }
}

inline int digitalRead(uint8_t pinNumber) {
  return fake::pinLevels[pinNumber];
}

inline void digitalWrite(uint8_t pinNumber, uint8_t value) {
  fake::pinLevels[pinNumber] = value;
}

inline int analogRead(uint8_t pinNumber) {
  (void)pinNumber;
  return fake::analogRaw;
}

inline uint32_t millis() {
  return fake::nowMs;
}

inline void tone(uint8_t pinNumber, uint16_t frequency, uint32_t duration) {
  (void)pinNumber;
  (void)frequency;
  (void)duration;
}

inline void noTone(uint8_t pinNumber) {
  (void)pinNumber;
}
