"""Voice chat speaker icons (voice t2r-ext voice.c; art tools/models/voice_icons.py -> streaming/t2r/icons/voice-*.png).

hud-root (gui2-widgets.pak hud-root.widget, canvas.hudRoot): per net slot one image widget t2rVc<s>, hidden, next to the overhead
nametag. t2r-ext (vc_tag_icon) places it left of the name every frame the tag is drawn (pivotAs in 3840 x 2160 units, scale to the
name's line height, alpha = the tag's) and swaps its image: voice-1/2/3-tag (talking, by loudness) or voice-muted-tag (muted by us).
A tag not drawn this frame hides it (vc_tag_sweep). Canvas 108 x 96 units = the icon art's own 108 x 96 canvas.

Layers ("stick to the frames but use the flicker fix"): an image swap on one widget blanks it for 1-4 frames while the new texture
loads (60 fps A/B recording), and the talking frames swapped several times a second. So every frame has its own widget, stacked at the same
place, all loaded once; t2r-ext shows one layer at a time (alpha), never swaps a path:
  rows (lobby / scoreboard): <base>vcIcon = voice-0 (silent), <base>vcIconL1 / L2 / L3 = voice-1..3, <base>vcIconLM = voice-muted
  tags (hud-root): t2rVc<s> = voice-1-tag, t2rVc<s>L2 / L3 = voice-2/3-tag, t2rVc<s>LM = voice-muted-tag
"""
import death_ui_widgets as D

SLOTS = 8
W, H = 108, 96
PATH = "streaming/t2r/icons/"
ROW_LAYERS = (("", "voice-0.png"), ("L1", "voice-1.png"), ("L2", "voice-2.png"), ("L3", "voice-3.png"), ("LM", "voice-muted.png"))
TAG_LAYERS = (("", "voice-1-tag.png"), ("L2", "voice-2-tag.png"), ("L3", "voice-3-tag.png"), ("LM", "voice-muted-tag.png"))


