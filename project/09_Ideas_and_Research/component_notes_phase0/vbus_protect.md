# vbus_protect

Query: Protecting a 5V USB-C VBUS input on a hobby/consumer PCB powering a 3W class-D amplifier: recommended TVS diode (e.g. SMF5.0A or SMBJ5.0A key specs: standoff 5V, breakdown, clamping), resettable PTC fuse sizing (e.g. 2A hold), or an eFuse such as TI TPS25940/TPS2595. Give datasheet links and key numbers.

For a 5V USB-C VBUS input powering a 3W amplifier, an eFuse is superior to a PTC fuse because it provides accurate current limiting, faster response times, and eliminates the need for manual resets [1].

The TI TPS2595 is recommended for its integrated features, including an adjustable current limit (0.5A to 4A) and fast overvoltage clamping [2][3]. For your application, set the current limit slightly above the 3W amplifier's peak requirement using the RILM resistor [2]. The TPS2595 also offers variants with built-in output voltage clamps (e.g., 3.8V or 5.7V) to protect downstream components [2].

When choosing a TVS diode for transient protection, ensure the standoff voltage is above 5V and the clamping voltage remains within the safe operating range of your amplifier [2][4]. Place the TVS, decoupling capacitors, and the eFuse as close together as possible using short, wide traces to minimize parasitic inductance, which can cause damaging voltage spikes during fast switching events [2][4]. Detailed technical specifications and application schematics are available in the TPS2595 datasheet [2] and the TPS25940 documentation for more complex automotive-grade protection requirements [4].

Sources:
- eFuse: Safety Certification and why it Matters
  Texas Instruments, Incorporated [SLVAEO5,*]
  https://www.ti.com/lit/fs/slvaeo5/slvaeo5.pdf
- TPS2595xx 2.7 V to 18 V, 4-A, 34-mΩ eFuse With Fast	 Overvoltage Protection datasheet (Rev. C)
  Texas Instruments, Incorporated [SLVSE57,C
]
  https://www.ti.com/lit/ds/symlink/tps2595.pdf?ts=1678518905267
- TPS2595 data sheet, product information and support | TI.com
  https://www.ti.com/product/TPS2595
- TPS25940xx-Q1 2.7-V to 18-V eFuse with Integrated Short-to-Battery Protection datasheet (Rev. E)
  Texas Instruments, Incorporated [SLVSDJ0,E
]
  https://www.ti.com/lit/ds/symlink/tps25940-q1.pdf
- TPS25940x 2.7 – 18V eFuse with True Reverse Blocking and DevSleep Support for SSDs datasheet (Rev. A)
  Texas Instruments, Incorporated [SLVSCF3,A
]
  https://www.ti.com/lit/ds/symlink/tps25940.pdf