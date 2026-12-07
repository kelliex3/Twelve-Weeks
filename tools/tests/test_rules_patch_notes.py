"""test_rules_patch_notes.py - the RULES box and the patch notes page (tools/features/notice_widgets2.py) and their drivers
(tools/ext/rulesnote.c, tools/ext/patchnote.c) agree: every widget path the drivers write exists in the built pages, the constants match
(RU_H, PN_VER, PN_VIEW_H), the boxes sit inside the canvas, every patch notes picture exists, and every English text piece of the RULES box
(cut at the <font> tags / emphasis macros the way the loc layer cuts it) has a Polish entry in tools/loc/pl/11-notice.txt and tools/ext/loc_pl.h.
  python tools/tests/test_rules_patch_notes.py"""
import json
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "features"))
import msgbox_widgets as mb  # noqa: E402
import notice_widgets2 as n2  # noqa: E402
import patch_notes as pn  # noqa: E402

FAILS = []


def check(cond, what):
    print(("ok   " if cond else "FAIL ") + what)
    if not cond:
        FAILS.append(what)


base = {"guid": 0, "parent": 0, "name": "", "visible": 1, "rotation": 0.0, "depth": 0.0, "color.a": 255, "animation": {"keyframes": {}}}
CLS = {"gameTitle": "Text", "lobbyBg": "Image", "titleUnderline": "Polyline", "onlineDot": "Ellipse", "lobbyPanel": "Group"}
names = ("gameTitle", "lobbyBg", "titleUnderline", "onlineDot", "lobbyPanel", "root", "anim-group")
main = {"version": 1, "items": [dict(base, name=n, guid=i + 1, **{"class": CLS.get(n, "Group")}) for i, n in enumerate(names)]}
tmp = tempfile.mkdtemp(prefix="rpn-")
os.makedirs(os.path.join(tmp, "to1"))
json.dump(main, open(os.path.join(tmp, "to1", "main-menu.widget.json"), "w"))
src = lambda f: open(os.path.join(ROOT, "tools", "ext", f), encoding="utf-8").read()  # noqa: E731


def paths(page):
    items = json.load(open(os.path.join(tmp, "to1", page + ".widget.json"), encoding="utf-8"))["items"]
    by = {i["guid"]: i for i in items}
    root = next(i for i in items if i["name"] == "root")
    out = set()
    for i in items:
        if i is root:
            continue
        p, j = [], i
        while j["guid"] != root["guid"]:
            p.append(j["name"])
            j = by[j["parent"]]
        out.add(".".join(reversed(p)))
    names_ = [i["name"] for i in items]
    return out, items, len(names_) == len(set(names_))


def used(code, pre):
    """widget paths a driver writes: literal paths + the PN_PANEL / PN_CONT macro paths"""
    code = code.replace('PN_PANEL ".', '"anim-group.pnBox.').replace('PN_CONT ".', '"anim-group.pnBox.pnView.pnCont.')
    code = code.replace("PN_CONT", '"anim-group.pnBox.pnView.pnCont"').replace("PN_PANEL", '"anim-group.pnBox"')
    return {u for u in re.findall(r'"((?:anim-group|%sDimG)(?:\.[A-Za-z0-9]+)*)"' % pre, code)}


def val(code, name):
    return float(re.search(r"#define %s ([0-9.]+)" % name, code).group(1))


# ---- RULES
check(n2.add_rules_page(tmp) == 1, "rules page built")
RP, ritems, uniq = paths(n2.RULES_PAGE)
check(uniq, "rules page names are unique")
rsrc = src("rulesnote.c")
miss = sorted(u for u in used(rsrc, "ru") if u not in RP)
check(not miss, "every widget path rulesnote.c writes exists%s" % ((": missing " + ", ".join(miss)) if miss else ""))
check(val(rsrc, "RU_H") == n2.rules_layout()["h"], "RU_H = rules_layout h (%s)" % n2.rules_layout()["h"])
check(mb.top_y(n2.rules_layout()["h"]) >= 0 and mb.top_y(n2.rules_layout()["h"]) + mb.CY + n2.rules_layout()["h"] + mb.FOOT_H <= 2160, "rules box inside the canvas")
pl = {}
for ln in open(os.path.join(ROOT, "tools", "loc", "pl", "11-notice.txt"), encoding="utf-8"):
    if "=>" in ln and not ln.startswith("#"):
        k, v = ln.split("=>", 1)
        pl[k.strip()] = v.strip()
