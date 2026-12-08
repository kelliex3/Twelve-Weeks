"""Houses: the bow-house corner fence (res_bow_house_fence_a + its 3 posts + the hanging ivy, t2r-assault-level-layout-1) with vault edges
on its top, sunk SINK m so the vault reaches it from the real ground.

Ground: the solid collision (kind 0x100 items) here follows the render ground to the cm.  Over it lies the tall-grass volume (kind 3 items:
houses -phys items 5 / 9, assault item 0, records 06 26 ..; its top is a median 0.47 m over the solid ground map-wide), which the player wades
through.  Measured over the SOLID ground the stock plank top (y -0.254) stands 2.2 - 2.5 m over run A, 2.22 m south and 2.03 m north of run B.

Height: the tallest vault the player has is the 2 m thin vault.  The player overlays (player-overlays.bin) pick the vault clips by
jump-height-run-type 05 / 10 / 15 / 20-meter; anim-overlay-player-jump-height-run-type-20-meter maps vault-begin / mid / over / fall to
ellie-run^vault-2m-thin-*.  SINK 0.6 m puts every face at 1.43 - 1.91 m.  The fence (every submesh, LOD_1 copies, the hanging ivy, the two ivy placements on run A) and its collision
item move down as one rigid "detach" piece; no ground collision changes (slabs at the grass-top height stood ~0.5 m proud of the real ground
and were the "square block" players could not walk back onto).

  vault     data/fixes/openings-houses.json "featuredb": per fence face one chain cap (0,0,0,1) + mains (2,1,1,1) <= 1.2 m + cap (0,0,0,1) on the
            top edge of that face, NFace toward the side you vault from, low-cover posts (98) every ~0.77 m from the solid ground to the edge = the
            stock SP window vault the Supermarket uses (openings-jackson-market.json).  stock_edits.stage writes it into the Houses map pak's
            FEATURE_DB_2 (empty in the stock pak: Houses had no climb / vault edge at all).

  python fence_vault.py [--src <dir with the source level paks>]
      writes the sink entries into data/houses-geoedits-auto.json (build-only, next to porch_ledge.py's car entries), empties this script's
      entries in data/houses-colledits-auto.json, and writes data/fixes/openings-houses.json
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
SINK = 0.6                                             # m down: the plank top over the solid ground 2.2 - 2.51 m -> 1.6 - 1.91 m (2 m vault class)
COLL_ITEM = 1                                          # the fence's collision item of the -phys (item 0 = the tall grass around it)
IVY_RECORDS = (0x15b940, 0x15ba50)                     # the two ivy-weeds-a-grp-a-mod placements draped over run A's top and posts (instances of a shared
                                                       # prototype: world_candidates skips them, so the 0.6 m sink left them floating over the boards)
CAP = 0.055
MAIN_MAX = 1.2
POST_GAP = 0.772
FLAGS_CAP, FLAGS_MAIN, POST_FLAGS = [0, 0, 0, 1], [2, 1, 1, 1], 98
# the fence's two runs between their posts (measured on the collision tops, see faces()): long run A along z at x ~59.56, short run B along x at z ~469.47
RUN_A_Z = (467.125, 469.341)
RUN_B_X = (59.655, 60.549)
GROUND = {}                                            # face -> solid ground height by it (solid_ground)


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
    return out + ivy_entries(R.p)


def ivy_entries(p):
    """the ivy placements on the fence move down with it: one editor "transform" entry per record (no collision, the shadow stays)"""
    import level_edit as L
    by = {it.pak_off: it for it in L.find_instances(p, variant=True)}
    out = []
    for off in IVY_RECORDS:
        it = by.get(off)
        if it is None or "ivy-weeds" not in it.proto:
            raise SystemExit("fence_vault: @%#x in %s is not an ivy placement" % (off, LEVEL))
        lo, hi = np.asarray(it.wlo, float), np.asarray(it.whi, float)
        if np.any(lo > np.array(BOX[3:])) or np.any(hi < np.array(BOX[:3])):
            raise SystemExit("fence_vault: the ivy @%#x lies outside the fence box %s" % (off, BOX))
        nm = os.path.basename(it.proto).replace(".ma", "")
        out.append({"name": "fence sunk for vault ivy %s (%s)" % (hex(off), nm), "level": LEVEL, "kind": "transform", "asset": nm,
                    "box": [round(float(v), 3) for v in list(lo) + list(hi)], "collision": "keep_shadow", "collision_triangles": 0, "active": True,
                    "record": hex(off), "matrix": [1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, -SINK, 0.0, 1.0]})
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


def ground_y(T, x, z, top=-1.0):
    y = _ray_y(T, x, z)
    y = y[y < top]                                     # under the fence's plank / post tops
    return float(y.max()) if len(y) else float("nan")


def solid_ground(src, fc):
    """GROUND[face] = the solid collision's height 0.15 - 0.3 m out from each face (mean along it; the higher of the two per point);
    kind-3 items (tall grass) and the fence's own item are left out"""
    import level_edit as L
    allT = []
    for lv in (LEVEL, "t2r-res-neighborhood-fight-houses"):
        _, items = L.phys_items(os.path.join(src, lv + "-phys.pak"))
        for k, it in enumerate(items):
            if it.kind == 3 or (lv == LEVEL and k == COLL_ITEM):
                continue
            _, T, _ = L.hc.triangles(it.mesh)
            n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
            up = np.abs(n[:, 1]) / (np.linalg.norm(n, axis=1) + 1e-12) > 0.5
            allT.append(T[up & (T[:, :, 0].max(1) > 56.0) & (T[:, :, 0].min(1) < 63.0) & (T[:, :, 2].max(1) > 466.0) & (T[:, :, 2].min(1) < 472.0)])
    T = np.concatenate(allT)
    for face, (a, b) in fc.items():
        a, b = np.array(a, float), np.array(b, float)
        d = (b - a) / np.linalg.norm(b - a)
        nf = np.array([-d[1], d[0]])
        hs = []
        for t in np.linspace(0, 1, 9):
            p = a + (b - a) * t
            hs.append(max(ground_y(T, *(p + nf * 0.15)), ground_y(T, *(p + nf * 0.3))))
        GROUND[face] = round(float(np.nanmean(hs)), 3)
    return GROUND


