#pragma once

#include <cstdint>

namespace crosswalk {

constexpr uint32_t kTotalWalkMs = 5000;

void request();
bool isActive();
void serve(uint32_t nowMs);

// Whole seconds left in the walk, rounded up, so the seven-segment display
// steps down 5,4,3,2,1 in step with the buzzer. Returns 0 when idle.
uint8_t remainingSeconds(uint32_t nowMs);

} // namespace crosswalk
