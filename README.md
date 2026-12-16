# Traffic

Traffic light controller for Arduino Nano.

Cycles red, yellow, and green LEDs in a fixed sequence. A pedestrian button
requests a crossing: traffic holds on red, the walk signal turns green, then
the normal cycle resumes.

## Day/night mode

A photoresistor on A5 (PC5, digital pin 19) selects the mode automatically:

- **Day**: the normal red/yellow/green cycle.
- **Night**: the main lights blink yellow, the pedestrian signal stays red.
  Pressing the button keeps the yellow blink for a 1.5 s clearance delay, then
  main goes red and the usual walk phase runs (green, countdown, buzzer).

The ADC thresholds live in `src/photoresistor.cpp` (`kNightBelow`,
`kDayAbove`). If the divider is wired so the reading is high in the dark, set
`kLightIsHighInDay` to `false`.

The firmware prints nothing over serial, so tune the band by observation: the
mode flips to night once the smoothed reading has stayed below `kNightBelow` for
20 samples (about 1 s), and back to day above `kDayAbove`. Keep a gap between the
two values so the mode does not oscillate at the boundary.

