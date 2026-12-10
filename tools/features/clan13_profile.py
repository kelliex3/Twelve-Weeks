"""CLAN > PROFILE: the player's own lifetime record, as the sixth tab of the clan page.

Lifetime player stats, not match stats: most used weapon, kills, K/D, Elo, rank, portrait, clans survived per faction, players killed
per faction, shivs, special executions, with icons.

A page of its own (to1/clan13p) because to1/clan13 is at 900 of the 1024 gui2 widgets: clan13.c pushes it when the PROFILE tab is picked,
with the same frame (breadcrumb, tab strip with PROFILE active, week block, prompts), so switching tabs looks the same as inside clan13.

Layout (widget space 3840 x 2160, the No Return frame of nr_style):
  left    the identity card: portrait (the player's CUSTOMIZE face, c13p-<face>), name, faction emblem + matches, three hero figures
          (RANK = 2013 rank badge + weeks survived, ELO = the daemon's team Elo as shown on the leaderboard, K/D), the match record.
  right   COMBAT (8 tiles), MELEE (4 tiles), MOST USED WEAPON (the gun picture + the next two), FACTIONS (a card per faction: clans survived as it, its players killed).
Every tile: a stock / clan icon left, grey label, white figure; the icon + text block is centred on the tile's middle line.

Where each figure comes from (daemon db, keyed like the clan, "s:<steamid>" when known):
  KILLS DEATHS DOWNS HEADSHOTS REVIVES MARKED TIMES DOWNED BEST STREAK   pstats (book_career_stats, after the anti-cheat clamp)
  SHIVS / SPECIAL EXECUTIONS / MELEE DOWNS                               ach_count labels 12 / 7 / 11
  EXECUTIONS                                                             pstats.execs
  MATCHES / WON / LOST                                                   ach_count 200 / 201 / 202
  CLANS SURVIVED / AS WLF / AS SERAPHITES                                ach_count 206 / 204 / 205 (12 weeks completed)
  WLF KILLED / SERAPHITES KILLED                                         NEW: ach_count 207 / 208 (kills booked against the enemy team's
                                                                         clan faction; the daemon knows both sides' factions per match)
  MOST USED WEAPON                                                       pweapon (the weapon class that led the player's downs, per match)
  ELO                                                                    ratings (shown value = elo_shown, as the leaderboard)
  RANK                                                                   the 2013 rank = weeks survived in total (rank_ui / rank-<n>.png)
  ACHIEVEMENTS                                                           ach (unlocked) of len(achievements.ACH)
"""
import copy
import json
import os

import t2guid  # noqa: F401
from clan_widgets import Builder, _templates
import nr_style as nr
from chat_widgets import twf          # = nrui.c nr_twf (DINPro advance widths): clan13.c centres the blocks below with it

PAGE = "clan13p"
TABS_SHOWN = ["OVERVIEW", "JOURNAL", "SURVIVORS", "RAIDS", "MISSIONS", "PROFILE"]

# geometry
TOP, BOT = 500, 1840                       # content box (= the other tabs: first tile top under the first section line .. RD_BOT)
ID_X0, ID_X1 = nr.L0, 1240                 # identity card
RX0, RX1 = 1380, nr.R1                     # right column
G = 32                                     # gap between tiles
SEC_DY = 48                                # section line -> first tile top
CB_Y = TOP - SEC_DY                        # COMBAT section line (452, = OV_ST_Y)
CB_TH = 196
ML_Y = TOP + 2 * CB_TH + G + 84            # MELEE / MOST USED section line
ML_T = ML_Y + SEC_DY
FC_Y = ML_T + 2 * CB_TH + G + 84           # FACTIONS section line
FC_T = FC_Y + SEC_DY
FC_TH = BOT - FC_T
MLX1 = RX0 + (RX1 - RX0 - G) // 2          # MELEE right edge (= COMBAT column 1); MOST USED WEAPON = columns 2 + 3
WP_X0 = MLX1 + G
SEC_END = 64                               # a section rule stops this short of the next section title on the same line
ICON = 88                                  # tile icon box
RECORD = ("MATCHES", "WON", "LOST", "WIN RATE", "CLANS SURVIVED", "ACHIEVEMENTS")
# identity card (y relative to the card's top; the card is BOT - TOP = 1340 tall)
ID_NAME, ID_SUB, ID_RL0, ID_HL, ID_HV, ID_RL1 = 436, 510, 566, 626, 700, 776
ID_RECDY = 86
ID_REC0 = ID_RL1 + (1340 - ID_RL1 - len(RECORD) * ID_RECDY) / 2 + ID_RECDY / 2     # the record rows centred in the space under the rule

