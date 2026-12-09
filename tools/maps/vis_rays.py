"""vis_rays.py - exact PVS (VIS_INFO_1) opening for removed geometry, by ray casting.  Replaces the auto vis (level_edit.auto_vis_edits) on maps whose
sp_maps.json entry has "ray_vis": {...}.

Why: every level pak carries a baked visibility set (re/maps/level-edit.md section 10).  The auto vis opened it by unions: every kd cell within
45 m of a removal got its own bitset | everything the cells within 30 m see, plus a 24 m record grow.  On the Supermarket that left every spot
seeing ~100 % of every level (x3.8 visible object groups over the map; x7 in the alley): the CPU draw list exploded and the GPU waited (players
with fast GPUs at 70-80 % GPU use).

How:
  1. Geometry: every drawn triangle of every map level, tagged with the GEOMETRY_1 placement that draws it (placement +0x98 draw records,
     0x70 each, +0x48 submesh index).  A placement owns the PVS bits [+0xd0, +0xd0 + +0xd4] (one per draw + one extra), every bit of a level
     belongs to exactly one placement.
  2. Eyes: navmesh spots (re/maps/seeds/<key>-nav.json, every 2 m, at +0.9 / 1.6 / 2.3 m) and third-person camera spots 2.4 m around the head,
     within reach (45 m) of a removal box.
  3. Rays (embree, 6000 directions per eye, a fixed rotation per eye) through the EDITED world (the shipped paks) and through the ORIGINAL
     world (the stock paks), the same rays both times.  Foliage does not block.  A kd leaf of a level gets the bits of that level's placements
     hit from an eye inside it.  add = edited hits - original hits: whatever the ray model and the baked PVS disagree on cancels; only what the
     removals uncover is added (to its own bitset: nothing visible before is ever lost).
     Gap beams (added after walls / backdrops behind removed objects went missing in game): a ray that runs further in the edited world than
     in the original one crossed a gap; from that point a "beam_deg" cone of "beam_rays" rays goes on through the edited world and whatever
     it meets is added too.  It closes the 2.6 deg between eye rays and the camera spots no eye sat on.
  4. Leaves no eye reaches inherit the adds of eyed leaves within 2 m.
  5. Viewers outside every record of a level draw none of it (the interior vanished outside the door): in "grow_levels", for every such viewer
     that sees new objects of the level, the nearest record becomes the box around its hull and that viewer (+- 0.75 m), as long as the new
     box takes no space of a record of another priority ("same_prio_levels": records of the same priority may overlap, the engine ORs them:
     those viewers only gain bits).  The viewer's new objects go into the leaf it now lands in.  Every viewer that had a record keeps its leaves.
  6. Write: each changed leaf gets its own Huffman stream, in its old slot when it fits; else widened to a superset that fits (at most 16 extra
     bits); else appended to the end of the stream page with the most room (that page grows; the pages after it and the VRAM trailer move down,
     page-relative pointers do not change).  No new pages, no shared all-visible streams.
  7. Verify: re-read, every leaf decodes to exactly what was planned, the item / submesh tables are unchanged.

Spec: "ray_vis": {"levels": [...vis levels to open], "grow_levels": [...], "same_prio_levels": [...], "reach": 45, "dirs": 6000, "grid": 2}
CLI:  python vis_rays.py measure <map key> [--write DIR] [--spec-only]   (offline numbers on the cached paks; --write: the patched paks too;
      --spec-only: eyes near the map's own removals only, as before the Scene Editor's deletions counted)"""
import hashlib
import itertools
import json
import os
import pickle
import re
import struct
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "models"))
import level_edit as le  # noqa: E402
import ndpak  # noqa: E402

VERSION = 2                                                       # 2: every draw entry of a placement at its own matrix
PLAN_VERSION = 4                                                  # 2: gap beams  3: free eyes (floors the campaign never stood on) + camera volume
SHADOW = re.compile(r"shadow", re.I)
VEG = re.compile(r"veg|(?<!s)tree|leaf|leaves|branch|bush|plant|grass|ivy|foliage", re.I)
SKIP = re.compile(r"^(to1-|sky-|part-|audio-)|-audio$|-const(-|$)")
PAGE_MAX = 0xFFFE0
DEFAULTS = {"reach": 45.0, "dirs": 6000, "grid": 2.0, "inherit": 2.0, "widen_max": 16, "cam_r": 2.4, "cam_up": 0.6,
            "beam_rays": 400, "beam_deg": 10.0, "beam_vox": 1.0, "beam_bins": 642,
            # free eyes: walkable floors of the EDITED world the campaign navmesh never covered (garage, new lanes, behind deleted shelves),
            # flood-filled from the navmesh (step <= free_step m between free_cell m cells, at most free_far m from it).  What a free eye sees
            # is opened whole (not only what the edit changed): the campaign PVS was never built for a camera there.
            "free_cell": 1.5, "free_step": 1.3, "free_far": 15.0, "free_nav": 2.0,
            # the third-person camera orbits the player (a small turn moves it across cells): eyes over its whole volume, voxel-deduped
            "cam_h": [1.0, 1.7, 2.4], "cam_rings": [1.2, 2.4], "cam_n": 8, "cam_vox": 1.5}


# ============================================================================================== geometry
def placements(p):
    it = [x for x in p.items if x[1] == "GEOMETRY_1"]
    if not it:
        return []
    b = it[0][3] + 0x30
    n = struct.unpack_from("<I", p.d, b + 0x10)[0]
    arr = p.ptr(b + 0x38)
    return [x for x in (p.ptr(arr + 8 * i) for i in range(n)) if x]


def level_geom(path):
    """-> (T (n,3,3) float32 world triangles, owner placement index (n), foliage flag (n), bits (placements, 2) = (first bit, draw count))"""
    p = ndpak.Pak(path)
    d = p.d
    pls = placements(p)
    bits = np.array([struct.unpack_from("<II", d, o + 0xd0) for o in pls], np.int64).reshape(-1, 2)
    T, OW, FO = [], [], []
    cache = {}
    for j, o in enumerate(pls):
        M = np.frombuffer(d, "<f4", 16, o).reshape(4, 4).astype(np.float64)
        cnt = struct.unpack_from("<I", d, o + 0xd4)[0]
        dr = p.ptr(o + 0x98)
        if not dr:
            continue
        # A placement draws its meshes once per DRAW ENTRY (list at +0x90, count at +0xC8, 0x80 bytes each, matrix placement-relative:
        # world = entry x placement, level_edit.entry_instance).  Shelves, boxes, bushes placed several times are one placement with several
        # entries, and the Scene Editor deletes ONE copy by parking its entry far below (level_edit hide_dy).  With the placement matrix only,
        # the copies stood in one spot and a deleted copy still blocked the rays: what it hid never opened (holes behind deleted shelves).
        ea, en = p.ptr(o + 0x90), struct.unpack_from("<I", d, o + 0xC8)[0]
        if ea and 0 < en < 4096:
            Ms = [np.frombuffer(d, "<f4", 16, ea + le.ENTRY_STRIDE * k).reshape(4, 4).astype(np.float64) @ M for k in range(en)]
        else:
            Ms = [M]
        for k in range(cnt):
            i = struct.unpack_from("<I", d, dr + 0x70 * k + 0x48)[0]
            if i >= len(p.submeshes):
                continue
            sm = p.submeshes[i]
            if SHADOW.search(sm["name"]) or p.pos_stream(sm) is None or not sm["icount"]:
                continue
            if i not in cache:
                L = le.submesh_tris(p, i)
                I = np.array(p.indices(sm), np.int64).reshape(-1, 3)
                cache[i] = L[I[:, 0] != I[:, 1]]
            L = cache[i]
            if not len(L):
                continue
            H = np.concatenate([L, np.ones(L.shape[:2] + (1,))], 2)
            for Me in Ms:
                W = (H @ Me)[:, :, :3]
                ext = W.reshape(-1, 3)
                if (ext.max(0) - ext.min(0)).max() > 400 or ext[:, 1].max() < -500:     # sky domes / placements or entries parked far below by a removal
                    continue
                T.append(W.astype(np.float32))
                OW.append(np.full(len(W), j, np.int32))
                FO.append(np.full(len(W), bool(VEG.search(sm["name"]))))
    if not T:
        return np.zeros((0, 3, 3), np.float32), np.zeros(0, np.int32), np.zeros(0, bool), bits
    return np.concatenate(T), np.concatenate(OW), np.concatenate(FO), bits


