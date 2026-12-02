B := arduino:avr:nano:cpu=atmega328
P := /dev/ttyUSB0
SHIMS := $(abspath ./common)
INC := $(abspath ./include)
SRC_DIR := $(abspath ./src)
BUILD_DIR := $(abspath ./build)
SKETCH_YAML := $(SRC_DIR)/sketch.yaml

.PHONY: all upload clean rebuild

all:
	arduino-cli compile --config-file $(SKETCH_YAML) -b $(B) \
		--build-path $(BUILD_DIR) \
		--build-property compiler.cpp.extra_flags="-I$(SRC_DIR) -I$(INC) -I$(SHIMS) -std=gnu++17" $(SRC_DIR)

upload: all
	arduino-cli upload --config-file $(SKETCH_YAML) -b $(B) \
		--build-path $(BUILD_DIR) -p $(P) $(SRC_DIR)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

rebuild: clean all
