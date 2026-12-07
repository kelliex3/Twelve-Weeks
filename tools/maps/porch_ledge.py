"""Houses: a jump-grab ledge on the porch roof eave next to the compact sedan (t2r-assault-level-layout-1, car x 41.3 .. 46.3, z 441.3 .. 443.9).

From the car (roof top y 0.75 at x 43.5 .. 44.75, trunk y 0.3 at x 45 .. 46) the porch roof's eave (x ~49.27, y 1.87 .. 1.96, z 440 .. 450.5)
is 3.3 m away from the trunk and 1.6 m up.  Houses' FEATURE_DB_2 has no record there, so the player has nothing to catch.

The records copy the Shipyard container jump the player catches (to1-pvp-shipyard-ingame FEATURE_DB_2 edge 8: flags (6, 1, 1, 1), NFace toward
the side you jump from, edge 3.0 m from the container you jump off and 0.31 m above it): a chain of (6, 1, 1, 1) edges <= 2.5 m on the eave
line, NFace -x (toward the car), NUp = the roof's own normal at the eave.  Heights and the eave line are read from the stock collision.

  ledge_edges(src) -> [edge dicts] (prev / next relative to the chain, starting at 0; fence_vault.featuredb offsets them)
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
