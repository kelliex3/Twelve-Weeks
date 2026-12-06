"""The in-game FRIENDS / PARTY panel (the ingame ui has a friends button (P maybe for party), and it should be somewhere next to the
lobby widget on the right, having it just in the launcher is useless"), built like the CLAN page (clan13_widgets.py) and driven by t2r-ext friends13.c from the
daemon's friends service (tools/social.py, op 0xD8 -> 0xD9).

  to1/main-menu + to1/find-match-menu: group "friendsBtn" directly under the LOBBY box on the right (lobby box = x 2500..3682, y 410..1530 in 3840 x 2160): a
        translucent black strip in the clan panel's style (blur + black + side lines), a key tile "P", FRIENDS, and a badge (new requests / invites).
  to1/friends13 (new page): header FRIENDS + who you are (name, friend id), two lists:
        left  PARTY   up to 4 member rows (leader mark, READY, presence) + the actions READY / LEAVE PARTY
        right FRIENDS row 0 = ADD FRIEND (typed in place), then party invites, friend requests, friends with presence (online first), requests you sent
        footer BACK / the focused row's action / the second action / SWITCH LIST, a key hint line and a status line.
Widget space 3840 x 2160. Every changing text / visibility / alpha is written by the ext; names are unique page-wide.
python friends13_widgets.py <extracted widget dir> <out dir> renders a quick CPU preview (PIL) of the page and the button."""
import copy
import json
import os
import t2guid
import rank_badge_widgets as rbw

from clan_widgets import Builder, _templates
from matchflow_widgets import TEXT, CREAM
import nr_style as nr
from nr_style import lm as tlm      # (was gearup13_widgets.tlm, same box; moved to the shared frame)

PAGE = "friends13"
TITLE = 0xFFD8D4CC
LABEL = 0xFFB4B4B4
DIM = 0xFF8D897B
GOOD, WARN, BAD, INFO = 0xFF7CB494, 0xFFE0B04A, 0xFFFD6D51, 0xFF3FA9F5
HIT_A = 1
HILITE_A = 16
# Redesign: the page sits on the shared No Return frame (nr_style.frame): breadcrumb MULTIPLAYER | FRIENDS, two columns PARTY / FRIENDS
# headed by nr.section rows, flat tile rows (one movable focus outline, nrui.c nr_frame_at "frFo"), boxed prompts (nrui.c nr_prompts).
LX, LW = 148, 1676                                  # left column (PARTY), margin L0 148
RX, RW = 2004, 1676                                 # right column (FRIENDS), ends at 3680; the scroll track stands at x 3694 (R1 3700)
SCX = 3694
NL, NR = 6, 7                                       # left rows (4 members + READY + LEAVE), right rows (ADD FRIEND + 6)
NPM = 4
SEC_Y = 470                                         # the section rows' centre line
LY = [524 + 152 * i for i in range(NL)]             # build-time places; friends13.c fr_ly re-places the rows (the PARTY rows stack, PARTY SETTINGS follows them)
SET_SEC_DY = 40                                     # PARTY SETTINGS: its section line 40 under the slot after the last PARTY row (group lSet, local y 0 = the line)
NS, S_Y0, S_DY, S_H = 4, 54, 80, 72                 # its compact rows sRow0..3 (MEMBERS CAN INVITE, JOIN, REGION, AUTO-READY), group-local
S_PT = nr.pt(22)


def ly(i, pn):
    """The top of left row i (the PARTY rows stack from 524)."""
    return 524 + 152 * i


def set_y(pn):
    """The PARTY SETTINGS section line when the PARTY section holds pn rows."""
    return 524 + 152 * pn + SET_SEC_DY
LH = [136] * NL
RY0, RDY, RH = 524, 152, 136
MSG_Y, KEY_Y = 1730, 1830
NAME_CY, ST_CY, CHIP_Y = 46, 100, 26               # row-local: name line, status / action line, chip top
NAME_PT, SM_PT = nr.pt(26), nr.pt(16)               # 39 / 24 (the player stats rows: name pt(26), small caps pt(16))
RK_PT, RK_H = 40, 68                                # rank badge metrics (= clan13x xpRk): reserved width 104
# MP menu layout: the strip sits ABOVE the lobby box (24 apart); chat_widgets.add_menu_chat puts the
# CHAT panel under the box and moves the online counter up to y 104. friends13.c fr_btn_hover mirrors BTN_Y.
BTN_X, BTN_Y, BTN_W, BTN_H = 2500, 266, 1182, 120      # the strip above the lobby box (lobby box 2500..3682 x 410..1530)
CHIPS = (("Cg", "grey"), ("Ca", "acc"), ("Cw", "white"))     # per row: grey (LEADER / NOT READY / IN YOUR PARTY), accent (READY), white (INVITE / REQUEST); friends13.c places them right to left


