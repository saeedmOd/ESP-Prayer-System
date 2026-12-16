# Room Mini — مراجعة v05: قراءة CC، وحماية CC، وورقة المعالج والموسّع

التاريخ: 2026-12-07 · مراجعة مكتبية فقط. لا PCB، ولا تصنيع، ولا اختبار فعلي [NP].
الوسوم: [V] datasheet · [W] غير رسمي/ويب · [C] حساب · [A] افتراض · [P] مقترح · [NP] لم يُنفَّذ

## 1. القرارات المعتمدة (من المالك)
| # | القرار |
|---|---|
| D7 | TUSB320LAI بوضع I2C (0x47)، مع حذف R50/R51، وتغذية VDD من +3V3 الرئيسي |
| D8 | قيد جديد على المنظم الرئيسي: **+3V3 ≥ 3.0 V دائمًا** [V، قاعدة TUSB320 لمنع التغذية العكسية عبر I2C] |
| D9 | موسّع **TCA9535** (16 منفذًا) بدل TCA9534 |
| D10 | حماية CC من الكابلات المعيبة دون التأثير على قراءة Rd |
| D11 | التغليفات الصغيرة مقبولة (PCBA أو هواء ساخن للنماذج) |

## 2. حماية CC1/CC2 — المراجعة
**المشكلة:** الحد المطلق لـ CC في TUSB320 هو 6 V [V]. الكابل المعيب قد يقصر CC على VBUS.

| الخيار | ما يحميه | الأثر على Rd | الحكم |
|---|---|---|---|
| ديود ESD منخفض السعة فقط (TPD2E2U06: VRWM 5.5 V، 1.5 pF، تسريب ≤10 nA) [V] | ESD فقط | مهمل | ✗ لا يتحمل قصرًا مستمرًا فوق 5.5 V |
| **TPD2S300** [V] | **OVP حتى 24 V DC + ESD حسب IEC 61000-4-2** على CC1/CC2 | RON(CC تناظري) ≤18.7 Ω مقابل Rd 5.1k → خطأ ≤0.4% [C] | **✓ معتمد في المخطط** |

حقائق TPD2S300 [V]:
- C_CCx مطلق 24 V؛ عتبة OVP بين 5.55 و6.18 V، فيفصل قبل وصول الجهد إلى حد TUSB320 (6 V).
- عند انقطاع التغذية يعرض **Rd خاصة به (4.1–6.1 kΩ)**، فتعمل ميزة البطارية الفارغة.
- بعد التشغيل يزيل Rd الخاصة به ويوصل CC خلال ≤200 µs. تبقى الفجوة الأسوأ بلا Rd حوالي 30 µs.
- **شرط TI:** يُغذّى TPD2S300 مع شريحة CC في الوقت نفسه، وأن تعرض شريحة CC Rd عند بدء التشغيل.
  - هنا VPWR وVM لـ U8 وVDD لـ U7 كلها على +3V3. U7 في وضع UFP (وليس DRP)، فيعرض Rd من البداية ✓ [V+C].
- VPWR/VM من 2.7 إلى 4.5 V؛ مكثف 0.3–1 µF (C43 = 470 nF)؛ VBIAS مع 0.1 µF (C42 25 V)؛ FLT open-drain مع pull-up بين 1.7 و300k (R48 = 100k).
- التغليف WCSP-9 بقياس 1.4 × 1.4 مم (مقبول حسب D11).

## 3. التعديلات في المخطط

### الورقة 1 (Sheet_1)
- حُذفت R50/R51.
- أُضيف Block 7:
  - U8 TPD2S300YFFR.
  - U7 TUSB320LAIRWBR.
  - R46 = 887k (VBUS → VBUS_DET).
  - R47 = 200k (CC_INT_N).
  - R48 = 100k (CC_FLT_N).
  - C41 = 100 nF، C42 = 100 nF 25 V، C43 = 470 nF.