def file_digest(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 22), b""):
            h.update(b)
    return h.hexdigest()[:16]


def geom_cached(path, cache_dir):
    os.makedirs(cache_dir, exist_ok=True)
    c = os.path.join(cache_dir, "geo-%s-v%d.npz" % (file_digest(path), VERSION))
    if os.path.exists(c):
        z = np.load(c)
        return z["T"], z["own"], z["fol"], z["bits"]
    T, own, fol, bits = level_geom(path)
    tmp = c + ".%d.tmp.npz" % os.getpid()
    np.savez(tmp, T=T, own=own, fol=fol, bits=bits)
    os.replace(tmp, c)
    return T, own, fol, bits


# ============================================================================================== PVS records
def hull_box(v, k):
    """tight AABB of record k's plane hull (inside = n . p + d <= 0 for every plane)"""
    pl = np.array(v.planes(k), float)
    P = []
    for i, j, l in itertools.combinations(range(len(pl)), 3):
        A = pl[[i, j, l], :3]
        if abs(np.linalg.det(A)) < 1e-9:
            continue
        x = np.linalg.solve(A, -pl[[i, j, l], 3])
        if (pl[:, :3] @ x + pl[:, 3] <= 1e-3).all():
            P.append(x)
    if not P:
        return None
    P = np.array(P)
    return tuple(P.min(0)) + tuple(P.max(0))


def cover_records(v, P, same_prio, pad=0.75, step=0.5):
    """{record: new axis-box hull} covering the points P (viewers outside every record that see new objects of this level through an opening)
    with as little growth as possible: point by point, the nearest record with a kd tree and a 6-plane hull becomes the box around its hull
    (or its grown box) and the point +- pad, when every sample of the new box outside the old hull lies in no record of another priority
    (same_prio False: in no other record at all; a lower-priority record without a kd tree holds no bits and is ignored).  Viewers that had a
    record keep it (a same-priority overlap ORs both: bits only added)."""
    n = v.cnt
    PL = [np.array(v.planes(k), float) for k in range(n)]
    hb = [hull_box(v, k) for k in range(n)]
    prios = [v.rec(j)[1] for j in range(n)]
    haskd = [(v.rec(j)[0] + 0x10) in v.vfix for j in range(n)]
    cur = {}

    def inside_k(k, Q):
        if k in cur:
            b = cur[k]
            return np.all((Q >= np.array(b[:3]) - 1e-4) & (Q <= np.array(b[3:]) + 1e-4), 1)
        return np.all(Q @ PL[k][:, :3].T + PL[k][:, 3] <= 1e-4, 1)

    def free(Q, k):
        for j in range(n):
            if j == k or hb[j] is None:
                continue
            if same_prio and (prios[j] == prios[k] or (prios[j] < prios[k] and not haskd[j])):
                continue
            b = cur.get(j, hb[j])
            mk = np.all((Q >= np.array(b[:3]) - 0.01) & (Q <= np.array(b[3:]) + 0.01), 1)
            if mk.any() and inside_k(j, Q[mk]).any():
                return False
        return True
    cand = [k for k in range(n) if hb[k] is not None and haskd[k] and len(PL[k]) == 6]
    left = 0
    for p in P:
        if any(inside_k(k, p[None])[0] for k in cand):
            continue
        order = sorted(cand, key=lambda k: np.linalg.norm(np.maximum(0, np.maximum(np.array(cur.get(k, hb[k])[:3]) - p, p - np.array(cur.get(k, hb[k])[3:])))))
        done = False
        for k in order[:8]:
            b = cur.get(k, hb[k])
            nb = tuple(min(b[i], p[i] - pad) for i in range(3)) + tuple(max(b[i + 3], p[i] + pad) for i in range(3))
            xs = np.arange(nb[0], nb[3] + 1e-6, step)
            ys = np.arange(nb[1], nb[4] + 1e-6, 1.0)
            zs = np.arange(nb[2], nb[5] + 1e-6, step)
            Q = np.stack(np.meshgrid(xs, ys, zs, indexing="ij"), -1).reshape(-1, 3)
            Q = Q[~inside_k(k, Q)]
            if free(Q, k):
                cur[k] = nb
                done = True
                break
        left += not done
    return cur, left


def leaves_at(v, pt, recs, grown=None):
    """kd leaf nodes the engine ORs at pt: every record of the highest priority holding pt (grown: {record: box} replaces those hulls)"""
    best, hit = None, []
    for k, pr in recs:
        if grown and k in grown:
            b = grown[k]
            ins = all(b[i] <= pt[i] <= b[i + 3] for i in range(3))
        else:
            ins = v.inside(k, pt)
        if ins:
            if best is None or pr > best:
                best, hit = pr, [k]
            elif pr == best:
                hit.append(k)
    out = []
    for k in hit:
        e, pr, bx = v.rec(k)
        t = v.ptr(e + 0x10)
        if not t:
            continue
        i = 0
        for _ in range(10000):
            nd = t + 24 * i
            if v.p.q(nd + 0x10):
                out.append(nd)
                break
            a, b2 = struct.unpack_from("<ii", v.d, nd)
            ax, sp = a & 3, struct.unpack_from("<f", v.d, nd + 8)[0]
            if ax > 2:
                break
            i = (a >> 2) if pt[ax] > sp else b2
    return out


# ============================================================================================== eyes + rays
def nav_eyes(path, bounds, step):
    x0, x1, z0, z1 = bounds
    pts = []
    for polys in json.load(open(path)).values():
        for poly in polys:
            P = np.array(poly, float)
            lo, hi = P.min(0), P.max(0)
            xs = np.arange(np.floor(lo[0] / step) * step, hi[0] + 1e-6, step)
            zs = np.arange(np.floor(lo[2] / step) * step, hi[2] + 1e-6, step)
            cand = [(x, z) for x in xs for z in zs if x0 <= x <= x1 and z0 <= z <= z1]
            if not cand and x0 <= P[:, 0].mean() <= x1 and z0 <= P[:, 2].mean() <= z1:
                cand = [(P[:, 0].mean(), P[:, 2].mean())]
            for x, z in cand:
                inside = False
                n = len(P)
                for i in range(n):
                    a, b = P[i], P[(i + 1) % n]
                    if (a[2] > z) != (b[2] > z) and x < a[0] + (z - a[2]) * (b[0] - a[0]) / (b[2] - a[2]):
                        inside = not inside
                if inside or len(cand) == 1:
                    w = 1.0 / np.maximum(np.hypot(P[:, 0] - x, P[:, 2] - z), 1e-3)
                    pts.append((x, float((P[:, 1] * w).sum() / w.sum()), z))
    F = np.unique(np.round(np.array(pts, np.float32), 2), axis=0)
    return np.concatenate([F + np.array([0, h, 0], np.float32) for h in (0.9, 1.6, 2.3)]).astype(np.float64)


