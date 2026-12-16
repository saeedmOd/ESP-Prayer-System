# ESP32-S3 evaluation board — three options side by side (NOTHING ORDERED)

Date: 2026-12-05. Purpose: the S3 platform for the P3 evaluation (V2 / Living Room / Home Audio roles). Target production module (Phase 0): **ESP32-S3-WROOM-1-N16R8**.
Tags: [V] read on the vendor page today · [S] search result, not read on the vendor page · [A] assumption/estimate · [DS] Espressif documentation via search.

## Comparison
| | **A — ESP32-S3-DevKitC-1-N16R8** | **B — ESP32-S3-DevKitC-1U-N16R8** | **C — 1× DevKitC + Waveshare 4.3" as 2nd S3** |
|---|---|---|---|
| Exact part numbers | Espressif `ESP32-S3-DevKitC-1-N16R8` | Espressif `ESP32-S3-DevKitC-1U-N16R8` | 1× A or B + Waveshare `ESP32-S3-Touch-LCD-4.3` (SKU 25948) already in the kit list |
| Module | ESP32-S3-WROOM-1-N16R8 (**same as V2 target**) [DS] | ESP32-S3-WROOM-1**U**-N16R8 (U.FL antenna connector) [S] | DevKitC as A/B; Waveshare: ESP32-S3-WROOM-1-N16R8 [S: Waveshare wiki] |
| Flash / PSRAM | 16 MB quad SPI / 8 MB octal PSRAM | 16 MB / 8 MB | same |
| Antenna | PCB antenna (as V2) | **external 2.4 GHz antenna required** (not included; U.FL/IPEX pigtail, est. $5–8 each [A]) | DevKitC: per A/B; Waveshare: PCB antenna |
| Free GPIO for I²S/SD/codec tests | yes (all test pins of the P3 wiring table) | yes (identical pinout) | DevKitC: yes. **Waveshare: no free header GPIO for I²S** (RGB LCD uses most pins; SD via SPI with CS on CH422G expander; audio only on the different "4.3C" variant) [S] |
| Lifecycle | listed **Active** in Espressif's dev-kit ordering table [S] | Active [S] | Waveshare: retail product |
| Availability (2026-12-05) | **No verified in-stock listing found** at DigiKey, Mouser or Adafruit; Adafruit's N8R8 (#5336) is discontinued [V]. Possibly at Espressif's official AliExpress store [unverified] | Mouser lists the board at **$13.24** [S]; stock not verified on the page | Waveshare: Amazon $41.99 / $40.31 listings [S] |
| Price used in budget | $17.00 each [A] → 2 × = $34.00 | $13.24 each [S] + antenna $6.00 each [A] → 2 × = $38.48 | one DevKitC only (−$17.00) |
| Subtotal / total with 5 % VAT (before shipping) | $298.54 / **$313.47** | $303.02 / **$318.17** | $281.54 / **$295.62** |
| Margin to approved $324.07 | $10.60 | $5.90 | $28.45 |
| Technical fit for P3 | **Best**: identical module and antenna type as V2 → memory, CPU and RF results transfer directly | Same silicon and memory → memory/CPU/audio results transfer; **RF/range results do not** (depends on the chosen antenna). Useful later for DIN Rail (metal panel → external antenna) | Only **one** S3 audio test bench (no parallel S3 runs); Waveshare covers display + PSRAM tests only |
| Main risk | sourcing / authenticity if bought from a marketplace | extra part (antenna), connector handling; RF not representative | longer test schedule |

**Not recommended (for completeness):** Adafruit #5364 "ESP32-S3-DevKitC-1 – WROOM-2 [32 MB flash, 16 MB PSRAM]", $19.95, in stock [V]. It uses **octal 1.8 V flash and PSRAM** (WROOM-2), which takes more GPIOs and differs electrically from the WROOM-1 target. Results would not transfer cleanly.

## Recommendation
1. **Option A**, but only from an authorised source (Espressif official store or an authorised distributor) with the price and stock confirmed at checkout.
2. If A is not available from an authorised source: **Option B from Mouser** plus two 2.4 GHz U.FL antennas. This stays within the approved budget ($318.17 vs $324.07).
3. **Option C** only if both are unavailable or the schedule allows sequential S3 testing.
All three keep the approved total below $324.07 before shipping. **No order has been placed.**