- ربط U7: PORT وADDR وEN_N إلى GND؛ وID غير موصول.
- حُدّثت الملاحظات لتشير إلى TCA9535 والإشارات المنقولة إلى الورقة 2.

### الورقة 2 (Sheet_2 — جديدة): المعالج + الموسّع
- U10 ESP32-C3-MINI-1-N4X:
  - كل الدبابيس حسب جدول Espressif 3-1 [V].
  - 22 دبوس GND موصولة، و14 دبوس NC معلّمة.
- خريطة GPIO المعتمدة (v04):

| GPIO | الشبكة |
|---|---|
| IO0 | ENC_A |
| IO1 | WHEEL_SW |
| IO2 | SD_MISO (R63 = 10k pull-up، strap = 1) |
| IO3 | ENC_B |
| IO4 | BAT_NTC_ADC |
| IO5 | I2S_LRCLK |
| IO6 | SD_SCK |
| IO7 | SD_MOSI |
| IO8 | I2C_SDA (R61 = 4.7k، strap = 1) |
| IO9 | I2C_SCL (R62 = 4.7k، BOOT) |
| IO10 | SD_CS (R64 = 10k) |
| IO18 / IO19 | USB_DN / USB_DP |
| RXD0 (GPIO20) | I2S_BCLK |
| TXD0 (GPIO21) | I2S_DIN |

- EN: R60 = 10k وC60 = 1 µF (توصية Espressif [V]).
- فصل التغذية: C61 = 10 µF وC62 = 100 nF [A].
- نقاط اختبار:
  - TP1 U0RXD/GPIO20، TP2 U0TXD/GPIO21.
  - TP3 BOOT/GPIO9، TP4 EN.
  - TP5 GND، TP6 +3V3.
- U11 TCA9535PWR عند العنوان 0x20 (A2..A0 = GND) [V]:

| المنفذ | الشبكة | الاتجاه |
|---|---|---|
| P00 | MOTOR_EN | مخرج |
| P01 | AMP_SD_MODE | مخرج (شبكة المقاومات في ورقة الصوت، TBD) |
| P02 | EN1_CTL | مخرج يُستخدم كـ open-drain |
| P03 | EN2_CTL | مخرج |
| P04 | BUZZER_EN | مخرج [A] |
| P10 | STOP_SW | مدخل |
| P11 | THERM_A_STATUS | مدخل |
| P12 | PGOOD_N | مدخل |
| P13 | CHG_N | مدخل |
| P14 | CC_INT_N | مدخل |
| P15 | CC_FLT_N | مدخل |
| P16 | SD_CD | مدخل |
| P05، P06، P07، P17 | احتياطي | 10k إلى GND (قاعدة المنافذ غير المستخدمة [V]) |

- INT في U11 غير موصول، لعدم وجود GPIO حر، والبرنامج يقرأ الموسّع بالاستعلام الدوري (polling).
- [V] كل المنافذ تكون مداخل (Hi-Z) عند التشغيل، وهي تتحمل 5 V. لذلك تبقى القيم الافتراضية مضمونة: المحرك متوقف عبر R42، وUSB500 عبر R44/R45، والمضخم في shutdown.
- [P] بما أن منافذ الموسّع تتحمل 5 V [V]، صار ممكنًا ربط R44 بـ VSYS، ليكون USB500 فوريًا قبل ظهور +3V3. **لم يُطبَّق، بانتظار قرارك.**

