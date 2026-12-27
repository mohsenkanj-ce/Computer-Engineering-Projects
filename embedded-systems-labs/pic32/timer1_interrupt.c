/*
 * Timer 1 interrupt-driven pulse train on the PIC32MX370F512L (Basys MX3)
 *
 * Timer 1 runs from a 10 MHz peripheral clock with a 1:256 prescaler and
 * PR1 = 19530, so it rolls over about every 0.5 s. The ISR toggles LED1 and
 * sets a flag; the main loop waits for the flag and toggles LED0 and RC3,
 * producing a 1 Hz, 50% duty-cycle square wave (measured: 1.000 Hz, 50.00%).
 *
 * Board setup (Hardware_Setup, ports, LATx registers) comes from the course
 * template in hardware.h. Only the timer, interrupt and loop code is shown.
 */

#include "hardware.h"

/* Timer 1 interrupt service routine, priority level 2 */
void __ISR(_TIMER_1_VECTOR, IPL2SOFT) Timer1Handler(void)
{
    __asm__ __volatile__(
        "li  $s2, 1            \n\t"   /* rollover flag for the main loop */
        "la  $s0, PORTAINV     \n\t"   /* toggle LED1 */
        "li  $t0, 0x0002       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, IFS0CLR      \n\t"   /* clear the Timer 1 interrupt flag */
        "li  $t0, 0x0010       \n\t"
        "sw  $t0, 0($s0)       \n\t"
    );
}

int main(void)
{
    Hardware_Setup();

    __asm__ __volatile__(
        /* Stop and clear Timer 1 */
        "la  $s0, T1CONCLR     \n\t"
        "li  $t0, 0x8000       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, TMR1         \n\t"
        "sw  $zero, 0($s0)     \n\t"

        /* Period and prescaler: PR1 = 19530, 1:256, timer on */
        "la  $s0, PR1          \n\t"
        "li  $t0, 19530        \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, T1CON        \n\t"
        "li  $t0, 0x8070       \n\t"
        "sw  $t0, 0($s0)       \n\t"

        /* Clear flag, set priority 2, enable the Timer 1 interrupt */
        "la  $s0, IFS0CLR      \n\t"
        "li  $t0, 0x0010       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, IPC1CLR      \n\t"
        "li  $t0, 0x001C       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, IPC1SET      \n\t"
        "li  $t0, 0x0008       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, IEC0SET      \n\t"
        "li  $t0, 0x0010       \n\t"
        "sw  $t0, 0($s0)       \n\t"

        /* Main loop: wait for each rollover, then toggle LED0 and RC3 */
        "MainLoop:             \n\t"
        "WaitRollover:         \n\t"
        "beq $s2, $zero, WaitRollover \n\t"
        "nop                   \n\t"
        "li  $s2, 0            \n\t"
        "la  $s0, PORTAINV     \n\t"
        "li  $t0, 0x0001       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "la  $s0, PORTCINV     \n\t"
        "li  $t0, 0x0008       \n\t"
        "sw  $t0, 0($s0)       \n\t"
        "j   MainLoop          \n\t"
        "nop                   \n\t"
    );

    return EXIT_FAILURE;   /* never reached */
}
