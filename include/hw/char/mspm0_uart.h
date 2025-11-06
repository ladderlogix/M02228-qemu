/*
 * TI MSPM0 UART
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

#ifndef HW_CHAR_MSPM0_UART_H
#define HW_CHAR_MSPM0_UART_H

#include "hw/sysbus.h"
#include "chardev/char-fe.h"
#include "qom/object.h"

#define TYPE_MSPM0_UART "mspm0-uart"
OBJECT_DECLARE_SIMPLE_TYPE(MSPM0UARTState, MSPM0_UART)

/* UART Registers */
#define MSPM0_UART_RXDATA   0x0000
#define MSPM0_UART_TXDATA   0x0004
#define MSPM0_UART_STAT     0x0008
#define MSPM0_UART_CTL0     0x000C
#define MSPM0_UART_LCRH     0x0010
#define MSPM0_UART_IBRD     0x0014
#define MSPM0_UART_FBRD     0x0018
#define MSPM0_UART_IFLS     0x001C
#define MSPM0_UART_IMSC     0x0020
#define MSPM0_UART_RIS      0x0024
#define MSPM0_UART_MIS      0x0028
#define MSPM0_UART_ICR      0x002C

/* Status Register bits */
#define MSPM0_UART_STAT_TXFE  (1 << 7)  /* TX FIFO Empty */
#define MSPM0_UART_STAT_RXFF  (1 << 6)  /* RX FIFO Full */
#define MSPM0_UART_STAT_TXFF  (1 << 5)  /* TX FIFO Full */
#define MSPM0_UART_STAT_RXFE  (1 << 4)  /* RX FIFO Empty */
#define MSPM0_UART_STAT_BUSY  (1 << 3)  /* UART Busy */

/* Control Register bits */
#define MSPM0_UART_CTL0_UARTEN  (1 << 0)  /* UART Enable */
#define MSPM0_UART_CTL0_TXE     (1 << 8)  /* TX Enable */
#define MSPM0_UART_CTL0_RXE     (1 << 9)  /* RX Enable */

struct MSPM0UARTState {
    /*< private >*/
    SysBusDevice parent_obj;
    /*< public >*/

    MemoryRegion mmio;
    CharBackend chr;
    qemu_irq irq;

    /* Registers */
    uint32_t rxdata;
    uint32_t stat;
    uint32_t ctl0;
    uint32_t lcrh;
    uint32_t ibrd;
    uint32_t fbrd;
    uint32_t ifls;
    uint32_t imsc;
    uint32_t ris;
    uint32_t mis;

    /* FIFO state */
    uint8_t rx_fifo[16];
    uint8_t rx_fifo_len;
};

#endif /* HW_CHAR_MSPM0_UART_H */
