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

#ifndef HW_ARM_MSPM0L2228_SOC_H
#define HW_ARM_MSPM0L2228_SOC_H

#include "hw/arm/armv7m.h"
#include "hw/char/mspm0_uart.h"
#include "qom/object.h"

#define TYPE_MSPM0L2228_SOC "mspm0l2228-soc"
OBJECT_DECLARE_SIMPLE_TYPE(MSPM0L2228State, MSPM0L2228_SOC)

/* MSPM0L2228 SoC */
#define MSPM0L2228_FLASH_SIZE    (256 * 1024)
#define MSPM0L2228_SRAM_SIZE     (32 * 1024)
#define MSPM0L2228_NUM_UARTS     2

/* Memory map */
#define MSPM0L2228_FLASH_BASE    0x00000000
#define MSPM0L2228_SRAM_BASE     0x20000000
#define MSPM0L2228_PERIPH_BASE   0x40000000

/* UART base addresses */
#define MSPM0L2228_UART0_BASE    0x40108000
#define MSPM0L2228_UART1_BASE    0x40109000

/* IRQ numbers */
#define MSPM0L2228_UART0_IRQ     15
#define MSPM0L2228_UART1_IRQ     16

struct MSPM0L2228State {
    /*< private >*/
    SysBusDevice parent_obj;
    /*< public >*/

    ARMv7MState armv7m;
    MSPM0UARTState uart[MSPM0L2228_NUM_UARTS];

    MemoryRegion flash;
    MemoryRegion sram;

    uint32_t sysclk_frq;
};

#endif /* HW_ARM_MSPM0L2228_SOC_H */
