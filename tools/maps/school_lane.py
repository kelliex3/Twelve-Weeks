"""School: the closed hallway behind the courtyard restrooms opened as a lane.

The stock level joe-school-fight draws an L-shaped hallway (render mesh joe-school-hallway-wide-b, placement 0x484dc0: linoleum floor at
y 7.23, wood wainscot, drywall, ceiling at 10.72) between two blocked double doors:
  door B  in the covered walkway by the men's restroom, wall along x at z -501.1, frame 0x477c70 (x 303.05 .. 308.58), ivy hanging over it;
  door E  at the hallway's west end, wall along z at x 295.0, frame 0x477940 (z -489.16 .. -483.63), facing the courtyard's east side.
The hallway had no collision at all (no floor, no walls) and both frames are the "blocked" variant (a full-height glass panel).

This script writes data/school-level-edits.json (level_edit entries, applied by stock_edits.level_edits on every build):
  * both door frames stay; each drops only its "blocked" panel: the blocked frame draws submesh 130 (the frame) + 131 (a glass panel
    across the whole frame), and that placement's draw item count goes 2 -> 1 (level_edit "draw_count"; the other blocked doors of the
    level keep their panel).  The open frame's transom (submesh 133) is not added, so the doors have an open transom above them.  The
    frame keeps its own collision (sidelites + head, the doorway under the head at 9.62 is open); only what stands in the doorway goes;
  * the invisible blockers of the two closed doors go (BLOCKERS: a slab in front of door B, a wall quad behind door E);
  * the door leaves and the props standing in the doorways are hidden (folding tables, the ball cart);
  * the ivy that hangs INTO door B goes whole (the curtain over the door in two halves, the overhang above it, two hanging strands: each
    has 18 - 47 % of its triangles in the doorway, the fifth hangs across it 2.5 m in front); the other strands stay as they are; the merged ivy cards of joe-school-hallway-main
    lose only the triangles inside the doorway's width below its head (the ground creep under 7.45 stays);
  * every entry says "lightmap_fix": false: the build's lightmap repair around removed geometry re-lit 91 objects of this level and
    put dark patches on the floors; ND's bake stays as it is until the Scene Editor's Bake Light;
  * new collision: floor (walkway floor material), the hallway's walls (inner, outer, the curved corner), ceiling, the wall over the two
    openings and the open door leaves.
Lighting: the hallway keeps its stock baked light until the Scene Editor's Bake Light is run on School.

  python school_lane.py            write data/school-level-edits.json
  python school_lane.py show       print the entries without writing
"""
import json
import math
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
OUT = os.path.join(HERE, "data", "school-level-edits.json")
LV = "joe-school-fight"
FLOOR_Y = 7.23
CEIL_Y = 10.72
FLOOR_MREC = "0000000000000002"      # the covered walkway's floor record (the hallway's floor collision sounds and behaves like it)
# floor slabs 0.2 m thick: the phys items that carry that record start at y 7.0 (their quantised mesh domain); a new box must lie inside it

DOORS = {                            # blocked frame record -> name, the doorway under the frame head (collision whose centroid is in it goes: closed-door
    # leftovers, the table and cart posts, low clutter; the frame's sidelites and head stay).  Door B: x 304.56 .. 307.06, door E: z -487.65 .. -485.15
    "0x477c70": ("door B (restroom walkway)", [304.62, 7.3, -501.7, 307.0, 9.55, -500.95]),
    "0x477940": ("door E (courtyard east)", [294.55, 7.3, -487.6, 295.1, 9.55, -485.2]),       # x up to 295.1: the cabinet inside (295.11 ..) stays
}
HIDE = {                             # placements hidden with their collision
    "0x476730": "door B leaf a-a",
    "0x476fb0": "door B leaf a-b",
    "0x476400": "door E leaf a-a",
    "0x476c80": "door E leaf a-b",
    "0x49b5f0": "door B folding table (open)",
    "0x49b4e0": "door E folding table (open)",
    "0x47c3a0": "door E ball cart",
    "0x499500": "door E ball cart balls",
}
BLOCKERS = {                         # invisible "closed door" collision the frames did not own: (box, tags) - triangles of those tags whose CENTROID is in the box (render untouched)
    # door B: a 1.2 m deep solid slab in the walkway in front of the door (x 303 .. 308.56, z -502.5 .. -501.32, up to the soffit) and the
    # item-5 layer's copy of it.  x inside the jambs (their faces at 302.99 / 308.56 stay), z north of the door's wall face at -501.3 stays.
    # tags: 833 = the slab (record 0100000000000000), 385 / 449 = item 5's layer (records 0023017501024000 / 0123017501024000), 2113 = the
    # removed table's leg posts.  Not 513 / 1: the walkway wall faces and soffit around the opening.
    "door B blocker slab": ([303.1, 7.5, -503.1, 308.5, 10.6, -501.31], [833, 385, 449, 2113]),
    # door E: one wall quad across the whole opening 0.6 m inside the hallway (x 295.7, z -489.56 .. -483.24); the dolly at the south jamb stays
    # (tag 1, record 0100000001020000; the cabinet and box pile beside it are tag 833 and keep their collision)
    "door E blocker wall": ([295.6, 7.5, -488.2, 295.8, 10.6, -483.3], [1]),
}
IVY_GONE = {                         # ivy placements hanging into door B (share of their triangles inside the doorway)
    "0x4d3490": "ivy-weeds-a-grp-b-mod, west half of the curtain over the door (27 %)",
    "0x4d35a0": "ivy-weeds-a-grp-b-mod, east half (47 %)",
    "0x4fb210": "ivy-weeds-a-overhanging-c over the door (29 %)",
    "0x5002d0": "ivy-weeds-b-hanging-mod from the eave (18 %)",
    "0x5003e0": "ivy-weeds-b-hanging-mod from the eave, the curtain 2.5 m in front of the door (35 m2 across the doorway)",
}
IVY_TOP = 9.7                        # m: the doorway head (collision 9.62, frame 9.8): merged ivy cards below this inside the doorway width go
IVY_CARDS = ("joe-school-hallway-main", 366, [304.45, 7.45, -503.3, 307.15, IVY_TOP, -500.8])   # merged ivy cards hanging in door B's width and the walkway in front of it (the ground creep under 7.45 stays)

