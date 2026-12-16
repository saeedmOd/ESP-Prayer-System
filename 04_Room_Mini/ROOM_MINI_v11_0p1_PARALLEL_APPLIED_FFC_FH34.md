# Room Mini — v11: 0.1 % parallel pairs applied, FFC = Hirose FH34SRJ

Date: 2026-12-07 · Tags: [V] datasheet · [W] web/library snapshot · [C] calculated · [A] assumption · [P] proposed · [NP] not performed
No PCB, fabrication, ordering, flashing. FreeCAD v00/v01 unchanged.

## 1. Applied on Sheet 1 (saved; backup `electronics/RM_PROTECTION_v04_easyeda/backups/pre_parallel_0p1_20261207/`)
| Function | Ch A | Ch B | Equivalent | Nominal error |
|---|---|---|---|---|
| Rt (parallel) | R20 4.75k ∥ R100 63.4k | R10 ∥ R104 | 4418.9 Ω | −0.024 % |
| Rb (parallel) | R22 165k ∥ R101 499k | R12 ∥ R105 | 123 998.5 Ω | −0.0012 % |
| Rh (parallel) | R25 220k ∥ R102 220k | R15 ∥ R106 | 110 000 Ω | 0 |
| Rc (parallel) | R23 6.2k ∥ R103 6.2k | R13 ∥ R107 | 3 100 Ω | +0.32 % (open-detect only) |
| R40 (series) | R108 1.4k (+3V3 → NTC_C_MID) + R40 6.8k (NTC_C_MID → BAT_NTC_ADC) | — | 8 200 Ω | 0 |

Rc: 390 Ω / 1.18k / 1.91k / 1.35k / 1.74k 0.1 % have no LCSC listing → used the stocked 6.2k (C136948) in parallel. Effect [C]: open-sensor threshold ratio 0.97003 → 0.96993 (negligible); no effect on the 45 °C cut.
Hot-cut effect [C]: reference ratio 0.553571 → 0.553568, Rt −0.024 % → total shift ≈ +0.006 K → worst case 44.31 °C ≤ 45 °C (margin ≈ 0.69 K).
FMEA (v10 §3): every single open/short in Rt, Rb, Rh pairs moves the cut earlier or produces an open-sensor fault; Rb element-short = Rb 0 is identical to the pre-existing single-resistor short (covered by channel B).

Parts / stock (EasyEDA-LCSC snapshot 2026-12-07 [W]): 4.75k C705865 (4 500), 63.4k C326723 (4 440), 165k C95612 (16 780), 499k C517413 (460), 220k C326764 (4 800), 6.2k C136948 (540), 1.4k C136956 (4 790), 6.8k C705876 (2 580). Total new 0603 parts: 9.

Verification: 172 parts; 0 EasyEDA problems; vs saved baseline v10 exactly 19 pins changed, all as intended (R100–R108 + R40.1 → NTC_C_MID); 0 unexpected, 0 removed; no pin in two nets; 0 duplicate internal IDs. New baseline `v09_exports/pin_net_baseline_v11.json`.

## 2. FFC connector — Hirose FH34SRJ-12S-0.5SH(50), LCSC C424659 (386 pcs, $0.168 [W])
From the Hirose FH34(S) catalog [W – PDF not yet archived locally]: 0.5 mm pitch, **1.0 mm above board**, back-flip actuator, FPC/FFC 0.3 ± 0.03 mm, 0.5 A per contact (70 % when all contacts loaded → 0.35 A), 50 V AC, −55…+85 °C, 20 mating cycles; **FH34SRJ = top-and-bottom (dual) contact**.

Consequence for the cable rule [C]:
- Dual contact accepts the FFC with contacts facing either way, so the cable face no longer blocks a wrong insertion — the pin mapping is set only by geometry and by whether the cable end is flipped.
- Planned geometry (main PCB below, top PCB above, J25 and J26 both on the component side, cable U-loop): **1:1** with opposite-side-contact cable (Type D), as recorded.
- Risk: a flipped/twisted cable end still fits a dual-contact connector and would reverse 1↔12 (VSYS onto BUZZER_EN). Therefore keep: BOM text "contacts on opposite sides", pin-1 marks on both PCBs' silkscreen, and the mandatory continuity check J25.1↔J26.1 / J25.12↔J26.12 before first power.
- Currents on the link ≪ 0.35 A [C].
- Archive the Hirose datasheet in `datasheets/` [NP].

## 3. microSD alternative (in case the Molex 104031 drawing is not available)
- Molex 503182-1852 (push-push, card detect; LCSC C587953, library footprint SIM-SMD_5031821852) — **no LCSC stock listing** at query time.
- Search continues (rate-limited) for a push-push socket with card-detect, library footprint and LCSC stock [NP].
