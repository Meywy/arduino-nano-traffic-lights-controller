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
`kLightIsHighInDay` to `false`. To watch the filtered level while tuning:

```sh
make upload PHOTO_DEBUG=1
arduino-cli monitor -p /dev/ttyUSB0 -c baudrate=9600
```

