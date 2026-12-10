"""The in-game CLAN page, built like GEAR UP (gearup13_widgets.py): one page to1/clan13 with the match-flow backdrop, fonts, colours and footer prompts,
driven entirely by t2r-ext clan13.c from daemon op 0xB6 / 0xB7 (tools/clan_ingame.py). The LOOK TARGET is the launcher CLAN tab capture
E:/t2tmp_lead/tmp/clan-ui-preview/clan-cast-proof4.mp4: WLF / WEEK n: DAY n big with the day-progress line top right; STATUS UPDATES "since you last looked" (cards: portrait
on a state-coloured tile, role, name, coloured state with icon, one line, READ IN THE JOURNAL, NEW); SUPPLIES (icon + number + days per need, THE STOCK LASTS n DAYS);
CAMP MORALE line with the state word; SURVIVORS grid, 4 columns; RAIDS (map rows, SUPPLIES BROUGHT HOME n / m NEEDED, the verdict box, bars with the need tick, loot cards).
The launcher scrolls one long page; a widget page cannot clip a scroll, so the same blocks are four tabs of one page:

  header   WLF / WEEK n: DAY d | day-progress line + "9 OF 84 DAYS SURVIVED - WEEK 2 OF 12" | tabs OVERVIEW SURVIVORS RAIDS JOURNAL | thin rule
  "ov"     STATUS UPDATES (4 cards) | SUPPLIES (5 tiles) | CAMP (morale line, clans won / lost)
  "sv"     SURVIVORS (4 x 5 cells, scrolls) | the focused member (tagline, CLOSE TO, LATELY)
  "rds"    RAIDS (4 rows) | the focused raid (brought home, verdict, 4 bars with the need tick, loot cards)
  "jrn"    JOURNAL: < WEEK n OF 12 > and its 7 day entries | the focused day: headline, the day's facts, its paragraphs
  "mst"    MATCH STATS, the flat list: over the RAIDS tab, F / the pad's menu-action on a raid lists every player of that match (t2r-clan-xs-old.txt keeps it)
  "mst2"   PLAYER STATS: the same opening, US and THE ENEMY sections of tall rows - face (the award's expression), role word, MOST <STAT>, name, the stat columns, PARTS
           (also opened by the RAIDS header button "rdBtn", SELECT / A on a raid, and the footer prompt)
  prompts  BACK / SELECT / NEXT TAB / PLAYER STATS (+ a hint line)

Portraits: just the head (soft edges baked into the PNG, tools/models/portrait_soft.py), no tile behind them. Widget space 3840 x 2160. Every changing text / image / visibility /
alpha / offset is written by the ext; names are unique page-wide. python clan13_widgets.py <extracted widget dir> <out dir> [db] renders previews (CPU, PIL)."""
import copy
import json
import os
import t2guid

from clan_widgets import Builder, _templates, SUPPLY_BLUE, PM_TEXT, PM_DIM
from matchflow_widgets import TEXT, CREAM
import rank_badge_widgets
import nr_style as nr
tlm = nr.lm      # a box with its pivot at the left middle: clan13.c shrinks a too-long name about it (gu_fit)

PAGE = "clan13"
PANEL = "streaming/t2r/clan/gearup-panel.png"          # the scratched dark backdrop of GEAR UP (ship.py)
TITLE = 0xFFD8D4CC
LABEL = 0xFFB4B4B4
DIM = 0xFF8D897B
HIT_A = 1
CARD_A, EDGE_A, FOCUS_A, HILITE_A = 150, 46, 190, 16
GOOD, WARN, BAD, INFO = 0xFF7CB494, 0xFFE0B04A, 0xFFFD6D51, 0xFF3FA9F5
GREY = 0xFF9C9A9A
TONES = ("", "good", "warn", "bad", "info")             # band colours of a card: neutral cream, green, amber, red, blue
TONE_COL = (CREAM, GOOD, WARN, BAD, INFO)
BAND_IMG, DOT_IMG = "streaming/t2r/icons/c13-band%d.png", "streaming/t2r/icons/c13-dot%d.png"
# the launcher's status colours (clan-status.js COLOR; order = clan_status.NAMES: healthy hungry sad sick dead injured recovered new depressed shock)
ST_COL = (0xFF4FB04A, 0xFFE0A21A, 0xFF2F66D6, 0xFFC4202B, 0xFF353C47, 0xFFD9741F, 0xFF4FB04A, 0xFF2AA8D0, 0xFF5B6B7B, 0xFF8FA3B5)
NST, NSV, NJRN, NTHR, NRDS, NTILE, NLOOT, NBAR = 4, 20, 4, 4, 4, 5, 4, 4
NREC, REC_DY = 4, 68
# the JOURNAL tab: 7 day rows of the shown week (clan13.c C13_JD_ROWS) + the reading pane with up to 5 paragraphs (C13_JP)
NJD, JD_Y0, JD_DY, JD_W, JD_H = 7, 540, 176, 1280, 166
JD_TONE_COL = (CREAM, GOOD, WARN, BAD)                  # a day row's band: neutral, a good day, a hard day, a bad day
NJP, JT_X, JT_W, JT_Y0, JT_PT, JT_LINE, JT_CAP_H, JT_GAP, JT_Y1 = 5, 1700, 1840, 776, 36, 62, 44, 30, 1810      # (line pitch ~1.71 x the point size: widget_preview.GAME_TEXT_SCALE)
OVST = 2                                                # the overview shows the newest 2 status cards (one row); clan13.c C13_OVST
X0, X1 = 300, 3540
TAB_X = (300, 720, 1160, 1450, 1820)
TAB_W = (300, 335, 190, 260, 300)
TAB_NAMES = ("OVERVIEW", "SURVIVORS", "RAIDS", "JOURNAL", "MISSIONS")
NMS = 8                                                 # mission rows (clan13.c C13_MS_ROWS)
MS_X, MS_W, MS_Y0, MS_DY, MS_H = 300, 1280, 540, 112, 100
RUN_X, RUN_Y, RUN_W, RUN_H = 300, 559, 3240, 535        # the running mission's header card (layout A); the bar spans BAR_L.. +BAR_W2, 3 tier cards RT_W wide under it
BAR_L, BAR_W2, BAR_T = 384, 3072, 982
RT_Y, RT_W, RT_GAP, RT_H = 1171, 1050, 45, 365
DT_X, DT_W = 1900, 1640
ST_W, ST_H, ST_Y0, ST_DY = 1580, 270, 540, 300          # status cards: 2 columns, x = X0 + col * 1660
SV_W, SV_H, SV_X, SV_Y0, SV_DX, SV_DY = 780, 150, 300, 520, 820, 170     # survivors grid: 4 columns x 5 rows
JC_Y0, JC_DY, JC_W, JC_H = 440, 350, 1280, 344         # journal cards (a story: caption, title, 2 body lines, then up to 3 small timeline lines of the one-liners that follow it)
RR_Y0, RR_DY, RR_W, RR_H = 565, 110, 3240, 104         # raid rows
TL_W, TL_Y = 620, 1290                                  # supply tile width (5 x 620 + 4 x 35 = 3240), top
MO_X, MO_W, MO_Y = 760, 1500, 1700                       # the camp morale bar
MO_COL = (0xFFF2625A, 0xFFF0B429, 0xFF7FA8F5, 0xFF7FD07A)   # grim, strained, steady, hopeful (the launcher's --mc)
HB_X, HB_W, HB_Y = 2440, 1100, 205                      # the header's day-progress line
BAR_X, BAR_W = 760, 1900                                # raid detail bars
NXS, XS_Y0, XS_DY, XS_H = 12, 650, 88, 80               # MATCH STATS rows (clan13.c C13_NX)
XS_COLS = (("KILLS", 1760, 250), ("DOWNS", 2030, 250), ("DEATHS", 2300, 250), ("REVIVES", 2570, 250), ("EXECUTIONS", 2900, 330), ("HEADSHOTS", 3200, 300), ("PARTS", 3490, 220))     # label, right edge, width
BAR_Y0, BAR_DY = 1180, 88
# MATCH STATS v2 (concept.png): US / THE ENEMY sections, 4 tall rows each (portrait, role word, MOST <X> header, name; the stat columns; PARTS)
XP_Y, XP_H = 402, 1448                                  # the panel
# PLAYER STATS scoreboard geometry (units of the 3840 x 2160 widget space; rows are positioned by clan13.c cl13_fill_xp, the numbers below are its design values)
XP_NROW = 12                                            # the row pool = C13_NX
XP_RH, XP_PITCH = 104, 112                              # a row: height, pitch (up to 8 players; clan13.c squeezes to 76 / 80 above that)
XP_HD_Y = 528                                           # the column heads
XP_SEC_Y = 616                                          # the design position of a team's section row (US); the ENEMY's one is moved down by the client
XP_R0 = 720                                             # the design position of the first player row
XP_NAME_X, XP_AW_X = 171, 980                           # row-relative: the name (after the rank badge: rank_badge_widgets.reserved(40, 104)), the award word
XP_COL_R = (1780, 2048, 2316, 2584, 2852)               # right edges (row-relative) of DOWNS EXECUTIONS REVIVES HEADSHOTS DEATHS; PARTS follows at X1 - 110
XP_HEADS = ("DOWNS", "EXECUTIONS", "REVIVES", "HEADSHOTS", "DEATHS")
XP_COL_W = 260
# the stat colours (clan13.h stat: 0 downs, 1 executions, 2 revives, 3 headshots, 4 parts, 5 deaths)
XP_COL = (0xFFF08A33, 0xFFE0B04A, 0xFF7FA8F5, 0xFF55C6E8, 0xFF5FD068, 0xFFA9AFB8)
XP_RED = 0xFFE0443A


def ov_stack(nu, ns, nrec):
    """Offsets (y) of the overview blocks. Design tops: status 424, supplies 1170, camp 1560, recent 0. Heights: status = title + rows of cards (86 + 300 * rows ... 100 with none),
    supplies = 340 with tiles / 150 with the one muted line, camp 220; gap 60. -> (supplies offset, camp offset, recent top, recent rows shown)."""
    rows = (nu + 1) // 2
    st_h = 100 if rows == 0 else 116 + (rows - 1) * 300 + 270
    sup_top = 424 + st_h + 60
    sup_h = 340 if ns else 150
    camp_top = sup_top + sup_h + 60
    rec_top = camp_top + 230 + 40
    room = (1830 - rec_top - 100) // REC_DY
    return sup_top - 1170, camp_top - 1560, rec_top, max(0, min(nrec, NREC, room))


