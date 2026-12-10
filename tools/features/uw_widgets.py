"""Ultrawide (wider than 16:9) lanes for the in-match HUD pages.

The engine canvas is 2160 high and 2160 * aspect wide. Pages come in two kinds (gui2 RectTransform rules):
  - a STRETCH root (anchors 0..1: hud-root, menu-root) spans the whole screen, so the game's own pieces sit on the real screen
    edges (healthAndAmmoV2, the weapon box, is anchored to the right edge);
  - a centred 3840 x 2160 root (every to1 page) is a 16:9 box in the middle of a wider screen.
On a 21:9 / 32:9 screen that split the match HUD: the weapon box went to the right screen edge, while the timer, lives, parts /
supplies counters, voice speaker, upgrade arrows and armour icons (to1/currency-hud, to1/score-banner) stayed in the centre box,
and our own hud-root pieces placed with left-edge anchors at 16:9 positions (kill feed, respawn countdown, death-screen STORE)
drifted toward the left half.

hud_lanes gives each top-level piece of those pages the lane it sits in at 16:9: LEFT pieces stay on the left screen edge, RIGHT
pieces move to the right screen edge, CENTRE pieces stay centred. Both to1 HUD roots become stretch roots like hud-root. At
16:9 every rect is unchanged (the anchor moves by exactly the offset the pivot gives back).

A 3840-wide group at x 0 keeps its pivotAs (t2r-ext writes those, e.g. the kill feed rows): its pivotN moves with the anchor
(anchor 1 + pivotN 1 = the same rect at 16:9). A smaller piece gets anchor 1 / 0.5 and its pivotAs.x shifted by -3840 / -1920.
Pieces t2r-ext places itself every time (achNt, t2rDenyNote) are left alone here; t2r-ext adds the lane offset (uw_dx).
"""
import json
import os

W, H = 3840.0, 2160.0
LEAVES = ("Image", "Text", "Polyline", "Ellipse")
PAGES = ("hud-root.widget.json", "to1/currency-hud.widget.json", "to1/score-banner.widget.json")
EXT_PLACED = {"achNt", "t2rDenyNote"}       # t2r-ext adds the lane offset itself
SIDE = {f"t2rKf{i}": "R" for i in range(5)}  # kill feed rows: one unit on the right (t2r-ext places their shade pieces inside the row)
SIDE["t2rReplay"] = "C"                        # the replay viewer HUD stays one centred 16:9 unit (bar, roster, mouse rects)


def _f(it, k, d=0.0):
    v = it.get(k, d)
    return float(v) if isinstance(v, (int, float)) else d


def layout(items, width=W):
    by = {i["guid"]: i for i in items}
    out = {}

    def rect(g):
        if g in out:
            return out[g]
        it = by[g]
        p = it.get("parent")
        pr = rect(p) if p in by else (0.0, 0.0, width, H)
        r = []
        for ax, base, size in (("x", pr[0], pr[2] - pr[0]), ("y", pr[1], pr[3] - pr[1])):
            amin, amax, pn = _f(it, f"anchorMinN.{ax}"), _f(it, f"anchorMaxN.{ax}"), _f(it, f"pivotN.{ax}")
            sz = (amax - amin) * size + _f(it, "rectSizeDelta.width" if ax == "x" else "rectSizeDelta.height")
            piv = base + size * (amin + (amax - amin) * pn) + _f(it, f"pivotAs.{ax}")
            r.append((piv - pn * sz, piv - pn * sz + sz))
        out[g] = (r[0][0], r[1][0], r[0][1], r[1][1])
        return out[g]

    for g in by:
        rect(g)
    return out


def _kids(items):
    k = {}
    for i in items:
        k.setdefault(i.get("parent"), []).append(i)
    return k


def _bbox(it, kids, rects):
    xs = []
    stack = [it]
    while stack:
        c = stack.pop()
        if c.get("class") in LEAVES:
            r = rects[c["guid"]]
            if c.get("class") == "Text":       # a text box is wider than its ink: its aligned edge says where it sits
                al = int(_f(c, "alignH"))
                x = r[0] if al == 0 else r[2] if al == 2 else (r[0] + r[2]) * 0.5
                xs.append((x, x))
            elif r[2] - r[0] < W * 0.9:        # full-width fills say nothing about the side
                xs.append((r[0], r[2]))
        stack.extend(kids.get(c["guid"], ()))
    if not xs:
        return None
    return min(a for a, _ in xs), max(b for _, b in xs)


