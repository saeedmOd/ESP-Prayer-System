# ESP Prayer System — monorepo

| Directory | Content | Status |
|---|---|---|
| `v1/` | ESP8266 generation: field firmware (NodeMCU) and the unmanufactured ESP-12F EasyEDA board | maintained / being stabilised (branch `v1-stabilize`) |
| `v1/firmware/` | PlatformIO project (`pio run -e nodemcu`) | |
| `v1/hardware/` | V1 wiring docs, BOM, Fritzing files, netlists | |
| `common/` | Hardware-independent code shared by V1 and V2 (prayer engine, scheduling core) | |
| `v2/` | ESP32-S3 generation | not started (Phase 2) |

The original layout is preserved unchanged at tag `v1.11.5`.
Build the V1 field firmware:

```
cd v1/firmware
pio run -e nodemcu
```