hdr = src("loc_pl.h")
pieces = set()
for call in re.findall(r"mb_text\(\"[^\"]+\",(.*?)\);", rsrc):
    for lit in re.findall(r'"((?:[^"\\]|\\.)*)"', call):
        for piece in re.split(r"<[^>]*>", lit.replace('\\"', '"')):
            piece = piece.strip()
            if re.search(r"[A-Za-z]{2}", piece) and "font color" not in piece:
                pieces.add(piece)
pieces |= {"I ACCEPT THE RULES", "I ACCEPT THE RULES (%d)", "RULES", "CONTINUE"}
mp = sorted(p for p in pieces if p not in pl and "{\"%s\"" % p.replace('"', '\\"') not in hdr)
check(not mp, "every RULES text piece has a Polish line (%d pieces)%s" % (len(pieces), (": " + " | ".join(mp)) if mp else ""))
mh = sorted(p for p in pieces if '{"%s",' % p.replace('"', '\\"') not in hdr)
check(not mh, "every RULES text piece is in loc_pl.h (run tools/loc/gen_loc.py pl)%s" % ((": " + " | ".join(mh)) if mh else ""))

# ---- PATCH NOTES
check(n2.add_patch_page(tmp) == 1, "patch notes page built")
PP, pitems, uniq = paths(n2.PATCH_PAGE)
check(uniq, "patch notes page names are unique")
psrc = src("patchnote.c")
miss = sorted(u for u in used(psrc, "pn") if u not in PP)
check(not miss, "every widget path patchnote.c writes exists%s" % ((": missing " + ", ".join(miss)) if miss else ""))
check(int(val(psrc, "PN_VER")) == pn.VERSION, "PN_VER = patch_notes.VERSION (%d)" % pn.VERSION)
check(val(psrc, "PN_VIEW_H") == n2.VIEW_H, "PN_VIEW_H = VIEW_H")
check(val(psrc, "PN_THUMB_H0") == n2.THUMB_H0, "PN_THUMB_H0 = THUMB_H0")
blocks = n2.patch_blocks()
check(len(blocks) <= int(val(psrc, "PN_MAXB")), "blocks (%d) <= PN_MAXB" % len(blocks))
check(all("pnBox.pnView.pnCont.pnBlk%d" % i in {p.split("anim-group.", 1)[-1] for p in PP} for i in range(len(blocks))), "every block has its group")
clip = next(i for i in pitems if i["name"] == "pnClip")
check(clip.get("isMaskOrClip") == 1 and clip["depth"] > max(i["depth"] for i in pitems if i["name"] == "pnCont"), "pnClip is a clip group drawn after pnCont")
pics = [t for k, t in pn.CONTENT["en"] if k == "img"]
if os.path.isdir(os.path.join(ROOT, "re")):       # (the public checkout has no re/: the page is built without the pictures)
    check(all(os.path.isfile(os.path.join(n2.pic_dir(), f)) for f in pics), "every picture exists in re/patch-notes/%d (%d)" % (pn.VERSION, len(pics)))
    check(len(n2.patch_pictures()) >= len(pics), "build_dll stages the pictures")
h = mb.TOP + n2.VIEW_H + n2.VIEW_GAP - mb.CY
check(mb.top_y(h) >= 0 and mb.top_y(h) + mb.CY + h + mb.FOOT_H <= 2160, "patch notes box inside the canvas")
for k in ("UPDATE %d", "MOUSE WHEEL: SCROLL", "RIGHT STICK: SCROLL"):
    check(k in pl and '{"%s",' % k in hdr, "Polish line for %s" % k)
print("FAILED: %d" % len(FAILS) if FAILS else "all ok")
sys.exit(1 if FAILS else 0)
