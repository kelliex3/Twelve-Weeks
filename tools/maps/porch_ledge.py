"""Houses: a jump-grab ledge on the porch roof eave next to the compact sedan (t2r-assault-level-layout-1, car x 41.3 .. 46.3, z 441.3 .. 443.9).

From the car (roof top y 0.75 at x 43.5 .. 44.75, trunk y 0.3 at x 45 .. 46) the porch roof's eave (x ~49.27, y 1.87 .. 1.96, z 440 .. 450.5)
is 3.3 m away from the trunk and 1.6 m up.  Houses' FEATURE_DB_2 has no record there, so the player has nothing to catch.

The records copy the Shipyard container jump the player catches (to1-pvp-shipyard-ingame FEATURE_DB_2 edge 8: flags (6, 1, 1, 1), NFace toward
the side you jump from, edge 3.0 m from the container you jump off and 0.31 m above it): a chain of (6, 1, 1, 1) edges <= 2.5 m on the eave
line, NFace -x (toward the car), NUp = the roof's own normal at the eave.  Heights and the eave line are read from the stock collision.

  ledge_edges(src) -> [edge dicts] (prev / next relative to the chain, starting at 0; fence_vault.featuredb offsets them)

The car stays at its stock place (CAR_MOVE 0; the 0.9 m move toward the porch was undone).  With CAR_MOVE set it moves +x: from the trunk the eave was 3.0 - 3.3 m away.  Moved, on the solid collision (kind 0x100 items
only) the trunk deck is y 0.2 - 0.36 with its end at x 46.95: the eave is 2.3 m across and 1.6 - 1.7 m up.  The SP Houses level's own climb
ledges (6, ..) that are reached across a gap (22 of them, solid collision) rise at most 1.30 m once the gap is >= 1.9 m (2.0 m / 1.30,
2.3 m / 1.11, 2.8 m / 1.16): this jump asks 0.3 - 0.4 m more than any of ND's, and it failed in game.  The records stay (nothing else uses
the eave); a shorter gap needs the birch at x 47.52 .. 47.76, z 442.33 .. 442.57 moved (the trunk end stands 0.38 m from it).

  python porch_ledge.py car      writes data/houses-geoedits-auto.json: one editor "transform" entry per placement of the car (body, interior,
                                 2 wheels, leaf kit; level_edit.py group), the body's carrying the car's collision (its oriented box takes the
                                 whole hull), the others none (their boxes lie inside the body's: the hull would move twice)
"""
import math
import os

import numpy as np

LEVEL_PHYS = ("t2r-assault-level-layout-1-phys.pak", "t2r-res-neighborhood-fight-houses-phys.pak")
EAVE_Z = (440.0, 450.5)          # the clean eave run (z 437 .. 439.5 has a gable post standing over the eave)
EAVE_X = (48.8, 50.0)            # the eave lies in here; walking +x the roof is the first surface over y 1.0
SEG_MAX = 2.5
FLAGS = [6, 1, 1, 1]


def _tris(src):
    import level_edit as L
    out = []
    for nm in LEVEL_PHYS:
        _, items = L.phys_items(os.path.join(src, nm))
        for it in items:
            try:
                _, T, _ = L.hc.triangles(it.mesh)
            except Exception:
                continue
            c = T.mean(1)
            m = (c[:, 0] > 47.0) & (c[:, 0] < 52.0) & (c[:, 2] > 438.0) & (c[:, 2] < 452.5)
            if m.any():
                out.append(T[m])
    return np.concatenate(out)


def _eave(T, z):
    from fence_vault import _ray_y
    for x in np.arange(EAVE_X[0], EAVE_X[1], 0.01):
        y = _ray_y(T, x, z)
        y = y[(y > 1.0) & (y < 3.0)]
        if len(y):
            return float(x), float(y.max())
    raise SystemExit("porch_ledge: no eave at z %.2f" % z)


def _normal(T, x, z, y):
    c = T.mean(1)
    n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
    n /= np.linalg.norm(n, axis=1, keepdims=True) + 1e-12
    m = (np.abs(c[:, 0] - (x + 0.3)) < 0.4) & (np.abs(c[:, 2] - z) < 1.0) & (np.abs(c[:, 1] - y) < 0.4) & (n[:, 1] > 0.8)
    if not m.any():
        return [0.0, 1.0, 0.0]
    v = n[m].mean(0)
    v /= np.linalg.norm(v)
    return [round(float(q), 6) for q in v]


