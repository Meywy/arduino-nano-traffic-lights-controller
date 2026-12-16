#include <Arduino.h>

#include <cstdio>

#include "display.hpp"
#include "hardware.hpp"
#include "photoresistor.hpp"
#include "sequence.hpp"

namespace {

constexpr uint8_t kRedPin = 14;
constexpr uint8_t kYellowPin = 15;
constexpr uint8_t kPedRedPin = 12;
constexpr uint8_t kPedGreenPin = 13;
constexpr uint8_t kButtonPin = 17;

int failures = 0;

void check(bool condition, const char* message) {
  if (!condition) {
    std::printf("FAIL: %s\n", message);
    ++failures;
  }
}

bool pinOn(uint8_t pinNumber) {
  return fake::pinLevels[pinNumber] == HIGH;
}

void runFor(uint32_t startMs, uint32_t durationMs) {
  const uint32_t endMs = startMs + durationMs;
  for (uint32_t now = startMs; now <= endMs; now += 5) {
    fake::nowMs = now;
    traffic::updateSequence(now);
    display::update(now);
  }
}

void pressButton(uint32_t startMs) {
  fake::pinLevels[kButtonPin] = LOW;
  runFor(startMs, 100);
  fake::pinLevels[kButtonPin] = HIGH;
  runFor(startMs + 100, 100);
}

}  // namespace

int main() {
  fake::reset();
  fake::analogRaw = 900;  // daylight

  traffic::configurePins();
  photoresistor::configure();
  display::configure();

  // Day: unchanged cycle, pedestrian red.
  runFor(0, 1000);
  check(pinOn(kRedPin), "day: red phase runs");
  check(!photoresistor::isNight(), "day: sensor reports day");

  // Night falls: blinking yellow, pedestrian red held on.
  fake::analogRaw = 50;
  runFor(1000, 2000);
  check(photoresistor::isNight(), "night: sensor reports night");
  check(pinOn(kPedRedPin), "night: pedestrian red on");
  check(!pinOn(kPedGreenPin), "night: pedestrian green off");

  bool sawYellowOn = false;
  bool sawYellowOff = false;
  for (uint32_t now = 3000; now < 4500; now += 5) {
    fake::nowMs = now;
    traffic::updateSequence(now);
    if (pinOn(kYellowPin)) {
      sawYellowOn = true;
    } else {
      sawYellowOff = true;
    }
  }
  check(sawYellowOn && sawYellowOff, "night: yellow blinks");

  // Button press: yellow keeps blinking for the clearance delay.
  const uint32_t pressMs = 4600;
  pressButton(pressMs);
  bool clearanceSawYellowOn = false;
  bool clearanceSawYellowOff = false;
  bool clearanceStayedYellow = true;
  for (uint32_t now = 4800; now <= 5600; now += 5) {
    fake::nowMs = now;
    traffic::updateSequence(now);
    display::update(now);
    if (pinOn(kRedPin)) {
      clearanceStayedYellow = false;
    }
    if (pinOn(kYellowPin)) {
      clearanceSawYellowOn = true;
    } else {
      clearanceSawYellowOff = true;
    }
  }
  check(clearanceStayedYellow, "night clearance: main not red yet");
  check(clearanceSawYellowOn && clearanceSawYellowOff,
        "night clearance: yellow still blinks");

  // Delay expires: main red, walk phase with pedestrian green.
  runFor(5600, 800);
  check(pinOn(kRedPin), "night walk: main red");
  check(pinOn(kPedGreenPin), "night walk: pedestrian green on");
  check(!pinOn(kPedRedPin), "night walk: pedestrian red off");

  // Walk completes: back to blinking yellow and pedestrian red.
  runFor(6400, 5000);
  check(pinOn(kPedRedPin), "after night walk: pedestrian red back on");
  check(!pinOn(kPedGreenPin), "after night walk: pedestrian green off");

  // Daylight returns: normal cycle resumes at red.
  fake::analogRaw = 900;
  runFor(11400, 2000);
  check(!photoresistor::isNight(), "day: sensor reports day again");
  check(pinOn(kRedPin), "day: cycle resumes at red");

  if (failures == 0) {
    std::printf("PASS: day/night behaviour\n");
    return 0;
  }

  std::printf("%d check(s) failed\n", failures);
  return 1;
}
