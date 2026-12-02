#include "hardware.hpp"
#include "sequence.hpp"
#include <Arduino.h>

void setup() {
  traffic::configurePins(); 
}

void loop() {
  traffic::runSequence();
}
