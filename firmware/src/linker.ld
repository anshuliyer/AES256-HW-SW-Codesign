/* Gowin EMPU (ARM Cortex-M3) Linker Script */

ENTRY(_start)

MEMORY
{
    /* 32KB Embedded User Flash (Code / Read-Only Data) */
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 32K 

    /* 8KB / 16KB Embedded SRAM (Stack, Heap, Data) */
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 6K
    LD_APP (rwx) : ORIGIN = 0x20001800, LENGTH = 1K
    APP_STAGE (rwx) : ORIGIN = 0x20001C00, LENGTH = 1K
}

/* Initial Stack Pointer positioned at the top of RAM */
_estack = ORIGIN(RAM) + LENGTH(RAM);
_ld_app_begin = ORIGIN(LD_APP);
_ld_app_end = ORIGIN(LD_APP) + LENGTH(LD_APP);
_app_stage_begin = ORIGIN(APP_STAGE);
_app_stage_end = ORIGIN(APP_STAGE) + LENGTH(APP_STAGE);


SECTIONS
{
    .text :
    {
        /* The Vector Table MUST be at address 0x00000000 */
        KEEP(*(.isr_vector)) 
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        _etext = .;
    } > FLASH

    .data : AT(_etext)
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        _edata = .;
    } > RAM

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM
}
