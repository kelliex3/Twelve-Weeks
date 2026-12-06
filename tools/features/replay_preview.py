"""Offline preview of the match replay HUD (replay_widgets) over an in-match screenshot, in three viewer states.

  python replay_preview.py <extracted widgets dir> <out dir> [bg.png]
Applies add_replay_ui to a temp copy of hud-root, sets texts / timeline / marks the way t2r-ext (replay.c) would, renders only t2rReplay.
The gui2 palette names the stock video player uses are not in widget_preview's table; the values below are stand-ins (the game resolves
the real ones), and .svg icon paths are drawn from the same texture's .png in the textures pak."""
import copy
import json
import os
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "models"))

import replay_widgets as R
import widget_preview

widget_preview.PALETTE.update({"t2-normal": 0xFF9A9A9A, "t2-tooltip": 0xFFCFCFCF, "t2-yellow": 0xFFE1B23C})
widget_preview.MOD_ICONS.setdefault("killfeed-skull", lambda: __import__("make_icons").skull_icon())
for _n in ("rpl-play", "rpl-back5", "rpl-fwd5", "rpl-cursor", "rpl-exit"):
    widget_preview.MOD_ICONS.setdefault(_n, (lambda n: lambda: __import__("replay_icons").ICONS[n]())(_n))

NAMES = ("Ghost", "Marrow", "Kestrel", "Juno", "Ash", "Tallow", "Wren", "Pike")     # placeholder names (no real players)
DUR = 760
# (t, kind, actor, victim): kind 1 down, 2 execution, 3 other death (the hub's marks)
MARKS = [(48, 1, 2, 5), (52, 2, 2, 5), (95, 1, 6, 0), (101, 2, 7, 0), (160, 1, 2, 4), (166, 2, 3, 4), (230, 3, 255, 1), (288, 1, 5, 2),
         (293, 2, 5, 2), (350, 1, 2, 6), (356, 2, 2, 6), (402, 1, 4, 3), (405, 2, 4, 3), (470, 1, 1, 7), (480, 3, 255, 7), (530, 1, 2, 5),
         (536, 2, 2, 5), (610, 1, 6, 1), (615, 2, 6, 1), (690, 1, 0, 4), (697, 2, 0, 4)]
STATES = (
    ("follow-hover", dict(follow=2, view=1, t=192, speed=2, paused=False, hover="Fwd", tip="FORWARD 5 S  (L)", cursor=(410, 2030))),
    ("first-person-paused-pad", dict(follow=5, view=2, t=431, speed=2, paused=True, focus="Spd3", tip="SPEED 2X  (])")),
    ("free-x2-scrub", dict(follow=-1, view=0, t=618, speed=3, paused=False, tl_hover=300, cursor=(1640, 1905))),
)


