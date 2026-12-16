# Separate design alternative (NOT implemented): NMOS buffer between U4 RESET and EN

Purpose: make EN-low depend on a MOSFET specification instead of the TPS3840 VOL that TI does not specify during MR reset. Only to be reviewed if TI cannot confirm question 1 of `TI_QUERY_TPS3840_MR_VOL.md`.

Topology (two inverting stages, one dual N-MOSFET, e.g. onsemi NTJD4001NT1G, LCSC C190019, SC-88, datasheet `datasheets/onsemi_NTJD4001N.pdf`):
U4 RESET (open drain) — node A — R_A 100 kΩ to +3.3 V — gate Q1; Q1 drain = node B — R_B 100 kΩ to +3.3 V — gate Q2; Q2 drain = EN; sources to GND. Existing EN pull-ups unchanged.

| Item | Value | Class |
|---|---|---|
| U4 sink when reset | ≤ 3.476 V / 99 kΩ = 35 µA (1.8 % of 2 mA) | C |
| Node A low needed | < VGS(th),min of Q1 = 0.8 V at 25 °C (≈ 0.6 V at 85 °C with −3.2 mV/°C typ) | G / C (TC typical) |
| EN low when reset, VGS(Q2) ≥ 2.5 V | ≤ 0.74 mA × 2.5 Ω ≈ 2 mV (RDS(on) ≤ 2.5 Ω at VGS 2.5 V, 10 mA, 25 °C) | G + C |
| EN when released | Q2 off, IDSS ≤ 1 µA → ≤ 5 mV drop on 5 kΩ | G + C |
| Q1 on when released | VGS = rail ≥ 3.03 V > VGS(th),max 1.5 V | G |
| Rail below ≈ 2.5 V | RDS(on) not specified; below VGS(th) Q2 is off → EN ≤ rail | not guaranteed |
| Parts added | 1 dual NMOS + 2 resistors (+3 placements) | — |

Trade-offs: removes the MR-state VOL dependency (U4 then only has to pull node A below ≈ 0.6 V at 35 µA — still outside the tabulated test condition, but with large margin); guaranteed EN-low starts at VGS ≈ 2.5 V instead of U4's 1.5 V; two inversions, three extra placements, propagation ≪ 1 µs. Recommendation: wait for TI's answer.
