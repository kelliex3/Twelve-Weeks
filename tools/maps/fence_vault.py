"""Houses: the bow-house corner fence (res_bow_house_fence_a + its 3 posts + the hanging ivy, t2r-assault-level-layout-1) back in place at
its stock height, with vault edges on its top.

Height: the tallest vault the player has is the 2 m thin vault.  The player overlays (player-overlays.bin) pick the vault clips by
jump-height-run-type 05 / 10 / 15 / 20-meter; anim-overlay-player-jump-height-run-type-20-meter maps vault-begin / mid / over / fall to
ellie-run^vault-2m-thin-*.  The fence stands 1.83 m over the walkable ground (collision plank top y -0.253, ground -2.08 / -2.09 each side of the
long run), inside that 2 m class, so it keeps its stock place: no geometry, ivy or collision moves (SINK = 0; a non-zero SINK sinks every fence
submesh and its collision item as one rigid "detach" piece, see sink_entries).

  vault     data/fixes/openings-houses.json "featuredb": per fence face one chain cap (0,0,0,1) + mains (2,1,1,1) <= 1.2 m + cap (0,0,0,1) on the
            top edge of that face, NFace toward the side you vault from, low-cover posts (98) every ~0.77 m from the ground to the edge = the stock
            SP window vault the Supermarket uses (openings-jackson-market.json).  stock_edits.stage writes it into the Houses map pak's
            FEATURE_DB_2 (empty in the stock pak: Houses had no climb / vault edge at all).

  python fence_vault.py <geoedits.json in> <geoedits.json out> [--src <dir with the source level paks>]
      drops the earlier removal entries of this fence (names "res-neighborhood-fight-houses-layout part 1..6") and earlier sink entries, adds
      sink entries only when SINK > 0, and writes data/fixes/openings-houses.json
"""
import json
import math
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "models"))

LEVEL = "t2r-assault-level-layout-1"
ASSET = "res-neighborhood-fight-houses-layout"
BOX = [58.9, -3.0, 466.5, 61.2, 0.4, 470.0]          # the fence corner (world)
KEEP_OUT = ("fence", "post", "ivy_weeds_a_hanging")    # submesh names that are this fence
SINK = 0.0                                             # m down (0 = stock height, 1.83 m: the 2 m vault class)
COLL_ITEM = 1                                          # the fence's collision item of the -phys (item 0 = the ground under it)
OLD_NAMES = {"%s part %d" % (ASSET, k) for k in range(1, 7)}
CAP = 0.055
MAIN_MAX = 1.2
POST_GAP = 0.772
FLAGS_CAP, FLAGS_MAIN, POST_FLAGS = [0, 0, 0, 1], [2, 1, 1, 1], 98
# the fence's two runs between their posts (measured on the collision tops, see faces()): long run A along z at x ~59.56, short run B along x at z ~469.47
RUN_A_Z = (467.125, 469.341)
RUN_B_X = (59.655, 60.549)
GROUND = {"A-west": -2.08, "A-east": -2.09, "B-south": -2.0, "B-north": -1.43}


