# Usage: make CMSIS_DEVICE=<path to cmsis_device_f1> CMSIS_CORE=<path to CMSIS/Core>
CMSIS_DEVICE ?= ../cmsis_device_f1
CMSIS_CORE   ?= ../CMSIS_5/CMSIS/Core

CC     := arm-none-eabi-gcc
CPU    := -mcpu=cortex-m3 -mthumb
CFLAGS := $(CPU) -DSTM32F103xB -std=c11 -Os -g -Wall -Wextra -Werror \
          -ffunction-sections -fdata-sections \
          -IInc -I$(CMSIS_DEVICE)/Include -I$(CMSIS_CORE)/Include
LDFLAGS := $(CPU) -TSTM32F103C8TX_FLASH.ld --specs=nosys.specs --specs=nano.specs -Wl,--gc-sections
SRCS   := Src/main.c Src/lcd.c Src/systeminit.c Src/syscalls.c Src/sysmem.c

all: build/lcd.elf

build/lcd.elf: $(SRCS) Startup/startup_stm32f103c8tx.s $(wildcard Inc/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(filter %.c %.s,$^) $(LDFLAGS) -o $@
	arm-none-eabi-size $@

flash: build/lcd.elf
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program $< verify reset exit"

clean:
	rm -rf build

.PHONY: all flash clean
