# max_gain

Query: MAX98357A GAIN pin configuration table from the datasheet: which connection gives 3 dB, 6 dB, 9 dB, 12 dB and 15 dB (100k to GND, GND, unconnected, VDD, 100k to VDD), and the SD_MODE thresholds for shutdown vs left channel when driven directly from a 3.3V GPIO. Also the MAX98357A internal pulldown on SD_MODE and click/pop behaviour.

The MAX98357A gain settings are configured via the GAIN_SLOT pin: 15 dB (100k ohm to GND), 12 dB (GND), 9 dB (unconnected), 6 dB (VDD), and 3 dB (100k ohm to VDD) [1][2][3].

For SD_MODE, the internal 100k ohm pulldown resistor requires an external pull-up to select channels. Thresholds are: Shutdown (<0.16V), Stereo Average (0.16V to 0.77V), Right Channel (0.77V to 1.4V), and Left Channel (>1.4V) [1][2][3]. When driven by 3.3V GPIO, use series resistors RSMALL (210.2k ohm) for Right and RLARGE (634k ohm) for stereo average [1][4]. 

Click/pop suppression ramps signals during startup but drops outputs to GND instantly upon shutdown [1][4].

Sources:
- MAX98357A/MAX98357B - Tiny, Low-Cost, PCM Class D Amplifier with Class AB Performance
  https://www.analog.com/media/en/technical-documentation/data-sheets/MAX98357A-MAX98357B.pdf
- Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono
  https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts.md
- MAX98357A/MAX98357B - Tiny, Low-Cost, PCM Class D Amplifier with Class AB Performance
  https://www.analog.com/media/en/technical-documentation/data-sheets/max98357a-max98357b.pdf
- PCM Input Class D Audio Power Amplifiers
  https://www.kyohritsu.com/eclib/OTHER/DATASHEET/MAXIM/max98357a.pdf
- MAX98357A datasheet(17/38 Pages) MAXIM | Tiny, Low-Cost, PCM Class D Amplifier with Class AB Performance
  https://www.alldatasheet.net/html-pdf/1364293/MAXIM/MAX98357A/3104/17/MAX98357A.html