def sink_entries(src):
    if SINK <= 0:
        return []
    import level_morph as M
    R = M.Render(os.path.join(src, LEVEL + ".pak"))
    subs = []
    for i in R.world_candidates(BOX, 0.05):
        nm = R.p.submeshes[i]["name"]
        if any(k in nm for k in KEEP_OUT):
            subs.append(i)
    if len(subs) != 11:
        raise SystemExit("fence_vault: expected 11 fence submeshes near %s, found %d" % (BOX, len(subs)))
    lod = {i: next((t for t in R.p.submeshes[i]["name"].split("|") if t.startswith("LOD_")), "") for i in subs}
    first = [i for i in subs if lod[i] in ("LOD_0", "")]
    later = [i for i in subs if lod[i] not in ("LOD_0", "")]
    from scipy.spatial import cKDTree
    moved = []                                          # world positions the earlier entries carry (level_morph's copy step moves those triangles)
    out = []
    tr = {"pivot": [0.0, 0.0, 0.0], "rotation": [0.0, 0.0, 0.0, 1.0], "translation": [0.0, -SINK, 0.0]}
    pc, _ = phys_union_box()
    for n, i in enumerate(first + later):
        s = R.sub(i)
        W = s.world()
        I, live = s.live_tris()
        tris = np.nonzero(live)[0]
        if moved:
            tree = cKDTree(np.concatenate(moved))
            d, _ = tree.query(W, k=1, distance_upper_bound=M.TOL * 1.7321)
            ok = np.isfinite(d)
            carried = ok[I[tris, 0]] & ok[I[tris, 1]] & ok[I[tris, 2]]
            tris = tris[~carried]
        if not len(tris):
            continue
        vid = np.unique(I[tris].ravel())
        if moved:
            tree = cKDTree(np.concatenate(moved))
            d, _ = tree.query(W[vid], k=1)
            own = vid[d > 0.01]                          # check positions only this submesh has
        else:
            own = vid
        if len(own) == 0:
            raise SystemExit("fence_vault: submesh #%d has no position of its own for the check" % i)
        pick = own[np.linspace(0, len(own) - 1, min(6, len(own))).astype(int)]
        Wv = W[vid]
        name = R.p.submeshes[i]["name"]
        tail = name.split("|")[-1]
        e = {"kind": "detach", "version": 1, "name": "fence sunk for vault %d (%s %s)" % (n + 1, tail[:40], lod[i] or "-"),
             "level": LEVEL, "asset": ASSET, "mesh": tail, "sm_offset": hex(R.p.submeshes[i]["offset"]),
             "tris": [int(t) for t in tris], "check": np.round(W[pick], 4).tolist(), "transform": tr,
             "box": np.round(np.concatenate([Wv.min(0), Wv.max(0)]), 3).tolist(), "collision": "none", "collision_triangles": 0, "active": True}
        if not out:                                      # the first entry carries the fence's collision (one item, the padded union box)
            e["collision"], e["items"], e["box"], e["collision_triangles"] = "inside", [COLL_ITEM], [round(v, 3) for v in pc], 108
        out.append(e)
        moved.append(W[np.unique(I[tris].ravel())])
    return out


def phys_union_box():
    import geoedit
    # the removal entries' boxes the editor saved (planks, posts, ivy), padded like a triangle cut's collision
    boxes = [[59.467, -2.779, 466.817, 59.663, -0.215, 469.502], [59.584, -2.779, 469.39, 60.849, -0.215, 469.538],
             [59.371, -2.755, 469.313, 59.681, 0.039, 469.607], [60.495, -2.755, 469.313, 60.805, 0.039, 469.607],
             [59.371, -2.755, 466.861, 59.681, 0.039, 467.157]]
    B = np.array([geoedit.coll_box(b) for b in boxes])
    return list(B[:, :3].min(0)) + list(B[:, 3:].max(0)), B


def faces(src):
    """top edge lines of the two fence runs (collision item COLL_ITEM, top quads at y ~-0.253) -> {face: (p0xz, p1xz, y, nf)} with p0 -> p1 such
    that nf = (-dz, dx) (the stock edges' convention: Supermarket window)"""
    import level_edit as L
    p, items = L.phys_items(os.path.join(src, LEVEL + "-phys.pak"))
    keys, T, _ = L.hc.triangles(items[COLL_ITEM].mesh)
    n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
    ny = n[:, 1] / np.linalg.norm(n, axis=1)
    top = T[(ny > 0.9) & (np.abs(T[:, :, 1].mean(1) + 0.253) < 0.02)]
    y = float(top[:, :, 1].mean()) - SINK
    span = np.ptp(top, axis=1)
    run_a = np.unique(np.round(top[span[:, 2] > 1.0].reshape(-1, 3), 4), axis=0)     # the long run: its top quads span > 1 m in z
    run_b = np.unique(np.round(top[span[:, 0] > 1.0].reshape(-1, 3), 4), axis=0)     # the short run: > 1 m in x
    out = {}
    # run A: corners at its low / high z; west = smaller x at each end
    za, zb = run_a[:, 2].min(), run_a[:, 2].max()
    lo_end, hi_end = run_a[np.abs(run_a[:, 2] - za) < 0.01], run_a[np.abs(run_a[:, 2] - zb) < 0.01]
    w0, w1 = lo_end[lo_end[:, 0].argmin()], hi_end[hi_end[:, 0].argmin()]
    e0, e1 = lo_end[lo_end[:, 0].argmax()], hi_end[hi_end[:, 0].argmax()]

    def at_z(a, b, z):
        t = (z - a[2]) / (b[2] - a[2])
        return (a[0] + (b[0] - a[0]) * t, z)
    out["A-west"] = (at_z(w0, w1, RUN_A_Z[0]), at_z(w0, w1, RUN_A_Z[1]))         # +z: nf = (-1, 0)-ish
    out["A-east"] = (at_z(e0, e1, RUN_A_Z[1]), at_z(e0, e1, RUN_A_Z[0]))         # -z: nf = (+1, 0)-ish
    zs, zn = run_b[:, 2].min(), run_b[:, 2].max()
    out["B-south"] = ((RUN_B_X[1], zs), (RUN_B_X[0], zs))                          # -x: nf = (0, -1)
    out["B-north"] = ((RUN_B_X[0], zn), (RUN_B_X[1], zn))                          # +x: nf = (0, +1)
    return out, y


