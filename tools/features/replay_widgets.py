"""Match replay viewer HUD baked into the in-match HUD root (gui2-widgets.pak hud-root.widget, canvas.hudRoot): plain widgets, NO script,
everything hidden; t2r-ext (replay.c, log 'replay:') drives visibility, texts, image paths and positions from the replay hub's status line
and its timeline marks (hub command "marks": downs / executions / deaths with actor and victim slots).

Built from the game's own UI elements, copied item by item (geometry, fonts, tints) and stripped of their scripts / engine classes:
  - menu/page-video-audio-player + menu/components/timeline-video-audio-player + button-video-audio-player (the stock video player):
    the timeline (2 px empty bar t2-normal, white played bar, marker dot), the time texts (34 pt Default, current white / total t2-normal),
    the transport icons (hud/video-player/*.svg: pause / play-triangle, rewind-15s, forward-30s, previous-track, next-track), the 35 pt
    Alternate size-small text (fileName) for the follow line and the speed / view choices; timeline y and the control row y as the page.
  - button-prompt/button-legend-slot: the button legend (input glyph + 35 pt menu-prompts label), right aligned like legendPlayer.
  - the roster top right keeps the soft look: death-banner text styles on the parts counter's soft panel, a thin
    team colour line under each team header; the scoreboard's team name tints (0xff60b0e4 / 0xffe2645e) colour the timeline marks.
  - to1/death-banner: the red caps label and the name style for the title block top left (as the death screen / spectate bar).
  - the kill feed icons (streaming/t2r/icons/fist.png = a down, killfeed-skull.png = an execution / death) as timeline marks, tinted
    with the actor's team name tint.

  t2rReplay                group (hidden, depth 31)
    rTop: rTopShade, rTag "MATCH REPLAY", rMap (map / mode)
    rRoster: rRosterShade, rTeam0/1 + rTick0/1, rRow0..7, rMark (followed row bar)
    rBar
      rShade / rShadeB     soft dark gradient along the bottom (hud-counter-panel.png stretched, two layers)
      rBarEmpty / rBarFull / rDot       timeline, x 140 .. 3700, y 1912 (rBarFull is full width, the ext scales it in x; rDot x set)
      rTlGhost / rTlTip + rTlTipTx      under the cursor on the timeline: a ghost dot and the time there (a click / drag seeks)
      rMk0 .. rMk47                     mark icons above the timeline (path fist / skull, x and tint set by the ext)
      control row (y 1970 .. 2066), every control a real button: b<Name> group = <Name>Bg (dark plate) + <Name>Hi (white layer: hover /
      selected / pressed alpha) [+ <Name>Sel underline of a picked choice] + <Name>Ic icon or <Name>Tx label:
        bPlay bBack bFwd | rTime rTimeTot | bPrev [rFollow on its plate] bNext | bSpd0..5 (segmented) | bView0..2 (segmented) | bExit
      rFocus: rFocusT/B/L/R              ONE outline the ext moves to the focused button (pad / keyboard focus; hidden for the mouse)
      rTip: rTipBg + rTipTx              tooltip under the hovered / focused button (its name and key)
    rLeg: rLegShade, rLegG<k>a/b + rLegT<k>   key legend (native glyphs + labels), k 0..9
    rCursor                              pointer image (rpl-cursor) the ext moves while the system cursor is hidden

Widget space 3840 x 2160, y down; bottom widgets are x-anchored to the screen centre (death_ui_widgets._bc) so ultrawide stays centred.
Shown only while a replay hub answers (a local replay or t2r-replay.txt); invisible and harmless otherwise.
replay_hud.c holds the same geometry (RH_* constants): change both."""
import json
import os

import death_ui_widgets as D

