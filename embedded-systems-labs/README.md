# Embedded Systems & FPGA Labs

Hands-on labs on a **PIC32MX370F512L** microcontroller (Digilent Basys MX3) and a **Xilinx Artix-7 FPGA** (Digilent Nexys 4 DDR). Every result was measured on real hardware with an oscilloscope. Labs were done with a lab partner.

## PIC32 microcontroller

The PIC32 programs are written in C with inline MIPS assembly that writes the I/O, timer and interrupt registers directly. Board setup comes from the course template (`hardware.h`, not included).

### Digital I/O and pulse trains
Configured the GPIO direction registers, drove switches, LEDs and RGB LEDs, and generated square waves with adjustable frequency and duty cycle using calibrated delay loops.

![Pulse train](images/pulse_train_scope.png)

### Stepper motor control ([`pic32/stepper_half_step.c`](pic32/stepper_half_step.c))
Generated full-step, two-phase and half-step drive sequences on four outputs to drive a stepper motor through a driver circuit, with speed set by the per-step delay and direction set by the sequence order.

![Half-step sequence](images/stepper_half_step_scope.png)

### Timers and interrupts ([`pic32/timer1_interrupt.c`](pic32/timer1_interrupt.c))
Configured Timer 1 (1:256 prescaler, PR1 = 19530) with a priority-2 interrupt service routine to replace software delays with hardware timing. The output was measured at **1.000 Hz with a 50.00% duty cycle**, as designed.

![Timer interrupt output](images/timer_interrupt_scope.png)

## FPGA

### Combinational logic
Minimized a four-input function with a Karnaugh map, implemented it as a gate-level schematic in Xilinx ISE, mapped the inputs and output to switches and an LED in a UCF file, and verified the truth table on the board.

### Real-time DSP: comb filter on the Artix-7 ([`matlab/comb_filter_response.m`](matlab/comb_filter_response.m))
Ran a comb filter H(z) = 1 + z⁻ᴺ on the FPGA with a Pmod ADC and DAC (fs = 1 MHz) and characterized it with a function generator and an oscilloscope:

- Swept the input frequency and measured **10 output zeros** between 26 kHz and 500 kHz
- Worked out the filter delay from the first zero: N = fs / (2 · 26 kHz) ≈ **19**
- Modeled the filter in MATLAB with `freqz`; the measured zeros matched the model within **1.3%**

| Bench setup | Zero at 79 kHz (output flat) |
|---|---|
| ![Setup](images/fpga_dsp_setup.png) | ![Scope](images/comb_filter_zero_scope.png) |

![MATLAB frequency response](images/comb_filter_response.png)

## Tools

PIC32 (MPLAB X) · MIPS assembly · C · Xilinx ISE · Nexys 4 DDR (Artix-7) · MATLAB · Oscilloscope · Function generator
