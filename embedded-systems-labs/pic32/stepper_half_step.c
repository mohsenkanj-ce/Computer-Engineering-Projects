/*
 * Half-step stepper motor sequence on the PIC32MX370F512L (Basys MX3)
 *
 * Four outputs on PMOD B (Port D) drive the motor phases through a driver
 * circuit. The eight-step sequence alternates one-phase and two-phase states,
 * which gives half-step resolution. Each state is held by a software delay
 * loop whose length is set in $s2 (a larger value = slower rotation).
 *
 * Pins: phase 1 -> RD9, phase 2 -> RD11, phase 3 -> RD10, phase 4 -> RD8
 *
 * Board setup comes from the course template in hardware.h.
 */

#include "hardware.h"

int main(void)
{
    Hardware_Setup();

    __asm__ __volatile__(
        /* Ports A-D as outputs, Port F as input */
        "la  $s0, TRISA \n\t"  "li $t0, 0 \n\t"       "sw $t0, 0($s0) \n\t"
        "la  $s0, TRISB \n\t"  "li $t0, 0 \n\t"       "sw $t0, 0($s0) \n\t"
        "la  $s0, TRISC \n\t"  "li $t0, 0 \n\t"       "sw $t0, 0($s0) \n\t"
        "la  $s0, TRISD \n\t"  "li $t0, 0 \n\t"       "sw $t0, 0($s0) \n\t"
        "la  $s0, TRISF \n\t"  "li $t0, 0xFFFF \n\t"  "sw $t0, 0($s0) \n\t"
    );

    while (1)
    {
        __asm__ __volatile__(
            /* Delay length per step */
            "lui $s1, 0x0000 \n\t"
            "ori $s1, $s1, 800 \n\t"
            "lui $s2, 0x0000 \n\t"
            "ori $s2, $s2, 800 \n\t"

            "la  $s4, LATD \n\t"

            /* Step 1 */
            "li  $t8, 0b001000000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step1: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step1 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 2 */
            "li  $t8, 0b101000000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step2: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step2 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 3 */
            "li  $t8, 0b100000000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step3: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step3 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 4 */
            "li  $t8, 0b110000000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step4: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step4 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 5 */
            "li  $t8, 0b010000000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step5: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step5 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 6 */
            "li  $t8, 0b010100000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step6: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step6 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 7 */
            "li  $t8, 0b000100000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step7: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step7 \n\t"
            "move $s1, $s2 \n\t"

            /* Step 8 */
            "li  $t8, 0b001100000000 \n\t"
            "sw  $t8, 0($s4) \n\t"
            "Step8: addi $s1, $s1, -1 \n\t"
            "bne $s1, $zero, Step8 \n\t"
            "move $s1, $s2 \n\t"
        );
    }

    return EXIT_FAILURE;   /* never reached */
}
