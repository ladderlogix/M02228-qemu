# TI LP-MSPM0L2228 QEMU Emulation

This repository contains QEMU emulation support for the Texas Instruments LP-MSPM0L2228 LaunchPad development board, which features the MSPM0L2228 microcontroller with an ARM Cortex-M0+ core.

## Board Specifications

- **MCU**: TI MSPM0L2228
- **Core**: ARM Cortex-M0+ @ 32MHz
- **Flash**: 256KB
- **SRAM**: 32KB
- **Peripherals**: 2x UART, ADC, Comparator, LCD Controller, I2C, and more

## Features

This QEMU emulation provides:
- ARM Cortex-M0+ CPU emulation
- 256KB Flash memory at 0x00000000
- 32KB SRAM at 0x20000000
- 2x UART peripherals with serial console support
- Stub implementations for other peripherals (ADC, Comparator, LCD)

## Building

### Prerequisites

You need QEMU source code to build this emulation. You can get it from:
```bash
git clone https://gitlab.com/qemu-project/qemu.git
cd qemu
git checkout v8.2.0  # or your preferred version
```

### Integration Steps

1. **Copy files to QEMU source tree**:
   ```bash
   make copy-files QEMU_SRC=/path/to/qemu
   ```

2. **Integrate build configuration** (manual step):

   Add the following to your QEMU source tree:

   **In `qemu/hw/arm/Kconfig`**, add:
   ```
   config MSPM0L2228
       bool
       default y if TCG && ARM
       depends on ARM
       select ARMV7M
       select MSPM0
   ```

   **In `qemu/hw/char/Kconfig`**, add:
   ```
   config MSPM0
       bool
   ```

   **In `qemu/hw/arm/meson.build`**, add to the `arm_ss.add()` section:
   ```meson
   arm_ss.add(when: 'CONFIG_MSPM0L2228', if_true: files(
     'mspm0l2228_soc.c',
     'lp_mspm0l2228.c'
   ))
   ```

   **In `qemu/hw/char/meson.build`**, add:
   ```meson
   arm_ss.add(when: 'CONFIG_MSPM0', if_true: files('mspm0_uart.c'))
   ```

3. **Build QEMU**:
   ```bash
   cd /path/to/qemu
   mkdir build
   cd build
   ../configure --target-list=arm-softmmu
   make -j$(nproc)
   ```

## Usage

### Running the Emulation

Once built, you can run the LP-MSPM0L2228 emulation with:

```bash
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel your_firmware.bin
```

Or with an ELF file:

```bash
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel your_firmware.elf
```

### UART Output

The emulation includes UART0 connected to the QEMU serial console. Use the `-serial` option to redirect UART output:

```bash
# UART to stdout
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel firmware.bin

# UART to a file
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel firmware.bin -serial file:uart_output.txt

# UART to TCP socket
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel firmware.bin -serial tcp::4444,server,nowait
```

### Example: Simple Test Program

Here's a minimal test program to verify UART output:

```c
#include <stdint.h>

#define UART0_BASE    0x40108000
#define UART_TXDATA   (*(volatile uint32_t *)(UART0_BASE + 0x0004))
#define UART_STAT     (*(volatile uint32_t *)(UART0_BASE + 0x0008))
#define UART_CTL0     (*(volatile uint32_t *)(UART0_BASE + 0x000C))

void uart_init(void) {
    UART_CTL0 = 0x301;  // Enable UART, TX, RX
}

void uart_putc(char c) {
    UART_TXDATA = c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

int main(void) {
    uart_init();
    uart_puts("Hello from LP-MSPM0L2228!\n");

    while (1) {
        // Main loop
    }

    return 0;
}
```

Compile with ARM GCC:

```bash
arm-none-eabi-gcc -mcpu=cortex-m0plus -mthumb -nostdlib -T linker.ld -o test.elf test.c
arm-none-eabi-objcopy -O binary test.elf test.bin
```

### Debugging

You can use GDB for debugging:

```bash
# In one terminal, start QEMU with GDB server
qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel firmware.elf -s -S

# In another terminal, connect with GDB
arm-none-eabi-gdb firmware.elf
(gdb) target remote :1234
(gdb) continue
```

## Memory Map

