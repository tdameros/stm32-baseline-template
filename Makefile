# Root orchestrator: dispatches to the CMake project of the selected board.
# Each board under boards/<name>/ is an untouched, self-contained
# CubeIDE/CubeMX CMake export (its own CMakeLists.txt, CMakePresets.json,
# toolchain file). This Makefile never edits those files; it only invokes
# them with the right working directory and preset.
#
# Usage:
#   make build                              # BOARD=nucleo_f401re CONFIG=Debug
#   make BOARD=nucleo_f401re CONFIG=Release build
#   make flash
#   make size
#   make clean

BOARD  ?= nucleo_f401re
CONFIG ?= Debug

BOARD_DIR := boards/$(BOARD)
BUILD_DIR := $(BOARD_DIR)/build/$(CONFIG)

ELF = $(firstword $(wildcard $(BUILD_DIR)/*.elf))
BIN := $(BUILD_DIR)/firmware.bin

FLASH_ORIGIN ?= 0x08000000

.DEFAULT_GOAL := build
.PHONY: build clean flash size

build:
	cd $(BOARD_DIR) && cmake --preset $(CONFIG)
	cd $(BOARD_DIR) && cmake --build --preset $(CONFIG)

clean:
	rm -rf $(BOARD_DIR)/build

size: build
	@if [ -z "$(ELF)" ]; then echo "No .elf found in $(BUILD_DIR)"; exit 1; fi
	arm-none-eabi-size $(ELF)

flash: build
	@if [ -z "$(ELF)" ]; then echo "No .elf found in $(BUILD_DIR)"; exit 1; fi
	arm-none-eabi-objcopy -O binary $(ELF) $(BIN)
	st-flash write $(BIN) $(FLASH_ORIGIN)