def _side(bb):
    x0, x1 = bb
    if x1 <= 1600.0:
        return "L"
    if x0 >= 2240.0:
        return "R"
    if x1 >= 3400.0 and x0 > 1000.0:          # hugs the right edge (kill feed rows: killer name left of centre-right)
        return "R"
    if x0 <= 440.0 and x1 < 2700.0:
        return "L"
    return "C"


def _stretch_x(it):
    return _f(it, "anchorMinN.x") == 0.0 and _f(it, "anchorMaxN.x") == 1.0


def _point0(it):
    return _f(it, "anchorMinN.x") == 0.0 and _f(it, "anchorMaxN.x") == 0.0


def _full_group(it):
    return (it.get("class") == "Group" and _point0(it) and _f(it, "pivotAs.x") == 0.0 and _f(it, "pivotN.x") == 0.0
            and _f(it, "rectSizeDelta.width") == W)


def lanes(items, log, name):
    root = next(i for i in items if i.get("parent") is None)
    n = 0
    if not _stretch_x(root):        # to1 HUD page: the centred 16:9 box root becomes a stretch root (same rect at 16:9)
        root.update({"anchorMinN.x": 0.0, "anchorMaxN.x": 1.0, "pivotN.x": 0.5, "pivotAs.x": 0.0, "rectSizeDelta.width": 0.0})
        log.append(f"{name}: root -> stretch")
        n += 1
    kids = _kids(items)
    rects = layout(items)

    def walk(parent):
        nonlocal n
        for c in kids.get(parent["guid"], ()):
            if c["name"] in EXT_PLACED:
                log.append(f"{name}: {c['name']} skipped (t2r-ext adds the lane offset)")
                continue
            stretch = _stretch_x(c) and _f(c, "rectSizeDelta.width") == 0.0
            if not (stretch or _point0(c)):
                continue                    # already centre / right anchored
            bb = _bbox(c, kids, rects)
            if bb is None:
                continue
            s = SIDE.get(c["name"]) or _side(bb)
            group = c.get("class") == "Group" and (stretch or _full_group(c))
            if s == "C" and group and c["name"] not in SIDE and bb[0] < 1280.0 and bb[1] > 2560.0:
                if not stretch:
                    c.update({"anchorMaxN.x": 1.0, "pivotN.x": 0.5, "rectSizeDelta.width": 0.0})   # mixed 3840 group -> stretch
                    n += 1
                log.append(f"{name}: {c['name']} spans x {bb[0]:.0f}..{bb[1]:.0f}, children choose")
                walk(c)
                continue
            if s == "L" and not stretch:
                continue
            a = {"L": 0.0, "C": 0.5, "R": 1.0}[s]
            if group:                       # the whole group moves as one 3840 lane; its children keep their places
                c.update({"anchorMinN.x": a, "anchorMaxN.x": a, "pivotN.x": a, "pivotAs.x": 0.0, "rectSizeDelta.width": W})
                how = f"3840 lane at anchor {a}"
            elif stretch:
                continue                    # a stretched fill: stays stretched
            else:
                c.update({"anchorMinN.x": a, "anchorMaxN.x": a, "pivotAs.x": _f(c, "pivotAs.x") - a * W})
                how = f"anchor {a}, pivotAs.x {c['pivotAs.x'] + a * W:.0f} -> {c['pivotAs.x']:.0f}"
            log.append(f"{name}: {c['name']} [{c.get('class')}] x {bb[0]:.0f}..{bb[1]:.0f} = {s}: {how}")
            n += 1

    walk(root)
    return n


def hud_lanes(wdir, verbose=False):
    log, n = [], 0
    for rel in PAGES:
        path = os.path.join(wdir, *rel.split("/"))
        if not os.path.exists(path):
            continue
        w = json.load(open(path, encoding="utf-8"))
        before = json.dumps(w["items"], sort_keys=True)
        k = lanes(w["items"], log, rel)
        # 16:9 check: every rect must be unchanged
        old = layout(json.loads(before))
        new = layout(w["items"])
        bad = [g for g in old if any(abs(a - b) > 0.01 for a, b in zip(old[g], new[g]))]
        if bad:
            raise SystemExit(f"uw_widgets: {rel}: {len(bad)} rects moved at 16:9 (e.g. {bad[0]})")
        if k:
            json.dump(w, open(path, "w", encoding="utf-8"), indent=4)
        n += k
    if verbose:
        print("\n".join(log))
    return n


if __name__ == "__main__":
    import sys
    print(hud_lanes(sys.argv[1], verbose=True))
