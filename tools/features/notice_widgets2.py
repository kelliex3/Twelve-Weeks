"""Two more boxes at game start, after the UNFINISHED notice (notice_widgets.py), in the same message box look (msgbox_widgets.py):

to1/rules-notice   RULES (tools/ext/rulesnote.c): voice / text chat, cheating, exploiting, bans, how to report. I ACCEPT THE RULES is locked
                   for a few seconds (countdown in its label), CONTINUE greyed until it is ticked. Shown until accepted once, and again when the
                   rules text changes (rulesnote.c RU_VER). t2r-ext fills the texts (English with <font color> emphasis; the loc layer translates
                   it piece by piece, tools/loc/pl/11-notice.txt), so the slots here only reserve the lines (sized for the longer language).
to1/patch-notes    UPDATE <n> (tools/ext/patchnote.c): the update's notes from patch_notes.py, once per update, closed at any time. The content
                   is a column of blocks (pnBlk<i>) in pnCont, scrolled by t2r-ext (wheel, up / down, either stick) inside pnView, which ends in
                   a clip group (pnClip, the stock mask group: isMaskOrClip on an empty Group after the content). patchnote.c also fades the
                   blocks that cross the view's edges (so the box stays clean if the clip does not apply). Pictures: re/patch-notes/<VERSION>/*.png
                   -> streaming/t2r/pn/<VERSION>-<file> (build_dll.py).

Canvas 3840 x 2160."""
import json
import os
import re
import struct

import msgbox_widgets as mb
import notice_widgets as nw
import patch_notes as pn

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
EM = '<font color="#E6E6E6">'

# ---------------------------------------------------------------- RULES
RULES_PAGE = "rules-notice"
# (name, kind, lines): lines = the longer language (EN / PL, lines() on rulesnote.c's texts; ruP0: PL has the same length as EN, lines() overcounts its accents)
RULES_SLOTS = [("ruP0", "p", 1), ("ruB0", "b", 3), ("ruB1", "b", 3), ("ruB2", "b", 2), ("ruB3", "b", 3), ("ruB4", "b", 2), ("ruP1", "p", 2)]


def lines(text, pt, w):
    """lines of a text as the engine wraps it (= mbox.c mb_lines: greedy, the font's own widths, tags skipped)"""
    words = re.sub(r"<[^>]*>", "", text).split()
    sp = mb.width(" ", pt)
    n, col = 1, 0.0
    for wd in words:
        ww = mb.width(wd, pt)
        if col > 0 and col + sp + ww > w:
            n += 1
            col = ww
        else:
            col += (sp if col > 0 else 0) + ww
    return n


def rules_layout():
    y = mb.TOP
    L = {}
    for i, (nm, k, n) in enumerate(RULES_SLOTS):
        L[nm] = y
        y += n * mb.LINE_H
        if i + 1 < len(RULES_SLOTS):
            y += nw.GAP["b"] if k == "b" and RULES_SLOTS[i + 1][1] == "b" else nw.GAP["p"]
    y += 40
    L["check"] = y
    y += 52 + 44
    L["h"] = y - mb.CY
    return L


def build_rules_page(main):
    b, a = nw._page(main, "ru")
    L = rules_layout()
    box, _f = mb.panel(b, a, "ru", L["h"], "RULES", ("CONTINUE",), name="ruBox")
    for nm, k, n in RULES_SLOTS:
        x = nw.BULLET_IN if k == "b" else 0
        if k == "b":
            b.rect(nm + "Dot", box, b.tl(4, L[nm] + 30, 12, 12), mb.GREY, 255)
        mb.body(b, nm, box, L[nm], n, "", x=x, w=mb.FW - x)
    cg = b.group("ruCheck", box, b.tl(0, L["check"], 1400, 52))["guid"]
    b.rect("ruCheckBg", cg, b.tl(0, 0, 52, 52), mb.TILE, mb.TILE_A)
    b.frame("ruCheckFr", cg, b.tl(0, 0, 52, 52), mb.WHITE, 255, 3.0)
    mb.tick(b, "ruTick", cg, 12, 14, 30, 26, mb.WHITE)
    mb.label(b, "ruAck", cg, 84, 26, 1300, 80, "I ACCEPT THE RULES", mb.BTN_PT)
    mb.twin(b, "ruAck")                 # (the countdown: ui_text_db)
    return nw._done(main, b)


# ---------------------------------------------------------------- PATCH NOTES
PATCH_PAGE = "patch-notes"
VIEW_H = 1188                         # the scrolled view (= patchnote.c PN_VIEW_H)
VIEW_GAP = 30                         # view bottom -> foot hairline
BODY_PT, HEAD_PT, SEC_PT = 36, 41, 34
BODY_LH = 62                          # one line at BODY_PT (LINE_H scaled)
BULLET_X = 48
SB_X = mb.FW + 44                     # the scroll bar, right of the column
THUMB_H0 = 100.0                      # the thumb's built height (patchnote.c scales it)


def _em(t):
    return t.replace("<w>", EM).replace("</w>", "</font>")


def pic_dir(ver=None):
    return os.path.join(ROOT, "re", "patch-notes", str(ver or pn.VERSION))


def pic_path(f, ver=None):
    return "streaming/t2r/pn/%s-%s" % (ver or pn.VERSION, f)


