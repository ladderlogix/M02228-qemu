# Simple Makefile for building MSPM0L2228 QEMU machine
# This assumes you have QEMU source code available

QEMU_SRC ?= $(HOME)/qemu
BUILD_DIR ?= build

.PHONY: all install clean help copy-files

help:
	@echo "MSPM0L2228 QEMU Machine Build System"
	@echo ""
	@echo "Usage:"
	@echo "  make copy-files QEMU_SRC=/path/to/qemu   - Copy files to QEMU source tree"
	@echo "  make help                                 - Show this help message"
	@echo ""
	@echo "After copying files, you need to:"
	@echo "  1. cd to your QEMU source directory"
	@echo "  2. Run: ./configure --target-list=arm-softmmu"
	@echo "  3. Run: make"
	@echo ""
	@echo "Environment Variables:"
	@echo "  QEMU_SRC    - Path to QEMU source code (default: ~/qemu)"

copy-files:
	@if [ ! -d "$(QEMU_SRC)" ]; then \
		echo "Error: QEMU source directory not found at $(QEMU_SRC)"; \
		echo "Please set QEMU_SRC to your QEMU source directory"; \
		exit 1; \
	fi
	@echo "Copying MSPM0L2228 files to $(QEMU_SRC)..."
	@mkdir -p $(QEMU_SRC)/include/hw/arm
	@mkdir -p $(QEMU_SRC)/include/hw/char
	@mkdir -p $(QEMU_SRC)/hw/arm
	@mkdir -p $(QEMU_SRC)/hw/char
	@cp include/hw/arm/mspm0l2228_soc.h $(QEMU_SRC)/include/hw/arm/
	@cp include/hw/char/mspm0_uart.h $(QEMU_SRC)/include/hw/char/
	@cp hw/arm/mspm0l2228_soc.c $(QEMU_SRC)/hw/arm/
	@cp hw/arm/lp_mspm0l2228.c $(QEMU_SRC)/hw/arm/
	@cp hw/char/mspm0_uart.c $(QEMU_SRC)/hw/char/
	@echo "Files copied successfully!"
	@echo ""
	@echo "NOTE: You need to manually integrate the build configuration:"
	@echo "  1. Add entries from hw/arm/Kconfig to $(QEMU_SRC)/hw/arm/Kconfig"
	@echo "  2. Add entries from hw/char/Kconfig to $(QEMU_SRC)/hw/char/Kconfig"
	@echo "  3. Add entries from hw/arm/meson.build to $(QEMU_SRC)/hw/arm/meson.build"
	@echo "  4. Add entries from hw/char/meson.build to $(QEMU_SRC)/hw/char/meson.build"

clean:
	@rm -rf $(BUILD_DIR)
	@echo "Cleaned build directory"