FILL_LEVEL = "t2r-res-neighborhood-fight-houses"      # its -phys item 9 = the grass terrain the player walks on here
FILL_ITEM = 9
FILL_OUT = 1.1                                         # m out from each fence face
FILL_Z = (467.0, 469.38)                               # the south post .. the south face of run B (the edges run z 467.07 .. 469.40)
FILL_SEGS = 3


def _ray_y(T, x, z):
    """heights of the triangles T (n, 3, 3) under the point (x, z)"""
    A, v0, v1 = T[:, 0], T[:, 2] - T[:, 0], T[:, 1] - T[:, 0]
    px, pz = x - A[:, 0], z - A[:, 2]
    d00, d01, d11 = v0[:, 0] ** 2 + v0[:, 2] ** 2, v0[:, 0] * v1[:, 0] + v0[:, 2] * v1[:, 2], v1[:, 0] ** 2 + v1[:, 2] ** 2
    d20, d21 = px * v0[:, 0] + pz * v0[:, 2], px * v1[:, 0] + pz * v1[:, 2]
    den = d00 * d11 - d01 * d01
    ok = np.abs(den) > 1e-12
    den = np.where(ok, den, 1.0)
    u, v = (d11 * d20 - d01 * d21) / den, (d00 * d21 - d01 * d20) / den
    m = ok & (u >= -1e-6) & (v >= -1e-6) & (u + v <= 1 + 1e-6)
    return (A[:, 1] + u * v0[:, 1] + v * v1[:, 1])[m]


