# regulator

Query: Choosing a 3.3V regulator from a 5V USB input for an ESP32-S3 module: Espressif recommended minimum current (500 mA), compare TI TLV62569 (2A buck, input range, efficiency, package), TI TLV75733P (1A LDO dropout voltage), Diodes AP2112K-3.3 (600mA LDO dropout), and AMS1117-3.3 (dropout at 1A). Give key datasheet numbers and datasheet URLs.

For powering an ESP32-S3 from a 5V USB source, here is the comparison of your selected regulators.

TI TLV62569: This is a synchronous buck converter, not an LDO [1]. It supports 2A output, operates between 2.5V and 5.5V input, and offers up to 95% efficiency [1]. It is available in SOT23 and SOT563 packages [1]. Datasheet: https://www.ti.com/lit/ds/symlink/tlv62569.pdf [1].

TI TLV75733P: This is a 1A LDO [2]. Its maximum dropout voltage is 425mV at 1A (for 3.3Vout) [2]. It features 1.45V to 5.5V input and low 25µA typical quiescent current [2]. Datasheet: https://www.ti.com/lit/ds/symlink/tlv757p.pdf [2].

Diodes AP2112K-3.3: A 600mA LDO with 250mV typical dropout at 600mA [3]. It accepts 2.5V to 6V input and has a 55µA quiescent current [4][3]. Datasheet: https://www.diodes.com/assets/Datasheets/AP2112.pdf.

AMS1117-3.3: A 1A linear regulator [4]. Its dropout voltage is 1.3V maximum (specified at 0.8A) [4]. It has a high quiescent current of 5mA typical (11mA max) [4][5]. Datasheet: https://www.advanced-monolithic.com/pdf/ds1117.pdf.

Note that for a 5V to 3.3V conversion, the AMS1117-3.3 will dissipate significant heat (approx. 0.85W at 500mA), which may exceed thermal limits in smaller packages like SOT-223 depending on your PCB copper pour [4][6][5].

Sources:
- TLV62569 2-A High Efficiency Synchronous Buck	 Converter in SOT Package datasheet (Rev. C)
  Texas Instruments, Incorporated [SLVSDG1,C
]
  https://www.ti.com/lit/ds/symlink/tlv62569.pdf
- TLV757P 1A, Low IQ , Small-Size, Low-Dropout Regulator datasheet (Rev. C)
  Texas Instruments, Incorporated [SBVS322,C
]
  https://www.ti.com/lit/ds/symlink/tlv757p.pdf?HQS=dis-dk-null-digikeymode-dsf-pf-null-wwe&ts=1743885682531
- Global suppliers of AP2112K-3.3TRG1 Diodes Incorporated LDO Voltage Regulators
  https://www.xonelec.com/mpn/diodesincorporated/ap2112k33trg1
- AMS1117-3.3: Specs, Pinout, Alternatives & Sourcing - PCBSync
  PCB | 2026-07-22
  https://pcbsync.com/ams1117-3-3/
- Powering an ESP32 or Arduino Project | ElectronicsInfoline
  Bulan Sarkar | 2026-10-11
  https://www.electronicsinfoline.com/resources/powering-esp32-arduino