def _pic_size(f):
    """(w, h) on the canvas: the picture at twice its pixels (screenshots), at most the column width"""
    with open(os.path.join(pic_dir(), f), "rb") as fh:          # the PNG header (no PIL needed)
        head = fh.read(24)
    if head[1:4] != b"PNG":
        raise ValueError("patch notes picture %s is not a PNG" % f)
    w, h = struct.unpack(">II", head[16:24])
    cw = min(float(mb.FW), 2.0 * w)
    return cw, round(h * cw / w)


WRAP_SAFE = 0.96


def patch_blocks(lang="en"):
    """-> [(kind, text, y, h)] in content units (y from the content top)"""
    out, y = [], 0
    prev = None
    for kind, t in pn.CONTENT.get(lang) or pn.CONTENT["en"]:
        if kind == "img" and not os.path.isfile(os.path.join(pic_dir(), t)):      # (a checkout without re/: the notes without that picture)
            print("patch notes: picture %s not in %s - left out" % (t, pic_dir()))
            continue
        if kind == "sec":
            y += 40 if prev else 0
            h = 70
        elif kind == "h":
            y += 30 if prev and prev != "sec" else 0
            h = 84
        elif kind == "p":          # (long paragraphs ran into the next header - the engine wraps a little narrower
            h = lines(t, BODY_PT, mb.FW * WRAP_SAFE) * BODY_LH + 18                   #  than the width table says: measure 4 % narrower)
        elif kind == "b":
            h = lines(t, BODY_PT, (mb.FW - BULLET_X) * WRAP_SAFE) * BODY_LH + 26     # (+26: a visible gap between bullets)
        elif kind == "img":
            h = _pic_size(t)[1] + 30
        else:
            raise ValueError(kind)
        out.append((kind, t, y, h))
        y += h
        prev = kind
    return out


def build_patch_page(main):
    b, a = nw._page(main, "pn")
    h = mb.TOP + VIEW_H + VIEW_GAP - mb.CY
    box, foot = mb.panel(b, a, "pn", h, pn.TITLE, ("CLOSE",), name="pnBox")
    mb.note(b, "pnHint", foot, "MOUSE WHEEL: SCROLL", w=1300)
    mb.twin(b, "pnHint")
    view = b.group("pnView", box, b.tl(0, mb.TOP, mb.FW, VIEW_H))["guid"]
    blocks = patch_blocks()
    total = blocks[-1][2] + blocks[-1][3] if blocks else 0
    cont = b.group("pnCont", view, b.tl(0, 0, mb.FW, total))["guid"]
    for i, (kind, t, y, bh) in enumerate(blocks):
        nm = "pnBlk%d" % i
        g = b.group(nm, cont, b.tl(0, y, mb.FW, bh))["guid"]
        if kind == "sec":
            mb.label(b, nm + "Tx", g, 0, 30, mb.FW, 70, t, SEC_PT, col=mb.GREY)
            mb.rule(b, nm + "Ln", g, mb.width(t, SEC_PT) + mb.TITLE_GAP, 30, mb.FW - mb.width(t, SEC_PT) - mb.TITLE_GAP)
        elif kind == "h":
            mb.label(b, nm + "Tx", g, 0, 34, mb.FW, 70, t, HEAD_PT)
        elif kind == "p":
            b.text(nm + "Tx", g, b.tl(0, 0, mb.FW, bh), _em(t), BODY_PT, mb.BODY, multiline=1, valign=0)
        elif kind == "b":
            b.rect(nm + "Dot", g, b.tl(4, 24, 10, 10), mb.GREY, 255)
            b.text(nm + "Tx", g, b.tl(BULLET_X, 0, mb.FW - BULLET_X, bh), _em(t), BODY_PT, mb.BODY, multiline=1, valign=0)
        elif kind == "img":
            pw, ph = _pic_size(t)
            px = round((mb.FW - pw) / 2.0)          # narrower than the column: centred
            b.image(nm + "Pic", g, b.tl(px, 0, pw, ph), pic_path(t))
            b.frame(nm + "Fr", g, b.tl(px, 0, pw, ph), mb.WHITE, mb.LINE_A, 2.0)
    # the clip: the stock mask group (an empty Group with isMaskOrClip, drawn after what it clips; e.g. animations/slot-newness-shimmer "mask")
    b.group("pnClip", view, b.tl(0, 0, mb.FW, VIEW_H), isMaskOrClip=1, isMaskInverted=0)
    # scroll bar: a dim track + the thumb (built THUMB_H0 high at the top; patchnote.c scales + moves it, hides both when it all fits)
    b.rect("pnTrack", box, b.tl(SB_X, mb.TOP, 4, VIEW_H), mb.WHITE, mb.LINE_A)
    b.rect("pnThumb", box, b.tl(SB_X - 2, mb.TOP, 8, THUMB_H0), mb.WHITE, 230)
    return nw._done(main, b)


def patch_pictures(ver=None):
    """[(source png, staged name)] for build_dll.py"""
    d = pic_dir(ver)
    if not os.path.isdir(d):
        return []
    return [(os.path.join(d, f), "%s-%s" % (ver or pn.VERSION, f)) for f in sorted(os.listdir(d)) if f.lower().endswith(".png")]


def _write(wdir, page, w):
    json.dump(w, open(os.path.join(wdir, "to1", page + ".widget.json"), "w", encoding="utf-8"), indent=4)


def add_rules_page(wdir):
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    _write(wdir, RULES_PAGE, build_rules_page(main))
    return 1


def add_patch_page(wdir):
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    _write(wdir, PATCH_PAGE, build_patch_page(main))
    return 1
