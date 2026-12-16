FQBN ?= arduino:avr:nano:cpu=atmega328
PORT ?= /dev/ttyUSB0
SHIMS := $(abspath ./common)
INC := $(abspath ./include)
SRC_DIR := $(abspath ./src)
BUILD_DIR := $(abspath ./build)
SKETCH_YAML := $(abspath ./sketch.yaml)

EXTRA_FLAGS := -I$(SRC_DIR) -I$(INC) -I$(SHIMS) -std=gnu++17 -Wall -Wextra

# Set PHOTO_DEBUG=1 to stream the filtered light level and mode over serial.
ifeq ($(PHOTO_DEBUG),1)
EXTRA_FLAGS += -DPHOTORESISTOR_DEBUG
endif

HOST_CXX ?= clang++
HOST_TEST_BIN := $(abspath ./build/host/day_night_test)
HOST_TEST_SOURCES := \
	$(SRC_DIR)/sequence.cpp \
	$(SRC_DIR)/crosswalk.cpp \
	$(SRC_DIR)/hardware.cpp \
	$(SRC_DIR)/display.cpp \
	$(SRC_DIR)/photoresistor.cpp \
	$(abspath ./test/host/day_night_test.cpp)

.PHONY: all build upload clean rebuild test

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

test:
	mkdir -p $(abspath ./build/host)
	$(HOST_CXX) -std=c++17 -Wall -Wextra -Werror \
		-I$(abspath ./test/host/fake_arduino) -I$(INC) \
		$(HOST_TEST_SOURCES) -o $(HOST_TEST_BIN)
	$(HOST_TEST_BIN)

clean:
	rm -rf $(BUILD_DIR) compile_commands.json

rebuild: clean all
