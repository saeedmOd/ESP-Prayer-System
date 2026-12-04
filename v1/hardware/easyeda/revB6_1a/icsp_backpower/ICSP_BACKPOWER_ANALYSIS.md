# ICSP1 back-powering analysis — Rev B6.1a (read-only)

Date: 2026-12-04 · Branch `v1-stabilize`, based on commit `95a3ad0` (B6.1a netlist `revB6_1a_project.net`). **No schematic, PCB, BOM, footprint or firmware change in this pass.**
Classes: **G** = manufacturer-guaranteed / specified · **T** = manufacturer typical · **S** = standard (USB 2.0) · **C** = calculation · **A** = engineering assumption (not documented) · **NP** = test NOT PERFORMED.
Reset-circuit status unchanged: **conditional approval only**; all reset open items remain (see OPEN_ITEMS.md #14–#20, #45–#49).

![ICSP current paths](ICSP_current_paths.png)

## 1. What is on the header (C, from the netlist)
| ICSP1 pin | Net | Connected to | Series protection |
|---|---|---|---|
| 1 | TX | ESP-12F pin 16 TXD0 (output) | none |
| 2 | +3.3V | whole +3.3 V rail: U3 VOUT, C19/C20/C4/C13/C16/C24, ESP VCC, U4 VDD, OLED, PCA9306 VREF1, pull-ups, “3.1V” LED | none |
| 3 | RX | ESP-12F pin 15 RXD0 (input) | none |
| 4 | +5V | whole +5 V rail **after F1**: U3 VIN, DFPlayer, LCD1, CN1, BUZ1, POWER1 LED, D1, C2/C7/C10/C18/C8, R21/R24/R25 | none (F1 is upstream, so this pin is unfused) |
| 5 | ADC_EX | R11 100 kΩ → ADC (R9 22 kΩ to GND) | divider |
| 6 | GND | GND | — |
No GPIO0 or EN/RST on the header (boot mode via FLASH1/RESET1 buttons). The header is a 2×3 2.54 mm part (AVR-ISP form factor).

**Direction of the power pins.** On the board, pins 2 and 4 are plain rail connections — the design defines them neither as inputs nor as sense pins. Their behaviour therefore depends entirely on the programmer, which is **not specified anywhere in the repository** (only esptool usage is documented, for the NodeMCU). Examples, for illustration only (they are not the actual programmer): USB-UART adapters normally bring USB VBUS (5 V) out directly and a 3.3 V regulator output; Silicon Labs CP2102/CP2102N on-chip regulator: 100 mA maximum (CP2102/CP2102N data sheets); FTDI FT232R 3V3OUT: up to 50 mA (DS_FT232R v2.12); WCH CH340G V3 is a decoupling pin, not a supply. AVR-ISP tools use pin 2 as VTG — a sense input on some tools, a supply output on others (A — tool-specific, not verified). **No programmer output may be assumed current-limited.**

## 2. Board-internal cross-rail paths
| Path | Mechanism | Documented? | Bound |
|---|---|---|---|
| +5V → +3.3V | U3 TPS82130 (normal) | G | switch limit 3.6–4.9 A (G, VIN = 6 V, 25 °C) |
| **+3.3V → +5V (P2)** | U3 VOUT → inductor → SW → high-side MOSFET body diode → VIN when VIN < VOUT − VF | **A** — the TI data sheet shows only the MOSFETs; no reverse-current, body-diode or VOUT > VIN rating is given (abs. max lists VIN −0.3…20 V and VOUT 0…7 V separately) | not bounded by any TI value |
| +3.3V → +5V (P6) | ESP GPIO14 high → R16 1 kΩ → DFPlayer RX input clamp (unspecified) → DFPlayer VCC | A (clamp) | ≤ 3.476 V / 990 Ω = **3.5 mA (C)** |
| 3.3 V I²C ↔ 5 V I²C | PCA9306: with EN = VREF2 low (no +5 V) “the translator switch is off, and a high-impedance state exists between ports” | **G** (TI PCA9306) | leakage only |
| GPIO15 → R7 → Q1 base | goes to GND through the base–emitter junction | — | no +5 V path |

## 3. Power / programming combinations
| # | Main 5 V | Programmer connection | Paths | Expected behaviour | Limits that can be exceeded |
|---|---|---|---|---|---|
| 1 | OFF | TX/RX/GND only, 3.3 V logic | P5 | Programmer TX idles high → ESP RXD0 → ESP input clamp (A, unspecified) → +3.3 V rail partly powered. Rail level depends on the programmer's TX drive and the rail load (LED, OLED, pull-ups, 289 µF). U4: reset guaranteed only if 1.5 V ≤ VDD < VIT− (G); below 0.95 V undefined. | ESP has **no injection-current specification** (Espressif) → cannot be shown safe or unsafe; OPEN |
| 2 | OFF | +3.3 V (pin 2) [+ UART] | P1, P2, P6 | Programmer powers the 3.3 V rail and, through U3's assumed body path, the +5 V rail at ≈ 3.3 V − VF. Hot-plug charges ≈ 244 µF (≤ 289 µF) on 3.3 V and ≈ 562 µF on 5 V. +5 V near U3 UVLO (2.8–3.0 V rising, 200 mV hysteresis, G): U3 may enable at VIN ≈ VOUT, then 100 % mode connects VIN and VOUT through ≈ 0.16 Ω → possible on/off cycling (A). ESP TX current 170 mA typ. (T) exceeds 50–100 mA example regulator ratings → rail sags → U4 resets → possible reset loop while flashing. | Programmer regulator rating (example 50/100 mA); DFPlayer below its 3.2 V minimum (DFRobot manual); unknown U3 reverse current |
| 3 | OFF | +5 V (pin 4) [+ UART] | P3 | Board runs normally from USB VBUS through U3, **without F1 in the path**. ≈ 562 µF hot-plug load on VBUS; DFPlayer + amplifier peaks share the USB budget. Reset behaviour normal. | **USB 2.0 §7.2.4.1: max. 10 µF (∥ 44 Ω) at attach (S)** → ≈ 56× exceeded; USB port current (500 mA high-power port, S) can be exceeded by audio peaks; no board fuse on this path |
| 4 | OFF | +5 V and +3.3 V | P1, P3, P7 | U3 regulates from VBUS while the programmer's 3.3 V output is in parallel. If the programmer is higher it supplies the 3.3 V loads (U3 enters power-save, A); if lower, U3 pulls the programmer output up to 3.22–3.48 V (C). An LDO output cannot sink (A); no reverse into its 5 V input because 3.3 V < 5 V (A). | Programmer 3.3 V pin driven up to 3.476 V — device-specific limit, OPEN; plus all of case 3 |
| 5 | ON | TX/RX/GND only | — | **Normal and safe**, provided the adapter uses 3.3 V logic. | ESP VIH max 3.6 V (G) is exceeded by 5 V-logic adapters |
| 6 | ON | +3.3 V | P1/P7 | Two 3.3 V sources in parallel. Programmer lower → U3 sources into it (up to the 3.6–4.9 A switch limit, G at 6 V/25 °C, if the programmer could sink); programmer higher → programmer supplies ESP peaks it may not be rated for. | Programmer regulator rating; unknown programmer behaviour when back-driven |
| 7 | ON | +5 V | **P4** (or P3) | Adapter and USB VBUS in parallel. If the adapter is higher, the board drives the PC's VBUS; current limited only by the adapter and F1 (Ihold 2.0 A — no trip below this; Itrip 3.5 A, G Bourns). If VBUS is higher, USB powers the board and pushes into the adapter output. | **USB 2.0 §7.2.1: “No device shall supply (source) current on VBUS at its upstream facing port at any time” (S)** — violated; PC port damage possible |
| 8 | ON | +5 V and +3.3 V | P4, P7 | Combination of 6 and 7. | as 6 + 7 |
| 9 | ON → OFF | UART still connected | P5 | Rail decays but TX keeps injecting → rail may hang at a partial voltage. U4 holds reset while 1.5 V ≤ VDD < VIT− (G); below 0.95 V undefined. Next start-up begins from a pre-biased rail: TPS82130 supports pre-biased start-up (G, §7.4.2). | ESP injection unspecified (OPEN) |
| 10 | OFF | programmer plugged in (hot-plug) | as 1–4 | Inrush into 289 µF / 562 µF, limited only by the programmer. | programmer / USB limits as above |
| 11 | any | **AVR-ISP tool mis-mated** (standard 6-pin ISP: 1 MISO, 2 VTG, 3 SCK, 4 MOSI, 5 RST, 6 GND — A, convention) | — | A tool that outputs 5 V on VTG puts 5 V on the +3.3 V rail; SCK drives ESP RXD0 at 5 V; MOSI drives the +5 V rail. | **ESP VDD max 3.6 V and VIH max 3.6 V (G)** — damage likely |
| 12 | any | 5 V-logic USB-UART adapter | P5 | TX at 5 V into RXD0. | ESP VIH max 3.6 V (G) exceeded; larger injection when the board is off |

## 4. Quantities that can be calculated (C)
| Quantity | Value |
|---|---|
| +5 V rail capacitance (C2, C7 220 µF [part TBC], C10 100 µF, C18 22 µF, C8 0.1 µF) | ≈ 562 µF nominal — vs USB 10 µF attach limit |
| +3.3 V rail capacitance | 244 µF nominal, ≤ 289 µF max |
| Board → USB VBUS back-drive (case 7) | not limited by the board below F1 Ihold = 2.0 A; F1 trips at ≥ 3.5 A (23 °C) |
| U3 into a lower external 3.3 V source (case 6) | up to the switch-current limit 3.6–4.9 A (G at VIN 6 V, 25 °C) if the source sinks |
| GPIO14 → DFPlayer RX clamp | ≤ 3.5 mA |
| U3 reverse (VOUT → VIN) current | **not calculable** — no TI data |
| ESP I/O clamp current from programmer TX | **not calculable** — no Espressif data; bounded only by the programmer's TX drive |

## 5. Corrective options (PROPOSED — nothing implemented)
| Option | Change | Electrical consequence | Trade-offs |
|---|---|---|---|
| **A. UART-only programming header (recommended)** | Remove +3.3 V and +5 V from the header; keep TX, RX, GND; move ADC_EX to its own connector; use a single-row keyed header that does not match the AVR-ISP form (e.g. 1×4: GND, —, RX, TX); silkscreen “UART 3.3 V ONLY – NO POWER – power from DC12”; optional 470 Ω in series with RXD0 and TXD0 | Removes P1, P2 (from the header), P3, P4, P7 completely. P5 bounded: ≤ (3.3 V − clamp drop)/470 Ω ≈ 6 mA. TXD0/RXD0 short or swap limited to ≤ 7 mA (< ESP IMAX 12 mA, G). 470 Ω × ≈ 10 pF ≈ 5 ns ≪ 2.17 µs bit time at 460 800 Bd | Board must be powered from DC12 while flashing; header/footprint and schematic change needs review; ADC_EX needs a new location |
| B. Sense-only power pin | Pin 2 → +3.3 V through 10 kΩ, labelled “3V3 SENSE – NOT A SUPPLY”; pin 4 unconnected | A programmer that outputs power can push ≤ 0.35 mA (3.3 V tool) or ≤ 0.17 mA net (5 V tool against 3.3 V) into the rail; level-shifting adapters can still sense VTG | Keeps the AVR-style form (mis-mate risk: 5 V SCK/MOSI still reach the ESP); otherwise as A |
| C. Reverse-current blocking | Ideal diode / power mux on the programmer 5 V input (TI LM66100 or TPS2116 class — candidates only, datasheets not reviewed in this pass); optionally an ideal diode at U3 VIN to block P2 | Allows USB-powered operation without back-driving VBUS; P2 blocked only if U3 is also isolated | Extra parts and drop; USB still cannot supply audio peaks or the 562 µF attach load; only justified if USB-powered flashing without the adapter is a requirement |
| D. Procedure only (interim, no hardware change) | Use a 3.3 V-logic USB-UART adapter; connect TX, RX, GND only (power pins disconnected); power the board from DC12 **before** connecting UART and remove UART **before** removing DC12; never connect an AVR-ISP tool or a 5 V-logic adapter; label the header | Avoids all paths while followed | Relies on discipline; P5 still possible if the order is not followed; mis-mate hazard remains |
**Recommendation:** A for the next hardware revision (optionally with B's sense pin if a level-shifting adapter is used), and D as the interim rule for any handling of the current design. C is not justified unless USB-only powering becomes a requirement. Decision required before implementation.

## 6. References
TI TPS82130 SLVSCY5F (abs. max, §7.3.2 100 % mode, §7.3.4 UVLO, §7.4.2 pre-biased start-up, ILIMF, RDP); TI PCA9306 data sheet (EN-low isolation); TI TPS3840 SNVSB03E (VPOR, VOL conditions); Espressif ESP8266EX data sheet Table 5-1 (VDD 2.5–3.6 V, VIH max 3.6 V, IMAX 12 mA; no injection or absolute-maximum table) and Table 5-3 (TX 170 mA typ.); DFRobot DFPlayer Mini manual (3.2–5.0 V, 20 mA standby); Bourns MF-MSMF (MF-MSMF200/16X: Ihold 2.00 A, Itrip 3.50 A, Vmax 16 V); USB 2.0 Specification §7.2.1 and §7.2.4.1; Silicon Labs CP2102/CP2102N and FTDI FT232R data sheets (example regulator ratings via web search, not re-read in full).

## 7. Tests NOT PERFORMED
All cases 1–12 on hardware; U3 reverse current vs VOUT with VIN open/loaded; rail voltage reached by UART phantom powering; U4 behaviour during phantom powering; programmer attach inrush on USB VBUS.