def mmss(s):
    return "%02d:%02d" % (s // 60, s % 60)


def subtree(w, top):
    by = {i["guid"]: i for i in w["items"]}
    keep = []
    for i in w["items"]:
        p, ok = i, False
        while p is not None:
            if p["name"] == top:
                ok = True
                break
            p = by.get(p.get("parent"))
        if ok or i["name"] == "root":
            keep.append(i)
    return dict(w, items=keep)


def main(src, out, bg=None):
    os.makedirs(out, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="t2r_rp_")
    try:
        for rel in ("hud-root.widget.json", "to1/death-banner.widget.json", "to1/picker-skill.widget.json", "menu/components/timeline-video-audio-player.widget.json", "menu/components/button-video-audio-player.widget.json",
                    "menu/page-video-audio-player.widget.json", "button-prompt/button-legend-slot.widget.json"):
            os.makedirs(os.path.dirname(os.path.join(tmp, rel)), exist_ok=True)
            shutil.copy(os.path.join(src, rel), os.path.join(tmp, rel))
        print("widgets added:", R.add_replay_ui(tmp))
        w = subtree(json.load(open(os.path.join(tmp, "hud-root.widget.json"), encoding="utf-8")), "t2rReplay")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    for i in w["items"]:                       # .svg -> the pak's .png of the same icon (preview only)
        if str(i.get("path", "")).endswith(".svg"):
            i["path"] = i["path"][:-4] + ".png"
    for tag, s in STATES:
        w2 = copy.deepcopy(w)
        it = {i["name"]: i for i in w2["items"]}
        it["t2rReplay"]["visible"] = 1
        it["rMap"]["text"] = "SEATTLE CAPITOL  /  SUPPLY RAID"
        for k in range(8):
            it["rRow%d" % k]["text"] = NAMES[k]
        f = s["follow"]
        if f >= 0:
            it["rRow%d" % f]["tint.start"] = it["rRow%d" % f]["tint.end"] = "t2-white"
            it["rMark"]["pivotAs.y"] = R.R_TOP + 70 + (f // 4) * (70 + 4 * R.R_PITCH + 40) + (f % 4) * R.R_PITCH + 12
            it["rFollow"]["text"] = NAMES[f]
        else:
            it["rMark"]["visible"] = 0
            it["rFollow"]["text"] = "FREE CAMERA"
        fr = s["t"] / DUR
        it["rBarFull"]["rectSizeDelta.width"] = R.TL_W * fr      # (the ext scales the full-width bar; same picture)
        it["rDot"]["pivotAs.x"] = R._x(R.TL_X0 + R.TL_W * fr - 9)
        it["rTime"]["text"], it["rTimeTot"]["text"] = mmss(s["t"]), "/ " + mmss(DUR)
        if s["paused"]:
            it["PlayIc"]["path"] = R.ICONS + "rpl-play.png"
        if s.get("focus"):
            it["rTip"]["visible"] = 1
            _, bx, bw, _, _ = {b[0]: b for b in R.buttons()}[s["focus"]]
            for k in ("rTipBg", "rTipTx"):
                it[k]["pivotAs.x"] = R._x(bx + bw / 2 - R.TIP_W / 2)
            it["rTipTx"]["text"] = s["tip"]
        btn = {b[0]: b for b in R.buttons()}
        for nm, kind_k in (("Spd%d" % s["speed"], 0), ("View%d" % s["view"], 0)):
            it[nm + "Sel"]["visible"] = 1
            it[nm + "Hi"]["color.a"] = 46
            it[nm + "Tx"]["tint.start"] = it[nm + "Tx"]["tint.end"] = "t2-white"
        hv = s.get("hover")
        if hv:                                    # mouse over a button: its white layer + the tooltip above it
            it[hv + "Hi"]["color.a"] = 30 if not hv.startswith(("Spd", "View")) or not it[hv + "Sel"]["visible"] else 60
            _, bx, bw, _, _ = btn[hv]
            cx = bx + bw / 2
            for k in ("rTipBg", "rTipTx"):
                it[k]["pivotAs.x"] = R._x(cx - R.TIP_W / 2)
            it["rTip"]["visible"] = 1
            it["rTipTx"]["text"] = s["tip"]
        fo = s.get("focus")
        if fo:                                    # pad focus: the one outline around the focused button
            _, bx, bw, _, _ = btn[fo]
            y0 = R.ROW_Y - R.BTN // 2
            it["rFocus"]["visible"] = 1
            for side in "TBLR":
                fw_ = it["rFocus" + side]
                if side in "TB":
                    fw_["pivotAs.x"], fw_["rectSizeDelta.width"] = R._x(bx), bw
                    fw_["pivotAs.y"] = y0 if side == "T" else y0 + R.BTN - R.FRAME_W
                else:
                    fw_["pivotAs.x"] = R._x(bx if side == "L" else bx + bw - R.FRAME_W)
                    fw_["pivotAs.y"], fw_["rectSizeDelta.height"] = y0, R.BTN
        tt = s.get("tl_hover")
        if tt is not None:                        # the cursor on the timeline: ghost dot + the time there
            gx = R.TL_X0 + R.TL_W * tt / DUR
            it["rTlGhost"]["visible"] = 1
            it["rTlGhost"]["pivotAs.x"] = R._x(gx - 9)
            it["rTlTip"]["visible"] = 1
            for k in ("rTlTipBg", "rTlTipTx"):
                it[k]["pivotAs.x"] = R._x(gx - 70)
            it["rTlTipTx"]["text"] = mmss(tt)
        cur = s.get("cursor")
        if cur:
            it["rCursor"]["visible"] = 1
            it["rCursor"]["pivotAs.x"], it["rCursor"]["pivotAs.y"] = float(R._x(cur[0])), float(cur[1])
        n = 0
        placed = []
        for (t, kind, actor, victim) in MARKS:       # free camera: every mark; following: only the followed player's own downs / kills
            if f >= 0 and actor != f:
                continue
            mk = it["rMk%d" % n]
            mk["visible"] = 1
            mk["path"] = R.FIST if kind == 1 else R.SKULL
            tint = R.TEAM_NAME[actor // 4] if actor < 8 else 0xFFBDBDBD
            mk["tint.start"] = mk["tint.end"] = tint
            x = R.TL_X0 + R.TL_W * t / DUR - R.MARK_SZ / 2
            lane = 0                                 # marks closer than one icon stack upward (the ext does the same)
            while any(abs(x - px) < R.MARK_SZ + 4 and pl == lane for px, pl in placed):
                lane += 1
            placed.append((x, lane))
            mk["pivotAs.x"] = R._x(x)
            mk["pivotAs.y"] = R.MARK_Y - lane * (R.MARK_SZ + 6)
            n += 1
        fn = os.path.join(out, "replay-ui-%s.png" % tag)
        widget_preview.render(w2, fn, scale=0.5, bg=bg)
        print(fn)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
