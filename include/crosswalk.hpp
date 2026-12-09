#pragma once

#include <cstdint>

namespace crosswalk {

constexpr uint32_t kTotalWalkMs = 5000;

void request();
bool isActive();
void serve(uint32_t nowMs);

} // namespace crosswalk
