# Undo the 2026-12-05 folder reorganization (run from the project root in PowerShell)
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force -Path 'audit\concept_sketches' | Out-Null
Move-Item -LiteralPath '05_DIN_Rail\concept_sketches\DIN_RAIL_CONCEPT.png' -Destination 'audit\concept_sketches\DIN_RAIL_CONCEPT.png'
New-Item -ItemType Directory -Force -Path 'audit\concept_sketches' | Out-Null
Move-Item -LiteralPath '03_Living_Room\concept_sketches\LIVING_ROOM_AURA_STYLE_CONCEPT.png' -Destination 'audit\concept_sketches\LIVING_ROOM_AURA_STYLE_CONCEPT.png'
New-Item -ItemType Directory -Force -Path 'audit\concept_sketches' | Out-Null
Move-Item -LiteralPath '03_Living_Room\concept_sketches\LIVING_ROOM_CONCEPT.png' -Destination 'audit\concept_sketches\LIVING_ROOM_CONCEPT.png'
New-Item -ItemType Directory -Force -Path 'audit\concept_sketches' | Out-Null
Move-Item -LiteralPath '04_Room_Mini\concept_sketches\ROOM_MINI_CONCEPTS.png' -Destination 'audit\concept_sketches\ROOM_MINI_CONCEPTS.png'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '09_Ideas_and_Research\component_notes_phase0' -Destination 'audit\research'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '09_Ideas_and_Research\global_research' -Destination 'audit\global_research'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '08_DevKit_Evaluation\P3_purchase_planning' -Destination 'audit\P3_devkit'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '07_Prayer_Times_Validation' -Destination 'audit\P2_prayer_validation'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '06_Platform_Architecture\product_family_audit' -Destination 'audit\product_family_audit'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '06_Platform_Architecture\P1_specs' -Destination 'audit\P1_specs'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '05_DIN_Rail' -Destination 'audit\DIN_Rail'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '04_Room_Mini' -Destination 'audit\Room_Mini'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '03_Living_Room' -Destination 'audit\Living_Room'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '02_V2_Smart_Basic' -Destination 'audit\V2_smart_basic'
Move-Item -LiteralPath '01_V1_Classic\review_2026-12-04' -Destination 'review'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '01_V1_Classic\repo_snapshot' -Destination 'audit\repo_snapshot'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '01_V1_Classic\phase1_firmware_stabilization' -Destination 'audit\Phase1'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '01_V1_Classic\phase0_audit' -Destination 'audit\Phase0'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '01_V1_Classic\baseline_originals' -Destination 'audit\baseline'
New-Item -ItemType Directory -Force -Path 'audit' | Out-Null
Move-Item -LiteralPath '01_V1_Classic\hardware_reviews_revB' -Destination 'audit\V1_hardware_revB'
Move-Item -LiteralPath '00_PROJECT_PLAN' -Destination 'PROJECT_PLAN'
