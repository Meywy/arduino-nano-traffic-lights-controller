B := arduino:avr:nano:cpu=atmega328
P := /dev/ttyUSB0
SHIMS := $(abspath ../../common)

all:
	arduino-cli compile --config-file $(SHIMS)/sketch.yaml -b $(B) \
		--build-property compiler.cpp.extra_flags="-I. -I$(SHIMS) -std=gnu++17" .

upload: all
	arduino-cli upload --config-file $(SHIMS)/sketch.yaml -b $(B) -p $(P) .