# outer face of the curved corner (the render wainscot's bottom row), north-west end to south-east end
CURVE = [(302.41, -483.29), (302.92, -483.30), (303.43, -483.35), (303.93, -483.45), (304.42, -483.59), (304.90, -483.77),
         (305.37, -483.98), (305.82, -484.23), (306.25, -484.52), (306.65, -484.84), (307.02, -485.18), (307.37, -485.56),
         (307.69, -485.96), (307.97, -486.39), (308.22, -486.83), (308.44, -487.29), (308.60, -487.78), (308.74, -488.28),
         (308.84, -488.78), (308.90, -489.28), (308.92, -489.80)]
CURVE_CENTRE = (302.7, -489.8)
WALL_T = 0.2
WALL_LO, WALL_HI = FLOOR_Y - 0.2, CEIL_Y + 0.2     # inside the phys items' domains (y 7.0 ..)


def _box(name, x0, y0, z0, x1, y1, z1, like=None, mrec=None):
    b = {"name": name, "center": [round((x0 + x1) / 2, 4), round((y0 + y1) / 2, 4), round((z0 + z1) / 2, 4)],
         "size": [round(x1 - x0, 4), round(y1 - y0, 4), round(z1 - z0, 4)], "yaw": 0.0}
    if like:
        b["like"] = like
    if mrec:
        b["mrec"] = mrec
    return b


def _seg_box(name, a, b, out_dir):
    """a wall box whose inner face runs from a to b (x, z), WALL_T thick toward out_dir"""
    a, b = np.array(a, float), np.array(b, float)
    d = b - a
    L = float(np.linalg.norm(d))
    n = np.array([-d[1], d[0]]) / L
    if n @ np.array(out_dir, float) < 0:
        n = -n
    c = (a + b) / 2 + n * WALL_T / 2
    yaw = math.degrees(math.atan2(-d[1], d[0]))           # level_edit.box_tris: local x -> (cos, -sin) in (x, z)
    return {"name": name, "center": [round(float(c[0]), 4), round((WALL_LO + WALL_HI) / 2, 4), round(float(c[1]), 4)],
            "size": [round(L + 0.12, 4), round(WALL_HI - WALL_LO, 4), WALL_T], "yaw": round(yaw, 3)}


