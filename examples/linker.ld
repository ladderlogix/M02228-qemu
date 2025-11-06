/*
 * Linker script for TI MSPM0L2228
 *
 * Memory layout:
 *   Flash: 0x00000000 - 0x0003FFFF (256KB)
 *   SRAM:  0x20000000 - 0x20007FFF (32KB)
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    SRAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 32K
}

/* Stack size */
STACK_SIZE = 0x400;

ENTRY(Reset_Handler)

SECTIONS
{
    /* Vector table goes at the beginning of flash */
    .vectors :
    {
        KEEP(*(.vectors))
    } > FLASH

    /* Code and read-only data */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    /* Initialized data - loaded into flash but copied to SRAM at startup */
    .data : AT (_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM

    /* Uninitialized data */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM

    /* Stack */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        _sstack = .;
        . = . + STACK_SIZE;
        . = ALIGN(8);
        _estack = .;
    } > SRAM

    /* Heap (if needed) */
    .heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        . = ORIGIN(SRAM) + LENGTH(SRAM);
        _eheap = .;
    } > SRAM
}