COMBAT = [("KILLS", "c13-killfeed-skull"), ("DEATHS", "c13-dogtag"), ("DOWNS", "c13-person"), ("HEADSHOTS", "hud/weapon-reticles/headshot-white_pulse"),
          ("REVIVES", "hud/notification/notifications_icons/healthkit-notification"), ("BEST STREAK", "hud/status-effects/momentum-icon"),
          ("MARKED", "c13-binoculars"), ("TIMES DOWNED", "hud/status-effects/acc-hidden-while-prone")]
MELEE = [("SHIVS", "c13-shiv"), ("SPECIAL EXECUTIONS", "c13-hatchet"), ("EXECUTIONS", "c13-crowbar"), ("MELEE DOWNS", "t2r:fist")]
FAC_SIDES = (("WLF", "hud/interactions/marker-wlf"), ("SERAPHITES", "hud/interactions/marker-scars"))      # a card per faction: SURVIVED (12-week clans) | KILLED
WEAPON_ART = {"revolver": "hud/weapons/guns/pistol-revolver-taurus/revolver", "hunting": "hud/weapons/guns/rifle-remington-bolt/remington-bolt",
              "bow": "hud/weapons/guns/bow-ellie/bow-grp-rfr_small", "shorty": "hud/weapons/guns/shotgun-baserri-over-under/baserri",
              "crossbow": "hud/weapons/guns/crossbow/crossbow-qvr-scp-fgp", "pistol": "hud/weapons/guns/pistol-beretta/beretta",
              "semi": "hud/weapons/guns/pistol-glock/glock-mag-brl", "burst": "hud/weapons/guns/rifle-vepr/vepr-mag-fgp",
              "melee": "t2r:machete", "molotov": "c13-molotov", "bomb": "c13-pipebomb"}
WEAPON_NAME = {"revolver": "REVOLVER", "hunting": "HUNTING RIFLE", "bow": "BOW", "shorty": "SHORTY", "crossbow": "CROSSBOW", "pistol": "PISTOL",
               "semi": "SEMI-AUTO PISTOL", "burst": "BURST RIFLE", "melee": "MELEE", "molotov": "MOLOTOV", "bomb": "BOMB"}


def icon_path(i):
    if i.startswith("t2r:"):
        return "streaming/t2r/icons/%s.png" % i[4:]
    return ("streaming/t2r/icons/%s.png" % i) if i.startswith("c13") else i + ".png"


def stat_tile(b, g, name, x, y, w, h, icon, label):
    """icon left, label over the figure; both text lines + the icon centred on the tile's middle line (the label / figure pair is one block)."""
    t = nr.plain_tile(b, g, name, x, y, w, h)
    cy = h / 2.0
    b.image(f"{name}Ic", t, b.tl(32, cy - ICON / 2, ICON, ICON), icon_path(icon), nr.WHITE, 220, scaleMode="StretchAspect")
    b.text(f"{name}Lb", t, nr.lm(152, cy - 36 - 24, w - 170, 44), label, nr.pt(16), nr.GREY, tracking=3)
    b.text(f"{name}V", t, nr.lm(152, cy + 20 - 38, w - 170, 76), "", nr.pt(34), nr.WHITE, tracking=1)
    return t