PANEL = "streaming/t2r/icons/hud-counter-panel.png"   # make_icons.soft_panel: ~46 % black, smooth fade to 0 on every edge
SQUARE = "general-textures/square-32px.png"
FIST = "streaming/t2r/icons/fist.png"                 # kill feed: down
SKULL = "streaming/t2r/icons/killfeed-skull.png"      # kill feed: death
VP = "hud/video-player/"
TOP_X, TOP_Y = 228, 150                # t2rTitle column
# timeline / control row: the stock video player page (timelineGroup y -232.5 from the bottom, 140 margins; controlsGroup y -160, 100 tall)
TL_X0, TL_W, TL_Y = 140, 3560, 1912
ROW_Y = 2018                           # control row centre; buttons BTN tall (1970 .. 2066)
BTN, BTN_GAP, ICON = 96, 16, 72        # square button, gap, icon box inside it
FOLLOW_W, SPD_W, VIEW_W, SEG_GAP, GROUP_GAP = 480, 124, 128, 4, 48
TIP_Y, TIP_H, TIP_W = ROW_Y + BTN // 2 + 10, 50, 440   # tooltip under the row (above it are the timeline and the mark lanes)
ICONS = "streaming/t2r/icons/"
MARKS = 48                             # timeline mark icon pool
MARK_SZ, MARK_Y = 48, TL_Y - 64        # mark icons sit above the line
# roster, top right: right edge, top, row pitch; team colours (t2-blue / t2-red line under the header; the scoreboard's name tints for marks)
R_RIGHT, R_TOP, R_PITCH = 3612, 150, 58
TEAM_LINE = (0xFF3FA9F5, 0xFFE04848)
TEAM_NAME = (0xFF60B0E4, 0xFFE2645E)
SPEEDS = ("1/4x", "1/2x", "1x", "2x", "4x", "8x")
VIEWS = ("FREE", "3RD", "1ST")
PLATE_A, FRAME_W = 150, 4             # button plate alpha (black); focus outline width
# key legend (replay_hud.c RH_LEG_*: same numbers): left column under the title, LEG_N rows, two glyph slots + the label column
LEG_N, LEG_X, LEG_Y0, LEG_PITCH, LEG_G, LEG_GAP = 10, 228, 380, 62, 50, 8
LEG_TX = LEG_X + 2 * LEG_G + LEG_GAP + 24


def buttons():
    """The control row: (name, x, w, kind, content) in canvas x (3840 space). kind icon / text / seg. replay_hud.c RH_BTN = this list."""
    out = []
    x = TL_X0
    for nm, ic in (("Play", VP + "pause.svg"), ("Back", ICONS + "rpl-back5.png"), ("Fwd", ICONS + "rpl-fwd5.png")):
        out.append((nm, x, BTN, "icon", ic))
        x += BTN + BTN_GAP
    sel_w = 2 * BTN + 2 * 8 + FOLLOW_W
    x = 1920 - sel_w // 2
    out.append(("Prev", x, BTN, "icon", VP + "previous-track.svg"))
    out.append(("Next", x + BTN + 8 + FOLLOW_W + 8, BTN, "icon", VP + "next-track.svg"))
    xe = TL_X0 + TL_W - BTN
    xv = xe - GROUP_GAP - (len(VIEWS) * VIEW_W + (len(VIEWS) - 1) * SEG_GAP)
    xs = xv - GROUP_GAP - (len(SPEEDS) * SPD_W + (len(SPEEDS) - 1) * SEG_GAP)
    for k, sp in enumerate(SPEEDS):
        out.append(("Spd%d" % k, xs + k * (SPD_W + SEG_GAP), SPD_W, "seg", sp))
    for k, v in enumerate(VIEWS):
        out.append(("View%d" % k, xv + k * (VIEW_W + SEG_GAP), VIEW_W, "seg", v))
    out.append(("Exit", xe, BTN, "icon", ICONS + "rpl-exit.png"))
    return out


def follow_box():
    sel_w = 2 * BTN + 2 * 8 + FOLLOW_W
    return 1920 - sel_w // 2 + BTN + 8, FOLLOW_W


