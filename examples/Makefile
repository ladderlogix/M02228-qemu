# Makefile for building UART test example
# Requires ARM GCC toolchain

# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
OBJDUMP = $(PREFIX)objdump
SIZE = $(PREFIX)size

# Target
TARGET = uart_test

# Flags
CFLAGS = -mcpu=cortex-m0plus -mthumb -mfloat-abi=soft
CFLAGS += -Wall -O2 -g
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -nostdlib -nostartfiles

LDFLAGS = -T linker.ld
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(TARGET).map

# Files
SRCS = uart_test.c
OBJS = $(SRCS:.c=.o)

# Build rules
all: $(TARGET).elf $(TARGET).bin $(TARGET).hex
	@echo "Build complete!"
	@$(SIZE) $(TARGET).elf

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

disasm: $(TARGET).elf
	$(OBJDUMP) -D $< > $(TARGET).dis

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).hex $(TARGET).map $(TARGET).dis

# QEMU testing
run: $(TARGET).bin
	qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel $(TARGET).bin

debug: $(TARGET).elf
	qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel $(TARGET).elf -s -S

.PHONY: all clean run debug disasm
