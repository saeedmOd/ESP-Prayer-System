# amp_power

Query: MAX98357A supply current at maximum output power with a 4 ohm speaker at 5V and with 8 ohm at 5V: typical efficiency numbers from the datasheet, peak current estimate, and Analog Devices guidance on bulk capacitance near PVDD for class D amplifiers. Also ESP32-S3 Wi-Fi TX peak current from the ESP32-S3 datasheet.

The MAX98357A achieves 92% efficiency at 1W output into an 8 ohm load [1][2]. At 5V, the typical supply current at maximum output power depends on the speaker load; while quiescent current is 2.4mA [1], peak current draw at 5V for a 4 ohm load can reach up to approximately 650mA to 800mA [3][4]. The device has a 2.8A internal current limit [1][5]. Analog Devices recommends bypassing VDD with 0.1µF and 10µF capacitors, noting that additional bulk capacitance is necessary if long input traces are used between the power source and the IC [1][5].

The ESP32-S3 Wi-Fi TX peak current is 340mA when transmitting at 802.11b, 1 Mbps, 21 dBm [6]. Other Wi-Fi transmission modes typically range between 283mA and 291mA [6].

Sources:
- MAX98357A/MAX98357B - Tiny, Low-Cost, PCM Class D Amplifier with Class AB Performance
  https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf
- MAX98357A データシートおよび製品情報 | アナログ・デバイセズ
  https://www.analog.com/jp/products/max98357a.html
- MAX98357A I2S 3W Amplifier pinout, wiring & code | Tinkered
  https://www.tinkered.ai/components/max98357a-i2s-amp
- MAX98357A I2S Audio Amplifier Module – User's Guide - Phipps Electronics
  2026-11-05
  https://www.phippselectronics.com/support/max98357a-i2s-audio-amplifier-module-users-guide/
- PCM Input Class D Audio Power Amplifiers
  https://cdn-shop.adafruit.com/product-files/6513/P6513+MAX98357A-MAX98357B.pdf