/*
 * TI MSPM0L2228 SoC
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
#include "hw/arm/mspm0l2228_soc.h"
#include "hw/qdev-properties.h"
#include "hw/qdev-clock.h"
#include "hw/misc/unimp.h"
#include "sysemu/sysemu.h"

static void mspm0l2228_soc_init(Object *obj)
{
    MSPM0L2228State *s = MSPM0L2228_SOC(obj);
    int i;

    object_initialize_child(obj, "armv7m", &s->armv7m, TYPE_ARMV7M);

    for (i = 0; i < MSPM0L2228_NUM_UARTS; i++) {
        object_initialize_child(obj, "uart[*]", &s->uart[i], TYPE_MSPM0_UART);
    }
}

static void mspm0l2228_soc_realize(DeviceState *dev_soc, Error **errp)
{
    MSPM0L2228State *s = MSPM0L2228_SOC(dev_soc);
    DeviceState *dev;
    SysBusDevice *busdev;
    int i;

    /* Flash and SRAM */
    memory_region_init_rom(&s->flash, OBJECT(dev_soc), "mspm0l2228.flash",
                           MSPM0L2228_FLASH_SIZE, &error_fatal);
    memory_region_add_subregion(get_system_memory(), MSPM0L2228_FLASH_BASE,
                                &s->flash);

    memory_region_init_ram(&s->sram, OBJECT(dev_soc), "mspm0l2228.sram",
                           MSPM0L2228_SRAM_SIZE, &error_fatal);
    memory_region_add_subregion(get_system_memory(), MSPM0L2228_SRAM_BASE,
                                &s->sram);

    /* ARM Cortex-M0+ */
    dev = DEVICE(&s->armv7m);
    qdev_prop_set_uint32(dev, "num-irq", 32);
    qdev_prop_set_string(dev, "cpu-type", ARM_CPU_TYPE_NAME("cortex-m0"));
    qdev_prop_set_uint32(dev, "num-prio-bits", 2);
    object_property_set_link(OBJECT(&s->armv7m), "memory",
                             OBJECT(get_system_memory()), &error_abort);
    if (!sysbus_realize(SYS_BUS_DEVICE(&s->armv7m), errp)) {
        return;
    }

    /* UARTs */
    const hwaddr uart_addr[MSPM0L2228_NUM_UARTS] = {
        MSPM0L2228_UART0_BASE,
        MSPM0L2228_UART1_BASE
    };
    const int uart_irq[MSPM0L2228_NUM_UARTS] = {
        MSPM0L2228_UART0_IRQ,
        MSPM0L2228_UART1_IRQ
    };

    for (i = 0; i < MSPM0L2228_NUM_UARTS; i++) {
        dev = DEVICE(&s->uart[i]);
        if (!sysbus_realize(SYS_BUS_DEVICE(dev), errp)) {
            return;
        }
        busdev = SYS_BUS_DEVICE(dev);
        sysbus_mmio_map(busdev, 0, uart_addr[i]);
        sysbus_connect_irq(busdev, 0, qdev_get_gpio_in(DEVICE(&s->armv7m), uart_irq[i]));
    }

    /* Unimplemented peripherals */
    create_unimplemented_device("mspm0l2228.adc", 0x40004000, 0x1000);
    create_unimplemented_device("mspm0l2228.comp", 0x40005000, 0x1000);
    create_unimplemented_device("mspm0l2228.lcd", 0x40090000, 0x1000);
}

static Property mspm0l2228_soc_properties[] = {
    DEFINE_PROP_UINT32("sysclk-frq", MSPM0L2228State, sysclk_frq, 32000000),
    DEFINE_PROP_END_OF_LIST(),
};

static void mspm0l2228_soc_class_init(ObjectClass *klass, void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->realize = mspm0l2228_soc_realize;
    device_class_set_props(dc, mspm0l2228_soc_properties);
}

static const TypeInfo mspm0l2228_soc_info = {
    .name = TYPE_MSPM0L2228_SOC,
    .parent = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(MSPM0L2228State),
    .instance_init = mspm0l2228_soc_init,
    .class_init = mspm0l2228_soc_class_init,
};

static void mspm0l2228_soc_types(void)
{
    type_register_static(&mspm0l2228_soc_info);
}

type_init(mspm0l2228_soc_types)