def featuredb(src):
    fc, y = faces(src)
    solid_ground(src, fc)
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
    base = len(edges)
    for e in porch_ledge.car_edges(src):                  # the moved sedan's belt-line vault + roof climb records (it had none)
        for k in ("prev", "next"):
            e[k] = e[k] if e[k] == 65535 else e[k] + base
        edges.append(e)
    return {"edges": edges, "posts": posts, "outlines": []}


def main(a):
    if a[:1] in (["-h"], ["--help"]):
        print(__doc__)
        return 1
    src = a[a.index("--src") + 1] if "--src" in a else os.path.join(os.path.dirname(os.path.dirname(HERE)), "re", "maps", "level-edit-cache", "src")
    ga = os.path.join(HERE, "data", "houses-geoedits-auto.json")
    gd = json.load(open(ga, encoding="utf-8")) if os.path.exists(ga) else {"key": "houses", "version": 1, "edits": []}
    new = sink_entries(src)
    gd["edits"] = [e for e in gd["edits"] if not e.get("name", "").startswith("fence sunk for vault ")] + new
    json.dump(gd, open(ga, "w", encoding="utf-8", newline="\n"), indent=1)
    print("geoedits-auto: %d sink entries (%.2f m down) -> %s" % (len(new), SINK, ga))
    ca = os.path.join(HERE, "data", "houses-colledits-auto.json")
    if os.path.exists(ca):                                # the earlier fill slabs / block delete of this script: gone (stock collision)
        cd = json.load(open(ca, encoding="utf-8"))
        cd["edits"] = [e for e in cd["edits"] if not e.get("name", "").startswith(("fence vault fill ", "fence corner invisible block"))]
        cd["_comment"] = "build-only collision edits of Houses written by scripts; the fence corner keeps its stock collision (tools/maps/fence_vault.py)"
        json.dump(cd, open(ca, "w", encoding="utf-8", newline="\n"), indent=1)
        print("colledits-auto: %d entries left -> %s" % (len(cd["edits"]), ca))
    fx = os.path.join(HERE, "data", "fixes", "openings-houses.json")
    cur = json.load(open(fx, encoding="utf-8")) if os.path.exists(fx) else {"_comment": "", "key": "houses", "openings": [], "edits": []}
    cur["_comment"] = "featuredb = vault edges + low-cover posts of the sunk bow-house fence (tools/maps/fence_vault.py) + porch roof / sedan records (porch_ledge.py); stock_edits.stage writes them into the Houses map pak's FEATURE_DB_2"
    cur["featuredb"] = featuredb(src)
    json.dump(cur, open(fx, "w", encoding="utf-8", newline="\n"), indent=1)
    print("featuredb: %d edges, %d posts -> %s; solid ground by the faces %s" % (len(cur["featuredb"]["edges"]), len(cur["featuredb"]["posts"]), fx, GROUND))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