def floor_cells(worlds_T, F, bounds, rem, cfg):
    """walkable floor cells of the edited world reachable from the navmesh floor points F -> (cells (n,3), free (n,) = farther than free_nav from F)"""
    x0, x1, z0, z1 = bounds
    cs, step = float(cfg["free_cell"]), float(cfg["free_step"])
    P = []
    rng = np.random.default_rng(0)
    for T, fol in worlds_T:
        if not len(T):
            continue
        T = T.astype(np.float64)
        n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
        ln = np.linalg.norm(n, axis=1)
        c = T.mean(1)
        up = (n[:, 1] > 0.7 * np.maximum(ln, 1e-12)) & ~fol
        up &= (c[:, 0] >= x0 - 5) & (c[:, 0] <= x1 + 5) & (c[:, 2] >= z0 - 5) & (c[:, 2] <= z1 + 5)
        if len(rem):
            dd = np.full(len(c), np.inf)
            for bx in rem:
                dd = np.minimum(dd, np.linalg.norm(np.maximum(0, np.maximum(bx[:3] - c, c - bx[3:])), axis=1))
            up &= dd <= cfg["reach"] + 10
        T, area = T[up], 0.5 * ln[up]
        if not len(T):
            continue
        k = np.clip(np.ceil(area / (0.5 * cs * cs)), 1, 400).astype(int)
        ti = np.repeat(np.arange(len(T)), k)
        u, v = rng.random(len(ti)), rng.random(len(ti))
        f = u + v > 1
        u[f], v[f] = 1 - u[f], 1 - v[f]
        A = T[ti]
        P.append(A[:, 0] + (A[:, 1] - A[:, 0]) * u[:, None] + (A[:, 2] - A[:, 0]) * v[:, None])
    if not P:
        return np.zeros((0, 3)), np.zeros(0, bool)
    P = np.concatenate(P)
    key = np.stack([np.floor(P[:, 0] / cs), np.floor(P[:, 2] / cs), np.floor(P[:, 1] / 0.5)], 1).astype(np.int64)
    key, inv = np.unique(key, axis=0, return_inverse=True)
    inv = inv.ravel()
    Y = np.full(len(key), -1e9)
    np.maximum.at(Y, inv, P[:, 1])                                # the cell's highest floor sample in its 0.5 m band
    cells = np.stack([(key[:, 0] + 0.5) * cs, Y, (key[:, 1] + 0.5) * cs], 1)
    col = {}
    for i, (a, b) in enumerate(key[:, :2].tolist()):
        col.setdefault((a, b), []).append(i)
    ok = np.ones(len(cells), bool)                                # no headroom (a floor band 0.5..1.8 m above: under tables / shelves / stairs)
    for idx in col.values():
        if len(idx) < 2:
            continue
        ys = Y[idx]
        for q, i in enumerate(idx):
            d = ys - ys[q]
            if ((d > 0.5) & (d < 1.8)).any():
                ok[i] = False
    from scipy.spatial import cKDTree
    if not len(F):
        return np.zeros((0, 3)), np.zeros(0, bool)
    tf = cKDTree(F[:, [0, 2]])
    dnav = tf.query(cells[:, [0, 2]])[0]
    seen = np.zeros(len(cells), bool)
    for i in np.nonzero(ok & (dnav <= cs))[0]:
        if any(abs(F[j, 1] - cells[i, 1]) <= step for j in tf.query_ball_point(cells[i, [0, 2]], cs)):
            seen[i] = True
    stack = list(np.nonzero(seen)[0])
    while stack:                                                  # flood fill: 8 neighbours, step up / down <= free_step
        i = stack.pop()
        a, b = key[i, 0], key[i, 1]
        for da in (-1, 0, 1):
            for db in (-1, 0, 1):
                for j in col.get((a + da, b + db), ()):
                    if not seen[j] and ok[j] and abs(Y[j] - Y[i]) <= step and dnav[j] <= cfg["free_far"]:
                        seen[j] = True
                        stack.append(j)
    return cells[seen], dnav[seen] > float(cfg["free_nav"])


def cam_volume(floor, cfg):
    """camera eyes around standing floor points: cam_h above the floor x (the head + rings cam_rings of cam_n directions), voxel-deduped"""
    if not len(floor):
        return np.zeros((0, 3)), np.zeros(0, int)
    off = []
    for h in cfg["cam_h"]:
        off.append((0.0, h, 0.0))
        for r in cfg["cam_rings"]:
            for a in np.linspace(0, 2 * np.pi, int(cfg["cam_n"]), endpoint=False):
                off.append((np.cos(a) * r, h, np.sin(a) * r))
    off = np.array(off)
    C = (floor[:, None, :] + off[None]).reshape(-1, 3)
    src = np.repeat(np.arange(len(floor)), len(off))
    _, idx = np.unique(np.floor(C / float(cfg["cam_vox"])).astype(np.int64), axis=0, return_index=True)
    idx = np.sort(idx)
    return C[idx], src[idx]


def logged_cams(key):
    """camera positions logged in matches (vistrace / holemark lines kept in re/maps/seeds/<key>-cams.txt): real viewers, free eyes"""
    f = os.path.join(le.MAIN, "re", "maps", "seeds", key + "-cams.txt")
    if not os.path.exists(f):
        return np.zeros((0, 3))
    rx = re.compile(r"cam=(-?[\d.]+),(-?[\d.]+),(-?[\d.]+)")
    P = [[float(x) for x in m.groups()] for m in (rx.search(ln) for ln in open(f, encoding="latin1")) if m]
    if not P:
        return np.zeros((0, 3))
    P = np.array(P)
    _, idx = np.unique(np.round(P / 0.5).astype(np.int64), axis=0, return_index=True)
    return P[np.sort(idx)]


