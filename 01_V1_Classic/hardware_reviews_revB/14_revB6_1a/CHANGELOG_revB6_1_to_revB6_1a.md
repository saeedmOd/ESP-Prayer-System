# Change log — Rev B6.1 (31e1bc1) → Rev B6.1a

- Sheet_2: removed R28 (1.0 kΩ) and C22 (10 nF) — EN noise filter that loaded U4 RESET with a 4.2 mA transient outside TI's VOL specification. EN now = ESP-12F.3, R3.2, RN1.2, U4.1, button 27, BUTTON2.2.
- Sheet_2 notes updated (Rev B6.1a).
- No other part, value or net changed (`netlist_diff_revB6_1_to_revB6_1a.txt`). Placements 58 → 56.
- Addendum `REVB6_1a_RESET_ADDENDUM.md`: RESET VOL, MR pulse width (typical-only correction), CT/start-up timing, threshold margin, power sequences.

## Addendum rev. 2 (this pass) — no circuit change
- Sheet_2 note text updated only (tD stated as calculated, not a guaranteed minimum; VOL guarantee limited to under-voltage reset; BUTTON2 passive-only). Netlist verified identical to commit 6157687.
- `REVB6_1a_RESET_ADDENDUM.md` rewritten: guarantee/typical/calculation/assumption/test table, full tSTRT/tD/t_rel equations, short-fault CT analysis, U4 VDD minimum-voltage table, below-VPOR behaviour, external EN/rail paths.
- New: `TI_QUERY_TPS3840_MR_VOL.md` (draft for the owner to post), `ALT_EN_NMOS_BUFFER_evaluation.md` (separate alternative, not implemented).
- OPEN_ITEMS and BOM notes updated accordingly.
