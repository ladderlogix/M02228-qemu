# Quick Start Guide

This guide will help you get up and running with the LP-MSPM0L2228 QEMU emulation quickly.

## What You'll Need

1. **QEMU Source Code**
   ```bash
   git clone https://gitlab.com/qemu-project/qemu.git
   cd qemu
   git checkout v8.2.0
   ```

2. **ARM GCC Toolchain** (for building test programs)
   ```bash
   # Ubuntu/Debian
   sudo apt-get install gcc-arm-none-eabi

   # macOS
   brew install arm-none-eabi-gcc
   ```

3. **Build Dependencies for QEMU**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install git libglib2.0-dev libfdt-dev libpixman-1-dev zlib1g-dev ninja-build

   # macOS
   brew install glib pixman ninja
   ```

## Step-by-Step Setup

### 1. Clone This Repository

```bash
git clone <this-repo-url>
cd M02228-qemu
```

### 2. Copy Files to QEMU Source

```bash
# Set QEMU_SRC to your QEMU directory
export QEMU_SRC=/path/to/qemu

# Copy the emulation files
make copy-files QEMU_SRC=$QEMU_SRC
```

### 3. Integrate Build Configuration

You need to manually add a few lines to QEMU's build files:

**Edit `$QEMU_SRC/hw/arm/Kconfig`** - Add at the end:
```
config MSPM0L2228
    bool
    default y if TCG && ARM
    depends on ARM
    select ARMV7M
    select MSPM0
```

**Edit `$QEMU_SRC/hw/char/Kconfig`** - Add at the end:
```
config MSPM0
    bool
```

**Edit `$QEMU_SRC/hw/arm/meson.build`** - Add this block:
```meson
arm_ss.add(when: 'CONFIG_MSPM0L2228', if_true: files(
  'mspm0l2228_soc.c',
  'lp_mspm0l2228.c'
))
```

**Edit `$QEMU_SRC/hw/char/meson.build`** - Add this line:
```meson
arm_ss.add(when: 'CONFIG_MSPM0', if_true: files('mspm0_uart.c'))
```

### 4. Build QEMU

```bash
cd $QEMU_SRC
mkdir build
cd build
../configure --target-list=arm-softmmu
make -j$(nproc)
```

This will take several minutes. When done, you'll have `qemu-system-arm` in `$QEMU_SRC/build/`.

### 5. Test the Emulation

#### Option A: Run the Example Program

```bash
cd /path/to/M02228-qemu/examples
make
$QEMU_SRC/build/qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel uart_test.bin
```

You should see:
```
======================================
  TI LP-MSPM0L2228 QEMU Emulation
======================================

UART Test Program
Cortex-M0+ @ 32MHz
Flash: 256KB, SRAM: 32KB

Counter: 0
Counter: 1
...
```

Press **Ctrl-A** then **X** to exit QEMU.

#### Option B: Test with Your Own Firmware

```bash
$QEMU_SRC/build/qemu-system-arm -machine lp-mspm0l2228 -nographic -kernel your_firmware.bin
```

## What's Included

This emulation provides:

- **CPU**: ARM Cortex-M0+ (via QEMU's ARM v7-M emulation)
- **Memory**: 256KB Flash + 32KB SRAM
- **UART**: 2 UART peripherals (UART0 connected to console)
- **Stubs**: ADC, Comparator, LCD (memory-mapped but not functional)

## Memory Map Quick Reference

| Address      | Size  | Description |
|--------------|-------|-------------|
| 0x00000000   | 256KB | Flash       |
| 0x20000000   | 32KB  | SRAM        |
| 0x40108000   | 4KB   | UART0       |
| 0x40109000   | 4KB   | UART1       |

## Common Issues

### "unknown machine type 'lp-mspm0l2228'"

You didn't integrate the build configuration correctly. Double-check step 3 above.

### "arm-none-eabi-gcc: command not found"

Install the ARM GCC toolchain (see "What You'll Need" above).

### UART output not visible

Make sure you use the `-nographic` flag when running QEMU.

### Build errors in QEMU

Make sure you have all build dependencies installed. See "What You'll Need" section.

## Next Steps

1. **Explore the Examples**: Check out `examples/` for the UART test program
2. **Read the Documentation**: See `README.md` for detailed information
3. **Add Peripherals**: Extend the emulation with GPIO, timers, etc.
4. **Port Your Code**: Try running your LP-MSPM0L2228 firmware in the emulator

## Getting Help

- Check the main `README.md` for detailed documentation
- Review the `examples/README.md` for example code help
- Refer to [QEMU Documentation](https://www.qemu.org/docs/master/)
- Refer to [TI MSPM0L2228 Documentation](https://www.ti.com/product/MSPM0L2228)

## Summary Commands

```bash
# 1. Clone and setup
git clone <this-repo-url>
cd M02228-qemu
export QEMU_SRC=/path/to/qemu

# 2. Copy files
make copy-files QEMU_SRC=$QEMU_SRC

# 3. Edit QEMU build files (see step 3 above)

# 4. Build QEMU
cd $QEMU_SRC/build
../configure --target-list=arm-softmmu
make -j$(nproc)

# 5. Test
cd /path/to/M02228-qemu/examples
make run
```

Happy emulating!
