#include <Arduino.h>

#include "display.hpp"
#include "hardware.hpp"
#include "sequence.hpp"

void setup() {
  traffic::configurePins();
  display::configure();
}

void loop() {
  traffic::runSequence();
  display::update(millis());
}
