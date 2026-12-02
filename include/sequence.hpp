#pragma once

#include <cstddef>
#include <cstdint>

#include "hardware.hpp"

namespace traffic {

constexpr std::size_t kStepCount = 4;

struct Step {
  StateRow states;
};

void waitStep(uint16_t duration_ms);
void serveCrosswalk();
void applyStep(std::size_t index);
void runSequence();

}  // namespace traffic
