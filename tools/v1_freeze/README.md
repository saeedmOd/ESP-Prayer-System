# V1 shared-code freeze (freeze plan F1–F3)

Approved by the owner on 2026-12-05. This directory adds a guard only; no V1 firmware, hardware or `common/lib` file was changed.

| Step | What | Record |
|---|---|---|
| F1 | Annotated tag `v1-common-baseline-1` on `a83ec41` | git tag |
| F2 | `common/lib` is frozen as the V1 shared baseline. ESP32 development does not edit it; new shared ESP32 code goes to a separate location. | this file, `baseline.json` |
| F3 | Guard `check_v1_freeze.py` compares `HEAD:common/lib` with the frozen tree and checks that changes to `baseline.json` carry the `V1-CHANGE:` marker | this directory |

Run (from the repository root):
```
python tools/v1_freeze/check_v1_freeze.py
```

An approved V1 fix that must touch `common/lib` is committed with `V1-CHANGE: <reason>` in the message and updates `frozen_trees` in `baseline.json`. It runs the V1 native tests and both V1 builds, and records the new image hashes. ESP32 fixes are never synced back automatically.

The prayer engine in `common/lib/prayer_engine` has **unknown provenance pending confirmation**. It is not attributed to any author and must not be published or redistributed until this is resolved.
