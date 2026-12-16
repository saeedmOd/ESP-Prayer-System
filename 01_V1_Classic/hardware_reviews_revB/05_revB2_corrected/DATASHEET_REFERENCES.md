# Datasheet references — rev B2 changes

Local copies: `audit/V1_hardware_revB/datasheets/` (downloaded 2026-12-04).

| Part / topic | Document | Values used |
|---|---|---|
| F1 Bourns MF-MSMF200/16X (PTC, 1812) | Bourns MF-MSMF series datasheet — https://bourns.com/docs/product-datasheets/mf-msmf.pdf (`Bourns_MF-MSMF.pdf`) | Vmax 16 V, Imax 100 A, Ihold 2.00 A / Itrip 3.50 A at 23 °C, R 0.020–0.070 Ω, trip ≤ 2.0 s at 8 A; Ihold derating 1.68 A (50 °C), 1.48 A (60 °C) |
| D1 Littelfuse SMBJ5.0A (TVS, DO-214AA) | Littelfuse SMBJ series datasheet — product page https://www.littelfuse.com/products/overvoltage-protection/tvs-diodes/surface-mount/smbj/smbj5-0a (LCSC mirror `Littelfuse_SMBJ_series_LCSC_mirror.pdf`) | VR 5.0 V, VBR 6.40–7.00 V @ 10 mA, VC 9.2 V @ IPP 65.3 A, IR ≤ 800 µA @ VR, PPPM 600 W (10/1000 µs), PD 5.0 W on infinite heat sink |
| U2 TI PCA9306DCUR (I²C translator, VSSOP-8) | TI SCPS113O — https://www.ti.com/lit/ds/symlink/pca9306.pdf (`TI_PCA9306.pdf`) | pinout 1 GND, 2 VREF1, 3 SCL1, 4 SDA1, 5 SDA2, 6 SCL2, 7 VREF2, 8 EN; VREF1 1.2 V…VREF2−0.6 V; EN = VREF2, 200 kΩ to VDPU, 100 pF on VREF2 (§9.2.2.1, Fig. 9-1); IPASS ≤ 6 mA |
| R9/R11 A0 divider, ESP-12F ADC | Ai-Thinker ESP-12F Specification Table 2.2 (`Ai-Thinker_ESP-12F_Specification.pdf`); Espressif ESP8266EX datasheet (`Espressif_ESP8266EX_datasheet.pdf`) | ADC input range 0–1.0 V (Ai-Thinker Table 2.2) |
| ESP8266 I/O levels | Espressif ESP8266EX datasheet §5; Ai-Thinker spec §3 | VIL ≤ 0.25·VIO, VIH 0.75·VIO…3.6 V, VOL ≤ 0.1·VIO, IMAX 12 mA |
| C16 decoupling | Ai-Thinker ESP-12F Specification §5 application circuit | 10 µF + 100 nF at VCC |
| AMS1117-3.3 (SOT-223) | AMS DS1117 — http://www.advanced-monolithic.com/pdf/ds1117.pdf (`AMS_AMS1117_ds1117.pdf`); LCSC C165482 (SK) datasheet (`LCSC_C165482_SK_AMS1117.pdf`) | SOT-223: 1 GND/ADJ, 2 VOUT, 3 VIN, **TAB IS OUTPUT**; characterised with 22 µF tantalum output capacitor; θJA 90 °C/W (per search summary of the datasheet — verify) |
| DFPlayer UART | DFRobot DFPlayer Mini manual (`DFRobot_DFPlayer_Mini_Manual.pdf`); YX5200 manual (via DFRobot wiki) | 3.3 V serial; 1 kΩ series resistor recommended; VCC 3.2–5.0 V; VIL ≤ 0.3·VDD, VIH ≥ 0.7·VDD (YX5200 manual, via search — verify) |
| SoftwareSerial RX pull-up | EspSoftwareSerial 8.0.1 bundled with framework 3.30102.0, `SoftwareSerial.cpp` `setRxGPIOPinMode()` / `hasPullUp()` | RX pin configured `INPUT_PULLUP` on ESP8266 |
| Status LEDs TJ-S2012SW8TGLC9Y-A5 | TOGIALED approval sheet (`TOGIALED_TJ-S2012SW8TGLC9Y-A5.pdf`) | yellow AlGaInP, If max 30 mA, Pd 72 mW; Vf 1.8–2.4 V (search summary of the same datasheet — the PDF table did not extract as text) |
| DC12 jack SOFNG DC005-2.0MM (C111567) | LCSC datasheet (`SOFNG_DC005_C111567.pdf`) | rating depends on grade (up to 3 A / 24 V reported) — **grade of the stocked part to be confirmed** |
