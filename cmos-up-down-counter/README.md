# 3-Bit Up/Down Ripple Counter: Transmission-Gate vs. Static CMOS

A 3-bit asynchronous up/down binary counter designed twice at the transistor level, once with transmission gates (TG) and once with static CMOS. Both versions go from schematic to full custom layout in Electric VLSI, are verified with DRC, well check, NCC, IRSIM and LTspice with Conservative RC extraction, and are compared on delay, power, area and transistor count.

## How it works

Three toggle flip-flops are chained, with each stage clocked by the previous one through a 2-to-1 mux. The **UP** input selects which output clocks the next stage: Qb for counting up (000 → 111), Q for counting down (111 → 000). **CLR** clears all three flip-flops to 000 at any point in the clock cycle.

**TG counter: logic diagram**

![TG counter logic](figures/tg_counter_logic.png)

| | TG counter | Static CMOS counter |
|---|---|---|
| Flip-flop | Master-slave: 4 TGs, 3 inverters, 2 NOR2 (22 T) | Six-NAND edge-triggered (34 T) |
| Mux | 2 transmission gates (4 T) | NAND-NAND (12 T) |
| Clear | NOR2 in both master and slave loops | CLRb into three NAND3 gates |

All transistors are NMOS 8λ/2λ and PMOS 16λ/2λ (λ = 175 nm, VDD = 3.3 V). Every gate cell has the same height and rail positions, and each one was drawn from a stick diagram with an Euler path so the diffusion is shared.

**TG flip-flop schematic**

![TG flip-flop schematic](figures/tg_flip_flop_sch.png)

**TG counter schematic**

![TG counter schematic](figures/tg_counter_sch.png)

**TG flip-flop layout (22 transistors)**

![TG flip-flop layout](figures/tg_flip_flop_layout.png)

**TG counter layout:** 1462λ × 132λ

![TG counter layout](figures/tg_counter_layout.png)

**Static CMOS counter layout:** 2065λ × 157.5λ

![Static counter layout](figures/static_counter_layout.png)

## Verification

Every cell and both counters pass **DRC (0 errors), well check (0 errors) and NCC (match)**. In LTspice and IRSIM, both the schematic and the extracted layout count correctly in both directions.

**LTspice, TG counter extracted layout (count up, then count down)**

![LTspice TG layout](figures/ltspice_tg_layout.png)

**IRSIM, TG counter layout**

![IRSIM TG layout](figures/irsim_tg_layout.png)

## Results (extracted layouts)

| | TG counter | Static counter |
|---|---|---|
| Transistors | **76** | 128 |
| Area | **5,910 µm²** | 9,960 µm² |
| CLK → Q0 delay (TLH / THL) | **0.771 / 0.916 ns** | 1.326 / 1.649 ns |
| CLK → Q2 3-stage ripple (TLH / THL) | **3.913 / 3.982 ns** | 4.396 / 4.666 ns |
| Average power | 63.4 µW | 60.9 µW |

The TG counter needs 41% fewer transistors and 41% less area and is faster, at about the same power. The static version restores the logic level at every gate, so it is less sensitive to charge sharing and clock skew.

A hand calculation using Rn and Rp from an IDsat test, and the extracted capacitance on Q0 (56 fF TG, 72 fF static), matched the LTspice rise and fall times within 1% wherever a single transistor drives the output.

Full report: [`docs/report.pdf`](docs/report.pdf)

## Tools

Electric VLSI · LTspice · IRSIM · CMOS digital IC design
