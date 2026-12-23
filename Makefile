# ==============================================================================
# Car Black Box (PIC16F877A) — Standalone Microchip XC8 Makefile
# ==============================================================================
# Usage:
#   make           - Build firmware Intel HEX image (build/car_black_box.hex)
#   make clean     - Remove generated build artifacts
#   make info      - Print toolchain, MCU, and source configuration
#   make help      - Show available targets
#
# Overrides:
#   make XC8="/opt/microchip/xc8/v2.46/bin/xc8-cc"
#   make MCU=16F877A OPT=-O2
# ==============================================================================

XC8         ?= xc8-cc
MCU         ?= 16F877A
OPT         ?= -O2
TARGET      := car_black_box
BUILD_DIR   := build
OBJ_DIR     := $(BUILD_DIR)/obj

INC_FLAGS   := -Iinclude
CFLAGS      := -mcpu=$(MCU) -std=c99 $(OPT) -Wall $(INC_FLAGS)
LDFLAGS     := -mcpu=$(MCU) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

APP_SRCS    := \
	src/app/main.c \
	src/app/dashboard.c \
	src/app/menu_screen.c \
	src/app/view_log.c \
	src/app/download_log.c \
	src/app/rtc.c \
	src/app/change_password.c \
	src/app/storage.c

DRV_SRCS    := \
	src/drivers/adc.c \
	src/drivers/clcd.c \
	src/drivers/digital_keypad.c \
	src/drivers/ds1307.c \
	src/drivers/external_eeprom.c \
	src/drivers/i2c.c \
	src/drivers/uart.c

SRCS        := $(APP_SRCS) $(DRV_SRCS)
OBJS        := $(patsubst src/%.c,$(OBJ_DIR)/%.p1,$(SRCS))
HEX_FILE    := $(BUILD_DIR)/$(TARGET).hex

ifeq ($(OS),Windows_NT)
  MKDIR_P = if not exist "$(subst /,\,$(patsubst %/,%,$(1)))" mkdir "$(subst /,\,$(patsubst %/,%,$(1)))"
  RM_RF   = if exist "$(subst /,\,$(1))" rmdir /S /Q "$(subst /,\,$(1))"
else
  MKDIR_P = mkdir -p "$(1)"
  RM_RF   = rm -rf "$(1)"
endif

.PHONY: all hex clean info help

all: hex

hex: $(HEX_FILE)

$(HEX_FILE): $(OBJS)
	@$(call MKDIR_P,$(BUILD_DIR))
	$(XC8) $(LDFLAGS) -o $@ $(OBJS)
	@echo "Build complete: $@"

$(OBJ_DIR)/%.p1: src/%.c
	@$(call MKDIR_P,$(dir $@))
	$(XC8) $(CFLAGS) -c $< -o $@

clean:
	@$(call RM_RF,$(BUILD_DIR))
	@echo "Cleaned $(BUILD_DIR)/"

info:
	@echo "Target MCU : PIC$(MCU)"
	@echo "Compiler   : $(XC8)"
	@echo "Flags      : $(CFLAGS)"
	@echo "Output HEX : $(HEX_FILE)"
	@echo "Sources    : $(words $(SRCS)) files"

help:
	@echo "Car Black Box (PIC16F877A) Build Targets:"
	@echo "  make          Build $(HEX_FILE)"
	@echo "  make clean    Remove $(BUILD_DIR)/ artifacts"
	@echo "  make info     Display build configuration"
	@echo "  make help     Show this help message"
