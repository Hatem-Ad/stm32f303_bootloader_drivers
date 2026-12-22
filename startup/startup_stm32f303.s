/*-----------------------------------------------------------
 *  Startup file for STM32F303 (Cortex-M4 Bootloader)
 *----------------------------------------------------------*/

.syntax unified
.cpu cortex-m4
.thumb

/*-----------------------------------------------------------
 *  Vector Table
 *----------------------------------------------------------*/
.section .isr_vector,"a",%progbits
.global g_pfnVectors
.type g_pfnVectors, %object

g_pfnVectors:
    .word   _estack                /* Initial Stack Pointer */
    .word   Reset_Handler          /* Reset Handler */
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
    .word   DebugMon_Handler
    .word   0
    .word   PendSV_Handler
    .word   SysTick_Handler

.size g_pfnVectors, .-g_pfnVectors

/*-----------------------------------------------------------
 *  Default Handler: infinite loop for unexpected exceptions
 *----------------------------------------------------------*/
.section .text.Default_Handler,"ax",%progbits
.type Default_Handler, %function
.thumb_func
Default_Handler:
Infinite_Loop:
    b Infinite_Loop

.size Default_Handler, .-Default_Handler

/*-----------------------------------------------------------
 *  Weak aliases: each handler points to Default_Handler
 *  (Thumb bit set) unless a strong definition exists in C
 *----------------------------------------------------------*/
.weak      NMI_Handler
.thumb_set NMI_Handler, Default_Handler

.weak      HardFault_Handler
.thumb_set HardFault_Handler, Default_Handler

.weak      MemManage_Handler
.thumb_set MemManage_Handler, Default_Handler

.weak      BusFault_Handler
.thumb_set BusFault_Handler, Default_Handler

.weak      UsageFault_Handler
.thumb_set UsageFault_Handler, Default_Handler

.weak      SVC_Handler
.thumb_set SVC_Handler, Default_Handler

.weak      DebugMon_Handler
.thumb_set DebugMon_Handler, Default_Handler

.weak      PendSV_Handler
.thumb_set PendSV_Handler, Default_Handler

.weak      SysTick_Handler
.thumb_set SysTick_Handler, Default_Handler

/*-----------------------------------------------------------
 *  External symbols
 *----------------------------------------------------------*/
.extern _sidata
.extern _sdata
.extern _edata
.extern _sbss
.extern _ebss

.extern SystemInit
.extern main

/*-----------------------------------------------------------
 *  Reset Handler
 *----------------------------------------------------------*/
.section .text.Reset_Handler,"ax",%progbits
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func
Reset_Handler:

    /* Copy .data from flash to RAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
CopyData:
    cmp r1, r2
    bcc CopyNext
    b   InitBSS
CopyNext:
    ldr r3, [r0], #4
    str r3, [r1], #4
    b   CopyData

    /* Zero .bss */
InitBSS:
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
ZeroLoop:
    cmp r0, r1
    bcc ZeroNext
    b   AfterBSS
ZeroNext:
    str r2, [r0], #4
    b   ZeroLoop

AfterBSS:
    /* Configure clocks */
    bl  SystemInit

    /* Call main */
    bl  main

Forever:
    b Forever

.size Reset_Handler, .-Reset_Handler