def collision_boxes():
    lo, hi = WALL_LO, WALL_HI
    t = WALL_T
    floor = [
        _box("hallway floor, south leg", 302.5, FLOOR_Y - 0.2, -501.35, 309.1, FLOOR_Y, -489.4, mrec=FLOOR_MREC, like=[305.5, 7.23, -503.2]),
        _box("hallway floor, north leg", 294.6, FLOOR_Y - 0.2, -489.7, 309.1, FLOOR_Y, -483.05, mrec=FLOOR_MREC, like=[293.6, 7.23, -486.4]),
    ]
    ceil = [
        _box("hallway ceiling, south leg", 302.5, CEIL_Y, -501.0, 309.1, CEIL_Y + 0.3, -489.4),
        _box("hallway ceiling, north leg", 294.8, CEIL_Y, -489.7, 309.1, CEIL_Y + 0.3, -483.05),
    ]
    walls = [
        _box("inner wall, south leg (library side)", 302.70 - t, lo, -501.0, 302.70, hi, -489.4),
        _box("inner wall, north leg (library side)", 294.75, lo, -489.51 - t, 302.70, hi, -489.51),
        _box("outer wall, south leg", 308.95, lo, -501.0, 308.95 + t, hi, -489.7),
        _box("outer wall, north leg", 294.75, lo, -483.25, 302.5, hi, -483.25 + t),
        # the wall over the two openings (soffits at 10.47 / 10.48, hallway ceiling 10.72)
        _box("door B lintel", 302.5, 10.45, -501.33, 309.15, hi, -501.0),
        _box("door E lintel", 294.75, 10.45, -489.7, 295.15, hi, -483.05),
    ]
    step = 3
    for i in range(0, len(CURVE) - 1, step):
        a, b = CURVE[i], CURVE[min(i + step, len(CURVE) - 1)]
        mid = ((a[0] + b[0]) / 2 - CURVE_CENTRE[0], (a[1] + b[1]) / 2 - CURVE_CENTRE[1])
        walls.append(_seg_box("outer wall, corner %d" % (i // step + 1), a, b, mid))
    # no "like": each box copies the plain wall material nearest its own centre, in a phys item whose domain holds it
    return floor, walls, ceil


def build():
    import level_edit as le
    import ndpak
    src = le.fetch(LV, os.path.join(le.CACHE, "src"), None, ("",))[""]
    p = ndpak.Pak(src)
    insts = {it.pak_off: it for it in le.find_instances(p)}

    def rec(o):
        it = insts.get(int(o, 16))
        if it is None:
            raise SystemExit("school_lane: %s is no placement of %s (the level changed?)" % (o, LV))
        return it

    def wbox(it, pad=0.0):
        return [round(float(v), 3) for v in list(np.asarray(it.wlo) - pad) + list(np.asarray(it.whi) + pad)]

    ed = []
    for o, (nm, door) in DOORS.items():
        it = rec(o)
        ed.append({"name": nm + ": blocked panel (frame stays)", "level": LV, "action": "draw_count", "box": wbox(it), "render": {"offsets": [o]},
                   "count": 1, "drop": [131], "collision": False})
        ed.append({"name": nm + ": doorway clutter", "level": LV, "action": "remove", "box": door, "render": False,
                   "collision": {"box": door, "mode": "centroid"}})
    for nm, (b, tags) in BLOCKERS.items():
        ed.append({"name": nm, "level": LV, "action": "remove", "box": b, "render": False, "collision": {"box": b, "mode": "centroid", "tags": tags}})
    for o, nm in HIDE.items():
        it = rec(o)
        ed.append({"name": nm, "level": LV, "action": "remove", "box": wbox(it), "render": {"offsets": [o]},
                   "collision": {"obb_of": [o], "margin": 0.1}})
    for o, nm in IVY_GONE.items():
        it = rec(o)
        ed.append({"name": "door B ivy: " + nm, "level": LV, "action": "remove", "box": wbox(it), "render": {"offsets": [o]}, "collision": False})
    asset, si, box = IVY_CARDS
    T = le.submesh_tris(p, si)
    own = [it for it in insts.values() if any(si in ids for _, ids in it.names)]
    if len(own) != 1:
        raise SystemExit("school_lane: ivy card submesh %d has %d placements" % (si, len(own)))
    W = (np.concatenate([T, np.ones(T.shape[:2] + (1,))], 2) @ own[0].M)[:, :, :3]
    cc = W.mean(1)
    lo, hi = np.array(box[:3]), np.array(box[3:])
    tris = [int(i) for i in np.nonzero(((cc >= lo) & (cc <= hi)).all(1))[0]]
    ed.append({"name": "door B ivy cards (%s, low part)" % asset, "level": LV, "action": "remove", "box": [round(float(v), 3) for v in list(W[tris].reshape(-1, 3).min(0) - 0.01) + list(W[tris].reshape(-1, 3).max(0) + 0.01)],
               "render": {"world": True, "instances": False, "cut_name": asset, "cut_index": [si], "cut_tris": tris}, "collision": False})
    floor, walls, ceil = collision_boxes()
    ed.append({"name": "hallway floor", "level": LV, "action": "add", "box": [294.6, 6.9, -501.35, 309.1, 7.23, -483.05], "boxes": floor})
    ed.append({"name": "hallway walls, ceiling, lintels", "level": LV, "action": "add", "box": [294.6, 6.9, -501.35, 309.2, 11.2, -483.0], "boxes": walls + ceil})
    for e in ed:
        e["lightmap_fix"] = False
    return ed


def main(a):
    ed = build()
    if a[:1] == ["show"]:
        print(json.dumps(ed, indent=1))
        return
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        json.dump({"_comment": "written by tools/maps/school_lane.py (do not hand-edit): level_edit entries for the School hallway lane, "
                               "applied by stock_edits.level_edits", "key": "school", "edits": ed}, f, indent=1)
        f.write("\n")
    print("%d entries -> %s" % (len(ed), OUT))


if __name__ == "__main__":
    main(sys.argv[1:])
