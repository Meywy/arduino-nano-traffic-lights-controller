#include <Arduino.h>

#include "display.hpp"
#include "hardware.hpp"
#include "photoresistor.hpp"
#include "sequence.hpp"

void setup() {
  traffic::configurePins();
  photoresistor::configure();
  display::configure();
}

void loop() {
  traffic::runSequence();
  display::update(millis());
}
