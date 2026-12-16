# P3 FINAL ORDER-READY LIST — Option B (for owner review; NOT ORDERED)

Date: 2026-12-05. Supersedes the line structure of `P3_PURCHASE_RECORD_2026-12-05.md` for the S3 choice.
Owner selection: **Option B — ESP32-S3-DevKitC-1U-N16R8 with one external 2.4 GHz U.FL antenna per board.**
**No order has been placed. I cannot place orders or make payments.**

## Antenna selection (verified from manufacturer documents)
| Requirement | Source | Selected antenna: Taoglas FXP70.07.0053A |
|---|---|---|
| Connector: 1st-generation, compatible with Hirose U.FL / I-PEX MHF I / Amphenol AMC | Espressif ESP32-S3-WROOM-1/1U datasheet v1.8, §10 [V: PDF in `datasheets/`] | I-PEX MHF I (U.FL compatible), 53 mm Ø1.13 cable [V: Taoglas datasheet] |
| 2.4 GHz band, 50 Ω | same | 2400–2500 MHz, 50 Ω, VSWR ≤ 1.5:1 [V] |
| Max gain ≤ 2.33 dBi (certification antenna gain) | same | peak gain **1.1 dBi** on 2 mm ABS, −1.9 dBi in free space [V] → within the limit |
Rejected: Molex 1461530100 (3 dBi peak at 2.4 GHz [S] — above the 2.33 dBi limit).
**RF separation rule:** every RF/range result from these boards is labelled "WROOM-1U + FXP70 external antenna". It is **not** representative of the V2 target (WROOM-1, on-board PCB antenna). Memory, CPU and audio results are module-equivalent (same chip, 16 MB flash / 8 MB PSRAM).

## Order lines
| # | Vendor | Item | Exact part | Qty | Unit | Line | Price status | Stock status |
|---|---|---|---|---|---|---|---|---|
| 1 | Mouser | ESP32-S3 dev kit, external-antenna variant | Espressif ESP32-S3-DevKitC-1U-N16R8 (Mouser 356-SP32S3DKC1UN16R8) | 2 | $13.24 | $26.48 | SECONDARY (search, 2026-12-05) | SECONDARY: ~129-211 in stock per aggregators; Mouser page not machine-readable - confirm at checkout |
| 2 | Mouser | 2.4 GHz U.FL antenna (1 per S3 board) | Taoglas FXP70.07.0053A (Mouser 960-FXP70070053A) | 2 | $7.92 | $15.84 | SECONDARY ($7.92 at DigiKey; Mouser price to confirm) | SECONDARY: >2,800 at Mouser, >6,000 at DigiKey |
| 3 | Adafruit | ESP32-C3 dev kit | Adafruit #5337 ESP32-C3-DevKitM-01 (MINI-1, 4 MB) | 2 | $9.95 | $19.90 | VERIFIED | VERIFIED: 33 in stock |
| 4 | Adafruit | I2S class-D amplifier | Adafruit #3006 MAX98357A | 2 | $5.95 | $11.90 | VERIFIED | VERIFIED: In Stock |
| 5 | Adafruit | I2S DAC / headphone / speaker codec | Adafruit #6309 TLV320DAC3100 | 2 | $6.95 | $13.90 | VERIFIED | VERIFIED: 42 in stock |
| 6 | Adafruit | Precision RTC | Adafruit #3013 DS3231 | 2 | $17.50 | $35.00 | VERIFIED | VERIFIED: In Stock |
| 7 | Adafruit | microSD breakout (SPI/SDIO, 3 V) | Adafruit #4682 | 2 | $3.50 | $7.00 | VERIFIED | VERIFIED: In Stock |
| 8 | Adafruit | Speaker 3" 4 ohm 3 W | Adafruit #1314 | 3 | $1.95 | $5.85 | VERIFIED | VERIFIED: In Stock |
| 9 | Adafruit | Rotary encoder + extras | Adafruit #377 | 1 | $4.50 | $4.50 | VERIFIED | VERIFIED: In Stock |
| 10 | Adafruit | 0.96" 128x64 OLED | Adafruit #326 | 1 | $17.50 | $17.50 | VERIFIED | VERIFIED: In Stock |
| 11 | Amazon | 4.3" ESP32-S3 display board | Waveshare ESP32-S3-Touch-LCD-4.3 (ASIN B0CNCRZWVB) | 1 | $41.99 | $41.99 | SECONDARY (search) | not verified |
| 12 | Local | High-endurance microSD 32 GB | e.g. SanDisk High Endurance 32 GB | 4 | $10.00 | $40.00 | ESTIMATE | local retail |
| 13 | Local | CR1220 coin cell | CR1220 | 2 | $1.00 | $2.00 | ESTIMATE | local retail |
| 14 | Local | USB-C inline power meter with logging | model to be chosen | 1 | $35.00 | $35.00 | ESTIMATE | local retail |
| 15 | Local | Breadboards, jumpers, headers | - | 1 | $15.00 | $15.00 | ESTIMATE | local retail |
| 16 | Local | Certified USB-C 5 V / 3 A adapter (skip if owned) | - | 1 | $15.00 | $15.00 | ESTIMATE | local retail |

| Vendor | Subtotal |
|---|---|
| Mouser | $42.32 |
| Adafruit | $115.55 |
| Amazon | $41.99 |
| Local | $107.00 |

| Total | USD |
|---|---|
| Subtotal | **$306.86** (verified on vendor pages: $115.55) |
| 5 % UAE VAT | $15.34 |
| **Total before shipping** | **$322.20** |
| Approved limit (before shipping) | $324.07 → margin **$1.87** |
| If you already own a certified USB-C 5 V/3 A adapter (line 16 removed) | $306.45 |

## Not yet confirmable from here (must be confirmed at checkout before ordering)
| Item | Why | Action at checkout |
|---|---|---|
| Mouser stock and price of `356-SP32S3DKC1UN16R8` (qty 2) | Mouser's product page returned a bot-check page; stock data is from aggregators | confirm ≥ 2 in stock and $13.24 each |
| Mouser price of the Taoglas antenna (qty 2) | price seen at DigiKey ($7.92), Mouser stock > 2,800 [S] | confirm price; if higher, total may exceed the margin |
| Waveshare board price/stock | Amazon listing from search only | confirm |
| **Shipping** (Adafruit, Mouser, Amazon) | no public fixed rate for the UAE. Mouser ships FCA: duties, VAT and brokerage are paid by the receiver; use mouser.com/EstimateShipping [S] | read each quote; shipping is outside the approved before-shipping limit |
| Local items (lines 12–16) | estimates | buy locally at or below the estimates |
**Budget warning:** the margin is only $1.87. If the Mouser antenna or board price is higher than shown, the total exceeds $324.07. In that case I will come back to you before anything is ordered (for example by dropping line 16 if you own an adapter).

## Unchanged
Optional items (VEML7700, VCNL4040, WIZ850io, logic analyser) stay **not approved**. COM7 / the field unit stays untouched. Flashing is allowed only on these newly purchased boards, after they arrive.
