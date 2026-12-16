#pragma once

#include <cstdint>

namespace photoresistor {

void configure();
void update(uint32_t nowMs);
bool isNight();

}  // namespace photoresistor