def fill_quads(src):
    """collision slabs over the hole the terrain collision (houses -phys item FILL_ITEM, ~-2.2) leaves along run A: under it the base collision
    lies at -2.45 .. -2.77, so a player standing in the hole had the plank top 2.2 - 2.5 m above its feet (over the 2 m vault) and the vault
    failed there (both ends of the west face).  Per face FILL_SEGS slabs from the face to FILL_OUT m out; each corner takes the terrain height
    at the first terrain hit walking out from the fence along z (the hole bridged flat-ish at the terrain's own height); top 2 cm over it."""
    import level_edit as L
    _, items = L.phys_items(os.path.join(src, FILL_LEVEL + "-phys.pak"))
    _, T, _ = L.hc.triangles(items[FILL_ITEM].mesh)
    n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
    up = n[:, 1] / (np.linalg.norm(n, axis=1) + 1e-12) > 0.8
    c = T.mean(1)
    T = T[up & (c[:, 0] > 56.5) & (c[:, 0] < 63.0) & (c[:, 2] > 465.0) & (c[:, 2] < 471.0)]
    fc, _ = faces(src)

    def terrain(x, z, sgn, face_x):
        for j in range(11):                                   # at the corner with run B the terrain's hole also runs along run B: step south
            for k in range(30):                               # out from (x, z) away from the fence, 5 cm steps, up to 1.5 m
                xx = x + sgn * 0.05 * k
                if (xx - face_x) * sgn < 0.05:
                    continue
                y = _ray_y(T, xx, z - 0.05 * j)
                y = y[(y > -2.6) & (y < -1.6)]
                if len(y):
                    return float(y.max()), [round((xx - x) * sgn, 2), round(0.05 * j, 2)]
        raise SystemExit("fence_vault: no terrain collision within 4 m of %s" % [round(x, 2), round(z, 2)])
    out = []
    for face, sgn in (("A-west", -1.0), ("A-east", 1.0)):
        a, b = sorted(fc[face], key=lambda q: q[1])

        def fx(z):
            return a[0] + (b[0] - a[0]) * (z - a[1]) / (b[1] - a[1])
        zs = np.linspace(FILL_Z[0], FILL_Z[1], FILL_SEGS + 1)
        for k in range(FILL_SEGS):
            z0, z1 = zs[k], zs[k + 1]
            P, gaps = [], []
            for x, z in ((fx(z0) - sgn * 0.02, z0), (fx(z0) + sgn * FILL_OUT, z0), (fx(z1) + sgn * FILL_OUT, z1), (fx(z1) - sgn * 0.02, z1)):
                y, g = terrain(x, z, sgn, fx(z))
                P.append([round(x, 4), round(y, 4), round(z, 4)])
                gaps.append(g)
            like = [round(float(np.mean([q[i] for q in P])), 3) for i in range(3)]
            out.append({"name": "fence vault fill %s %d" % (face, k + 1), "level": FILL_LEVEL, "kind": "quad", "active": True, "points": P,
                        "thickness": 0.04, "like": like, "_terrain_found_m_out": gaps})
    # the ditch north of run B and around run A's corner post: base collision at -2.26 .. -2.45 between the planks, the bank in the north (the
    # assault level's ground, -1.55 .. -1.45), the bank in the west (-1.6 .. -1.9) and the deck in the east (-2.13).  From the ditch the plank
    # top stood 2.1 - 2.2 m up (over the 2 m vault).  A flat slab at bank height (the first fix) stood 0.7 - 0.9 m over the ditch on its
    # sides, so a player who stepped off it could not get back to the fence.  Now: one sloped fill over the whole ditch, a grid whose
    # vertices on firm ground keep the ground's height and whose ditch vertices are solved smooth between them (Laplace), so every open
    # edge meets the ground next to it.  At the fence face (and under the planks) the field is free (no ground to meet there).
    out += ditch_quads(src, fc, out)
    return out


DITCH_X = (58.55, 59.40, 60.85)                        # west part (x 58.55 .. 59.40: from A-west 3's north edge) and east part (to run B's east cap)
DITCH_Z1 = 470.48                                      # the north edge, on the bank
DITCH_LOW = -1.95                                      # ground below this inside the grid = ditch (solved), above = firm (kept): bank -1.4 .. -1.9, ditch -2.0 .. -2.45
DITCH_CELL = 0.25
DITCH_FACE_Y = None


def _ground_tris(src, extra):
    """up-facing collision triangles of both levels near the fence corner (+ the run A fill slabs' tops)"""
    import level_edit as L
    allT = []
    for lv in (FILL_LEVEL, LEVEL):
        _, items = L.phys_items(os.path.join(src, lv + "-phys.pak"))
        for it in items:
            _, T, _ = L.hc.triangles(it.mesh)
            n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
            up = n[:, 1] / (np.linalg.norm(n, axis=1) + 1e-12) > 0.5
            m = up & (T[:, :, 0].max(1) > 57.5) & (T[:, :, 0].min(1) < 62.0) & (T[:, :, 2].max(1) > 468.5) & (T[:, :, 2].min(1) < 471.5)
            allT.append(T[m])
    for e in extra:
        P = np.array(e["points"], float) + [0.0, e.get("thickness", 0.04) / 2, 0.0]
        allT.append(np.array([[P[0], P[1], P[2]], [P[0], P[2], P[3]]]))
    return np.concatenate(allT)


