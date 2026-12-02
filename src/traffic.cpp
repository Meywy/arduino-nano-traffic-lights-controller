#include <Arduino.h>

#include "hardware.hpp"
#include "sequence.hpp"

void setup() {
  traffic::configurePins();
}

void loop() {
  traffic::runSequence();
}
