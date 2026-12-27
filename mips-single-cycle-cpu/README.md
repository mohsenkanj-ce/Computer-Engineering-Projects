# 32-Bit Single-Cycle MIPS CPU (VHDL)

A 32-bit single-cycle MIPS processor in VHDL, from gates, latches and flip-flops up to a full datapath and control unit. Designed in Intel Quartus Prime and simulated in ModelSim.

> **Attribution:** built for CSC 343 (Computer Organization Lab) at CCNY on base components provided in the course. My work: the 32-bit ALU and ALU control unit with their testbench, integrating the datapath and control into the top-level CPU, and converting the test program to machine code for instruction memory.

## Architecture

| Block | File | Description |
|---|---|---|
| Top level | `mips_cpu.vhd` | Datapath wiring: PC, memories, register file, ALU, muxes, branch logic |
| Program counter | `n_register.vhd`, `nbit_add_sub.vhd` | 32-bit PC register with PC + 1 adder and branch-target adder |
| Instruction memory | `instruction_memory.vhd` | Altera RAM block initialized from `instructions_ram_content.mif` |
| Data memory | `data_memory.vhd` | Altera RAM block initialized from `data_ram_content.mif` |
| Register file | `register_file.vhd` | 32 × 32-bit registers, two read ports, one write port |
| Main control | `control_unit.vhd` | Gate-level decoder generating RegDst, ALUSrc, MemToReg, RegWrite, MemWrite, Branch, ALUOp |
| ALU control | `ALU_Control_Unit.vhd` | Maps ALUOp + funct field to the 4-bit ALU operation |
| ALU | `ALU_1bit.vhd`, `ALU_1bit_MSB.vhd`, `ALU_32bit.vhd` | 32 ripple-connected 1-bit ALU slices with A/B invert, overflow and zero detection |
| Sign extend | `sign_extend.vhd` | 16 → 32-bit immediate extension |
| Storage elements | `SR_Latch.vhd`, `D_Latch.vhd`, `D_FlipFlop*.vhd` | Built structurally from gates |
| Packages | `package_file.vhd`, `types_package.vhd` | Component declarations and array types |

**Supported instructions:** `add`, `sub`, `and`, `or`, `slt`, `addi`, `lw`, `sw`, `beq`

## Test program

The instruction memory is loaded with this program (`instructions_ram_content.mif`), converted by hand to machine code:

```asm
addi $s1, $zero, 5      # $s1 = 5
addi $s2, $zero, 10     # $s2 = 10
add  $s3, $s1, $s2      # $s3 = 15
addi $s4, $zero, 0      # $s4 = 0
sw   $s3, 1($s4)        # MEM[1] = 15
lw   $s5, 1($s4)        # $s5 = 15
add  $s6, $s3, $s5      # $s6 = 30
```

The ALU is also verified on its own with `ALU_32bit_tb.vhd`.

## How to run

1. Open `src/lab8.qpf` in Quartus Prime (Lite).
2. Run Analysis & Synthesis.
3. Simulate `mips_cpu` in ModelSim and check the register and memory values after each clock cycle (10 ns clock).

## Tools

VHDL · Intel Quartus Prime · ModelSim · MIPS ISA
