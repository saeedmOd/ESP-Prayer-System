# V1 Hardware Revision B — Schematic Corrections D2 and D8

Status: **schematic only.** The PCB has not been updated, routed or fabricated. Nothing here is a physical test result.

## 1. Working copy and preserved originals
| Item | Identity | State |
|---|---|---|
| Working copy | EasyEDA project **Dfplayer_Athan_V1_revB**, sheet id `cb058f48a0ce438184a6d0da95785d86` | saved, contains D2 + D8 |
| Original schematic | EasyEDA project Dfplayer_Athan_AC, Sheet_1 `a2c6d633…` | **untouched in this step** (still `modified: false`; contains the review edits made earlier with approval) |
| Original PCB | `PCB_Dfplayer_Athan copy` `d849f4c4…` | untouched (has unsaved edits from before; snapshot taken) |
| Original netlist (before any session edit) | `revA_original_netlist.net` | preserved |
| Netlist before rev B | `revA_session_netlist_before_revB.net` | preserved, identical to the Phase 0 "after edits" netlist |
| Pre-change JSON snapshots | audit `V1_hardware_revB/00_pre_change_snapshot/` | sheet JSON identical to the Phase 0 snapshot |

The working copy was created from the sheet source as a new document and saved as a new project. Its netlist was verified identical to the original **before** any edit. EasyEDA's "Update from Library" prompt for the new project was **cancelled**, so no symbols or footprints changed version.

## 2. ESP-12F pin numbering — verified against Ai-Thinker ESP-12F Specification (Table 2.2, 2.3; application circuit)
Footprint `WIFIM-SMD_ESP-12F-ESP8266MOD` (LCSC C82891) pads 1–16 use the datasheet's 16-pin numbering; pads 17–22 are the
bottom flash pads (CS0, MISO, IO9, IO10, MOSI, SCLK — "not available" per Ai-Thinker). Pad 1 (RST) sits at the antenna end,
as in the datasheet's top view. Note: the datasheet's *application circuit* drawing uses 22-pad numbering (GND = 15 … TXD0 = 22);
the pin table (2.2) is the reference used here.

| Pad | Datasheet function | Symbol pin name | rev B net |
|---|---|---|---|
| 1 | RST | RST | RESET |
| 2 | ADC | ADC | ADC |
| 3 | EN | EN(CH-PD) | GPIO3 |
| 4 | GPIO16 | GPIO16 | GPIO16 |
| 5 | GPIO14 | GPIO14 | GPIO14 |
| 6 | GPIO12 | GPIO12 | GPIO12 |
| 7 | GPIO13 | GPIO13 | GPIO13 |
| 8 | VCC | VCC | +3.3V |
| 9 | GND | GND | GND |
| 10 | GPIO15 | IO15 | GPIO15 |
| 11 | GPIO2 | IO2 | GPIO2 |
| 12 | GPIO0 | IO0 | FLASH |
| 13 | GPIO4 | IO4 | GPIO4 |
| 14 | GPIO5 | IO5 | GPIO5 |
| 15 | RXD/GPIO3 | RXD0 | RX |
| 16 | TXD/GPIO1 | TXD0 | TX |

## 3. Boot strapping (datasheet Table 2.3, running mode: EN=1, RST=1, GPIO15=0, GPIO0=1, GPIO2=1, TXD0=1)
| Strap | Pad | Required | Net | Pull-ups | Pull-downs | Other loads | Result |
|---|---|---|---|---|---|---|---|
| EN | 3 | high | `GPIO3` | R19(10K)->+3.3V, R3(10K)->+3.3V | - | BUTTON2-2, 27-1, ESP-12F-3, 27-2 | PASS |
| RST | 1 | high | `RESET` | R2(10K)->+3.3V, R6(10K)->+3.3V | - | RESET1-1, BUTTON2-1, 2-1, ESP-12F-1, 2-2 | PASS |
| GPIO15 | 10 | low | `GPIO15` | - | R18(10K)->GND | R7(1K)->Q1_2, ESP-12F-10 | PASS |
| GPIO0 | 12 | high | `FLASH` | R15(10K)->+3.3V | - | ESP-12F-12, FLASH1-1 | PASS |
| GPIO2 | 11 | high | `GPIO2` | R17(10K)->+3.3V, R14(10K)->+3.3V | - | SW1-1, ESP-12F-11 | PASS |
| TXD0 | 16 | high | `TX` | - | - | OLED_I2C-3, ICSP1-1, ESP-12F-16 | PASS |

