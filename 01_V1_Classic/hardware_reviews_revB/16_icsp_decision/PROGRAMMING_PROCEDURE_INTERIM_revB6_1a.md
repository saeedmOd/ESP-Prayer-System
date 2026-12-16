# MANDATORY INTERIM PROGRAMMING PROCEDURE — ESP-12F board Rev B6.1a (ICSP1)

Status: **mandatory operating procedure** (owner decision 2026-12-04, Option D).
**This is an interim procedure, not a hardware protection solution.** The Rev B6.1a board has no protection on ICSP1; following this procedure avoids the back-powering paths identified in `ICSP_BACKPOWER_ANALYSIS.md`, but nothing on the board enforces it. The hardware fix (Option A) is a requirement for the next revision.

Applies to: Rev B6.1a schematic (ICSP1 2×3 header: 1 TX, 2 +3.3V, 3 RX, 4 +5V, 5 ADC_EX, 6 GND). Not applicable to the NodeMCU field unit.

## Required equipment
- USB-to-UART adapter with **3.3 V logic levels only** (confirm from its documentation or by measuring its TX idle level before connecting).
- The board's own certified isolated 5 V adapter on DC12.

## Procedure
1. **Power the board from its main DC input (DC12) first.**
2. Use **only a 3.3 V-logic USB-to-UART adapter.**
3. Connect **TX, RX and GND only**: adapter RX ← ICSP1 pin 1 (TX), adapter TX → ICSP1 pin 3 (RX), adapter GND → ICSP1 pin 6.
4. **Do not connect the adapter's 3.3 V or 5 V power pins** (ICSP1 pins 2 and 4 stay unconnected). Do not connect ICSP1 pin 5 (ADC_EX).
5. Enter boot mode with FLASH1/RESET1 as documented; program.
6. **Disconnect the adapter before removing main board power.**
7. **Never use an AVR ISP programmer with this header** (same 2×3 shape; a programmer that supplies VCC on pin 2 would put up to 5 V on the 3.6 V-max ESP supply).
8. **Never use a 5 V-logic UART adapter** (ESP8266 VIH max 3.6 V).

## What this procedure does not cover
- Phantom powering if steps 1/6 are done in the wrong order (ESP input injection limit not specified by Espressif).
- Damage from a wrong adapter or mis-mated connector — the header cannot prevent it.
- No physical test of any programming case has been performed (NOT PERFORMED).
