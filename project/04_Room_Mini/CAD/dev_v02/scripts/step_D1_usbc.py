# D1 — USB-C access (Room Mini v02 dev copy only).
#   * main PCB deeper: main_d 32 -> 35 mm (back edge y 59.0, 0.6 mm to inner wall)
#   * receptacle face position made an explicit parameter: usb_face_offset = 0 (flush, per v12;
#     J1 part number still open in ROOM_MINI_BOM_v04.md)
#   * opening cutter 12 x 6.5 -> 13 x 7 mm (USB Type-C overmold max 12.35 x 6.5 mm)
#   * new Shell feature: inside pocket thinning the back wall to 1.2 mm around the opening
#   * usb_chamfer = 0.5 mm recorded for the final machining stage (opening not cut yet)
# Saves ONLY if every gate passes. Run with FreeCADCmd.
import json
import os
import sys
import traceback

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import FreeCAD as App
import Part
import Sketcher

import rm_checks as rc

DEV = os.path.dirname(HERE)
DOC_PATH = os.path.join(DEV, "ROOM_MINI_ENCLOSURE_v02_dev.FCStd")
OUT = os.path.join(DEV, "reports", "D1_result.json")
os.makedirs(os.path.dirname(OUT), exist_ok=True)

result = {"step": "D1", "saved": False, "gates": {}, "errors": []}


def usb_metrics(doc, tag):
    shell = doc.getObject("Shell").Shape
    usb_x = rc.param(doc, "usb_x")
    zc = (doc.getObject("KO_UsbC").Shape.BoundBox.ZMin + doc.getObject("KO_UsbC").Shape.BoundBox.ZMax) / 2
    face_y = doc.getObject("P_UsbC").Shape.BoundBox.YMax
    outer_y = shell.BoundBox.YMax
    usb_w = rc.param(doc, "usb_w")
    m = {
        "usb_x": rc.r3(usb_x),
        "usb_zc": rc.r3(zc),
        "receptacle_face_y": rc.r3(face_y),
        "pcb_back_edge_y": rc.r3(doc.getObject("P_MainPCB").Shape.BoundBox.YMax),
        "outer_back_y": rc.r3(outer_y),
        "recess_face_to_outer": rc.r3(outer_y - face_y),
        "opening_cutter_bbox": rc.bbox(doc.getObject("KO_UsbC").Shape),
    }
    # wall thickness at the opening centre line (inside pocket, just outside the opening)
    probe_x = usb_x + usb_w / 2 + 1.0
    m["wall_at_opening_edge"], _ = rc.solid_length_along_y(shell, probe_x, zc, outer_y - 6, outer_y + 1)
    m["wall_away_from_opening"], _ = rc.solid_length_along_y(shell, usb_x + 14.0, zc, outer_y - 6, outer_y + 1)

    # USB Type-C max overmold 12.35 x 6.5 mm, mated: front face at the receptacle face, extends outward.
    over_w, over_h = 12.35, 6.5
    envelope = Part.makeBox(over_w, outer_y + 10 - face_y, over_h,
                            App.Vector(usb_x - over_w / 2, face_y, zc - over_h / 2))
    shell_cut = shell.cut(doc.getObject("KO_UsbC").Shape)     # in-memory only
    m["overmold_vs_shell_cut_volume"] = rc.r3(envelope.common(shell_cut).Volume)
    m["overmold_to_shell_cut_clearance"] = rc.r3(envelope.distToShape(shell_cut)[0])
    hits = {}
    for o in rc.solids(doc):
        if o.Name in ("P_UsbC",):
            continue
        v = envelope.common(o.Shape).Volume
        if v > 1e-3:
            hits[o.Name] = rc.r3(v)
    m["overmold_vs_placeholders"] = hits
    m["overmold_to_main_pcb"] = rc.r3(envelope.distToShape(doc.getObject("P_MainPCB").Shape)[0])

    # rear main-board bosses vs inner back wall
    boss_y = rc.param(doc, "main_y") + rc.param(doc, "main_d") - rc.param(doc, "mh_inset_y")
    m["rear_boss_centre_y"] = rc.r3(boss_y)
    m["rear_boss_to_inner_wall"] = rc.r3(rc.param(doc, "shell_d") - rc.param(doc, "wall") - (boss_y + rc.param(doc, "boss_d") / 2))
    m["pcb_wall_clearance"] = rc.pcb_wall_clearance(doc)
    return m


def add_param(sheet, row, alias, content):
    sheet.set(f"A{row}", f"'{alias}")
    sheet.set(f"B{row}", content)
    sheet.setAlias(f"B{row}", alias)