def row(b, p, i, parent, x, y, w, h, fl=False, chip_y=CHIP_Y):
    g = b.group(f"{p}Row{i}", parent, b.tl(x, y, w, h), visible=0)["guid"]
    b.rect(f"{p}Bg{i}", g, b.fill(), nr.TILE, nr.TILE_A)
    b.rect(f"{p}Fill{i}", g, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)               # hover / focus lift (gu_fade)
    # v2: the player's portrait at the row's left (friends13.c shows it on player rows and moves the name to PT_NX; the rank title follows the name in Yu)
    b.image(f"{p}Pt{i}", g, b.tl(0, 0, h, h), PT_DEFAULT, 0xFFFFFFFF, 255, visible=0)
    b.rect(f"{p}Ed{i}", g, b.tl(0, 0, 6, h), nr.ACC, 255, visible=0)                  # the accent edge: your own row / a ready member
    rbw.add_to_builder(b, g, f"{p}Rk{i}", f"{p}Rn{i}", 36, NAME_CY, RK_PT, RK_H)       # the rank badge (friends13.c moves the name right by RKB_RES while it shows)
    b.text(f"{p}Nm{i}", g, nr.lm(36, NAME_CY - 32, w - 400, 64), "", NAME_PT, nr.WHITE, tracking=1)
    b.text(f"{p}Yu{i}", g, nr.lm(36, NAME_CY - 20, 400, 40), "", SM_PT, nr.ACC, tracking=3)
    b.text(f"{p}St{i}", g, nr.lm(36, ST_CY - 20, 1000, 40), "", SM_PT, nr.GREY, tracking=3)
    b.text(f"{p}Ac{i}", g, nr.lm(w - 24 - 600, ST_CY - 20, 600, 40, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    if fl:                                                                              # the player's clan side, top right (friends13.c picks the logo)
        b.image(f"{p}Fl{i}", g, b.tl(w - 24 - FL_S, 14, FL_S, FL_S), FL_IMG["W"], 0xFFFFFFFF, 220, visible=0)
    for k, style in CHIPS:
        nr.chip(b, g, f"{p}{k}{i}", w - 200, chip_y, "", pts=SM_PT, style=style, w=100)
    b.rect(f"{p}Hit{i}", g, b.fill(), 0xFFFFFFFF, HIT_A)
    return g


# ---- v2 (friends page v2): the right column's tabs FRIENDS / INVITES / LAST PLAYERS, the FRIENDS tab's display list (ONLINE rows, IN A MATCH banners,
# OFFLINE compact rows), the LAST PLAYERS match blocks and the PLAYER card in the left column. All places below are what friends13.c FR2_* uses.
PT_DEFAULT = "streaming/t2r/icons/fr-p-militia-male-05-0.png"
PT_NX = 166                                         # a row's name after its 136 portrait
FL_S = 40
FL_IMG = {"W": "streaming/t2r/icons/fr-fac-w.png", "S": "streaming/t2r/icons/fr-fac-s.png"}
TAB_PT, TAB_GAP = nr.pt(24), 60
TAB_UL_DY = 30                                      # the active tab's underline (4 high) under the tab's centre line
BADGE = 0xFFE04848
TABS = (("FRIENDS", "ZNAJOMI"), ("INVITES", "ZAPROSZENIA"), ("LAST PLAYERS", "OSTATNI GRACZE"))
LIST_Y0, LIST_Y1 = 524, 1712                        # the right column's list area (the status line starts at 1730)
HDR_H, HDR_CY = 60, 24                              # a sub header entry (ONLINE n / IN A MATCH n / OFFLINE n): its line 24 under its top
NB, NO = 4, 8                                       # banner / offline row pools
OFF_H, OFF_DY = 84, 96
MORE_H, MORE_DY = 64, 76
CHIP_Y_R = ST_CY - 20                               # the right rows' chips sit on the status line (bottom right)
BLUE, RED = 0xFF3FA9F5, 0xFFFD6D51
INT_W, INT_H = 340, 32                              # one Interrogation score row (make_icons fr-int-<b|r>-<segments>-<pips>)
LP_NB, LP_NT = 2, 4                                 # match blocks shown, tiles per team
LP_TW, LP_TH, LP_TDY, LP_GAP = (RW - 20) // 2, 100, 110, 20
LP_HDR = 92                                         # a block's header: the match line (centre 24) + YOUR TEAM / ENEMY TEAM (centre 66)
LP_PT = 96
PC_PT = 340                                         # the PLAYER card's portrait
PC_NX = LX + PC_PT + 48
PC_R0 = LIST_Y0 + PC_PT + 30                        # its first action row
PC_RH, PC_RDY, PC_NR, PC_GAP = 78, 88, 9, 18        # action rows (the 18 gap goes before BLOCK); REPORT reuses them for the reasons + SEND + CANCEL
PC_LDY = 52


def tabs(b, g):
    for k, (en, _pl) in enumerate(TABS):
        b.text(f"tbT{k}", g, nr.lm(RX, SEC_Y - 30, 900, 60), en, TAB_PT, nr.GREY, tracking=3)
    b.rect("tbUl", g, nr.lpiv(RX, SEC_Y + TAB_UL_DY, 100, 4), nr.WHITE, 255)
    b.ellipse("tbBb", g, b.ctr(RX + 400, SEC_Y, 56, 56), BADGE, 255)["visible"] = 0
    b.text("tbBn", g, b.ctr(RX + 400, SEC_Y, 56, 56), "", nr.pt(22), 0xFFFFFFFF, align=1, tracking=0, visible=0)


def sub_header(b, g, k):
    h = b.group(f"rH{k}", g, b.tl(RX, LIST_Y0, RW, HDR_H), visible=0)["guid"]
    nr.section(b, h, f"rH{k}s", 0, RW, HDR_CY, "", "", pts=SM_PT)


def banner(b, g, i):
    """An IN A MATCH friend: the map strip (pre-cut, make_icons fr-ban-<map>) under the portrait, name + rank title, map + mode, the score (Supply Raid: lives
    'logo n | m logo', Interrogation: two rows logo + bar image), a slot chip and the clock."""
    r = b.group(f"bRow{i}", g, b.tl(RX, LIST_Y0, RW, RH), visible=0)["guid"]
    b.rect(f"bBg{i}", r, b.fill(), nr.TILE, nr.TILE_A)
    b.image(f"bIm{i}", r, b.fill(), "streaming/t2r/icons/fr-ban-forest.png", 0xFFFFFFFF, 255, visible=0)
    b.rect(f"bFill{i}", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
    b.image(f"bPt{i}", r, b.tl(0, 0, RH, RH), PT_DEFAULT, 0xFFFFFFFF, 255)
    b.text(f"bNm{i}", r, nr.lm(PT_NX, NAME_CY - 32, 900, 64), "", NAME_PT, nr.WHITE, tracking=1)
    b.text(f"bTt{i}", r, nr.lm(PT_NX, NAME_CY - 20, 400, 40), "", SM_PT, nr.GREY, tracking=3)
    b.text(f"bMp{i}", r, nr.lm(PT_NX, ST_CY - 20, 900, 40), "", SM_PT, nr.WHITE, tracking=3)
    b.image(f"bLw{i}", r, b.tl(RW - 400, 14, FL_S, FL_S), FL_IMG["W"], 0xFFFFFFFF, 230, visible=0)
    b.image(f"bLs{i}", r, b.tl(RW - 400, 50, FL_S, FL_S), FL_IMG["S"], 0xFFFFFFFF, 230, visible=0)
    b.text(f"bSc{i}", r, nr.lm(RW - 600, NAME_CY - 26, 520, 52, right=1), "", nr.pt(26), nr.WHITE, align=2, tracking=2, visible=0)
    for k in range(2):
        b.image(f"bI{k}{i}", r, b.tl(RW - 28 - INT_W, 16 + 34 * k, INT_W, INT_H), "streaming/t2r/icons/fr-int-b-0-0.png", 0xFFFFFFFF, 255, visible=0)
    b.text(f"bTm{i}", r, nr.lm(RW - 228, 104 - 26, 200, 52, right=1), "", nr.pt(22), nr.WHITE, align=2, tracking=2)
    nr.chip(b, r, f"bCs{i}", RW - 500, 104 - 20, "", pts=SM_PT, style="white", w=100)
    b.rect(f"bHit{i}", r, b.fill(), 0xFFFFFFFF, HIT_A)


def offline_row(b, g, i):
    r = b.group(f"oRow{i}", g, b.tl(RX, LIST_Y0, RW, OFF_H), visible=0)["guid"]
    b.rect(f"oBg{i}", r, b.fill(), nr.TILE, 120)
    b.rect(f"oFill{i}", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
    b.image(f"oPt{i}", r, b.tl(0, 0, OFF_H, OFF_H), PT_DEFAULT, 0xFFFFFFFF, 150)        # dimmed (offline)
    b.text(f"oNm{i}", r, nr.lm(OFF_H + 28, OFF_H / 2 - 28, 1000, 56), "", nr.pt(22), nr.GREY, tracking=1)
    b.text(f"oSn{i}", r, nr.lm(RW - 28 - 800, OFF_H / 2 - 20, 800, 40, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    b.rect(f"oHit{i}", r, b.fill(), 0xFFFFFFFF, HIT_A)


def more_row(b, g):
    r = b.group("oMr", g, b.tl(RX, LIST_Y0, RW, MORE_H), visible=0)["guid"]
    b.rect("oMrBg", r, b.fill(), nr.TILE, 120)
    b.rect("oMrFill", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
    b.text("oMrTx", r, nr.lm(36, MORE_H / 2 - 20, RW - 72, 40), "", SM_PT, nr.GREY, tracking=3)
    b.rect("oMrHit", r, b.fill(), 0xFFFFFFFF, HIT_A)


def lp_block(b, g, m):
    h = b.group(f"lpB{m}", g, b.tl(RX, LIST_Y0, RW, LP_HDR), visible=0)["guid"]
    nr.section(b, h, f"lpB{m}s", 0, RW, 24, "", "", pts=SM_PT)
    b.text(f"lpY{m}", h, nr.lm(0, 66 - 20, LP_TW, 40), "YOUR TEAM", SM_PT, BLUE, tracking=3)
    b.text(f"lpE{m}", h, nr.lm(LP_TW + LP_GAP, 66 - 20, LP_TW, 40), "ENEMY TEAM", SM_PT, RED, tracking=3)


def lp_tile(b, g, j):
    side = (j // LP_NT) % 2
    t = b.group(f"lpT{j}", g, b.tl(RX + side * (LP_TW + LP_GAP), LIST_Y0, LP_TW, LP_TH), visible=0)["guid"]
    b.rect(f"lpTBg{j}", t, b.fill(), nr.TILE, nr.TILE_A)
    b.rect(f"lpTFill{j}", t, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
    b.image(f"lpTPt{j}", t, b.tl(10, (LP_TH - LP_PT) / 2, LP_PT, LP_PT), PT_DEFAULT, 0xFFFFFFFF, 255)
    b.rect(f"lpTEd{j}", t, b.tl(0, 0, 6, LP_TH), RED if side else BLUE, 255)
    b.text(f"lpTNm{j}", t, nr.lm(138, 36 - 28, LP_TW - 400, 56), "", nr.pt(24), nr.WHITE, tracking=1)
    b.text(f"lpTTt{j}", t, nr.lm(138, 72 - 18, LP_TW - 160, 36), "", nr.pt(14), nr.GREY, tracking=3)
    nr.chip(b, t, f"lpTC{j}", LP_TW - 200, 14, "", pts=nr.pt(14), style="white", w=100)
    b.rect(f"lpTHit{j}", t, b.fill(), 0xFFFFFFFF, HIT_A)


def card(b, a):
    """The PLAYER card (group pc, left column, hidden): friends13.c shows it instead of PARTY / MESSAGES for the focused LAST PLAYERS tile or a friend's
    PLAYER CARD. Rows pcR0..8 (name left, what it does right, an ON / OFF chip) are its actions; REPORT reuses them for the reasons."""
    g = b.group("pc", a, b.tl(0, 0, 3840, 2160), visible=0)["guid"]
    nr.section(b, g, "pcSec", LX, LX + LW, SEC_Y, "PLAYER", "")
    b.image("pcPt", g, b.tl(LX, LIST_Y0, PC_PT, PC_PT), PT_DEFAULT, 0xFFFFFFFF, 255)
    b.text("pcNm", g, nr.lm(PC_NX, LIST_Y0 + 44 - 40, LW - PC_PT - 60, 80), "", nr.pt(40), nr.WHITE, tracking=1)
    b.image("pcFl", g, b.tl(PC_NX, LIST_Y0 + 104 - FL_S / 2, FL_S, FL_S), FL_IMG["W"], 0xFFFFFFFF, 230)
    b.text("pcL0", g, nr.lm(PC_NX + FL_S + 20, LIST_Y0 + 104 - 24, LW - PC_PT - 120, 48), "", nr.pt(20), nr.GREY, tracking=3)
    for k in range(1, 4):
        b.text(f"pcL{k}", g, nr.lm(PC_NX, LIST_Y0 + 104 + PC_LDY * k - 24, LW - PC_PT - 60, 48), "", nr.pt(20), nr.GREY, tracking=3)
    for k in range(PC_NR):
        r = b.group(f"pcR{k}", g, b.tl(LX, PC_R0 + PC_RDY * k, LW, PC_RH), visible=0)["guid"]
        b.rect(f"pcRBg{k}", r, b.fill(), nr.TILE, nr.TILE_A)
        b.rect(f"pcRFill{k}", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
        b.text(f"pcRNm{k}", r, nr.lm(36, PC_RH / 2 - 28, 900, 56), "", nr.pt(24), nr.WHITE, tracking=3)
        b.text(f"pcRDs{k}", r, nr.lm(LW - 24 - 1000, PC_RH / 2 - 20, 1000, 40, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
        nr.chip(b, r, f"pcRC{k}", LW - 200, PC_RH / 2 - 20, "", pts=SM_PT, style="grey", w=100)
        nr.chip(b, r, f"pcRA{k}", LW - 200, PC_RH / 2 - 20, "", pts=SM_PT, style="acc", w=100)
        b.rect(f"pcRHit{k}", r, b.fill(), 0xFFFFFFFF, HIT_A)


# the ADD FRIEND text field (shown by friends13.c over the first right row while typing; hidden otherwise). Local coordinates, box RW x RH.
#   inpBg              the tile (focused alpha);  inpGlow faint band rising from the underline (alpha pulsed by the ext, scaled from the centre)
#   inpUl              the white underline: grows from the centre to the full width when typing starts (w_scale x), the ext sets its alpha
#   inpLbl / inpCnt    what it is / "n / 31" (grey);  inpTx the value (caret = a "|" in the text, blinked by colour);  inpPh the placeholder (faded out by the ext)
#   inpKey             ENTER SENDS, inside the box on the right (the longer key line stays in the footer)
INP_TX_W = RW - 520


def input_field(b, parent):
    h = RH
    g = b.group("inp", parent, b.tl(RX, RY0, RW, h), visible=0)["guid"]
    b.rect("inpBg", g, b.fill(), nr.TILE, nr.TILE_FA)
    b.rect("inpGlow", g, b.ctr(RW / 2.0, h - 22, RW, 40), 0xFFFFFFFF, 20)
    b.rect("inpUl", g, b.ctr(RW / 2.0, h - 2, RW, 4), 0xFFFFFFFF, 240)
    b.text("inpLbl", g, nr.lm(36, 12, 1100, 36), "", SM_PT, nr.GREY, tracking=3)
    b.text("inpCnt", g, nr.lm(RW - 360, 12, 324, 36, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    b.text("inpTx", g, nr.lm(36, 52, INP_TX_W, 64), "", nr.pt(30), nr.WHITE, tracking=1)
    b.text("inpPh", g, nr.lm(36, 52, INP_TX_W, 64), "", NAME_PT, nr.GREY, tracking=1)
    b.text("inpKey", g, nr.lm(RW - 460, h - 50, 424, 36, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    return g


# MESSAGES (chat, "a P prompt button that opens up the friends UI from the menu and that should have a chat box in the left of the screen where the
# empty space is where you can select latest chats"): group "msg" (hidden; friends13.c fm_fill shows it and moves it: section line at y 760 without a party,
# at the PARTY section's 470 with one while MESSAGES is the picked list). Group-local coordinates (x 0 = the left margin 148), = friends13.c FM_*:
#   msSec              section row MESSAGES ... FRIENDS ONLY
#   mR0..4             conversation tiles (0, 54 + 146 i, 560 x 130): mRBg / mRFill (hover lift) / mREd (accent edge = the open chat) / mRNm name / mRLt last line /
#                      mRUb + mRUt the unread badge
#   mMore              "+ n MORE" under the tiles
#   mTh                the thread panel (600, 54, 1076 x 646): mThBg, mThE (empty / loading line), mThN0..4 (who + when) / mThT0..4 (the text, two lines)
#   mQL, mQ0..3(F)     QUICK REPLY label + four chips (dark; the "F" twin in white = focused / hovered), laid out by fm_fill (nrui.c nr_chip)
#   mF                 the typing line (600, 826, 1076 x 96): mFBg, mFUl (accent underline while typing), mFTx, mFCnt (n / 200), mFKey (ENTER SENDS)
MS_X, MS_Y, MS_W = 148, 760, 1676
MS_TY, MS_TDY, MS_TW, MS_TH, MS_NV = 54, 146, 560, 130, 5
MS_PX, MS_PW, MS_PH = 600, 1076, 646
MS_NTL, MS_LDY = 5, 124
MS_QLY, MS_QY, MS_QPT = 724, 752, 30
MS_FY, MS_FH = 826, 96
MS_BADGE = 0xFFFD6D51
MS_QUICK = ("GG", "ONE MORE?", "INVITE ME", "REVIVE ME")      # = friends13.c fm_quick (REVIVE ME, was AFTER THIS MATCH)
MS_QGAP = 16


def messages(b, a):
    g = b.group("msg", a, b.tl(MS_X, MS_Y, MS_W, MS_FY + MS_FH), visible=0)["guid"]
    nr.section(b, g, "msSec", 0, MS_W, 0, "MESSAGES", "FRIENDS ONLY")
    for i in range(MS_NV):
        r = b.group(f"mR{i}", g, b.tl(0, MS_TY + MS_TDY * i, MS_TW, MS_TH), visible=0)["guid"]
        b.rect(f"mRBg{i}", r, b.fill(), nr.TILE, nr.TILE_A)
        b.rect(f"mRFill{i}", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
        b.rect(f"mREd{i}", r, b.tl(0, 0, 6, MS_TH), nr.ACC, 255, visible=0)
        b.text(f"mRNm{i}", r, nr.lm(28, 40 - 28, MS_TW - 120, 56), "", 36, nr.WHITE, tracking=1)
        b.text(f"mRLt{i}", r, nr.lm(28, 94 - 20, MS_TW - 56, 40), "", SM_PT, nr.GREY, tracking=1)
        b.rect(f"mRUb{i}", r, b.tl(MS_TW - 64, 20, 44, 40), MS_BADGE, 255, visible=0)
        b.text(f"mRUt{i}", r, b.tl(MS_TW - 64, 20, 44, 40), "", SM_PT, nr.INK, align=1, visible=0)
    b.text("mMore", g, nr.lm(0, MS_TY + MS_TDY * MS_NV, MS_TW, 40, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    th = b.group("mTh", g, b.tl(MS_PX, MS_TY, MS_PW, MS_PH))["guid"]
    b.rect("mThBg", th, b.fill(), nr.TILE, 150)
    b.text("mThE", th, nr.lm(40, MS_PH / 2 - 30, MS_PW - 80, 60), "", nr.pt(22), nr.GREY, align=1, tracking=3)
    for k in range(MS_NTL):
        y = 24 + MS_LDY * k
        for tw in ("", "B"):                                # "B" twins: friends13.c fm_tw (no blank frame when a message comes in or goes out)
            hid = {"visible": 0} if tw else {}
            b.text(f"mThN{k}{tw}", th, nr.lm(32, y, MS_PW - 64, 30), "", SM_PT, nr.GREY, tracking=2, **hid)
            b.text(f"mThT{k}{tw}", th, b.tl(32, y + 30, MS_PW - 64, 84), "", nr.pt(19), nr.WHITE, multiline=1, valign=0, tracking=1, **hid)
    b.text("mQL", g, nr.lm(MS_PX, MS_QLY - 20, MS_PW, 40), "", SM_PT, nr.GREY, tracking=3)
    # the chips fill the panel's width, each text centred (= friends13.c fm_fill / fm_chip)
    nat = [nr.est(q, MS_QPT) * 1.06 + 32 for q in MS_QUICK]
    extra = (MS_PW - MS_QGAP * (len(MS_QUICK) - 1) - sum(nat)) / len(MS_QUICK)
    x = MS_PX
    for k, q in enumerate(MS_QUICK):
        w = MS_PX + MS_PW - x if k == len(MS_QUICK) - 1 else nat[k] + extra
        for tw, style in (("", "dark"), ("F", "white")):
            nr.chip(b, g, f"mQ{k}{tw}", x, MS_QY, q, pts=MS_QPT, style=style, w=w)
            bg, tx = b.items[-2:]
            bg["visible"] = tx["visible"] = 0
            tx.update({"alignH": 1, "pivotN.x": 0.5, "pivotAs.x": float(x + w / 2.0), "rectSizeDelta.width": float(w)})
        x += w + MS_QGAP
    f = b.group("mF", g, b.tl(MS_PX, MS_FY, MS_PW, MS_FH), visible=0)["guid"]
    b.rect("mFBg", f, b.fill(), nr.BLACK, 120)
    b.rect("mFUl", f, b.tl(0, MS_FH - 4, MS_PW, 4), nr.ACC, 255, visible=0)
    # "<leaf>B": the twins friends13.c fm_tw writes (chat.c chtw: the new text shows while the old stays, no blank frame on a key -)
    for tw in ("", "B"):
        b.text("mFTx" + tw, f, nr.lm(28, 0, MS_PW - 340, MS_FH), "", nr.pt(26), nr.WHITE, tracking=1, **({"visible": 0} if tw else {}))
        b.text("mFCnt" + tw, f, nr.lm(MS_PW - 320, 8, 296, 36, right=1), "", SM_PT, nr.GREY, align=2, tracking=2, **({"visible": 0} if tw else {}))
    b.text("mFKey", f, nr.lm(MS_PW - 320, MS_FH - 46, 296, 36, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    return g


def build_page(main):
    t, root0, anim0 = _templates(main)
    b = Builder(t)
    root = copy.deepcopy(root0); root.update(guid=t2guid.guid())
    anim = copy.deepcopy(anim0); anim.update(guid=t2guid.guid(), parent=root["guid"])
    b.items += [root, anim]
    a = anim["guid"]
    nr.frame(b, a, "MULTIPLAYER", "FRIENDS", None, 0, None, 4)             # BACK / the row's action / the second action / SWITCH LIST
    # who you are, top right where the clan pages carry the week block
    hd = b.group("hd", a, b.tl(0, 0, 3840, 2160))["guid"]
    b.text("hdMe", hd, nr.lm(nr.R1 - 1500, 256 - 34, 1500, 68, right=1), "", nr.pt(28), nr.WHITE, align=2, tracking=3)
    b.text("hdId", hd, nr.lm(nr.R1 - 1500, 320 - 26, 1500, 52, right=1), "", nr.pt(20), nr.GREY, align=2, tracking=3)
    b.text("ldTx", a, nr.lm(nr.L0, 900, nr.R1 - nr.L0, 200), "", nr.pt(24), nr.GREY, align=1, tracking=3, multiline=1, visible=0)
    # left: PARTY
    lg = b.group("lf", a, b.tl(0, 0, 3840, 2160))["guid"]
    nr.section(b, lg, "lSec", LX, LX + LW, SEC_Y, "PARTY", "")
    for i in range(NL):
        row(b, "l", i, lg, LX, LY[i], LW, LH[i])                           # (v2: members show their portrait, the name moves to PT_NX)
    # PARTY SETTINGS: its own section row in a group friends13.c moves under the last PARTY row (group-local y 0 = the line)
    sg = b.group("lSet", lg, b.tl(LX, set_y(3), LW, S_Y0 + S_DY * NS), visible=0)["guid"]
    nr.section(b, sg, "lSetSec", 0, LW, 0, "PARTY SETTINGS", "")
    for k in range(NS):                                 # the leader's rows: name left, value right (friends13.c steps the value; "<  value  >" on the focused row)
        r = b.group(f"sRow{k}", sg, b.tl(0, S_Y0 + S_DY * k, LW, S_H), visible=0)["guid"]
        b.rect(f"sBg{k}", r, b.fill(), nr.TILE, nr.TILE_A)
        b.rect(f"sFill{k}", r, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
        b.rect(f"sEd{k}", r, b.tl(0, 0, 6, S_H), nr.ACC, 255, visible=0)
        b.text(f"sNm{k}", r, nr.lm(36, S_H / 2 - 26, 900, 52), "", S_PT, nr.WHITE, tracking=3)
        b.text(f"sVa{k}", r, nr.lm(LW - 24 - 900, S_H / 2 - 26, 900, 52, right=1), "", S_PT, nr.WHITE, align=2, tracking=3)
    # a member's copy: one read-only summary line (no tiles, nothing to press)
    b.text("lSetSum", sg, nr.lm(0, S_Y0 - 10, LW, 110), "", SM_PT, nr.GREY, tracking=3, multiline=1, valign=0, visible=0)
    b.text("lNone", lg, nr.lm(LX, 524, LW - 80, 200), "", nr.pt(20), nr.GREY, tracking=3, multiline=1, valign=0, visible=0)
    # right: FRIENDS
    rg = b.group("rt", a, b.tl(0, 0, 3840, 2160))["guid"]
    nr.section(b, rg, "rSec", RX, RX + RW, SEC_Y, "", "")                   # (v2: the tabs stand where the title was; friends13.c starts the rule after them)
    tabs(b, rg)
    for k in range(3):
        sub_header(b, rg, k)
    for i in range(NR):
        row(b, "r", i, rg, RX, RY0 + RDY * i, RW, RH, fl=True, chip_y=CHIP_Y_R)
    for i in range(NB):
        banner(b, rg, i)
    for i in range(NO):
        offline_row(b, rg, i)
    more_row(b, rg)
    for m in range(LP_NB):
        lp_block(b, rg, m)
    for j in range(LP_NB * 2 * LP_NT):
        lp_tile(b, rg, j)
    b.text("rMore", rg, nr.lm(RX, RY0 + RDY * NR + 24, RW, 40, right=1), "", SM_PT, nr.GREY, align=2, tracking=3)
    b.text("rEmpty", rg, nr.lm(RX, LIST_Y0 + 40, RW, 200), "", nr.pt(20), nr.GREY, tracking=3, multiline=1, valign=0, visible=0)
    nr.scroll_v(b, rg, "rSc", SCX, RY0, LIST_Y1, 0.0, 1.0, visible=0)
    input_field(b, rg)
    messages(b, a)                                                          # MESSAGES (chat), in the left column's empty space
    card(b, a)                                                              # v2: the PLAYER card (left column, instead of PARTY / MESSAGES while it shows)
    nr.focus_frame(b, a, "frFo")                                            # ONE focus outline for both lists (nrui.c nr_frame_at)
    # status + key hint lines (grey small caps above the prompts)
    b.text("msgTx", a, nr.lm(nr.L0, MSG_Y, nr.R1 - nr.L0, 60), "", nr.pt(22), nr.GREY, tracking=3)
    b.text("keyTx", a, nr.lm(nr.L0, KEY_Y, nr.R1 - nr.L0, 44), "", SM_PT, nr.GREY, tracking=3)
    w = {k: copy.deepcopy(v) for k, v in main.items() if k != "items"}
    w["items"] = b.items
    return w


def add_friends13_page(wdir):
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    json.dump(build_page(main), open(os.path.join(wdir, "to1", PAGE + ".widget.json"), "w", encoding="utf-8"), indent=4)
    return 1


def add_friends_button(wdir):
    """group friendsBtn on to1/main-menu and to1/find-match-menu (hidden; t2r-ext shows it in the menus). Returns how many pages got it."""
    n = 0
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    t, _, _ = _templates(main)
    for name in ("main-menu", "find-match-menu"):
        path = os.path.join(wdir, "to1", name + ".widget.json")
        if not os.path.exists(path):
            continue
        page = json.load(open(path, encoding="utf-8"))
        if any(i["name"] == "friendsBtn" for i in page["items"]):
            continue
        anim = next(i for i in page["items"] if i["name"] == "anim-group")
        b = Builder(t)
        g = b.group("friendsBtn", anim["guid"], b.tl(BTN_X, BTN_Y, BTN_W, BTN_H), visible=0, depth=4.5)["guid"]
        b.image("frBlur", g, b.fill(), "general-textures/blur-background.png", 0xFFFFFFFF, 255)
        b.rect("frBg", g, b.fill(), 0xFF000000, 150)
        b.line("frLineL", g, 0, 0, 0, BTN_H, 0xFFFFFFFF, 130, 2.0)
        b.line("frLineR", g, BTN_W, 0, BTN_W, BTN_H, 0xFFFFFFFF, 130, 2.0)
        b.rect("frFill", g, b.fill(), 0xFFFFFFFF, HILITE_A, visible=0)
        b.frame("frKeyEdge", g, b.tl(34, 26, 68, 68), 0xFFE6E6E6, 200, 3.0)
        b.text("frKey", g, b.tl(34, 26, 68, 68), "P", 44, 0xFFE6E6E6, align=1, tracking=0)
        b.image("frKg", g, b.tl(34, 26, 68, 68), "pc/html/pc/p.svg", 0xFFFFFFFF, 255, scaleMode="StretchAspect")   # the game's own key glyph (the ext: P / the pad's triangle)
        b.text("frLabel", g, tlm(130, 20, 620, 80), "FRIENDS", 50, 0xFFE6E6E6, tracking=4)
        b.text("frSub", g, b.tl(BTN_W - 470, 38, 420, 44), "", 30, 0xFF9C9A9A, face="Alternate", align=2, tracking=5)
        b.ellipse("frBadgeBg", g, b.ctr(BTN_W - 590, 60, 52, 52), 0xFFE04848, 255)["visible"] = 0
        b.text("frBadge", g, b.ctr(BTN_W - 590, 60, 52, 52), "", 30, 0xFFFFFFFF, align=1, tracking=0, visible=0)
        b.rect("frHit", g, b.fill(), 0xFFFFFFFF, HIT_A)
        at = next(k for k, i in enumerate(page["items"]) if i["name"] == "versionText") if any(i["name"] == "versionText" for i in page["items"]) else len(page["items"])
        page["items"][at:at] = b.items
        json.dump(page, open(path, "w", encoding="utf-8"), indent=4)
        n += 1
    return n


# ---- the friend / party toast (notifications in the bottom right corner (lifted) for friend invites and party invites): ONE card on the MP menu and FIND MATCH,
# bottom right, above the footer and below the FRIENDS strip, slid / faded in and out by friends13.c (w_pivot x + w_alpha), with a progress line and the key chips Y / N.
TOAST_X, TOAST_Y, TOAST_W, TOAST_H = 2480, 1760, 1240, 180
TOAST_HUD_Y = 1500        # the HUD copy (to1/currency-hud frHud > frToast): above the weapon ring (= friends13.c FT_HY)
TOAST_TONES = (0xFF3FA9F5, 0xFFF0B429, 0xFF7CB494, 0xFFF2625A, 0xFFB4B4B4)     # friend request, party invite, done, refused, info
CHIP_X, CHIP_Y0, CHIP_Y1, CHIP_W, CHIP_H = 868, 26, 98, 340, 62


def add_toast(b, parent, y=TOAST_Y):
    W, H = TOAST_W, TOAST_H
    g = b.group("frToast", parent, b.tl(TOAST_X, y, W, H), visible=0, depth=4.6)["guid"]
    b.image("tBlur", g, b.fill(), "general-textures/blur-background.png", 0xFFFFFFFF, 255)
    b.rect("tBg", g, b.fill(), 0xFF000000, 170)
    b.frame("tEdge", g, b.fill(), 0xFFFFFFFF, 50, 2.0)
    for k, col in enumerate(TOAST_TONES):
        b.rect(f"tAc{k}", g, b.tl(0, 0, 10, H), col, 240, visible=1 if k == 0 else 0)
    b.image("tIc", g, b.tl(44, 46, 88, 88), "streaming/t2r/icons/notify-info.png", 0xFFFFFFFF)
    b.text("tKick", g, tlm(160, 16, 700, 36), "", 26, DIM, face="Alternate", tracking=8)
    b.text("tName", g, tlm(160, 52, 680, 66), "", 52, TEXT, tracking=2)
    b.text("tSub", g, tlm(160, 118, 680, 40), "", 28, LABEL, face="Alternate", tracking=5)
    b.text("tInfo", g, b.tl(160, 52, W - 220, 100), "", 34, TEXT, tracking=2, multiline=1, valign=0, visible=0)
    b.text("tMore", g, tlm(W - 160, 12, 130, 32, right=1), "", 26, DIM, face="Alternate", align=2, tracking=5)
    for k, (cy, key) in enumerate(((CHIP_Y0, "Y"), (CHIP_Y1, "N"))):
        n = "YN"[k]
        b.rect(f"tFill{n}", g, b.tl(CHIP_X - 16, cy, CHIP_W, CHIP_H), 0xFFFFFFFF, 16, visible=0)
        b.frame(f"tKe{n}", g, b.tl(CHIP_X, cy + 5, 52, 52), 0xFFE6E6E6, 210, 3.0)
        b.text(f"tKt{n}", g, b.tl(CHIP_X, cy + 5, 52, 52), key, 32, 0xFFE6E6E6, align=1, tracking=0)
        b.text(f"tLb{n}", g, tlm(CHIP_X + 72, cy, CHIP_W - 100, CHIP_H), "", 32, TEXT, tracking=4)
    b.rect("tBarBg", g, b.tl(0, H - 5, W, 5), 0xFFFFFFFF, 22)
    b.rect("tBar", g, b.tl(0, H - 5, W, 5), 0xFFFFFFFF, 150)
    return g


def add_friends_toast(wdir):
    """group frToast on to1/main-menu and to1/find-match-menu (hidden). Returns how many pages got it."""
    n = 0
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    t, _, _ = _templates(main)
    for name in ("main-menu", "find-match-menu"):
        path = os.path.join(wdir, "to1", name + ".widget.json")
        if not os.path.exists(path):
            continue
        page = json.load(open(path, encoding="utf-8"))
        if any(i["name"] == "frToast" for i in page["items"]):
            continue
        anim = next(i for i in page["items"] if i["name"] == "anim-group")
        b = Builder(t)
        add_toast(b, anim["guid"])
        at = next(k for k, i in enumerate(page["items"]) if i["name"] == "versionText") if any(i["name"] == "versionText" for i in page["items"]) else len(page["items"])
        page["items"][at:at] = b.items
        json.dump(page, open(path, "w", encoding="utf-8"), indent=4)
        n += 1
    # the same card in a match: the HUD page gets a copy,
    # frHud (full page) > frToast, which friends13.c finds through hud_widget("frHud", "frToast", leaf) and drives like the menu one.
    path = os.path.join(wdir, "to1", "currency-hud.widget.json")
    if os.path.exists(path):
        page = json.load(open(path, encoding="utf-8"))
        if not any(i["name"] == "frHud" for i in page["items"]):
            root = next(i for i in page["items"] if i["name"] == "root")
            b = Builder(t)
            top = b.group("frHud", root["guid"], b.tl(0, 0, 3840, 2160))["guid"]
            add_toast(b, top, TOAST_HUD_Y)
            page["items"].extend(b.items)
            json.dump(page, open(path, "w", encoding="utf-8"), indent=4)
            n += 1
    return n


# ---------------------------------------------------------------------------------------------------------------- previews
# An offline stand-in for friends13.c fr_fill (the widgets are filled by the ext in the game): demo(page, state, lang) writes a state into a copy of the page.
RES = 104.0                                          # = friends13.c RKB_RES46 = rank_badge_widgets.reserved(RK_PT, RK_H)
ONLINE_TXT = {1: ("IN THE LAUNCHER", "W LAUNCHERZE"), 2: ("IN THE MENU", "W MENU"), 3: ("SEARCHING FOR A MATCH", "SZUKA MECZU"), 4: ("IN A MATCH", "W MECZU"), 0: ("OFFLINE", "OFFLINE")}


def _fit(by, n, s, box):
    """gu_fit: the text shrinks (about its pivot) to the box, never below 0.6; a plain text that still does not fit is cut with ..."""
    import re
    it = by[n]
    pt0 = it.setdefault("_pt0", it["pointSize"])
    e = nr.est(re.sub("<[^>]*>", "", s), pt0) * 1.06
    sc = min(1.0, box / e) if e else 1.0
    if sc < 0.6 and "<" not in s:
        while len(s) > 3 and nr.est(s + "...", pt0 * 0.6) * 1.06 > box:
            s = s[:-1].rstrip()
        s += "..."
    it["text"] = s
    it["pointSize"] = pt0 * max(sc, 0.6)


def _prompts(by, items):
    """nr.demo_prompts with the prev + next pair (two glyphs): items = [(key, label, on, glyph or 'a+b')], left to right."""
    x = nr.R1
    for k in range(nr.NPROMPT):
        if f"pb{k}" in by:
            by[f"pb{k}"]["visible"] = 0
    for k, (key, label, on, glyph) in enumerate(reversed(items)):
        pair = "+" in glyph
        lw = nr.est(label, nr.PROMPT_PT) * 1.06
        kw = 136 if pair else 64
        tot = 18 + kw + 22 + lw + 34
        g = by[f"pb{k}"]
        g["visible"] = 1
        g["pivotAs.x"] = float(x - tot)
        g["pivotAs.y"] = float(nr.PROMPT_Y - nr.PROMPT_H / 2)
        for s_ in ("T", "B"):
            by[f"pb{k}{s_}"]["rectSizeDelta.width"] = float(tot)
        by[f"pb{k}R"]["pivotAs.x"] = float(tot - 2)
        for s_ in "TBLR":
            by[f"pb{k}{s_}"]["color.a"] = 70 if on else 30
        g1, _, g2 = glyph.partition("+")
        by[f"pb{k}Kg"]["visible"] = 1
        by[f"pb{k}Kg"]["path"] = g1
        by[f"pb{k}Kg"]["color.a"] = 255 if on else 100
        by[f"pb{k}Kg2"]["visible"] = int(pair)
        if pair:
            by[f"pb{k}Kg2"]["path"] = g2
            by[f"pb{k}Kg2"]["color.a"] = 255 if on else 100
        by[f"pb{k}Kb"]["visible"] = 0
        by[f"pb{k}Kt"]["visible"] = 0
        tx = by[f"pb{k}Tx"]
        tx["text"] = label
        tx["pivotAs.x"] = float(18 + kw + 22)
        tx["tint.start"] = tx["tint.end"] = nr.WHITE if on else nr.DIMG
        x -= tot + 28


def _set_row(by, p, i, d, foc, hov=0):
    g = by[f"{p}Row{i}"]
    if d is None:
        g["visible"] = 0
        return
    g["visible"] = 1
    by[f"{p}Ed{i}"]["visible"] = int(bool(d.get("edge")))
    rk = d.get("rk")
    has = rk is not None
    by[f"{p}Rk{i}"]["visible"] = int(has)
    by[f"{p}Rn{i}"]["visible"] = int(has)
    if has:
        by[f"{p}Rk{i}"]["path"] = f"streaming/t2r/icons/rank-{rk}.png"
        by[f"{p}Rn{i}"]["text"] = str(d.get("wk", 0))
    nx = 36.0 + (RES if has else 0.0)
    nbox = 1100.0 - (RES if has else 0.0) - (160.0 if d.get("me") else 0.0)
    nm = by[f"{p}Nm{i}"]
    nm["pivotAs.x"] = nx
    _fit(by, f"{p}Nm{i}", d["name"], nbox)
    yu = by[f"{p}Yu{i}"]
    if d.get("me"):
        w = max(nr.est(d["name"], NAME_PT) * 1.06, 24.0 * len(d["name"].encode("utf-8")))
        w = min(w, nbox)
        yu["text"] = '<font color="#D9D86A">%s</font>' % ("TY" if d.get("pl") else "YOU")
        yu["pivotAs.x"] = nx + w + 36.0
    else:
        yu["text"] = ""
    _fit(by, f"{p}St{i}", d.get("st", ""), 1560.0 if d.get("wide") else 1000.0)
    _fit(by, f"{p}Ac{i}", d.get("ac", "") if (foc or hov) else "", 560.0)
    right = float(by[f"{p}Row{i}"]["rectSizeDelta.width"]) - 24.0
    for k, key in (("Cw", "cw"), ("Ca", "ca"), ("Cg", "cg")):
        t = d.get(key, "")
        bg, tx = by[f"{p}{k}{i}Bg"], by[f"{p}{k}{i}Tx"]
        bg["visible"] = tx["visible"] = int(bool(t))
        if t:
            w = nr.est(t, SM_PT) * 1.06 + 32
            bg["rectSizeDelta.width"] = float(w)
            bg["pivotAs.x"] = right - w
            tx["pivotAs.x"] = right - w + 16
            tx["text"] = t
            right -= w + 10
    by[f"{p}Fill{i}"]["visible"] = int(bool(foc or hov))



REGION_NAME = {"ANY": ("ANY REGION", "DOWOLNY REGION"), "NA": ("NORTH AMERICA", "AMERYKA PÓŁNOCNA"), "EU": ("EUROPE", "EUROPA"), "APAC": ("ASIA PACIFIC", "AZJA I PACYFIK")}


def set_values(S, pl):
    """[(name, value)] of the PARTY SETTINGS rows (= friends13.c fr_set_text)."""
    T = (lambda en, pl_: pl_ if pl else en)
    rg = S.get("pregion") or ""
    lr = REGION_NAME.get(S.get("lregion") or "ANY", REGION_NAME["ANY"])
    reg = (T("AUTO - %s", "AUTO - %s") % (lr[1] if pl else lr[0])) if not rg else REGION_NAME[rg][1 if pl else 0]
    return [(T("MEMBERS CAN INVITE", "CZŁONKOWIE MOGĄ ZAPRASZAĆ"), T("ON", "WŁ.") if S.get("popen") else T("OFF", "WYŁ.")),
            (T("JOIN", "DOŁĄCZANIE"), [T("OPEN", "OTWARTE"), T("ASK TO JOIN", "NA PROŚBĘ"), T("INVITE ONLY", "TYLKO ZAPROSZENIA")][S.get("pjoin", 1)]),
            (T("REGION", "REGION"), reg),
            (T("AUTO-READY", "AUTO-GOTOWOŚĆ"), T("ON", "WŁ.") if S.get("pauto") else T("OFF", "WYŁ."))]


def set_on(S, k):
    """The accent edge: a setting that is switched on / not the plain default."""
    return [bool(S.get("popen")), S.get("pjoin", 1) == 0, bool(S.get("pregion")), bool(S.get("pauto"))][k]


def set_help(S, pl, k):
    """The PARTY SETTINGS section's right-hand line: what the focused setting does (= friends13.c fr_set_help)."""
    T = (lambda en, pl_: pl_ if pl else en)
    if k == 0:
        return T("PARTY MEMBERS INVITE THEIR OWN FRIENDS", "CZŁONKOWIE ZAPRASZAJĄ SWOICH ZNAJOMYCH")
    if k == 1:
        return [T("FRIENDS OF THE PARTY JOIN WITHOUT ASKING", "ZNAJOMI GRUPY DOŁĄCZAJĄ BEZ PYTANIA"), T("FRIENDS OF THE PARTY ASK - YOU LET THEM IN", "ZNAJOMI GRUPY PROSZĄ - TY ICH WPUSZCZASZ"),
                T("NOBODY JOINS WITHOUT AN INVITE", "NIKT NIE DOŁĄCZY BEZ ZAPROSZENIA")][S.get("pjoin", 1)]
    if k == 2:
        return T("YOUR PICK FROM OPTIONS - THE WHOLE PARTY USES IT", "TWÓJ WYBÓR Z OPCJI - CAŁA GRUPA GO UŻYWA") if not S.get("pregion") else T("THE WHOLE PARTY SEARCHES IN THIS REGION", "CAŁA GRUPA SZUKA W TYM REGIONIE")
    if k == 3:
        return T("YOUR FIND MATCH READIES EVERYONE", "TWOJE ZNAJDŹ MECZ USTAWIA WSZYSTKICH JAKO GOTOWYCH")
    return ""

def demo(page, S, pl=0):
    """S: me (name, id), party = [dict(name, rk, wk, me, leader, ready, pres)] or None, searching, pmax, friends = [dict(name, rk, wk, pres, party)], invites / requests / out = [dict(name, rk, wk)],
    foc = (col, row), off, typing = text or None, hover = (col, row) or None, msg."""
    import copy as _c
    T = (lambda en, pl_: pl_ if pl else en)
    w = _c.deepcopy(page)
    by = {i["name"]: i for i in w["items"]}
    nr.demo_header(by, T("MULTIPLAYER", "TRYB WIELOOSOBOWY"), T("FRIENDS", "ZNAJOMI"))
    _fit(by, "hdMe", S["me"][0], 1300.0)
    _fit(by, "hdId", T("YOUR FRIEND ID  %s", "TWOJE ID  %s") % S["me"][1], 1400.0)

    def stat(p):
        txt = ONLINE_TXT[p][pl]
        return '<font color="#F0F0F0">%s</font>' % txt if p else txt
    party = S.get("party")
    typing = S.get("typing") is not None
    # left
    # PARTY: the members, READY UP (members only: the leader starts the search from FIND MATCH, the hint sits on the leader's own row), LEAVE / DISBAND.
    # PARTY SETTINGS (own section under them, friends13.h fr13_set_n): MEMBERS CAN INVITE, JOIN, REGION, AUTO-READY. The leader steps the values (compact rows,
    # focus walks on into them); a member reads one summary line. S: popen / pjoin (0 open, 1 ask, 2 invite only) / pregion ("" = the leader's pick) / lregion / pauto.
    fcol, frow = S["foc"]
    me_leader = bool(party and any(m.get("me") and m.get("leader") for m in party))
    me_ready = bool(party and any(m.get("me") and m.get("ready") for m in party))
    nm = len(party) if party else 0
    pn = nm + (0 if me_leader else 1) + 1 if party else 0               # rows in the PARTY section
    rdy_i, lv_i = (-1 if me_leader else nm), nm + (0 if me_leader else 1)
    ns = (NS if S.get("pjoin") is not None else 1) if party and S.get("popen") is not None else 0
    ln = pn + (ns if me_leader else 0)                                    # focusable rows
    by["lNone"]["visible"] = int(not pn)
    by["lNone"]["text"] = T("NO PARTY YET. INVITE A FRIEND FROM THE LIST ON THE RIGHT - A PARTY QUEUES TOGETHER AND PLAYS ON ONE TEAM.",
                          "JESZCZE NIE MASZ GRUPY. ZAPROŚ ZNAJOMEGO Z LISTY PO PRAWEJ - GRUPA SZUKA MECZU RAZEM I GRA W JEDNEJ DRUŻYNIE.")
    right = ""
    if party:
        right = "%d / %d%s" % (len(party), S.get("pmax", 4), T("  |  SEARCHING", "  |  SZUKA MECZU") if S.get("searching") else "")
    nr.demo_section(by, "lSec", LX, LX + LW, T("PARTY", "GRUPA"), right)
    for i in range(NL):
        foc = fcol == 0 and frow == i
        hov = S.get("hover") == (0, i)
        by[f"lRow{i}"]["pivotAs.y"] = float(ly(i, pn))
        if i >= pn:
            _set_row(by, "l", i, None, 0)
            continue
        if i < nm:
            m = party[i]
            st = stat(m["pres"])
            if m.get("me") and m.get("leader"):
                st += T("  |  YOU START THE SEARCH FROM FIND MATCH", "  |  SZUKANIE ZACZYNASZ W ZNAJDŹ MECZ")
            d = dict(name=m["name"], rk=m.get("rk", 0), wk=m.get("wk", 0), st=st, me=m.get("me"), pl=pl, edge=m.get("ready") or m.get("leader") or m.get("me"),
                     ac=T("MAKE LEADER", "ZOSTAŃ LIDEREM") if me_leader and not m.get("me") else "",
                     cg=T("LEADER", "LIDER") if m.get("leader") else "" if m.get("ready") else T("NOT READY", "NIEGOTOWY"),
                     ca=T("READY", "GOTOWY") if m.get("ready") and not m.get("leader") else "")
        elif i == rdy_i:
            d = dict(name=T("UNREADY", "NIEGOTOWY") if me_ready else T("READY UP", "GOTOWY"), wide=1, edge=me_ready,
                     st=T("THE LEADER STARTS THE SEARCH AND THE READY PARTY GOES IN TOGETHER", "LIDER ZACZYNA SZUKANIE, A GOTOWA GRUPA IDZIE RAZEM"))
        else:
            d = dict(name=T("DISBAND PARTY", "ROZWIĄŻ GRUPĘ") if me_leader else T("LEAVE PARTY", "OPUŚĆ GRUPĘ"), wide=1,
                     st=T("THE PARTY ENDS FOR EVERYONE", "GRUPA KOŃCZY SIĘ DLA WSZYSTKICH") if me_leader else T("YOU STAY A FRIEND OF EVERYONE IN IT", "ZOSTAJESZ ZNAJOMYM WSZYSTKICH Z GRUPY"))
        _set_row(by, "l", i, d, foc, hov)
    # PARTY SETTINGS
    by["lSet"]["visible"] = int(ns > 0)
    sk = frow - pn if fcol == 0 and me_leader and pn <= frow < pn + ns else -1
    if ns:
        by["lSet"]["pivotAs.y"] = float(set_y(pn))
        vals = set_values(S, pl)
        help_ = set_help(S, pl, sk) if me_leader else T("THE LEADER CHANGES THESE", "ZMIENIA JE LIDER")
        nr.demo_section(by, "lSetSec", 0, LW, T("PARTY SETTINGS", "USTAWIENIA GRUPY"), help_)
        by["lSetSum"]["visible"] = int(not me_leader)
        if not me_leader:
            by["lSetSum"]["text"] = "   |   ".join('%s: <font color="#F0F0F0">%s</font>' % (n_, v_) for n_, v_ in vals[:ns])
        for k in range(NS):
            on_ = me_leader and k < ns
            by[f"sRow{k}"]["visible"] = int(on_)
            if not on_:
                continue
            n_, v_ = vals[k]
            f_ = k == sk or S.get("hover") == (0, pn + k)
            by[f"sNm{k}"]["text"] = n_
            by[f"sVa{k}"]["text"] = ("<   %s   >" % v_) if k == sk else v_
            by[f"sFill{k}"]["visible"] = int(f_)
            by[f"sEd{k}"]["visible"] = int(set_on(S, k))
    # right: row 0 ADD FRIEND, party invites, requests, friends (online first), requests sent
    rows = [("add", None)] + [("pinv", x) for x in S.get("invites", [])] + [("pask", x) for x in S.get("pasks", [])] + [("req", x) for x in S.get("requests", [])] + \
           [("fr", x) for x in S.get("friends", [])] + [("out", x) for x in S.get("out", [])]
    off = S.get("off", 0)
    on = sum(1 for x in S.get("friends", []) if x["pres"] > 0)
    nr.demo_section(by, "rSec", RX, RX + RW, T("FRIENDS", "ZNAJOMI"), T("%d ONLINE  |  %d FRIENDS", "%d ONLINE  |  %d ZNAJOMYCH") % (on, len(S.get("friends", []))))
    for i in range(NR):
        idx = off + i
        foc = fcol == 1 and frow == idx
        hov = S.get("hover") == (1, i)
        if idx >= len(rows):
            _set_row(by, "r", i, None, 0)
            continue
        kind, x = rows[idx]
        if kind == "add":
            d = None if typing else dict(name=T("ADD A FRIEND", "DODAJ ZNAJOMEGO"), st=T("BY PLAYER NAME OR STEAM ID", "PO NAZWIE GRACZA LUB ID STEAM"), ac=T("TYPE A NAME", "WPISZ NAZWĘ"))
        elif kind == "pinv":
            d = dict(name=x["name"], rk=x.get("rk", 0), wk=x.get("wk", 0), st=T("INVITED YOU TO A PARTY", "ZAPRASZA CIĘ DO GRUPY"), cw=T("INVITE", "ZAPROSZENIE"), ac=T("JOIN PARTY", "DOŁĄCZ DO GRUPY"))
        elif kind == "pask":
            d = dict(name=x["name"], rk=x.get("rk", 0), wk=x.get("wk", 0), st=T("ASKS TO JOIN YOUR PARTY", "PROSI O DOŁĄCZENIE DO GRUPY"), cw=T("REQUEST", "PROŚBA"), ac=T("LET IN", "WPUŚĆ"))
        elif kind == "req":
            d = dict(name=x["name"], rk=x.get("rk", 0), wk=x.get("wk", 0), st=T("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ TWOIM ZNAJOMYM"), cw=T("REQUEST", "PROŚBA"), ac=T("ACCEPT", "PRZYJMIJ"))
        elif kind == "fr":
            pj = x.get("pj", 0) if x["pres"] > 0 and not x.get("party") and not x.get("pasked") else 0      # (= friends13.h fr13_friend_join)
            d = dict(name=x["name"], rk=x.get("rk", 0), wk=x.get("wk", 0), st=stat(x["pres"]),
                     cg=T("IN YOUR PARTY", "W TWOJEJ GRUPIE") if x.get("party") else T("ASKED TO JOIN", "PROŚBA WYSŁANA") if x.get("pasked") else "",
                     ac=T("JOIN PARTY", "DOŁĄCZ DO GRUPY") if pj == 1 else T("ASK TO JOIN", "POPROŚ O DOŁĄCZENIE") if pj == 2 else
                     T("INVITE TO PARTY", "ZAPROŚ DO GRUPY") if x["pres"] > 0 and not x.get("party") else "")
        else:
            d = dict(name=x["name"], rk=x.get("rk", 0), wk=x.get("wk", 0), st=T("REQUEST SENT - WAITING FOR AN ANSWER", "ZAPROSZENIE WYSŁANE - CZEKA NA ODPOWIEDŹ"))
        _set_row(by, "r", i, d, foc, hov)
    more = len(rows) - (off + NR)
    by["rMore"]["text"] = (T("+ %d MORE", "+ JESZCZE %d") % more) if more > 0 else ""
    sc = len(rows) > NR
    by["rScT"]["visible"] = by["rScH"]["visible"] = int(sc)
    if sc:
        y0, y1 = RY0, RY0 + RDY * NR
        by["rScH"]["pivotAs.y"] = float(y0 + (y1 - y0) * off / len(rows))
        by["rScH"]["rectSizeDelta.height"] = float(max(8.0, (y1 - y0) * NR / len(rows)))
    # the field
    if typing:
        t = S["typing"]
        by["inp"]["visible"] = 1
        by["inpLbl"]["text"] = T("ADD A FRIEND  -  PLAYER NAME OR STEAM ID", "DODAJ ZNAJOMEGO  -  NAZWA GRACZA LUB ID STEAM")
        by["inpCnt"]["text"] = "%d / 31" % len(t)
        by["inpKey"]["text"] = T("ENTER SENDS", "ENTER WYSYŁA")
        by["inpTx"]["text"] = t + '<font color="#F0F0F0">|</font>'
        by["inpPh"]["text"] = T("TYPE A NAME OR A STEAM ID", "WPISZ NAZWĘ LUB ID STEAM") if not t else ""
    # the focus outline
    if not typing:
        if fcol == 1:
            nr.demo_frame(by, "frFo", RX, RY0 + RDY * (frow - off), RW, RH)
        else:
            if frow < pn:
                nr.demo_frame(by, "frFo", LX, ly(frow, pn), LW, RH)
            else:
                nr.demo_frame(by, "frFo", LX, set_y(pn) + S_Y0 + S_DY * (frow - pn), LW, S_H)
    # prompts
    pri = sec = ""
    if fcol == 1 and frow < len(rows):
        k_, x_ = rows[frow]
        fpj = x_.get("pj", 0) if k_ == "fr" and x_["pres"] > 0 and not x_.get("party") and not x_.get("pasked") else 0
        pri = {"add": T("ADD A FRIEND", "DODAJ ZNAJOMEGO"), "pinv": T("JOIN PARTY", "DOŁĄCZ DO GRUPY"), "pask": T("LET IN", "WPUŚĆ"), "req": T("ACCEPT", "PRZYJMIJ"),
               "fr": T("JOIN PARTY", "DOŁĄCZ DO GRUPY") if fpj == 1 else T("ASK TO JOIN", "POPROŚ O DOŁĄCZENIE") if fpj == 2 else
               T("INVITE TO PARTY", "ZAPROŚ DO GRUPY") if k_ == "fr" and x_["pres"] > 0 and not x_.get("party") else "", "out": ""}[k_]
        sec = {"add": "", "pinv": T("DECLINE", "ODRZUĆ"), "pask": T("SAY NO", "ODMÓW"), "req": T("DECLINE", "ODRZUĆ"), "fr": T("REMOVE FRIEND", "USUŃ ZNAJOMEGO"), "out": T("CANCEL REQUEST", "ANULUJ ZAPROSZENIE")}[k_]
    elif fcol == 0 and party:
        if frow < len(party) and me_leader and not party[frow].get("me"):
            pri, sec = T("MAKE LEADER", "ZOSTAŃ LIDEREM"), T("KICK", "WYRZUĆ")
        elif frow == rdy_i:
            pri = T("UNREADY", "NIEGOTOWY") if me_ready else T("READY UP", "GOTOWY")
        elif frow == lv_i:
            pri = T("DISBAND PARTY", "ROZWIĄŻ GRUPĘ") if me_leader else T("LEAVE PARTY", "OPUŚĆ GRUPĘ")
        elif sk >= 0:
            pri, sec = T("CHANGE", "ZMIEŃ"), (T("PREVIOUS", "POPRZEDNIA") if sk == 2 else "")
    if typing:
        pri = sec = ""
    _prompts(by, [("menu:select", T("SEND", "WYŚLIJ") if typing else (pri or T("SELECT", "WYBIERZ")), typing or bool(pri), "menu:select"),
                  ("menu:action", sec or T("ACTION", "AKCJA"), bool(sec), "menu:action"),
                  ("menu:prev+menu:next", T("SWITCH LIST", "ZMIEŃ LISTĘ"), bool(ln) and not typing, "menu:prev+menu:next"),
                  ("menu:back", T("BACK", "WSTECZ"), True, "menu:back")])
    by["msgTx"]["text"] = S.get("msg", "")
    key = (T("ENTER SEND     ESC CANCEL     CTRL+V PASTE     LEFT / RIGHT / HOME / END MOVE     BACKSPACE / DELETE ERASE",
             "ENTER WYŚLIJ     ESC ANULUJ     CTRL+V WKLEJ     STRZAŁKI / HOME / END PRZESUWAJĄ     BACKSPACE / DELETE KASUJE") if typing else
           T("CLICK OR W / S SELECT     ENTER OR THE PROMPT BELOW DOES IT     X SECOND ACTION     R READY     L LEAVE PARTY     TAB SWITCH LIST     P OR ESC CLOSE",
             "KLIKNIJ LUB W / S ZAZNACZ     ENTER LUB PRZYCISK NA DOLE WYKONUJE     X DRUGA AKCJA     R GOTOWY     L OPUŚĆ GRUPĘ     TAB ZMIEŃ LISTĘ     P LUB ESC ZAMKNIJ"))
    _fit(by, "keyTx", key, 3500.0)
    _fit(by, "msgTx", S.get("msg", ""), 3500.0)
    return w


def states():
    friends = [dict(name="Bo", rk=1, wk=4, pres=2, party=1), dict(name="Ilsa", rk=2, wk=9, pres=3), dict(name="Mara", rk=0, wk=1, pres=4),
               dict(name="Kit", rk=3, wk=12, pres=1), dict(name="Rook", rk=0, wk=0, pres=0), dict(name="Tal", rk=4, wk=21, pres=0)]
    party3 = [dict(name="Vex", rk=2, wk=7, me=1, leader=1, ready=1, pres=2), dict(name="Bo", rk=1, wk=4, ready=1, pres=2), dict(name="June", rk=0, wk=2, ready=0, pres=2)]
    base = dict(me=("Vex", "7656119800000000"), friends=friends, invites=[dict(name="Wren", rk=1, wk=3)], requests=[dict(name="Dax", rk=0, wk=0)], out=[dict(name="Pia", rk=0, wk=0)])
    st = {}
    st["party"] = dict(base, party=party3, foc=(0, 1), msg="PARTY INVITE SENT")
    member = [dict(name="Bo", rk=1, wk=4, leader=1, ready=1, pres=2), dict(name="Vex", rk=2, wk=7, me=1, ready=1, pres=2), dict(name="June", rk=0, wk=2, ready=0, pres=3)]
    st["party-member-friends"] = dict(base, party=member, foc=(1, 3), searching=1)
    st["typing"] = dict(base, party=party3, foc=(1, 0), typing="Rook_Ma")
    st["empty"] = dict(base, party=None, foc=(1, 2))
    st["scroll"] = dict(base, party=party3, foc=(1, 8), off=2, friends=friends + [dict(name="Nora", rk=1, wk=5, pres=0), dict(name="Sol", rk=0, wk=1, pres=0)])
    st["long-pl"] = dict(me=("Aleksandra-Wiktoria_Kowalczyk-Nowak", "7656119800000000"), foc=(1, 3), msg="NIE ZNALEZIONO GRACZA O TEJ NAZWIE LUB ID STEAM",
                         party=[dict(name="Aleksandra-Wiktoria_Kowalczyk-Nowak", rk=2, wk=7, me=1, leader=1, ready=1, pres=3), dict(name="Zażółć_Gęślą_Jaźń_Wojciechowski", rk=1, wk=4, ready=1, pres=2),
                                dict(name="Przemysław Krzysztofowicz", rk=0, wk=2, ready=0, pres=4)],
                         invites=[dict(name="Bartłomiej Świątkowski-Wiśniewski", rk=1, wk=3)], requests=[dict(name="Małgorzata Żurawska", rk=0, wk=0)],
                         friends=[dict(name="Wojciech Szczęśniak-Kowalewski", rk=2, wk=40, pres=3, party=1), dict(name="Ćma", rk=0, wk=1, pres=0)], out=[dict(name="Józef Ślusarczyk", rk=0, wk=0)])
    return st


# ---- v2 previews: an offline stand-in for friends13v2.c (fr2_fill_right, fr2_card_fill, fr2_tabs_fill). S2 extends the demo() state with:
#   tab 0 FRIENDS / 1 INVITES / 2 LAST PLAYERS, blk (BLOCKED PLAYERS), side (0 WLF / 1 Seraphites), friends: fac (1 WLF / 2 Seraphites), seen (seconds), mi (map img + name,
#   isint, left, lv, st, pr, need, team, n, max), pm = [dict(name, v, c, k)], lp = [dict(map, isint, age, mine=[...], enemy=[...])], card = dict(name, fac, rel, team, lines, acts),
#   foc = (col, focus index), unfold.
FR2_LOOK = {0: ("militia-female-12", "militia-female-13", "militia-male-05", "militia-male-08", "militia-male-11", "militia-male-12", "militia-male-13", "militia-male-14"),
            1: ("scar-female-09", "scar-female-11", "scar-male-01", "scar-male-02", "scar-male-06", "scar-male-09", "scar-male-12", "scar-male-13")}      # = friends13v2.c FR2_LOOK
FR2_RANK = (("FRESH", "ŚWIEŻAK"), ("ROOKIE", "NOWICJUSZ"), ("SCRAPPER", "ZAWADIAKA"), ("SURVIVOR", "OCALAŁY"), ("BLOODED", "SKRWAWIONY"), ("SEASONED", "DOŚWIADCZONY"),
            ("VETERAN", "WETERAN"), ("HUNTER", "ŁOWCA"), ("HARDENED", "ZAHARTOWANY"), ("GHOST", "DUCH"))
OFF_FOLD = 3


def fr2_portrait(name, side, rk):
    import zlib
    return "streaming/t2r/icons/fr-p-%s-%d.png" % (FR2_LOOK[side & 1][zlib.crc32(name.encode("utf-8")) % 8], max(0, min(9, rk)))


def fr2_logo(side):
    return FL_IMG["S" if side else "W"]


def _side(fac, dflt):
    return 0 if fac == 1 else 1 if fac == 2 else dflt


def _chip(by, base, t, right, pts=SM_PT):
    """nrui.c nr_chip right-aligned at `right`; returns the width (0 = hidden)."""
    bg, tx = by[base + "Bg"], by[base + "Tx"]
    bg["visible"] = tx["visible"] = int(bool(t))
    if not t:
        return 0.0
    w = nr.est(t, pts) * 1.06 + 32
    bg["rectSizeDelta.width"] = float(w)
    bg["pivotAs.x"] = right - w
    tx["pivotAs.x"] = right - w + 16
    tx["text"] = t
    return w


def _row2(by, i, d, foc, hov, y, pl):
    """friends13.c fr_set_row_at for a right row (v2: portrait, rank title after the name, clan logo)."""
    g = by[f"rRow{i}"]
    if d is None:
        g["visible"] = 0
        return
    g["visible"] = 1
    g["pivotAs.y"] = float(y)
    by[f"rEd{i}"]["visible"] = 0
    pt = d.get("pt")
    by[f"rPt{i}"]["visible"] = int(bool(pt))
    if pt:
        by[f"rPt{i}"]["path"] = pt
    by[f"rFl{i}"]["visible"] = int(bool(d.get("fl")))
    if d.get("fl"):
        by[f"rFl{i}"]["path"] = d["fl"]
    by[f"rRk{i}"]["visible"] = by[f"rRn{i}"]["visible"] = 0
    nx = PT_NX if pt else 36.0
    nbox = 1100.0 - (nx - 36.0) - (260.0 if d.get("tt") else 0.0)
    by[f"rNm{i}"]["pivotAs.x"] = nx
    _fit(by, f"rNm{i}", d["name"], nbox)
    if d.get("tt"):
        w = min(max(nr.est(d["name"], NAME_PT) * 1.06, 24.0 * len(d["name"].encode("utf-8"))), nbox)
        by[f"rYu{i}"]["text"] = '<font color="#8C8C8C">%s</font>' % d["tt"]
        by[f"rYu{i}"]["pivotAs.x"] = nx + w + 36.0
    else:
        by[f"rYu{i}"]["text"] = ""
    by[f"rSt{i}"]["pivotAs.x"] = nx
    _fit(by, f"rSt{i}", d.get("st", ""), 1000.0 - (nx - 36.0))
    _fit(by, f"rAc{i}", d.get("ac", "") if (foc or hov) else "", 560.0)
    right = RW - 24.0
    for k, key in (("Cw", "cw"), ("Ca", "ca"), ("Cg", "cg")):
        w = _chip(by, f"r{k}{i}", d.get(key, ""), right)
        if w:
            right -= w + 10
    by[f"rFill{i}"]["visible"] = int(bool(foc or hov))


def demo2(page, S, pl=0):
    T = (lambda en, pl_: pl_ if pl else en)
    side = S.get("side", 0)
    # the left column: demo()'s PARTY (members with portraits, your side's looks), then the card over it
    S0 = dict(S, friends=[], invites=[], requests=[], out=[], pasks=[], foc=S["foc"] if S["foc"][0] == 0 and not S.get("card") else (1, 99))
    w = demo(page, S0, pl)
    by = {i["name"]: i for i in w["items"]}
    for i in range(NL):
        if by[f"lRow{i}"]["visible"] and S.get("party") and i < len(S["party"]):
            m = S["party"][i]
            by[f"lPt{i}"]["visible"] = 1
            by[f"lPt{i}"]["path"] = fr2_portrait(m["name"], side, m.get("rk", 0))
            by[f"lRk{i}"]["visible"] = by[f"lRn{i}"]["visible"] = 0
            by[f"lNm{i}"]["pivotAs.x"] = PT_NX
            by[f"lSt{i}"]["pivotAs.x"] = PT_NX
            if not m.get("me"):
                w_ = nr.est(m["name"], NAME_PT) * 1.06
                by[f"lYu{i}"]["text"] = '<font color="#8C8C8C">%s</font>' % FR2_RANK[m.get("rk", 0)][pl]
                by[f"lYu{i}"]["pivotAs.x"] = PT_NX + max(w_, 24.0 * len(m["name"])) + 36.0
            else:
                by[f"lYu{i}"]["pivotAs.x"] = PT_NX + nr.est(m["name"], NAME_PT) * 1.06 + 28.0
    fcol, frow = S["foc"]
    hide = lambda n: by[n].__setitem__("visible", 0)
    # tabs
    blk = S.get("blk")
    tab = S.get("tab", 0)
    badge = len(S.get("invites", [])) + len(S.get("requests", [])) + len(S.get("pasks", []))
    x = RX
    for k, lbl in enumerate(TABS):
        t = lbl[pl]
        it = by[f"tbT{k}"]
        it["visible"] = int(not blk)
        it["text"] = '<font color="%s">%s</font>' % ("#F0F0F0" if k == tab else "#8C8C8C", t)
        it["pivotAs.x"] = float(x)
        tw = nr.est(t, TAB_PT) * 1.06
        if k == tab:
            by["tbUl"]["pivotAs.x"] = float(x)
            by["tbUl"]["rectSizeDelta.width"] = float(tw)
        x += tw
        if k == 1:
            on = badge > 0 and not blk
            by["tbBb"]["visible"] = by["tbBn"]["visible"] = int(on)
            if on:
                by["tbBn"]["text"] = str(badge)
                by["tbBb"]["pivotAs.x"] = by["tbBn"]["pivotAs.x"] = float(x + 40)
                x += 68
        x += TAB_GAP
    by["tbUl"]["visible"] = int(not blk)
    fr = S.get("friends", [])
    grp = lambda f: 2 if f["pres"] == 0 else 1 if f["pres"] == 4 and f.get("mi") else 0
    if blk:
        nr.demo_section(by, "rSec", RX, RX + RW, T("BLOCKED AND MUTED", "ZABLOKOWANI I WYCISZENI"), str(len(S.get("pm", []))))
    else:
        rt = [T("%d OF %d ONLINE", "%d Z %d ONLINE") % (sum(1 for f in fr if f["pres"] > 0), len(fr)), T("%d WAITING", "OCZEKUJE: %d") % badge,
              T("LAST %d MATCHES", "OSTATNIE MECZE: %d") % len(S.get("lp", []))][tab]
        nr.demo_section(by, "rSec", x - TAB_GAP - 40, RX + RW, "", rt)
    for i in range(NR):
        _row2(by, i, None, 0, 0, 0, pl)
    for n in [f"bRow{i}" for i in range(NB)] + [f"oRow{i}" for i in range(NO)] + ["oMr"] + [f"rH{k}" for k in range(3)] + [f"lpB{m}" for m in range(LP_NB)] + \
             [f"lpT{j}" for j in range(LP_NB * 2 * LP_NT)] + ["rMore", "rEmpty"]:
        hide(n)
    by["rScT"]["visible"] = by["rScH"]["visible"] = 0
    ff = None
    y = LIST_Y0
    if not blk and tab == 2:
        # LAST PLAYERS: match blocks, your team left (blue), the enemy right (red)
        ti = 0
        for b_, L in enumerate(S.get("lp", [])[:LP_NB]):
            n_ = max(len(L["mine"]), len(L["enemy"]))
            g = by[f"lpB{b_}"]
            g["visible"] = 1
            g["pivotAs.y"] = float(y)
            mode = T("INTERROGATION", "PRZESŁUCHANIE") if L["isint"] else T("SUPPLY RAID", "ATAK PO ZAPASY")
            nr.demo_section(by, f"lpB{b_}s", 0, RW, "%s   %s   %s" % (L["map"], mode, L["age"]), "")
            by[f"lpY{b_}"]["text"] = T("YOUR TEAM", "TWOJA DRUŻYNA")
            by[f"lpE{b_}"]["text"] = T("ENEMY TEAM", "DRUŻYNA WROGA")
            for s_, lst in enumerate((L["mine"], L["enemy"])):
                for k, P in enumerate(lst[:LP_NT]):
                    j = b_ * 2 * LP_NT + s_ * LP_NT + k
                    tx, ty = RX + s_ * (LP_TW + LP_GAP), y + LP_HDR + LP_TDY * k
                    t = by[f"lpT{j}"]
                    t["visible"] = 1
                    t["pivotAs.x"], t["pivotAs.y"] = float(tx), float(ty)
                    psd = _side(P.get("fac", 0), (1 - side) if s_ else side)
                    by[f"lpTPt{j}"]["path"] = fr2_portrait(P["name"], psd, P.get("rk", 0))
                    _fit(by, f"lpTNm{j}", P["name"], LP_TW - 420.0)
                    by[f"lpTTt{j}"]["text"] = FR2_RANK[P.get("rk", 0)][pl]
                    _chip(by, f"lpTC{j}", P.get("chip", ""), LP_TW - 14.0, nr.pt(14))
                    f_ = fcol == 1 and frow == ti
                    by[f"lpTFill{j}"]["visible"] = int(f_)
                    if f_:
                        ff = (tx, ty, LP_TW, LP_TH)
                    ti += 1
            y += LP_HDR + LP_TDY * n_ + 24
    else:
        # the display list
        E = []
        if blk:
            E = [("blk", p) for p in S.get("pm", [])]
        elif tab == 1:
            E = [("add", None)] + [("pinv", x_) for x_ in S.get("invites", [])] + [("pask", x_) for x_ in S.get("pasks", [])] + [("req", x_) for x_ in S.get("requests", [])] + \
                [("out", x_) for x_ in S.get("out", [])]
        else:
            for gi in range(3):
                mem = [f for f in fr if grp(f) == gi]
                if not mem:
                    continue
                E.append(("hdr", (gi, len(mem))))
                shown = mem if gi < 2 or S.get("unfold") else mem[:OFF_FOLD]
                E += [(("on", "ban", "off")[gi], f) for f in shown]
                if gi == 2 and not S.get("unfold") and len(mem) > OFF_FOLD:
                    E.append(("more", len(mem) - OFF_FOLD))
        non = nban = noff = nhdr = 0
        fi = -1
        for kind, v in E:
            if kind != "hdr":
                fi += 1
            h = HDR_H if kind == "hdr" else OFF_H if kind == "off" else MORE_H if kind == "more" else RH
            dy = HDR_H if kind == "hdr" else OFF_DY if kind == "off" else MORE_DY if kind == "more" else RDY
            if y + h > LIST_Y1:
                break
            f_ = kind != "hdr" and fcol == 1 and frow == fi
            if kind == "hdr":
                gi, cnt = v
                g = by[f"rH{nhdr}"]
                g["visible"] = 1
                g["pivotAs.y"] = float(y)
                lbl = (("ONLINE", "ONLINE"), ("IN A MATCH", "W MECZU"), ("OFFLINE", "OFFLINE"))[gi][pl]
                more = (T("+ %d MORE", "+ JESZCZE %d") % (cnt - OFF_FOLD)) if gi == 2 and not S.get("unfold") and cnt > OFF_FOLD else ""
                nr.demo_section(by, f"rH{nhdr}s", 0, RW, "%s  %d" % (lbl, cnt), more)
                nhdr += 1
            elif kind == "on":
                fs = _side(v.get("fac", 0), side)
                st = '<font color="#F0F0F0">%s</font>' % ONLINE_TXT[v["pres"]][pl]
                ac = T("JOIN PARTY", "DOŁĄCZ DO GRUPY") if v.get("pj") == 1 else T("INVITE TO PARTY", "ZAPROŚ DO GRUPY") if not v.get("party") else ""
                d = dict(name=v["name"], st=st, pt=fr2_portrait(v["name"], fs, v.get("rk", 0)), tt=FR2_RANK[v.get("rk", 0)][pl], fl=fr2_logo(fs) if v.get("fac") else None,
                         cg=T("IN YOUR PARTY", "W TWOJEJ GRUPIE") if v.get("party") else v.get("cg", ""), ac=ac)
                _row2(by, non, d, f_, 0, y, pl)
                non += 1
            elif kind == "ban":
                s_ = nban
                nban += 1
                fs = _side(v.get("fac", 0), side)
                mi = v["mi"]
                by[f"bRow{s_}"]["visible"] = 1
                by[f"bRow{s_}"]["pivotAs.y"] = float(y)
                by[f"bIm{s_}"]["visible"] = int(bool(mi.get("img")))
                if mi.get("img"):
                    by[f"bIm{s_}"]["path"] = "streaming/t2r/icons/fr-ban-%s.png" % mi["img"]
                by[f"bPt{s_}"]["path"] = fr2_portrait(v["name"], fs, v.get("rk", 0))
                _fit(by, f"bNm{s_}", v["name"], 700.0)
                nw = min(700.0, nr.est(v["name"], NAME_PT) * 1.06)
                by[f"bTt{s_}"]["text"] = FR2_RANK[v.get("rk", 0)][pl]
                by[f"bTt{s_}"]["pivotAs.x"] = PT_NX + nw + 36.0
                mode = T("INTERROGATION", "PRZESŁUCHANIE") if mi["isint"] else T("SUPPLY RAID", "ATAK PO ZAPASY")
                _fit(by, f"bMp{s_}", '%s   <font color="#8C8C8C">%s</font>' % (mi["map"], mode), 900.0)
                r = RW - 28.0
                tm = "%d:%02d" % (mi["left"] // 60, mi["left"] % 60) if mi.get("left", -1) >= 0 else ""
                by[f"bTm{s_}"]["text"] = tm
                tw = nr.est(tm, nr.pt(22)) * 1.06 if tm else 0.0
                op = mi["max"] - mi["n"] if mi.get("max", 0) > mi.get("n", 0) else 0
                _chip(by, f"bCs{s_}", (T("1 SLOT OPEN", "1 WOLNE MIEJSCE") if op == 1 else T("%d SLOTS OPEN", "WOLNE MIEJSCA: %d") % op) if op else "", r - tw - (20.0 if tw else 0.0))
                me = mi.get("team", 0) & 1
                en = 1 - me
                if mi["isint"]:
                    need = mi.get("need", 1) or 1
                    for k in range(2):
                        t_ = en if k else me
                        seg = max(0, min(5, mi["pr"][t_] * 5 // need))
                        pip = max(0, min(3, mi["st"][t_]))
                        im = by[f"bI{k}{s_}"]
                        im["visible"] = 1
                        im["path"] = "streaming/t2r/icons/fr-int-%s-%d-%d.png" % ("r" if k else "b", seg, pip)
                        lg = by[f"bL{'s' if k else 'w'}{s_}"]
                        lg["visible"] = 1
                        lg["path"] = fr2_logo((1 - fs) if k else fs)
                        lg["pivotAs.x"] = r - INT_W - 12.0 - FL_S
                        lg["pivotAs.y"] = 14.0 + 34.0 * k - 4.0
                    by[f"bSc{s_}"]["visible"] = 0
                else:
                    sc = "%d  |  %d" % (mi["lv"][me], mi["lv"][en])
                    by[f"bSc{s_}"]["visible"] = 1
                    by[f"bSc{s_}"]["text"] = sc
                    sw = nr.est(sc, nr.pt(26)) * 1.06
                    xr = r - FL_S - 14.0
                    by[f"bSc{s_}"]["pivotAs.x"] = xr
                    for k, nm_, xx in ((0, "bLw", xr - sw - 14.0 - FL_S), (1, "bLs", r - FL_S)):
                        lg = by[f"{nm_}{s_}"]
                        lg["visible"] = 1
                        lg["path"] = fr2_logo((1 - fs) if k else fs)
                        lg["pivotAs.x"] = xx
                        lg["pivotAs.y"] = NAME_CY - FL_S / 2.0
                by[f"bFill{s_}"]["visible"] = int(f_)
            elif kind == "off":
                s_ = noff
                noff += 1
                by[f"oRow{s_}"]["visible"] = 1
                by[f"oRow{s_}"]["pivotAs.y"] = float(y)
                by[f"oPt{s_}"]["path"] = fr2_portrait(v["name"], _side(v.get("fac", 0), side), v.get("rk", 0))
                _fit(by, f"oNm{s_}", v["name"], 1000.0)
                s = v.get("seen", -1)
                a = (T("%d MIN AGO", "%d MIN TEMU") % max(1, s // 60)) if s < 3600 else (T("%d H AGO", "%d GODZ. TEMU") % (s // 3600)) if s < 86400 else \
                    (T("%d DAY AGO", "%d DZIEŃ TEMU") if s < 2 * 86400 else T("%d DAYS AGO", "%d DNI TEMU")) % (s // 86400)
                _fit(by, f"oSn{s_}", T("LAST SEEN %s", "OSTATNIO %s") % a if s >= 0 else "OFFLINE", 800.0)
                by[f"oFill{s_}"]["visible"] = int(f_)
            elif kind == "more":
                by["oMr"]["visible"] = 1
                by["oMr"]["pivotAs.y"] = float(y)
                _fit(by, "oMrTx", T("SHOW ALL OFFLINE FRIENDS  (+%d)", "POKAŻ WSZYSTKICH OFFLINE  (+%d)") % v, RW - 72.0)
                by["oMrFill"]["visible"] = int(f_)
            elif kind == "blk":
                st = T("BLOCKED - NO INVITES, MESSAGES OR VOICE", "ZABLOKOWANY - BEZ ZAPROSZEŃ, WIADOMOŚCI I GŁOSU") if v.get("k") else \
                    T("VOICE AND CHAT MUTED", "GŁOS I CZAT WYCISZONE") if v.get("v") and v.get("c") else T("VOICE MUTED", "GŁOS WYCISZONY") if v.get("v") else T("CHAT MUTED", "CZAT WYCISZONY")
                d = dict(name=v["name"], st=st, pt=fr2_portrait(v["name"], side, v.get("rk", 0)), tt=FR2_RANK[v.get("rk", 0)][pl],
                         cg=T("BLOCKED", "ZABLOKOWANY") if v.get("k") else T("MUTED", "WYCISZONY"), ac=T("UNBLOCK", "ODBLOKUJ") if v.get("k") else T("UNMUTE", "WYŁĄCZ WYCISZENIE"))
                _row2(by, non, d, f_, 0, y, pl)
                non += 1
            else:                                                                # INVITES rows
                if kind == "add":
                    d = None if S.get("typing") is not None else dict(name=T("ADD A FRIEND", "DODAJ ZNAJOMEGO"), st=T("BY PLAYER NAME OR STEAM ID   |   F", "PO NAZWIE GRACZA LUB ID STEAM   |   F"), ac=T("TYPE A NAME", "WPISZ NAZWĘ"))
                else:
                    stx = {"pinv": (T("INVITED YOU TO A PARTY", "ZAPRASZA CIĘ DO GRUPY"), T("INVITE", "ZAPROSZENIE"), T("JOIN PARTY", "DOŁĄCZ DO GRUPY")),
                           "pask": (T("ASKS TO JOIN YOUR PARTY", "PROSI O DOŁĄCZENIE DO GRUPY"), T("REQUEST", "PROŚBA"), T("LET IN", "WPUŚĆ")),
                           "req": (T("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ TWOIM ZNAJOMYM"), T("REQUEST", "PROŚBA"), T("ACCEPT", "PRZYJMIJ")),
                           "out": (T("REQUEST SENT - WAITING FOR AN ANSWER", "ZAPROSZENIE WYSŁANE - CZEKA NA ODPOWIEDŹ"), "", "")}[kind]
                    d = dict(name=v["name"], st=stx[0], cw=stx[1], ac=stx[2], pt=fr2_portrait(v["name"], side, v.get("rk", 0)), tt=FR2_RANK[v.get("rk", 0)][pl])
                _row2(by, non, d, f_, 0, y, pl)
                non += 1
            if f_:
                ff = (RX, y, RW, h)
            y += dy
        if not E or (len(E) == 0):
            by["rEmpty"]["visible"] = 1
    # the PLAYER card
    C = S.get("card")
    by["pc"]["visible"] = int(bool(C))
    if C:
        by["lf"]["visible"] = 0
        by["msg"]["visible"] = 0
        cs = _side(C.get("fac", 0), (1 - side) if C.get("team") == 1 else side)
        rel = C.get("rel", "")
        nr.demo_section(by, "pcSec", LX, LX + LW, T("REPORT PLAYER", "ZGŁOŚ GRACZA") if C.get("crep") else T("PLAYER", "GRACZ"),
                        {"friend": T("FRIEND", "ZNAJOMY"), "in": T("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ ZNAJOMYM"), "out": T("REQUEST SENT", "ZAPROSZENIE WYSŁANE")}.get(rel, T("NOT A FRIEND", "NIE JEST ZNAJOMYM")))
        by["pcPt"]["path"] = fr2_portrait(C["name"], cs, C.get("rk", 0))
        _fit(by, "pcNm", C["name"], LW - PC_PT - 80.0)
        by["pcFl"]["path"] = fr2_logo(cs)
        fn = "WLF" if C.get("fac") == 1 else T("SERAPHITES", "SERAFICI") if C.get("fac") == 2 else ""
        _fit(by, "pcL0", "%s%s%s   %s %d" % (fn, "   " if fn else "", FR2_RANK[C.get("rk", 0)][pl], T("WEEK", "TYDZIEŃ"), max(1, C.get("wk", 1))), LW - PC_PT - 140.0)
        for k, ln_ in enumerate(C.get("lines", ["", "", ""])[:3]):
            _fit(by, f"pcL{k + 1}", ln_, LW - PC_PT - 80.0)
        acts = C["acts"]                                      # [(label, desc, chip ("on" / "off" / "" / text), red, gap_before)]
        gap = next((k for k, a_ in enumerate(acts) if a_[4]), len(acts))
        for k in range(PC_NR):
            r = by[f"pcR{k}"]
            r["visible"] = int(k < len(acts))
            if k >= len(acts):
                continue
            lbl, desc, chip, red, _g = acts[k]
            ry = PC_R0 + PC_RDY * k + (PC_GAP if k >= gap else 0)
            r["pivotAs.y"] = float(ry)
            by[f"pcRNm{k}"]["text"] = '<font color="#FD6D51">%s</font>' % lbl if red else lbl
            right = LW - 24.0
            on = chip and chip != "off"
            wa = _chip(by, f"pcRA{k}", (chip if chip not in ("on",) else T("ON", "WŁ.")) if on else "", right)
            right -= (wa + 16.0) if wa else 0
            wc = _chip(by, f"pcRC{k}", T("OFF", "WYŁ.") if chip == "off" else "", right)
            right -= (wc + 16.0) if wc else 0
            by[f"pcRDs{k}"]["pivotAs.x"] = right
            _fit(by, f"pcRDs{k}", desc, right - 560.0)
            f_ = fcol == 0 and frow == k
            by[f"pcRFill{k}"]["visible"] = int(f_)
            if f_:
                ff = (LX, ry, LW, PC_RH)
    if ff and S.get("typing") is None:
        nr.demo_frame(by, "frFo", *ff)
    elif S.get("typing") is None and fcol == 1:
        by["frFo"]["visible"] = 0
    # prompts + key line
    P = S.get("prompts")
    if P:
        _prompts(by, [("menu:select", P[0], bool(P[0]), "menu:select"), ("menu:action", P[1] or T("ACTION", "AKCJA"), bool(P[1]), "menu:action"),
                      ("menu:prev+menu:next", T("SWITCH TAB", "ZMIEŃ ZAKŁADKĘ"), not blk, "menu:prev+menu:next"), ("menu:back", T("BACK", "WSTECZ"), True, "menu:back")])
    _fit(by, "keyTx", T("CLICK OR W / S SELECT     ENTER OR THE PROMPT BELOW DOES IT     X SECOND ACTION     Q / E SWITCH TAB     TAB SWITCH LIST     F ADD FRIEND     M MESSAGE     R READY     L LEAVE PARTY     P OR ESC CLOSE",
                        "KLIKNIJ LUB W / S ZAZNACZ     ENTER LUB PRZYCISK NA DOLE WYKONUJE     X DRUGA AKCJA     Q / E ZMIEŃ ZAKŁADKĘ     TAB ZMIEŃ LISTĘ     F DODAJ ZNAJOMEGO     M WIADOMOŚĆ     R GOTOWY     L OPUŚĆ GRUPĘ     P LUB ESC ZAMKNIJ"), 3500.0)
    _fit(by, "msgTx", S.get("msg", ""), 3500.0)
    return w


def states2():
    party3 = [dict(name="Vex", rk=2, wk=7, me=1, leader=1, ready=1, pres=2), dict(name="Bo", rk=1, wk=4, ready=1, pres=2), dict(name="June", rk=0, wk=2, ready=0, pres=2)]
    fr = [dict(name="Bo", rk=1, wk=4, pres=2, fac=1, party=1), dict(name="Ilsa", rk=5, wk=9, pres=3, fac=2), dict(name="Kit", rk=3, wk=12, pres=1, fac=1),
          dict(name="Mara", rk=6, wk=30, pres=4, fac=2, mi=dict(map="SCHOOL", img="school", isint=0, left=372, lv=[11, 7], st=[0, 0], pr=[0, 0], need=1, team=0, n=7, max=8)),
          dict(name="Dax", rk=4, wk=18, pres=4, fac=1, mi=dict(map="FOREST", img="forest", isint=1, left=508, lv=[-1, -1], st=[1, 2], pr=[3, 1], need=5, team=1, n=8, max=8)),
          dict(name="Rook", rk=0, wk=1, pres=0, fac=1, seen=1500), dict(name="Tal", rk=7, wk=40, pres=0, fac=2, seen=3 * 3600), dict(name="Nora", rk=2, wk=6, pres=0, seen=2 * 86400 + 40),
          dict(name="Sol", rk=1, wk=3, pres=0, seen=6 * 86400), dict(name="Pike", rk=0, wk=1, pres=0, seen=12 * 86400)]
    base = dict(me=("Vex", "7656119800000000"), party=party3, side=0, friends=fr, invites=[dict(name="Wren", rk=1)], requests=[dict(name="Cass", rk=3)], out=[dict(name="Pia", rk=0)],
                pm=[dict(name="Grim", rk=4, k=1, v=1, c=1), dict(name="Loud_Lenny", rk=1, v=1), dict(name="Spammer99", rk=0, c=1)])
    lp = [dict(map="SHIPYARD", isint=0, age="12 MIN AGO", mine=[dict(name="Vex", rk=2, fac=1), dict(name="Bo", rk=1, fac=1, chip="FRIEND"), dict(name="June", rk=0), dict(name="Hollis", rk=5, fac=1)],
               enemy=[dict(name="Grim", rk=4, fac=2, chip="BLOCKED"), dict(name="Sable", rk=8, fac=2), dict(name="Ezra", rk=3, fac=2), dict(name="Moth", rk=0)]),
          dict(map="RESORT", isint=1, age="41 MIN AGO", mine=[dict(name="Vex", rk=2, fac=1), dict(name="Ilsa", rk=5, fac=2, chip="FRIEND")],
               enemy=[dict(name="Loud_Lenny", rk=1, fac=1, chip="VOICE MUTED"), dict(name="Quill", rk=6, fac=1)])]
    card_lp = dict(name="Sable", rk=8, wk=33, fac=2, team=1, rel="",
                   lines=["ENEMY TEAM   SHIPYARD   12 MIN AGO", '<font color="#F0F0F0">IN THE MENU</font>', "PLAYED 3 MATCHES WITH YOU"],
                   acts=[("ADD FRIEND", "SENDS A FRIEND REQUEST", "", 0, 0), ("VIEW STATS", "", "", 0, 0), ("MUTE VOICE", "YOU DO NOT HEAR THEM", "off", 0, 0),
                         ("MUTE CHAT", "THEIR MESSAGES ARE HIDDEN", "on", 0, 0), ("BLOCK", "BOTH MUTES, NO INVITES OR MESSAGES", "", 1, 1)])
    card_fr = dict(name="Mara", rk=6, wk=30, fac=2, team=-1, rel="friend",
                   lines=["FRIENDS FOR 23 DAYS", '<font color="#F0F0F0">IN A MATCH</font>', "PLAYED 41 MATCHES WITH YOU"],
                   acts=[("JOIN MATCH", "SCHOOL   SUPPLY RAID", "", 0, 0), ("SEND A MESSAGE", "OPENS THE CHAT WITH THEM", "", 0, 0), ("VIEW STATS", "", "", 0, 0),
                         ("MUTE VOICE", "YOU DO NOT HEAR THEM", "off", 0, 0), ("MUTE CHAT", "THEIR MESSAGES ARE HIDDEN", "off", 0, 0),
                         ("BLOCK", "BOTH MUTES, NO INVITES OR MESSAGES", "", 1, 1), ("REMOVE FRIEND", "THEY STAY IN YOUR LAST PLAYERS", "", 0, 0)])
    card_rep = dict(card_lp, crep=1, acts=[("CHEATING", "", "PICKED", 0, 0), ("EXPLOITING", "", "", 0, 0), ("VOICE ABUSE", "", "", 0, 0), ("CHAT ABUSE", "", "", 0, 0),
                                          ("OFFENSIVE NAME", "", "", 0, 0), ("GRIEFING", "", "", 0, 0), ("OTHER", "", "", 0, 0),
                                          ("SEND REPORT", "EVERY REPORT IS REVIEWED", "", 0, 1), ("CANCEL", "", "", 0, 0)])
    st = {}
    st["v2-friends"] = dict(base, tab=0, foc=(1, 3), prompts=("JOIN MATCH", "PLAYER CARD"))
    st["v2-friends-card"] = dict(base, tab=0, foc=(0, 0), card=card_fr, prompts=("SELECT", "REPORT"))
    st["v2-invites"] = dict(base, tab=1, foc=(1, 1), prompts=("JOIN PARTY", "DECLINE"))
    st["v2-last-players"] = dict(base, tab=2, lp=lp, foc=(1, 5), card=card_lp, prompts=("PLAYER CARD", "REPORT"))
    st["v2-report"] = dict(base, tab=2, lp=lp, foc=(0, 0), card=card_rep, prompts=("SELECT", ""))
    st["v2-blocked"] = dict(base, blk=1, foc=(1, 0), prompts=("UNBLOCK / UNMUTE", ""))
    return st


def preview(wdir, out_dir):
    import sys
    import tempfile
    import widget_preview
    main = json.load(open(os.path.join(wdir, "to1", "main-menu.widget.json"), encoding="utf-8"))
    page = build_page(main)
    for it in page["items"]:
        if it["name"] == "bgBlur":
            it["visible"] = 0                         # (the engine's live blur: the preview draws the blurred launcher art under the page instead)
    here = os.path.dirname(os.path.abspath(__file__))
    sys.path.insert(0, os.path.join(here, ".."))
    sys.path.insert(0, os.path.join(here, "..", "models"))
    import make_icons
    import real_icons
    import rank_icons
    icd = os.path.join(tempfile.gettempdir(), "t2r-friends13-icons")
    os.makedirs(icd, exist_ok=True)
    rank_icons.main(icd, make_icons.save_variants)
    make_icons.friends_art(icd)                       # (v2: portraits, map strips, side logos, Interrogation score rows)
    real_icons.MOD_DIRS.append(icd)
    os.makedirs(out_dir, exist_ok=True)
    bg = nr.preview_bg(os.path.join(tempfile.gettempdir(), "t2r-nr-bg.png"))
    for name, S in states().items():
        tmp = os.path.join(tempfile.gettempdir(), "t2r-friends13-prev.widget.json")
        json.dump(demo(page, S, 1 if name == "long-pl" else 0), open(tmp, "w", encoding="utf-8"))
        print(widget_preview.render(tmp, os.path.join(out_dir, "friends13-" + name + ".png"), scale=0.5, bg=bg))
    for name, S in states2().items():
        tmp = os.path.join(tempfile.gettempdir(), "t2r-friends13-prev.widget.json")
        json.dump(demo2(page, S), open(tmp, "w", encoding="utf-8"))
        print(widget_preview.render(tmp, os.path.join(out_dir, "friends13-" + name + ".png"), scale=0.5, bg=bg))
    print("friends13: %d widgets (gui2 limit 1024)" % len(page["items"]))


if __name__ == "__main__":
    import sys
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    main = json.load(open(os.path.join(src, "to1", "main-menu.widget.json"), encoding="utf-8"))
    pg = build_page(main)
    names = [i["name"] for i in pg["items"]]
    assert len(names) == len(set(names)), "duplicate widget names"
    json.dump(pg, open(os.path.join(out, PAGE + ".widget.json"), "w", encoding="utf-8"), indent=1)
    print("page ok:", len(names), "widgets")
    preview(src, out)