def _x(x):
    """Absolute canvas x (3840 space) -> the centre-anchored offset _bc wants."""
    return x - 1920


def add_replay_ui(wdir):
    path = os.path.join(wdir, "hud-root.widget.json")
    w = json.load(open(path, encoding="utf-8"))
    if any(i["name"] == "t2rReplay" for i in w["items"]):
        return 0
    root = next(i for i in w["items"] if i["name"] == "root")
    grp_t = next(i for i in w["items"] if i["name"] == "rootFullscreen")
    db = {i["name"]: i for i in D._items(wdir, "to1/death-banner.widget.json")}
    tl = {i["name"]: i for i in D._items(wdir, "menu/components/timeline-video-audio-player.widget.json")}
    vb = {i["name"]: i for i in D._items(wdir, "menu/components/button-video-audio-player.widget.json")}
    vp = {i["name"]: i for i in D._items(wdir, "menu/page-video-audio-player.widget.json")}
    ls = {i["name"]: i for i in D._items(wdir, "button-prompt/button-legend-slot.widget.json")}
    img_t = next(i for i in D._items(wdir, "to1/picker-skill.widget.json") if i["name"] == "perkIcon")
    new = []

    def group(name, parent, depth, vis=1):
        g = D._new(grp_t, parent, name, depth, visible=vis)
        g.update({"anchorMinN.x": 0.0, "anchorMinN.y": 0.0, "anchorMaxN.x": 1.0, "anchorMaxN.y": 1.0,
                  "pivotN.x": 0.5, "pivotN.y": 0.5, "pivotAs.x": 0.0, "pivotAs.y": 0.0,
                  "rectSizeDelta.width": 0.0, "rectSizeDelta.height": 0.0})
        new.append(g)
        return g["guid"]

    def image(parent, name, depth, p, tint=0xFFFFFFFF, mode="Stretch", **kw):
        return D._new(img_t, parent, name, depth, path=p, scaleMode=mode, **{"tint.start": tint, "tint.end": tint}, **kw)

    def text(tmpl, parent, name, depth, txt, **kw):
        t = D._new(tmpl, parent, name, depth, text=txt, **kw)
        t["alignV"] = 1
        return t

    def tl_(it, x, y, w_, h):          # absolute top-left box, centre-anchored in x
        return D._bc(it, _x(x), y, w_, h)

    def tr(it, x, y, w_, h):            # top right: x = right edge
        D._tl(it, 0, y, w_, h)
        it.update({"anchorMinN.x": 1.0, "anchorMaxN.x": 1.0, "pivotN.x": 1.0, "pivotAs.x": float(x - 3840)})
        return it

    top = group("t2rReplay", root["guid"], 31.0, vis=0)

    # ---- title block, top left (death banner styles, as the death screen / spectate bar)
    g = group("rTop", top, 1.0)
    new.append(D._tl(image(g, "rTopShade", -1.0, PANEL), TOP_X - 300, TOP_Y - 120, 2400, 420))
    new.append(D._tl(D._new(db["killedByLabel"], g, "rTag", 0.0, text="MATCH REPLAY"), TOP_X, TOP_Y, 1400, 50))
    new.append(D._tl(D._new(db["killerNameText"], g, "rMap", 1.0, text="MAP", pointSize=56,
                            **{"tint.start": "t2-tooltip", "tint.end": "t2-tooltip"}), TOP_X, TOP_Y + 58, 1800, 84))

    # ---- roster, top right: soft style (as the first proposal): right aligned names on the parts counter's soft panel, per team a
    # wide tracked grey caps header with a thin team colour line under it; the followed name white with a small bar, the rest grey
    g = group("rRoster", top, 2.0)
    new.append(tr(image(g, "rRosterShade", -1.0, PANEL), R_RIGHT + 300, R_TOP - 120, 1350, 960))
    y = R_TOP
    for t in range(2):
        new.append(tr(D._new(db["respawnLabel"], g, "rTeam%d" % t, 0.0, text=("WLF", "SERAPHITES")[t], pointSize=36, alignH=2,
                             **{"tint.start": "t2-bright-grey", "tint.end": "t2-bright-grey", "tracking.x": 8.0}), R_RIGHT, y, 900, 50))
        new.append(tr(image(g, "rTick%d" % t, 0.5, SQUARE, TEAM_LINE[t]), R_RIGHT, y + 54, 260, 4))
        y += 70
        for r in range(4):
            new.append(tr(D._new(db["killerNameText"], g, "rRow%d" % (t * 4 + r), 1.0, text="PLAYER", pointSize=40, alignH=2,
                                 **{"tint.start": "t2-bright-grey", "tint.end": "t2-bright-grey"}), R_RIGHT, y, 900, R_PITCH))
            y += R_PITCH
        y += 40
    new.append(tr(image(g, "rMark", 2.0, SQUARE, 0xFFE6E6E6), R_RIGHT + 28, R_TOP + 70 + 12, 8, R_PITCH - 24))

    # ---- bottom bar
    g = group("rBar", top, 3.0)
    # soft dark gradient along the bottom: the soft panel twice (core ~70 % black behind the row and the line, fading out above the legend)
    for k in range(2):
        new.append(D._bc(image(g, "rShade%s" % ("", "B")[k], -1.0 + 0.01 * k, PANEL), -2400, 1600, 4800, 760))

    # timeline (timeline-video-audio-player): empty bar, played bar (full width: the ext scales it in x about its left edge), marker dot
    new.append(tl_(D._new(tl["barEmpty"], g, "rBarEmpty", 2.0), TL_X0, TL_Y - 1, TL_W, 2))
    new.append(tl_(D._new(tl["barFull"], g, "rBarFull", 3.0), TL_X0, TL_Y - 1, TL_W, 2))
    new.append(tl_(D._new(tl["markerDot"], g, "rTlGhost", 3.5, visible=0, **{"color.a": 110}), TL_X0 - 9, TL_Y - 9, 18, 18))
    new.append(tl_(D._new(tl["markerDot"], g, "rDot", 4.0, **{"color.a": 255}), TL_X0 + TL_W * 0.25 - 9, TL_Y - 9, 18, 18))
    for k in range(MARKS):
        new.append(tl_(image(g, "rMk%d" % k, 5.0, FIST, 0xFFFFFFFF, mode="StretchAspect", visible=0), TL_X0, MARK_Y, MARK_SZ, MARK_SZ))
    tip = group("rTlTip", g, 7.0, vis=0)              # the time under the cursor on the timeline, above the marks
    new.append(tl_(image(tip, "rTlTipBg", 0.0, SQUARE, 0xFF000000, **{"color.a": 190}), TL_X0 - 70, TL_Y - 150, 140, 56))
    new.append(tl_(text(tl["timeCurrent"], tip, "rTlTipTx", 1.0, "00:00", alignH=1), TL_X0 - 70, TL_Y - 150, 140, 56))

    # control row: real buttons (plate + hover / selected layer + content); the ext does hover, focus, press and the actions
    top_y = ROW_Y - BTN // 2
    for nm, x, wd, kind, content in buttons():
        b = group("b" + nm, g, 6.0)
        new.append(tl_(image(b, nm + "Bg", 0.0, SQUARE, 0xFF000000, **{"color.a": PLATE_A}), x, top_y, wd, BTN))
        new.append(tl_(image(b, nm + "Hi", 0.5, SQUARE, 0xFFFFFFFF, **{"color.a": 0}), x, top_y, wd, BTN))
        if kind == "icon":
            new.append(tl_(D._new(vb["image0"], b, nm + "Ic", 1.0, path=content, scaleMode="StretchAspect"), x + (wd - ICON) // 2, ROW_Y - ICON // 2, ICON, ICON))
        else:
            new.append(tl_(image(b, nm + "Sel", 0.8, SQUARE, 0xFFFFFFFF, visible=0), x + 18, top_y + BTN - 8, wd - 36, 4))
            new.append(tl_(text(vp["fileName"], b, nm + "Tx", 1.0, content, alignH=1, **{"tint.start": "t2-normal", "tint.end": "t2-normal"}),
                           x, ROW_Y - 30, wd, 60))
    fx, fw = follow_box()                               # the followed player between < and >: a plate, not a button
    new.append(tl_(image(g, "rFollowBg", 5.5, SQUARE, 0xFF000000, **{"color.a": PLATE_A}), fx, top_y, fw, BTN))
    new.append(tl_(text(vp["fileName"], g, "rFollow", 6.0, "FREE CAMERA", alignH=1), fx, ROW_Y - 30, fw, 60))
    x_t = TL_X0 + 3 * (BTN + BTN_GAP) + 20
    new.append(tl_(text(tl["timeCurrent"], g, "rTime", 6.0, "00:00", alignH=2), x_t, ROW_Y - 30, 130, 60))
    new.append(tl_(text(tl["timeTotal"], g, "rTimeTot", 6.0, "/ 00:00"), x_t + 142, ROW_Y - 30, 190, 60))

    # ONE focus outline (4 thin plates, template width / height 100: the ext moves T/B/L/R and scales T/B in x, L/R in y)
    fo = group("rFocus", g, 8.0, vis=0)
    for side in "TBLR":
        wd, ht = (100, FRAME_W) if side in "TB" else (FRAME_W, 100)
        new.append(tl_(image(fo, "rFocus" + side, 0.0, SQUARE, 0xFFFFFFFF), TL_X0, top_y, wd, ht))
    tp = group("rTip", g, 9.0, vis=0)                   # tooltip under the hovered / focused button
    new.append(tl_(image(tp, "rTipBg", 0.0, SQUARE, 0xFF000000, **{"color.a": 200}), TL_X0, TIP_Y, TIP_W, TIP_H))
    new.append(tl_(text(ls["label0"], tp, "rTipTx", 1.0, "PAUSE  (K)", alignH=1), TL_X0, TIP_Y - 4, TIP_W, TIP_H + 8))

    # ---- key legend, left column under the title (button-legend-slot look: the input's native glyph + the 35 pt menu-prompts label). Per row
    # two glyph slots (rLegG<k>a / b, the second for pairs such as J L) and the label in a fixed column; the ext fills paths / texts for the
    # device in use (keyboard keys pc/html/pc/*.svg, the pad's own set) and hides unused rows. H / Y hides the whole replay HUD.
    lg = group("rLeg", top, 4.0)
    new.append(D._tl(image(lg, "rLegShade", -1.0, PANEL), LEG_X - 200, LEG_Y0 - 90, 1500, LEG_N * LEG_PITCH + 180))
    for k in range(LEG_N):
        y = LEG_Y0 + k * LEG_PITCH
        for j, c in enumerate("ab"):
            new.append(tl_(image(lg, "rLegG%d%s" % (k, c), 1.0, "pc/html/pc/k.svg", mode="StretchAspect"), LEG_X + j * (LEG_G + LEG_GAP), y, LEG_G, LEG_G))
        new.append(tl_(text(ls["label0"], lg, "rLegT%d" % k, 1.0, "PLAY / PAUSE", alignH=0), LEG_TX, y - 6, 1100, LEG_G + 12))

    # the pointer (rpl-cursor, hot spot top left) for when the system cursor stays hidden; above everything of the replay HUD
    new.append(tl_(image(top, "rCursor", 20.0, ICONS + "rpl-cursor.png", mode="StretchAspect", visible=0), 0, 0, 48, 48))
    w["items"].extend(new)
    json.dump(w, open(path, "w", encoding="utf-8"), indent=4)
    return len(new)