def main():
    doc = App.openDocument(DOC_PATH)
    doc.recompute()
    sheet = doc.getObject("Params")

    pre = {
        "health": rc.health(doc),
        "clashes": rc.clashes(doc),
        "distances": rc.all_distances(doc),
        "usb": usb_metrics(doc, "pre"),
    }
    result["pre"] = pre
    if pre["health"]["invalid"] or pre["health"]["sketch_issues"]:
        raise RuntimeError("baseline not healthy - aborting before any change")

    # ---------------- parameters ----------------
    sheet.set(sheet.getCellFromAlias("main_d"), "=35 mm")
    sheet.set(sheet.getCellFromAlias("usb_w"), "=13 mm")
    sheet.set(sheet.getCellFromAlias("usb_h"), "=7 mm")
    row = 98
    add_param(sheet, row + 0, "usb_face_offset", "=0 mm")
    add_param(sheet, row + 1, "usb_zc", "=wall + main_boss_h + 1.6 mm + 1.6 mm")
    add_param(sheet, row + 2, "usb_wall_local", "=1.2 mm")
    add_param(sheet, row + 3, "usb_pocket_margin", "=2 mm")
    add_param(sheet, row + 4, "usb_chamfer", "=0.5 mm")
    sheet.recompute()

    # receptacle placeholder: face = PCB back edge + usb_face_offset (was a fixed +1.0 mm overhang)
    doc.getObject("P_UsbC").setExpression(".Placement.Base.y", "Params.main_y + Params.main_d + Params.usb_face_offset - 7.5 mm")
    ko = doc.getObject("KO_UsbC")
    ko.setExpression(".Placement.Base.z", "Params.usb_zc - Params.usb_h / 2")
    doc.recompute()   # parameter-driven moves (PCB depth, rear bosses, cutter) settle before the new feature

    # ---------------- inside wall pocket on the Shell ----------------
    body = doc.getObject("Shell")
    shell_before = body.Shape.copy()
    result["params_only_shell_volume"] = rc.r3(shell_before.Volume)
    xz = [f for f in body.Origin.OriginFeatures if getattr(f, "Role", "") == "XZ_Plane"][0]
    sk = body.newObject("Sketcher::SketchObject", "UsbPocketSketch")
    sk.AttachmentSupport = [(xz, "")]
    sk.MapMode = "FlatFace"
    sk.setExpression(".AttachmentOffset.Base.z", "-(Params.shell_d - Params.wall)")

    x0, x1, z0, z1 = -6.5, 6.5, 10.0, 22.0
    pts = [App.Vector(x0, z0, 0), App.Vector(x1, z0, 0), App.Vector(x1, z1, 0), App.Vector(x0, z1, 0)]
    for i in range(4):
        sk.addGeometry(Part.LineSegment(pts[i], pts[(i + 1) % 4]), False)
    for i in range(4):
        sk.addConstraint(Sketcher.Constraint("Coincident", i, 2, (i + 1) % 4, 1))
    sk.addConstraint(Sketcher.Constraint("Horizontal", 0))
    sk.addConstraint(Sketcher.Constraint("Horizontal", 2))
    sk.addConstraint(Sketcher.Constraint("Vertical", 1))
    sk.addConstraint(Sketcher.Constraint("Vertical", 3))
    c = sk.addConstraint(Sketcher.Constraint("DistanceX", 0, 1, 0, 2, 17.0))
    sk.renameConstraint(c, "PocketWidth")
    sk.setExpression(f"Constraints[{c}]", "Params.usb_w + 2 * Params.usb_pocket_margin")
    c = sk.addConstraint(Sketcher.Constraint("DistanceY", 1, 1, 1, 2, 11.0))
    sk.renameConstraint(c, "PocketHeight")
    sk.setExpression(f"Constraints[{c}]", "Params.usb_h + 2 * Params.usb_pocket_margin")
    c = sk.addConstraint(Sketcher.Constraint("DistanceX", -1, 1, 0, 1, 1.5))
    sk.renameConstraint(c, "PocketLeft")
    sk.setExpression(f"Constraints[{c}]", "Params.usb_x - Params.usb_w / 2 - Params.usb_pocket_margin")
    c = sk.addConstraint(Sketcher.Constraint("DistanceY", -1, 1, 0, 1, 10.6))
    sk.renameConstraint(c, "PocketBottom")
    sk.setExpression(f"Constraints[{c}]", "Params.usb_zc - Params.usb_h / 2 - Params.usb_pocket_margin")

    pocket = body.newObject("PartDesign::Pocket", "UsbWallPocket")
    pocket.Profile = sk
    pocket.Type = "Length"
    pocket.setExpression("Length", "Params.wall - Params.usb_wall_local")
    sk.Visibility = False
    vol_before = body.Shape.Volume
    doc.recompute()

    removed = shell_before.Volume - body.Shape.Volume
    expected = (rc.param(doc, "usb_w") + 2 * rc.param(doc, "usb_pocket_margin")) * \
               (rc.param(doc, "usb_h") + 2 * rc.param(doc, "usb_pocket_margin")) * \
               (rc.param(doc, "wall") - rc.param(doc, "usb_wall_local"))
    if abs(removed) < 1e-3:
        # pocket went into the empty cavity: flip it into the wall
        pocket.Reversed = True
        doc.recompute()
        removed = shell_before.Volume - body.Shape.Volume
        result["pocket_reversed"] = True
    result["sketch_placement_y"] = rc.r3(sk.getGlobalPlacement().Base.y)
    removed_region = shell_before.cut(body.Shape)
    removed_bbox = rc.bbox(removed_region)
    usb_x = rc.param(doc, "usb_x")
    zc = rc.param(doc, "usb_zc")
    half_w = rc.param(doc, "usb_w") / 2 + rc.param(doc, "usb_pocket_margin")
    half_h = rc.param(doc, "usb_h") / 2 + rc.param(doc, "usb_pocket_margin")
    inner = rc.param(doc, "shell_d") - rc.param(doc, "wall")
    expected_bbox = [usb_x - half_w, usb_x + half_w, inner, inner + rc.param(doc, "wall") - rc.param(doc, "usb_wall_local"),
                     zc - half_h, zc + half_h]
    result["pocket_removed_bbox"] = removed_bbox
    result["pocket_expected_bbox"] = [rc.r3(v) for v in expected_bbox]

    post = {
        "health": rc.health(doc),
        "clashes": rc.clashes(doc),
        "distances": rc.all_distances(doc),
        "usb": usb_metrics(doc, "post"),
        "pocket_removed_volume": rc.r3(removed),
        "pocket_expected_volume": rc.r3(expected),
        "params": {a: rc.r3(rc.param(doc, a)) for a in
                   ["main_d", "usb_w", "usb_h", "usb_x", "usb_zc", "usb_face_offset",
                    "usb_wall_local", "usb_pocket_margin", "usb_chamfer"]},
    }
    result["post"] = post

    pre_unexp = {(a, b) for a, b, _ in pre["clashes"][1]}
    new_unexpected = [c for c in post["clashes"][1] if (c[0], c[1]) not in pre_unexp]
    g = result["gates"]
    g["no_invalid_objects"] = not post["health"]["invalid"]
    g["sketches_fully_constrained"] = not post["health"]["sketch_issues"]
    g["shell_single_closed_solid"] = post["health"]["bodies"]["Shell"]["solids"] == 1 and post["health"]["bodies"]["Shell"]["closed"]
    g["pocket_volume_matches"] = abs(removed - expected) < 0.5
    g["pocket_location_matches"] = all(abs(a - b) < 0.01 for a, b in zip(removed_bbox, expected_bbox))
    g["wall_local_1p2"] = abs(post["usb"]["wall_at_opening_edge"] - rc.param(doc, "usb_wall_local")) < 0.02
    # PCB rests on its bosses by design; measure edge-to-wall clearance with the board lifted 0.05 mm
    g["pcb_edge_clear_of_walls"] = post["usb"]["pcb_wall_clearance"]["overlap_volume"] < 1e-3 and \
        post["usb"]["pcb_wall_clearance"]["clearance"] >= 0.5
    g["overmold_fits_opening"] = post["usb"]["overmold_vs_shell_cut_volume"] < 1e-3
    g["overmold_clear_of_parts"] = not post["usb"]["overmold_vs_placeholders"]
    g["no_new_unexpected_clashes"] = not new_unexpected
    g["rear_boss_clear_of_wall"] = post["usb"]["rear_boss_to_inner_wall"] > 0.5
    result["new_unexpected_clashes"] = new_unexpected

    if all(g.values()):
        doc.save()
        result["saved"] = True
    App.closeDocument(doc.Name)


try:
    main()
except Exception:
    result["errors"].append(traceback.format_exc())

with open(OUT, "w", encoding="utf-8") as f:
    json.dump(result, f, indent=1, default=str)
print("D1_DONE saved=%s gates=%s errors=%d" % (result["saved"], result["gates"], len(result["errors"])))
