# Rev B4 — Footprint verification (DC12 replacement, F1 dedicated footprint)

Working copy: EasyEDA **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86`. Originals unchanged (`originals_check_after_revB4.json`).
Classification: schematic / library review only. No PCB routed. Not approved for fabrication.

## DC12 — Same Sky (CUI Devices) PJ-002AH, LCSC C2961147 (replaces SOFNG DC005 C111567)
Source: CUI Devices datasheet *MODEL: PJ-002AH*, rev 1.04 dated 10/30/2019 (`datasheets/SameSky_PJ-002AH.pdf`, LCSC mirror of the manufacturer PDF; render `06_revB3_review/datasheet_renders/pj002ah_p2.png`).

| Item | Datasheet | Rev B4 |
|---|---|---|
| Rated current / voltage | **5.0 A**, 24 Vdc (stated on p.1 and in Features) | > 2 A requirement; 3 A preferred → met |
| Centre pin | Ø 2.0 mm; mating plug Ø 5.5 mm, insertion depth 9.0 mm | 5.5 × 2.1 mm barrel plug |
| Contact resistance | 30 mΩ (closed circuit) / 50 mΩ (to plug) max | |
| Operating temperature | −25 to +85 °C | |
| Terminal functions (schematic block) | 1 = centre pin; 2 = sleeve contact; 3 = switch contact | symbol pin 1 → VIN_5V_RAW (+), pins 2 and 3 → GND |

Footprint `DC-IN-TH_PJ-002AH` (LCSC library uuid `dd5f8589497645a890752a58cc7f8524`) vs CUI *PCB LAYOUT – TOP VIEW*:

| Check | CUI layout | Library footprint | Result |
|---|---|---|---|
| Pin 1 position | 3.0 mm behind pin-3 centre line, on the 1–2 row | x = −3.00, y = +2.35 | ✔ |
| Pin 2 position | 3.0 mm in front of pin-3 centre line, same row as pin 1 | x = +3.00, y = +2.35 | ✔ |
| Pin 3 position | on the centre line, 4.7 mm from the 1–2 row | x = 0.00, y = −2.35 (Δy = 4.70) | ✔ |
| Pin 1 slot | 1.00 × 3.50 mm, long axis across the jack axis | 1.00 mm slot, 3.50 mm long, vertical | ✔ |
| Pins 2, 3 slots | 1.00 × 3.00 mm (pin 3 rotated 90°) | 1.00 × 3.00 mm, pin 3 horizontal | ✔ |
| Body / mouth direction | front face 10.7 mm from pin-3 line, body 14.4 mm | silk x = −3.70 … +10.70 mm (14.4 mm) | ✔ (not mirrored) |
| Terminal thickness vs slot | 0.25 / 0.36 / 0.40 mm blades | 1.0 mm slot width | ✔ clearance |
| Annular ring | — | pads 1.8–2.0 × 4.0–4.5 mm around 1.0 mm slots | ✔ ≥ 0.4 mm |

Symbol pin numbers (1, 2, 3) are the same numbers as the CUI terminals and the footprint pads; connectivity is unchanged from rev B3.

## F1 — Bourns MF-MSMF200/16X-2: dedicated footprint `F1812_BOURNS_MF-MSMF_STYLE2`
Source drawing: Bourns *MF-MSMF Series – PTC Resettable Fuses*, p.7 "Product Dimensions — Style 2 — Recommended Pad Layout" (`datasheets/Bourns_MF-MSMF.pdf`, render `06_revB3_review/datasheet_renders/bourns_p7.png`). The p.4 dimension table lists MF-MSMF200/16X as **Style 2** (A 4.37–4.83, B 3.07–3.41, C 0.70–1.60, D 0.30–1.20, E 0.20–0.65 mm).

Style 2 recommended pads: 2.95 ± 0.10 mm (across), 1.68 ± 0.05 mm (along), 3.1 ± 0.10 mm gap between pads.

Created in EasyEDA as a personal library footprint, uuid **`ca86c685b5ca42958b2b43783e45fbf6`**, and bound to F1 (`puuid`). Independent check on the copy read back from the EasyEDA server (`F1812_BOURNS_MF-MSMF_STYLE2_server_copy.json`):

| Check | Required | Measured | Result |
|---|---|---|---|
| Pad count / numbers | 2 / 1, 2 | 2 / 1, 2 | PASS |
| Pad width (along the part axis) | 1.68 ± 0.05 | 1.680 | PASS |
| Pad height (across) | 2.95 ± 0.10 | 2.950 | PASS |
| Inner gap | 3.10 ± 0.10 | 3.100 | PASS |
| Pitch (derived) | 3.10 + 1.68 = 4.78 | 4.780 | PASS |
| Overall | 4.78 + 1.68 = 6.46 | 6.460 | PASS |
| Same row, symmetric about origin | — | y equal, x = ±2.390 | PASS |
| Orientation | long pad side across the 1–2 axis | h > w, rotation 0 | PASS |
| Layer | SMD top | layer 1 | PASS |
| Body fit | A max 4.83 → ends at ±2.415 | pads span ±1.55 … ±3.23 | ends land on pads ✔ |

Non-copper: silk lines at y = ±1.855 mm between the pads (clear of copper by 0.25 mm), Document-layer courtyard ±3.48 × ±1.73 mm, assembly outline = body max 4.83 × 3.41 mm. No paste/mask overrides (EasyEDA defaults). F1 is non-polar.
Not verified: solder-mask/paste behaviour on the fabricator's process, 3D model (none attached).

## Carried over from rev B3 (unchanged)
D1 (pin 1 = K, C83333), U2 (C33196 land; TI DCU0008A land preferred — still open), C17, C14/C16, R21–R25, R1/R9/R16, AMS1117 — see `07_revB3_deliverables/FOOTPRINT_VERIFICATION_revB3.md`.
