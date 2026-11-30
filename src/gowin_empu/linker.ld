/* Gowin EMPU (Cortex-M3) Linker Script */

ENTRY(_start)

MEMORY
{
    /* 32KB Instruction Memory */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 32K 
    /* 8KB Data Memory */
    RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 8K  
}

/* Calculate the top of the RAM for the Stack Pointer */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .text :
    {
        /* The Vector Table MUST be at the very beginning of Flash */
        KEEP(*(.isr_vector)) 
        *(.text)           /* Program code */
        *(.text.*)
        *(.rodata)         /* Read-only data */
        *(.rodata.*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    .data : AT(_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)           /* Initialized data */
        *(.data.*)
        . = ALIGN(4);
        _edata = .;
    } > RAM

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)            /* Uninitialized data */
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM
}