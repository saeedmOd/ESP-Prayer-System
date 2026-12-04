# UART TX/RX series resistors — evaluation status (NOT selected)

Status: **under evaluation, no value or placement selected** (owner decision 2026-12-04). Rev B6.1a has no series resistors on ICSP1 TX/RX.

## 1. Signal timing at 460 800 Bd (CALCULATED, with stated assumptions)
Bit time = 1/460 800 = **2.17 µs**. Total line capacitance (A — none of these is specified by the parts' manufacturers for this layout): ESP pin 5 pF, 5 cm trace 5 pF, header 2 pF, 0.2 m cable at 100 pF/m 20 pF, adapter pin 5 pF → **≈ 37 pF**. Adapter output impedance: unknown (programmer not defined) → 25 Ω and 100 Ω cases.
| Series R | Adapter Rout | τ | 10–90 % rise ≈ 2.2τ | % of bit time |
|---|---|---|---|---|
| 0 Ω | 25 Ω | 0.9 ns | 2.0 ns | 0.09 % |
| 0 Ω | 100 Ω | 3.7 ns | 8.1 ns | 0.38 % |
| 220 Ω | 25 Ω | 9.1 ns | 19.9 ns | 0.92 % |
| 220 Ω | 100 Ω | 11.8 ns | 26.0 ns | 1.2 % |
| 470 Ω | 25 Ω | 18.3 ns | 40.3 ns | 1.86 % |
| 470 Ω | 100 Ω | 21.1 ns | 46.4 ns | 2.14 % |
| 1000 Ω | 25 Ω | 37.9 ns | 83.4 ns | 3.84 % |
| 1000 Ω | 100 Ω | 40.7 ns | 89.5 ns | 4.13 % |

Result (C): even 1 kΩ gives < 5 % of the bit time, so timing does not limit the choice; this depends on the assumed capacitances and must be confirmed with the real cable/adapter (NOT PERFORMED).

## 2. Current injection when one side is unpowered
| Sequence | Path | With series R | Safe limit |
|---|---|---|---|
| Board off, adapter TX idle high (≈ 3.3 V) | adapter TX → R → ESP RXD0 input clamp (assumed) → +3.3 V rail | ≤ (V_TX − V_rail − V_clamp)/R; e.g. ≤ 3.3 V/470 Ω = 7.0 mA upper bound (C) | **not specified by Espressif** |
| Board on, adapter unpowered | ESP TXD0 → R → adapter RX input clamp → adapter's unpowered VCC | ≤ 3.476 V/470 Ω = 7.4 mA upper bound (C) | depends on the (undefined) adapter |
| Board on, adapter on | normal | — | — |
| TX/RX swapped (two outputs) | output fight | ≤ 3.476 V/(R + both Rout) | ESP output rating is not an input-clamp rating |

## 3. Espressif limits available
ESP8266EX data sheet Table 5-1 gives VDD 2.5–3.6 V, VIL/VIH (VIH max 3.6 V), VOL/VOH, IMAX 12 mA and ESD ratings. **It gives no absolute-maximum table and no input-injection (clamp) current limit.** The 12 mA IMAX is an output-drive rating and is **not** evidence that 6–7 mA of input-clamp current is safe.

## 4. Conclusion
- Series resistors would limit fault current and are harmless for timing, but **no safe injection limit can be established from the available specifications** → the protection value of any resistor cannot be demonstrated. **Issue remains OPEN.**
- Recommended direction for the next revision (PROPOSED, needs datasheet review before selection): a small interface buffer powered from the board's +3.3 V rail with a **specified partial-power-down (Ioff) characteristic** on the adapter-facing pins (e.g. TI SN74LVC1G/2G-family buffers specify Ioff — candidate family only, not yet verified), so that neither an unpowered board nor an unpowered adapter is fed through I/O clamps; optionally combined with a modest series resistor for ESD/short limiting.
- Until then, the mandatory interim procedure (power sequencing, TX/RX/GND only) is the only mitigation.
