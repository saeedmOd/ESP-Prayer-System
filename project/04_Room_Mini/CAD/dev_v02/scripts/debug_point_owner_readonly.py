# Read-only: which Shell additive feature contains a given point, and the boss geometry. Never saves.
import json
import os

import FreeCAD as App

HERE = os.path.dirname(os.path.abspath(__file__))
DEV = os.path.dirname(HERE)
doc = App.openDocument(os.path.join(DEV, "ROOM_MINI_ENCLOSURE_v02_dev.FCStd"))
doc.recompute()
out = {}
probe = App.Vector(36.6, 28.0, 12.85)
for f in doc.getObject("Shell").Group:
    sub = getattr(f, "AddSubShape", None)
    if sub is None or sub.isNull():
        continue
    b = sub.BoundBox
    out[f.Name] = {
        "type": f.TypeId,
        "contains_probe": sub.isInside(probe, 1e-6, True) if sub.Solids else None,
        "bbox": [round(v, 3) for v in (b.XMin, b.XMax, b.YMin, b.YMax, b.ZMin, b.ZMax)],
        "placement": str(sub.Placement),
    }
App.closeDocument(doc.Name)
print("OWNER", json.dumps(out))
