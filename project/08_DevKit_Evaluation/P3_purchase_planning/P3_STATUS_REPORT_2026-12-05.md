# Status report — approved steps of 2026-12-05

Tags: [V] verified · [C] calculated · [S] secondary · [NP] not performed · [BLOCKED].

## 1. Awqaf letter
Draft in Arabic and English: `audit/P1_specs/12_AWQAF_LETTER_DRAFT.md` (not sent). It covers: Abu Dhabi and Al Ain tables for ≥ 1 year; calculation method, adjustments, coordinates and rounding; confirmation of 12:45 pm from 2 January 2026; written permission/licence terms for sermon audio (device storage, home-server caching, our redistribution, commercial sale, attribution); any official API or feed; optional Eid announcement channel.
The official-reference comparison stays **BLOCKED**. All existing prayer-time comparisons are labelled astronomical-reference comparisons, not official UAE validation. The Friday time stays configurable.

## 2. V1 freeze (F1–F3) — done
Tag `v1-common-baseline-1` → `a83ec41`; commit `e36aa79` adds only `tools/v1_freeze/` (guard + baseline + README). A clean build of the tag gives images **byte-identical** to Phase 1 (nodemcu `b9e3bb58…`, esp12f_pcb_v1 `287d6dec…`); 23/23 host tests pass; the guard passes on HEAD and fails/passes as designed in 6 checks. Bundle backup refreshed and verified. Evidence: `audit/P1_specs/09_V1_FREEZE_EVIDENCE.md`. No V1 firmware, hardware or `common/lib` change; nothing pushed.

## 3. Licensing / provenance (revision 2)
`audit/P1_specs/10_LICENSING_AND_PROVENANCE.md`: Q1 recorded as **UNKNOWN pending confirmation**. No attribution to the owner, no claim of independent authorship. New evidence: the engine's formatting matches the project's own `prayer.cpp` workflow (so it is not a verbatim paste of a published library file). Its identifier set matches the LGPL-3.0 PrayTimes C++ port. No identical code was found publicly, and the "UAE 18.25°/18.13°" values appear in no published method. Recommendation for commercial compatibility: keep project code proprietary for now, use a third-party policy (permissive allowed; LGPL with a relink compliance package; no GPL/RPSL in commercial firmware), and use a replacement engine of known licence for ESP32 products. Rights register template for Q2/Q3: `audit/P1_specs/10_RIGHTS_REGISTER_TEMPLATE.csv` (all rights fields "unknown").
Observation: V1 already has a manual-play "Eid Takbeerat" button (since v1.10.0). Nothing was changed.

## 4. Purchase
Order-ready record: `audit/P3_devkit/P3_PURCHASE_RECORD_2026-12-05.md`. Revised total **$298.54 + $14.93 VAT = $313.47** before shipping, within the $324.07 approval. **Not ordered:** I cannot purchase. Blocking items: S3 N16R8 kit source not confirmed, one speaker substituted (out of stock), shipping only at checkout.

## 5–6. P3 test results and pass/fail
**NOT PERFORMED.** The kits have not been purchased and no ESP32 toolchain is installed. There are no measured RAM, flash, CPU or audio results, and no pass/fail verdicts yet.
Prepared instead (evaluation directory, outside the repository): `evaluation/P3_devkit_test_firmware/`, containing ESP-IDF 5.5 firmware source (MP3 + HTTPS download + authenticated web server + 1 Hz scheduler emulation + metrics + fault injection), the TLV320DAC3100 init sequence taken from the TI datasheet example and adapted to BCLK-PLL (constraints checked [C]), and host tools for capture, web load, analysis and test media. The host tools were self-tested on synthetic data only. **The firmware is not yet compiled.** A compile-and-fix iteration is expected once a toolchain exists.

**Approval needed:** install an ESP32 toolchain (ESP-IDF 5.5.x via Espressif's installer, about 2–3 GB, outside the repository). This is a new dependency, so I have not installed it. The project path contains spaces, so a `subst` drive may be needed.

## 7. Remaining risks (top)
| # | Risk | Status |
|---|---|---|
| R1 | Prayer times vs official UAE tables unknown | BLOCKED on official data |
| R2 | Engine provenance unknown → unusable for commercial ESP32 products | open; replacement recommended |
| R3 | C3 has no FPU: float decoders (minimp3) may not keep up; fixed-point/Espressif decoder dependence | to be measured (both decoders built in) |
| R4 | C3 RAM with TLS + MP3 + web | to be measured |
| R5 | TLV320DAC3100: speaker ≈ 2 W at 5 V [C]; headset detection behaviour without MICBIAS; class-D signal routing | bench |
| R6 | S3 N16R8 dev-kit availability | owner decision |
| R7 | Sermon rights and Awqaf data access | awaiting reply to letter |
| R8 | LGPL obligations already apply to V1 distribution | documented; compliance package needed before any sale |
| R9 | Evaluation firmware uncompiled — API mismatches possible | compile iteration after toolchain approval |
| R10 | V1 physical validation and field backup still pending | unchanged (NP) |

## Recommendation for the next phase (not started)
1. Owner: send the Awqaf letter; place the order (with an S3 source decision); confirm the toolchain installation.
2. Then: compile the evaluation firmware for both targets with both decoders, run P3 §3 on the kits, and report measured results against the pass criteria. The C3/S3 role decision follows from that data.
3. In parallel (no hardware needed): Q2/Q3 rights review by the owner, and selection of the replacement prayer engine (port + host tests against the astronomical reference). Its official validation waits for Awqaf data.
No product PCB, firmware integration, production component selection or release is proposed before these results.
