#pragma once

#include <cstdint>

namespace crosswalk {

void request();
bool isActive();
void serve(uint32_t nowMs);

} // namespace crosswalk
