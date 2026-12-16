# مسودة استفسار EEMB — للإرسال من طرفك (لم تُرسل)

- التاريخ: 2026-12-07.
- الهدف: تأكيد رسمي مكتوب من المصنّع. نسخة الموزع `BAT_EEMB_LP803450-PCM-LD_thirdparty_copy.pdf` [W] ليست مرجعًا نهائيًا عند أي تعارض.
- عند وصول الرد: احفظه في `04_Room_Mini/datasheets/BAT_EEMB_LP803450_OFFICIAL_REPLY_<YYYY-MM-DD>.pdf` (أو `.eml`) وأبلغني.

---

**To:** EEMB technical support / sales engineering
**Subject:** Technical confirmation request – LP803450 1400 mAh with PCM + 10k NTC (LP803450-PCM-NTC-LD)

Dear EEMB Technical Team,

We are evaluating the **EEMB LP803450 (3.7 V, 1400 mAh) Li-polymer cell with protection circuit module (PCM), 10 kΩ NTC and JST-PHR-03 lead (P/N LP803450-PCM-NTC-LD)** for a small consumer audio device.

Our design uses a **Texas Instruments BQ24074** linear charger. Its battery regulation voltage is 4.16–4.23 V, with a 4.20 V nominal value over its specified tolerance. Charge current is about 0.37 A, and the termination current is 28–47 mA.

The only specification available to us is a distributor copy (document ZJQM-RD-SPC-A03266, 2017). We would therefore appreciate **written confirmation from EEMB** of the following points for the exact part number above. Please state the current document revision.

1. **Overcharge protection (PCM):** overcharge detection voltage and its tolerance over temperature. The copy we hold states 4.28 ± 0.05 V.
2. **Overcharge release voltage** and the overcharge detection delay time.
3. **Discharge current:** maximum continuous discharge current, peak current and its permitted duration, and the overcurrent / short-circuit detection thresholds and delays of the PCM.
4. **NTC thermistor:** nominal resistance at 25 °C, resistance tolerance, **B-value (B25/50 or B25/85) and its tolerance**, the thermistor part number if available, and its wiring position in the 3-pin connector (pin order).
5. **Charger compatibility:**
   - Is the PCM compatible with a CC/CV charger regulating up to **4.23 V maximum**?
   - Could the overcharge detection trip before normal charge termination at the lower end of its tolerance?
   - Do you recommend a lower charge voltage (for example 4.10 V) for this pack?
6. **Temperature limits:**
   - Permitted cell temperature ranges for charge and discharge.
   - Any reduced charge-current requirement at low temperature. The copy states ≤0.3C at 0–20 °C.
   - Confirmation that **45 °C** is the maximum charge temperature.

If possible, please also send the latest full product specification and the PCM schematic or IC part numbers.

Thank you for your support.

Best regards,
[Name]
[Company / Project]
[Email / Phone]

---

## ملخص عربي للأسئلة (بالأولوية التي طلبتها)
1. عتبة فصل الشحن الزائد وتفاوتها (4.28 ± 0.05 V في نسخة الموزع).
2. جهد إعادة السماح بالشحن وزمن التأخير.
3. تيار التفريغ المستمر والذروة، وعتبات حماية التيار.
4. NTC: القيمة، والتفاوت، وقيمة B وتفاوتها، وترتيب الأطراف.
5. توافق PCM مع BQ24074 (حتى 4.23 V)، واحتمال الفصل المبكر.
6. حدود الحرارة للشحن والتفريغ، وتأكيد 45 °C.

## سؤال منفصل مقترح لـ Vybronics (المحرك VC1434B002U)
"Please confirm the absolute maximum DC voltage and the maximum stall current for VC1434B002U. Your datasheet lists only the 2.5–4.3 V operating range. Our supply range is 3.39–4.22 V."