def edge(b, p, i, g, w, h):
    """card pieces: dark panel, a thin always-visible edge (the launcher's 1 px border), hidden focus fill + frame."""
    b.rect(f"{p}Card{i}", g, b.fill(), 0xFF000000, CARD_A)
    b.frame(f"{p}Edge{i}", g, b.fill(), 0xFFFFFFFF, EDGE_A, 2.0)
    b.rect(f"{p}Fill{i}", g, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
    b.frame(f"{p}Frame{i}", g, b.fill(), 0xFFFFFFFF, FOCUS_A, 3.0, visible=0)


def bands(b, p, i, g, h):
    b.image(f"{p}Bd{i}", g, b.tl(0, 0, 8, h), BAND_IMG % 0, 0xFFFFFFFF, 230)         # ONE image per card, the ext swaps its texture to the tone's (c13-band0..4: the page is at gui2's 1024-widget limit)


def portrait(b, g, name, x, y, w, h=None):
    """A portrait slot: only the picture (soft edges baked in), path set at run time."""
    b.image(f"{name}Im", g, b.tl(x, y, w, h or w), "streaming/t2r/icons/c13p-100_neutral.png", 0xFFFFFFFF, 255, scaleMode="StretchAspect", visible=0)


def tag_new(b, g, name, x, y):
    b.rect(f"{name}Bg", g, b.tl(x, y, 96, 40), SUPPLY_BLUE, 255, visible=0)
    b.text(f"{name}Tx", g, b.tl(x, y, 96, 40), "NEW", 28, 0xFF101418, align=1, tracking=2, visible=0)


# ---------------------------------------------------------------- redesign (re/ui-redesign-1117): the No Return frame (nr_style) + 2D tile rows, one fixed detail column per tab.
# Geometry = render.py x 2 (widget space 3840 x 2160). Every tile set has ONE movable focus outline (<tab>Fo, nrui.c nr_frame_at) instead of an outline per tile (widget budget);
# a tile's fill is brighter when focused / hovered (clan13.c writes its alpha). clan13.c places every row / tile group of the 2D views (row window + per-row column window).
TABS = ["OVERVIEW", "SURVIVORS", "RAIDS", "JOURNAL", "MISSIONS"]
TABS_SHOWN = ["OVERVIEW", "JOURNAL", "SURVIVORS", "RAIDS", "MISSIONS", "PROFILE"]   # 12-08 order on screen (the journal second; PROFILE = to1/clan13p, clan13_profile.py). TABS = the tab ids
TILE_DIM, TILE_FOC = nr.TILE_A, nr.TILE_FA
# OVERVIEW
OV_L1, OV_R0 = 2380, 2520
OV_ST_Y, OV_ST_T, OV_ST_W, OV_ST_H, OV_ST_DX = 452, 508, 340, 356, 372
OV_SU_Y, OV_SU_T, OV_SU_W, OV_SU_H = 952, 1008, 340, 300
OV_CA_Y, MO_X0, MO_X1, MO_Y = 1412, 528, 1668, 1494
OV_REC_Y, OV_REC_T, OV_REC_DY = 1380, 1472, 104
# SURVIVORS: 3 visible role rows x 7 tiles
SV_ROWS, SV_COLS = 3, 7
SV_L1, SV_R0 = 2420, 2580
SV_RY0, SV_RDY, SV_TW, SV_TH, SV_TDX, SV_TOP = 564, 428, 280, 248, 308, 44
SV_SB_X, SV_SB_Y0, SV_SB_Y1 = 2448, 540, 1860
# RAIDS: one raid per row (the map picture across it), 6 rows visible; the focused raid on the right: the hero
# (map, result chip, name, mode | length, WATCH REPLAY when this PC holds the replay), supplies and loot. One grid for both columns: header line RD_HEAD,
# content RD_TOP .. RD_BOT, every section line RD_GAP above its content, insets RD_IN.
RD_L1, RD_R0 = 1880, 2040
RD_HEAD, RD_GAP, RD_TOP, RD_BOT, RD_IN = 452, 48, 500, 1840, 48
RD_NROW, RD_RG, RD_RH = 6, 16, 210                       # (RD_BOT - RD_TOP - 5 * RD_RG) / 6 = 210
RD_SB_X = 1960                                           # the scroll bar in the middle of the gutter
RD_HERO_H, RD_BTN_W, RD_BTN_H = 560, 520, 112
RD_SUP_Y = RD_TOP + RD_HERO_H + 64                       # SUPPLIES BROUGHT HOME section line (1124)
RD_LT_H, RD_LT_G = 138, 16
RD_LT_Y = RD_BOT - 2 * RD_LT_H - RD_LT_G                 # first loot row (1548): the loot ends on RD_BOT
RD_ROW_BW = 420                                          # a row's supplies bar width
RD_ART = "streaming/t2r/icons/c13-%s-%s.png"               # make_icons.clan13_raid_art: rds = a row, rdh = the hero
RD_MAPS = {"forest": "forest", "gas station": "gas-station", "school": "school", "shipyard": "shipyard", "resort": "resort",
           "seraphite camp": "seraphite-camp", "houses": "houses"}      # (demo only: clan13.c cl13_map_img reads MF_MAPS / the pack maps)
# JOURNAL: 3 visible week rows x 7 day tiles
JR_ROWS, JR_COLS = 3, 7
JR_L1, JR_R0 = 2260, 2400
JR_RY0, JR_RDY, JR_TW, JR_TH, JR_TDX, JR_TOP = 464, 476, 280, 352, 304, 52
JR_SB_X = 2288
NJP, JT_X, JT_W, JT_Y0, JT_PT, JT_LINE, JT_CAP_H, JT_GAP, JT_Y1 = 5, 2400, 1300, 1064, 33, 57, 44, 30, 1880
JT_HERO_Y, JT_HERO_H, JT_BTN_Y, JT_BTN_H = 516, 412, 236, 120     # THE JOURNAL card (12-08) = the grid's first tile top; the button inside it
JT_DAY_Y = JT_HERO_Y + JT_HERO_H + 88                  # the focused day's section line
JT_RAID_Y, JT_RAID_H = JT_DAY_Y + 160, 240
JT_SURV_Y = JT_RAID_Y + JT_RAID_H + 32
JT_SURV_H = JR_RY0 + 2 * JR_RDY + JR_TOP + JR_TH - JT_SURV_Y   # ends on the grid's last row bottom
JT_SURV = (("SURVIVORS", "c13-person"), ("HEALTHY", "c13-medicine"), ("HUNGRY", "c13-food"), ("SICK", "c13-pills"))
# MISSIONS: the ladder (3 tiers) + the mission column; the pick list (CHOOSE A MISSION)
NMS = 8
MS_LX, MS_LY0, MS_LDY, MS_PW, MS_PH = 148, 580, 300, 256, 164
MS_TX, MS_TX1 = 452, 1800
MS_R0 = 2020
MS_BAR_X0, MS_BAR_X1, MS_BAR_Y = 2020, 3700, 1360
MS_PICK_Y0, MS_PICK_DY, MS_PICK_W, MS_PICK_H = 560, 128, 1660, 112
MS_LAD_PICK_DX, MS_LAD_PICK_DY = 1872, 380          # the ladder's offset while the pick list is up (it is the focused mission's tiers in the right column then)


def _sec(b, g, name, x0, x1, y, title, right=""):
    return nr.section(b, g, name, x0, x1, y, title, right)


def build_page(main):
    t, root0, anim0 = _templates(main)
    b = Builder(t)
    root = copy.deepcopy(root0); root.update(guid=t2guid.guid())
    anim = copy.deepcopy(anim0); anim.update(guid=t2guid.guid(), parent=root["guid"])
    b.items += [root, anim]
    a = anim["guid"]
    nr.frame(b, a, "WLF CLAN", "OVERVIEW", tabs_labels=TABS_SHOWN, active_tab=0, wk=(1, 1, 0), prompts=4)
    b.text("ldTx", a, b.tl(nr.L0, 900, nr.R1 - nr.L0, 200), "", nr.pt(26), nr.GREY, align=1, tracking=3, multiline=1, visible=0)

    # ---------------------------------------------------------------- OVERVIEW
    ov = b.group("ov", a, b.tl(0, 0, 3840, 2160))["guid"]
    _sec(b, ov, "ovSt", nr.L0, OV_L1, OV_ST_Y, "STATUS UPDATES", "SINCE YOU LAST LOOKED")
    for i in range(NST):
        g = nr.plain_tile(b, ov, f"stRow{i}", nr.L0 + i * OV_ST_DX, OV_ST_T, OV_ST_W, OV_ST_H)
        portrait(b, g, f"stPt{i}", 28, 16, 284, 240)
        b.text(f"stName{i}", g, nr.lm(24, 276, OV_ST_W - 40, 56), "", nr.pt(20), nr.GREY, tracking=2)
        nr.dot(b, g, f"stNew{i}", OV_ST_W - 32, 36, visible=0)
    nr.focus_frame(b, ov, "ovFo")
    _sec(b, ov, "ovSu", nr.L0, OV_L1, OV_SU_Y, "SUPPLIES")
    b.text("ovLastLb", ov, nr.lm(OV_L1 - 1400, OV_SU_Y - 28, 1100, 56, right=1), "", nr.pt(20), nr.GREY, align=2, tracking=3)
    b.text("ovLast", ov, nr.lm(OV_L1 - 400, OV_SU_Y - 40, 400, 80, right=1), "", nr.pt(34), nr.WHITE, align=2, tracking=2)
    b.text("ovSupNone", ov, nr.lm(nr.L0, OV_SU_T + 40, 2200, 60), "", nr.pt(20), nr.GREY, tracking=3)
    for k in range(NTILE):
        g = nr.plain_tile(b, ov, f"tlRow{k}", nr.L0 + k * OV_ST_DX, OV_SU_T, OV_SU_W, OV_SU_H)
        b.image(f"tlIc{k}", g, b.tl(28, 28, 88, 96), "streaming/t2r/icons/c13-food.png", nr.WHITE, 220, scaleMode="StretchAspect")
        b.text(f"tlLb{k}", g, nr.lm(140, 28, OV_SU_W - 150, 44), "", nr.pt(16), nr.GREY, tracking=3)
        b.text(f"tlNum{k}", g, nr.lm(140, 76, OV_SU_W - 150, 76), "", nr.pt(34), nr.WHITE, tracking=1)
        nr.bar(b, g, f"tlBar{k}", 28, OV_SU_W - 28, 210, h=6)
        b.text(f"tlDays{k}", g, nr.lm(28, 232, OV_SU_W - 40, 48), "", nr.pt(17), nr.GREY, tracking=2)
    _sec(b, ov, "ovCa", nr.L0, OV_L1, OV_CA_Y, "CAMP")
    b.text("moLb", ov, nr.lm(nr.L0, MO_Y - 28, 380, 56), "CAMP MORALE", nr.pt(20), nr.GREY, tracking=3)
    nr.bar(b, ov, "mo", MO_X0, MO_X1, MO_Y - 4, h=8, ticks=5)
    b.rect("moPin", ov, b.tl(MO_X1 - 3, MO_Y - 22, 6, 44), nr.WHITE, 255)
    b.text("moWord", ov, nr.lm(MO_X1 + 60, MO_Y - 36, 700, 72), "", nr.pt(24), nr.WHITE, tracking=3)
    for k, lab in enumerate(("CAMPAIGNS COMPLETED", "CLANS LOST", "LARGEST CLAN", "YOUR RANK")):      # (YOUR RANK: the 2013 rank = weeks survived in total, was the header's line)
        x = nr.L0 + k * 558
        b.text(f"ovCs{k}Lb", ov, nr.lm(x, 1612 - 26, 540, 52), lab, nr.pt(18), nr.GREY, tracking=3)
        b.text(f"ovCs{k}", ov, nr.lm(x, 1680 - 36, 540, 72), "", nr.pt(30), nr.WHITE, tracking=1)
    od = b.group("ovDt", ov, b.tl(0, 0, 3840, 2160))["guid"]
    _sec(b, od, "ovDs", OV_R0, nr.R1, OV_ST_Y, "")
    portrait(b, od, "ovDt", OV_R0, 512, 500, 448)
    b.text("ovDtRole", od, nr.lm(OV_R0 + 560, 580 - 26, 620, 52), "", nr.pt(20), nr.GREY, tracking=3)
    b.text("ovDtName", od, nr.lm(OV_R0 + 560, 660 - 44, 620, 88), "", nr.pt(42), nr.WHITE, tracking=2)
    b.image("ovDtIc", od, b.tl(OV_R0 + 560, 740, 40, 64), "streaming/t2r/icons/c13-person.png", nr.WHITE, 230, scaleMode="StretchAspect", visible=0)
    b.text("ovDtWord", od, nr.lm(OV_R0 + 624, 772 - 34, 560, 68), "", nr.pt(22), nr.WHITE, tracking=3)
    nr.dot(b, od, "ovDtNew", OV_R0 + 576, 876, visible=0)
    b.text("ovDtNewTx", od, nr.lm(OV_R0 + 608, 876 - 28, 300, 56), "NEW", nr.pt(20), nr.ACC, tracking=3, visible=0)
    b.text("ovDtLine", od, b.tl(OV_R0, 1004, nr.R1 - OV_R0, 140), "", nr.pt(24), nr.WHITE, multiline=1, valign=0, tracking=1)
    nr.chip(b, od, "ovDtRd", OV_R0, 1210, "READ IN THE JOURNAL")
    _sec(b, ov, "ovRc", OV_R0, nr.R1, OV_REC_Y, "RECENTLY IN CAMP")
    for i in range(NREC):
        y = OV_REC_T + OV_REC_DY * i
        b.text(f"ovRecDay{i}", ov, nr.lm(OV_R0, y - 26, 190, 52), "", nr.pt(20), nr.GREY, tracking=3)
        b.text(f"ovRecTx{i}", ov, nr.lm(OV_R0 + 200, y - 30, nr.R1 - OV_R0 - 200, 60), "", nr.pt(26), nr.WHITE, tracking=1)
        b.rect(f"ovRecLn{i}", ov, b.tl(OV_R0, y + 50, nr.R1 - OV_R0, nr.HAIR), nr.WHITE, 30)

    # ---------------------------------------------------------------- SURVIVORS: a row per role, 7 tiles visible per row, 3 rows visible
    sv = b.group("sv", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    b.text("svTitle", sv, nr.lm(nr.L0, OV_ST_Y - 30, 1200, 60), "SURVIVORS", nr.pt(26), nr.WHITE, tracking=3)
    b.text("svCount", sv, nr.lm(nr.L0 + 380, OV_ST_Y - 30, 400, 60), "", nr.pt(26), nr.GREY, tracking=3)
    for r in range(SV_ROWS):
        rg = b.group(f"svR{r}", sv, b.tl(0, SV_RY0 + r * SV_RDY, 3840, SV_RDY))["guid"]       # (clan13.c shows / hides a row; the rows never move)
        _sec(b, rg, f"svS{r}", nr.L0, SV_L1, 0, "GUARDS", "5")
        for c in range(SV_COLS):
            g = nr.plain_tile(b, rg, f"sv{r}_{c}", nr.L0 + c * SV_TDX, SV_TOP, SV_TW, SV_TH)
            portrait(b, g, f"sv{r}_{c}P", 16, 8, SV_TW - 32, SV_TH - 20)
            b.rect(f"sv{r}_{c}Sb", g, b.tl(0, SV_TH - 8, SV_TW, 8), nr.WHITE, 230, visible=0)
            b.text(f"sv{r}_{c}N", g, nr.lm(4, SV_TH + 18, SV_TW + 20, 52), "", nr.pt(19), nr.GREY, tracking=2)
            b.text(f"sv{r}_{c}W", g, nr.lm(4, SV_TH + 66, SV_TW + 20, 40), "", nr.pt(15), nr.GREY, tracking=2)
            nr.dot(b, g, f"sv{r}_{c}D", SV_TW - 28, 28, visible=0)
    nr.focus_frame(b, sv, "svFo")
    nr.scroll_v(b, sv, "svSb", SV_SB_X, SV_SB_Y0, SV_SB_Y1, 0.0, 0.5)
    b.text("svFoot", sv, nr.lm(nr.L0, 1880 - 24, 1200, 48), "", nr.pt(17), nr.GREY, tracking=3)
    sd = b.group("svDt", sv, b.tl(0, 0, 3840, 2160))["guid"]
    _sec(b, sd, "svDs", SV_R0, nr.R1, OV_ST_Y, "")
    portrait(b, sd, "svDt", SV_R0, 512, 460, 428)
    b.text("svDtRole", sd, nr.lm(SV_R0 + 512, 592 - 26, 600, 52), "", nr.pt(20), nr.GREY, tracking=3)
    b.text("svDtName", sd, nr.lm(SV_R0 + 512, 680 - 44, 600, 88), "", nr.pt(42), nr.WHITE, tracking=2)
    b.text("svDtSub", sd, nr.lm(SV_R0 + 512, 776 - 30, 600, 60), "", nr.pt(22), nr.WHITE, tracking=3)
    b.text("svDtTag", sd, b.tl(SV_R0, 1004, nr.R1 - SV_R0, 180), "", nr.pt(24), nr.WHITE, multiline=1, valign=0, tracking=1)
    _sec(b, sd, "svDc", SV_R0, nr.R1, 1232, "CLOSE TO")
    portrait(b, sd, "svDtB", SV_R0, 1278, 164, 164)
    b.text("svDtBond", sd, nr.lm(SV_R0 + 200, 1324 - 30, 900, 60), "", nr.pt(28), nr.WHITE, tracking=2)
    nr.chip(b, sd, "svDtBt", SV_R0 + 200, 1400, "FAMILY", style="grey", pts=nr.pt(18))
    _sec(b, sd, "svDl", SV_R0, nr.R1, 1560, "LATELY")
    b.text("svDtLately", sd, b.tl(SV_R0, 1604, nr.R1 - SV_R0, 240), "", nr.pt(24), nr.WHITE, multiline=1, valign=0, tracking=1)

    # ---------------------------------------------------------------- RAIDS: one raid per row, newest first, RD_NROW visible; the focused raid on the right
    rd = b.group("rds", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    b.text("rdTitle", rd, nr.lm(nr.L0, RD_HEAD - 30, 600, 60), "RAIDS", nr.pt(26), nr.WHITE, tracking=3)
    b.text("rdHint", rd, nr.lm(RD_L1 - 1400, RD_HEAD - 22, 1400, 44, right=1), "", nr.pt(15), nr.GREY, align=2, tracking=3)    # replays on this PC / the empty list's line
    rw, c = RD_L1 - nr.L0, RD_RH / 2                       # every block of a row is centred on the row's middle c
    xr = rw - RD_IN
    for v in range(RD_NROW):
        g = nr.plain_tile(b, rd, f"rdL{v}", nr.L0, RD_TOP + v * (RD_RH + RD_RG), rw, RD_RH)
        b.image(f"rdL{v}Map", g, b.fill(), RD_ART % ("rds", "shipyard"), nr.WHITE, 190)      # the map with its shade baked in (make_icons.clan13_raid_art); hidden for a map without one
        b.text(f"rdL{v}Wk", g, nr.lm(RD_IN, c - 56 - 22, 900, 44), "", nr.pt(16), nr.GREY, tracking=3)
        b.text(f"rdL{v}M", g, nr.lm(RD_IN, c - 36, 1000, 72), "", nr.pt(26), nr.WHITE, tracking=2)
        b.text(f"rdL{v}Res", g, nr.lm(RD_IN, c + 56 - 22, 1000, 44), "", nr.pt(16), nr.GREY, tracking=3)      # WON / LOST / LEFT EARLY in colour (+ the mode when the replay says it)
        b.text(f"rdL{v}SL", g, nr.lm(xr - RD_ROW_BW, c - 22 - 22, 300, 44), "SUPPLIES", nr.pt(16), nr.GREY, tracking=3)
        b.text(f"rdL{v}N", g, nr.lm(xr - 400, c - 22 - 36, 400, 72, right=1), "", nr.pt(26), nr.WHITE, align=2, tracking=2)
        nr.bar(b, g, f"rdL{v}B", xr - RD_ROW_BW, xr, c + 28, h=6)
        b.rect(f"rdL{v}K", g, b.tl(xr - RD_ROW_BW / 1.6 - 1, c + 18, 3, 26), nr.WHITE, 255)      # the need tick (clan13.c moves it)
        b.image(f"rdL{v}Rp", g, b.tl(xr - RD_ROW_BW - RD_IN - 56, c - 21, 56, 42), "streaming/t2r/icons/c13-film.png", nr.WHITE, 230, visible=0)    # this PC holds the replay
        nr.dot(b, g, f"rdL{v}D", rw - 28, 28, visible=0)                                    # NEW
    nr.focus_frame(b, rd, "rdFo")
    nr.scroll_v(b, rd, "rdSb", RD_SB_X, RD_TOP, RD_BOT, 0.0, 0.5)
    dd = b.group("rdDt", rd, b.tl(0, 0, 3840, 2160))["guid"]
    _sec(b, dd, "rdDs", RD_R0, nr.R1, RD_HEAD, "THE RAID", "WEEK 1  |  DAY 1")
    hw, bc = nr.R1 - RD_R0, RD_HERO_H - RD_IN - RD_BTN_H / 2      # bc: the middle of the button = the middle of the name + mode block
    h = b.group("rdH", dd, b.tl(RD_R0, RD_TOP, hw, RD_HERO_H))["guid"]
    b.rect("rdHBg", h, b.fill(), nr.TILE, 255)
    b.image("rdHMap", h, b.fill(), RD_ART % ("rdh", "shipyard"), nr.WHITE, 255)          # a dark top and foot baked in
    ch = nr.pt(18) * 1.05 + 14                              # the result chip: a band texture (green c13-band1 / red c13-band3, the ext swaps it: gui2 colours are fixed per widget)
    b.image("rdHRsBg", h, nr.lpiv(hw - RD_IN - 200, RD_IN, nr.CHIP_W0, ch), BAND_IMG % 1, nr.WHITE, 255)
    b.text("rdHRsTx", h, nr.lm(hw - RD_IN - 200 + 16, RD_IN, 1100, ch), "WON", nr.pt(18), nr.INK, tracking=1)
    b.text("rdHM", h, nr.lm(RD_IN - 4, bc - 34 - 60, 1100, 120), "", nr.pt(60), nr.WHITE, tracking=4)
    b.text("rdHMd", h, nr.lm(RD_IN, bc + 52 - 26, 1100, 52), "", nr.pt(22), nr.GREY, tracking=3)
    bt = b.group("rdHB", h, b.tl(hw - RD_IN - RD_BTN_W, bc - RD_BTN_H / 2, RD_BTN_W, RD_BTN_H))["guid"]      # WATCH REPLAY: hover / focus = white box, dark label
    b.rect("rdHBBg", bt, b.fill(), 0xFF141414, 220)
    b.rect("rdHBLit", bt, b.fill(), 0xFFEBEBEB, 255, visible=0)                         # lit (hover / focus): the white box over the dark one
    b.image("rdHBIc", bt, b.tl(0, (RD_BTN_H - 52) / 2, 52, 52), "streaming/t2r/icons/c13-play.png", nr.WHITE, 255)    # c13-play-ink when lit
    b.text("rdHBTx", bt, nr.lm(80, RD_BTN_H / 2 - 30, 420, 60), "WATCH REPLAY", nr.pt(26), nr.WHITE, tracking=3)
    b.text("rdHBMt", h, nr.lm(hw - RD_IN - 1300, bc - RD_BTN_H / 2 - 34 - 22, 1300, 44, right=1), "", nr.pt(15), nr.WHITE, align=2, tracking=3)
    b.text("rdHNo", h, nr.lm(hw - RD_IN - 1000, bc + 52 - 26, 1000, 52, right=1), "NO REPLAY ON THIS PC", nr.pt(22), nr.GREY, align=2, tracking=3, visible=0)
    _sec(b, dd, "rdSp", RD_R0, nr.R1, RD_SUP_Y, "SUPPLIES BROUGHT HOME")
    sy = RD_SUP_Y + RD_GAP + 40                             # the big number's middle
    b.text("rdDtBig", dd, nr.lm(RD_R0 - 4, sy - 60, 400, 120), "", nr.pt(60), nr.WHITE, tracking=1)
    b.text("rdDtOf", dd, nr.lm(RD_R0 + 112, sy + 8 - 26, 1000, 52), "", nr.pt(22), nr.GREY, tracking=3)
    nr.chip(b, dd, "rdVd", nr.R1 - 300, sy, "SHORT BY 3", style="grey", pts=nr.pt(20))
    colw = (hw - 96) / 2
    for k in range(NBAR):
        cx, cy = RD_R0 + (k % 2) * (colw + 96), sy + 108 + (k // 2) * 90
        b.image(f"rdBIc{k}", dd, b.tl(cx, cy - 28, 48, 56), "streaming/t2r/icons/c13-food.png", nr.WHITE, 220, scaleMode="StretchAspect")
        b.text(f"rdBLb{k}", dd, nr.lm(cx + 72, cy - 12 - 22, 400, 44), "", nr.pt(15), nr.GREY, tracking=3)
        b.text(f"rdBNum{k}", dd, nr.lm(cx + colw - 300, cy - 12 - 27, 300, 54, right=1), "", nr.pt(18), nr.WHITE, align=2, tracking=2)
        nr.bar(b, dd, f"rdB{k}", cx + 72, cx + colw, cy + 20, h=6)
        b.rect(f"rdBNeed{k}", dd, b.tl(cx + colw - 2, cy + 10, 3, 26), nr.WHITE, 255)
    _sec(b, dd, "rdLs", RD_R0, nr.R1, RD_LT_Y - RD_GAP, "BROUGHT HOME")
    lw = (hw - 24) / 2
    for k in range(NLOOT):
        g = nr.plain_tile(b, dd, f"ltRow{k}", RD_R0 + (k % 2) * (lw + 24), RD_LT_Y + (k // 2) * (RD_LT_H + RD_LT_G), lw, RD_LT_H)
        b.image(f"ltIc{k}", g, b.tl(RD_IN - 8, (RD_LT_H - 80) / 2, 64, 80), "streaming/t2r/icons/c13-keepsake.png", nr.WHITE, 220, scaleMode="StretchAspect")
        b.text(f"ltQty{k}", g, nr.lm(RD_IN + 88, RD_LT_H / 2 - 22 - 30, 400, 60), "", nr.pt(22), nr.WHITE, tracking=1)
        b.text(f"ltNm{k}", g, nr.lm(RD_IN + 88, RD_LT_H / 2 + 24 - 22, lw - 150, 44), "", nr.pt(15), nr.GREY, tracking=1)
        nr.dot(b, g, f"ltNew{k}", lw - 28, 28, visible=0)

    # ---------------------------------------------------------------- JOURNAL: a row per week (newest first), its day tiles; 3 rows visible
    jr = b.group("jrn", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    for r in range(JR_ROWS):
        rg = b.group(f"jrR{r}", jr, b.tl(0, JR_RY0 + r * JR_RDY, 3840, JR_RDY))["guid"]
        _sec(b, rg, f"jrS{r}", nr.L0, JR_L1, 0, "WEEK 2", "4 | 3  WON | LOST")
        for c in range(JR_COLS):
            g = nr.plain_tile(b, rg, f"jd{r}_{c}", nr.L0 + c * JR_TDX, JR_TOP, JR_TW, JR_TH)
            b.text(f"jd{r}_{c}Dy", g, nr.lm(24, 52 - 24, JR_TW - 40, 48), "", nr.pt(17), nr.GREY, tracking=3)
            nr.dot(b, g, f"jd{r}_{c}D", JR_TW - 30, 52, visible=0)
            b.text(f"jd{r}_{c}M", g, nr.lm(24, 164 - 26, JR_TW - 40, 52), "", nr.pt(15), nr.GREY, tracking=2)
            b.text(f"jd{r}_{c}W", g, nr.lm(24, 236 - 30, JR_TW - 40, 60), "", nr.pt(20), nr.GREY, tracking=3)
            b.rect(f"jd{r}_{c}B", g, b.tl(24, 300, JR_TW - 48, 6), nr.WHITE, 230)
    nr.focus_frame(b, jr, "jrFo")
    nr.scroll_v(b, jr, "jrSb", JR_SB_X, JR_RY0, 1860, 0.0, 0.5)
    # 12-08 (user): the journal is ONE book; this tab is its index. No lore text here: THE JOURNAL card (READ THE JOURNAL opens the 3D book, re/journal-mp-plan-1208.md,
    # at the newest unread entry, else where the player left it; the book has its own DAYS list) + the focused day's facts (headline, raid, survivors).
    jt = b.group("jtPane", jr, b.tl(0, 0, 3840, 2160))["guid"]
    JW = nr.R1 - JR_R0
    _sec(b, jt, "jbS", JR_R0, nr.R1, JR_RY0, "THE JOURNAL")
    hb = nr.plain_tile(b, jt, "jbT", JR_R0, JT_HERO_Y, JW, JT_HERO_H)
    b.image("jbIc", hb, b.tl(48, 116 - 60, 120, 120), "streaming/t2r/icons/c13-journal.png", nr.WHITE, 230, scaleMode="StretchAspect")
    b.text("jbDays", hb, nr.lm(200, 92 - 34, JW - 240, 68), "", nr.pt(30), nr.WHITE, tracking=2)
    b.text("jbLast", hb, nr.lm(200, 150 - 24, JW - 240, 48), "", nr.pt(18), nr.GREY, tracking=3)
    bj = b.group("jtB", hb, b.tl(48, JT_BTN_Y, JW - 96, JT_BTN_H))["guid"]       # a boxed key prompt, big: the key glyph + READ THE JOURNAL, centred as one block
    b.rect("jtBBg", bj, b.fill(), 0xFF141414, 220)
    for sd, bx in (("T", b.tl(0, 0, JW - 96, 4)), ("B", b.tl(0, JT_BTN_H - 4, JW - 96, 4)), ("L", b.tl(0, 0, 4, JT_BTN_H)), ("R", b.tl(JW - 96 - 4, 0, 4, JT_BTN_H))):
        b.rect("jtB" + sd, bj, bx, nr.WHITE, 70)
    b.image("jtBKg", bj, b.tl(0, (JT_BTN_H - 64) / 2, 64, 64), "menu:select", 0xFFFFFFFF)
    b.text("jtBTx", bj, nr.lm(90, JT_BTN_H / 2 - 32, 900, 64), "READ THE JOURNAL", nr.pt(28), nr.WHITE, tracking=4)
    _sec(b, jt, "jtS", JR_R0, nr.R1, JT_DAY_Y, "")
    b.text("jtTitle", jt, nr.lm(JR_R0, JT_DAY_Y + 96 - 50, JW, 100), "", nr.pt(38), nr.WHITE, tracking=2)
    rt = nr.plain_tile(b, jt, "jrd", JR_R0, JT_RAID_Y, JW, JT_RAID_H)          # RAID: [map icon] RAID / map ... RESULT / WON ... SUPPLIES / brought | needed
    cy = JT_RAID_H / 2.0
    b.image("jrdIc", rt, b.tl(48, cy - 44, 88, 88), "streaming/t2r/icons/c13-map.png", nr.WHITE, 220, scaleMode="StretchAspect")
    b.text("jrdLb", rt, nr.lm(168, cy - 36 - 24, 600, 48), "RAID", nr.pt(16), nr.GREY, tracking=3)
    b.text("jrdV", rt, nr.lm(168, cy + 20 - 38, 640, 76), "", nr.pt(34), nr.WHITE, tracking=1)
    for j, lab in enumerate(("RESULT", "SUPPLIES")):
        xr = JW - 48 - (1 - j) * 340
        b.text(f"jrd{j}L", rt, nr.lm(xr - 320, cy - 36 - 24, 320, 48, right=1), lab, nr.pt(16), nr.GREY, align=2, tracking=3)
        b.text(f"jrd{j}V", rt, nr.lm(xr - 320, cy + 20 - 38, 320, 76, right=1), "", nr.pt(34), nr.WHITE, align=2, tracking=1)
    sw = (JW - 3 * 32) / 4.0
    for k, (lab, ic) in enumerate(JT_SURV):                       # the camp that night: an icon, the figure, the label, centred in the tile
        g = nr.plain_tile(b, jt, f"jsv{k}", JR_R0 + k * (sw + 32), JT_SURV_Y, sw, JT_SURV_H)
        b.image(f"jsv{k}Ic", g, b.tl((sw - 80) / 2, JT_SURV_H / 2 - 118, 80, 80), "streaming/t2r/icons/%s.png" % ic, nr.WHITE, 220, scaleMode="StretchAspect")
        b.text(f"jsv{k}V", g, nr.lm(0, JT_SURV_H / 2 + 36 - 40, sw, 80), "", nr.pt(40), nr.WHITE, align=1, tracking=1)
        b.text(f"jsv{k}L", g, nr.lm(0, JT_SURV_H / 2 + 104 - 22, sw, 44), lab, nr.pt(16), nr.GREY, align=1, tracking=3)

    # ---------------------------------------------------------------- MISSIONS
    ms = b.group("ms", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    b.text("msTitle", ms, nr.lm(nr.L0, 464 - 30, 1400, 60), "", nr.pt(26), nr.GREY, tracking=3)
    b.text("msSub", ms, nr.lm(nr.L0 + 700, 464 - 26, 1700, 52), "", nr.pt(18), nr.GREY, tracking=3)
    for i in range(NMS):
        g = nr.plain_tile(b, ms, f"msRow{i}", nr.L0, MS_PICK_Y0 + i * MS_PICK_DY, MS_PICK_W, MS_PICK_H)
        b.text(f"msNm{i}", g, nr.lm(36, MS_PICK_H / 2 - 30, 1200, 60), "", nr.pt(26), nr.GREY, tracking=2)
        b.text(f"msRp{i}", g, nr.lm(MS_PICK_W - 436, MS_PICK_H / 2 - 22, 400, 44, right=1), "", nr.pt(17), nr.GREY, align=2, tracking=3)
    for k, y in enumerate((1660, 1724, 1800)):
        b.text(("msRep", "msRep2", "msStatus")[k], ms, nr.lm(nr.L0, y - 26, MS_PICK_W, 52), "", nr.pt(18), nr.GREY if k < 2 else nr.WHITE, tracking=3)
    ld = b.group("msLad", ms, b.tl(0, 0, 3840, 2160))["guid"]            # the 3 tiers (clan13.c moves the group to the right column for the pick list)
    for k in range(3):
        y = MS_LY0 + k * MS_LDY
        if k < 2:
            b.rect(f"msLk{k}", ld, b.tl(MS_LX + MS_PW / 2 - nr.HAIR / 2, y + MS_PH, nr.HAIR, MS_LDY - MS_PH), nr.WHITE, 90)
        b.rect(f"msPl{k}", ld, b.tl(MS_LX, y, MS_PW, MS_PH), nr.TILE, TILE_DIM)
        b.image(f"msPi{k}", ld, b.ctr(MS_LX + MS_PW / 2, y + MS_PH / 2, 112, 112), "streaming/t2r/icons/c13-ms-lock.png", nr.WHITE, 230, scaleMode="StretchAspect")
        b.text(f"msTl{k}", ld, nr.lm(MS_TX, y + 28 - 22, 600, 44), f"TIER {k + 1}", nr.pt(18), nr.GREY, tracking=3)
        b.text(f"msTg{k}", ld, nr.lm(MS_TX1 - 600, y + 28 - 22, 600, 44, right=1), "", nr.pt(18), nr.GREY, align=2, tracking=3)
        b.text(f"msGo{k}", ld, nr.lm(MS_TX, y + 92 - 36, 900, 72), "", nr.pt(30), nr.GREY, tracking=2)
        b.text(f"msCn{k}", ld, nr.lm(MS_TX1 - 500, y + 92 - 34, 500, 68, right=1), "", nr.pt(28), nr.GREY, align=2, tracking=2)
        b.text(f"msUl{k}", ld, nr.lm(MS_TX, y + 184 - 28, 260, 56), "Unlocks:", nr.pt(22), nr.GREY)
        for q in range(2):
            nr.chip(b, ld, f"msC{q}_{k}", MS_TX + 200 + q * 300, y + 184 - 27, "+1 SURVIVOR", style="grey")
        nr.bar(b, ld, f"msB{k}", MS_TX, MS_TX1, y + 250, h=6)
    nr.focus_frame(b, ld, "msFo")
    pg = b.group("msPrg", ms, b.tl(0, 0, 3840, 2160), visible=0)["guid"]  # the running mission's column (the pick list's detail reuses icon / name / line)
    b.image("msRunIc", ms, b.tl(MS_R0, 500, 420, 420), "streaming/t2r/icons/skill-damage-marker.png", nr.WHITE, 230, scaleMode="StretchAspect")
    b.text("msRunNm", ms, nr.lm(MS_R0 + 500, 600 - 50, 1180, 100), "", nr.pt(46), nr.WHITE, tracking=3)
    b.text("msPrgDay", ms, b.tl(MS_R0 + 500, 680, 1180, 140), "", nr.pt(20), nr.GREY, multiline=1, valign=0, tracking=3)
    b.text("msRunMatchLb", pg, nr.lm(MS_R0, 1020 - 24, 200, 48), "MATCH", nr.pt(18), nr.GREY, tracking=3)
    b.text("msRunMatch", pg, nr.lm(MS_R0 + 180, 1020 - 30, 240, 60), "", nr.pt(26), nr.WHITE, tracking=2)
    for k in range(3):
        b.image(f"msRunPip{k}", pg, b.tl(MS_R0 + 440 + 80 * k, 996, 48, 48), "streaming/t2r/icons/c13-ms-pip0.png", nr.WHITE, 255, scaleMode="StretchAspect")
    b.text("msPrgNum", pg, nr.lm(MS_R0, 1200 - 90, 500, 180), "", nr.pt(90), nr.WHITE, tracking=1)
    b.text("msPrgLb", pg, nr.lm(MS_R0 + 140, 1224 - 30, 900, 60), "", nr.pt(22), nr.GREY, tracking=3)
    nr.bar(b, pg, "msBar", MS_BAR_X0, MS_BAR_X1, MS_BAR_Y - 4, h=8)
    for k in range(3):
        b.rect(f"msTk{k}", pg, b.tl(MS_BAR_X1 - 2, MS_BAR_Y - 16, 4, 48), nr.WHITE, 255)
        b.text(f"msTkLb{k}", pg, b.tl(MS_BAR_X1 - 100, MS_BAR_Y + 48, 200, 48), "", nr.pt(18), nr.GREY, align=1, tracking=2)
    b.text("msFoot", pg, nr.lm(MS_R0, 1600 - 24, 1680, 48), "", nr.pt(18), nr.GREY, tracking=3)

    # ---------------------------------------------------------------- icon / portrait residency (the engine streams a texture in when a widget first shows it)
    pre = b.group("pre", a, b.tl(0, 0, 3, 3))["guid"]
    for i in range(32):
        b.image(f"pre{i}", pre, b.tl(0, 0, 3, 3), "streaming/t2r/icons/c13-food.png", 0xFFFFFFFF, 255)
    w = {k: copy.deepcopy(v) for k, v in main.items() if k != "items"}
    w["items"] = b.items
    return w


STATS_PAGE = "clan13x"
XP_NROW = 12                                            # the row pool = C13_NX
XP_X0, XP_X1 = nr.L0, nr.R1
XP_RH, XP_PITCH = 104, 112                              # a row: height, pitch (up to 8 players; clan13.c squeezes to 76 / 80 above that)
XP_HD_Y = 480                                           # the column heads
XP_SEC_Y = 560                                          # the design position of a team's section row (US); THE ENEMY's is moved down by the client
XP_R0 = 660                                             # the design position of the first player row
XP_NAME_X, XP_AW_X = 171, 1000                          # row-relative: the name (after the rank badge: rank_badge_widgets.reserved(40, 104)), the award word
XP_COL_R = (1980, 2260, 2540, 2820, 3100)               # right edges (row-relative) of DOWNS EXECUTIONS REVIVES HEADSHOTS DEATHS; PARTS follows at the row end
XP_HEADS = ("DOWNS", "EXECUTIONS", "REVIVES", "HEADSHOTS", "DEATHS")
XP_COL_W = 260


def build_stats_page(main):
    """to1/clan13x: PLAYER STATS of one raid / the post-match scoreboard, pushed over to1/clan13 by clan13.c; the clan frame (breadcrumb, week block, boxed prompts), the
    US / THE ENEMY sections as row headers (title, rule, MATCH WON / LOST + the team totals), the players as tile rows."""
    t, root0, anim0 = _templates(main)
    b = Builder(t)
    root = copy.deepcopy(root0); root.update(guid=t2guid.guid())
    anim = copy.deepcopy(anim0); anim.update(guid=t2guid.guid(), parent=root["guid"])
    b.items += [root, anim]
    a = anim["guid"]
    nr.frame(b, a, "WLF CLAN", "PLAYER STATS", tabs_labels=None, wk=(1, 1, 0), prompts=2)
    xp = b.group("mst2", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    b.text("xpSub", xp, nr.lm(nr.L0, 290 - 28, 2400, 56), "", nr.pt(20), nr.GREY, tracking=3)
    hh = b.group("xpHead", xp, b.tl(0, 0, 3840, 2160))["guid"]
    b.text("xpChPl", hh, nr.lm(XP_X0 + XP_NAME_X, XP_HD_Y - 22, 600, 44), "PLAYER", nr.pt(15), nr.GREY, tracking=3)
    b.text("xpChAw", hh, nr.lm(XP_X0 + XP_AW_X, XP_HD_Y - 22, 600, 44), "AWARD", nr.pt(15), nr.GREY, tracking=3)
    for k, lb in enumerate(XP_HEADS):
        b.text("xpCh%d" % k, hh, nr.lm(XP_X0 + XP_COL_R[k] - XP_COL_W, XP_HD_Y - 22, XP_COL_W, 44, right=1), lb, nr.pt(15), nr.GREY, align=2, tracking=2)
    b.text("xpChP", hh, nr.lm(XP_X1 - XP_COL_W - 24, XP_HD_Y - 22, XP_COL_W, 44, right=1), "PARTS", nr.pt(15), nr.GREY, align=2, tracking=3)
    for sec, tx in enumerate(("US", "THE ENEMY")):
        hy = XP_SEC_Y
        sg = b.group("xpSec%d" % sec, xp, b.tl(0, 0, 3840, 2160), visible=0)["guid"]            # moved down as a whole by the client (y offset from the design)
        b.text("xpHd%d" % sec, sg, nr.lm(XP_X0, hy - 34, 900, 68), tx, nr.pt(26), nr.WHITE, tracking=3)
        b.text("xpTag%d" % sec, sg, nr.lm(XP_X0 + 300, hy - 24, 600, 48), "", nr.pt(18), nr.GREY, tracking=3)
        b.rect("xpRule%d" % sec, sg, nr.lpiv(XP_X0 + 900, hy - nr.HAIR / 2, nr.RULE_W0, nr.HAIR), nr.WHITE, 40)
        for k in range(5):
            b.text("xpT%d_%d" % (k, sec), sg, nr.lm(XP_X0 + XP_COL_R[k] - XP_COL_W, hy - 26, XP_COL_W, 52, right=1), "", nr.pt(22), nr.GREY, align=2, tracking=2)
        b.text("xpTP%d" % sec, sg, nr.lm(XP_X1 - XP_COL_W - 24, hy - 26, XP_COL_W, 52, right=1), "", nr.pt(22), nr.GREY, align=2, tracking=2)
    for i in range(XP_NROW):
        g = b.group("xpRow%d" % i, xp, b.tl(XP_X0, XP_R0 + i * XP_PITCH, XP_X1 - XP_X0, XP_RH), visible=0)["guid"]
        b.rect("xpBg%d" % i, g, b.tl(0, 0, XP_X1 - XP_X0, XP_RH), nr.TILE, TILE_DIM)
        b.rect("xpMe%d" % i, g, b.tl(0, 0, 6, XP_RH), nr.ACC, 255, visible=0)          # the own row: the accent edge (+ YOU in the accent)
        rank_badge_widgets.add_to_builder(b, g, "xpRk%d" % i, "xpRn%d" % i, 28, XP_RH // 2, 40, XP_RH)
        b.text("xpNm%d" % i, g, nr.lm(XP_NAME_X, XP_RH / 2 - 32, 740, 64), "", nr.pt(26), nr.WHITE, tracking=1)
        b.text("xpTg%d" % i, g, nr.lm(XP_NAME_X + 300, XP_RH / 2 - 20, 200, 40), "", nr.pt(16), nr.GREY, tracking=3)
        b.text("xpAw%d" % i, g, nr.lm(XP_AW_X, XP_RH / 2 - 20, 760, 40), "", nr.pt(16), nr.GREY, tracking=3)
        for k in range(5):
            b.text("xpV%d_%d" % (k, i), g, nr.lm(XP_COL_R[k] - XP_COL_W, XP_RH / 2 - 32, XP_COL_W, 64, right=1), "", nr.pt(26), nr.WHITE, align=2, tracking=2)
        b.text("xpP%d" % i, g, nr.lm(XP_X1 - XP_X0 - XP_COL_W - 24, XP_RH / 2 - 32, XP_COL_W, 64, right=1), "", nr.pt(26), nr.WHITE, align=2, tracking=2)
        b.text("xpPm%d" % i, g, nr.lm(XP_X1 - XP_X0 - XP_COL_W - 24, XP_RH / 2 - 42, XP_COL_W, 84, right=1), "", nr.pt(36), nr.WHITE, align=2, tracking=2, visible=0)
    b.text("xpEmpty", xp, b.tl(nr.L0, 900, nr.R1 - nr.L0, 200), "", nr.pt(26), nr.GREY, align=1, tracking=3, multiline=1, visible=0)
    w = {k: copy.deepcopy(v) for k, v in main.items() if k != "items"}
    w["items"] = b.items
    return w


def add_clan13_page(wdir):
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    json.dump(build_page(main), open(os.path.join(wdir, "to1", PAGE + ".widget.json"), "w", encoding="utf-8"), indent=4)
    json.dump(build_stats_page(main), open(os.path.join(wdir, "to1", STATS_PAGE + ".widget.json"), "w", encoding="utf-8"), indent=4)
    import clan13_profile                                    # CLAN > PROFILE (12-08): the player's lifetime record, its own page
    clan13_profile.add_profile_page(wdir)
    return 1


# ------------------------------------------------------------------ offline previews (filled like clan13.c fills them, from tools/clan_ingame.py output)
def _lines(text, kind):
    return [l.split("\t") for l in text.split("\n") if l.startswith(kind + "\t")]


def _est(t, pt):                       # gearup13.c gu_est
    return pt * sum(0.40 if c == " " else 0.62 if c.islower() or ord(c) > 127 else 0.80 for c in t)


def clip(src, boxw, pt, lines):
    """clan13.h cl13_clip: greedy word wrap with the estimated widths; at most `lines` lines, the cut ends in '...'."""
    boxw *= 0.88
    out, cur, n = [], "", 1
    for w in src.split():
        t = (cur + " " + w).strip()
        if cur and _est(t, pt) > boxw:
            if n >= lines:
                while cur and _est(cur + "...", pt) > boxw:
                    cur = cur.rsplit(" ", 1)[0] if " " in cur else ""
                out.append(cur.rstrip(" ,;") + "...")
                return " ".join(out)
            out.append(cur); n += 1; cur = w
        else:
            cur = t
    out.append(cur)
    return " ".join(out)


JD_TONE = {"": 0, "info": 0, "good": 1, "warn": 2, "bad": 3}
BR = chr(10)
BR2 = BR + BR


def wrap(src, boxw, pt, maxlines):
    """clan13.h cl13_wrap: greedy word wrap at 88 % of the box by the estimated widths; the lines are joined by a line break (the engine never wraps them again), a
    blank line in the source stays a blank line; at most `maxlines` lines, the cut ends in '...'. -> (text, lines used)."""
    boxw *= 0.88
    out = []
    for pi, para in enumerate(src.split(BR2)):
        if pi:
            out.append("")
        cur = ""
        for w in para.split():
            t = (cur + " " + w).strip()
            if cur and _est(t, pt) > boxw:
                out.append(cur); cur = w
            else:
                cur = t
        out.append(cur)
    if len(out) > maxlines:
        out = out[:maxlines]
        cur = out[-1]
        while cur and _est(cur + "...", pt) > boxw:
            cur = cur.rsplit(" ", 1)[0] if " " in cur else ""
        out[-1] = cur.rstrip(" ,;") + "..."
    return BR.join(out), len(out)


def jd_res(d):
    """A day row's right corner: MAP - WON / LOST - supplies / need (clan13.c cl13_jd_res)."""
    p = []
    if d[7]:
        p.append(d[7])
    if d[8] in ("0", "1"):
        p.append('<font color="#%s">%s</font>' % (("7CB494", "WON") if d[8] == "1" else ("FD6D51", "LOST")))
    if int(d[10]) > 0:
        p.append("%s / %s" % (d[9], d[10]))
    return "  -  ".join(p)


def jd_facts(d):
    """The two fact lines of the reading pane (clan13.c cl13_jd_facts)."""
    a = []
    if d[7]:
        a.append("RAID:  " + d[7] + ("" if d[8] not in ("0", "1") else '  <font color="#%s">%s</font>' % (("7CB494", "WON") if d[8] == "1" else ("FD6D51", "LOST"))))
    if int(d[10]) > 0:
        sup, need = int(d[9]), int(d[10])
        a.append('SUPPLIES:  <font color="#%s">%d / %d</font>' % ("7CB494" if sup >= need else "E0B04A" if (need - sup) * 3 < need else "FD6D51", sup, need))
    h, u, sk, dn = int(d[11]), int(d[12]), int(d[13]), int(d[14])
    b = ""
    if h >= 0:
        n = h + u + sk
        b = "%d SURVIVOR%s" % (n, "" if n == 1 else "S") + (" (%+d)" % dn if dn else "") + "      %d HEALTHY" % h
        b += '      <font color="#%s">%d HUNGRY</font>' % ("E0B04A" if u else "8D897B", u) + '      <font color="#%s">%d SICK</font>' % ("FD6D51" if sk else "8D897B", sk)
    return "      ".join(a), b


STCODE = {"healthy": 0, "hungry": 1, "sad": 2, "sick": 3, "dead": 4, "injured": 5, "recovered": 6, "new": 7, "depressed": 8, "shock": 9}
STTXT = {"healthy": "7FD07A", "hungry": "F0B429", "sad": "7FA8F5", "sick": "F2625A", "dead": "A9AFB8", "injured": "F29A4A", "recovered": "7FD07A", "new": "55C6E8",
         "shock": "DCE7F0", "depressed": "9DB0C4"}
STICON = {"hungry": "food", "sad": "person", "sick": "pills", "dead": "person", "injured": "bandage", "recovered": "medicine", "new": "person", "depressed": "person", "shock": "person"}
CODE2NAME = {"h": "healthy", "u": "hungry", "s": "sick", "d": "depressed", "k": "shock"}


# the picker's sample rows (clan13.c: the live missions of tools/clan.py MISSIONS + the weapon-execution offers; name, unit, completed times, the 3 goals)
MS_SAMPLE = [("Down Enemies", "Downs", 0, (3, 6, 9)), ("Executions", "Executions", 1, (4, 7, 12)), ("Revives", "Revives", 0, (2, 4, 6)), ("Headshots", "Headshots", 2, (6, 8, 10)),
             ("Mark Enemies", "Marks", 0, (7, 14, 21)), ("Variable Rifle Executions", "Executions", 0, (2, 3, 5)), ("Tactical Shotgun Executions", "Executions", 0, (2, 3, 5)),
             ("Semi-Auto Rifle Executions", "Executions", 3, (7, 9, 12))]


# the running view's sample missions: variant -> (name, unit, icon, goals, count, match, event kind 0 none / 1 survivors / 2 attack, completed before)
MS_RUN = {"running": ("Down Enemies", "Downs", "streaming/t2r/icons/skill-damage-marker.png", (9, 15, 20), 6, 2, 1, 0),
          "running-attack": ("Down Enemies", "Downs", "streaming/t2r/icons/skill-damage-marker.png", (9, 15, 20), 6, 2, 2, 0),
          "running-weapon": ("Variable Rifle Executions", "Executions", "hud/weapons/guns/rifle-vepr/vepr-scp.png", (5, 9, 12), 6, 2, 1, 1),
          "running-bow": ("Bow Executions", "Executions", "hud/weapons/guns/bow-ellie/bow.png", (3, 6, 9), 6, 2, 0, 0),
          "running-done": ("Headshots", "Headshots", "streaming/t2r/icons/skill-sharpshooter.png", (6, 8, 10), 11, 3, 1, 2)}
RUN_COL = ("E6E6E6", "8D897B", "7FD07A")                   # TEXT, DIM, green (the ext's <font color> runs)


def ms_run_demo(by, var):
    """clan13.c cl13_fill_ms_run, offline: the MISSIONS tab while a mission runs (layout A)."""
    name, unit, icon, goals, cnt, match, ek, rep = MS_RUN[var]
    u = unit.upper()

    def vis(n, on):
        by[n]["visible"] = 1 if on else 0

    def txt(n, t):
        by[n]["text"] = t

    def img(n, pth):
        by[n]["path"] = pth

    def fit(n, t):
        it = by[n]
        e = _est(t, it["pointSize"]); sc = min(1.0, 0.92 * it["rectSizeDelta.width"] / e) if e else 1.0
        it["text"] = t; it["pointSize"] = it["pointSize"] * max(sc, 0.6)

    def col(c, t):
        return f'<font color="#{c}">{t}</font>'
    top = goals[2]
    reached = sum(1 for g in goals if cnt >= g)
    vis("msTitle", True); txt("msTitle", "CURRENT MISSION"); txt("msSub", "")
    for i in range(NMS):
        vis(f"msRow{i}", False)
    vis("msDt", False); vis("msPrg", True)
    img("msRunIc", icon); fit("msRunNm", name.upper())
    if reached >= 3:
        txt("msPrgDay", col(RUN_COL[2], "COMPLETE"))
    else:
        txt("msPrgDay", {1: "NEW SURVIVORS - THE FURTHER YOU GET, THE MORE JOIN", 2: "ENEMY ATTACK - THE FURTHER YOU GET, THE FEWER YOU LOSE", 0: "THE FURTHER YOU GET, THE MORE BOOSTERS"}[ek])
    txt("msRunMatch", f"MATCH {match} OF 3")
    for k in range(3):
        img(f"msRunPip{k}", "streaming/t2r/icons/c13-ms-pip%d.png" % (1 if k + 1 < match else 2 if k + 1 == match else 0))
    txt("msPrgNum", str(cnt)); by["msPrgLb"]["pivotAs.x"] = BAR_L + _est(str(cnt), 104) + 36; txt("msPrgLb", u)
    by["msBar"]["rectSizeDelta.width"] = BAR_W2 * min(cnt, top) / top
    for k in range(3):
        x = BAR_L + BAR_W2 * goals[k] / top
        by[f"msTk{k}"]["pivotAs.x"] = x - 3; by[f"msTk{k}"]["color.a"] = 255 if cnt >= goals[k] else 120
        by[f"msTkLb{k}"]["pivotAs.x"] = x - 100; txt(f"msTkLb{k}", col(RUN_COL[0] if cnt >= goals[k] else RUN_COL[1], str(goals[k])))
    for k in range(3):
        st = 0 if k < reached else 1 if k == reached else 2
        dim = st == 2
        img(f"msRtSt{k}", "streaming/t2r/icons/c13-ms-" + ("check", "cur", "lock")[st] + ".png")
        vis(f"msRtEd{k}", st == 1)
        txt(f"msRtLb{k}", col(RUN_COL[1], f"TIER {k + 1}")); txt(f"msRtTog{k}", f"{goals[k] - cnt} TO GO" if st == 1 else "")
        fit(f"msRtGoal{k}", col(RUN_COL[1] if dim else RUN_COL[0], f"{goals[k]} {u}"))
        rew = []
        if ek == 2:
            rew.append(("streaming/t2r/icons/c13-ms-lose.png", f"{(40, 20, 10)[k]}%"))
        elif ek == 1:
            rew.append(("streaming/t2r/icons/c13-person.png", f"+{(1, 2, 2)[k]}"))
        rew.append(("streaming/t2r/icons/booster-ammo-start.png", f"x{(2, 2, 3)[k]}"))
        for q in range(2):
            vis(f"msRtI{q}_{k}", q < len(rew)); vis(f"msRtT{q}_{k}", q < len(rew))
            if q < len(rew):
                img(f"msRtI{q}_{k}", rew[q][0]); txt(f"msRtT{q}_{k}", col(RUN_COL[1] if dim else RUN_COL[0], rew[q][1]))
                by[f"msRtI{q}_{k}"]["color.a"] = 110 if dim else 255
    txt("msFoot", "NOTHING IS PAID BELOW TIER 1" + (f" - COMPLETED {rep} TIME{'S' if rep != 1 else ''} BEFORE: GOALS ARE HIGHER" if rep else ""))


def _vis(by, n, on):
    by[n]["visible"] = 1 if on else 0


def _fit(by, n, s, box=None):
    it = by[n]
    box = box or it["rectSizeDelta.width"]
    import re
    e = _est(re.sub("<[^>]*>", "", s), it["pointSize"]); sc = min(1.0, 0.92 * box / e) if e else 1.0
    if sc < 0.6 and "<" not in s:
        while len(s) > 3 and _est(s + "...", it["pointSize"] * 0.6) > 0.92 * box:
            s = s[:-1].rstrip()
        s += "..."
    it["text"] = s
    it["pointSize"] = it["pointSize"] * max(sc, 0.6)


def _grey(s):
    return '<font color="#8C8C8C">%s</font>' % s


def _tile(by, name, foc):
    by[name + "Bg"]["color.a"] = TILE_FOC if foc else TILE_DIM


def _pos(by, name):
    """absolute top-left of a tile group (its parents are full-screen groups at 0 or row groups at (0, y))."""
    it = by[name]
    x, y = it["pivotAs.x"], it["pivotAs.y"]
    par = next((p for p in by.values() if p.get("guid") == it.get("parent")), None)
    if par is not None and par.get("type") == "Group" and par["name"] not in ("anim-group",):
        y += par["pivotAs.y"] if par.get("pivotN.y", 0) == 0 else 0
    return x, y


def _chip(by, name, text, x=None, right=None):
    w = _est(text, by[name + "Tx"]["pointSize"]) * 1.06 + 32
    by[name + "Bg"]["rectSizeDelta.width"] = float(w)
    by[name + "Tx"]["text"] = text
    if right is not None:
        x = right - w
    if x is not None:
        by[name + "Bg"]["pivotAs.x"] = float(x)
        by[name + "Tx"]["pivotAs.x"] = float(x + 16)
    return w


def _sect(by, name, x0, x1, title, right=""):
    nr.demo_section(by, name, x0, x1, title, right)


def _rows_by_role(P):
    order, groups = [], {}
    for i, p in enumerate(P):
        if p[2] not in groups:
            order.append(p[2]); groups[p[2]] = []
        groups[p[2]].append(i)
    return [(r, groups[r]) for r in order]


def demo(page, tab, secs, ms=None, jfoc=None, rpl=None, rdfoc=0, rdbtn=False):
    """The page filled from the op 0xB7 texts (secs = {1..6: text}) the way clan13.c fills it; tab 0 overview .. 4 missions; the resting state (no tweens).
    RAIDS: rpl = {clan day: (mode, length "14:32", players, MB)} = the replays this PC holds (replay_local.h), rdfoc = the focused raid, rdbtn = WATCH REPLAY focused."""
    w = copy.deepcopy(page)
    by = {i["name"]: i for i in w["items"]}
    nr.demo_chips(by)
    vis = lambda n, on: _vis(by, n, on)
    txt = lambda n, s: by[n].__setitem__("text", s)
    img = lambda n, p: by[n].__setitem__("path", p)
    fit = lambda n, s, box=None: _fit(by, n, s, box)

    def pic(n, pid, show=True):
        a = (pid or "").split("/")
        if len(a) == 4:
            img(n + "Im", "streaming/t2r/icons/c13p-%s_%s.png" % (a[2], a[3]))
            vis(n + "Im", show)
        else:
            vis(n + "Im", False)

    def box(n, s, lines):
        it = by[n]
        it["text"] = clip(s, it["rectSizeDelta.width"], it["pointSize"], lines)
    H = _lines(secs[1], "H")[0]
    week, dow, mv, done = int(H[1]), int(H[2]), int(H[4]), int(H[8])
    nr.demo_header(by, "WLF CLAN" if H[3] == "W" else "SERAPHITE CLAN", TABS[tab])
    nr.demo_tabs(by, TABS_SHOWN, TABS_SHOWN.index(TABS[tab]))
    nr.demo_week(by, week, dow, done)
    for g, on in (("ov", tab == 0), ("sv", tab == 1), ("rds", tab == 2), ("jrn", tab == 3), ("ms", tab == 4)):
        vis(g, on)
    P, J, M = _lines(secs[1], "P"), _lines(secs[2], "J"), _lines(secs[3], "M")
    U, S = _lines(secs[4], "U"), _lines(secs[3], "S")
    prompts = [("menu:prev+menu:next", "TABS", True, "menu:prev"), ("menu:back", "BACK", True, "menu:back")]
    if tab == 0:
        foc = 0
        _sect(by, "ovSt", nr.L0, OV_L1, "STATUS UPDATES", "SINCE YOU LAST LOOKED" if U else "NOTHING NEW SINCE YOU LAST LOOKED")
        for i in range(NST):
            vis(f"stRow{i}", i < len(U))
            if i < len(U):
                u = U[i]
                _tile(by, f"stRow{i}", i == foc)
                pic(f"stPt{i}", u[5]); by[f"stPt{i}Im"]["color.a"] = 255 if i == foc else 150
                fit(f"stName{i}", u[1].upper() if i == foc else _grey(u[1].upper()))
                vis(f"stNew{i}", i < 2)
        if U:
            nr.demo_frame(by, "ovFo", nr.L0 + foc * OV_ST_DX, OV_ST_T, OV_ST_W, OV_ST_H)
            u = U[foc]
            _sect(by, "ovDs", OV_R0, nr.R1, f"{u[2]}  |  {u[1].upper()}")
            pic("ovDt", u[5]); txt("ovDtRole", u[2]); fit("ovDtName", u[1].upper())
            vis("ovDtIc", u[3] in STICON); img("ovDtIc", "streaming/t2r/icons/c13-" + STICON.get(u[3], "pills") + ".png"); txt("ovDtWord", u[4])
            vis("ovDtNew", foc < 2); vis("ovDtNewTx", foc < 2)
            box("ovDtLine", u[6], 3)
            _chip(by, "ovDtRd", "READ IN THE JOURNAL", x=OV_R0)
        vis("ovDt", bool(U))
        _sect(by, "ovSu", nr.L0, OV_L1 - 700 if S else OV_L1, "SUPPLIES")
        txt("ovSupNone", "" if S else "NO SUPPLIES BOOKED YET - THEY ARE COUNTED AFTER EACH RAID")
        txt("ovLastLb", "THE STOCK LASTS" if S else ""); txt("ovLast", f"{H[7]} DAYS" if S and int(H[7]) >= 0 else "")
        for k in range(NTILE):
            vis(f"tlRow{k}", k < len(S))
            if k < len(S):
                s = S[k]
                img(f"tlIc{k}", "streaming/t2r/icons/c13-" + ("food", "water", "medicine", "ammo", "materials")[k] + ".png")
                txt(f"tlLb{k}", s[1]); txt(f"tlNum{k}", s[2] if int(s[2]) else _grey("NONE")); txt(f"tlDays{k}", f"{s[3]} DAYS" if int(s[3]) >= 0 else "IN CAMP")
                x = nr.L0 + k * OV_ST_DX
                nr.demo_bar(by, f"tlBar{k}", 28, OV_SU_W - 28, min(1.0, int(s[2]) / 12.0))
        _sect(by, "ovCa", nr.L0, OV_L1, "CAMP")
        nr.demo_bar(by, "mo", MO_X0, MO_X1, max(3, mv) / 100.0)
        by["moPin"]["pivotAs.x"] = MO_X0 + (MO_X1 - MO_X0) * mv / 100.0 - 3
        band = 3 if mv >= 70 else 2 if mv >= 50 else 1 if mv >= 30 else 0
        txt("moWord", ("GRIM", "STRAINED", "STEADY", "HOPEFUL")[band])
        for k, v in enumerate((H[9], H[10], H[11], "%d WEEKS" % (week + 2))):
            txt(f"ovCs{k}", v)
        recs = [j for j in J if j[3]][:NREC]
        _sect(by, "ovRc", OV_R0, nr.R1, "RECENTLY IN CAMP" if recs else "")
        for i in range(NREC):
            on = i < len(recs)
            vis(f"ovRecLn{i}", on); txt(f"ovRecDay{i}", f"DAY {recs[i][8]}" if on else ""); fit(f"ovRecTx{i}", recs[i][3].capitalize() if on else "")
        if U:
            prompts = [("menu:select", "READ THE JOURNAL", True, "menu:select")] + prompts
    elif tab == 1:
        txt("svCount", str(len(P)))
        rows = _rows_by_role(P)
        fr, fc = min(1, len(rows) - 1), 0
        for r in range(SV_ROWS):
            vis(f"svR{r}", r < len(rows))
            if r >= len(rows):
                continue
            role, mem = rows[r]
            _sect(by, f"svS{r}", nr.L0, SV_L1, role + "S", str(len(mem)))
            for c in range(SV_COLS):
                on = c < len(mem)
                vis(f"sv{r}_{c}", on)
                if not on:
                    continue
                p = P[mem[c]]
                f = r == fr and c == fc
                _tile(by, f"sv{r}_{c}", f)
                pic(f"sv{r}_{c}P", p[6]); by[f"sv{r}_{c}PIm"]["color.a"] = 255 if f else 150 if p[3] == "h" else 190
                vis(f"sv{r}_{c}Sb", p[3] != "h"); by[f"sv{r}_{c}Sb"]["color.a"] = 230 if p[3] in "us" else 120
                fit(f"sv{r}_{c}N", p[1].upper() if f else _grey(p[1].upper()), SV_TW)
                txt(f"sv{r}_{c}W", p[4] if p[3] != "h" else "")
        nr.demo_frame(by, "svFo", nr.L0 + fc * SV_TDX, SV_RY0 + fr * SV_RDY + SV_TOP, SV_TW, SV_TH)
        sh = min(SV_ROWS, len(rows))
        txt("svFoot", f"{sh} | {len(rows)} GROUPS")
        if len(rows) > SV_ROWS:
            by["svSbH"]["rectSizeDelta.height"] = (SV_SB_Y1 - SV_SB_Y0) * SV_ROWS / len(rows)
        else:
            vis("svSbT", False); vis("svSbH", False)
        if rows:
            p = P[rows[fr][1][fc]]
            nm = CODE2NAME.get(p[3], "healthy")
            _sect(by, "svDs", SV_R0, nr.R1, f"{p[2]}  |  {p[4]}" if p[3] != "h" else p[2])
            pic("svDt", p[6]); txt("svDtRole", p[2]); fit("svDtName", p[1].upper()); txt("svDtSub", p[4] if p[3] != "h" else "")
            box("svDtTag", p[9], 3)
            _sect(by, "svDc", SV_R0, nr.R1, "CLOSE TO" if p[7] else "")
            pic("svDtB", next((q[6] for q in P if q[1] == p[7]), "")); fit("svDtBond", p[7].upper())
            vis("svDtBtBg", bool(p[8])); vis("svDtBtTx", bool(p[8]))
            if p[8]:
                _chip(by, "svDtBt", p[8].upper(), x=SV_R0 + 200)
            _sect(by, "svDl", SV_R0, nr.R1, "LATELY" if p[10] else "")
            box("svDtLately", p[10], 4)
    elif tab == 2:
        rpl = rpl or {}
        nrp = sum(1 for m in M if int(m[1]) in rpl)
        txt("rdHint", ("%d REPLAYS ON THIS PC  |  THE LAST 20 ARE KEPT" % nrp if nrp else "NO REPLAYS ON THIS PC YET") if M else "NO RAIDS YET - PLAY A MATCH TO SEND A PARTY OUT")
        rw, c, xr = RD_L1 - nr.L0, RD_RH / 2, RD_L1 - nr.L0 - RD_IN
        f = min(rdfoc, len(M) - 1) if M else -1
        for v in range(RD_NROW):
            n = f"rdL{v}"
            vis(n, v < len(M))
            if v >= len(M):
                continue
            m = M[v]
            day, got, need = int(m[1]), int(m[4]), int(m[5])
            lit = v == f
            _tile(by, n, lit)
            slug = RD_MAPS.get(m[2].lower())
            vis(n + "Map", bool(slug))
            if slug:
                img(n + "Map", RD_ART % ("rds", slug)); by[n + "Map"]["color.a"] = 255 if lit else 190
            txt(n + "Wk", "WEEK %d  |  DAY %d" % ((day - 1) // 7 + 1, (day - 1) % 7 + 1))
            txt(n + "M", m[2].upper())
            res = {"1": '<font color="#7CB494">WON</font>', "0": '<font color="#FD6D51">LOST</font>'}.get(m[3], "LEFT EARLY")
            txt(n + "Res", res + ("   |   " + rpl[day][0] if day in rpl else ""))
            txt(n + "N", "%d | %d" % (got, need))
            mx = max(need * 1.6, got, 1)
            nr.demo_bar(by, n + "B", xr - RD_ROW_BW, xr, got / mx)
            by[n + "K"]["pivotAs.x"] = xr - RD_ROW_BW + RD_ROW_BW * need / mx - 1; vis(n + "K", need > 0)
            vis(n + "Rp", day in rpl); vis(n + "D", m[6] == "1")
        vis("rdSbT", len(M) > RD_NROW); vis("rdSbH", len(M) > RD_NROW)
        vis("rdDt", bool(M))
        if M:
            nr.demo_frame(by, "rdFo", nr.L0, RD_TOP + f * (RD_RH + RD_RG), rw, RD_RH)
            m = M[f]
            day, got, need = int(m[1]), int(m[4]), int(m[5])
            hw, bc = nr.R1 - RD_R0, RD_HERO_H - RD_IN - RD_BTN_H / 2
            _sect(by, "rdDs", RD_R0, nr.R1, "THE RAID", "WEEK %d  |  DAY %d" % ((day - 1) // 7 + 1, (day - 1) % 7 + 1))
            slug = RD_MAPS.get(m[2].lower())
            vis("rdHMap", bool(slug))
            if slug:
                img("rdHMap", RD_ART % ("rdh", slug))
            won = {"1": 1, "0": 0}.get(m[3])
            for k in ("rdHRsBg", "rdHRsTx"):
                vis(k, won is not None)
            if won is not None:
                _chip(by, "rdHRs", "WON" if won else "LOST", right=hw - RD_IN)
                img("rdHRsBg", BAND_IMG % (1 if won else 3))
            txt("rdHM", m[2].upper())
            r_ = rpl.get(day)
            txt("rdHMd", "%s   |   %s" % (r_[0], r_[1]) if r_ else "")
            vis("rdHB", bool(r_)); vis("rdHBMt", bool(r_)); vis("rdHNo", not r_)
            if r_:
                vis("rdHBLit", rdbtn)
                tw = 52 + 28 + _est("WATCH REPLAY", by["rdHBTx"]["pointSize"]) * 1.06
                x0 = (RD_BTN_W - tw) / 2
                by["rdHBIc"]["pivotAs.x"] = x0; by["rdHBTx"]["pivotAs.x"] = x0 + 80
                img("rdHBIc", "streaming/t2r/icons/c13-play%s.png" % ("-ink" if rdbtn else ""))
                txt("rdHBTx", '<font color="#0A0A0A">WATCH REPLAY</font>' if rdbtn else "WATCH REPLAY")
                txt("rdHBMt", "SAVED ON THIS PC   |   %s   |   %d PLAYERS   |   %d MB" % (r_[1], r_[2], r_[3]))
            sy = RD_SUP_Y + RD_GAP + 40
            txt("rdDtBig", str(got)); by["rdDtOf"]["pivotAs.x"] = RD_R0 + _est(str(got), by["rdDtBig"]["pointSize"]) * 1.06 + 24
            txt("rdDtOf", "|   %d NEEDED" % need)
            _chip(by, "rdVd", ("ENOUGH, +%d OVER" % (got - need) if got > need else "ENOUGH") if got >= need else "SHORT BY %d" % (need - got), right=nr.R1)
            gv = [int(x) for x in m[7].split()]; nv = [int(x) for x in m[8].split()]
            colw = (hw - 96) / 2
            for k, ci in enumerate((0, 1, 2, 4)):
                cx = RD_R0 + (k % 2) * (colw + 96)
                mx = max(nv[ci] * 2, gv[ci], 1)
                img(f"rdBIc{k}", "streaming/t2r/icons/c13-" + ("food", "water", "medicine", "ammo", "materials")[ci] + ".png")
                txt(f"rdBLb{k}", ("FOOD", "WATER", "MEDICINE", "AMMO", "MATERIALS")[ci])
                txt(f"rdBNum{k}", "%d | %d" % (gv[ci], nv[ci]) if nv[ci] else str(gv[ci]))
                nr.demo_bar(by, f"rdB{k}", cx + 72, cx + colw, gv[ci] / mx)
                by[f"rdBNeed{k}"]["pivotAs.x"] = cx + 72 + (colw - 72) * nv[ci] / mx - 1; vis(f"rdBNeed{k}", nv[ci] > 0)
            T = [t for t in _lines(secs[3], "T") if t[1] == m[1]][:NLOOT]
            _sect(by, "rdLs", RD_R0, nr.R1, "BROUGHT HOME" if T else "")
            for k in range(NLOOT):
                vis(f"ltRow{k}", k < len(T))
                if k < len(T):
                    img(f"ltIc{k}", "streaming/t2r/icons/c13-" + T[k][4] + ".png"); txt(f"ltQty{k}", f"x{T[k][2]}"); fit(f"ltNm{k}", T[k][3])
                    vis(f"ltNew{k}", T[k][5] == "1")
            prompts = [("menu:action", "PLAYER STATS", True, "menu:action")] + prompts
            if f >= 0 and int(M[f][1]) in rpl:
                prompts = [("menu:select", "WATCH REPLAY", True, "menu:select")] + prompts
    elif tab == 4:
        _demo_ms(by, ms, vis, txt, img, fit)
        if not (ms or "").startswith("running") and ms != "none":
            prompts = [("menu:select", "SELECT", ms != "chosen", "menu:select")] + prompts
    else:
        D, G, K = _lines(secs.get(6, ""), "D"), _lines(secs.get(6, ""), "G"), _lines(secs.get(6, ""), "K")
        top = int(K[0][2]) if K else 1
        wks = list(range(top, 0, -1))
        fwk = int(K[0][1]) if K else top
        fr = wks.index(fwk) if fwk in wks else 0
        r0 = max(0, min(fr - 1, len(wks) - JR_ROWS))
        rows_f = [d for d in D if int(d[3]) == fwk]
        fc = len(rows_f) - 1 if jfoc is None else max(0, min(jfoc, len(rows_f) - 1))
        for r in range(JR_ROWS):
            on = r0 + r < len(wks)
            vis(f"jrR{r}", on)
            if not on:
                continue
            wk = wks[r0 + r]
            rows = [d for d in D if int(d[3]) == wk]
            won, lost = sum(1 for d in rows if d[8] == "1"), sum(1 for d in rows if d[8] == "0")
            act = wk == fwk
            _sect(by, f"jrS{r}", nr.L0, JR_L1, (f"WEEK {wk}" if act else _grey(f"WEEK {wk}")) + "  " + _grey("OF 12"), f"{won} | {lost}  WON | LOST")
            c0 = max(0, len(rows) - JR_COLS) if not act else max(0, min(fc - JR_COLS + 1, len(rows) - JR_COLS))
            for c in range(JR_COLS):
                vis(f"jd{r}_{c}", c0 + c < len(rows))
                if c0 + c >= len(rows):
                    continue
                d = rows[c0 + c]
                f = act and c0 + c == fc
                _tile(by, f"jd{r}_{c}", f)
                txt(f"jd{r}_{c}Dy", f"DAY {d[2]}" if int(d[1]) > 0 else "THE START")
                fit(f"jd{r}_{c}M", (d[7].upper() or d[5]) if f else _grey(d[7].upper() or d[5]), JR_TW - 40)
                wl = "WON" if d[8] == "1" else "LOST" if d[8] == "0" else ""
                txt(f"jd{r}_{c}W", wl if (act and d[8] == "1") or f else _grey(wl))
                vis(f"jd{r}_{c}B", d[8] in ("0", "1")); by[f"jd{r}_{c}B"]["color.a"] = (230 if act else 110) if d[8] == "1" else 40
                vis(f"jd{r}_{c}D", d[15] == "1")
                if f:
                    nr.demo_frame(by, "jrFo", nr.L0 + c * JR_TDX, JR_RY0 + r * JR_RDY + JR_TOP, JR_TW, JR_TH)
        vis("jrSbT", len(wks) > JR_ROWS); vis("jrSbH", len(wks) > JR_ROWS)
        vis("jtPane", bool(rows_f))
        if not rows_f:
            vis("ldTx", True); txt("ldTx", "NOTHING IS WRITTEN IN THE JOURNAL YET")
        else:
            d = rows_f[fc]
            # THE JOURNAL card: the whole book (every day written so far), the newest entry
            nd = len([x for x in D if int(x[1]) > 0])
            last = max(D, key=lambda x: int(x[4]))
            _sect(by, "jbS", JR_R0, nr.R1, "THE JOURNAL")
            txt("jbDays", "%d DAYS WRITTEN" % nd)
            txt("jbLast", "NEWEST ENTRY   WEEK %s  |  DAY %s" % (last[3], last[2]))
            from chat_widgets import twf
            bt = twf("READ THE JOURNAL", by["jtBTx"]["pointSize"]) + 15 * by["jtBTx"].get("tracking.x", 0.0) * 0.25     # (clan13_profile.tw)
            bx = (nr.R1 - JR_R0 - 96 - (64 + 26 + bt)) / 2.0 + 9                           # key glyph + label centred in the button (+9: the ring glyph's own margin, ink-measured)
            by["jtBKg"]["pivotAs.x"] = bx; by["jtBTx"]["pivotAs.x"] = bx + 90
            # the focused day: headline, raid, the camp that night (no lore text: that is the book's)
            _sect(by, "jtS", JR_R0, nr.R1, f"WEEK {fwk}  |  DAY {d[2]}" if int(d[1]) > 0 else "WEEK 1  |  THE START")
            fit("jtTitle", d[5])
            raid = bool(d[7])
            txt("jrdV", d[7] if raid else _grey("NO RAID"))
            txt("jrd0V", ("WON" if d[8] == "1" else "LOST" if d[8] == "0" else "-") if raid else _grey("-"))
            txt("jrd1V", (f"{d[9]} " + _grey(f"| {d[10]}")) if int(d[10]) > 0 else _grey("-"))
            h, u, sk, dn = int(d[11]), int(d[12]), int(d[13]), int(d[14])
            for k, v in enumerate((h + u + sk, h, u, sk)):
                txt(f"jsv{k}V", (str(v) + (_grey(f" {dn:+d}") if k == 0 and dn else "")) if h >= 0 else _grey("-"))
        prompts = [("A / D", "DAY", True, None), ("W / S", "WEEK", True, None)] + prompts
    nr.demo_prompts(by, [(k, l, on, gl) for k, l, on, gl in prompts])
    return w


def _demo_ms(by, ms, vis, txt, img, fit):
    """clan13.c cl13_fill_ms / cl13_fill_ms_run, offline."""
    run = ms and ms.startswith("running")
    vis("msPrg", bool(run))
    if run:
        name, unit, icon, goals, cnt, match, ek, rep = MS_RUN[ms]
        u = unit.upper()
        txt("msTitle", "CURRENT MISSION"); txt("msSub", "")
        for i in range(NMS):
            vis(f"msRow{i}", False)
        for n in ("msRep", "msRep2", "msStatus"):
            txt(n, "")
        img("msRunIc", icon); fit("msRunNm", name.upper())
        reached = sum(1 for g in goals if cnt >= g)
        txt("msPrgDay", "COMPLETE" if reached >= 3 else {1: "NEW SURVIVORS - THE FURTHER YOU GET, THE MORE JOIN", 2: "ENEMY ATTACK - THE FURTHER YOU GET, THE FEWER YOU LOSE", 0: "THE FURTHER YOU GET, THE MORE BOOSTERS"}[ek])
        txt("msRunMatch", f"{match} | 3")
        for k in range(3):
            img(f"msRunPip{k}", "streaming/t2r/icons/c13-ms-pip%d.png" % (1 if k + 1 < match else 2 if k + 1 == match else 0))
        txt("msPrgNum", str(cnt)); by["msPrgLb"]["pivotAs.x"] = MS_R0 + _est(str(cnt), by["msPrgNum"]["pointSize"]) * 1.06 + 40; txt("msPrgLb", u)
        top = goals[2]
        nr.demo_bar(by, "msBar", MS_BAR_X0, MS_BAR_X1, min(cnt, top) / top)
        for k in range(3):
            x = MS_BAR_X0 + (MS_BAR_X1 - MS_BAR_X0) * goals[k] / top
            by[f"msTk{k}"]["pivotAs.x"] = x - 2; by[f"msTk{k}"]["color.a"] = 255 if cnt >= goals[k] else 120
            by[f"msTkLb{k}"]["pivotAs.x"] = x - 100; txt(f"msTkLb{k}", str(goals[k]))
        txt("msFoot", "NOTHING IS PAID BELOW TIER 1" + (f" - COMPLETED {rep} TIME{'S' if rep != 1 else ''} BEFORE: GOALS ARE HIGHER" if rep else ""))
        tiers = []
        for k in range(3):
            rew = (["LOSE %d%%" % (40, 20, 10)[k]] if ek == 2 else ["+%d SURVIVOR%s" % ((1, 2, 2)[k], "" if k == 0 else "S")] if ek == 1 else []) + ["x%d BOOSTERS" % (2, 2, 3)[k]]
            tiers.append((goals[k], rew))
        _demo_ladder(by, vis, txt, img, fit, tiers, cnt, u, reached, 0, 0)
        return
    rows = MS_SAMPLE if ms is None or ms in ("chosen", "attack") else []
    ek = 2 if ms == "attack" else 1
    txt("msTitle", "CHOOSE A MISSION"); txt("msSub", "YOU HAVE 3 MATCHES TO COMPLETE YOUR MISSION" if rows else "")
    foc = 1
    for i in range(NMS):
        vis(f"msRow{i}", i < len(rows))
        if i < len(rows):
            _tile(by, f"msRow{i}", i == foc)
            fit(f"msNm{i}", rows[i][0].upper() if i == foc else _grey(rows[i][0].upper())); txt(f"msRp{i}", f"DONE {rows[i][2]}X" if rows[i][2] else "")
    vis("msLad", bool(rows)); vis("msRunIc", bool(rows)); vis("msRunNm", bool(rows)); vis("msPrgDay", bool(rows))
    if not rows:
        vis("ms", False); vis("ldTx", True); txt("ldTx", "NO MISSION TO CHOOSE RIGHT NOW - THE NEXT CLAN EVENT BRINGS ONE")
        return
    nr.demo_frame(by, "msFo", nr.L0 - MS_LAD_PICK_DX, MS_PICK_Y0 + foc * MS_PICK_DY - MS_LAD_PICK_DY, MS_PICK_W, MS_PICK_H)      # (the outline lives in the moved ladder group)
    nm, unit, rep, goals = rows[foc]
    fit("msRunNm", nm.upper()); txt("msPrgDay", "3 MATCHES - THE FURTHER YOU GET, THE MORE YOU WIN")
    tiers = []
    for k in range(3):
        rew = (["LOSE %d%%" % (60, 40, 20)[k]] if ek == 2 else ["+%d SURVIVOR%s" % ((1, 2, 2)[k], "" if k == 0 else "S")]) + ["+%d BOOSTER%s" % ((1, 1, 2)[k], "S" if (1, 1, 2)[k] > 1 else "")]
        tiers.append((goals[k], rew))
    _demo_ladder(by, vis, txt, img, fit, tiers, -1, unit.upper(), -1, MS_LAD_PICK_DX, MS_LAD_PICK_DY)
    txt("msRep", "WITH NO TIER REACHED 60% OF THE CLAN IS LOST." if ek == 2 else "NOTHING IS PAID BELOW THE FIRST TIER.")
    txt("msRep2", f"COMPLETED {rep} TIME{'S' if rep != 1 else ''} BEFORE: THE GOALS ARE HIGHER." if rep else "")
    txt("msStatus", "MISSION STARTED" if ms == "chosen" else "")


def _demo_ladder(by, vis, txt, img, fit, tiers, cnt, unit, reached, dx, dy):
    by["msLad"]["pivotAs.x"] = float(dx); by["msLad"]["pivotAs.y"] = float(dy)
    for k, (goal, rew) in enumerate(tiers):
        y = MS_LY0 + k * MS_LDY
        cur = cnt >= 0 and k == min(reached, 2)
        done = cnt >= 0 and k < reached
        lock = cnt >= 0 and k > reached
        img(f"msPi{k}", "streaming/t2r/icons/c13-ms-" + ("check" if done else "lock" if lock else "cur") + ".png")
        if cnt < 0:
            img(f"msPi{k}", "streaming/t2r/icons/c13-ms-lock.png" if k else "streaming/t2r/icons/c13-ms-cur.png")
        txt(f"msTg{k}", f"{goal - cnt} TO GO" if cur and cnt < goal else "")
        txt(f"msGo{k}", f"{goal} {unit}" if cur or cnt < 0 else _grey(f"{goal} {unit}"))
        txt(f"msCn{k}", "" if cnt < 0 else (f"{min(cnt, goal)} | {goal}" if not lock else _grey(f"0 | {goal}")))
        x = MS_TX + _est("Unlocks:", by[f"msUl{k}"]["pointSize"]) * 1.06 + 24
        for q in range(2):
            on = q < len(rew)
            vis(f"msC{q}_{k}Bg", on); vis(f"msC{q}_{k}Tx", on)
            if on:
                x += _chip(by, f"msC{q}_{k}", rew[q], x=x) + 24
        nr.demo_bar(by, f"msB{k}", MS_TX, MS_TX1, 0 if cnt < 0 or lock else min(1.0, cnt / goal))
        vis(f"msB{k}F", cnt >= 0 and not lock and cnt > 0)
        if cur:
            nr.demo_frame(by, "msFo", MS_LX + dx, y + dy, MS_PW, MS_PH)


def stats_demo(page, secs_x=None, post=False):
    """PLAYER STATS (to1/clan13x) filled with a sample match (US 4 / THE ENEMY 4)."""
    w = copy.deepcopy(page)
    by = {i["name"]: i for i in w["items"]}
    nr.demo_header(by, "WLF CLAN", "PLAYER STATS")
    nr.demo_week(by, 2, 3, 9)
    by["mst2"]["visible"] = 1
    by["xpSub"]["text"] = "DAY 2   |   LODGE"
    players = [("Vex", 0, 1, (5, 1, 2, 3, 1), 140), ("Tal", 0, 0, (3, 0, 1, 1, 2), 90), ("Rook", 0, 0, (2, 2, 0, 0, 1), 60), ("June", 0, 0, (1, 0, 3, 0, 3), 40),
               ("Mara", 1, 0, (6, 1, 0, 2, 1), 120), ("Ilsa", 1, 0, (2, 0, 1, 0, 2), 70), ("Bo", 1, 0, (1, 0, 0, 1, 3), 30), ("Kit", 1, 0, (0, 0, 0, 0, 4), 10)]
    y = XP_SEC_Y
    k = 0
    for sec in range(2):
        mem = [p for p in players if p[1] == sec]
        by["xpSec%d" % sec]["visible"] = 1
        by["xpSec%d" % sec]["pivotAs.y"] = float(y - XP_SEC_Y)
        by["xpTag%d" % sec]["text"] = "MATCH LOST" if sec == 0 else "MATCH WON"
        hw = _est(by["xpHd%d" % sec]["text"], by["xpHd%d" % sec]["pointSize"]) * 1.06
        by["xpTag%d" % sec]["pivotAs.x"] = float(XP_X0 + hw + 40)
        xa = XP_X0 + hw + 40 + _est(by["xpTag%d" % sec]["text"], by["xpTag%d" % sec]["pointSize"]) * 1.06 + 40
        by["xpRule%d" % sec]["pivotAs.x"] = float(xa); by["xpRule%d" % sec]["rectSizeDelta.width"] = float(XP_X0 + XP_COL_R[0] - XP_COL_W - 40 - xa)
        for c in range(5):
            by["xpT%d_%d" % (c, sec)]["text"] = str(sum(p[3][c] for p in mem))
        by["xpTP%d" % sec]["text"] = str(sum(p[4] for p in mem))
        r0 = y + 64
        for r, p in enumerate(mem):
            g = by["xpRow%d" % k]
            g["visible"] = 1; g["pivotAs.y"] = float(r0 + r * XP_PITCH)
            by["xpNm%d" % k]["text"] = p[0]
            by["xpMe%d" % k]["visible"] = p[2]
            by["xpTg%d" % k]["text"] = '<font color="#D9D86A">YOU</font>' if p[2] else ""
            by["xpTg%d" % k]["pivotAs.x"] = float(XP_NAME_X + _est(p[0], by["xpNm%d" % k]["pointSize"]) * 1.06 + 40)
            by["xpAw%d" % k]["text"] = "MOST DOWNS" if r == 0 and sec == 0 else ""
            for c in range(5):
                v = p[3][c]
                by["xpV%d_%d" % (c, k)]["text"] = str(v) if v else _grey("0")
            by["xpPm%d" % k]["visible"] = p[2]; by["xpP%d" % k]["visible"] = 1 - p[2]
            by[("xpPm%d" if p[2] else "xpP%d") % k]["text"] = str(p[4])
            k += 1
        y = r0 + len(mem) * XP_PITCH + 48
    nr.demo_prompts(by, [("menu:select", "CONTINUE", True, "menu:select")] if post else [("menu:back", "BACK", True, "menu:back")])
    return w


def preview(wdir, out_dir, db=None):
    import sys
    import tempfile
    import widget_preview
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    page, spage = build_page(main), build_stats_page(main)
    for pg in (page, spage):
        for it in pg["items"]:
            if it["name"] == "bgBlur":
                it["visible"] = 0                     # (the engine's live blur: the preview draws the blurred launcher art under the page instead)
    os.makedirs(out_dir, exist_ok=True)
    bg = nr.preview_bg(os.path.join(tempfile.gettempdir(), "t2r-nr-bg.png"))
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.join(here, ".."))
    sys.path.insert(0, os.path.join(here, "..", "models"))
    import sqlite3
    import clan_ingame
    import make_icons, real_icons
    icd = os.path.join(tempfile.gettempdir(), "t2r-clan13-icons")
    os.makedirs(icd, exist_ok=True)
    make_icons.clan13_icons(icd)
    make_icons.clan13_portraits(icd)
    real_icons.MOD_DIRS.append(icd)
    tid = "0123456789abcdef01234567"
    if not db:
        import clan_demo_seed
        db = os.path.join(tempfile.mkdtemp(), "demo.db")
        sys.argv = ["x", db, "--days", "16", "--size", "17"]
        clan_demo_seed.main()
    c = sqlite3.connect(db)
    secs = {s: clan_ingame.build(c, tid, "en", s) for s in (1, 2, 3, 4, 6)}
    empty = {k: t.split(chr(10))[0] for k, t in secs.items()}                  # an empty clan: the header lines only

    def out(w, name):
        tmp = os.path.join(tempfile.gettempdir(), "t2r-clan13-prev.widget.json")
        json.dump(w, open(tmp, "w", encoding="utf-8"))
        print(widget_preview.render(tmp, os.path.join(out_dir, name + ".png"), scale=0.5, bg=bg))
    for var, sx in (("", secs), ("-empty", empty)):
        for tab, nm in enumerate(("overview", "survivors", "raids", "journal", "missions")):
            out(demo(page, tab, sx, "none" if var else None), f"clan13-{nm}{var}")
    sw = dict(secs)
    sw[6] = clan_ingame.build(c, tid, "en", 6, 0, 1)
    out(demo(page, 3, sw, None, 0), "clan13-journal-week1")
    for var in list(MS_RUN) + ["attack", "chosen"]:
        out(demo(page, 4, secs, var), f"clan13-missions-{var}")
    days = [int(m[1]) for m in _lines(secs[3], "M")]
    rpl = {d: ("SUPPLY RAID", "14:32", 8, 41) for d in days[::2]}         # demo: every other raid has its replay on this PC
    out(demo(page, 2, secs, rpl=rpl, rdbtn=True), "clan13-raids-replay")
    out(demo(page, 2, secs, rpl=rpl, rdfoc=1), "clan13-raids-noreplay")
    out(stats_demo(spage), "clan13x-stats")
    out(stats_demo(spage, post=True), "clan13x-post")
    import clan13_profile, rank_icons
    rank_icons.main(icd, make_icons.save_variants)
    ppage = clan13_profile.build_profile_page(main)
    for it in ppage["items"]:
        if it["name"] == "bgBlur":
            it["visible"] = 0
    out(clan13_profile.demo(ppage), "clan13p-profile")
    n1, n2 = len(page["items"]), len(spage["items"])
    print(f"widgets: clan13 {n1}, clan13x {n2} (gui2 limit 1024)")


if __name__ == "__main__":
    import sys
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    preview(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