Conditions that still select a non-run mode (by design or accepted): FLASH key (GPIO0) held at power-up → UART download
(intended); encoder push switch (GPIO2) held at power-up → invalid boot; button "27"/BUTTON2-2 hold EN low → chip disabled.
GPIO15 also feeds the buzzer transistor base through R7 1 kΩ; the base-emitter path only pulls further toward ground (safe for the strap).

## 4. Changes (rev A session state → rev B)
| Change | Decision | Objects |
|---|---|---|
| DFPlayer UART corrected: GPIO14 (ESP TX) → R16 → DFPlayer RX; DFPlayer TX → R1 → GPIO12 (ESP RX) | D2 | net labels on R16.1 / R1.1 swapped |
| 220 V section removed | D8 | **AC1** (XY126V-5.0-2P), **F3** (fuse holder), **R20** (471KD10 varistor), **U18** (HLK-type 5V-700mA module); nets L, N, U18_2; L/N flags and labels; 6 wires; "AC to 5V" text |
| +5 V / GND capacitor buses re-closed after removing U18 wires | D8 | 2 new wires (C8/C2 to AMS1117 input; C8 to GND bus) |
| DC12 becomes the 5 V input (external certified isolated adapter) | D8 | DC12.1: 12V → +5V |
| POWER1 LED moved from the removed 12 V net to +5V | D8 consequence | POWER1.A: 12V → +5V |
| Revision notes on the sheet | — | 2 text annotations |

Component values: unchanged in rev B. Net-level diffs: `netlist_diff_current_to_revB.txt` (this step) and
`netlist_diff_original_to_revB.txt` (cumulative from the original design).

## 5. ERC
EasyEDA Std 6.5 exposes no electrical-rules checker through its scripting interface, so two checks were run:
1. **Rule-based ERC on EasyEDA's own netlist export** (authoritative connectivity):

| Result | Rule |
|---|---|
| PASS | firmware ROTARY_CLK_PIN=GPIO13 (ESP-12F pin 7) |
| PASS | firmware ROTARY_DT_PIN=GPIO16 (ESP-12F pin 4) |
| PASS | firmware ROTARY_SW_PIN=GPIO2 (ESP-12F pin 11) |
| PASS | firmware STOP_BTN_PIN=GPIO0 (ESP-12F pin 12) |
| PASS | firmware BUZZER_PIN=GPIO15 (ESP-12F pin 10) |
| PASS | firmware I2C_SDA_PIN=GPIO4 (ESP-12F pin 13) |
| PASS | firmware I2C_SCL_PIN=GPIO5 (ESP-12F pin 14) |
| PASS | firmware DFPLAYER_RX_PIN=GPIO12: ESP RX <- R <- DFPlayer TX |
| PASS | firmware DFPLAYER_TX_PIN=GPIO14: ESP TX -> R -> DFPlayer RX |
| PASS | boot strap EN (pin 3) must be high |
| PASS | boot strap RST (pin 1) must be high |
| PASS | boot strap GPIO15 (pin 10) must be low |
| PASS | boot strap GPIO0 (pin 12) must be high |
| PASS | boot strap GPIO2 (pin 11) must be high |
| PASS | boot strap TXD0 (pin 16) must be high |
| PASS | D8: no mains / 12 V nets remain |
| PASS | D8: mains components removed |
| PASS | 5 V input DC12: pin1 +5V, pins 2/3 GND |
| PASS | ESP-12F VCC=+3.3V (pin 8), GND (pin 9) |
| PASS | AMS1117: In=+5V, Out=+3.3V, GND |
| PASS | DFPlayer VCC on +5V |
| PASS | no power-to-ground merge |

   Single-pin nets: `GPI10` (ESP-12F pad 20, a flash pin; pre-existing label, no connection).
   Unconnected pins (all intentional or pre-existing): 5V_TO_3.1V: 4(TAB); AUX1: 4(4); BUTTON2: 3(3), 4(4); ESP-12F: 17(CS0), 18(MISO), 19(IO9), 21(MOSI), 22(SCLK); FLASH1: 2(2), 4(4); RESET1: 2(2), 4(4); SW1: MT1(MT1), MT2(MT2); U1: BUSY(BUSY), USB-(USB-), USB+(USB+), ADKEY2(ADKEY_2), ADKEY1(ADKEY_1), IO2(IO_2), IO1(IO_1).
