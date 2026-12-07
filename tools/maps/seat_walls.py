"""Seat the generated invisible wall pieces (sp_bounds cuts / openings, "auto": true) on the collision ground under them.

Why: sp_bounds lays a cut's panels on a straight line from the first to the last navmesh sample of a run, so where the
ground dips or steps along the line the panels float. Capitol Hill Shops' south cut hung 0.6-1.25 m over the street:
a standing body was stopped, a low one (prone, knocked down, a melee hit reaction) went under it and out of the map.

  python seat_walls.py <key> [<key> ...] [--write]

For every auto piece of an invisible art (collision_walls.ACTORS):
  ground = the collision floors under a grid over its footprint, from DOWN m below its bottom up to RISE m above it
  bottom -> the lowest of them minus SINK, when that is more than SLACK below the bottom now
  where the highest of them + COVER is above the top, pieces are stacked on it (same art and yaw, "seat": "stack")
Stacked pieces from an earlier run are dropped first, so a re-run gives the same result. sp_bounds --write calls this.
"""
import json
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

DOWN = 2.5      # look this far under a piece's bottom for the ground it should stand on
RISE = 1.2      # ground up to this far over its bottom still counts (a slope / step along the piece)
SINK = 0.1      # the bottom goes this far into the ground
SLACK = 0.15    # a gap up to this is left alone
COVER = 2.7     # the wall must reach this far over the highest ground under it
OVERLAP = 0.1   # stacked pieces overlap the one below
MAX_STACK = 2


def _arts():
    import collision_walls as CW
    return {a: (lo, hi) for a, lo, hi in CW.ACTORS.values()}


def _footprint(p, lo, hi):
    """world (x, z) points of a grid over the piece's footprint (5 along its long side, 2 across)"""
    import reach_check as RC
    yaw = RC._quat_yaw(p["quat"])
    c, s = math.cos(yaw), math.sin(yaw)
    long_x = (hi[0] - lo[0]) >= (hi[2] - lo[2])
    a0, a1 = (lo[0], hi[0]) if long_x else (lo[2], hi[2])
    b0, b1 = (lo[2], hi[2]) if long_x else (lo[0], hi[0])
    pts = []
    for i in range(5):
        a = a0 + 0.1 + (a1 - a0 - 0.2) * i / 4
        for b in (b0, b1):
            fx, fz = (a, b) if long_x else (b, a)
            pts.append((p["pos"][0] + fx * c + fz * s, p["pos"][2] - fx * s + fz * c))
    return pts


def seat(key, verbose=True):
    """-> (new props list, report rows); reads the map's collision (level -phys paks, no props)"""
    import numpy as np
    import reach_check as RC
    import medkits as MK
    arts = _arts()
    m = RC.spec(key)
    b = m["bounds"]
    box = [b[0] - 12, b[1] + 12, b[2] - 12, b[3] + 12]
    T, _ = RC.level_tris(key, box)
    w = RC.World(T, box)
    out, rows = [], []
    for p in m.get("props", []):
        if p.get("seat") == "stack":
            continue                                   # rebuilt below from its base piece
        out.append(p)
        if not p.get("auto") or p["art"] not in arts:
            continue
        lo, hi = arts[p["art"]]
        bot = p["pos"][1] + lo[1]
        tall = hi[1] - lo[1]
        gs = []
        for x, z in _footprint(p, lo, hi):
            gs += [h for h in MK.heights(w, x, z) if bot - DOWN <= h <= bot + RISE]
        if not gs:
            continue
        g_lo, g_hi = min(gs), max(gs)
        new_bot = bot
        if bot - g_lo > SLACK:
            new_bot = g_lo - SINK
            p["pos"] = [p["pos"][0], round(p["pos"][1] + (new_bot - bot), 3), p["pos"][2]]
        top = new_bot + tall
        stacks = 0
        while top < g_hi + COVER and stacks < MAX_STACK:
            q = dict(p)
            q["pos"] = [p["pos"][0], round(p["pos"][1] + (tall - OVERLAP) * (stacks + 1), 3), p["pos"][2]]
            q["seat"] = "stack"
            q.pop("fp", None)
            out.append(q)
            stacks += 1
            top += tall - OVERLAP
        if new_bot != bot or stacks:
            rows.append((p["art"], [round(v, 1) for v in p["pos"]], round(bot, 2), round(new_bot, 2), round(g_lo, 2), round(g_hi, 2), stacks))
    if verbose:
        print(f"{key}: {len(rows)} wall pieces re-seated / stacked (+{len(out) - len([p for p in m.get('props', []) if p.get('seat') != 'stack'])} stacked)")
        for r in rows:
            print(f"   {r[0][:28]:28} {r[1]}  bottom {r[2]} -> {r[3]}  ground {r[4]}..{r[5]}  +{r[6]} stacked")
    return out, rows


def run(key, write=False):
    import sp_maps
    props, rows = seat(key)
    if write:
        sp_maps.save_spec_props(key, props)
    return rows


if __name__ == "__main__":
    for k in [a for a in sys.argv[1:] if not a.startswith("--")]:
        run(k, "--write" in sys.argv)
