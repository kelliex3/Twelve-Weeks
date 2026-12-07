"""Houses: a jump-grab ledge on the porch roof eave next to the compact sedan (t2r-assault-level-layout-1, car x 41.3 .. 46.3, z 441.3 .. 443.9).

From the car (roof top y 0.75 at x 43.5 .. 44.75, trunk y 0.3 at x 45 .. 46) the porch roof's eave (x ~49.27, y 1.87 .. 1.96, z 440 .. 450.5)
is 3.3 m away from the trunk and 1.6 m up.  Houses' FEATURE_DB_2 has no record there, so the player has nothing to catch.

The records copy the Shipyard container jump the player catches (to1-pvp-shipyard-ingame FEATURE_DB_2 edge 8: flags (6, 1, 1, 1), NFace toward
the side you jump from, edge 3.0 m from the container you jump off and 0.31 m above it): a chain of (6, 1, 1, 1) edges <= 2.5 m on the eave
line, NFace -x (toward the car), NUp = the roof's own normal at the eave.  Heights and the eave line are read from the stock collision.

  ledge_edges(src) -> [edge dicts] (prev / next relative to the chain, starting at 0; fence_vault.featuredb offsets them)

The car moves CAR_MOVE m toward the porch (+x): from the trunk the eave was 3.0 - 3.3 m away and 1.66 m up, longer than the car-to-roof
grabs of the stock SP Houses level (its own FEATURE_DB: 2.2 - 2.5 m across, 1.5 - 2.0 m up).  Moved, the trunk end stands 2.1 - 2.2 m from
the eave.  The birch at x 47.52 .. 47.76, z 442.33 .. 442.57 (trunk collision, houses -phys item 2) stays 0.38 m clear of the trunk end (jump left or right of it).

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
CAR_PARTS = (0x157540, 0x157870, 0x158ec0, 0x159410, 0x158420)
CAR_MOVE = 0.9                           # m toward the porch (+x)


def car_entries(src):
    import level_edit as L
    import level_morph as M
    p = M.Render(os.path.join(src, CAR_LEVEL + ".pak")).p
    by = {it.pak_off: it for it in L.find_instances(p)}
    out = []
    for off in CAR_PARTS:
        it = by.get(off)
        if it is None or not it.names:
            raise SystemExit("porch_ledge: no placement record @%#x in %s" % (off, CAR_LEVEL))
        nm = it.names[0][0].replace(".ma", "")
        if not any(k in nm for k in ("compact-sedan", "car-wheel")):
            raise SystemExit("porch_ledge: @%#x is %s, not a part of the compact sedan" % (off, nm))
        box = [round(float(v), 3) for v in list(it.wlo) + list(it.whi)]
        out.append({"name": "%s (porch jump car move)" % nm, "level": CAR_LEVEL, "kind": "transform", "asset": nm, "box": box,
                    "collision": "inside" if off == CAR_BODY else "none", "collision_triangles": 1 if off == CAR_BODY else 0, "active": True,
                    "record": hex(off), "matrix": [1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, CAR_MOVE, 0.0, 0.0, 1.0]})
    return out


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