def add_voice_tags(wdir):
    path = D.os.path.join(wdir, "hud-root.widget.json")
    w = D.json.load(open(path, encoding="utf-8"))
    import re
    w["items"][:] = [i for i in w["items"] if not re.match(r"t2rVc\d(L[23M])?$", i["name"])]
    root = next(i for i in w["items"] if i["name"] == "root")
    db = {i["name"]: i for i in D._items(wdir, "to1/death-banner.widget.json")}
    n = 0
    for s in range(SLOTS):
        for suf, img in TAG_LAYERS:
            b = D._new(db["killerWeaponIcon"], root["guid"], f"t2rVc{s}{suf}", 6.56, path=PATH + img, scaleMode="Stretch", alignH=0, alignV=0,
                       visible=0, **{"tint.start": 0xFFFFFFFF, "tint.end": 0xFFFFFFFF})
            D._bc(b, -W // 2, 1500, W, H)
            w["items"].append(b)
            n += 1
    D.json.dump(w, open(path, "w", encoding="utf-8"), indent=4)
    return n


SB_W, SB_H, SB_GAP = 54, 48, 16      # scoreboard row icon (108 x 96 art at half size), left of the row's input-device icon

# the HUD speaker : to1/score-banner teamPanel (the
# top-left match HUD, 4K px, matchflow_widgets.remake_score_banner), right of the match timer: pnlVoice = the game's HUD backdrop (hud_backdrop.rect,
# as the timer's own, same height, 16 px gap like the stacked boxes) + t2rVcMe / L2 / L3 = voice-1..3 (one layer per loudness, never an image swap).
# All hidden; t2r-ext voice.c vc_hud_me_tick shows them while we transmit (push to talk held / the open mic gate open).
HUD_ME_W, HUD_ME_H, HUD_ME_GAP = 60.0, 53.0, 16.0     # the icon (108 x 96 art), the gap after the timer's backdrop
HUD_ME_LAYERS = (("", "voice-1.png"), ("L2", "voice-2.png"), ("L3", "voice-3.png"))


def hud_me_box():
    """(cx, cy, w, h) 4K px of pnlVoice: the timer backdrop's height, the icon + hud_backdrop.PAD_X each side, right of the timer's box"""
    import clan_widgets
    import hud_backdrop
    tcx, tcy, tw, th = clan_widgets.hud_backdrop_boxes()["pnlTimer"]
    w = HUD_ME_W + 2 * hud_backdrop.PAD_X
    return tcx + tw / 2 + HUD_ME_GAP + w / 2, tcy, w, th


def add_voice_hud(wdir):
    """score-banner teamPanel: pnlVoice (backdrop) + t2rVcMe / t2rVcMeL2 / t2rVcMeL3, hidden. Call AFTER matchflow_widgets.remake_score_banner.
    Returns the widget count."""
    import re
    import hud_backdrop
    path = D.os.path.join(wdir, "to1", "score-banner.widget.json")
    w = D.json.load(open(path, encoding="utf-8"))
    items = w["items"]
    items[:] = [i for i in items if not re.match(r"(t2rVcMe(L[23])?|pnlVoice\w*)$", i["name"])]
    tp = next(i for i in items if i["name"] == "teamPanel")
    cx, cy, bw, bh = hud_me_box()
    bd = hud_backdrop.rect("pnlVoice", tp["guid"], cx, cy, bw, bh)
    bd[0]["visible"] = 0
    first = next(k for k, i in enumerate(items) if i["name"] == "panelBg")
    items[first:first] = bd                             # behind everything else in teamPanel, as the timer's backdrop
    for suf, img in HUD_ME_LAYERS:
        v = hud_backdrop._item(hud_backdrop._IMAGE, "t2rVcMe" + suf, tp["guid"], path=PATH + img, scaleMode="StretchAspect", alignH=1, alignV=1,
                               visible=0, depth=3.0, **hud_backdrop._at(cx, cy, HUD_ME_W, HUD_ME_H))
        items.append(v)
    D.json.dump(w, open(path, "w", encoding="utf-8"), indent=4)
    return len(bd) + len(HUD_ME_LAYERS)


def add_voice_rows(wdir):
    """ESC scoreboard (pause-menu) + end-of-match scoreboard: team<t>_row<r>_vcIcon, a clone of the row's input icon placed SB_GAP left of it, same vertical
    centre. Hidden; t2r-ext voice.c (vc_sb_tick) shows the flat speaker of every other player's row (voice-0 silent, 1-3 talking, muted) and a click on it
    toggles that player's mute. sbteam.c moves it with its row (SBT_ROW). Lobby / searching rows (lobby-row, find-match-row): vcIcon at the row's right
    inset, driven by friends13.c (the queue). Call AFTER pause_restyle_widgets / rank_badge_widgets. Returns the widget count."""
    import re
    import rank_badge_widgets as rb
    n = 0
    for page in ("pause-menu", "scoreboard"):
        try:
            path, w = rb._load(wdir, page)
        except FileNotFoundError:
            continue
        items = w["items"]
        items[:] = [i for i in items if not re.match(r"team\d_row\d_vcIcon(L[123M])?$", i["name"])]
        for ic in [i for i in items if re.match(r"team\d_row\d_input$", i["name"]) and i.get("class") == "Image"]:
            x = float(ic.get("pivotAs.x", 0.0)) - float(ic.get("pivotN.x", 0.0)) * float(ic.get("rectSizeDelta.width", 0.0))
            cy = float(ic.get("pivotAs.y", 0.0)) + (0.5 - float(ic.get("pivotN.y", 0.0))) * float(ic.get("rectSizeDelta.height", 0.0))
            for suf, img in ROW_LAYERS:
                v = rb.copy.deepcopy(ic)
                v.update({"guid": rb.t2guid.guid(), "name": ic["name"][:-len("input")] + "vcIcon" + suf, "visible": 0, "path": PATH + img,
                          "scaleMode": "StretchAspect", "alignH": 1, "alignV": 1, "color.a": 255, "tint.start": 0xFFFFFFFF, "tint.end": 0xFFFFFFFF, "tint.blend": 0.0,
                          "pivotN.x": 0.0, "pivotN.y": 0.5, "pivotAs.x": x - SB_GAP - SB_W, "pivotAs.y": cy, "rectSizeDelta.width": float(SB_W), "rectSizeDelta.height": float(SB_H)})
                v.pop("slices", None)
                items.append(v)
                n += 1
        rb._save(path, w)
    for page in ("lobby-row", "find-match-row"):
        try:
            path, w = rb._load(wdir, page)
        except FileNotFoundError:
            continue
        items = w["items"]
        items[:] = [i for i in items if not re.match(r"vcIcon(L[123M])?$", i["name"])]
        root = next(i for i in items if i["name"] == "root")
        rk = next(i for i in items if i["name"] == "rkIcon")
        rw = float(root.get("rectSizeDelta.width", 1080.0)) or 1080.0
        for suf, img in ROW_LAYERS:
            v = rb.copy.deepcopy(rk)
            v.update({"guid": rb.t2guid.guid(), "name": "vcIcon" + suf, "visible": 0, "path": PATH + img, "tint.start": 0xFFFFFFFF, "tint.end": 0xFFFFFFFF,
                      "pivotN.x": 0.0, "pivotN.y": 0.5, "pivotAs.x": rw - 30.0 - 210.0 - 16.0 - SB_W, "pivotAs.y": 50.0, "rectSizeDelta.width": float(SB_W), "rectSizeDelta.height": float(SB_H)})
            items.append(v)
            n += 1
        rb._save(path, w)
    return n
