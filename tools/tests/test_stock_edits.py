"""Offline checks for the tilted Scene Editor moves (geoedit.transform_parts "rot", level_edit transform with rot) and the stock map
pak68.txt actor lines (stock_edits.block_of).  No game files.   python tools/tests/test_stock_edits.py"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "maps"))
import geoedit  # noqa: E402
import level_edit as le  # noqa: E402
import stock_edits  # noqa: E402


def rot_x(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return np.array([[1, 0, 0], [0, c, s], [0, -s, c]], float)       # row vectors


# 1. a fence laid flat (90 deg about X) + moved: transform_parts returns rot, and the build puts every point where the editor's matrix does
R = rot_x(90.0) @ le._rot_y(30.0).T
T = np.array([1.5, -0.2, 3.0])
M4 = np.eye(4)
M4[:3, :3], M4[3, :3] = R, T
g = {"kind": "transform", "name": "fence", "level": "lv", "record": "0x10", "box": [0, 0, 0, 3, 2, 0.1], "matrix": M4.reshape(-1).tolist(),
     "collision": "follow", "collision_triangles": 38}
ang, pv, d, rot = geoedit.transform_parts(g)
assert rot is not None and ang == 0.0
pts = np.array([[0, 0, 0], [3, 2, 0.1], [1, 1, 0]], float)
want = pts @ R + T
got = le.transform_point(pts, "transform", pv, d, 0.0, rot)
assert np.allclose(got, want, atol=1e-4), (got, want)
W = np.eye(4)
W[3, :3] = [10, 0, 5]                                                  # a placement's own world matrix
W2 = le.edit_matrix(W, "transform", pv, d, 0.0, rot=rot)
p = np.r_[1.0, 2.0, 3.0, 1.0]
assert np.allclose((p @ W2)[:3], (p @ W)[:3] @ R + T, atol=1e-4)
e = geoedit.to_level_edit(g)
assert e["rot"] == rot and e["collision"] is not False

# 2. a yaw-only move stays the old form (no rot key), a scaled one is refused
M4 = np.eye(4)
M4[:3, :3], M4[3, :3] = le._rot_y(45.0).T, [0, 0, -2]
ang, pv, d, rot = geoedit.transform_parts(dict(g, matrix=M4.reshape(-1).tolist()))
assert rot is None and abs(ang - 45.0) < 1e-3, ang
assert "rot" not in geoedit.to_level_edit(dict(g, matrix=M4.reshape(-1).tolist()))
M4 = np.eye(4) * 1.5
M4[3, 3] = 1
try:
    geoedit.transform_parts(dict(g, matrix=M4.reshape(-1).tolist()))
    raise AssertionError("a scaled move must be refused")
except SystemExit as ex:
    assert "scaled" in str(ex)

# 3. a move that carried no collision in the editor (ivy on a fence) carries none in the build
e = geoedit.to_level_edit(dict(g, collision_triangles=0, matrix=np.eye(4).reshape(-1).tolist()))
assert e["collision"] is False

# 4. pak68.txt block lookup
lines = ["level-name a", "level-id a", "package a-ingame", "actor x", "", "level-name b", "package b-ingame"]
assert stock_edits.block_of(lines, "a-ingame") == (0, 5)
assert stock_edits.block_of(lines, "b-ingame") == (5, 7)
assert stock_edits.block_of(lines, "c-ingame") is None

# 5. every committed stock level pak passes the spawn-flag check (the Houses truck without it never spawned)
import shutil  # noqa: E402
import tempfile  # noqa: E402
import editor_stock  # noqa: E402
with tempfile.TemporaryDirectory() as td:
    os.makedirs(os.path.join(td, "pak68"))
    for key in editor_stock.STOCK:
        src = editor_stock.level_pak(key)
        if not os.path.exists(src):          # level paks are not in every checkout
            continue
        shutil.copyfile(src, os.path.join(td, "pak68", os.path.basename(src)))
        stock_edits.check_spawn_flags(td, key)
print("test_stock_edits: ok")