def eyes(seed, bounds, rem, cfg):
    E = nav_eyes(seed, bounds, cfg["grid"])
    H = E[len(E) // 3:2 * len(E) // 3]                        # the +1.6 copies
    cams = [H + np.array([np.cos(a) * cfg["cam_r"], cfg["cam_up"], np.sin(a) * cfg["cam_r"]]) for a in np.linspace(0, 2 * np.pi, 8, endpoint=False)]
    E = np.concatenate([E] + cams)
    dd = np.full(len(E), np.inf)
    for bx in rem:
        dd = np.minimum(dd, np.linalg.norm(np.maximum(0, np.maximum(bx[:3] - E, E - bx[3:])), axis=1))
    return E[dd <= cfg["reach"] + 10]


def fib_sphere(n):
    i = np.arange(n) + 0.5
    phi = np.arccos(1 - 2 * i / n)
    th = np.pi * (1 + 5 ** 0.5) * i
    return np.stack([np.cos(th) * np.sin(phi), np.cos(phi), np.sin(th) * np.sin(phi)], 1)


def eye_rot(pt):
    """a fixed random rotation per eye position: the edited and the original pass cast exactly the same rays"""
    seed = int(hashlib.sha1(np.round(np.asarray(pt, float), 2).tobytes()).hexdigest()[:12], 16)
    q = np.random.default_rng(seed).normal(size=4)
    a, b, c, d = q / np.linalg.norm(q)
    return np.array([[a*a+b*b-c*c-d*d, 2*(b*c-a*d), 2*(b*d+a*c)], [2*(b*c+a*d), a*a-b*b+c*c-d*d, 2*(c*d-a*b)], [2*(b*d-a*c), 2*(c*d+a*b), a*a-b*b-c*c+d*d]])


def scene_of(world):
    from embreex import rtcore_scene as rtcs
    from embreex.mesh_construction import TriangleMesh
    scene = rtcs.EmbreeScene()
    gmeta = []
    for lv, T, own, fol in world:
        for f in (False, True):
            k = fol == f
            if k.any():
                TriangleMesh(scene, np.ascontiguousarray(T[k], np.float32))
                gmeta.append((lv, own[k], f))
    return scene, gmeta


def trace(scene, gmeta, O, Dd, on_hit):
    """rays O + t Dd through one world, foliage does not block (up to 4 hops): on_hit(ray ids, level, placements) for every surface met
    -> distance to the first opaque surface per ray (inf = none)"""
    O = O.copy()
    dist = np.zeros(len(O))
    stop = np.full(len(O), np.inf)
    alive = np.ones(len(O), bool)
    for hop in range(4):
        r = scene.run(np.ascontiguousarray(O[alive], np.float32), np.ascontiguousarray(Dd[alive], np.float32), output=1)
        g, pid, tf = r["geomID"], r["primID"], r["tfar"]
        idx = np.nonzero(alive)[0]
        hit = g >= 0
        folhit = np.zeros(len(idx), bool)
        for gi in np.unique(g[hit]):
            lv, own, fol = gmeta[gi]
            kk = hit & (g == gi)
            if fol:
                folhit |= kk
            on_hit(idx[kk], lv, own[pid[kk]])
        solid = hit & ~folhit
        stop[idx[solid]] = dist[idx[solid]] + tf[solid]
        dist[idx[folhit]] += tf[folhit] + 0.02
        O[idx[folhit]] = O[idx[folhit]] + Dd[idx[folhit]] * (tf[folhit, None] + 0.02)
        alive[:] = False
        alive[idx[folhit]] = True
        if not alive.any():
            break
    return stop


def cone(n, half_deg):
    """n unit directions inside a cone of half_deg around +z (fibonacci cap)"""
    i = np.arange(n) + 0.5
    c = 1 - (1 - np.cos(np.radians(half_deg))) * i / n
    s = np.sqrt(np.maximum(0, 1 - c * c))
    th = np.pi * (1 + 5 ** 0.5) * i
    return np.stack([np.cos(th) * s, np.sin(th) * s, c], 1)


def cast(worlds, E, e2l, voids, cfg, log, free=frozenset()):
    """worlds {"edited": [(level, T, own, fol)], "original": [...]}; e2l {level: [leaves per eye]}; voids {level: set of eye ids outside every record}
    -> {pass: ({level: {leaf: set(placements)}}, {level: {eye: set(placements)}})} for "edited", "original" and "beam".

    The same rays go through both worlds.  A ray that runs >= 0.25 m further in the edited world than in the original one passes where removed
    geometry blocked it: a gap.  6000 directions leave ~2.6 deg between rays (1.4 m at 30 m) and the camera is not always where an eye was, so
    the far side of a gap was sampled thinly (walls / backdrops behind removed objects went missing in game).  Every gap gets a beam:
    "beam_rays" rays in a "beam_deg" cone from where the ray crossed the removed geometry, through the edited world; what a beam meets counts
    as seen from the eye's leaves (gaps are pooled per beam_vox m voxel and direction bin)."""
    dirs = int(cfg["dirs"])
    sc = {t: scene_of(w) for t, w in worlds.items()}
    out = {t: ({lv: {} for lv in e2l}, {lv: {} for lv in e2l}) for t in worlds}
    fh = {lv: {} for lv in e2l}                                   # leaf -> everything a FREE eye in it sees (edited world)
    fa = np.zeros(len(E), bool)
    fa[list(free)] = True
    gaps = {}                                                     # (voxel, direction bin) -> (point, dir, eyes)
    D0 = fib_sphere(dirs)
    BINS = fib_sphere(int(cfg["beam_bins"]))
    vox = float(cfg["beam_vox"])
    CH = max(1, 4000000 // dirs)
    want = [i for i in range(len(E)) if any(e2l[lv][i] or i in voids[lv] for lv in e2l)]
    t0 = time.time()

    def collector(t, eye):
        hits, vh = out[t]

        def f(rid, lv, js):
            if lv not in e2l:
                return
            for e_, j in np.unique(np.stack([eye[rid], js], 1), axis=0):
                for nd in e2l[lv][e_]:
                    hits[lv].setdefault(nd, set()).add(int(j))
                    if t == "edited" and fa[e_]:
                        fh[lv].setdefault(nd, set()).add(int(j))
                if e_ in voids[lv]:
                    vh[lv].setdefault(int(e_), set()).add(int(j))
        return f
    for c0 in range(0, len(want), CH):
        ids = np.array(want[c0:c0 + CH], int)
        O = np.repeat(E[ids], dirs, 0)
        Dd = np.concatenate([D0 @ eye_rot(E[i]).T for i in ids])
        eye = np.repeat(ids, dirs)
        stop = {t: trace(sc[t][0], sc[t][1], O, Dd, collector(t, eye)) for t in worlds}
        if "original" in stop and cfg["beam_rays"]:
            to, te = stop["original"], stop["edited"]
            g = np.nonzero(np.isfinite(to) & (te > to + 0.25) & (to <= cfg["reach"] + 15))[0]
            if len(g):
                P = O[g] + Dd[g] * to[g, None]
                b = np.argmax(Dd[g] @ BINS.T, 1)
                key = np.concatenate([np.floor(P / vox).astype(np.int64), b[:, None]], 1)
                _, first, inv = np.unique(key, axis=0, return_index=True, return_inverse=True)
                inv = inv.ravel()
                for u in range(len(first)):
                    k = tuple(key[first[u]])
                    if k not in gaps:
                        gaps[k] = (P[first[u]], Dd[g[first[u]]], set())
                for u, e_ in set(zip(inv.tolist(), eye[g].tolist())):
                    gaps[tuple(key[first[u]])][2].add(e_)
    log("    vis rays: %d eyes x %d rays, %d gap beams, %.0f s" % (len(want), dirs, len(gaps), time.time() - t0))
    out["beam"] = ({lv: {} for lv in e2l}, {lv: {} for lv in e2l})
    out["free"] = (fh, {})
    if gaps:
        t1 = time.time()
        C = cone(int(cfg["beam_rays"]), float(cfg["beam_deg"]))
        G = list(gaps.values())
        n = len(C)
        GC = max(1, 4000000 // n)
        bh = {}                                                   # gap index -> {level: set(placements)}
        for c0 in range(0, len(G), GC):
            part = G[c0:c0 + GC]
            Os, Ds, gid = [], [], []
            for gi, (p, d, es) in enumerate(part):
                z = d / np.linalg.norm(d)
                a = np.array([1.0, 0, 0]) if abs(z[0]) < 0.9 else np.array([0, 1.0, 0])
                x = np.cross(a, z)
                x /= np.linalg.norm(x)
                y = np.cross(z, x)
                Ds.append(C @ np.stack([x, y, z]))
                Os.append(np.repeat((p - z * 0.3)[None], n, 0))
                gid.append(np.full(n, c0 + gi))
            Os, Ds, gid = np.concatenate(Os), np.concatenate(Ds), np.concatenate(gid)

            def f(rid, lv, js):
                if lv not in e2l:
                    return
                for gi, j in np.unique(np.stack([gid[rid], js], 1), axis=0):
                    bh.setdefault(int(gi), {}).setdefault(lv, set()).add(int(j))
            trace(sc["edited"][0], sc["edited"][1], Os, Ds, f)
        hits, vh = out["beam"]
        for gi, per in bh.items():
            es = G[gi][2]
            for lv, js in per.items():
                for e_ in es:
                    for nd in e2l[lv][e_]:
                        hits[lv].setdefault(nd, set()).update(js)
                    if e_ in voids[lv]:
                        vh[lv].setdefault(int(e_), set()).update(js)
        log("    vis rays: %d gap beams x %d rays, %.0f s" % (len(G), n, time.time() - t1))
    return out


def mask_of(bits, js):
    m = 0
    for j in js:
        f, c = bits[j]
        m |= ((1 << (int(c) + 1)) - 1) << int(f)
    return m


# ============================================================================================== plan
def drawn_placements(path, E, cache_dir):
    """placements of a level its own PVS draws from at least one eye (None: the level has no PVS -> all of them).  A pass-through level's
    far-view proxies (pat-jackson-library-path-wide: pat-jackson-wide-warehouse-complex-a, a hull over the whole Supermarket block) are in
    no record at any play spot, so the game never draws them there; as occluders they stopped every ray (12-09 user: the dumpster at the
    end of the new hall stayed culled)."""
    try:
        v = le.VisInfo(ndpak.Pak(path))
    except Exception:
        return None
    if not v.cnt:
        return None
    recs = [(k, v.rec(k)[1]) for k in range(v.cnt)]
    bits = geom_cached(path, cache_dir)[3]
    pv, seen = 0, set()
    for pt in E:
        for nd in leaves_at(v, pt, recs):
            if nd in seen:
                continue
            seen.add(nd)
            r = v.decode(v.p.q(nd + 0x10), v.base_of(nd))
            pv |= int.from_bytes(r[0], "little") if r else 0
    return {j for j in range(len(bits)) if pv & mask_of(bits, [j])}


def plan(key, cfg, finals, srcs, cache_dir, log=print):
    """finals / srcs: {level: pak path} for every geometry level (edited world / original world).
    -> {level: {"res": {leaf: (own, add)}, "grown": {record: box}}} for the vis levels, and a report"""
    m = next(x for x in json.load(open(le.SPEC, encoding="utf-8"))["maps"] if x["key"] == key)
    # every place geometry left (the map's removals AND the Scene Editor's deletions / moves / cuts: the builder passes them in cfg["boxes"]);
    # the eyes stand within reach of these, so a deletion far from the map's own removals got no eyes and its objects stayed culled
    rem = np.array(cfg.get("boxes") or le.opened_boxes(m["edits"]), float).reshape(-1, 6)
    seed = os.path.join(le.MAIN, "re", "maps", "seeds", key + "-nav.json")
    if not os.path.exists(seed):
        raise SystemExit("vis_rays %s: no navmesh seed %s (eyes)" % (key, seed))
    E = eyes(seed, m["bounds"], rem, cfg)
    nE = len(E)
    # floors the campaign navmesh never covered (opened lanes, the garage, behind deleted shelves) + the camera volume around every floor +
    # cameras logged in matches.  Free eyes (off the navmesh, logged cameras) open EVERYTHING they see; navmesh eyes only what the edit changed.
    Fn = nav_eyes(seed, m["bounds"], cfg["grid"])
    Fn = Fn[:len(Fn) // 3] - np.array([0, 0.9, 0])
    cells, cfree = floor_cells([geom_cached(f, cache_dir)[0:3:2] for f in finals.values()], Fn, m["bounds"], rem, cfg)
    Cn, _ = cam_volume(cells[~cfree], cfg)
    Cf, _ = cam_volume(cells[cfree], cfg)
    Lc = logged_cams(key)
    def near(X):
        if not len(X):
            return X
        dd = np.full(len(X), np.inf)
        for bx in rem:
            dd = np.minimum(dd, np.linalg.norm(np.maximum(0, np.maximum(bx[:3] - X, X - bx[3:])), axis=1))
        return X[dd <= cfg["reach"] + 10]
    Cn, Cf, Lc = near(Cn), near(Cf), near(Lc)
    E = np.concatenate([E, Cn, Cf, Lc]) if len(Cn) + len(Cf) + len(Lc) else E
    free = set(range(nE + len(Cn), len(E)))
    log("  vis rays %s: %d eyes within %.0f m of %d removals (navmesh %d, camera volume %d, free floors %d cells -> %d, logged cameras %d)" % (
        key, len(E), cfg["reach"], len(rem), nE, len(Cn), int(cfree.sum()), len(Cf), len(Lc)))
    vis, e2l, voids = {}, {}, {}
    for lv in cfg["levels"]:
        v = le.VisInfo(ndpak.Pak(srcs[lv]))
        recs = [(k, v.rec(k)[1]) for k in range(v.cnt)]
        grown = {}
        L = v.leaves()
        opened = set()
        for k, nd, off, clo, chi, base in L:
            clo, chi = np.array(clo), np.array(chi)
            if any(np.linalg.norm(np.maximum(0, np.maximum(bx[:3] - chi, clo - bx[3:]))) <= cfg["reach"] for bx in rem):
                opened.add(nd)
        el, vo = [], set()
        for i, pt in enumerate(E):
            nds = leaves_at(v, pt, recs, grown)
            if not nds:
                vo.add(i)
            for nd in nds:
                opened.add(nd)                          # an eye in a grown record's edge leaf opens that leaf too
            el.append(nds)
        vis[lv] = dict(v=v, L=L, opened=opened, grown=grown)
        e2l[lv], voids[lv] = el, vo
        vis[lv]["recs"] = recs
        log("    %-34s %d leaves, %d opened, %d eyes outside every record" % (lv, len(L), len(opened), len(vo)))
    drawn = {}                                  # pass-through levels: only what their own PVS draws from some eye occludes
    for lv, pth in srcs.items():
        if lv in vis:
            continue
        d = drawn_placements(pth, E, cache_dir)
        if d is not None:
            drawn[lv] = d
            n = len(geom_cached(pth, cache_dir)[3])
            log("    %-34s pass-through: %d of %d placements drawn from some eye occlude, the rest never" % (lv, len(d), n))
    worlds = {}
    for tag, paths in (("edited", finals), ("original", srcs)):
        worlds[tag] = []
        for lv, pth in paths.items():
            T, own, fol, bits = geom_cached(pth, cache_dir)
            if lv in drawn:
                k = np.isin(own, sorted(drawn[lv]))
                T, own, fol = T[k], own[k], fol[k]
            worlds[tag].append((lv, T, own, fol))
    passes = cast(worlds, E, e2l, voids, cfg, log, free)
    del worlds
    for lv in vis:                                              # beams: behind a gap, never in front in the original world
        for nd, js in passes["beam"][0][lv].items():
            passes["edited"][0][lv].setdefault(nd, set()).update(js)
            passes["beam"][0][lv][nd] = set(js)
        for e_, js in passes["beam"][1][lv].items():
            passes["edited"][1][lv].setdefault(e_, set()).update(js)
    vadd = {lv: {} for lv in vis}                           # leaf -> placements newly seen by void viewers that a grown record now holds
    for lv, V in vis.items():
        if lv not in cfg.get("grow_levels", []):
            continue
        vE, vO = passes["edited"][1][lv], passes["original"][1][lv]
        need = sorted(i for i in vE if vE[i] - vO.get(i, set()))
        if not need:
            continue
        gr, left = cover_records(V["v"], E[need], lv in cfg.get("same_prio_levels", []))
        V["grown"] = gr
        moved = 0
        for i in range(len(E)):
            if not any(all(b[a] - 1 <= E[i][a] <= b[a + 3] + 1 for a in range(3)) for b in gr.values()):
                continue
            nds = leaves_at(V["v"], E[i], V["recs"], gr)
            if i in vE and nds:
                for nd in nds:
                    V["opened"].add(nd)
                    vadd[lv].setdefault(nd, set()).update(vE[i] - vO.get(i, set()))
                    moved += 1
        log("    %-34s %d records grown to cover %d outside viewers that see new objects (%d left uncovered)" % (lv, len(gr), len(need), left))
    out, rep = {}, {}
    for lv, V in vis.items():
        v = V["v"]
        _, _, _, bits = geom_cached(finals[lv], cache_dir)
        _, _, _, bits0 = geom_cached(srcs[lv], cache_dir)
        if not np.array_equal(bits, bits0):
            raise SystemExit("vis_rays %s: the edited pak's placement bit ranges differ from the source (placements added / removed?)" % lv)
        hE, hO, hB, hF = passes["edited"][0][lv], passes["original"][0][lv], passes["beam"][0][lv], passes["free"][0][lv]
        res = {}
        eyed = set(nd for x in e2l[lv] for nd in x) | set(vadd[lv])
        box = {}
        for k, nd, off, clo, chi, base in V["L"]:
            box[nd] = (np.array(clo), np.array(chi))
            if nd not in V["opened"]:
                continue
            r = v.decode(off, base)
            own = int.from_bytes(r[0], "little") if r else 0
            add = mask_of(bits, (hE.get(nd, set()) - hO.get(nd, set())) | hB.get(nd, set()) | hF.get(nd, set()) | vadd[lv].get(nd, set())) & ~own
            res[nd] = (own, add)
        src_eyed = [nd for nd in res if nd in eyed and res[nd][1]]
        ni = 0
        if src_eyed:
            LO = np.array([box[nd][0] for nd in src_eyed])
            HI = np.array([box[nd][1] for nd in src_eyed])
            for nd in list(res):
                if nd in eyed:
                    continue
                lo, hi = box[nd]
                gap = np.linalg.norm(np.maximum(0, np.maximum(LO - hi, lo - HI)), axis=1)
                inh = 0
                for j in np.nonzero(gap <= cfg["inherit"])[0]:
                    inh |= res[src_eyed[j]][1]
                own, add = res[nd]
                inh &= ~own & ~add
                if inh:
                    res[nd] = (own, add | inh)
                    ni += 1
        vE, vO = passes["edited"][1][lv], passes["original"][1][lv]
        miss = [len(vE[i] - vO.get(i, set())) for i in vE if not leaves_at(v, E[i], V["recs"], V["grown"])]
        rep[lv] = {"opened": len(res), "gaining": sum(1 for o, a in res.values() if a), "bits_added": sum(bin(a).count("1") for o, a in res.values()),
                   "inherited": ni, "grown_records": len(V["grown"]), "outside_eyes": len(voids[lv]), "outside_eyes_missing": sum(1 for x in miss if x)}
        log("    %-34s %d leaves gain bits (+%d bits, %d inherited), outside viewers still missing new objects: %d" % (
            lv, rep[lv]["gaining"], rep[lv]["bits_added"], ni, rep[lv]["outside_eyes_missing"]))
        out[lv] = {"res": res, "grown": V["grown"]}
    return out, rep


# ============================================================================================== write
def page_table(d):
    n, pt = struct.unpack_from("<II", d, 16)
    return pt, [list(struct.unpack_from("<III", d, pt + 12 * i)) for i in range(n)]


def fit_encode(v, mask, slot, max_extra=None):
    """a Huffman stream of a SUPERSET of mask that fits `slot` bytes (bytes upgraded to coded supersets, best code bits saved per added bit
    first): -> (stream, final mask) or None.  max_extra: give up (None) once more bits than that were added (write_level's widen_max: it
    rejects such a result anyway).

    Same greedy as the old per-step search (old: v.encode + a len(data) x codes scan per step, up to 4 x len(data) steps: 10+ min per
    Supermarket level).  A byte's score only depends on its value (its code length is always L(value)), so the best upgrade of every byte
    value is a 256-entry table; the first byte with the highest score wins like before (numpy argmax = first max).  The stream length is the
    sum of the code lengths encode() uses (uncoded bytes -> their fewest-bits superset, trailing zero bytes dropped, + eof), checked against
    encode() on the first and the final step."""
    c = v.codetable()
    data = bytearray(mask.to_bytes(max((mask.bit_length() + 7) // 8, 1), "little"))
    while len(data) < v.nbytes:
        data.append(0)
    coded = [y for y in c if isinstance(y, int)]
    tabs = getattr(v, "_fit_tabs", None)
    if tabs is None:
        INF = 1 << 30

        def L(x):
            return len(c[x]) if x in c else min((len(c[y]) for y in coded if y & x == x), default=INF)

        def E(x):                                   # the code length encode() writes for byte x
            if x in c:
                return len(c[x])
            cand = [y for y in coded if y & x == x]
            return len(c[min(cand, key=lambda y: (bin(y).count("1"), y))]) if cand else INF
        Lt = [L(x) for x in range(256)]
        Et = np.array([E(x) for x in range(256)], np.int64)
        score = np.full(256, -1.0)
        up = np.zeros(256, np.int64)
        for x in range(256):
            best = None
            for y in coded:
                if y & x == x and y != x and len(c[y]) < Lt[x]:
                    sc = (Lt[x] - len(c[y])) / bin(y & ~x).count("1")
                    if best is None or sc > best[0]:
                        best = (sc, y)
            if best is not None:
                score[x], up[x] = best
        tabs = v._fit_tabs = (Et, score, up)
    Et, score, up = tabs
    eof = len(c["eof"])
    arr = np.frombuffer(bytes(data), np.uint8).copy()

    def nbytes_of(a):
        nz = np.flatnonzero(a)
        bits = (int(Et[a[:nz[-1] + 1]].sum()) if len(nz) else 0) + eof
        return (bits + 7) // 8
    first = True
    extra = 0
    for _ in range(4 * len(data)):
        n = nbytes_of(arr)
        if first:
            enc = v.encode(bytes(arr))             # (raises like before on a byte with no coded superset)
            assert len(enc) == n, "fit_encode: length model %d != encode %d" % (n, len(enc))
            first = False
        if n <= slot:
            enc = v.encode(bytes(arr))
            assert len(enc) == n, "fit_encode: length model %d != encode %d" % (n, len(enc))
            return enc, int.from_bytes(arr.tobytes(), "little")
        sc = score[arr]
        i = int(np.argmax(sc))
        if sc[i] < 0:
            return None
        x, y = int(arr[i]), int(up[arr[i]])
        extra += bin(y & ~x).count("1")
        if max_extra is not None and extra > max_extra:
            return None
        arr[i] = y
    return None


def write_level(src_path, shipped_path, out_path, res, grown, widen_max=16, log=print, force_append=frozenset()):
    """the plan of one level into a copy of its shipped pak -> stats dict (raises on any verify failure)"""
    src = open(src_path, "rb").read()
    d = bytearray(open(shipped_path, "rb").read())
    pts, pa = page_table(src)
    ptd, pb = page_table(d)
    if pa != pb or pts != ptd:
        raise SystemExit("vis_rays: %s: page table differs from the source pak" % os.path.basename(shipped_path))
    vs = le.VisInfo(ndpak.Pak(src_path))
    L = vs.leaves()
    # the shipped VIS state must be the source's (no other vis writer ran): check, restore stray differences
    rng = []
    for k, nd, off, clo, chi, base in L:
        rng += [(nd + 0x10, 8), (vs.vfix[nd + 0x10][1], 8)]
        r = vs.decode(off, base)
        if r:
            rng.append((base + off, (r[1] + 7) // 8))
    for kk in range(vs.cnt):
        e, prio, bx = vs.rec(kk)
        rng.append((e + 0x18, 24))
        pp, npl = vs.ptr(e + 8), vs.p.u32(e)
        if pp:
            rng.append((pp, 16 * npl))
    restored = 0
    for o, n in rng:
        if d[o:o + n] != src[o:o + n]:
            d[o:o + n] = src[o:o + n]
            restored += 1
    if restored:
        log("    vis rays: %s: %d VIS ranges differed from the source (an old vis edit): restored" % (os.path.basename(shipped_path), restored))
    for kk, gb in grown.items():
        e, prio, bx = vs.rec(kk)
        pp, npl = vs.ptr(e + 8), vs.p.u32(e)
        if not (pp and npl == 6):
            raise SystemExit("vis_rays: record %d has %d planes: no box hull" % (kk, npl))
        ab = tuple(min(bx[i], gb[i]) for i in range(3)) + tuple(max(bx[i + 3], gb[i + 3]) for i in range(3))
        struct.pack_into("<6f", d, e + 0x18, *ab)
        pl = [(-1, 0, 0, gb[0]), (1, 0, 0, -gb[3]), (0, -1, 0, gb[1]), (0, 1, 0, -gb[4]), (0, 0, -1, gb[2]), (0, 0, 1, -gb[5])]
        d[pp:pp + 96] = b"".join(struct.pack("<4f", *x) for x in pl)
    starts = {s: i for i, (s, z, f) in enumerate(pa)}
    info = {nd: (off, base) for k, nd, off, clo, chi, base in L}
    sp = sorted({base for k, nd, off, clo, chi, base in L if base is not None}, key=lambda b: pa[starts[b]][1])
    gpage = starts[sp[0]]
    gsize = pa[gpage][1]
    app = bytearray()
    shared = {}                                       # identical new streams share one appended copy
    st = {"in_place": 0, "widened": 0, "appended": 0, "extra_bits": 0, "grown_records": len(grown)}
    expect = {}
    for nd, (own, add) in res.items():
        new = own | add
        expect[nd] = new
        if new == own:
            continue
        off, base = info[nd]
        r = vs.decode(off, base)
        sl = (r[1] + 7) // 8
        enc = vs.encode(new.to_bytes(max((new.bit_length() + 7) // 8, 1), "little"))
        if nd in force_append:
            sl = -1                                   # a leaf the verify caught in place: its own appended stream
        if len(enc) <= sl:
            d[base + off:base + off + len(enc)] = enc
            st["in_place"] += 1
            continue
        ft = fit_encode(vs, new, sl, widen_max) if widen_max > 0 and sl >= 0 else None
        if ft is not None and bin(ft[1] & ~new).count("1") <= widen_max:
            d[base + off:base + off + len(ft[0])] = ft[0]
            st["extra_bits"] += bin(ft[1] & ~new).count("1")
            expect[nd] = ft[1]
            st["widened"] += 1
            continue
        rel = shared.get(enc)
        if rel is None:
            rel = shared[enc] = gsize + len(app)
            app += enc
        else:
            st["shared"] = st.get("shared", 0) + 1
        struct.pack_into("<Q", d, nd + 0x10, rel)
        struct.pack_into("<H", d, vs.vfix[nd + 0x10][1] + 2, gpage)
        st["appended"] += 1
    while len(app) % 16:
        app.append(0)
    if gsize + len(app) > PAGE_MAX:
        if widen_max < 256:                           # widen more leaves in place (a few more visible cells each) instead of appending
            log("    vis rays: %s: stream page %d would grow to %#x > %#x: widening up to %d bits in place" % (
                os.path.basename(out_path), gpage, gsize + len(app), PAGE_MAX, max(widen_max, 8) * 2))
            return write_level(src_path, shipped_path, out_path, res, grown, max(widen_max, 8) * 2, log, force_append)
        raise SystemExit("vis_rays: stream page %d would grow to %#x > %#x" % (gpage, gsize + len(app), PAGE_MAX))
    if app:
        gst = pa[gpage][0]
        d[gst + gsize:gst + gsize] = app
        struct.pack_into("<I", d, gst + 12, gsize + len(app))
        for i, (s, z, f) in enumerate(pa):
            if i == gpage:
                struct.pack_into("<III", d, ptd + 12 * i, s, z + len(app), f)
            elif s > gst:
                struct.pack_into("<III", d, ptd + 12 * i, s + len(app), z, f)
    st["page"], st["page_grew"] = gpage, len(app)
    tmp = out_path + ".%d.tmp" % os.getpid()
    open(tmp, "wb").write(d)
    # verify
    p2 = ndpak.Pak(tmp)
    v2 = le.VisInfo(p2)
    L2 = v2.leaves()
    bad, bad_nd = 0, set()
    for (k, nd, off, clo, chi, base), (k2, nd2, off2, clo2, chi2, base2) in zip(L, L2):
        r1, r2 = vs.decode(off, base), v2.decode(off2, base2)
        want = expect.get(nd, int.from_bytes(r1[0], "little") if r1 else None)
        got = int.from_bytes(r2[0], "little") if r2 else None
        # a byte value the level's Huffman table has no code for is widened to a coded superset (level_edit.encode): more visible, never less
        wrong = want != got and (want is None or got is None or (got & want) != want or bin(got & ~want).count("1") > 8 * 4)
        bad += wrong
        if wrong:
            bad_nd.add(nd)
    ok = len(L) == len(L2) and not bad and len(p2.items) == len(vs.p.items) and len(p2.submeshes) == len(vs.p.submeshes)
    raw = max(s + z for s, z, f in pa)
    ok &= len(d) == len(open(shipped_path, "rb").read()) + len(app) and d[raw + len(app):] == open(shipped_path, "rb").read()[raw:]     # VRAM trailer intact
    if not ok:
        os.remove(tmp)
        if bad_nd and not (bad_nd <= set(force_append)) and len(L) == len(L2):
            log("    vis rays: %s: %d leaves wrong after the in-place write: they get their own appended streams" % (os.path.basename(out_path), bad))
            return write_level(src_path, shipped_path, out_path, res, grown, widen_max, log, frozenset(force_append) | bad_nd)
        raise SystemExit("vis_rays: verify failed on %s (%d leaves wrong)" % (os.path.basename(out_path), bad))
    os.replace(tmp, out_path)
    return st


# ============================================================================================== build stage
def config(m):
    cfg = dict(DEFAULTS)
    cfg.update(m.get("ray_vis") or {})
    return cfg


def _lmfixed(dst, stock):
    """dst = stock + the lightmap fix injection of an earlier run (its <pak>.lmfix.json record): keep it, lightmap_fix sees it up to date"""
    try:
        r = json.load(open(dst + ".lmfix.json", encoding="utf-8"))
    except (OSError, ValueError):
        return False
    full = lambda f: __import__("hashlib").sha1(open(f, "rb").read()).hexdigest()
    return r.get("before") == full(stock) and r.get("after") == full(dst)


def passthrough(written, e, work_dir, out_dir, game=None, log=print):
    """build stage (level_edit.build_edits, before the ghost sweep / shadow caps / lightmap fix): every ray_vis level that no edit wrote gets a
    stock copy in <out_dir>/rayvis-pass, so the later stages treat it like before (the auto vis wrote every vis level: lightmap_fix repairs
    their texels next to removed geometry of the other levels) and apply_to writes its ray PVS"""
    key = e["key"]
    m = next(x for x in json.load(open(le.SPEC, encoding="utf-8"))["maps"] if x["key"] == key)
    cfg = config(m)
    have = {os.path.basename(f)[:-4] for f in written if f.endswith(".pak")}
    pdir = os.path.join(out_dir, "rayvis-pass")
    out = list(written)
    for lv in cfg.get("levels", []):
        if lv in have:
            continue
        s = le.fetch(lv, os.path.join(work_dir, "src"), game, ("",))
        os.makedirs(pdir, exist_ok=True)
        dst = os.path.join(pdir, lv + ".pak")
        if not (os.path.exists(dst) and (file_digest(dst) == file_digest(s[""]) or _lmfixed(dst, s[""]))):
            import shutil
            tmp = dst + ".%d.tmp" % os.getpid()
            shutil.copyfile(s[""], tmp)
            os.replace(tmp, dst)
        out.append(dst)
        log("  vis rays %s: %s passes through (stock copy) for the later stages" % (key, lv))
    return out


def apply_to(written, e, work_dir, out_dir, game=None, log=print):
    """build stage (level_edit.build_edits, after lightmap_fix): e = {"action": "ray_vis", "key": map}.  Every written render pak of a vis level
    is copied to <out_dir>/rayvis/ with the ray PVS written; that path replaces it in `written`.  Cached by the digests of all inputs."""
    key = e["key"]
    m = next(x for x in json.load(open(le.SPEC, encoding="utf-8"))["maps"] if x["key"] == key)
    cfg = config(m)
    if e.get("boxes"):
        cfg["boxes"] = e["boxes"]                    # (part of the cache signature below)
    by_name = {os.path.basename(f)[:-4]: f for f in written if f.endswith(".pak") and not f.endswith("-phys.pak")}
    levels = [lv for lv in m["levels"] if lv != m.get("pak") and not SKIP.search(lv)]
    cfg["levels"] = [lv for lv in cfg.get("levels", levels) if lv in by_name]
    if not cfg["levels"]:
        log("  vis rays %s: no edited vis level written: nothing to do" % key)
        return written
    srcs, finals = {}, {}
    for lv in levels:
        try:
            s = le.fetch(lv, os.path.join(work_dir, "src"), game, ("",))
        except SystemExit:
            continue
        if "" not in s:
            continue
        p = ndpak.Pak(s[""])
        if not placements(p):
            continue
        srcs[lv] = s[""]
        finals[lv] = by_name.get(lv, s[""])
    cfg["levels"] = [lv for lv in cfg["levels"] if lv in srcs]
    rdir = os.path.join(out_dir, "rayvis")
    os.makedirs(rdir, exist_ok=True)
    import codesig
    code = codesig.code_sig(os.path.abspath(__file__), 12)          # code, not text (comments / docstrings do not re-run the rays)
    camf = os.path.join(le.MAIN, "re", "maps", "seeds", key + "-cams.txt")
    sig = hashlib.sha1(json.dumps({"cfg": cfg, "code": code, "v": VERSION, "pv": PLAN_VERSION, "cams": file_digest(camf) if os.path.exists(camf) else None, "rem": [x.get("box") for x in m["edits"] if x.get("action") == "remove"],
                                   "in": {lv: file_digest(p) for lv, p in sorted(finals.items())},
                                   "src": {lv: file_digest(p) for lv, p in sorted(srcs.items())}}, sort_keys=True).encode()).hexdigest()[:16]
    stamp = os.path.join(rdir, key + ".stamp")
    outs = {lv: os.path.join(rdir, lv + ".pak") for lv in cfg["levels"]}
    try:
        stv = json.load(open(stamp))
    except (OSError, ValueError):
        stv = {}
    if stv.get("sig") == sig and all(os.path.exists(p) for p in outs.values()):
        log("  vis rays %s: up to date (%s)" % (key, sig))
    else:
        pl, rep = plan(key, cfg, finals, srcs, os.path.join(work_dir, "rayvis-geo"), log)
        for lv in cfg["levels"]:
            st = write_level(srcs[lv], finals[lv], outs[lv], pl[lv]["res"], pl[lv]["grown"], int(cfg["widen_max"]), log)
            rep[lv].update(st)
            log("    %-34s streams: %d in place, %d widened (+%d bits), %d appended (page %d +%d bytes), %d records grown" % (
                lv, st["in_place"], st["widened"], st["extra_bits"], st["appended"], st["page"], st["page_grew"], st["grown_records"]))
        json.dump({"sig": sig, "report": rep}, open(stamp, "w"), indent=1)
    return [outs.get(os.path.basename(f)[:-4], f) if f in by_name.values() else f for f in written]


# ============================================================================================== offline measure
def measure_main(argv):
    """python vis_rays.py measure <key>: plan on the cached shipped paks, then the visible bits at the navmesh spots, original vs ray plan"""
    key = argv[0]
    m = next(x for x in json.load(open(le.SPEC, encoding="utf-8"))["maps"] if x["key"] == key)
    cfg = config(m)
    if "--spec-only" not in argv:                    # like the build: the map's removals + the Scene Editor's deletions / moves / cuts
        import geoedit
        cfg["boxes"] = le.opened_boxes(m["edits"] + geoedit.edits_for(key))
    levels = [lv for lv in m["levels"] if lv != m.get("pak") and not SKIP.search(lv)]
    srcs, finals = {}, {}
    for lv in levels:
        s = os.path.join(le.CACHE, "src", lv + ".pak")
        if not os.path.exists(s) or not placements(ndpak.Pak(s)):
            continue
        srcs[lv] = s
        for sub in ("swept", "morph", ""):
            f = os.path.join(le.CACHE, "out", key, sub, lv + ".pak")
            if os.path.exists(f):
                finals[lv] = f
                break
        else:
            finals[lv] = s
    cfg["levels"] = [lv for lv in cfg.get("levels", levels) if lv in srcs]
    pl, rep = plan(key, cfg, finals, srcs, os.path.join(le.CACHE, "rayvis-geo"))
    seed = os.path.join(le.MAIN, "re", "maps", "seeds", key + "-nav.json")
    s = json.load(open(seed))
    pts = np.array([np.mean(np.array(poly, float), 0) + [0, 1.6, 0] for polys in s.values() for poly in polys])
    _, idx = np.unique(np.round(pts / 2.0).astype(int), axis=0, return_index=True)
    pts = pts[np.sort(idx)]
    tot = [0, 0]
    for lv in cfg["levels"]:
        v = le.VisInfo(ndpak.Pak(srcs[lv]))
        recs = [(k, v.rec(k)[1]) for k in range(v.cnt)]
        res, gr = pl[lv]["res"], pl[lv]["grown"]
        A, B, lost = [], [], 0
        for pt in pts:
            a = leaves_at(v, pt, recs)
            if not a:
                continue
            o = n = 0
            for nd in a:
                r = v.decode(v.p.q(nd + 0x10), v.base_of(nd))
                o |= int.from_bytes(r[0], "little") if r else 0
            for nd in leaves_at(v, pt, recs, gr):
                r = v.decode(v.p.q(nd + 0x10), v.base_of(nd))
                n |= (int.from_bytes(r[0], "little") if r else 0) | (res[nd][1] if nd in res else 0)
            lost += bool(o & ~n)
            A.append(bin(o).count("1"))
            B.append(bin(n).count("1"))
        A, B = np.array(A), np.array(B)
        tot[0] += A.sum()
        tot[1] += B.sum()
        print("  %-34s spots %4d visible bits %7.1f -> %7.1f (x%.3f), spots that lose a bit: %d" % (lv, len(A), A.mean(), B.mean(), B.mean() / max(A.mean(), 1e-9), lost))
    print("all: x%.3f" % (tot[1] / max(tot[0], 1)))
    if "--write" in argv:
        od = argv[argv.index("--write") + 1]
        os.makedirs(od, exist_ok=True)
        for lv in cfg["levels"]:
            st = write_level(srcs[lv], finals[lv], os.path.join(od, lv + ".pak"), pl[lv]["res"], pl[lv]["grown"], int(cfg["widen_max"]))
            print("  %-34s written: %s" % (lv, st))


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "measure":
        measure_main(sys.argv[2:])
    else:
        print(__doc__)
