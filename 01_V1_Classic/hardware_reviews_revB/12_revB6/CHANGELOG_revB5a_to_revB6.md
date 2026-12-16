# Change log — Rev B5a → Rev B6 (review candidate)

Working copy only: EasyEDA project `Dfplayer_Athan_V1_revB` (Sheet_1 `cb058f48a0ce438184a6d0da95785d86`, new Sheet_2 `cc2394f9f8cb4bc7af1df2ea44080daf`), branch `v1-stabilize`. Original schematic/PCB, `main`, `origin/main`, tag `v1.11.5` untouched. No PCB routing, ordering, fabrication or flashing.

## Sheet_1
- Removed: `5V_TO_3.1V` (AMS1117-3.3), C17 (22 µF Ta), R6, R12, R13, R14, R15, R17, R18, R19 (10 k 1206), plus 7 pure stub wires (netlist-verified: no pin changed net).
- R7, R8: value text `1K` → `1K 1%`; MPN Uni-Royal 1206W4F1001T5E, LCSC C4410 (footprint `R1206` unchanged).
- Notes: B3 note marks C17/AMS1117 as removed in B6; new short B6 note pointing to Sheet 2.
- Kept unchanged: C4, C10, C13 (values and nets), C16, R2, R3, all other parts and nets.

## Sheet_2 (new)
- U3 TPS82130SILR (C473914), footprint `USIP-8_TI_SIL0008D_TPS82130`; EN tied to VIN (+5V).
- C18 (Cin, +5V), C19, C20 (Cout, +3.3V): Samsung CL31A226KAHNNNE 22 µF 25 V X5R 1206 (C12891), footprint `C1206_SAMSUNG_REFLOW`.
- R26 316 k 1 % (0603WAF3163T5E, C25814), R27 100 k 1 % (0603WAF1003T5E, C25803): FB divider, footprint `R0603_UNIROYAL`.
- C21 3.3 nF C0G (CL10C332JB8NNNC, C55395): soft start, footprint `C0603_SAMSUNG_REFLOW`.
- PG → net EN (ESP-12F pin 3). EN RC: R28 2.7 k 1 % (0603WAF2701T5E, C13167) in series with C22 100 nF X7R (CC0603KRX7R9BB104, C14663) to GND.
  (Changed during implementation from “R28 330 Ω in series with PG” to keep PG sink current ≤ TI's specified 2 mA — see report §3.1.)
- RN1, RN2: Yageo YC164-JR-0710KL (C107374), footprint `RES-ARRAY_YAGEO_YC164_ISO4`. RN1: RESET, EN, GPIO16, GPIO13 → +3.3V. RN2: FLASH, GPIO2, GPIO2 → +3.3V; GPIO15 → GND.
- Explanatory notes on the sheet.

## Footprints created (personal library, server read-back verified)
`USIP-8_TI_SIL0008D_TPS82130` 5f0f60ea8aa04145b7ae6901ab7dc39b · `RES-ARRAY_YAGEO_YC164_ISO4` bdbfb6cf37c742dd8af0e8e8fb576b3b · `C1206_SAMSUNG_REFLOW` 9ed957363b1c472cbd9071d9f70f2d83 · `C0603_SAMSUNG_REFLOW` 4c997129d2cc4c26b97e0a64dbe7e4e4 · `R0603_UNIROYAL` 1f985aef624a40b9b9b3155777813701.

## Net changes (from `netlist_diff_revB5a_to_revB6.txt`)
+3.3V, +5V, GND, EN, RESET, FLASH, GPIO2, GPIO13, GPIO15, GPIO16 (resistor/regulator pins replaced); new nets U3_6 (FB), U3_8 (SS/TR), R28_2 (EN RC node). EN now also contains U3.7 (PG), R28.1. No other net changed.

## Placement count
54 → 55 (removed 10, added 11). Resistor arrays alone: −6.
