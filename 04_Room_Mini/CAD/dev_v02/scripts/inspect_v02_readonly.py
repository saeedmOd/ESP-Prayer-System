# Read-only inspection of the Room Mini v02 development copy.
# Run with FreeCADCmd. Opens the document, recomputes in memory, writes a JSON
# report next to this script's ../inspection folder. NEVER saves the document.
import json
import os
import sys
import traceback

import FreeCAD as App

HERE = os.path.dirname(os.path.abspath(__file__))
DEV = os.path.dirname(HERE)
DOC_PATH = os.path.join(DEV, "ROOM_MINI_ENCLOSURE_v02_dev.FCStd")
OUT_DIR = os.path.join(DEV, "inspection")
TAG = os.environ.get("RM_TAG", "baseline")
OUT_JSON = os.path.join(OUT_DIR, f"inspection_v02_{TAG}.json")

report = {"doc_path": DOC_PATH, "freecad_version": App.Version(), "errors": []}


def bbox(shape):
    b = shape.BoundBox
    return [round(b.XMin, 3), round(b.XMax, 3), round(b.YMin, 3),
            round(b.YMax, 3), round(b.ZMin, 3), round(b.ZMax, 3)]


def shape_info(obj):
    shape = getattr(obj, "Shape", None)
    if shape is None or shape.isNull():
        return None
    info = {
        "valid": shape.isValid(),
        "solids": len(shape.Solids),
        "bbox": bbox(shape),
    }
    if shape.Solids:
        info["volume_mm3"] = round(shape.Volume, 3)
    return info


def main():
    os.makedirs(OUT_DIR, exist_ok=True)
    doc = App.openDocument(DOC_PATH)
    report["doc_name"] = doc.Name
    report["doc_label"] = doc.Label

    report["pre_recompute_touched"] = [o.Name for o in doc.Objects if "Touched" in o.State]
    report["recompute_count"] = doc.recompute()

    # --- object health ---------------------------------------------------
    objects = []
    for o in doc.Objects:
        entry = {
            "name": o.Name,
            "label": o.Label,
            "type": o.TypeId,
            "state": list(o.State),
            "valid": o.isValid(),
        }
        status = o.getStatusString()
        if status and status != "Valid":
            entry["status"] = status
        in_list_missing = [x for x in o.OutList if x is None]
        if in_list_missing:
            entry["broken_links"] = len(in_list_missing)
        expressions = getattr(o, "ExpressionEngine", [])
        if expressions:
            entry["expressions"] = [[p, e] for p, e in expressions]
        si = shape_info(o)
        if si:
            entry["shape"] = si
        if o.TypeId == "Sketcher::SketchObject":
            entry["sketch_solve"] = o.solve()
            entry["fully_constrained"] = bool(getattr(o, "FullyConstrained", False))
            entry["n_constraints"] = len(o.Constraints)
            entry["n_geometry"] = len(o.Geometry)
        if o.TypeId == "PartDesign::Body":
            entry["tip"] = o.Tip.Name if o.Tip else None
            entry["features"] = [f.Name for f in o.Group
                                 if f.TypeId.startswith("PartDesign::") or f.TypeId.startswith("Sketcher::")]
        if o.TypeId == "App::DocumentObjectGroup":
            entry["children"] = [c.Name for c in o.Group]
        objects.append(entry)
    report["objects"] = objects
    report["invalid_objects"] = [e["name"] for e in objects if not e["valid"] or "Invalid" in e["state"] or "Error" in e["state"]]
    report["still_touched"] = [e["name"] for e in objects if "Touched" in e["state"]]

    # --- Params spreadsheet ---------------------------------------------
    sheet = doc.getObject("Params")
    params = {}
    if sheet is not None:
        for cell in sorted(sheet.getUsedCells()):
            alias = sheet.getAlias(cell)
            if not alias:
                continue
            value = sheet.get(alias)
            if hasattr(value, "Value"):
                params[alias] = {"value": round(value.Value, 4), "unit": str(value.Unit), "content": sheet.getContents(cell)}
            else:
                params[alias] = {"value": value, "content": sheet.getContents(cell)}
    report["params"] = params

    # --- interference between placeholders and the printed bodies ---------
    printed = [o for o in doc.Objects if o.TypeId == "PartDesign::Body"]
    placeholders = [o for o in doc.Objects
                    if o.Name.startswith("P_") and getattr(o, "Shape", None) is not None
                    and not o.Shape.isNull() and o.Shape.Solids]
    clashes = []
    for p in placeholders:
        for b in printed:
            if b.Shape.isNull() or not b.Shape.Solids:
                continue
            common = p.Shape.common(b.Shape)
            if common.Volume > 1e-3:
                clashes.append([p.Name, b.Name, round(common.Volume, 3)])
    for i, a in enumerate(placeholders):
        for b in placeholders[i + 1:]:
            common = a.Shape.common(b.Shape)
            if common.Volume > 1e-3:
                clashes.append([a.Name, b.Name, round(common.Volume, 3)])
    report["clashes"] = clashes

    # --- minimum distances for the v12 findings ----------------------------
    def dist(a, b):
        oa, ob = doc.getObject(a), doc.getObject(b)
        if oa is None or ob is None:
            return None
        return round(oa.Shape.distToShape(ob.Shape)[0], 3)

    pairs = [
        ("P_Encoder", "Shell"), ("P_MainPCB", "P_Battery"), ("P_UsbC", "Shell"),
        ("P_TopPCB", "Shell"), ("P_Wheel", "Shell"), ("P_VibMotor", "P_MainPCB"),
        ("P_Battery", "Shell"), ("P_Speaker", "SpeakerChamber"),
    ]
    report["distances"] = [[a, b, dist(a, b)] for a, b in pairs]

    App.closeDocument(doc.Name)   # close without saving


try:
    main()
except Exception:
    report["errors"].append(traceback.format_exc())

with open(OUT_JSON, "w", encoding="utf-8") as f:
    json.dump(report, f, indent=1, default=str)
print("INSPECTION_DONE", OUT_JSON, "errors:", len(report["errors"]))
