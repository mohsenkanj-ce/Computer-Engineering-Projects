# Computer Engineering Projects

Hardware and software projects by **Mohsen Kanj**, a Computer Engineering student at The City College of New York (B.E. expected Aug 2027). They range from transistor-level CMOS layout and VHDL processor design to embedded C/assembly and C++ performance optimization.

## Projects

| Project | What it is | Tools |
|---|---|---|
| [**1-to-8 Demultiplexer (CMOS)**](cmos-demultiplexer) | 48-transistor transmission-gate design from schematic to full custom layout; DRC/NCC clean, verified in IRSIM, LTspice and Keysight ADS, and compared with a dynamic CMOS version | Electric VLSI, LTspice, IRSIM, ADS |
| [**3-Bit Up/Down Ripple Counter (CMOS)**](cmos-up-down-counter) | Transmission-gate and static CMOS versions from schematic to full custom layout; TG version 41% smaller and faster, verified with extracted LTspice and IRSIM | Electric VLSI, LTspice, IRSIM |
| [**4-Bit Signed Ripple-Carry Adder (CMOS)**](cmos-ripple-carry-adder) | 28-transistor mirror full adder, 112-transistor custom layout; DRC/NCC clean, 1.59 ns post-layout delay | Electric VLSI, LTspice, IRSIM |
| [**Embedded Systems & FPGA Labs**](embedded-systems-labs) | PIC32 GPIO, pulse trains, stepper motor control and timer interrupts; real-time comb filter on an Artix-7 FPGA checked against MATLAB | PIC32, MIPS assembly, C, Xilinx ISE, MATLAB |
| [**32-Bit Single-Cycle MIPS CPU**](mips-single-cycle-cpu) | MIPS datapath and control in VHDL: 32-bit ALU, register file, memories and branch logic (course base components) | VHDL, Quartus Prime, ModelSim |
| [**Matrix Multiplication Optimization**](matrix-multiplication-optimization) | Benchmarked compiler optimization and AVX2 SIMD; about 11× faster at 256 × 256 | C++, MSVC, AVX2 |
| [**Simple ADD/SUB Processor**](add-sub-processor) | MIPS-style R-type processor with a structural register file and adder/subtractor | VHDL, Quartus Prime, ModelSim |

## Team projects

- **[Personal Finance Manager](https://github.com/Almightyluccas/Personal-Finance-Manager):** a 24-student, 8-team Java application. I was on the 3-person integration team that built the core framework (module interface, module registry, main orchestrator, shared menus), integrated authentication and error handling, and set up GitHub Actions to check builds on every pull request.
- **TheraPose AI** *(Senior Design, in progress)*: a webcam and wearable-sensor system that tracks joint angles during at-home physical therapy. I am project manager of a 5-person team.

## Skills

**Languages:** C, C++, Python, Java, VHDL, MIPS Assembly, SQL
**Hardware & EDA:** Quartus Prime, ModelSim, Xilinx ISE, Electric VLSI, LTspice, IRSIM, Multisim
**Embedded & FPGA:** PIC32 (MPLAB X), Basys MX3, Artix-7 (Nexys 4 DDR), Arduino, Raspberry Pi
**Lab:** Oscilloscope, function generator, digital multimeter, MATLAB
