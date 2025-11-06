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

#include "qemu/osdep.h"
#include "hw/char/mspm0_uart.h"
#include "hw/irq.h"
#include "hw/qdev-properties.h"
#include "hw/qdev-properties-system.h"
#include "migration/vmstate.h"
#include "qemu/log.h"
#include "qemu/module.h"

static void mspm0_uart_update_irq(MSPM0UARTState *s)
{
    s->mis = s->ris & s->imsc;
    qemu_set_irq(s->irq, s->mis != 0);
}

static void mspm0_uart_update_status(MSPM0UARTState *s)
{
    s->stat = MSPM0_UART_STAT_TXFE;  /* TX FIFO always empty in this simple model */

    if (s->rx_fifo_len == 0) {
        s->stat |= MSPM0_UART_STAT_RXFE;
    }
    if (s->rx_fifo_len >= sizeof(s->rx_fifo)) {
        s->stat |= MSPM0_UART_STAT_RXFF;
    }
}

static uint64_t mspm0_uart_read(void *opaque, hwaddr offset, unsigned size)
{
    MSPM0UARTState *s = MSPM0_UART(opaque);
    uint64_t r = 0;

    switch (offset) {
    case MSPM0_UART_RXDATA:
        if (s->rx_fifo_len > 0) {
            r = s->rx_fifo[0];
            memmove(s->rx_fifo, s->rx_fifo + 1, --s->rx_fifo_len);
            mspm0_uart_update_status(s);
            mspm0_uart_update_irq(s);
        }
        break;
    case MSPM0_UART_STAT:
        r = s->stat;
        break;
    case MSPM0_UART_CTL0:
        r = s->ctl0;
        break;
    case MSPM0_UART_LCRH:
        r = s->lcrh;
        break;
    case MSPM0_UART_IBRD:
        r = s->ibrd;
        break;
    case MSPM0_UART_FBRD:
        r = s->fbrd;
        break;
    case MSPM0_UART_IFLS:
        r = s->ifls;
        break;
    case MSPM0_UART_IMSC:
        r = s->imsc;
        break;
    case MSPM0_UART_RIS:
        r = s->ris;
        break;
    case MSPM0_UART_MIS:
        r = s->mis;
        break;
    default:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mspm0_uart_read: Bad offset 0x%x\n", (int)offset);
        break;
    }

    return r;
}

static void mspm0_uart_write(void *opaque, hwaddr offset,
                              uint64_t value, unsigned size)
{
    MSPM0UARTState *s = MSPM0_UART(opaque);
    unsigned char ch;

    switch (offset) {
    case MSPM0_UART_TXDATA:
        if (s->ctl0 & MSPM0_UART_CTL0_UARTEN) {
            ch = value;
            qemu_chr_fe_write_all(&s->chr, &ch, 1);
        }
        break;
    case MSPM0_UART_CTL0:
        s->ctl0 = value;
        break;
    case MSPM0_UART_LCRH:
        s->lcrh = value;
        break;
    case MSPM0_UART_IBRD:
        s->ibrd = value;
        break;
    case MSPM0_UART_FBRD:
        s->fbrd = value;
        break;
    case MSPM0_UART_IFLS:
        s->ifls = value;
        break;
    case MSPM0_UART_IMSC:
        s->imsc = value;
        mspm0_uart_update_irq(s);
        break;
    case MSPM0_UART_ICR:
        s->ris &= ~value;
        mspm0_uart_update_irq(s);
        break;
    default:
        qemu_log_mask(LOG_GUEST_ERROR,
                      "mspm0_uart_write: Bad offset 0x%x\n", (int)offset);
        break;
    }
}

static const MemoryRegionOps mspm0_uart_ops = {
    .read = mspm0_uart_read,
    .write = mspm0_uart_write,
    .endianness = DEVICE_NATIVE_ENDIAN,
    .valid = {
        .min_access_size = 4,
        .max_access_size = 4,
    },
};

