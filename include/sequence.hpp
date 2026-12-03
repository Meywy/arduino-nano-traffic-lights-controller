#pragma once

#include <cstddef>
#include <cstdint>

#include "hardware.hpp"

namespace traffic {

constexpr std::size_t kStepCount = 4;

struct Step {
  StateRow states;
};

void updateSequence(uint32_t nowMs);
void runSequence();

}  // namespace traffic