def ledge_edges(src):
    T = _tris(src)
    n = max(1, math.ceil((EAVE_Z[1] - EAVE_Z[0]) / SEG_MAX))
    zs = np.linspace(EAVE_Z[0], EAVE_Z[1], n + 1)
    pts = [_eave(T, float(z)) + (float(z),) for z in zs]
    edges = []
    for k in range(n):
        (x0, y0, z0), (x1, y1, z1) = pts[k], pts[k + 1]
        d = np.array([x1 - x0, z1 - z0])
        d /= np.linalg.norm(d)
        nf = [round(float(-d[1]), 6), 0.0, round(float(d[0]), 6)]           # p0 -> p1 along +z: NFace -x, toward the car
        edges.append({"p0": [round(x0, 4), round(y0, 4), round(z0, 4)], "p1": [round(x1, 4), round(y1, 4), round(z1, 4)],
                      "nup": _normal(T, (x0 + x1) / 2, (z0 + z1) / 2, (y0 + y1) / 2), "nf": nf, "f": list(FLAGS),
                      "prev": k - 1 if k else 65535, "next": k + 1 if k < n - 1 else 65535, "name": "houses porch ledge"})
    return edges


CAR_LEVEL = "t2r-assault-level-layout-1"
CAR_BODY = 0x157540                      # compact-sedan-a-body (level_edit.py group t2r-assault-level-layout-1 0x157540)
CAR_PARTS = (0x157540, 0x157870, 0x158ec0, 0x159410, 0x159960, 0x158420)    # body, interior, wheels 01 / 02 / 03, leaf kit
CAR_WET = 0x157ba0                       # compact-sedan-a-wet.ma: the body's rain / glass layer, at the body's own matrix, boxes +1e38 / -1e38
                                         # (find_instances skips it: the first move left it, the car's windows, behind)
CAR_MOVE = 0.0                           # m toward the porch (+x); 0 = the car stays at its stock place (moving it 0.9 m was undone: no
                                         # placement / layer / occluder / cull / breakable-box entries and no car_edges records are written)
# float runs of the level pak that are the car's but no placement (found by the car's world coordinates in the pak):
CAR_OCCLUDER = (0x124180, 24)            # INTERACTIVE_BG_1: the car's hull as 6 faces x 4 corners, world vec3s (x 41.97 .. 46.18)
CAR_BG_BOX = 0x173850                    # ... its table entry's world AABB (min3, max3; entry @0x173820, id 0x1f0: faces ptr -> 0x123fa0 -> the corners,
CAR_BG_PLANES = (0x16d740, 6)            # planes ptr -> these 6 planes (n, d) with n.p + d = 0 on each face): the shot / break test uses box + planes,
                                         # so moving the corners alone left the breakable windows at the old place (204q)
CAR_CULL_LEAF = 0x1af9d8                 # a 7-dword node tree (min3, max3, child) after the VRAM_DESC of car-modular-undercarriage: the leaf box of
CAR_CULL_PARENT = 0x1af9bc               # leaf kit + wheels (0x40005) and its parent (the sedan-big next to it shares it)
CAR_REC_FLAGS = {"belt": [2, 1, 129, 1], "roof": [6, 1, 129, 1]}         # the SP compact-sedan-b records (data/prefabs/compact-sedan-b.json):
                                         # vault along the belt line (hood, trunk, sides), climb on the roof's side edges


def _car_body(src):
    import level_edit as L
    import level_morph as M
    p = M.Render(os.path.join(src, CAR_LEVEL + ".pak")).p
    by = {it.pak_off: it for it in L.find_instances(p, variant=True)}
    return p, by


