"""Houses: the bow-house corner fence (res_bow_house_fence_a + its 3 posts + the hanging ivy, t2r-assault-level-layout-1) back in place, sunk
into the ground so it stands ~1.0 m, with vault edges on its top.

The fence stands 1.83 m over the walkable ground (collision plank top y -0.253, ground -2.08 / -2.09 each side of the long run): climb height, not
vault height (TLOU2 vaults ~1 m obstacles; the Supermarket window vault that works in game is a 0.92 m sill).  So:

  geometry  every fence submesh (planks LOD_0 x2 + their LOD_1, posts LOD_0 x3 + LOD_1, the hanging ivy) moves down SINK m as a rigid piece
            ("detach" entries, level_morph.py), the fence's collision (item 1 of the level's -phys, tags 705 / 961, 108 triangles) with them.
            The ground collision in the same box (item 0) stays: the collision entry names its item.
            LOD_1 entries leave out the triangles the LOD_0 entry already carries (level_morph moves identical triangles of other submeshes along).
  vault     data/fixes/openings-houses.json "featuredb": per fence face one chain cap (0,0,0,1) + mains (2,1,1,1) <= 1.2 m + cap (0,0,0,1) on the
            top edge of that face, NFace toward the side you vault from, low-cover posts (98) every ~0.77 m from the ground to the edge = the stock
            SP window vault the Supermarket uses (openings-jackson-market.json).  stock_edits.stage writes it into the Houses map pak's
            FEATURE_DB_2 (empty in the stock pak: Houses had no climb / vault edge at all).

  python fence_vault.py <geoedits.json in> <geoedits.json out> [--src <dir with the source level paks>]
      drops the earlier removal entries of this fence (names "res-neighborhood-fight-houses-layout part 1..6"), appends the sink entries,
      and writes data/fixes/openings-houses.json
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
SINK = 0.83                                            # m down: plank top -0.253 -> -1.083 = 1.0 m over the -2.085 ground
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
    fx = os.path.join(HERE, "data", "fixes", "openings-houses.json")
    cur = json.load(open(fx, encoding="utf-8")) if os.path.exists(fx) else {"_comment": "", "key": "houses", "openings": [], "edits": []}
    cur["_comment"] = "featuredb = vault edges + low-cover posts of the sunk bow-house fence (tools/maps/fence_vault.py); stock_edits.stage writes them into the Houses map pak's FEATURE_DB_2"
    cur["featuredb"] = featuredb(src)
    json.dump(cur, open(fx, "w", encoding="utf-8", newline="\n"), indent=1)
    print("featuredb: %d edges, %d posts -> %s" % (len(cur["featuredb"]["edges"]), len(cur["featuredb"]["posts"]), fx))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