def build_profile_page(main):
    t, root0, anim0 = _templates(main)
    b = Builder(t)
    root = copy.deepcopy(root0); root.update(guid=t2guid.guid())
    anim = copy.deepcopy(anim0); anim.update(guid=t2guid.guid(), parent=root["guid"])
    b.items += [root, anim]
    a = anim["guid"]
    nr.frame(b, a, "WLF CLAN", "PROFILE", tabs_labels=TABS_SHOWN, active_tab=5, wk=(1, 1, 0), prompts=3)
    pf = b.group("pf", a, b.tl(0, 0, 3840, 2160))["guid"]

    # ---- identity card
    iw = ID_X1 - ID_X0
    nr.section(b, pf, "pfIdS", ID_X0, ID_X1, CB_Y, "SURVIVOR")
    idg = nr.plain_tile(b, pf, "pfId", ID_X0, TOP, iw, BOT - TOP)
    b.image("pfPt", idg, b.tl((iw - 440) / 2, 24, 440, 372), "streaming/t2r/icons/c13p-100_neutral.png", nr.WHITE, 255, scaleMode="StretchAspect")
    b.text("pfName", idg, nr.lm(0, ID_NAME - 46, iw, 92), "", nr.pt(44), nr.WHITE, align=1, tracking=3)
    b.image("pfFac", idg, b.tl(0, ID_SUB - 26, 52, 52), "hud/interactions/marker-wlf.png", nr.WHITE, 230, scaleMode="StretchAspect")
    b.text("pfSub", idg, nr.lm(0, ID_SUB - 26, 900, 52), "", nr.pt(20), nr.GREY, tracking=3)
    b.rect("pfRl0", idg, b.tl(48, ID_RL0, iw - 96, nr.HAIR), nr.WHITE, 40)
    cw = (iw - 96) / 3.0
    for k, lab in enumerate(("RANK", "ELO", "K/D")):
        x = 48 + k * cw
        b.text(f"pfH{k}Lb", idg, nr.lm(x, ID_HL - 22, cw, 44), lab, nr.pt(16), nr.GREY, align=1, tracking=3)
        b.text(f"pfH{k}", idg, nr.lm(x, ID_HV - 40, cw, 80), "", nr.pt(40), nr.WHITE, align=1, tracking=2)
        if k:
            b.rect(f"pfHd{k}", idg, b.tl(x - nr.HAIR / 2, ID_RL0 + 32, nr.HAIR, ID_RL1 - ID_RL0 - 64), nr.WHITE, 40)
    b.image("pfRk", idg, b.tl(0, ID_HV - 36, 72, 72), "streaming/t2r/icons/rank-2.png", 0xFFECE8DC, 255, scaleMode="StretchAspect")
    b.rect("pfRl1", idg, b.tl(48, ID_RL1, iw - 96, nr.HAIR), nr.WHITE, 40)
    for k, lab in enumerate(RECORD):
        y = ID_REC0 + k * ID_RECDY
        b.text(f"pfR{k}Lb", idg, nr.lm(48, y - 26, 600, 52), lab, nr.pt(20), nr.GREY, tracking=3)
        b.text(f"pfR{k}", idg, nr.lm(iw - 48 - 500, y - 34, 500, 68, right=1), "", nr.pt(28), nr.WHITE, align=2, tracking=2)
        if k < len(RECORD) - 1:
            b.rect(f"pfRl{k + 2}", idg, b.tl(48, y + ID_RECDY / 2 - nr.HAIR / 2, iw - 96, nr.HAIR), nr.WHITE, 24)

    # ---- COMBAT: 2 rows x 4
    nr.section(b, pf, "pfCbS", RX0, RX1, CB_Y, "COMBAT")
    tw = (RX1 - RX0 - 3 * G) / 4.0
    for k, (lab, ic) in enumerate(COMBAT):
        stat_tile(b, pf, f"pfC{k}", RX0 + (k % 4) * (tw + G), TOP + (k // 4) * (CB_TH + G), tw, CB_TH, ic, lab)

    # ---- MELEE: 2 x 2 | MOST USED WEAPON
    nr.section(b, pf, "pfMlS", RX0, MLX1 - SEC_END, ML_Y, "MELEE")
    mw = (MLX1 - RX0 - G) / 2.0
    for k, (lab, ic) in enumerate(MELEE):
        stat_tile(b, pf, f"pfM{k}", RX0 + (k % 2) * (mw + G), ML_T + (k // 2) * (CB_TH + G), mw, CB_TH, ic, lab)
    nr.section(b, pf, "pfWpS", WP_X0, RX1, ML_Y, "MOST USED WEAPON")
    ww, wh = RX1 - WP_X0, 2 * CB_TH + G
    wg = nr.plain_tile(b, pf, "pfWp", WP_X0, ML_T, ww, wh)
    b.image("pfWpIc", wg, b.tl(40, 50, 400, 200), icon_path(WEAPON_ART["revolver"]), nr.WHITE, 235, scaleMode="StretchAspect")
    b.text("pfWpNm", wg, nr.lm(480, 120 - 40, ww - 520, 80), "", nr.pt(34), nr.WHITE, tracking=2)
    b.text("pfWpTx", wg, nr.lm(480, 196 - 24, ww - 520, 48), "", nr.pt(17), nr.GREY, tracking=3)
    b.rect("pfWpRl", wg, b.tl(40, 300, ww - 80, nr.HAIR), nr.WHITE, 30)
    for k in range(2):
        x = 40 + k * (ww - 80) / 2.0
        b.image(f"pfW{k}Ic", wg, b.tl(x, 362 - 26, 130, 52), icon_path(WEAPON_ART["hunting"]), nr.WHITE, 200, scaleMode="StretchAspect")
        b.text(f"pfW{k}Nm", wg, nr.lm(x + 176, 362 - 24, 420, 48), "", nr.pt(18), nr.WHITE, tracking=2)

    # ---- FACTIONS: a card per faction, two COMBAT columns wide (emblem, name, SURVIVED = 12-week clans, KILLED = that faction's players)
    nr.section(b, pf, "pfFcS", RX0, RX1, FC_Y, "FACTIONS")
    fw = 2 * tw + G
    for k, (nm, ic) in enumerate(FAC_SIDES):
        x = RX0 + k * (fw + G)
        t = nr.plain_tile(b, pf, f"pfS{k}", x, FC_T, fw, FC_TH)
        cy = FC_TH / 2.0
        b.image(f"pfS{k}Ic", t, b.tl(32, cy - ICON / 2, ICON, ICON), icon_path(ic), nr.WHITE, 220, scaleMode="StretchAspect")
        b.text(f"pfS{k}Nm", t, nr.lm(152, cy - 34, 500, 68), nm, nr.pt(24), nr.WHITE, tracking=3)
        for j, lab in enumerate(("CLANS SURVIVED", "KILLED")):
            xr = fw - 48 - (1 - j) * 300
            b.text(f"pfS{k}L{j}", t, nr.lm(xr - 300, cy - 36 - 24, 300, 44, right=1), lab, nr.pt(16), nr.GREY, align=2, tracking=3)
            b.text(f"pfS{k}V{j}", t, nr.lm(xr - 300, cy + 20 - 38, 300, 76, right=1), "", nr.pt(34), nr.WHITE, align=2, tracking=1)

    w = {k: copy.deepcopy(v) for k, v in main.items() if k != "items"}
    w["items"] = b.items
    return w


def add_profile_page(wdir):
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    json.dump(build_profile_page(main), open(os.path.join(wdir, "to1", PAGE + ".widget.json"), "w", encoding="utf-8"), indent=4)
    return 1


# ------------------------------------------------------------------ offline preview
DEMO = {"name": "VEX", "faction": "W", "face": "c13p-100_neutral", "rank": 2, "weeks": 41, "elo": 1184, "matches": 124, "won": 71, "lost": 53,
        "ach": (23, 61),
        "combat": (1342, 951, 2210, 388, 214, 9, 512, 1187), "melee": (96, 143, 802, 377), "factions": (3, 2, 1, 611, 731),
        "weapons": [("revolver", 41), ("hunting", 28), ("bow", 19)]}


def tw(t, it):
    """text width for centring a block: nr_twf + the tracking (tracking x 0.25 widget units per gap, measured on the preview: the engine unit is not measured yet)."""
    import re
    n = len(re.sub(r"<[^>]*>", "", t))
    return twf(t, it["pointSize"]) + max(0, n - 1) * it.get("tracking.x", 0.0) * 0.25


def weapon_art_ink(key, bw, bh):
    """(ink width, ink left inside the box) of a weapon picture fitted (StretchAspect, centred) into a bw x bh box: the block around it is
    centred on the visible gun, not on the box or the picture's transparent margin (clan13.c gets the same from a per-weapon table the build writes)."""
    try:
        import real_icons
        im = real_icons.get(icon_path(WEAPON_ART[key]))
        sc = min(bw / float(im.width), bh / float(im.height))
        l, _, r, _ = im.getchannel("A").point(lambda v: 255 if v > 60 else 0).getbbox()      # (faint edge pixels do not count)
        return (r - l) * sc, (bw - im.width * sc) / 2.0 + l * sc
    except Exception:                                   # noqa: BLE001
        return float(bw), 0.0


def _num(n):
    return "{:,}".format(n).replace(",", " ") if n >= 10000 else str(n)


def demo(page, d=DEMO):
    w = copy.deepcopy(page)
    by = {i["name"]: i for i in w["items"]}
    nr.demo_chips(by)
    nr.demo_header(by, "WLF CLAN" if d["faction"] == "W" else "SERAPHITE CLAN", "PROFILE")
    nr.demo_tabs(by, TABS_SHOWN, 5)
    nr.demo_week(by, 3, 3, 16)
    for s, x0, x1, t in (("pfIdS", ID_X0, ID_X1, "SURVIVOR"), ("pfCbS", RX0, RX1, "COMBAT"), ("pfMlS", RX0, MLX1 - SEC_END, "MELEE"),
                         ("pfWpS", WP_X0, RX1, "MOST USED WEAPON"), ("pfFcS", RX0, RX1, "FACTIONS")):
        nr.demo_section(by, s, x0, x1, t)
    iw = ID_X1 - ID_X0
    by["pfPt"]["path"] = "streaming/t2r/icons/%s.png" % d["face"]
    by["pfName"]["text"] = d["name"]
    sub = ("WLF" if d["faction"] == "W" else "SERAPHITES") + "   |   %d MATCHES" % d["matches"]
    by["pfSub"]["text"] = sub
    by["pfFac"]["path"] = "hud/interactions/marker-%s.png" % ("wlf" if d["faction"] == "W" else "scars")
    sw = tw(sub, by["pfSub"])
    x0 = (iw - (52 + 24 + sw)) / 2.0                      # emblem + text centred as one block
    by["pfFac"]["pivotAs.x"] = x0
    by["pfSub"]["pivotAs.x"] = x0 + 52 + 24
    kd = d["combat"][0] / max(1, d["combat"][1])
    cw = (iw - 96) / 3.0
    rk = "%d" % d["weeks"]
    rw = tw(rk, by["pfH0"])
    x0 = 48 + (cw - (72 + 16 + rw)) / 2.0                 # badge + weeks centred in the RANK column
    by["pfRk"]["pivotAs.x"] = x0
    by["pfRk"]["path"] = "streaming/t2r/icons/rank-%d.png" % d["rank"]
    by["pfH0"].update({"text": rk, "alignH": 0, "pivotAs.x": x0 + 72 + 16})
    by["pfH1"]["text"] = str(d["elo"])
    by["pfH2"]["text"] = "%.2f" % kd
    rec = (str(d["matches"]), str(d["won"]), str(d["lost"]), "%d%%" % round(100.0 * d["won"] / max(1, d["won"] + d["lost"])), _num(d["factions"][0]),
           '%d <font color="#8C8C8C">| %d</font>' % d["ach"])
    for k, v in enumerate(rec):
        by[f"pfR{k}"]["text"] = v
    for k, v in enumerate(d["combat"]):
        by[f"pfC{k}V"]["text"] = _num(v)
    for k, v in enumerate(d["melee"]):
        by[f"pfM{k}V"]["text"] = _num(v)
    fc = d["factions"]                                   # (all clans survived, as WLF, as Seraphites, WLF killed, Seraphites killed)
    for k in range(2):
        by[f"pfS{k}V0"]["text"] = _num(fc[1 + k]); by[f"pfS{k}V1"]["text"] = _num(fc[3 + k])
    wp = d["weapons"]
    by["pfWpIc"]["path"] = icon_path(WEAPON_ART[wp[0][0]])
    by["pfWpNm"]["text"] = WEAPON_NAME[wp[0][0]]
    tw_ = max(tw(WEAPON_NAME[wp[0][0]], by["pfWpNm"]), tw("TOP WEAPON IN %d MATCHES" % wp[0][1], by["pfWpTx"]))
    aw, al = weapon_art_ink(wp[0][0], 400, 200)
    x0 = (RX1 - WP_X0 - (aw + 40 + tw_)) / 2.0                   # visible gun + text block centred in the tile
    by["pfWpIc"]["pivotAs.x"] = x0 - al
    by["pfWpNm"]["pivotAs.x"] = by["pfWpTx"]["pivotAs.x"] = x0 + aw + 40
    by["pfWpTx"]["text"] = "TOP WEAPON IN %d MATCHES" % wp[0][1]
    for k in range(2):
        on = k + 1 < len(wp)
        by[f"pfW{k}Ic"]["visible"] = int(on); by[f"pfW{k}Nm"]["visible"] = int(on)
        if on:
            by[f"pfW{k}Ic"]["path"] = icon_path(WEAPON_ART[wp[k + 1][0]])
            by[f"pfW{k}Nm"]["text"] = '%s <font color="#8C8C8C">%d</font>' % (WEAPON_NAME[wp[k + 1][0]], wp[k + 1][1])
            half = (RX1 - WP_X0 - 80) / 2.0                 # each runner-up (picture + name) centred in its half of the tile
            nw = tw("%s %d" % (WEAPON_NAME[wp[k + 1][0]], wp[k + 1][1]), by[f"pfW{k}Nm"])
            aw, al = weapon_art_ink(wp[k + 1][0], 130, 52)
            x0 = 40 + k * half + (half - (aw + 24 + nw)) / 2.0
            by[f"pfW{k}Ic"]["pivotAs.x"] = x0 - al
            by[f"pfW{k}Nm"]["pivotAs.x"] = x0 + aw + 24
    nr.demo_prompts(by, [("menu:prev+menu:next", "TABS", True, "menu:prev"), ("menu:back", "BACK", True, "menu:back")])
    return w
