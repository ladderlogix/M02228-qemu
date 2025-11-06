/*
 * Simple UART Test for LP-MSPM0L2228 QEMU Emulation
 *
 * This program demonstrates UART output on the emulated board.
 */

#include <stdint.h>

/* UART0 Register definitions */
#define UART0_BASE    0x40108000
#define UART_RXDATA   (*(volatile uint32_t *)(UART0_BASE + 0x0000))
#define UART_TXDATA   (*(volatile uint32_t *)(UART0_BASE + 0x0004))
#define UART_STAT     (*(volatile uint32_t *)(UART0_BASE + 0x0008))
#define UART_CTL0     (*(volatile uint32_t *)(UART0_BASE + 0x000C))

/* UART Control bits */
#define UART_CTL0_UARTEN  (1 << 0)  /* UART Enable */
#define UART_CTL0_TXE     (1 << 8)  /* TX Enable */
#define UART_CTL0_RXE     (1 << 9)  /* RX Enable */

/* Initialize UART0 */
void uart_init(void) {
    /* Enable UART, TX, and RX */
    UART_CTL0 = UART_CTL0_UARTEN | UART_CTL0_TXE | UART_CTL0_RXE;
}

/* Send a character via UART */
void uart_putc(char c) {
    UART_TXDATA = c;
}

/* Send a string via UART */
void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s++);
    }
}

/* Convert integer to string and send via UART */
void uart_puti(int num) {
    char buf[12];
    int i = 0;
    int is_negative = 0;

    if (num == 0) {
        uart_putc('0');
        return;
    }

    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }

    if (is_negative) {
        uart_putc('-');
    }

    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

/* Simple delay function */
void delay(uint32_t count) {
    volatile uint32_t i;
    for (i = 0; i < count; i++) {
        __asm__ volatile ("nop");
    }
}

/* Main function */
int main(void) {
    int counter = 0;

    /* Initialize UART */
    uart_init();

    /* Print welcome message */
    uart_puts("\r\n");
    uart_puts("======================================\r\n");
    uart_puts("  TI LP-MSPM0L2228 QEMU Emulation\r\n");
    uart_puts("======================================\r\n");
    uart_puts("\r\n");
    uart_puts("UART Test Program\r\n");
    uart_puts("Cortex-M0+ @ 32MHz\r\n");
    uart_puts("Flash: 256KB, SRAM: 32KB\r\n");
    uart_puts("\r\n");

    /* Print periodic messages */
    while (1) {
        uart_puts("Counter: ");
        uart_puti(counter);
        uart_puts("\r\n");

        counter++;

        /* Delay (adjust based on your needs) */
        delay(1000000);
    }

    return 0;
}

/* Reset handler - entry point */
void Reset_Handler(void) {
    main();
    while(1);  /* Hang if main returns */
}

/* Vector table */
__attribute__ ((section(".vectors")))
void (* const vectors[])(void) = {
    (void (*)(void))((uint32_t)0x20008000),  /* Initial Stack Pointer (top of 32KB SRAM) */
    Reset_Handler                             /* Reset Handler */
};
