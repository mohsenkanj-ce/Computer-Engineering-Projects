# 4-Bit Signed Ripple-Carry Adder: Transistor-Level CMOS Design

A 4-bit two's-complement ripple-carry adder designed at the transistor level in Electric VLSI, from schematic to full custom layout, then verified with DRC, well check, NCC (layout vs. schematic), IRSIM switch-level simulation and LTspice transient analysis.

## Design

- **Full adder:** 28-transistor CMOS mirror adder
- **Sizing:** PMOS 16λ / 2λ, NMOS 8λ / 2λ
- **Process:** MOSIS scalable CMOS rules, λ = 175 nm, VDD = 3.3 V
- **4-bit adder:** four full-adder cells chained through the carry

| Full-adder schematic | Full-adder layout |
|---|---|
| ![FA schematic](figures/FA_sch.png) | ![FA layout](figures/FA_lay.png) |

**4-bit adder schematic**

![RCA4 schematic](figures/RCA4_sch.png)

**4-bit adder layout**

![RCA4 layout](figures/RCA4_lay_split.png)

## Verification

| Check | Result |
|---|---|
| DRC | Pass (full adder and 4-bit adder) |
| Well check | Pass |
| NCC (layout vs. schematic) | Match: exports, topology and transistor sizes |
| IRSIM | Correct sums for `4 + (−6) = −2` and `7 + (−5) = +2` on schematic and layout |
| Layout size | Full adder 273 × 153 λ; 4-bit adder 1099 × 158 λ |

**IRSIM, layout**

![IRSIM layout](figures/irsim_lay.png)

## Timing (LTspice, worst-case path to S3)

| | Schematic | Layout (extracted) |
|---|---|---|
| tpHL | 0.741 ns | 1.268 ns |
| tpLH | 1.471 ns | 1.919 ns |
| **tp** | **1.106 ns** | **1.594 ns** |
| tf | 92.2 ps | 141.0 ps |
| tr | 88.2 ps | 137.3 ps |

The layout is about 44% slower than the schematic because extraction adds the wire and diffusion capacitance that the schematic ignores.

![LTspice layout](figures/lt_lay_full.png)

## Files

| Folder | Contents |
|---|---|
| `electric/` | Electric library (`Project2_RCA4.jelib`) with schematic, layout and icon cells |
| `spice/` | SPICE decks extracted from the schematic and the layout |
| `irsim/` | IRSIM command file with the test vectors and assertions |
| `figures/` | Schematics, layouts and simulation results |

To open: run Electric VLSI 9.07 and choose **File → Open Library → `electric/Project2_RCA4.jelib`**.

## Tools

Electric VLSI · LTspice · IRSIM · CMOS digital IC design