| Region       | Base Address | Size   | Description           |
|--------------|--------------|--------|-----------------------|
| Flash        | 0x00000000   | 256KB  | Program memory        |
| SRAM         | 0x20000000   | 32KB   | Data memory           |
| Peripherals  | 0x40000000   | -      | Memory-mapped I/O     |
| UART0        | 0x40108000   | 4KB    | UART 0 registers      |
| UART1        | 0x40109000   | 4KB    | UART 1 registers      |
| ADC          | 0x40004000   | 4KB    | ADC (stub)            |
| Comparator   | 0x40005000   | 4KB    | Comparator (stub)     |
| LCD          | 0x40090000   | 4KB    | LCD Controller (stub) |

## UART Register Map

The MSPM0 UART implementation includes the following registers:

| Offset | Register | Description                    |
|--------|----------|--------------------------------|
| 0x0000 | RXDATA   | Receive Data Register          |
| 0x0004 | TXDATA   | Transmit Data Register         |
| 0x0008 | STAT     | Status Register                |
| 0x000C | CTL0     | Control Register 0             |
| 0x0010 | LCRH     | Line Control Register          |
| 0x0014 | IBRD     | Integer Baud Rate Divisor      |
| 0x0018 | FBRD     | Fractional Baud Rate Divisor   |
| 0x001C | IFLS     | Interrupt FIFO Level Select    |
| 0x0020 | IMSC     | Interrupt Mask Set/Clear       |
| 0x0024 | RIS      | Raw Interrupt Status           |
| 0x0028 | MIS      | Masked Interrupt Status        |
| 0x002C | ICR      | Interrupt Clear Register       |

### Key Control Bits (CTL0)

- Bit 0: UARTEN - UART Enable
- Bit 8: TXE - Transmit Enable
- Bit 9: RXE - Receive Enable

### Status Register Bits (STAT)

- Bit 3: BUSY - UART Busy
- Bit 4: RXFE - RX FIFO Empty
- Bit 5: TXFF - TX FIFO Full
- Bit 6: RXFF - RX FIFO Full
- Bit 7: TXFE - TX FIFO Empty

## Limitations

This is a basic emulation with the following limitations:

1. **Peripheral Stubs**: ADC, Comparator, LCD, I2C, and other peripherals are not fully implemented (only memory-mapped stubs)
2. **Clock Configuration**: Clock tree is simplified; all peripherals assume 32MHz operation
3. **DMA**: No DMA support currently
4. **Interrupts**: Limited interrupt support (UART interrupts work)
5. **Power Management**: No low-power mode emulation
6. **GPIO**: No GPIO implementation yet
7. **Timers**: Timer peripherals not implemented

## Development

### File Structure

```
.
├── hw/
│   ├── arm/
│   │   ├── mspm0l2228_soc.c          # SoC implementation
│   │   ├── lp_mspm0l2228.c           # Board/machine definition
│   │   ├── Kconfig                    # Build configuration
│   │   └── meson.build                # Meson build file
│   └── char/
│       ├── mspm0_uart.c               # UART peripheral
│       ├── Kconfig                    # Build configuration
│       └── meson.build                # Meson build file
├── include/
│   └── hw/
│       ├── arm/
│       │   └── mspm0l2228_soc.h      # SoC header
│       └── char/
│           └── mspm0_uart.h           # UART header
├── Makefile                           # Build helper
└── README.md                          # This file
```

### Adding New Peripherals

To add a new peripheral:

1. Create header in `include/hw/<category>/`
2. Create implementation in `hw/<category>/`
3. Add device to SoC in `hw/arm/mspm0l2228_soc.c`
4. Update memory map documentation

### Testing

You can test the UART output with a simple "Hello World" program. The UART0 is automatically connected to the QEMU serial console when using `-nographic`.

## Resources

- [TI LP-MSPM0L2228 Product Page](https://www.ti.com/tool/LP-MSPM0L2228)
- [MSPM0L2228 Datasheet](https://www.ti.com/product/MSPM0L2228)
- [QEMU Documentation](https://www.qemu.org/docs/master/)
- [ARM Cortex-M0+ Documentation](https://developer.arm.com/Processors/Cortex-M0-Plus)

## License

This code is provided under the MIT License. See the file headers for details.

## Contributing

Contributions are welcome! Areas that need improvement:
- GPIO implementation
- Timer peripherals
- ADC emulation
- I2C support
- DMA support
- More complete interrupt controller
- Power management features

## Support

For issues and questions, please open an issue on the project repository.
