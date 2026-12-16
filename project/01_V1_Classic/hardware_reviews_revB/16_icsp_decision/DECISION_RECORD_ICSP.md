# Decision record — ICSP1 back-powering (2026-12-04)

Basis: `ICSP_BACKPOWER_ANALYSIS.md` (commit `c90d15c`). No schematic, PCB, BOM, footprint or firmware change in this pass.

| # | Decision (owner) | Status | Record |
|---|---|---|---|
| D-ICSP-1 | Option D is the **mandatory interim procedure** for the current Rev B6.1a board. It is an operating procedure, **not** a hardware protection solution. | IN FORCE | `PROGRAMMING_PROCEDURE_INTERIM_revB6_1a.md` |
| D-ICSP-2 | Option A is the **selected design direction for the next hardware revision**: no +3.3 V / +5 V on the programming connector, keyed single-row UART connector, label `UART 3.3 V ONLY – NO POWER`, ADC_EX on a separate connector, no programmer power path. Not implemented in Rev B6.1a. | APPROVED REQUIREMENT (next revision) | `NEXT_REVISION_REQUIREMENTS_PROGRAMMING.md` (REQ-PROG-01…08) |
| D-ICSP-3 | 470 Ω TX/RX resistors are **not** included; values and placement remain under evaluation. Timing is not limiting (calc.), but Espressif specifies no injection limit → issue OPEN; interface buffer with specified Ioff recommended for evaluation. | UNDER EVALUATION | `UART_SERIES_R_EVALUATION.md` |
| D-ICSP-4 | Reverse current through U3 (TPS82130 VOUT → VIN) stays **unresolved**; the body-diode path and its current are an assumption, not a device characteristic, until TI documentation or a controlled bench measurement exists. | OPEN | OPEN_ITEMS #51 |
| — | Options B (sense-only pin) and C (ideal diode / power mux) | NOT SELECTED | analysis report |

Unchanged: reset circuit conditional approval and all reset open items; no PCB layout, fabrication, ordering or deployment; all physical tests NOT PERFORMED.
