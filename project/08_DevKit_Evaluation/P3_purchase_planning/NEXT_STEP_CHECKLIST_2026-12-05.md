# Next-step checklist for approval (2026-12-05)

Nothing on this list has been purchased, compiled, flashed or integrated.

## Owner decisions / actions
| # | Item | Options / reference | Your decision |
|---|---|---|---|
| 1 | Choose the S3 evaluation board | A (DevKitC-1-N16R8, authorised source) / B (DevKitC-1U-N16R8 from Mouser + 2 U.FL antennas) / C (one DevKitC + Waveshare) — `S3_BOARD_OPTIONS_2026-12-05.md` | ☐ A ☐ B ☐ C |
| 2 | Place the core-kit order within $324.07 before shipping and send me the confirmation | `P3_PURCHASE_RECORD_2026-12-05.md` | ☐ |
| 3 | Approve test execution once kits arrive: compile the evaluation firmware (both targets, both decoders) and flash **new kits only** | `evaluation/P3_devkit_test_firmware/README.md` | ☐ approve ☐ not yet |
| 4 | Approve the host-only evaluation of `Lotconn/adhan-cpp` (pinned commit, tests + P2 astronomical comparison; no integration) | `audit/P1_specs/13_PRAYER_ENGINE_REPLACEMENT_RECOMMENDATION.md` | ☐ approve ☐ not yet |
| 5 | Send the Awqaf letter (or capture the 56 official values manually) | `audit/P1_specs/12_AWQAF_LETTER_DRAFT.md`, `audit/P2_prayer_validation/OFFICIAL_REFERENCE_CAPTURE_TEMPLATE.csv` | ☐ |
| 6 | Fill in the rights register for images and recordings (unknown stays unknown) | `audit/P1_specs/10_RIGHTS_REGISTER_TEMPLATE.csv` | ☐ |
| 7 | Physically identify COM7 as the field unit (prerequisite for the read-only backup) | V1 validation package | ☐ |
| 8 | Proposed P2 acceptance criterion: displayed time within 1 min of the official table for 100 % of samples | `P2_PRAYER_VALIDATION_REPORT.md` | ☐ accept ☐ change |

## Unchanged constraints (carried forward)
- V1 and `common/lib` frozen at `v1-common-baseline-1`; no V1 or shared-library changes.
- Official prayer-time comparison blocked until Awqaf data; current results = astronomical-reference comparisons only. Friday time stays configurable.
- Friday sermon downloads disabled until written permission or an explicit licence.
- Current prayer-engine provenance unknown; not attributed; not used in new commercial firmware.
- TLV320DAC3100 is a candidate only (headphone detection and speaker performance need bench validation).
- No purchase, PCB, production component selection, firmware integration or release.