static int mspm0_uart_can_receive(void *opaque)
{
    MSPM0UARTState *s = MSPM0_UART(opaque);
    return sizeof(s->rx_fifo) - s->rx_fifo_len;
}

static void mspm0_uart_receive(void *opaque, const uint8_t *buf, int size)
{
    MSPM0UARTState *s = MSPM0_UART(opaque);
    int i;

    for (i = 0; i < size && s->rx_fifo_len < sizeof(s->rx_fifo); i++) {
        s->rx_fifo[s->rx_fifo_len++] = buf[i];
    }

    mspm0_uart_update_status(s);
    s->ris |= (1 << 4);  /* RX interrupt */
    mspm0_uart_update_irq(s);
}

static void mspm0_uart_reset(DeviceState *dev)
{
    MSPM0UARTState *s = MSPM0_UART(dev);

    s->ctl0 = 0;
    s->lcrh = 0;
    s->ibrd = 0;
    s->fbrd = 0;
    s->ifls = 0x12;  /* Default FIFO levels */
    s->imsc = 0;
    s->ris = 0;
    s->mis = 0;
    s->rx_fifo_len = 0;

    mspm0_uart_update_status(s);
}

static void mspm0_uart_realize(DeviceState *dev, Error **errp)
{
    MSPM0UARTState *s = MSPM0_UART(dev);

    qemu_chr_fe_set_handlers(&s->chr, mspm0_uart_can_receive,
                             mspm0_uart_receive, NULL, NULL,
                             s, NULL, true);
}

static void mspm0_uart_init(Object *obj)
{
    SysBusDevice *sbd = SYS_BUS_DEVICE(obj);
    MSPM0UARTState *s = MSPM0_UART(obj);

    memory_region_init_io(&s->mmio, obj, &mspm0_uart_ops, s,
                          TYPE_MSPM0_UART, 0x1000);
    sysbus_init_mmio(sbd, &s->mmio);
    sysbus_init_irq(sbd, &s->irq);
}

static Property mspm0_uart_properties[] = {
    DEFINE_PROP_CHR("chardev", MSPM0UARTState, chr),
    DEFINE_PROP_END_OF_LIST(),
};

static const VMStateDescription vmstate_mspm0_uart = {
    .name = TYPE_MSPM0_UART,
    .version_id = 1,
    .minimum_version_id = 1,
    .fields = (VMStateField[]) {
        VMSTATE_UINT32(ctl0, MSPM0UARTState),
        VMSTATE_UINT32(lcrh, MSPM0UARTState),
        VMSTATE_UINT32(ibrd, MSPM0UARTState),
        VMSTATE_UINT32(fbrd, MSPM0UARTState),
        VMSTATE_UINT32(ifls, MSPM0UARTState),
        VMSTATE_UINT32(imsc, MSPM0UARTState),
        VMSTATE_UINT32(ris, MSPM0UARTState),
        VMSTATE_UINT32(mis, MSPM0UARTState),
        VMSTATE_UINT8_ARRAY(rx_fifo, MSPM0UARTState, 16),
        VMSTATE_UINT8(rx_fifo_len, MSPM0UARTState),
        VMSTATE_END_OF_LIST()
    }
};

static void mspm0_uart_class_init(ObjectClass *klass, void *data)
{
    DeviceClass *dc = DEVICE_CLASS(klass);

    dc->reset = mspm0_uart_reset;
    dc->realize = mspm0_uart_realize;
    dc->vmsd = &vmstate_mspm0_uart;
    device_class_set_props(dc, mspm0_uart_properties);
}

static const TypeInfo mspm0_uart_info = {
    .name = TYPE_MSPM0_UART,
    .parent = TYPE_SYS_BUS_DEVICE,
    .instance_size = sizeof(MSPM0UARTState),
    .instance_init = mspm0_uart_init,
    .class_init = mspm0_uart_class_init,
};

static void mspm0_uart_register_types(void)
{
    type_register_static(&mspm0_uart_info);
}

type_init(mspm0_uart_register_types)
