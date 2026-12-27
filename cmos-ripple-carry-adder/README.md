# 4-Bit Signed Ripple-Carry Adder: Transistor-Level CMOS Design

A 4-bit two's-complement ripple-carry adder designed at the transistor level in Electric VLSI, from schematic to full custom layout, and verified with DRC, well check, NCC (layout vs. schematic), IRSIM and LTspice with parasitic extraction.

## Design

- **Full adder:** 28-transistor CMOS mirror adder. It reuses the inverted carry to build the sum, which saves 8 transistors per bit over a gate-level adder and keeps the carry path to one complex gate plus one inverter.
- **Sizing:** NMOS 8λ/2λ, PMOS 16λ/2λ (reference inverter doubled for the two-transistor series paths)
- **Process:** λ = 175 nm (L = 0.35 µm), VDD = 3.3 V, BSIM3 models
- **4-bit adder:** four full-adder cells in one row, with the carry rippling from bit 0 to bit 3 (112 transistors)

**Full-adder schematic**

![Full adder schematic](figures/full_adder_sch.png)

**4-bit adder schematic**

![RCA4 schematic](figures/rca4_sch.png)

| Full-adder layout | 4-bit adder layout |
|---|---|
| ![FA layout](figures/full_adder_layout.png) | ![RCA4 layout](figures/rca4_layout.png) |

## Verification

The adder was tested on the two signed additions `4 + (−6) = −2` (`0100 + 1010 = 1110`) and `7 + (−5) = +2` (`0111 + 1011 = 0010`, carry-out discarded).

| Check | Result |
|---|---|
| DRC / well check | 0 errors |
| NCC (layout vs. schematic) | Match: exports, topologies and sizes |
| LTspice | Correct sums on schematic and extracted layout |
| IRSIM | Correct sums on schematic and layout |

![Layout checks](figures/layout_checks.png)

## Results (LTspice, worst-case path a0 → s3)

| | Schematic | Layout (extracted) |
|---|---|---|
| tpHL | 0.741 ns | 1.268 ns |
| tpLH | 1.471 ns | 1.919 ns |
| **Propagation delay tp** | **1.106 ns** | **1.594 ns** |
| Transistors | 112 | 112 |
| Area | — | 192.3 × 27.65 µm = 5,318 µm² |

The extracted layout is about 44% slower because of the wire and junction capacitance the schematic leaves out.

**LTspice, extracted layout**

![LTspice layout](figures/ltspice_layout.png)

**IRSIM, layout**

![IRSIM layout](figures/irsim_layout.png)

Full report: [`docs/report.pdf`](docs/report.pdf)

## Tools

Electric VLSI · LTspice · IRSIM · CMOS digital IC design
