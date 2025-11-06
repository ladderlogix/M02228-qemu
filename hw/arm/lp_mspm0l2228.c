/*
 * TI LP-MSPM0L2228 LaunchPad
 *
 * Copyright (c) 2025
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include "qemu/osdep.h"
#include "qapi/error.h"
#include "hw/boards.h"
#include "hw/qdev-properties.h"
#include "hw/arm/mspm0l2228_soc.h"
#include "hw/loader.h"
#include "sysemu/sysemu.h"
#include "qemu/error-report.h"

static void lp_mspm0l2228_init(MachineState *machine)
{
    DeviceState *dev;
    MSPM0L2228State *soc;

    /* Create SoC */
    dev = qdev_new(TYPE_MSPM0L2228_SOC);
    object_property_add_child(OBJECT(machine), "soc", OBJECT(dev));
    sysbus_realize_and_unref(SYS_BUS_DEVICE(dev), &error_fatal);

    soc = MSPM0L2228_SOC(dev);

    /* Connect UART0 to serial */
    qdev_connect_chardev(DEVICE(&soc->uart[0]), "chardev", serial_hd(0));

    /* Load kernel/firmware if provided */
    if (machine->kernel_filename) {
        if (!load_elf(machine->kernel_filename, NULL, NULL, NULL,
                      NULL, NULL, NULL, NULL, 0, EM_ARM, 1, 0)) {
            if (load_image_targphys(machine->kernel_filename,
                                    MSPM0L2228_FLASH_BASE,
                                    MSPM0L2228_FLASH_SIZE) < 0) {
                error_report("Could not load kernel '%s'", machine->kernel_filename);
                exit(1);
            }
        }
    }
}

static void lp_mspm0l2228_machine_init(MachineClass *mc)
{
    mc->desc = "TI LP-MSPM0L2228 LaunchPad (Cortex-M0+)";
    mc->init = lp_mspm0l2228_init;
    mc->max_cpus = 1;
    mc->default_cpus = 1;
}

DEFINE_MACHINE("lp-mspm0l2228", lp_mspm0l2228_machine_init)
