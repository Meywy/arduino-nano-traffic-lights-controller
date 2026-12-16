#pragma once

#include <cstdint>

namespace photoresistor {

// Photoresistor on A5 (PC5, digital pin 19).
void configure();
void update(uint32_t nowMs);
bool isNight();

}  // namespace photoresistor
