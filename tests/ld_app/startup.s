    .syntax unified
    .cpu cortex-m3
    .thumb

    .global _start
    .global g_pfnVectors

    .section .isr_vector, "a", %progbits
g_pfnVectors:
    .word   _estack
    .word   _start
    .word   NMI_Handler
    .word   HardFault_Handler
    .word   MemManage_Handler
    .word   BusFault_Handler
    .word   UsageFault_Handler
    .word   0
    .word   0
    .word   0
    .word   0
    .word   SVC_Handler
    .word   0
    .word   0
    .word   PendSV_Handler
    .word   SysTick_Handler

    .section .text
    .thumb_func
_start:
    ldr     r0, =_sbss
    ldr     r1, =_ebss
    movs    r2, #0
    b       check_zero
zero_bss:
    str     r2, [r0], #4
check_zero:
    cmp     r0, r1
    bcc     zero_bss

    bl      ld_app_main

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
