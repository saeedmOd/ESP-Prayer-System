# Draft question for TI (E2E / FAE) — TPS3840DL30DBVR  (to be posted by the owner)

Application: TPS3840DL30 (open-drain, active-low), VDD = 3.3 V rail (3.22–3.48 V). MR is driven by an open-drain power-good output (MR uses its internal pull-up). RESET drives an ESP8266 CHIP_EN input with a 5 kΩ pull-up to the same rail (sink current ≤ 0.74 mA). No capacitor on RESET.

1. SNVSB03E §6.5 specifies RESET VOL ≤ 200 mV at 2 mA for 1.5 V < VDD < 5 V and VDD < VIT−. Is the same (or another) VOL limit guaranteed when reset is asserted by MR with VDD > VIT+, and in the VIT−…VIT+ hysteresis band while VDD rises?
2. tMR_PW (300 ns), tMR_RES (700 ns), tGI_VIT− (10 µs) and tD with CT open (50 µs) are listed as typical. Is there a guaranteed minimum MR low pulse width that always asserts RESET, and a guaranteed width that is always rejected?
3. After a short MR or VDD fault, what is the CT discharge time (or internal discharge resistance) with CT = 1 nF, and is any minimum reset duration guaranteed for short faults?
4. What are the min/max values of tD with CT open, used in Equations 6/7?
5. Below VPOR (950 mV), is the DL open-drain output high-impedance, or truly undefined?