def ground_y(T, x, z, top=-1.0):
    y = _ray_y(T, x, z)
    y = y[y < top]                                     # under the fence's plank / post tops
    return float(y.max()) if len(y) else float("nan")


def ditch_quads(src, fc, slabs):
    T = _ground_tris(src, slabs)
    zn = fc["B-north"][0][1]
    zs = [FILL_Z[1]] + list(np.linspace(zn - 0.02, DITCH_Z1, int(round((DITCH_Z1 - zn) / DITCH_CELL)) + 1))
    nw = max(1, int(round((DITCH_X[1] - DITCH_X[0]) / DITCH_CELL)))
    ne = max(1, int(round((DITCH_X[2] - DITCH_X[1]) / DITCH_CELL)))
    xs = list(np.linspace(DITCH_X[0], DITCH_X[1], nw + 1)) + list(np.linspace(DITCH_X[1], DITCH_X[2], ne + 1))[1:]
    nx, nz = len(xs), len(zs)
    used = np.ones((nz, nx), bool)
    used[0, nw + 1:] = False                           # the row at z 469.38 is only the west part's (east of the corner post it is run B / A-east)
    used[0, nw] = True
    G = np.array([[ground_y(T, x, z) for x in xs] for z in zs])
    free = np.zeros((nz, nx), bool)                    # at the fence: no ground to meet
    for i, x in enumerate(xs):
        if x >= DITCH_X[1] - 1e-6 and x <= RUN_B_X[1] + 0.25:
            free[1, i] = True
    free[0, nw] = True                                 # the corner post's west foot
    edge = np.zeros((nz, nx), bool)
    edge[-1, :] = True
    edge[:, 0] = True
    edge[1:, -1] = True
    edge[0, :nw] = True                                # A-west 3's north edge
    fixed = used & ~free & (edge | (G > DITCH_LOW)) & np.isfinite(G)
    H = np.where(fixed, G, np.nan)
    H[used & ~fixed] = np.nanmean(G[fixed])
    if DITCH_FACE_Y is not None:                       # the fence face row held at this height (vault: feet <= 2 m below the plank top)
        for i in range(nx):
            if free[1, i]:
                fixed[1, i], H[1, i] = True, DITCH_FACE_Y
    for _ in range(4000):
        for a in range(nz):
            for b in range(nx):
                if not used[a, b] or fixed[a, b]:
                    continue
                nb = [H[a2, b2] for a2, b2 in ((a - 1, b), (a + 1, b), (a, b - 1), (a, b + 1))
                      if 0 <= a2 < nz and 0 <= b2 < nx and used[a2, b2]]
                H[a, b] = sum(nb) / len(nb)
    out = []
    for a in range(nz - 1):
        for b in range(nx - 1):
            cell = [(a, b), (a, b + 1), (a + 1, b + 1), (a + 1, b)]
            if not all(used[q] for q in cell):
                continue
            P = [[round(float(xs[q[1]]), 4), round(float(H[q]), 4), round(float(zs[q[0]]), 4)] for q in cell]
            P = [[p[0], round(p[1] - 0.02, 4), p[2]] for p in P]       # top (2 cm over the points) = the ground / the solved height
            like = [round(float(np.mean([q[i] for q in P])), 3) for i in range(3)]
            out.append({"name": "fence vault fill ditch %d" % (len(out) + 1), "level": FILL_LEVEL, "kind": "quad", "active": True, "points": P,
                        "thickness": 0.04, "like": like, "_terrain_found_m_out": [int(fixed[q]) for q in cell]})
    face = [H[1, i] for i in range(nx) if free[1, i] and xs[i] <= RUN_B_X[1]]
    GROUND["B-north"] = round(float(np.mean(face)), 3)
    return out


