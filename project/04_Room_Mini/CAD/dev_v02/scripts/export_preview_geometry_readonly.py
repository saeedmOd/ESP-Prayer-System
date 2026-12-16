# Read-only: export section polylines and STL meshes for exported-geometry previews.
# Env: RM_SRC (FCStd path), RM_OUT (output folder). Never saves the document.
import json
import os

import FreeCAD as App
import Mesh
import MeshPart

SRC = os.environ["RM_SRC"]
OUT = os.environ["RM_OUT"]
os.makedirs(OUT, exist_ok=True)

doc = App.openDocument(SRC)
doc.recompute()
sheet = doc.getObject("Params")


def p(alias):
    v = sheet.get(alias)
    return float(v.Value) if hasattr(v, "Value") else float(v)


try:
    usb_zc = p("usb_zc")
except Exception:
    usb_zc = p("wall") + p("main_boss_h") + 3.2

names = ["Shell", "Bezel", "SpeakerChamber", "P_MainPCB", "P_UsbC", "KO_UsbC", "P_Battery",
         "P_MainParts", "P_TopPCB", "P_Encoder", "P_Wheel", "P_Speaker", "P_FajrLED", "P_VibMotor",
         "P_StopKey", "P_StopSwitch", "P_Display"]


def section(shape, normal, d):
    polys = []
    for w in shape.slice(normal, d):
        pts = w.discretize(Deflection=0.05)
        polys.append([[round(v.x, 3), round(v.y, 3), round(v.z, 3)] for v in pts])
    return polys


data = {"usb_x": p("usb_x"), "usb_zc": usb_zc, "usb_w": p("usb_w"), "usb_h": p("usb_h"),
        "sections": {}, "bboxes": {}}
for n in names:
    o = doc.getObject(n)
    if o is None or o.Shape.isNull():
        continue
    s = o.Shape
    b = s.BoundBox
    data["bboxes"][n] = [b.XMin, b.XMax, b.YMin, b.YMax, b.ZMin, b.ZMax]
    data["sections"][n] = {
        "x_usb": section(s, App.Vector(1, 0, 0), p("usb_x")),
        "z_usb": section(s, App.Vector(0, 0, 1), usb_zc),
    }
    mesh = MeshPart.meshFromShape(Shape=s, LinearDeflection=0.2, AngularDeflection=0.3)
    mesh.write(os.path.join(OUT, n + ".stl"))

with open(os.path.join(OUT, "sections.json"), "w", encoding="utf-8") as f:
    json.dump(data, f)
App.closeDocument(doc.Name)
print("EXPORT_DONE", OUT)
