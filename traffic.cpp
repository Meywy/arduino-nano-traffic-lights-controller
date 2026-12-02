#include <Arduino.h>
#include <array>
#include <cstddef>
#include <cstdint>

namespace traffic {

enum Pin : uint8_t {
  Green = 2,
  Yellow = 3,
  Red = 4
};

constexpr std::size_t kPinCount = 3;
constexpr std::size_t kStepCount = 4;

using StateRow = std::array<bool, kPinCount>;

struct Pattern {
    StateRow states;
};

struct Step {
    StateRow states;
    uint16_t duration_ms;
};

constexpr std::array<Pin, kPinCount> kPins { 
    Pin::Red, 
    Pin::Yellow,
    Pin::Green 
};

constexpr uint16_t kBaseDelayMs = 1000;

constexpr std::array<uint16_t, kStepCount> kDurations{{
    kBaseDelayMs,
    kBaseDelayMs / 2,
    kBaseDelayMs,
    kBaseDelayMs
}};

constexpr std::array<Pattern, kStepCount> kPatterns{{
    {{ 1, 0, 0 }},
    {{ 1, 1, 0 }},
    {{ 0, 0, 1 }},
    {{ 0, 1, 0 }}
}};

constexpr std::array<Step, kStepCount> makeSequence() {
    std::array<Step, kStepCount> seq{};
    for(std::size_t i = 0; i < kStepCount; ++i) {
        seq[i] = {
            kPatterns[i].states,
            kDurations[i]
        };
    } 
    return seq; 
}

constexpr auto kSequence = makeSequence();

constexpr uint8_t toPinNumber(Pin pin) noexcept {
    return static_cast<uint8_t>(pin);
}

void writePin(Pin pin, bool active) {
    digitalWrite(toPinNumber(pin), active ? HIGH : LOW);
}

void configurePins() {
    for (Pin pin : kPins) {
        pinMode(toPinNumber(pin), OUTPUT);
    }
}

void applyStep(const Step& step) {
    for (std::size_t i = 0; i < kPinCount; ++i) {
        writePin(kPins[i], step.states[i]);
    }
    delay(step.duration_ms);
}

void runSequence() {
    for (const Step& step : kSequence) {
        applyStep(step);
    }
}

} // namespace traffic

void setup() {
    traffic::configurePins();
}

void loop() {
    traffic::runSequence();
}
