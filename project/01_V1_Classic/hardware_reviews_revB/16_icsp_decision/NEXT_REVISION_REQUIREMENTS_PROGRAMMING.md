# Approved requirements for the next hardware revision — programming interface (Option A)

Status: **APPROVED DESIGN DIRECTION (owner decision 2026-12-04)** — **not implemented in Rev B6.1a**. To be implemented and reviewed in the next revision; until then the interim procedure `PROGRAMMING_PROCEDURE_INTERIM_revB6_1a.md` is mandatory.

| ID | Requirement | Verification at next revision |
|---|---|---|
| REQ-PROG-01 | The programming connector shall not carry +3.3 V. | netlist: no rail on the connector |
| REQ-PROG-02 | The programming connector shall not carry +5 V. | netlist |
| REQ-PROG-03 | There shall be no programmer power path through the programming connector (no direct, diode, resistor or sense connection that can supply board rails). | netlist + review |
| REQ-PROG-04 | The connector shall be a keyed, single-row UART connector that cannot be mated with or mistaken for a 2×3 AVR-ISP header. | footprint/part review |
| REQ-PROG-05 | Silkscreen label: `UART 3.3 V ONLY – NO POWER`. | silkscreen review |
| REQ-PROG-06 | ADC_EX shall be moved to a separate connector (not on the programming connector). | netlist |
| REQ-PROG-07 | Signals on the programming connector: TX, RX, GND (any additional signal, e.g. EN/GPIO0 for auto-programming, requires a separate review). | netlist |
| REQ-PROG-08 | Series resistors or an interface buffer on TX/RX are **not yet selected**; they require the evaluation in `UART_SERIES_R_EVALUATION.md` and a separate decision. | decision record |
