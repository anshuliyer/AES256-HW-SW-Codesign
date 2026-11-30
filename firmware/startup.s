    .syntax unified
    .cpu cortex-m3
    .thumb

    .global _start
    .global g_pfnVectors

    /* Cortex-M3 Vector Table placed at beginning of Flash */
    .section .isr_vector, "a", %progbits
g_pfnVectors:
    .word   _estack             /* Initial Stack Pointer (Top of RAM) */
    .word   _start              /* Reset Handler */
    .word   NMI_Handler         /* NMI */
    .word   HardFault_Handler   /* Hard Fault */
    .word   MemManage_Handler   /* Memory Management */
    .word   BusFault_Handler    /* Bus Fault */
    .word   UsageFault_Handler  /* Usage Fault */
    .word   0
    .word   0
    .word   0
    .word   0
    .word   SVC_Handler         /* SVCall */
    .word   0
    .word   0
    .word   PendSV_Handler      /* PendSV */
    .word   SysTick_Handler     /* SysTick */

    .section .text
    .thumb_func
_start:
    /* 1. Configure Flash Controller read wait-state for 27MHz clock */
    ldr     r0, =0x40002000     /* EFC_REG_CTRL */
    ldr     r1, [r0]
    orr     r1, r1, #0x10       /* Bit 4: Add read wait-state */
    str     r1, [r0]

    /* 2. Copy .data section from Flash to RAM */
    ldr     r0, =_sdata
    ldr     r1, =_edata
    ldr     r2, =_etext
    b       check_copy
copy_data:
    ldr     r3, [r2], #4
    str     r3, [r0], #4
check_copy:
    cmp     r0, r1
    bcc     copy_data

    /* 3. Zero-fill the .bss section */
    ldr     r0, =_sbss
    ldr     r1, =_ebss
    movs    r2, #0
    b       check_zero
zero_bss:
    str     r2, [r0], #4
check_zero:
    cmp     r0, r1
    bcc     zero_bss

    /* 4. Branch to user's main function */
    bl      main

    /* 5. Trap CPU if main returns */
hang:
    b       hang

    .thumb_func
NMI_Handler:
    b       .

    .thumb_func
HardFault_Handler:
    b       .

    .thumb_func
MemManage_Handler:
    b       .

    .thumb_func
BusFault_Handler:
    b       .

    .thumb_func
UsageFault_Handler:
    b       .

    .thumb_func
SVC_Handler:
    b       .

    .thumb_func
PendSV_Handler:
    b       .

    .thumb_func
SysTick_Handler:
    b       .

    .end