def car_entries(src):
    if not CAR_MOVE:
        return []
    import level_edit as L
    p, by = _car_body(src)
    out = []
    body_box = None
    for off in CAR_PARTS:
        it = by.get(off)
        if it is None or not it.names:
            raise SystemExit("porch_ledge: no placement record @%#x in %s" % (off, CAR_LEVEL))
        nm = it.names[0][0].replace(".ma", "")
        if not any(k in nm for k in ("compact-sedan", "car-wheel")):
            raise SystemExit("porch_ledge: @%#x is %s, not a part of the compact sedan" % (off, nm))
        box = [round(float(v), 3) for v in list(it.wlo) + list(it.whi)]
        if off == CAR_BODY:
            body_box = box
        out.append({"name": "%s (porch jump car move)" % nm, "level": CAR_LEVEL, "kind": "transform", "asset": nm, "box": box,
                    "collision": "inside" if off == CAR_BODY else "none", "collision_triangles": 1 if off == CAR_BODY else 0, "active": True,
                    "record": hex(off), "matrix": [1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, CAR_MOVE, 0.0, 0.0, 1.0]})
    wet = L.unbounded_record(p, CAR_WET)
    if wet is None or "compact-sedan-a-wet" not in wet.proto or np.abs(wet.M - by[CAR_BODY].M).max() > 1e-5:
        raise SystemExit("porch_ledge: @%#x is not the sedan's wet layer at the body's matrix" % CAR_WET)
    out.append({"name": "compact-sedan-a-wet (porch jump car move)", "level": CAR_LEVEL, "kind": "transform", "asset": "compact-sedan-a-wet",
                "box": body_box, "collision": "keep_shadow", "collision_triangles": 0, "active": True, "record": hex(CAR_WET),
                "matrix": out[0]["matrix"]})
    f = lambda o, n: [float(v) for v in np.frombuffer(p.d, "<f4", n, o)]
    occ = f(CAR_OCCLUDER[0], 3 * CAR_OCCLUDER[1])
    q = np.array(occ).reshape(-1, 3)
    lo, hi = np.array(body_box[:3]) - 0.5, np.array(body_box[3:]) + 0.5
    if not ((q >= lo) & (q <= hi)).all():
        raise SystemExit("porch_ledge: the occluder run @%#x is not the car's (points outside its box)" % CAR_OCCLUDER[0])
    leaf, par = f(CAR_CULL_LEAF, 6), f(CAR_CULL_PARENT, 6)
    if not (abs(leaf[0] - by[0x158420].wlo[0]) < 0.02 and abs(leaf[3] - by[0x158420].whi[0]) < 0.02 and par[3] >= leaf[3]):
        raise SystemExit("porch_ledge: the cull box @%#x is not the leaf kit's" % CAR_CULL_LEAF)
    nleaf = [leaf[0] + CAR_MOVE] + leaf[1:3] + [leaf[3] + CAR_MOVE] + leaf[4:6]
    npar = par[:3] + [max(par[3], nleaf[3])] + par[4:6]
    bgb = f(CAR_BG_BOX, 6)
    if not all(abs(bgb[k] - (q.min(0) if k < 3 else q.max(0))[k % 3]) < 1e-3 for k in range(6)):
        raise SystemExit("porch_ledge: @%#x is not the AABB of the car's hull corners" % CAR_BG_BOX)
    pl = f(CAR_BG_PLANES[0], 4 * CAR_BG_PLANES[1])
    for k in range(CAR_BG_PLANES[1]):
        n_, d_ = np.array(pl[4 * k:4 * k + 3]), pl[4 * k + 3]
        r = q @ n_ + d_
        if r.max() > 2e-3 or (np.abs(r) < 2e-3).sum() != 12:
            raise SystemExit("porch_ledge: plane %d @%#x is not a face of the car's hull" % (k, CAR_BG_PLANES[0]))
    npl = [v - CAR_MOVE * pl[k - 3] if k % 4 == 3 else v for k, v in enumerate(pl)]           # d' = d - n . (CAR_MOVE, 0, 0)
    out.append({"name": "compact-sedan-a occluder + cull box (porch jump car move)", "level": CAR_LEVEL, "kind": "patch_floats", "box": body_box,
                "active": True, "writes": [
                    {"off": hex(CAR_OCCLUDER[0]), "expect": occ, "new": [v + (CAR_MOVE if k % 3 == 0 else 0.0) for k, v in enumerate(occ)]},
                    {"off": hex(CAR_BG_BOX), "expect": bgb, "new": [v + (CAR_MOVE if k % 3 == 0 else 0.0) for k, v in enumerate(bgb)]},
                    {"off": hex(CAR_BG_PLANES[0]), "expect": pl, "new": npl},
                    {"off": hex(CAR_CULL_LEAF), "expect": leaf, "new": nleaf},
                    {"off": hex(CAR_CULL_PARENT), "expect": par, "new": npar}]})
    return out


