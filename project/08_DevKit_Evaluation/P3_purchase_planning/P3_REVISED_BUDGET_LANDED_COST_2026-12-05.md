# P3 revised budget — landed cost with margin (for owner review; NOT ORDERED)

Date: 2026-12-05. Owner decision pending. **No order placed. You will review and purchase yourself.**
Tags: [V] read on the vendor page today · [S] search result · [A] estimate/assumption. USD; AED pegged at 3.6725 AED/USD.

## 1. Items you may already own — please confirm (not assumed)
| # | Item | Estimate if bought | Note | Your answer |
|---|---|---|---|---|
| 1 | Certified USB-C PD adapter 5 V / 3 A | $15.00 | in original list | ☐ own ☐ need |
| 2 | USB-C inline power meter with logging | $35.00 | in original list | ☐ own ☐ need |
| 3 | Breadboards, jumper wires (M-M, M-F), header strips | $15.00 | in original list | ☐ own ☐ need |
| 4 | High-endurance microSD cards (4 x 32 GB) | $40.00 | in original list; any 2-4 good-quality cards you own can be reused | ☐ own ☐ need |
| 5 | CR1220 coin cells (2) | $2.00 | in original list; DS3231 breakouts need them | ☐ own ☐ need |
| 6 | USB-A/C to micro-USB DATA cables (4) | $12.00 | NEW - previously missing: S3 DevKitC-1U has 2 micro-USB ports, C3 DevKitM has 1; cables are not included | ☐ own ☐ need |
| 7 | Soldering iron + solder | $25.00 | NEW - Adafruit breakouts ship with unsoldered headers | ☐ own ☐ need |
| 8 | USB microSD card reader for the PC | $8.00 | NEW - to prepare test media | ☐ own ☐ need |
| 9 | 3.5 mm headphones (16-32 ohm) | $0.00 | assumed owned (not costed) | ☐ own ☐ need |
| 10 | Digital multimeter | $0.00 | assumed owned (not costed) | ☐ own ☐ need |
Items 6–8 were **missing from the earlier list**:
- The ESP32-S3-DevKitC-1U has two micro-USB ports and the C3 DevKitM one; Espressif lists the cable as user-supplied [S].
- The Adafruit breakouts ship with unsoldered headers [S].

## 2. Confirmed vendor prices (core electronics)
| Vendor | Lines | Goods | Status |
|---|---|---|---|
| Mouser | 2× ESP32-S3-DevKitC-1U-N16R8 (`356-SP32S3DKC1UN16R8`) + 2× Taoglas FXP70.07.0053A | $42.32 | **[S] not confirmed**: Mouser blocks automated reads; DigiKey does not list this board and cannot replace Mouser |
| Adafruit | 2× C3 DevKitM-01, 2× MAX98357A, 2× TLV320DAC3100, 2× DS3231, 2× microSD breakout, 3× speaker, encoder, OLED | $115.55 | **[V] price and stock read today** (TLV320: 42 in stock). DigiKey lists the TLV320 with 0 stock, so Adafruit stays the source |
| Amazon (or a UAE retailer) | Waveshare ESP32-S3-Touch-LCD-4.3 | $41.99 | [S] |

## 3. Import costs (estimates)
| Cost | Basis | Estimate |
|---|---|---|
| Shipping Adafruit → UAE (DHL Express) | rate only shown at checkout [S] | $30–60 [A] |
| Shipping Mouser → UAE (FedEx/UPS) | no public fixed UAE rate; FCA terms, receiver pays duties/VAT [S] | $20–45 [A] |
| Shipping Amazon → UAE | depends on seller / Amazon.ae | $0–20 [A] |
| Customs duty | 5 % only above AED 1,000 CIF per consignment [S]; each consignment here is AED 228–590 even with high shipping [C] | **$0 expected** |
| Import VAT 5 % | on CIF (goods + shipping) [S] | included below |
| Courier clearance / admin fees | DHL admin fee AED 110 (~$30) when DHL pays VAT for you [S]; FedEx/UPS similar [A] | $45–60 [A] |
| Contingency | 10 % of goods (price changes, substitutions) | included below |

## 4. Landed totals
| Scenario | Goods | Shipping | VAT | Duty | Clearance | Contingency | **Landed total** |
|---|---|---|---|---|---|---|---|
| Nothing owned — low | $351.86 | $50.00 | $20.09 | $0 | $45.00 | $35.19 | **$502.14** |
| Nothing owned — high | $351.86 | $125.00 | $23.84 | $0 | $60.00 | $35.19 | **$595.89** |
| All accessories owned — low | $199.86 | $50.00 | $12.49 | $0 | $45.00 | $19.99 | **$327.34** |
| All accessories owned — high | $199.86 | $125.00 | $16.24 | $0 | $60.00 | $19.99 | **$421.09** |
| **Lean variant**: 1 set instead of 2 (1× S3 + antenna, 1× C3, one of each breakout, 2 speakers), accessories owned | $132.90 | $50–105 | incl. | $0 | $45–60 | incl. | **$250.34 – $323.09** |

**Finding:** the earlier approval ($324.07 *before shipping*) does not cover a landed purchase. Even with every accessory already owned, the full kit lands at roughly **$327–$421**. Shipping and clearance on three separate shipments make up about a third of that.

## 5. Ways to get a safe margin (your choice)
1. **Confirm owned accessories** (section 1). This removes up to $152 of goods.
2. **Buy the Waveshare board in the UAE** (local retailer or Amazon.ae) if available. This removes one international shipment.
3. **Ask Mouser for a cart quote** (mouser.com/EstimateShipping). It shows the real shipping cost, and whether Mouser can also supply the Adafruit DS3231/MAX98357A, which would reduce the Adafruit shipment.
4. **Lean variant**: a single set halves the boards and still covers every P3 test, but the C3 and S3 runs and the two audio paths have to run **one after another**, so testing takes longer. Landed $250–$323 (accessories owned).
5. Or approve a **landed budget** (for example $430 for the full kit with accessories owned, or $600 if nothing is owned).
The final figure is known only at checkout. Please send me the cart totals before paying, and I'll check them against the approved limit.
