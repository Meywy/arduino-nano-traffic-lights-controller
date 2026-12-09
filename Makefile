FQBN ?= arduino:avr:nano:cpu=atmega328
PORT ?= /dev/ttyUSB0
SHIMS := $(abspath ./common)
INC := $(abspath ./include)
SRC_DIR := $(abspath ./src)
BUILD_DIR := $(abspath ./build)
SKETCH_YAML := $(abspath ./sketch.yaml)

EXTRA_FLAGS := -I$(SRC_DIR) -I$(INC) -I$(SHIMS) -std=gnu++17 -Wall -Wextra

.PHONY: all build upload clean rebuild

all: build

build:
	arduino-cli compile \
		--config-file $(SKETCH_YAML) \
		--fqbn $(FQBN) \
		--build-path $(BUILD_DIR) \
		--build-property "compiler.cpp.extra_flags=$(EXTRA_FLAGS)" \
		$(SRC_DIR)

upload: build
	arduino-cli upload \
		--config-file $(SKETCH_YAML) \
		--fqbn $(FQBN) \
		--port $(PORT) \
		--build-path $(BUILD_DIR) \
		$(SRC_DIR)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

rebuild: clean all