2. **Structural check** (dangling wires/labels): 62 findings on the original vs 59 on rev B — none new except
   `gge226557 runs through A` (a wire crossing the sheet-frame graphic, as the removed U18 wire did). Most findings are wires
   ending on net flags, which the checker does not count as connections; connectivity is confirmed by the netlist above.

## 6. Remaining hardware risks (not changed in rev B — each needs a decision or an approved change)
| # | Risk | Basis | Recommendation |
|---|---|---|---|
| R1 | **No input protection on the 5 V jack.** The same DC005 jack was a 12 V input in rev A; a 12 V adapter would over-voltage the DFPlayer, LCD and buzzer on +5V. No fuse, reverse-polarity or over-voltage protection. | netlist | add PTC/fuse + TVS (+ reverse protection); silkscreen "5 V ONLY"; specify adapter (≥ 2 A, estimate pending power measurement) |
| R2 | **I²C pull-ups to 5 V.** LCD1 (PCF8574 backpack) is powered from +5V; if its on-module pull-ups are fitted, SDA/SCL (GPIO4/5) idle at 5 V. Ai-Thinker lists I/O V_IH max 3.6 V. | datasheet §3 | remove backpack pull-ups and fit 3.3 V pull-ups, or add a level shifter; measure first (validation B1) |
| R3 | **No 100 nF ceramic at ESP-12F VCC.** Datasheet application circuit: 10 µF + 100 nF at VCC; rev B has C13 100 µF electrolytic only near the module. | datasheet §5 | add 100 nF + 10 µF ceramic at pad 8 |
| R4 | **AMS1117 TAB (pin 4) unconnected.** The tab is the output/thermal pad; without a net it gets no copper on the PCB. | netlist | connect TAB to +3.3V |
| R5 | **R16 = 10 kΩ in the DFPlayer RX line**; repo docs and DFRobot guidance use 1 kΩ. Likely adequate at 9600 Bd but unverified. | schematic vs docs | decide 1 kΩ vs 10 kΩ; verify on bench |
| R6 | **TXD0 shared with the OLED header SCL** (net `TX`). Corrupts serial debug/programming when an OLED is fitted. | netlist | move OLED SCL to GPIO5 |
| R7 | **A0 divider** R11 100 kΩ / R9 47 kΩ gives about 1.06 V for 3.3 V input; the datasheet ADC range is 0–1 V. | datasheet Table 2.2 | R9 → 33 kΩ, if A0 is used (BUSY monitoring decision) |
| R8 | **EN button "27" and BUTTON2 pin 2 hold the chip disabled**; net still named `GPIO3`. Header labels (Test Athan/Mute) do not match. | netlist | rename net to EN; rework or remove the BUTTON2 header |
| R9 | **POWER1 LED now duplicates the "1V" 5 V indicator.** | netlist | optional removal |
| R10 | **PCB not updated.** `PCB_Dfplayer_Athan copy` still holds the mains footprints and the rev A netlist, with the antenna under the LCD and overlapping footprints (Phase 0 review). | PCB snapshot | create a rev B PCB from this schematic before any layout work |
| R11 | **ESP-12F supply:** datasheet asks for ≥ 500 mA; AMS1117 from 5 V dissipates about (5 − 3.3) V × I. | datasheet §1, §5 | confirm current and temperature on the bench |
