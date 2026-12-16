# V1 ESP-12F board — open items (Rev B6.1a review package (addendum rev. 2 + ICSP back-powering decisions), 2026-12-04)

Status: **OPEN** · **VERIFIED** (manufacturer documentation only) · **CALCULATED** · **PROPOSED** · **NOT PERFORMED** (physical) · **CLOSED**.
PCB layout / routing / fabrication / ordering: NOT APPROVED. Original schematic and PCB unchanged (hash-checked). Design direction approved by owner; layout not approved.

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 wiring and TI DCU0008A land | VERIFIED |
| 2 | LCD backpack pull-up measurement + I2C sink-current recalculation | NOT PERFORMED |
| 3 | C4/C10/C13 Nichicon UWT1C101MCL1GB (provisional engineering approval) | VERIFIED |
| 4 | Capacitor lifetime at real enclosure temperature | OPEN |
| 5 | C10 ripple on DFPlayer 5 V rail (C10 unchanged) | NOT PERFORMED |
| 6 | Panasonic EEE-FK1C101P alternate land pattern | OPEN |
| 7 | AMS1117 / C17 | CLOSED (removed in B6) |
| 8 | TPS82130 circuit per TI application (U3, C18–C21, R26, R27) | VERIFIED (datasheet) |
| 9 | VOUT tolerance 3.216–3.442 V PWM, ≤ 3.476 V PSM | CALCULATED |
| 10 | Cin/Cout Samsung CL31A226KAHNNNE derating (Cin ≥ 11.6 µF, Cout ≥ 2 × 15.0 µF) | VERIFIED data / CALCULATED |
| 11 | Complete +3.3 V output-capacitance table: worst 190 µF initial (ceramic 30.1 µF), max 289 µF; inrush 0.30–0.71 A | CALCULATED |
| 12 | MLCC/Al-cap ambient temperature (X5R ≤ 85 °C) — enclosure temperature unknown | OPEN |
| 13 | C4 kept as additional +3.3 V output bulk (owner decision) | CLOSED (decided) |
| 14 | **ESP EN reset network (B6 rejected):** U4 TPS3840DL30, PG → MR, RESET → EN, C23 1 nF (tD 0.34–0.97 ms), C24 100 nF, R28 1 k + C22 10 nF filter | VERIFIED (datasheets) / CALCULATED — **awaiting owner review** |
| 15 | PG sink ≈ 34 µA (≤ 69 µA if R_MR 50 k); U4 sink ≤ 0.73 mA static, ≤ 4.2 mA peak (5 mA rec.) | CALCULATED |
| 16 | EN ≤ 0.2 V while reset (VDD ≥ 1.5 V); release step ≤ 22.7 % VIO (< 25 %); VIL→VIH transit 48–76 µs; ≥ 0.2 ms reset on any fault | CALCULATED |
| 17 | TPS3840 VOL for MR-initiated reset not separately tabulated by TI (same output) | OPEN (bench check) |
| 18 | CT discharge time after very short faults (TI caution: shorter tD) | NOT PERFORMED |
| 19 | Power-up / brown-out / power-removal / repeated-cycling EN scope tests | NOT PERFORMED |
| 20 | Reset-loop margin: rail dip must stay < 171 mV worst case (U4) / ≈ 190 mV (PG) | NOT PERFORMED |
| 21 | TPS82130 ripple, PSM, load transient, thermal, EMI | NOT PERFORMED |
| 22 | U3 TI SIL0008D footprint geometry | VERIFIED |
| 23 | Fabricator review (assumed JLCPCB): copper gaps 0.15 mm = JLC limit (pass); mask webs 0.25 mm (pass) | VERIFIED vs published rules — fabricator not formally selected |
| 24 | U3 EP paste split to 2 × 1.04 × 0.85 mm, 0.12 mm stencil | OPEN (action defined, at stencil/layout) |
| 25 | U3 EP thermal vias (0.20/0.35 mm or 0.30/0.45 mm, tented/plugged or filled-capped) | OPEN (action defined, at layout) |
| 26 | U4 footprint = TI DBV0005A land (LCSC SOT-23-5 read back) | VERIFIED |
| 27 | U3/U4 symbol pin electrical types “undefined” (EasyEDA API did not apply edit) | OPEN (cosmetic, documented) |
| 28 | RN1/RN2 YC164-JR-0710KL + custom Yageo land, pin mapping | VERIFIED |
| 29 | RN placement / fan-out | PROPOSED (desk check) — layout NOT PERFORMED |
| 30 | Duplicate pull-ups kept (R2‖RN1e1, R3‖RN1e2, RN2e2‖RN2e3) | OPEN (separate proposal later) |
| 31 | C16 / C22 Yageo stock-0 | CLOSED — Samsung CL10B104KB8NNNC (C1591) / CL10B103KB8NNNC (C1589) |
| 32 | BOM MPN verification against LCSC catalogue | VERIFIED (corrections R2/R3, R11 maker, ICSP1, SPIKER1) |
| 33 | C2, C7 220 µF electrolytic MPN | OPEN / TBC |
| 34 | BUZ1 real MPN (current entry is an LCSC placeholder) | OPEN / TBC |
| 35 | BUTTON2 (1×5) and OLED_I2C (1×4) header MPNs; OLED pin order | OPEN / TBC |
| 36 | U1 DFPlayer and LCD1 modules (off-board) exact MPN | OPEN / TBC |
| 37 | R11 availability (LCSC stock 0) | OPEN |
| 38 | Q1 onsemi BC547BZL1G — LCSC code | OPEN (MPN verified) |
| 39 | C8 legacy “CAPASITOR 0805” footprint vs Samsung land | OPEN |
| 40 | F1 supplier (not in LCSC) / custom-footprint mask & paste | OPEN |
| 41 | 5 V input not protected against 9–12 V or reverse polarity | OPEN (documented limitation) |
| 42 | No Rev B6.1 PCB exists; original PCB still holds old design | OPEN — layout not approved |
| 43 | All bench tests | NOT PERFORMED |
| 44 | NodeMCU field-unit backup (awaiting owner's physical COM7 identification) | NOT PERFORMED |
| 45 | EN noise immunity with external BUTTON2 wiring (no EN capacitor in B6.1a); optional DNP capacitor footprint only with re-analysis | NOT PERFORMED |
| 46 | Separate proposal (not implemented): remove one duplicate EN pull-up → 10 kΩ, 0.37 mA | PROPOSED (separate) || 47 | External EN paths: BUTTON2 pins 1/2 must be passive switches to BUTTON2 pin 5 (GND) only; actual wiring not verified | OPEN |
| 48 | ICSP1 back-powering: analysed (`ICSP_BACKPOWER_ANALYSIS.md`, 12 cases). Unsafe: programmer 5 V with main power (USB VBUS back-drive, USB 2.0 §7.2.1), programmer 5 V without main (unfused, 562 µF vs USB 10 µF), programmer 3.3 V (rail + undocumented U3 reverse path to +5 V), AVR-ISP mis-mate, 5 V-logic adapters. Safe only: main power on + 3.3 V-logic TX/RX/GND | ANALYSED (C/A) — corrective option decision OPEN |
| 49 | Scope tests: power-up, unplug, slow/fast collapse, rapid cycling, injected PG/MR/VDD pulses (1–100 µs, repeated), MR-state VOL at 0.74 mA over temperature, U4 VDD minimum during Wi-Fi/DFPlayer activity | NOT PERFORMED |
| 50 | ICSP corrective option: A (UART-only keyed header, power pins removed, optional 470 Ω on TX/RX) recommended; B sense-only pin; C ideal-diode/power-mux; D procedure (interim) | PROPOSED — awaiting owner decision; not implemented |
| 51 | TPS82130 reverse current VOUT → VIN (body path) not documented by TI | OPEN (TI query / measurement) |
| 52 | ESP8266 I/O injection (phantom-power) current not specified by Espressif | OPEN |
| 53 | Programmer type for the ESP-12F board not defined (power-pin direction, logic level, regulator rating) | OPEN |
| 54 | ADC_EX shares the programming header (would move under option A) | OPEN |
| 55 | Interim rule: 3.3 V-logic adapter, TX/RX/GND only, DC12 powered before connecting UART, no AVR-ISP tools | PROPOSED (procedure) |
| 56 | UART TX/RX series resistors: not selected; timing not limiting (calc. < 5 % of bit time up to 1 kΩ, assumed capacitances); no Espressif injection limit → interface buffer with specified Ioff to be evaluated | UNDER EVALUATION / OPEN |
| 57 | Real adapter/cable capacitance and output impedance; UART edge measurement at 460 800 Bd | NOT PERFORMED |
