# 1-to-8 Demultiplexer: Transmission-Gate CMOS Design

A 1-to-8 demultiplexer designed at the transistor level in a 350 nm CMOS process (VDD = 3.3 V), taken from schematic through full custom layout, parasitic extraction and verification in three simulators (IRSIM, LTspice, Keysight ADS). The transmission-gate (TG) design was compared with a dynamic (domino) CMOS version of the same circuit.

*Two-person project with Tahsin Abid. I designed, laid out and verified the transmission-gate version shown here; Tahsin did the dynamic CMOS version.*

## Design

D is steered to one of eight outputs Y0–Y7 by select lines S2 S1 S0; every unselected output is held at 0.

- **Architecture:** a binary tree of seven 1-to-2 switch cells: S2 at the root, S1 in the middle, S0 at the leaves
- **Switch cell:** two transmission gates plus two NMOS pull-downs that force the unselected branch to a hard 0 instead of letting it float
- **Transistor count:** 48 (7 cells × 6 + 3 select inverters × 2), against 86 for static CMOS and 70 for dynamic CMOS
- **Sizing:** NMOS 6λ/2λ, PMOS 12λ/2λ (λ = 0.175 µm), so each TG passes both logic levels at full swing

| 1-to-2 switch cell | Switch cell layout | Stick diagram / Euler paths |
|---|---|---|
| ![Switch cell schematic](figures/tg_switch_cell_sch.png) | ![Switch cell layout](figures/tg_switch_cell_layout.png) | ![Stick diagram](figures/tg_switch_cell_stick.png) |

**Full TG DEMUX schematic with LTspice testbench**

![TG DEMUX schematic](figures/tg_demux_sch.png)

**Full custom layout:** 968.5λ × 243.5λ (≈ 7,222 µm²), built from seven copies of the switch cell, with select lines routed on Metal-2

![TG DEMUX layout](figures/tg_demux_layout.png)

## Verification

| Check | Result |
|---|---|
| DRC | 0 errors (full DEMUX and switch cell) |
| Well check | Pass |
| NCC (layout vs. schematic) | Match: exports, topology and sizes |
| IRSIM | All 8 select codes correct on schematic and layout; unselected outputs stay at 0 |
| LTspice | Full-swing output (0 to 3.300 V); unselected outputs at 0 V |
| Keysight ADS | Extracted-layout edge times match LTspice within 0.12 ns |

**IRSIM, extracted layout**

![IRSIM layout](figures/irsim_tg_layout.png)

## Timing and power (LTspice, Y0, 20 fF load)

Layout numbers come from Conservative RC extraction (48 MOSFETs, 638 resistors, 48 capacitors).

| | Schematic | Layout |
|---|---|---|
| D → Y0 delay, TLH | 0.281 ns | 0.993 ns |
| D → Y0 delay, THL | 0.304 ns | 1.127 ns |
| Power (VDD + D source) | 0.35 µW | 5.00 µW |

Wire parasitics make the extracted layout about 3.5× slower than the schematic. The circuit draws almost no supply current, because the loads are charged through the pass gates from D, not from VDD.

![LTspice layout](figures/ltspice_tg_layout.png)

## TG vs. dynamic CMOS

| | Transmission gate | Dynamic (domino) CMOS |
|---|---|---|
| Transistors | **48** | 70 |
| Layout area | 7,222 µm² | **6,150 µm²** |
| Worst-case layout delay | 1.13 ns (from D) | 0.98 ns (from CLK) |
| Needs a clock | **No** | Yes |

The TG design uses the fewest transistors and needs no clock, but its select-line routing makes the layout taller. The domino version has sharper edges and restores the logic level at every output, but needs a precharge/evaluate clock.

## Tools

Electric VLSI · LTspice · IRSIM · Keysight ADS PathWave · CMOS digital IC design