## 4. الفحوصات
| الفحص | النتيجة |
|---|---|
| sch.check (الورقة 1 / الورقة 2) | لا مشاكل؛ 0 دبابيس غير موصولة؛ 70 + 21 قطعة |
| netlist المشروع (Protel) | **عام عبر الورقتين**: THERM_A_STATUS = R29.2 ↔ U11.P11 ✓؛ و15 شبكة مشتركة بين الورقتين (+3V3، GND، I2C، USB، إشارات الحالة) |
| Design Manager → Check DRC (المشروع) | 91 قطعة. **10 شبكات بدبوس واحد، كلها متوقعة:** ENC_A، ENC_B، WHEEL_SW، I2S_LRCLK، SD_SCK، SD_MOSI، SD_CD، STOP_SW، AMP_SD_MODE، BUZZER_EN. كلها تذهب إلى الأوراق القادمة (الصوت، الواجهة، SD). أُغلق تحذير THERM_A_STATUS السابق |
| تكرار المعرّفات (designators) | لا تكرار (91 قطعة) |
| عناوين I2C | 0x20 (TCA9535)، 0x3C (SSD1306)، 0x47 (TUSB320)، 0x62 (PCA9633 [A])، RTC [A] → لا تعارض |
| الجهود | VBUS_DET عند 19.3 V يساوي 1.87 V، وحده 4 V ✓ [C]. CC محمية حتى 24 V عبر U8 ✓ [V] |

**ملاحظة EasyEDA:**
- تصدير الـ BOM من EasyEDA توقف برسالة "duplicated component IDs". السبب أن المعرّفات الداخلية (gge…) مكررة بين الورقتين، وليس أرقام القطع.
- اخترت **Cancel** حتى لا تُعاد ترقيم أي قطعة دون مراجعة.
- بُني الـ BOM مباشرة من قوائم القطع في الورقتين.
- سيعرض EasyEDA الرسالة نفسها عند "Convert to PCB". الضغط على OK يعيد ترقيم المعرّفات الداخلية فقط، ويجب التحقق بعدها أن أرقام القطع لم تتغير.
- **ملاحظة شكلية:** الورقة 2 أُنشئت بإطار EasyEDA الافتراضي، والمحتوى مرسوم تحته (لا أثر كهربائي).

## 5. التوفر والسعر [W] (تاريخ البحث 2026-12-07، غير مؤكد حتى الطلب)
| القطعة | LCSC | DigiKey |
|---|---|---|
| TUSB320LAIRWBR | 3,438 قطعة، $1.47 (×1) / $1.26 (×10) | 94 قطعة، $2.90 / $2.13 |
| TPD2S300YFFR | **89 قطعة فقط**، $0.55 / $0.43 | 5,403 قطعة، $0.87 / $0.62 |
| TCA9535PWR | 7,650 قطعة، $1.30 / $1.13 | 21,974 قطعة، $2.00 / $1.47 |

⚠️ مخزون TPD2S300 في LCSC منخفض. إن كان التجميع عند JLC فقد يلزم تزويده من DigiKey، أو حجزه مبكرًا.

## 6. ما زال مفتوحًا
1. أوراق الصوت (MAX98357A وشبكة SD_MODE)، والواجهة (OLED، العجلة مع فلتر 10k/10nF [V PEC11R]، STOP، buzzer، PCA9633)، وmicroSD مع card-detect.
2. اختيار المنظم الرئيسي +3V3 مع قيد ≥3.0 V.
3. قرار ربط R44 بـ VSYS.
4. footprints حقيقية وأرقام LCSC (الرموز الحالية مرسومة يدويًا).
5. ردود EEMB وVybronics.
6. كل الاختبارات الفعلية [NP].

## 7. الملفات
- `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/v05_exports/RM_v05_schematic_sheets1-2.pdf`
- `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/v05_exports/RM_v05_Sheet_1.png`
- `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/v05_exports/RM_v05_Sheet_2.png`
- `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/v05_exports/RM_v05_project_netlist_protel.net`
- `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/v05_exports/RM_v05_project_BOM_from_schematic.csv`
- Datasheets [V]:
  - `04_Room_Mini/datasheets/CC_TI_TUSB320LAI_TUSB320HAI.pdf`
  - `04_Room_Mini/datasheets/CCP_TI_TPD2S300.pdf`
  - `04_Room_Mini/datasheets/ESD_TI_TPD2E2U06.pdf`
  - `04_Room_Mini/datasheets/IOX_TI_TCA9535.pdf`
