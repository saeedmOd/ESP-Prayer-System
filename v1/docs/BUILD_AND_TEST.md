# Build and Test (V1)

## Firmware
```
cd v1/firmware
pio run -e nodemcu          # NodeMCU field unit (default profile)
pio run -e esp12f_pcb_v1    # unmanufactured ESP-12F board (boot-safe profile, not validated)
pio run -e nodemcu -t upload
```
Do **not** run `pio run -t uploadfs` on a configured unit: it replaces LittleFS and erases `config.json` (Wi-Fi credentials).

All platform, framework, toolchain and library versions are pinned in `platformio.ini` (see PHASE1_STABILIZATION.md, item 8).

### Reference images (this branch, documentation commit)
| Environment | firmware.bin sha256 |
|---|---|
| nodemcu | `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` |
| esp12f_pcb_v1 | `287d6dec88fd079517c0b29d7d5d5280b117867596ffc971cb0331f49d9913f4` |

The build is deterministic on the pinned toolchain: rebuilding the same commit from an empty `.pio` directory must
reproduce these hashes. A different hash means a different toolchain/library set or source.

## Host unit tests
```
cd v1/firmware
pio test -e native
```
Needs `gcc`/`g++` on PATH. On Windows without MinGW, the Zig toolchain works through wrapper scripts:
```
py -m venv .tools\venv && .tools\venv\Scripts\pip install ziglang==0.13.0
:: gcc.cmd   ->  "<venv>\Scripts\python.exe" -m ziglang cc  -target x86_64-windows-gnu %*
:: g++.cmd   ->  "<venv>\Scripts\python.exe" -m ziglang c++ -target x86_64-windows-gnu %*
:: ar.cmd / ranlib.cmd -> python -m ziglang ar / ranlib
```

## Documentation checks
```
python v1/tools/check_gpio_docs.py           # GPIO_MAP.md must match board_profile.h
python v1/tools/gen_prayer_reference.py      # regenerate the prayer-time reference (needs astral==3.2)
```