def _car_hull(src):
    """the car's collision triangles (assault -phys item 1 + the scraps of the others inside its box) in the BODY's local frame, and the body's
    world matrix after the move"""
    import level_edit as L
    p, by = _car_body(src)
    body = by[CAR_BODY]
    Ts = []
    for nm in LEVEL_PHYS:
        _, items = L.phys_items(os.path.join(src, nm))
        for it in items:
            try:
                L.hc.triangles(it.mesh)
            except Exception:
                continue
            _, T = L._tri_sel_obb(it.mesh, [body], margin=0.05)
            if len(T):
                Ts.append(np.asarray(T, float))
    T = np.concatenate(Ts)
    loc = (np.c_[T.reshape(-1, 3), np.ones(T.size // 3)] @ np.linalg.inv(body.M))[:, :3].reshape(-1, 3, 3)
    Mw = body.M.copy()
    Mw[3, 0] += CAR_MOVE
    return loc, Mw


def _march(loc, x, z, dx, dz, drop):
    """walk from (x, z) (car-local) along (dx, dz) over the hull top until it ends or falls `drop` below where the walk started -> the last
    point on top (x, y, z)"""
    from fence_vault import _ray_y
    y0 = _ray_y(loc, x, z)
    if not len(y0):
        raise SystemExit("porch_ledge: no hull top at car-local %.2f %.2f" % (x, z))
    y0 = y0.max()
    last = (x, y0, z)
    for k in range(1, 200):
        px, pz = x + dx * 0.01 * k, z + dz * 0.01 * k
        y = _ray_y(loc, px, pz)
        if not len(y) or y.max() < y0 - drop:
            break
        last = (px, float(y.max()), pz)
    return last


def car_edges(src):
    """vault / climb records of the moved sedan (it never had any: Houses' FEATURE_DB_2 is empty there), made the way the SP compact sedans
    carry them: belt-line vault edges round hood, trunk and sides (CAR_REC_FLAGS belt), the roof's side edges to climb on (roof).  Every point is
    read off the car's own collision (car-local hull top, the walk outward stops where the top ends), then placed with the moved body matrix.
    -> [edge dicts] (prev / next relative, from 0)"""
    if not CAR_MOVE:
        return []
    loc, Mw = _car_hull(src)
    R = Mw[:3, :3] / np.linalg.norm(Mw[:3, :3], axis=1, keepdims=True)
    up = R[1] / np.linalg.norm(R[1])
    lines = []                                   # (kind, [local points], local outward (dx, dz))
    lines.append(("belt", [_march(loc, x, -1.9, 0, -1, 0.15) for x in np.linspace(-0.8, 0.8, 5)], (0.0, -1.0)))     # trunk end (porch side)
    lines.append(("belt", [_march(loc, x, 2.0, 0, 1, 0.15) for x in np.linspace(0.8, -0.8, 5)], (0.0, 1.0)))         # hood end
    for s in (1, -1):
        zs = np.linspace(-2.1, 2.1, 9) if s > 0 else np.linspace(2.1, -2.1, 9)
        lines.append(("belt", [_march(loc, s * 0.85, z, s, 0, 0.15) for z in zs], (float(s), 0.0)))
        zr = np.linspace(-0.75, 0.25, 3) if s > 0 else np.linspace(0.25, -0.75, 3)
        lines.append(("roof", [_march(loc, s * 0.3, z, s, 0, 0.06) for z in zr], (float(s), 0.0)))
    edges = []
    for kind, pts, (dx, dz) in lines:
        W = (np.c_[np.array(pts), np.ones(len(pts))] @ Mw)[:, :3]
        nf = np.array([dx, 0.0, dz]) @ R
        nf[1] = 0.0
        nf /= np.linalg.norm(nf)
        base = len(edges)
        for k in range(len(W) - 1):
            edges.append({"p0": [round(float(v), 4) for v in W[k]], "p1": [round(float(v), 4) for v in W[k + 1]],
                          "nup": [round(float(v), 6) for v in up], "nf": [round(float(v), 6) for v in nf], "f": list(CAR_REC_FLAGS[kind]),
                          "prev": base + k - 1 if k else 65535, "next": base + k + 1 if k < len(W) - 2 else 65535, "name": "houses sedan " + kind})
    return edges


def main(a):
    import json
    if a[:1] != ["car"]:
        print(__doc__)
        return 1
    src = a[a.index("--src") + 1] if "--src" in a else os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), "re", "maps", "level-edit-cache", "src")
    here = os.path.dirname(os.path.abspath(__file__))
    pa = os.path.join(here, "data", "houses-geoedits-auto.json")
    d = json.load(open(pa, encoding="utf-8")) if os.path.exists(pa) else {"key": "houses", "version": 1, "edits": []}
    d["_comment"] = "build-only geometry edits of Houses written by scripts (tools/maps/porch_ledge.py car), never by the Scene Editor"
    d["edits"] = [e for e in d["edits"] if "(porch jump car move)" not in e.get("name", "")] + car_entries(src)
    json.dump(d, open(pa, "w", encoding="utf-8", newline="\n"), indent=1)
    print("car: %d placements moved %.2f m +x -> %s" % (len(car_entries(src)), CAR_MOVE, pa))
    return 0


if __name__ == "__main__":
    import sys
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "models"))
    sys.exit(main(sys.argv[1:]))
