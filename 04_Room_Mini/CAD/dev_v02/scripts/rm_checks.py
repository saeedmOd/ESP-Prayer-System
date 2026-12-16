# Shared validation helpers for the Room Mini v02 development steps (FreeCADCmd).
# Pure measurement: nothing here modifies the document.
import FreeCAD as App
import Part

BODIES = ["Shell", "Bezel", "SpeakerChamber"]

# Overlaps that exist by design in the baseline (openings not cut / same-PCB envelopes).
EXPECTED_CLASHES = {
    ("P_Wheel", "Shell"),      # wheel protrudes through the uncut roof slot
    ("P_StopKey", "Shell"),    # key cap protrudes through the uncut roof hole
    ("P_MainParts", "P_UsbC"), # both are envelopes on the same main PCB
}


def r3(x):
    return round(float(x), 3)


def bbox(shape):
    b = shape.BoundBox
    return [r3(b.XMin), r3(b.XMax), r3(b.YMin), r3(b.YMax), r3(b.ZMin), r3(b.ZMax)]


def param(doc, alias):
    value = doc.getObject("Params").get(alias)
    return float(value.Value) if hasattr(value, "Value") else float(value)


def health(doc):
    bad = []
    touched = []
    sketches_not_full = []
    for o in doc.Objects:
        if not o.isValid() or "Invalid" in o.State or "Error" in o.State:
            bad.append([o.Name, o.getStatusString()])
        if "Touched" in o.State:
            touched.append(o.Name)
        if o.TypeId == "Sketcher::SketchObject":
            if o.solve() != 0 or not getattr(o, "FullyConstrained", False):
                sketches_not_full.append(o.Name)
    bodies = {}
    for name in BODIES:
        b = doc.getObject(name)
        s = b.Shape
        bodies[name] = {
            "valid": s.isValid(),
            "solids": len(s.Solids),
            "closed": s.isClosed(),
            "volume": r3(s.Volume),
            "bbox": bbox(s),
            "tip": b.Tip.Name if b.Tip else None,
        }
    return {"invalid": bad, "touched": touched, "sketch_issues": sketches_not_full, "bodies": bodies}


def solids(doc):
    out = []
    for o in doc.Objects:
        if o.Name.startswith("P_") and hasattr(o, "Shape") and not o.Shape.isNull() and o.Shape.Solids:
            out.append(o)
    return out


def clashes(doc):
    printed = [doc.getObject(n) for n in BODIES]
    parts = solids(doc)
    found = []
    for p in parts:
        for b in printed:
            v = p.Shape.common(b.Shape).Volume
            if v > 1e-3:
                found.append([p.Name, b.Name, r3(v)])
    for i, a in enumerate(parts):
        for b in parts[i + 1:]:
            v = a.Shape.common(b.Shape).Volume
            if v > 1e-3:
                found.append([a.Name, b.Name, r3(v)])
    unexpected = [c for c in found if (c[0], c[1]) not in EXPECTED_CLASHES and (c[1], c[0]) not in EXPECTED_CLASHES]
    return found, unexpected


def distance(doc, a, b):
    oa, ob = doc.getObject(a), doc.getObject(b)
    if oa is None or ob is None:
        return None
    return r3(oa.Shape.distToShape(ob.Shape)[0])


def solid_length_along_y(shape, x, z, y0, y1, size=0.2):
    """Total material length of `shape` along a thin probe parallel to Y at (x, z)."""
    probe = Part.makeBox(size, y1 - y0, size, App.Vector(x - size / 2, y0, z - size / 2))
    common = shape.common(probe)
    return r3(common.Volume / (size * size)), [bbox(s) for s in common.Solids]


def all_distances(doc):
    pairs = [
        ("P_MainPCB", "Shell"), ("P_MainPCB", "P_Battery"), ("P_UsbC", "Shell"),
        ("P_Encoder", "Shell"), ("P_TopPCB", "Shell"), ("P_VibMotor", "P_MainPCB"),
        ("P_Battery", "Shell"), ("P_Speaker", "SpeakerChamber"), ("P_MainParts", "Shell"),
        ("P_FajrLED", "P_Battery"), ("P_UsbC", "P_Battery"),
    ]
    return {f"{a}|{b}": distance(doc, a, b) for a, b in pairs}


def main_boss_cylinders(doc, extra=0.01):
    """Global-coordinate solids of the 4 main-board bosses, rebuilt from Params."""
    p = lambda a: param(doc, a)
    xs = [p("main_x") - p("main_w") / 2 + p("mh_inset_x"), p("main_x") + p("main_w") / 2 - p("mh_inset_x")]
    ys = [p("main_y") + p("mh_inset_y"), p("main_y") + p("main_d") - p("mh_inset_y")]
    z0 = p("wall") - extra
    h = p("main_boss_h") + 2 * extra
    cyl = None
    for x in xs:
        for y in ys:
            c = Part.makeCylinder(p("boss_d") / 2 + extra, h, App.Vector(x, y, z0))
            cyl = c if cyl is None else cyl.fuse(c)
    return cyl


def pcb_wall_clearance(doc, pcb_name="P_MainPCB", lift=0.05):
    """Edge clearance of a PCB to the Shell walls/ribs, ignoring its intended seating on the
    bosses: the boss solids are removed and the board is lifted `lift` mm (all in memory)."""
    pcb = doc.getObject(pcb_name).Shape.copy()
    pcb.translate(App.Vector(0, 0, lift))
    shell = doc.getObject("Shell").Shape.cut(main_boss_cylinders(doc))
    d, pts, _ = shell.distToShape(pcb)
    return {"clearance": r3(d), "at_shell": [r3(c) for c in pts[0][0]], "at_pcb": [r3(c) for c in pts[0][1]],
            "overlap_volume": r3(pcb.common(shell).Volume)}
