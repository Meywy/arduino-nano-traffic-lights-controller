#pragma once

#include <cstddef>
#include <cstdint>

namespace display {

constexpr std::size_t kSegmentCount = 7;
constexpr std::size_t kDigitCount = 2;

void configure();
void setNumber(uint8_t value, bool enabled);
void update(uint32_t nowMs);

}
