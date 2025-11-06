# UART Test Example

This directory contains a simple example program that demonstrates UART output on the LP-MSPM0L2228 QEMU emulation.

## Prerequisites

You need the ARM GCC toolchain installed:

```bash
# On Ubuntu/Debian
sudo apt-get install gcc-arm-none-eabi

# On macOS with Homebrew
brew install arm-none-eabi-gcc

# Or download from: https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm
```

## Building

Simply run `make`:

```bash
make
```

This will create:
- `uart_test.elf` - ELF executable
- `uart_test.bin` - Raw binary
- `uart_test.hex` - Intel HEX format

## Running

### Quick Run

```bash
make run
```

This will build and run the example in QEMU.

### Manual Run

```bash
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel uart_test.bin
```

Or with the ELF file:

```bash
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel uart_test.elf
```

### Expected Output

You should see output like:

```
======================================
  TI LP-MSPM0L2228 QEMU Emulation
======================================

UART Test Program
Cortex-M0+ @ 32MHz
Flash: 256KB, SRAM: 32KB

Counter: 0
Counter: 1
Counter: 2
...
```

Press `Ctrl-A` then `X` to exit QEMU (or `Ctrl-C` if that doesn't work).

## Debugging with GDB

Start QEMU with GDB server:

```bash
make debug
```

Or manually:

```bash
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel uart_test.elf -s -S
```

In another terminal, start GDB:

```bash
arm-none-eabi-gdb uart_test.elf

# In GDB:
(gdb) target remote :1234
(gdb) load
(gdb) break main
(gdb) continue
```

## Understanding the Code

### uart_test.c

The example demonstrates:
1. **UART Initialization** - Enables UART with TX/RX
2. **UART Output Functions** - `uart_putc()` and `uart_puts()`
3. **Integer Printing** - `uart_puti()` converts integers to strings
4. **Main Loop** - Prints a counter value periodically

### linker.ld

The linker script defines:
- Memory regions (Flash at 0x00000000, SRAM at 0x20000000)
- Section placement (.vectors, .text, .data, .bss)
- Stack location (top of SRAM)

### Vector Table

The minimal vector table includes:
- Initial stack pointer (0x20008000 - top of 32KB SRAM)
- Reset handler (entry point)

## Customization

### Changing the Message

Edit the strings in `uart_test.c`:

```c
uart_puts("Your custom message here\r\n");
```

### Adjusting the Counter Speed

Modify the delay parameter:

```c
delay(1000000);  // Increase for slower, decrease for faster
```

### Adding More Functionality

You can extend the example to:
- Read from UART (check UART_RXDATA register)
- Toggle LEDs (when GPIO is implemented)
- Use timers (when timer peripherals are added)

## File Structure

```
examples/
├── uart_test.c     - Main test program
├── linker.ld       - Linker script for MSPM0L2228
├── Makefile        - Build system
└── README.md       - This file
```

## Troubleshooting

### "arm-none-eabi-gcc: command not found"

Install the ARM GCC toolchain (see Prerequisites above).

### "qemu-system-arm: unknown machine type 'lp-mspm0l2228'"

Make sure you've built QEMU with the LP-MSPM0L2228 machine support integrated. See the main README.md for build instructions.

### No Output Visible

Make sure you're using the `-nographic` flag with QEMU. Without it, UART output might go to a separate serial console window.

## Further Reading

- See the main README.md for more details on the QEMU emulation
- Check `hw/char/mspm0_uart.c` for UART peripheral implementation
- Refer to TI MSPM0L2228 datasheet for actual hardware details
