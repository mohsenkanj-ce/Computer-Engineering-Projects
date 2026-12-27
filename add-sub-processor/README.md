# Simple ADD/SUB Processor (VHDL)

A simplified MIPS-style processor that executes 32-bit R-type `add` and `sub` instructions: it reads two registers, computes the result in an n-bit adder/subtractor, and writes it back to a destination register. This was the first step toward the [single-cycle MIPS CPU](../mips-single-cycle-cpu).

## Instruction format

| Field | Bits | Use |
|---|---|---|
| opcode | 31–26 | `000000` (R-type) |
| Rs | 25–21 | source register 1 |
| Rt | 20–16 | source register 2 |
| Rd | 15–11 | destination register |
| shamt | 10–6 | `00000` |
| funct | 5–0 | `100000` = ADD, `100010` = SUB |

Bit 5 of `funct` drives the register-write enable and bit 1 selects add or subtract, so the control unit is pure wiring with no decoding logic.

## Design

| Component | File |
|---|---|
| Control unit | `control_unit.vhd` |
| Register file (32 × 32-bit) built from n-bit registers, a decoder and 32-to-1 muxes | `register_file.vhd`, `n_register.vhd`, `decoder.vhd`, `mux32to1.vhd` |
| n-bit adder/subtractor from full and half adders | `add_sub_nbit.vhd`, `full_adder.vhd`, `half_adder.vhd` |
| Storage elements built from gates | `SR_Latch.vhd`, `D_Latch.vhd`, `D_Flip_Flop.vhd` |
| Testbench | `registers_add_sub_tb.vhd` |

## Verification

`registers_add_sub_tb.vhd` loads values into the register file, issues ADD and SUB instructions, and checks the results written back. Waveforms and the full write-up are in [`docs/report.pdf`](docs/report.pdf).

## How to run

1. Open `src/midterm_project.qpf` in Quartus Prime (Lite) and compile.
2. Simulate `registers_add_sub_tb` in ModelSim.

## Tools

VHDL · Intel Quartus Prime · ModelSim
