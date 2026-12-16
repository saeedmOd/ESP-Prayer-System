# buck_alt

Query: Diodes AP63203WU datasheet: fixed 3.3V output, input voltage range, output current, switching frequency, package, recommended inductor and capacitors; and TI TLV62569DBV: is the output adjustable with external divider, feedback voltage, recommended inductor value (e.g. 2.2uH) and output capacitance. Give datasheet URLs.

The Diodes AP63203WU is a synchronous buck converter with a fixed 3.3V output [1]. It supports an input voltage range of 3.8V to 32V and a 2A continuous output current [1]. Its switching frequency is 1.1MHz, and it comes in a TSOT26 package [1][2]. For a 3.3V output, a 3.9µH inductor and 2x22µF output capacitors are recommended [1]. Datasheet: https://www.diodes.com/assets/Datasheets/AP63200-AP63201-AP63203-AP63205.pdf

The TI TLV62569DBV output is adjustable via an external resistor divider with a 0.6V feedback voltage [3]. Recommended component values include 1µH or 2.2µH inductors and 10µF to 47µF output capacitors [3]. Datasheet: https://www.ti.com/lit/ds/symlink/tlv62569.pdf

Sources:
- AP63200/AP63201/AP63203/AP63205
  Diodes Incorporated
  https://www.diodes.com/assets/Datasheets/AP63200-AP63201-AP63203-AP63205.pdf
- TLV62569 2-A High Efficiency Synchronous Buck	 Converter in SOT Package datasheet (Rev. C)
  Texas Instruments, Incorporated [SLVSDG1,C
]
  https://www.ti.com/lit/ds/symlink/tlv62569.pdf
- AP63203WU-EVM
  Diodes Incorporated
  https://www.diodes.com/assets/Evaluation-Boards/AP63203WU-EVM-User-Guide.pdf
- TLV62569 data sheet, product information and support | TI.com
  https://www.ti.com/product/TLV62569
- AP63203: 3.8V-32V INPUT, 2A Low Iq Synchronous Buck with Enhanced EMI Reduction
			(AP63203)
  https://www.diodes.com/part/view/AP63203