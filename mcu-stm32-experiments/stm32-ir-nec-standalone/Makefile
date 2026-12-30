# GNU Make build (optional; build.ps1 is the recommended path on Windows)
CROSS   ?= arm-none-eabi-
CC      := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE    := $(CROSS)size

BUILD   := build
TARGET  := $(BUILD)/stm32_ir_nec
OBJS    := $(BUILD)/main.o $(BUILD)/startup.o

CFLAGS  := -mcpu=cortex-m3 -mthumb -O2 -g3 -Wall -Wextra \
           -ffreestanding -fno-unwind-tables -fno-asynchronous-unwind-tables \
           -ffunction-sections -fdata-sections -Iinc
LDFLAGS := -T linker/stm32f103c8.ld -nostdlib \
           -Wl,--gc-sections -Wl,-Map=$(TARGET).map
LDLIBS  := -lgcc

.PHONY: all clean

all: $(TARGET).hex

$(BUILD):
	powershell -NoProfile -Command "New-Item -ItemType Directory -Force -Path '$(BUILD)' | Out-Null"

$(BUILD)/main.o: src/main.c inc/stm32f103_min.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/startup.o: startup/startup_stm32f103.s | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) linker/stm32f103c8.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)
	$(SIZE) $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@
	$(OBJCOPY) -O binary $< $(TARGET).bin

clean:
	powershell -NoProfile -Command "Remove-Item -Recurse -Force '$(BUILD)' -ErrorAction SilentlyContinue"
