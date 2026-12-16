# ابدأ من هنا — ESP Prayer System / Smart Athan
# START HERE

آخر تحديث / Last update: 2026-12-05

## أين أجد…؟ / Where do I find…?

| أبحث عن… / Looking for… | المجلد / Folder |
|---|---|
| الخطة، القرارات، المهام، المطلوب مني / Plan, decisions, tasks, my actions | `00_PROJECT_PLAN/` (ابدأ بـ `00_INDEX_AR.md`) |
| **V1 Classic** (ESP8266 + DFPlayer — مجمّدة): مراجعات الدائرة Rev B…B6.1a، الملفات الأصلية، تدقيق Phase 0، تثبيت البرنامج Phase 1 | `01_V1_Classic/` |
| **V2 Smart Basic** (ESP32-C3 + MAX98357A + MicroSD): المعمارية، المواد، GPIO، التوافق | `02_V2_Smart_Basic/` |
| **Living Room** (شاشة 3.5" E32R35T، الجسم المطبوع، أسلوب Aura) | `03_Living_Room/` |
| **Room Mini** (ساعة السرير مع ضوء الفجر) | `04_Room_Mini/` |
| **DIN Rail** (وحدة لوحة الكهرباء) | `05_DIN_Rail/` |
| المعمارية البرمجية المشتركة، الترخيص، رسالة الأوقاف، تقييم محرك المواقيت | `06_Platform_Architecture/` |
| التحقق من دقة مواقيت الصلاة / Prayer-time validation | `07_Prayer_Times_Validation/` |
| أطقم التطوير: قوائم الشراء والميزانية / Dev-kit purchase planning | `08_DevKit_Evaluation/` |
| الأفكار، صور المراجع، البحث العالمي / Ideas, reference images, global research | `09_Ideas_and_Research/` |
| كود التقييم المؤقت وأداة ESP-IDF المعزولة / Evaluation firmware + isolated toolchain | `evaluation/` (لم يُنقل) |
| المستودع، النسخ الاحتياطية، سجلات البناء / Repository clone, backups, build logs | `work/` (لم يُنقل) |

داخل كل مجلد منتج / Inside each product folder: `datasheets/` (أوراق البيانات)، `references/` (صور المراجع)، `concept_sketches/` (رسومات المفهوم)، وملف التقرير الرئيسي `.md`.

## قواعد / Rules
- V1 مجمّدة: لا تعديل على `main` أو `origin/main` أو `v1.11.5`؛ المستودع مجمّد عند `e36aa79`.
- لا شراء، لا برمجة أجهزة، لا تثبيت، لا commit بدون موافقة المالك.
- كل نتيجة مصنّفة: مُتحقق / محسوب / مقترح / لم يُنفذ.

## خريطة المسارات القديمة ← الجديدة / Old → new paths (2026-12-05)
التقارير التاريخية (مراجعات V1، مواصفات P1، P2، P3) **لم تُعدّل نصوصها** حفاظًا على سجلاتها؛ إذا ذكرت مسارًا يبدأ بـ `audit/` استخدم هذا الجدول. الملفات الحية (الخطة وتقارير اليوم) حُدّثت.
Historical reports were not edited (to preserve their recorded evidence); use this table for any `audit/...` path they mention.

| القديم / Old | الجديد / New |
|---|---|
| `PROJECT_PLAN` | `00_PROJECT_PLAN` |
| `audit/V1_hardware_revB` | `01_V1_Classic/hardware_reviews_revB` |
| `audit/baseline` | `01_V1_Classic/baseline_originals` |
| `audit/Phase0` | `01_V1_Classic/phase0_audit` |
| `audit/Phase1` | `01_V1_Classic/phase1_firmware_stabilization` |
| `audit/repo_snapshot` | `01_V1_Classic/repo_snapshot` |
| `review` | `01_V1_Classic/review_2026-12-04` |
| `audit/V2_smart_basic` | `02_V2_Smart_Basic` |
| `audit/Living_Room` | `03_Living_Room` |
| `audit/Room_Mini` | `04_Room_Mini` |
| `audit/DIN_Rail` | `05_DIN_Rail` |
| `audit/P1_specs` | `06_Platform_Architecture/P1_specs` |
| `audit/product_family_audit` | `06_Platform_Architecture/product_family_audit` |
| `audit/P2_prayer_validation` | `07_Prayer_Times_Validation` |
| `audit/P3_devkit` | `08_DevKit_Evaluation/P3_purchase_planning` |
| `audit/global_research` | `09_Ideas_and_Research/global_research` |
| `audit/research` | `09_Ideas_and_Research/component_notes_phase0` |
| `audit/concept_sketches/ROOM_MINI_CONCEPTS.png` | `04_Room_Mini/concept_sketches/ROOM_MINI_CONCEPTS.png` |
| `audit/concept_sketches/LIVING_ROOM_CONCEPT.png` | `03_Living_Room/concept_sketches/LIVING_ROOM_CONCEPT.png` |
| `audit/concept_sketches/LIVING_ROOM_AURA_STYLE_CONCEPT.png` | `03_Living_Room/concept_sketches/LIVING_ROOM_AURA_STYLE_CONCEPT.png` |
| `audit/concept_sketches/DIN_RAIL_CONCEPT.png` | `05_DIN_Rail/concept_sketches/DIN_RAIL_CONCEPT.png` |

التراجع / Undo: `00_PROJECT_PLAN/UNDO_FOLDER_REORGANIZATION_2026-12-05.ps1` · السجل / Record: `00_PROJECT_PLAN/FOLDER_REORGANIZATION_2026-12-05.json`