def featuredb(src):
    fc, y = faces(src)
    edges, posts = [], []
    y = round(y, 4)
    for face, (a, b) in fc.items():
        a, b = np.array(a, float), np.array(b, float)
        L = float(np.linalg.norm(b - a))
        d = (b - a) / L
        nf = [round(-d[1], 6), 0.0, round(d[0], 6)]
        n = max(1, math.ceil(L / MAIN_MAX))
        pts = [a - d * CAP] + [a + (b - a) * k / n for k in range(n + 1)] + [b + d * CAP]
        base = len(edges)
        for k in range(len(pts) - 1):
            f = FLAGS_CAP if k in (0, len(pts) - 2) else FLAGS_MAIN
            edges.append({"p0": [round(float(pts[k][0]), 4), y, round(float(pts[k][1]), 4)], "p1": [round(float(pts[k + 1][0]), 4), y, round(float(pts[k + 1][1]), 4)],
                          "nup": [0.0, 1.0, 0.0], "nf": nf, "f": list(f), "prev": base + k - 1 if k else 65535,
                          "next": base + k + 1 if k < len(pts) - 2 else 65535, "name": "houses fence vault " + face})
        g = GROUND[face]
        if y - g < 0.5:                                   # not worth a cover post (the north side of run B stands 0.35 m over its ground)
            continue
        m = max(1, int(round(L / POST_GAP)))
        for k in range(m):
            c = a + (b - a) * (k + 0.5) / m
            posts.append({"p0": [round(float(c[0]), 4), g, round(float(c[1]), 4)], "p1": [round(float(c[0]), 4), y, round(float(c[1]), 4)],
                          "n0": nf, "n1": [0.0, 1.0, 0.0], "f": POST_FLAGS})
    import porch_ledge                                    # the porch roof's jump-grab ledge by the car (porch_ledge.py): same map, same FEATURE_DB_2
    base = len(edges)
    for e in porch_ledge.ledge_edges(src):
        for k in ("prev", "next"):
            e[k] = e[k] if e[k] == 65535 else e[k] + base
        edges.append(e)
    return {"edges": edges, "posts": posts, "outlines": []}


def main(a):
    if len(a) < 2:
        print(__doc__)
        return 1
    src = a[a.index("--src") + 1] if "--src" in a else os.path.join(os.path.dirname(os.path.dirname(HERE)), "re", "maps", "level-edit-cache", "src")
    d = json.load(open(a[0], encoding="utf-8"))
    old = [e for e in d["edits"] if e.get("name") in OLD_NAMES or e.get("name", "").startswith("fence sunk for vault ")]
    d["edits"] = [e for e in d["edits"] if e not in old]
    new = sink_entries(src)
    d["edits"] += new
    json.dump(d, open(a[1], "w", encoding="utf-8", newline="\n"), indent=1)
    print("geoedits: %d fence removal / old sink entries out, %d sink entries in (%d triangles), -> %s" % (len(old), len(new), sum(len(e["tris"]) for e in new), a[1]))
    ca = os.path.join(HERE, "data", "houses-colledits-auto.json")
    cd = json.load(open(ca, encoding="utf-8")) if os.path.exists(ca) else {"key": "houses", "version": 1, "edits": []}
    cd["_comment"] = "collision slabs over the terrain collision's hole along the bow-house corner fence (tools/maps/fence_vault.py fill_quads)"
    fill = fill_quads(src)
    cd["edits"] = [e for e in cd["edits"] if not e.get("name", "").startswith("fence vault fill ")] + fill
    json.dump(cd, open(ca, "w", encoding="utf-8", newline="\n"), indent=1)
    print("fill: %d collision slabs -> %s (%s)" % (len(fill), ca, ", ".join("%s %s" % (e["name"][-8:], e["_terrain_found_m_out"]) for e in fill)))
    fx = os.path.join(HERE, "data", "fixes", "openings-houses.json")
    cur = json.load(open(fx, encoding="utf-8")) if os.path.exists(fx) else {"_comment": "", "key": "houses", "openings": [], "edits": []}
    cur["_comment"] = "featuredb = vault edges + low-cover posts of the sunk bow-house fence (tools/maps/fence_vault.py); stock_edits.stage writes them into the Houses map pak's FEATURE_DB_2"
    cur["featuredb"] = featuredb(src)
    json.dump(cur, open(fx, "w", encoding="utf-8", newline="\n"), indent=1)
    print("featuredb: %d edges, %d posts -> %s" % (len(cur["featuredb"]["edges"]), len(cur["featuredb"]["posts"]), fx))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
