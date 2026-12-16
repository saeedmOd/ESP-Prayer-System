# Read-only: body-to-body interference and keep-out vs shell overlap. Never saves.
import json
import os
import traceback

import FreeCAD as App

HERE = os.path.dirname(os.path.abspath(__file__))
DEV = os.path.dirname(HERE)
DOC_PATH = os.path.join(DEV, "ROOM_MINI_ENCLOSURE_v02_dev.FCStd")
OUT_JSON = os.path.join(DEV, "inspection", "inspection_v02_bodies.json")
report = {"errors": []}

try:
    doc = App.openDocument(DOC_PATH)
    doc.recompute()
    bodies = ["Shell", "Bezel", "SpeakerChamber"]
    pairs = []
    for i, a in enumerate(bodies):
        for b in bodies[i + 1:]:
            sa = doc.getObject(a).Shape
            sb = doc.getObject(b).Shape
            pairs.append([a, b, round(sa.common(sb).Volume, 3), round(sa.distToShape(sb)[0], 3)])
    report["body_pairs"] = pairs

    shell = doc.getObject("Shell").Shape
    ko = []
    for name in ["KO_DisplayWindow", "KO_SpeakerGrille", "KO_FajrDiffuser", "KO_WheelSlot",
                 "KO_StopHole", "KO_UsbC", "Array", "Array001"]:
        o = doc.getObject(name)
        ko.append([name, round(o.Shape.common(shell).Volume, 3),
                   round(o.Shape.common(doc.getObject("Bezel").Shape).Volume, 3)])
    report["keepout_overlap_shell_bezel"] = ko

    # wall thickness at the USB-C location and roof clearance above the encoder
    report["shell_faces"] = len(shell.Faces)
    report["shell_closed"] = shell.isClosed()
    App.closeDocument(doc.Name)
except Exception:
    report["errors"].append(traceback.format_exc())

with open(OUT_JSON, "w", encoding="utf-8") as f:
    json.dump(report, f, indent=1)
print("DONE", json.dumps(report))
