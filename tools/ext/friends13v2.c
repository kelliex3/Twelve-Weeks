// friends13v2.c - FRIENDS page v2 (included by friends13.c before fr_fill): the right column's tabs FRIENDS / INVITES / LAST PLAYERS, the FRIENDS tab's display list
// (ONLINE rows, IN A MATCH banners, OFFLINE compact rows that fold), LAST PLAYERS (the newest matches, your team / the enemy team as tiles), the PLAYER card in the
// left column (JOIN MATCH, ADD / INVITE / MESSAGE, VIEW STATS, MUTE VOICE, MUTE CHAT, BLOCK, REMOVE FRIEND; REPORT on the second prompt) and the BLOCKED PLAYERS list
// that OPTIONS > MULTIPLAYER opens. Widgets: friends13_widgets.py (tabs, sub_header, banner, offline_row, more_row, lp_block, lp_tile, card); the places here are its.
// Daemon (social.rs): S_PMUTE 27 "id\nv|c|k=0|1", S_RECENT 28 -> "lp", S_PINFO 29 "id" -> "pinfo"; every reply carries "pm" (our mutes / blocks) and the friends' "fac" / "mi".
static void fm_open_id(const char *id);
static int fr_toast_enabled(void);
static int rp_send_named(const char *name, int reason);
static int rp_named_poll(const char **why);
#define FR2_PT_NX FR_PT_NX
#define FR2_FL_S 40.0f
#define FR2_TAB_PT 36.0f
#define FR2_TAB_GAP 60.0f
#define FR2_Y0 524.0f
#define FR2_Y1 1712.0f
#define FR2_HDR_H 60.0f
#define FR2_HDR_CY 24.0f
#define FR2_ROW_DY 152.0f
#define FR2_OFF_H 84.0f
#define FR2_OFF_DY 96.0f
#define FR2_MORE_H 64.0f
#define FR2_MORE_DY 76.0f
#define FR2_NB 4
#define FR2_NO 8
#define FR2_OFF_FOLD 3
#define FR2_INT_W 340.0f
#define FR2_INT_H 32.0f
#define FR2_LP_NB 2
#define FR2_LP_NT 4
#define FR2_LP_TW 828.0f
#define FR2_LP_TH 100.0f
#define FR2_LP_TDY 110.0f
#define FR2_LP_GAP 20.0f
#define FR2_LP_HDR 92.0f
#define FR2_LP_BGAP 24.0f
#define FR2_PC_PT 340.0f
#define FR2_PC_NX (FR_LX + FR2_PC_PT + 48.0f)
#define FR2_PC_R0 (FR2_Y0 + FR2_PC_PT + 30.0f)
#define FR2_PC_RH 78.0f
#define FR2_PC_RDY 88.0f
#define FR2_PC_NR 9
#define FR2_PC_GAP 18.0f
enum { FR2_T_FRIENDS, FR2_T_INVITES, FR2_T_LAST };
enum { FR2_E_HDR, FR2_E_ON, FR2_E_BAN, FR2_E_OFF, FR2_E_MORE, FR2_E_INV, FR2_E_BLK };
typedef struct { int kind, idx; } fr2_e_t;                  // idx: friend index (HDR: group 0 online / 1 in a match / 2 offline; INV: fr_row_t index; BLK: pm index)
typedef struct { int m, p, side, k; } fr2_tile_t;           // a LAST PLAYERS tile: match, player, side (0 your team, 1 enemy), row in the side
// the card's actions (and REPORT's rows)
enum { C_JOIN, C_ADD, C_ACCEPT, C_INVITE, C_MSG, C_STATS, C_MV, C_MC, C_BLOCK, C_REMOVE, C_R0, C_RSEND = C_R0 + 7, C_RCANCEL };
static struct {
    int tab, unfold, blk;
    int card;                                              // a friend's PLAYER card is open (FRIENDS / INVITES tab; LAST PLAYERS shows the focused tile's card by itself)
    int crep, rsel, cstats;                                // REPORT rows on the card, the picked reason (-1), VIEW STATS
    char cid[40], cname[36]; int cfac, cteam, clp;          // whose card: id, name, clan side (1 / 2 / 0), team (0 yours / 1 enemy / -1 none), LAST PLAYERS match (-1 none)
    uint64_t cid_ms;                                       // the card's player changed (its PLAYER INFO is asked 200 ms later)
    char pi_for[40]; uint64_t pi_ms, lp_ms;
    int rd_lp, rd_pi; char rd_arg[48];                     // reads waiting for the line (fr_net_tick sends them when nothing else is out)
    int lp_have;
    char arm[40]; uint64_t arm_ms;                         // BLOCK / REMOVE FRIEND pressed once (a second press within 4 s does it)
    int arm_code;
    int rep_out;                                           // the card's report is out
    char okmsg[120];                                       // the line for the write in flight (fr_ok_text)
    int hv_tab;                                            // the tab under the cursor (-1)
    int lpoff;                                             // LAST PLAYERS: the first match block shown
    // the right column as drawn: per focus index its rect (hover / focus outline)
    int nvis; struct { int foc; float x, y, w, h; } vis[40];
    float tab_x[3], tab_w[3];
} G2;
static fr_lp_t g_fr2_lp[FR_NLP];
static uint64_t g_fr2_prev_top;                             // the page under FRIENDS when it was pushed (feature_friends13)
static int g_fr2_nlp;
static fr_pi_t g_fr2_pi;
static const char *const FR2_LOOK[2][8] = {
    {"militia-female-12", "militia-female-13", "militia-male-05", "militia-male-08", "militia-male-11", "militia-male-12", "militia-male-13", "militia-male-14"},
    {"scar-female-09", "scar-female-11", "scar-male-01", "scar-male-02", "scar-male-06", "scar-male-09", "scar-male-12", "scar-male-13"}};
static const char *const FR2_RANK[10][2] = {{"FRESH", "ŚWIEŻAK"}, {"ROOKIE", "NOWICJUSZ"}, {"SCRAPPER", "ZAWADIAKA"}, {"SURVIVOR", "OCALAŁY"}, {"BLOODED", "SKRWAWIONY"},
    {"SEASONED", "DOŚWIADCZONY"}, {"VETERAN", "WETERAN"}, {"HUNTER", "ŁOWCA"}, {"HARDENED", "ZAHARTOWANY"}, {"GHOST", "DUCH"}};
static const char *const FR2_REASON[7][2] = {{"CHEATING", "OSZUSTWO"}, {"EXPLOITING", "WYKORZYSTYWANIE BŁĘDÓW"}, {"VOICE ABUSE", "NADUŻYCIA NA CZACIE GŁOSOWYM"},
    {"CHAT ABUSE", "NADUŻYCIA NA CZACIE"}, {"OFFENSIVE NAME", "OBRAŹLIWA NAZWA"}, {"GRIEFING", "PSUCIE GRY"}, {"OTHER", "INNE"}};      // = report.c RP_TAG
// ------------------------------------------------------------------ small helpers
static uint32_t fr2_crc32(const char *s) {                    // = zlib.crc32 (friends13_widgets / make_icons pick the same look)
    uint32_t c = 0xFFFFFFFFu;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) { c ^= *p; for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u))); }
    return ~c;
}
static int fr2_my_side(void) { return cz_cur_side() == 1 ? 1 : 0; }               // 0 WLF, 1 Seraphites (no side yet: WLF)
static int fr2_side(int fac, int dflt) { return fac == 1 ? 0 : fac == 2 ? 1 : dflt; }
static int fr2_rank(const char *name, int *wk) {
    int rk = 0, w = 0;
    if (!name || !rkb_lookup(name, &rk, &w)) { rk = 0; w = 0; }
    if (rk < 0) rk = 0;
    if (rk > 9) rk = 9;
    if (wk) *wk = w;
    return rk;
}
static const char *fr2_rank_title(const char *name) { return FRT(FR2_RANK[fr2_rank(name, NULL)][0], FR2_RANK[fr2_rank(name, NULL)][1]); }
static void fr2_portrait(char *o, size_t n, const char *name, int side) {
    snprintf(o, n, "streaming/t2r/icons/fr-p-%s-%d.png", FR2_LOOK[side & 1][fr2_crc32(name ? name : "") % 8u], fr2_rank(name, NULL));
}
static const char *fr2_logo(int side) { return side ? "streaming/t2r/icons/fr-fac-s.png" : "streaming/t2r/icons/fr-fac-w.png"; }
static const char *fr2_fac_name(int fac) { return fac == 1 ? "WLF" : fac == 2 ? FRT("SERAPHITES", "SERAFICI") : ""; }
static void fr2_upper(char *o, size_t n, const char *s) {     // ASCII to capitals (a UTF-8 byte passes as it is)
    size_t k = 0;
    for (; s && *s && k + 1 < n; s++) o[k++] = (*s >= 'a' && *s <= 'z') ? (char)(*s - 32) : *s;
    if (n) o[k] = 0;
}
static void fr2_map(char *o, size_t n, int map) { if (map < 0) { if (n) o[0] = 0; return; } fr2_upper(o, n, mf_map_name(map)); }
static const char *fr2_mode(int isint) { return isint ? FRT("INTERROGATION", "PRZESŁUCHANIE") : FRT("SUPPLY RAID", "ATAK PO ZAPASY"); }
static int fr2_ban_art(char *o, size_t n, int map) {           // make_icons.friends_art cuts the built-in maps that have a map-pvp picture
    static const char *const ART[] = {"forest", "gas-station", "school", "shipyard", "resort", "seraphite-camp", "houses"};
    if (map < 0) return 0;
    const char *img = mf_map_img(map);
    for (size_t k = 0; img && k < sizeof ART / sizeof ART[0]; k++) if (!strcmp(img, ART[k])) { snprintf(o, n, "streaming/t2r/icons/fr-ban-%s.png", ART[k]); return 1; }
    return 0;
}
static struct { uint64_t w; uint32_t h; } g_fr2_ic[192];
static int g_fr2_icn;
static void fr2_img(const char *path, const char *img) {      // ui_image only when the picture changes (no reload on every fill)
    uint64_t w = ui_w(path);
    if (!w || !img) return;
    uint32_t h = fr2_crc32(img);
    for (int i = 0; i < g_fr2_icn; i++) if (g_fr2_ic[i].w == w) { if (g_fr2_ic[i].h == h) return; g_fr2_ic[i].h = h; ui_image(path, img); return; }
    int k = g_fr2_icn < 192 ? g_fr2_icn++ : (int)(h % 192u);
    g_fr2_ic[k].w = w; g_fr2_ic[k].h = h;
    ui_image(path, img);
}
static void fr2_place(const char *path, float x, float y) { uint64_t w = ui_w(path); if (w) w_pivot(w, x, y); }
static const fr_pm_t *fr2_pm(const char *id) { for (int i = 0; i < g_f13.npm; i++) if (!strcmp(g_f13.pm[i].id, id)) return &g_f13.pm[i]; return NULL; }
static const fr_f_t *fr2_friend(const char *id) { for (int i = 0; i < g_f13.nf; i++) if (!strcmp(g_f13.f[i].id, id)) return &g_f13.f[i]; return NULL; }
static int fr2_grp(const fr_f_t *f) { int p = fr13_presence(f->status); return p == 0 ? 2 : p == 4 && f->mi.has ? 1 : 0; }
static void fr2_seen(int s, char *o, size_t n) {
    if (s < 0) { snprintf(o, n, "%s", FRT("OFFLINE", "OFFLINE")); return; }
    char a[48];
    if (s < 3600) snprintf(a, sizeof a, FRT("%d MIN AGO", "%d MIN TEMU"), s / 60 > 0 ? s / 60 : 1);
    else if (s < 86400) snprintf(a, sizeof a, FRT("%d H AGO", "%d GODZ. TEMU"), s / 3600);
    else snprintf(a, sizeof a, s < 2 * 86400 ? FRT("%d DAY AGO", "%d DZIEŃ TEMU") : FRT("%d DAYS AGO", "%d DNI TEMU"), s / 86400);
    snprintf(o, n, FRT("LAST SEEN %s", "OSTATNIO %s"), a);
}
static void fr2_age(int s, char *o, size_t n) {
    if (s < 60) snprintf(o, n, "%s", FRT("JUST NOW", "PRZED CHWILĄ"));
    else if (s < 3600) snprintf(o, n, FRT("%d MIN AGO", "%d MIN TEMU"), s / 60);
    else if (s < 86400) snprintf(o, n, FRT("%d H AGO", "%d GODZ. TEMU"), s / 3600);
    else snprintf(o, n, FRT("%d D AGO", "%d DNI TEMU"), s / 86400);
}
// ------------------------------------------------------------------ the lists
static int fr2_inv_rows(fr_row_t *o, int cap) {               // INVITES: ADD A FRIEND, party invites, join asks, friend requests in, requests sent
    int n = 0;
    if (n < cap) { o[n].kind = FR_K_ADD; o[n].idx = 0; n++; }
    for (int i = 0; i < g_f13.npi && n < cap; i++) { o[n].kind = FR_K_PINV; o[n].idx = i; n++; }
    for (int i = 0; i < g_f13.npa && n < cap; i++) { o[n].kind = FR_K_PASK; o[n].idx = i; n++; }
    for (int i = 0; i < g_f13.ni && n < cap; i++) { o[n].kind = FR_K_REQ; o[n].idx = i; n++; }
    for (int i = 0; i < g_f13.no && n < cap; i++) { o[n].kind = FR_K_OUT; o[n].idx = i; n++; }
    return n;
}
#define FR2_NE (8 + FR_NF + 2 * FR_NR + 2 * FR_NPI + FR_NPMU)
static int fr2_entries(fr2_e_t *e, int cap) {                 // the right column's entries of the open tab (FRIENDS / INVITES / BLOCKED; LAST PLAYERS is a grid)
    int n = 0;
    if (G2.blk) { for (int i = 0; i < g_f13.npm && n < cap; i++) e[n++] = (fr2_e_t){FR2_E_BLK, i}; return n; }
    if (G2.tab == FR2_T_INVITES) {
        fr_row_t r[1 + 2 * FR_NPI + 2 * FR_NR];
        int nr = fr2_inv_rows(r, (int)(sizeof r / sizeof r[0]));
        for (int i = 0; i < nr && n < cap; i++) e[n++] = (fr2_e_t){FR2_E_INV, i};
        return n;
    }
    if (G2.tab != FR2_T_FRIENDS) return 0;
    int cnt[3] = {0, 0, 0};
    for (int i = 0; i < g_f13.nf; i++) cnt[fr2_grp(&g_f13.f[i])]++;
    for (int g = 0; g < 3; g++) {
        if (!cnt[g] || n >= cap) continue;
        e[n++] = (fr2_e_t){FR2_E_HDR, g};
        int shown = 0;
        for (int i = 0; i < g_f13.nf && n < cap; i++) {
            if (fr2_grp(&g_f13.f[i]) != g) continue;
            if (g == 2 && !G2.unfold && shown >= FR2_OFF_FOLD) continue;
            e[n++] = (fr2_e_t){g == 0 ? FR2_E_ON : g == 1 ? FR2_E_BAN : FR2_E_OFF, i};
            shown++;
        }
        if (g == 2 && !G2.unfold && cnt[2] > FR2_OFF_FOLD && n < cap) e[n++] = (fr2_e_t){FR2_E_MORE, cnt[2] - FR2_OFF_FOLD};
    }
    return n;
}
static float fr2_eh(int kind) { return kind == FR2_E_HDR ? FR2_HDR_H : kind == FR2_E_OFF ? FR2_OFF_DY : kind == FR2_E_MORE ? FR2_MORE_DY : FR2_ROW_DY; }
static int fr2_tiles(fr2_tile_t *t, int cap) {                // LAST PLAYERS: every match's players, your team first, in the daemon's order
    int n = 0;
    for (int m = 0; m < g_fr2_nlp; m++) for (int s = 0; s < 2; s++) {
        int k = 0;
        for (int p = 0; p < g_fr2_lp[m].np && n < cap; p++) {
            int side = g_fr2_lp[m].p[p].team == g_fr2_lp[m].team ? 0 : 1;
            if (side != s || k >= FR2_LP_NT) continue;
            t[n++] = (fr2_tile_t){m, p, s, k++};
        }
    }
    return n;
}
static int fr2_nfoc(void) {                                   // the focusable entries of the right column
    if (!G2.blk && G2.tab == FR2_T_LAST) { fr2_tile_t t[FR_NLP * FR_NLPP]; return fr2_tiles(t, FR_NLP * FR_NLPP); }
    fr2_e_t e[FR2_NE];
    int n = fr2_entries(e, FR2_NE), f = 0;
    for (int i = 0; i < n; i++) if (e[i].kind != FR2_E_HDR) f++;
    return f;
}
static int fr2_foc_entry(const fr2_e_t *e, int n, int foc) {   // the entry index of focus index foc (-1)
    for (int i = 0, f = 0; i < n; i++) { if (e[i].kind == FR2_E_HDR) continue; if (f++ == foc) return i; }
    return -1;
}
// ------------------------------------------------------------------ the PLAYER card
static int fr2_card_vis(void) {
    if (G2.blk || !N13.have) return 0;
    if (G2.tab == FR2_T_LAST) { fr2_tile_t t[FR_NLP * FR_NLPP]; return fr2_tiles(t, FR_NLP * FR_NLPP) > 0; }
    return G2.card && F13.col == 0;
}
static void fr2_card_set(const char *id, const char *name, int fac, int team, int lp) {
    if (strcmp(G2.cid, id)) { G2.crep = 0; G2.rsel = -1; G2.cstats = 0; G2.cid_ms = GetTickCount64(); G2.arm[0] = 0; }
    snprintf(G2.cid, sizeof G2.cid, "%s", id);
    snprintf(G2.cname, sizeof G2.cname, "%s", name);
    G2.cfac = fac; G2.cteam = team; G2.clp = lp;
}
static const fr_pi_t *fr2_pi(void) { return g_fr2_pi.has && !strcmp(g_fr2_pi.id, G2.cid) ? &g_fr2_pi : NULL; }
static const char *fr2_rel(void) {                            // "friend" / "in" / "out" / "" (the card's player)
    if (fr2_friend(G2.cid)) return "friend";
    const fr_pi_t *pi = fr2_pi();
    if (pi) return pi->rel;
    for (int i = 0; i < g_f13.ni; i++) if (!strcmp(g_f13.in[i].id, G2.cid)) return "in";
    for (int i = 0; i < g_f13.no; i++) if (!strcmp(g_f13.out[i].id, G2.cid)) return "out";
    return "";
}
static int fr2_card_acts(int *a) {
    int n = 0;
    if (G2.crep) { for (int k = 0; k < 7; k++) a[n++] = C_R0 + k; a[n++] = C_RSEND; a[n++] = C_RCANCEL; return n; }
    const fr_f_t *f = fr2_friend(G2.cid);
    const char *rel = fr2_rel();
    const fr_pi_t *pi = fr2_pi();
    if (f && fr13_friend_join(f)) a[n++] = C_JOIN;
    if (!rel[0]) a[n++] = C_ADD;
    else if (!strcmp(rel, "in")) a[n++] = C_ACCEPT;
    if (f && fr13_can_invite(&g_f13, f)) a[n++] = C_INVITE;
    if (f && fm_avail()) a[n++] = C_MSG;
    if (pi && pi->has_st) a[n++] = C_STATS;
    if (g_f13.has_pm) { a[n++] = C_MV; a[n++] = C_MC; a[n++] = C_BLOCK; }
    if (f) a[n++] = C_REMOVE;
    return n;
}
static int fr2_card_gap_at(const int *a, int n) { for (int k = 0; k < n; k++) if (a[k] == C_BLOCK || a[k] == C_RSEND) return k; return n; }
static float fr2_card_ry(const int *a, int n, int k) { return FR2_PC_R0 + FR2_PC_RDY * (float)k + (k >= fr2_card_gap_at(a, n) ? FR2_PC_GAP : 0.0f); }
static int fr2_armed(int code) { return G2.arm_code == code && !strcmp(G2.arm, G2.cid) && GetTickCount64() - G2.arm_ms < 4000; }
static const char *fr2_card_label(int c) {
    const fr_f_t *f = fr2_friend(G2.cid);
    const fr_pm_t *pm = fr2_pm(G2.cid);
    static char b[96];
    switch (c) {
    case C_JOIN: return f && fr13_presence(f->status) == 4 ? FRT("JOIN MATCH", "DOŁĄCZ DO MECZU") : f && f->pj == 2 ? FRT("ASK TO JOIN", "POPROŚ O DOŁĄCZENIE") : FRT("JOIN PARTY", "DOŁĄCZ DO GRUPY");
    case C_ADD: return FRT("ADD FRIEND", "DODAJ ZNAJOMEGO");
    case C_ACCEPT: return FRT("ACCEPT FRIEND REQUEST", "PRZYJMIJ ZAPROSZENIE");
    case C_INVITE: return FRT("INVITE TO PARTY", "ZAPROŚ DO GRUPY");
    case C_MSG: return FRT("SEND A MESSAGE", "WYŚLIJ WIADOMOŚĆ");
    case C_STATS: return G2.cstats ? FRT("HIDE STATS", "UKRYJ STATYSTYKI") : FRT("VIEW STATS", "POKAŻ STATYSTYKI");
    case C_MV: return FRT("MUTE VOICE", "WYCISZ GŁOS");
    case C_MC: return FRT("MUTE CHAT", "WYCISZ CZAT");
    case C_BLOCK:
        if (pm && pm->k) return FRT("UNBLOCK", "ODBLOKUJ");
        if (fr2_armed(C_BLOCK)) { snprintf(b, sizeof b, "<font color=\"#FD6D51\">%s</font>", FRT("PRESS AGAIN TO BLOCK", "NACIŚNIJ PONOWNIE, BY ZABLOKOWAĆ")); return b; }
        snprintf(b, sizeof b, "<font color=\"#FD6D51\">%s</font>", FRT("BLOCK", "ZABLOKUJ")); return b;
    case C_REMOVE: return fr2_armed(C_REMOVE) ? FRT("PRESS AGAIN TO REMOVE", "NACIŚNIJ PONOWNIE, BY USUNĄĆ") : FRT("REMOVE FRIEND", "USUŃ ZNAJOMEGO");
    case C_RSEND: return FRT("SEND REPORT", "WYŚLIJ ZGŁOSZENIE");
    case C_RCANCEL: return FRT("CANCEL", "ANULUJ");
    default: if (c >= C_R0 && c < C_R0 + 7) return FRT(FR2_REASON[c - C_R0][0], FR2_REASON[c - C_R0][1]); return "";
    }
}
static const char *fr2_card_desc(int c) {
    const fr_f_t *f = fr2_friend(G2.cid);
    static char b[160];
    switch (c) {
    case C_JOIN:
        if (f && f->mi.has) { char m[64]; fr2_map(m, sizeof m, f->mi.map); snprintf(b, sizeof b, "%s%s%s", m, m[0] ? "   " : "", fr2_mode(f->mi.isint)); return b; }
        return "";
    case C_ADD: return FRT("SENDS A FRIEND REQUEST", "WYSYŁA ZAPROSZENIE DO ZNAJOMYCH");
    case C_MSG: return FRT("OPENS THE CHAT WITH THEM", "OTWIERA ROZMOWĘ");
    case C_MV: return FRT("YOU DO NOT HEAR THEM", "NIE SŁYSZYSZ GO");
    case C_MC: return FRT("THEIR MESSAGES ARE HIDDEN", "JEGO WIADOMOŚCI SĄ UKRYTE");
    case C_BLOCK: return FRT("BOTH MUTES, NO INVITES OR MESSAGES", "OBA WYCISZENIA, BEZ ZAPROSZEŃ I WIADOMOŚCI");
    case C_REMOVE: return FRT("THEY STAY IN YOUR LAST PLAYERS", "ZOSTAJE W OSTATNICH GRACZACH");
    case C_RSEND: return G2.rsel < 0 ? FRT("PICK A REASON FIRST", "NAJPIERW WYBIERZ POWÓD") : G2.rep_out ? FRT("SENDING", "WYSYŁANIE") : FRT("EVERY REPORT IS REVIEWED", "KAŻDE ZGŁOSZENIE JEST SPRAWDZANE");
    default: return "";
    }
}
static int fr2_card_chip(int c, const char **t) {             // 1 = accent chip (ON / PICKED), 2 = grey (OFF), 0 = none
    const fr_pm_t *pm = fr2_pm(G2.cid);
    if (c == C_MV) { *t = pm && pm->v ? FRT("ON", "WŁ.") : FRT("OFF", "WYŁ."); return pm && pm->v ? 1 : 2; }
    if (c == C_MC) { *t = pm && pm->c ? FRT("ON", "WŁ.") : FRT("OFF", "WYŁ."); return pm && pm->c ? 1 : 2; }
    if (c == C_BLOCK && pm && pm->k) { *t = FRT("BLOCKED", "ZABLOKOWANY"); return 1; }
    if (c == C_STATS && G2.cstats) { *t = FRT("ON", "WŁ."); return 1; }
    if (c >= C_R0 && c < C_R0 + 7 && G2.rsel == c - C_R0) { *t = FRT("PICKED", "WYBRANY"); return 1; }
    *t = "";
    return 0;
}
static void fr2_card_fill(int foc_k, int hov_k) {
    char p[160], a[240], b[160];
    int acts[FR2_PC_NR], na = fr2_card_acts(acts);
    const fr_pi_t *pi = fr2_pi();
    const fr_f_t *f = fr2_friend(G2.cid);
    const char *rel = fr2_rel();
    int fac = pi && pi->fac ? pi->fac : f && f->fac ? f->fac : G2.cfac;
    int side = fr2_side(fac, G2.cteam == 1 ? 1 - fr2_my_side() : fr2_my_side());
    nr_section("anim-group.pc.pcSec", FR_LX, FR_LX + FR_COLW, FR_SEC_Y, G2.crep ? FRT("REPORT PLAYER", "ZGŁOŚ GRACZA") : FRT("PLAYER", "GRACZ"),
               !strcmp(rel, "friend") ? FRT("FRIEND", "ZNAJOMY") : !strcmp(rel, "in") ? FRT("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ ZNAJOMYM") : !strcmp(rel, "out") ? FRT("REQUEST SENT", "ZAPROSZENIE WYSŁANE") : FRT("NOT A FRIEND", "NIE JEST ZNAJOMYM"), 36.0f);
    fr2_portrait(a, sizeof a, G2.cname, side); fr2_img("anim-group.pc.pcPt", a);
    gu_fit("anim-group.pc.pcNm", G2.cname, FR_COLW - FR2_PC_PT - 80.0f, 60.0f);
    fr2_img("anim-group.pc.pcFl", fr2_logo(side));
    int wk = 0; fr2_rank(G2.cname, &wk);
    const char *fn = fr2_fac_name(fac);
    snprintf(a, sizeof a, "%s%s%s   %s %d", fn, fn[0] ? "   " : "", fr2_rank_title(G2.cname), FRT("WEEK", "TYDZIEŃ"), wk > 0 ? wk : 1);
    gu_fit("anim-group.pc.pcL0", a, FR_COLW - FR2_PC_PT - 140.0f, 30.0f);
    // the info lines: where you met / since when, what they do now, how often you played together (VIEW STATS: their lifetime numbers instead)
    char l1[200] = "", l2[200] = "", l3[200] = "";
    if (G2.cstats && pi && pi->has_st) {
        int mt = pi->st[0], w = pi->st[1], k = pi->st[2], d = pi->st[3];
        snprintf(l1, sizeof l1, FRT("MATCHES %d   WINS %d (%d%%)", "MECZE %d   WYGRANE %d (%d%%)"), mt, w, mt > 0 ? w * 100 / mt : 0);
        snprintf(l2, sizeof l2, FRT("KILLS %d   DEATHS %d   K/D %d.%02d", "ZABÓJSTWA %d   ŚMIERCI %d   K/D %d.%02d"), k, d, d > 0 ? k / d : k, d > 0 ? (k * 100 / d) % 100 : 0);
        if (pi->day > 0) snprintf(l3, sizeof l3, FRT("CLAN DAY %d   %d SURVIVORS", "DZIEŃ KLANU %d   OCALAŁYCH: %d"), pi->day, pi->surv);
    } else {
        if (G2.clp >= 0 && G2.clp < g_fr2_nlp) {
            char m[64], ag[48];
            fr2_map(m, sizeof m, g_fr2_lp[G2.clp].map); fr2_age(g_fr2_lp[G2.clp].age, ag, sizeof ag);
            snprintf(l1, sizeof l1, "%s   %s   %s", G2.cteam == 1 ? FRT("ENEMY TEAM", "DRUŻYNA WROGA") : FRT("YOUR TEAM", "TWOJA DRUŻYNA"), m, ag);
        } else if (pi && pi->since > 0 && !strcmp(rel, "friend")) {
            int days = (int)((time(NULL) - (time_t)pi->since) / 86400);
            snprintf(l1, sizeof l1, days < 1 ? FRT("FRIENDS SINCE TODAY", "ZNAJOMI OD DZIŚ") : FRT("FRIENDS FOR %d DAYS", "ZNAJOMI OD %d DNI"), days);
        }
        const char *st = pi ? pi->status : f ? f->status : "";
        if (st[0]) { fr_status_word(st, b, sizeof b); snprintf(l2, sizeof l2, "%s", b); }
        if (pi && pi->tog > 0) snprintf(l3, sizeof l3, pi->tog == 1 ? FRT("PLAYED 1 MATCH WITH YOU", "ZAGRALIŚCIE 1 MECZ") : FRT("PLAYED %d MATCHES WITH YOU", "ZAGRALIŚCIE %d MECZÓW"), pi->tog);
    }
    gu_fit("anim-group.pc.pcL1", l1, FR_COLW - FR2_PC_PT - 80.0f, 30.0f);
    gu_fit("anim-group.pc.pcL2", l2, FR_COLW - FR2_PC_PT - 80.0f, 30.0f);
    gu_fit("anim-group.pc.pcL3", l3, FR_COLW - FR2_PC_PT - 80.0f, 30.0f);
    for (int k = 0; k < FR2_PC_NR; k++) {
        snprintf(p, sizeof p, "anim-group.pc.pcR%d", k);
        ui_visible(p, k < na);
        if (k >= na) continue;
        int c = acts[k];
        fr2_place(p, FR_LX, fr2_card_ry(acts, na, k));
        snprintf(p, sizeof p, "anim-group.pc.pcR%d.pcRNm%d", k, k);
        const char *lb = fr2_card_label(c);
        if (c == C_RSEND && G2.rsel < 0) { snprintf(b, sizeof b, "<font color=\"#8C8C8C\">%s</font>", lb); lb = b; }
        gu_fit(p, lb, 900.0f, 36.0f);
        const char *ct = "";
        int ck = fr2_card_chip(c, &ct);
        float right = FR_COLW - 24.0f;
        snprintf(p, sizeof p, "anim-group.pc.pcR%d.pcRA%d", k, k);
        { char q[180]; snprintf(q, sizeof q, "%sBg", p); ui_visible(q, ck == 1); snprintf(q, sizeof q, "%sTx", p); ui_visible(q, ck == 1); }
        if (ck == 1) right -= nr_chip(p, ct, 0.0f, right, FR_SM_PT) + 16.0f;
        snprintf(p, sizeof p, "anim-group.pc.pcR%d.pcRC%d", k, k);
        { char q[180]; snprintf(q, sizeof q, "%sBg", p); ui_visible(q, ck == 2); snprintf(q, sizeof q, "%sTx", p); ui_visible(q, ck == 2); }
        if (ck == 2) right -= nr_chip(p, ct, 0.0f, right, FR_SM_PT) + 16.0f;
        snprintf(p, sizeof p, "anim-group.pc.pcR%d.pcRDs%d", k, k);
        uint64_t dw = ui_w(p); float dx, dy;
        if (dw && w_pivot_get(dw, &dx, &dy)) w_pivot(dw, right, dy);
        gu_fit(p, fr2_card_desc(c), right - 560.0f, FR_SM_PT);
        snprintf(p, sizeof p, "anim-group.pc.pcR%d.pcRFill%d", k, k);
        gu_fade(p, k == foc_k || k == hov_k);
    }
}
// ------------------------------------------------------------------ the tabs
static void fr2_tabs_fill(void) {
    static const char *const T[3][2] = {{"FRIENDS", "ZNAJOMI"}, {"INVITES", "ZAPROSZENIA"}, {"LAST PLAYERS", "OSTATNI GRACZE"}};
    char p[64], t[96];
    float x = FR_RX;
    int badge = g_f13.ni + g_f13.npi + g_f13.npa;
    for (int k = 0; k < 3; k++) {
        const char *lb = FRT(T[k][0], T[k][1]);
        snprintf(p, sizeof p, "anim-group.rt.tbT%d", k);
        ui_visible(p, !G2.blk);
        snprintf(t, sizeof t, "<font color=\"%s\">%s</font>", k == G2.tab ? "#F0F0F0" : k == G2.hv_tab ? "#C8C8C8" : "#8C8C8C", lb);
        ui_text(p, t);
        fr2_place(p, x, FR_SEC_Y);
        float w = nr_tw(lb, FR2_TAB_PT);
        G2.tab_x[k] = x; G2.tab_w[k] = w;
        if (k == G2.tab) {
            uint64_t ul = ui_w("anim-group.rt.tbUl");
            if (ul) { w_pivot(ul, x, FR_SEC_Y + 30.0f + 2.0f); w_scale(ul, w / 100.0f, 1.0f); }
        }
        x += w;
        if (k == FR2_T_INVITES) {
            int on = badge > 0 && !G2.blk;
            ui_visible("anim-group.rt.tbBb", on); ui_visible("anim-group.rt.tbBn", on);
            if (on) {
                snprintf(t, sizeof t, "%d", badge > 99 ? 99 : badge);
                ui_text("anim-group.rt.tbBn", t);
                fr2_place("anim-group.rt.tbBb", x + 12.0f + 28.0f, FR_SEC_Y);
                fr2_place("anim-group.rt.tbBn", x + 12.0f + 28.0f, FR_SEC_Y);
                x += 12.0f + 56.0f;
                G2.tab_w[k] = x - G2.tab_x[k];
            }
        }
        x += FR2_TAB_GAP;
    }
    ui_visible("anim-group.rt.tbUl", !G2.blk);
    // the section rule after the tabs, the count on the right
    char a[120] = "";
    if (G2.blk) snprintf(a, sizeof a, "%d", g_f13.npm);
    else if (G2.tab == FR2_T_FRIENDS) { int on = 0; for (int i = 0; i < g_f13.nf; i++) if (fr13_presence(g_f13.f[i].status) > 0) on++; snprintf(a, sizeof a, FRT("%d OF %d ONLINE", "%d Z %d ONLINE"), on, g_f13.nf); }
    else if (G2.tab == FR2_T_INVITES) snprintf(a, sizeof a, FRT("%d WAITING", "OCZEKUJE: %d"), badge);
    else snprintf(a, sizeof a, FRT("LAST %d MATCHES", "OSTATNIE MECZE: %d"), g_fr2_nlp);
    if (G2.blk) nr_section("anim-group.rt.rSec", FR_RX, FR_RX + FR_COLW, FR_SEC_Y, FRT("BLOCKED AND MUTED", "ZABLOKOWANI I WYCISZENI"), a, 36.0f);
    else nr_section("anim-group.rt.rSec", x - FR2_TAB_GAP, FR_RX + FR_COLW, FR_SEC_Y, "", a, 36.0f);
}
// ------------------------------------------------------------------ the right column
static void fr2_vis_add(int foc, float x, float y, float w, float h) { if (G2.nvis < 40) { G2.vis[G2.nvis].foc = foc; G2.vis[G2.nvis].x = x; G2.vis[G2.nvis].y = y; G2.vis[G2.nvis].w = w; G2.vis[G2.nvis].h = h; G2.nvis++; } }
static void fr_set_row_at(int col, int i, const fr_rd_t *d, int foc, int hov, float y);
static void fr2_friend_rd(const fr_f_t *x, fr_rd_t *d, char *st, size_t stn, char *pt, size_t ptn, int foc, int hov) {
    memset(d, 0, sizeof *d);
    fr_status_word(x->status, st, stn);
    int side = fr2_side(x->fac, fr2_my_side());
    fr2_portrait(pt, ptn, x->name, side);
    const fr_pm_t *pm = fr2_pm(x->id);
    d->name = x->name; d->st = st; d->pt = pt; d->tt = fr2_rank_title(x->name); d->fl = x->fac ? fr2_logo(side) : NULL;
    d->cg = x->party ? FRT("IN YOUR PARTY", "W TWOJEJ GRUPIE") : x->pasked ? FRT("ASKED TO JOIN", "PROŚBA WYSŁANA") : pm && pm->v && pm->c ? FRT("MUTED", "WYCISZONY") :
            pm && pm->v ? FRT("VOICE MUTED", "GŁOS WYCISZONY") : pm && pm->c ? FRT("CHAT MUTED", "CZAT WYCISZONY") : "";
    int fj = fr13_friend_join(x);
    d->ac = fj == 1 ? (fr13_presence(x->status) == 4 ? FRT("JOIN MATCH", "DOŁĄCZ DO MECZU") : FRT("JOIN PARTY", "DOŁĄCZ DO GRUPY")) : fj == 2 ? FRT("ASK TO JOIN", "POPROŚ O DOŁĄCZENIE") :
            fr13_can_invite(&g_f13, x) ? FRT("INVITE TO PARTY", "ZAPROŚ DO GRUPY") : "";
    (void)foc; (void)hov;
}
static void fr2_banner(int s, const fr_f_t *x, float y, int foc, int hov) {
    char p[96], q[200], m[64];
    float r = FR_COLW - 28.0f;
    snprintf(p, sizeof p, "anim-group.rt.bRow%d", s);
    ui_visible(p, 1); fr2_place(p, FR_RX, y);
    int side = fr2_side(x->fac, fr2_my_side());
    const fr_mi_t *mi = &x->mi;
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bIm%d", s, s);
    int art = fr2_ban_art(q, sizeof q, mi->map);
    ui_visible(p, art); if (art) fr2_img(p, q);
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bPt%d", s, s); fr2_portrait(q, sizeof q, x->name, side); fr2_img(p, q);
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bNm%d", s, s); gu_fit(p, x->name, 700.0f, FR_NAME_PT);
    float nw = nr_tw(x->name, FR_NAME_PT); if (nw > 700.0f) nw = 700.0f;
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bTt%d", s, s); ui_text(p, fr2_rank_title(x->name)); fr2_place(p, FR2_PT_NX + nw + 36.0f, FR_NAME_CY);
    fr2_map(m, sizeof m, mi->map);
    snprintf(q, sizeof q, "%s%s<font color=\"#8C8C8C\">%s</font>", m, m[0] ? "   " : "", fr2_mode(mi->isint));
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bMp%d", s, s); gu_fit(p, q, 900.0f, FR_SM_PT);
    // the clock + the open seats
    char tm[16] = "";
    if (mi->left >= 0) snprintf(tm, sizeof tm, "%d:%02d", mi->left / 60, mi->left % 60);
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bTm%d", s, s); ui_text(p, tm);
    float tw = tm[0] ? nr_tw(tm, 33.0f) : 0.0f;
    int open = mi->max > 0 && mi->n < mi->max ? mi->max - mi->n : 0;
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bCs%d", s, s);
    { char c[120]; snprintf(c, sizeof c, "%sBg", p); ui_visible(c, open > 0); snprintf(c, sizeof c, "%sTx", p); ui_visible(c, open > 0); }
    if (open > 0) { snprintf(q, sizeof q, open == 1 ? FRT("1 SLOT OPEN", "1 WOLNE MIEJSCE") : FRT("%d SLOTS OPEN", "WOLNE MIEJSCA: %d"), open); nr_chip(p, q, 0.0f, r - tw - (tw > 0.0f ? 20.0f : 0.0f), FR_SM_PT); }
    // the score: Interrogation = two rows (the friend's team blue first), Supply Raid = "logo lives | lives logo"
    int me = mi->team & 1, en = 1 - me, eside = 1 - side;
    char l0[96], l1[96], i0[96], i1[96];
    snprintf(l0, sizeof l0, "anim-group.rt.bRow%d.bLw%d", s, s); snprintf(l1, sizeof l1, "anim-group.rt.bRow%d.bLs%d", s, s);
    snprintf(i0, sizeof i0, "anim-group.rt.bRow%d.bI0%d", s, s); snprintf(i1, sizeof i1, "anim-group.rt.bRow%d.bI1%d", s, s);
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bSc%d", s, s);
    if (mi->isint) {
        int need = mi->need > 0 ? mi->need : 1;
        for (int k = 0; k < 2; k++) {
            int t = k ? en : me, seg = mi->pr[t] * 5 / need, pip = mi->st[t];
            if (seg < 0) seg = 0;
            if (seg > 5) seg = 5;
            if (pip < 0) pip = 0;
            if (pip > 3) pip = 3;
            snprintf(q, sizeof q, "streaming/t2r/icons/fr-int-%c-%d-%d.png", k ? 'r' : 'b', seg, pip);
            fr2_img(k ? i1 : i0, q); ui_visible(k ? i1 : i0, 1);
            fr2_img(k ? l1 : l0, fr2_logo(k ? eside : side)); ui_visible(k ? l1 : l0, 1);
            fr2_place(k ? l1 : l0, r - FR2_INT_W - 12.0f - FR2_FL_S, 14.0f + 34.0f * (float)k - 4.0f);
        }
        ui_visible(p, 0);
    } else {
        ui_visible(i0, 0); ui_visible(i1, 0);
        int on = mi->lv[0] >= 0 && mi->lv[1] >= 0;
        ui_visible(p, on); ui_visible(l0, on); ui_visible(l1, on);
        if (on) {
            snprintf(q, sizeof q, "%d  |  %d", mi->lv[me], mi->lv[en]);
            ui_text(p, q);
            float sw = nr_tw(q, 39.0f), xr = r - FR2_FL_S - 14.0f;
            uint64_t sc = ui_w(p); float px, py;
            if (sc && w_pivot_get(sc, &px, &py)) w_pivot(sc, xr, py);
            fr2_img(l0, fr2_logo(side)); fr2_img(l1, fr2_logo(eside));
            fr2_place(l0, xr - sw - 14.0f - FR2_FL_S, FR_NAME_CY - FR2_FL_S / 2.0f);
            fr2_place(l1, r - FR2_FL_S, FR_NAME_CY - FR2_FL_S / 2.0f);
        }
    }
    snprintf(p, sizeof p, "anim-group.rt.bRow%d.bFill%d", s, s); gu_fade(p, foc || hov);
}
static void fr2_offline(int s, const fr_f_t *x, float y, int foc, int hov) {
    char p[96], q[200];
    snprintf(p, sizeof p, "anim-group.rt.oRow%d", s); ui_visible(p, 1); fr2_place(p, FR_RX, y);
    snprintf(p, sizeof p, "anim-group.rt.oRow%d.oPt%d", s, s); fr2_portrait(q, sizeof q, x->name, fr2_side(x->fac, fr2_my_side())); fr2_img(p, q);
    snprintf(p, sizeof p, "anim-group.rt.oRow%d.oNm%d", s, s); gu_fit(p, x->name, 1000.0f, 33.0f);
    fr2_seen(x->seen, q, sizeof q);
    snprintf(p, sizeof p, "anim-group.rt.oRow%d.oSn%d", s, s); gu_fit(p, q, 800.0f, FR_SM_PT);
    snprintf(p, sizeof p, "anim-group.rt.oRow%d.oFill%d", s, s); gu_fade(p, foc || hov);
}
static void fr2_lp_fill(int foc, int hov, float *fx, float *fy, float *fw, float *fh) {
    fr2_tile_t t[FR_NLP * FR_NLPP];
    int nt = fr2_tiles(t, FR_NLP * FR_NLPP), used[FR2_LP_NB * 2 * FR2_LP_NT] = {0};
    char p[120], q[200];
    // the window: the focused tile's match is one of the two blocks shown
    int fm = foc >= 0 && foc < nt ? t[foc].m : 0;
    if (fm < G2.lpoff) G2.lpoff = fm;
    if (fm > G2.lpoff + FR2_LP_NB - 1) G2.lpoff = fm - FR2_LP_NB + 1;
    if (G2.lpoff > g_fr2_nlp - 1) G2.lpoff = g_fr2_nlp > 0 ? g_fr2_nlp - 1 : 0;
    if (G2.lpoff < 0) G2.lpoff = 0;
    float y = FR2_Y0;
    for (int b = 0; b < FR2_LP_NB; b++) {
        int m = G2.lpoff + b;
        snprintf(p, sizeof p, "anim-group.rt.lpB%d", b);
        int on = m < g_fr2_nlp;
        ui_visible(p, on);
        if (!on) continue;
        const fr_lp_t *L = &g_fr2_lp[m];
        int ny = 0, ne = 0;
        for (int i = 0; i < nt; i++) if (t[i].m == m) { if (t[i].side) ne++; else ny++; }
        float bh = FR2_LP_HDR + FR2_LP_TDY * (float)(ny > ne ? ny : ne);
        if (b > 0 && y + bh > FR2_Y1) { ui_visible(p, 0); break; }
        fr2_place(p, FR_RX, y);
        char mp[64], ag[48];
        fr2_map(mp, sizeof mp, L->map); fr2_age(L->age, ag, sizeof ag);
        snprintf(q, sizeof q, "%s%s%s   %s", mp, mp[0] ? "   " : "", fr2_mode(L->isint), ag);
        snprintf(p, sizeof p, "anim-group.rt.lpB%d.lpB%ds", b, b); nr_section(p, 0.0f, FR_COLW, 24.0f, q, "", FR_SM_PT);
        snprintf(p, sizeof p, "anim-group.rt.lpB%d.lpY%d", b, b); ui_text(p, FRT("<font color=\"#3FA9F5\">YOUR TEAM</font>", "<font color=\"#3FA9F5\">TWOJA DRUŻYNA</font>"));
        snprintf(p, sizeof p, "anim-group.rt.lpB%d.lpE%d", b, b); ui_text(p, FRT("<font color=\"#FD6D51\">ENEMY TEAM</font>", "<font color=\"#FD6D51\">DRUŻYNA WROGA</font>"));
        for (int i = 0; i < nt; i++) {
            if (t[i].m != m) continue;
            int j = b * 2 * FR2_LP_NT + t[i].side * FR2_LP_NT + t[i].k;
            used[j] = 1;
            const fr_lpp_t *P = &L->p[t[i].p];
            float tx = FR_RX + (float)t[i].side * (FR2_LP_TW + FR2_LP_GAP), ty = y + FR2_LP_HDR + FR2_LP_TDY * (float)t[i].k;
            snprintf(p, sizeof p, "anim-group.rt.lpT%d", j); ui_visible(p, 1); fr2_place(p, tx, ty);
            int side = fr2_side(P->fac, t[i].side ? 1 - fr2_my_side() : fr2_my_side());
            snprintf(p, sizeof p, "anim-group.rt.lpT%d.lpTPt%d", j, j); fr2_portrait(q, sizeof q, P->name, side); fr2_img(p, q);
            snprintf(p, sizeof p, "anim-group.rt.lpT%d.lpTNm%d", j, j); gu_fit(p, P->name, FR2_LP_TW - 420.0f, 36.0f);
            snprintf(p, sizeof p, "anim-group.rt.lpT%d.lpTTt%d", j, j); gu_fit(p, fr2_rank_title(P->name), FR2_LP_TW - 160.0f, 21.0f);
            const fr_pm_t *pm = fr2_pm(P->id);
            const char *ch = pm && pm->k ? FRT("BLOCKED", "ZABLOKOWANY") : !strcmp(P->rel, "friend") || fr2_friend(P->id) ? FRT("FRIEND", "ZNAJOMY") :
                             pm && pm->v ? FRT("VOICE MUTED", "GŁOS WYCISZONY") : pm && pm->c ? FRT("CHAT MUTED", "CZAT WYCISZONY") : "";
            snprintf(p, sizeof p, "anim-group.rt.lpT%d.lpTC%d", j, j);
            { char c[140]; snprintf(c, sizeof c, "%sBg", p); ui_visible(c, ch[0] != 0); snprintf(c, sizeof c, "%sTx", p); ui_visible(c, ch[0] != 0); }
            if (ch[0]) nr_chip(p, ch, 0.0f, FR2_LP_TW - 14.0f, 21.0f);
            snprintf(p, sizeof p, "anim-group.rt.lpT%d.lpTFill%d", j, j); gu_fade(p, i == foc || i == hov);
            fr2_vis_add(i, tx, ty, FR2_LP_TW, FR2_LP_TH);
            if (i == foc) { *fx = tx; *fy = ty; *fw = FR2_LP_TW; *fh = FR2_LP_TH; }
        }
        y += bh + FR2_LP_BGAP;
    }
    for (int j = 0; j < FR2_LP_NB * 2 * FR2_LP_NT; j++) if (!used[j]) { snprintf(p, sizeof p, "anim-group.rt.lpT%d", j); ui_visible(p, 0); }
    nr_scroll_v("anim-group.rt.rSc", 3694.0f, FR2_Y0, FR2_Y1, FR2_Y1 - FR2_Y0, G2.lpoff, FR2_LP_NB, g_fr2_nlp);
}
static void fr2_hide_pools(int on, int ban, int off, int more, int hdr) {
    char p[64];
    for (int i = on; i < FR_RROWS; i++) fr_set_row_at(1, i, NULL, 0, 0, 0.0f);
    for (int i = ban; i < FR2_NB; i++) { snprintf(p, sizeof p, "anim-group.rt.bRow%d", i); ui_visible(p, 0); }
    for (int i = off; i < FR2_NO; i++) { snprintf(p, sizeof p, "anim-group.rt.oRow%d", i); ui_visible(p, 0); }
    if (!more) ui_visible("anim-group.rt.oMr", 0);
    for (int i = hdr; i < 3; i++) { snprintf(p, sizeof p, "anim-group.rt.rH%d", i); ui_visible(p, 0); }
}
// the right column for the open tab; *fx.. = the focused entry's rect (fh 0 = none drawn)
static void fr2_fill_right(float *fx, float *fy, float *fw, float *fh) {
    char p[160], a[200], st[200], pt[200];
    G2.nvis = 0; *fh = 0.0f;
    fr2_tabs_fill();
    int foc = F13.col == 1 ? F13.foc[1] : -1;
    int hov = F13.hv_col == 1 ? F13.hv_row : -1;
    if (!G2.blk && G2.tab == FR2_T_LAST) {
        fr2_hide_pools(0, 0, 0, 0, 0);
        ui_visible("anim-group.rt.rMore", 0);
        int nt = fr2_nfoc();
        if (F13.foc[1] >= nt) F13.foc[1] = nt ? nt - 1 : 0;
        ui_visible("anim-group.rt.rEmpty", nt == 0);
        if (!nt) {
            ui_text("anim-group.rt.rEmpty", G2.lp_have ? FRT("NO MATCHES YET. THE PLAYERS OF YOUR NEXT MATCHES SHOW UP HERE.", "JESZCZE ŻADNYCH MECZÓW. GRACZE Z TWOICH NASTĘPNYCH MECZÓW POJAWIĄ SIĘ TUTAJ.")
                                                       : FRT("LOADING YOUR LAST MATCHES", "WCZYTYWANIE OSTATNICH MECZÓW"));
            for (int b = 0; b < FR2_LP_NB; b++) { snprintf(p, sizeof p, "anim-group.rt.lpB%d", b); ui_visible(p, 0); }
            for (int j = 0; j < FR2_LP_NB * 2 * FR2_LP_NT; j++) { snprintf(p, sizeof p, "anim-group.rt.lpT%d", j); ui_visible(p, 0); }
            nr_scroll_v("anim-group.rt.rSc", 3694.0f, FR2_Y0, FR2_Y1, FR2_Y1 - FR2_Y0, 0, 1, 0);
            return;
        }
        fr2_lp_fill(foc, hov, fx, fy, fw, fh);
        return;
    }
    for (int b = 0; b < FR2_LP_NB; b++) { snprintf(p, sizeof p, "anim-group.rt.lpB%d", b); ui_visible(p, 0); }
    for (int j = 0; j < FR2_LP_NB * 2 * FR2_LP_NT; j++) { snprintf(p, sizeof p, "anim-group.rt.lpT%d", j); ui_visible(p, 0); }
    fr2_e_t e[FR2_NE];
    int ne = fr2_entries(e, FR2_NE), nf = 0;
    for (int i = 0; i < ne; i++) if (e[i].kind != FR2_E_HDR) nf++;
    if (F13.foc[1] >= nf) F13.foc[1] = nf ? nf - 1 : 0;
    if (F13.foc[1] < 0) F13.foc[1] = 0;
    // the window: F13.off[1] = the first entry drawn; the focused entry (and its sub header) in view
    int fe = fr2_foc_entry(e, ne, F13.foc[1]);
    if (F13.off[1] > ne - 1) F13.off[1] = ne > 0 ? ne - 1 : 0;
    if (F13.off[1] < 0) F13.off[1] = 0;
    if (fe >= 0) {
        int top = fe > 0 && e[fe - 1].kind == FR2_E_HDR ? fe - 1 : fe;
        if (top < F13.off[1]) F13.off[1] = top;
        for (;;) {
            float h = 0.0f;
            for (int i = F13.off[1]; i <= fe; i++) h += fr2_eh(e[i].kind);
            if (FR2_Y0 + h - 16.0f <= FR2_Y1 || F13.off[1] >= fe) break;
            F13.off[1]++;
        }
    }
    if (F13.foc[1] == 0 && fe >= 0 && fe <= 1) F13.off[1] = 0;
    int non = 0, nban = 0, noff = 0, nmore = 0, nhdr = 0, shown_last = F13.off[1] - 1;
    float y = FR2_Y0;
    fr_row_t inv[1 + 2 * FR_NPI + 2 * FR_NR];
    int ninv = fr2_inv_rows(inv, (int)(sizeof inv / sizeof inv[0]));
    for (int i = F13.off[1]; i < ne; i++) {
        int fidx = -1;
        if (e[i].kind != FR2_E_HDR) { fidx = 0; for (int k = 0; k < i; k++) if (e[k].kind != FR2_E_HDR) fidx++; }
        float eh = fr2_eh(e[i].kind), bh = e[i].kind == FR2_E_HDR ? FR2_HDR_H : e[i].kind == FR2_E_OFF ? FR2_OFF_H : e[i].kind == FR2_E_MORE ? FR2_MORE_H : FR_ROWH;
        if (y + bh > FR2_Y1) break;
        int f = fidx >= 0 && fidx == foc, h = fidx >= 0 && fidx == hov;
        int ok = 1;
        switch (e[i].kind) {
        case FR2_E_HDR: {
            if (nhdr >= 3) { ok = 0; break; }
            static const char *const H[3][2] = {{"ONLINE", "ONLINE"}, {"IN A MATCH", "W MECZU"}, {"OFFLINE", "OFFLINE"}};
            int cnt = 0;
            for (int k = 0; k < g_f13.nf; k++) if (fr2_grp(&g_f13.f[k]) == e[i].idx) cnt++;
            snprintf(p, sizeof p, "anim-group.rt.rH%d", nhdr); ui_visible(p, 1); fr2_place(p, FR_RX, y);
            snprintf(a, sizeof a, "%s  %d", FRT(H[e[i].idx][0], H[e[i].idx][1]), cnt);
            char r[64] = "";
            if (e[i].idx == 2 && !G2.unfold && cnt > FR2_OFF_FOLD) snprintf(r, sizeof r, FRT("+ %d MORE", "+ JESZCZE %d"), cnt - FR2_OFF_FOLD);
            snprintf(p, sizeof p, "anim-group.rt.rH%d.rH%ds", nhdr, nhdr); nr_section(p, 0.0f, FR_COLW, FR2_HDR_CY, a, r, FR_SM_PT);
            nhdr++;
            break;
        }
        case FR2_E_ON: case FR2_E_INV: case FR2_E_BLK: {
            if (non >= FR_RROWS) { ok = 0; break; }
            fr_rd_t d;
            memset(&d, 0, sizeof d);
            if (e[i].kind == FR2_E_ON) fr2_friend_rd(&g_f13.f[e[i].idx], &d, st, sizeof st, pt, sizeof pt, f, h);
            else if (e[i].kind == FR2_E_BLK) {
                const fr_pm_t *pm = &g_f13.pm[e[i].idx];
                fr2_portrait(pt, sizeof pt, pm->name, fr2_my_side());
                d.name = pm->name; d.pt = pt; d.tt = fr2_rank_title(pm->name);
                d.st = pm->k ? FRT("BLOCKED - NO INVITES, MESSAGES OR VOICE", "ZABLOKOWANY - BEZ ZAPROSZEŃ, WIADOMOŚCI I GŁOSU") : pm->v && pm->c ? FRT("VOICE AND CHAT MUTED", "GŁOS I CZAT WYCISZONE") :
                       pm->v ? FRT("VOICE MUTED", "GŁOS WYCISZONY") : FRT("CHAT MUTED", "CZAT WYCISZONY");
                d.cg = pm->k ? FRT("BLOCKED", "ZABLOKOWANY") : FRT("MUTED", "WYCISZONY");
                d.ac = pm->k ? FRT("UNBLOCK", "ODBLOKUJ") : FRT("UNMUTE", "WYŁĄCZ WYCISZENIE");
            } else {
                const fr_row_t *r = &inv[e[i].idx < ninv ? e[i].idx : 0];
                int pri, sec; fr_row_actions(1, 0, r, 1, &pri, &sec);
                d.ac = fr_label(pri);
                const char *nm = r->kind == FR_K_PINV ? g_f13.pinv[r->idx].name : r->kind == FR_K_PASK ? g_f13.pask[r->idx].name : r->kind == FR_K_REQ ? g_f13.in[r->idx].name : r->kind == FR_K_OUT ? g_f13.out[r->idx].name : NULL;
                if (r->kind == FR_K_ADD) {
                    if (F13.typing) { y += eh; shown_last = i; if (h || f) fr2_vis_add(fidx, FR_RX, y - eh, FR_COLW, bh); continue; }     // the text field sits over this slot
                    d.name = FRT("ADD A FRIEND", "DODAJ ZNAJOMEGO"); d.st = FRT("BY PLAYER NAME OR STEAM ID   |   F", "PO NAZWIE GRACZA LUB ID STEAM   |   F"); d.ac = FRT("TYPE A NAME", "WPISZ NAZWĘ");
                    d.flat = 0;
                } else {
                    fr2_portrait(pt, sizeof pt, nm, fr2_my_side());
                    d.name = nm; d.pt = pt; d.tt = fr2_rank_title(nm);
                    if (r->kind == FR_K_PINV) { d.st = FRT("INVITED YOU TO A PARTY", "ZAPRASZA CIĘ DO GRUPY"); d.cw = FRT("INVITE", "ZAPROSZENIE"); }
                    else if (r->kind == FR_K_PASK) { d.st = FRT("ASKS TO JOIN YOUR PARTY", "PROSI O DOŁĄCZENIE DO GRUPY"); d.cw = FRT("REQUEST", "PROŚBA"); }
                    else if (r->kind == FR_K_REQ) { d.st = FRT("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ TWOIM ZNAJOMYM"); d.cw = FRT("REQUEST", "PROŚBA"); }
                    else d.st = FRT("REQUEST SENT - WAITING FOR AN ANSWER", "ZAPROSZENIE WYSŁANE - CZEKA NA ODPOWIEDŹ");
                }
            }
            if (e[i].kind == FR2_E_INV && inv[e[i].idx].kind == FR_K_ADD) { g_fr_player = 0; fr_set_row_at(1, non, &d, f, h, y); g_fr_player = 1; }
            else fr_set_row_at(1, non, &d, f, h, y);
            non++;
            break;
        }
        case FR2_E_BAN: if (nban >= FR2_NB) { ok = 0; break; } fr2_banner(nban++, &g_f13.f[e[i].idx], y, f, h); break;
        case FR2_E_OFF: if (noff >= FR2_NO) { ok = 0; break; } fr2_offline(noff++, &g_f13.f[e[i].idx], y, f, h); break;
        case FR2_E_MORE:
            ui_visible("anim-group.rt.oMr", 1); fr2_place("anim-group.rt.oMr", FR_RX, y);
            snprintf(a, sizeof a, FRT("SHOW ALL OFFLINE FRIENDS  (+%d)", "POKAŻ WSZYSTKICH OFFLINE  (+%d)"), e[i].idx);
            gu_fit("anim-group.rt.oMr.oMrTx", a, FR_COLW - 72.0f, FR_SM_PT);
            gu_fade("anim-group.rt.oMr.oMrFill", f || h);
            nmore = 1;
            break;
        }
        if (!ok) break;
        if (fidx >= 0) { fr2_vis_add(fidx, FR_RX, y, FR_COLW, bh); if (f) { *fx = FR_RX; *fy = y; *fw = FR_COLW; *fh = bh; } }
        shown_last = i;
        y += eh;
    }
    fr2_hide_pools(non, nban, noff, nmore, nhdr);
    int rest = 0;
    for (int i = shown_last + 1; i < ne; i++) if (e[i].kind != FR2_E_HDR) rest++;
    snprintf(a, sizeof a, FRT("+ %d MORE", "+ JESZCZE %d"), rest);
    ui_text("anim-group.rt.rMore", rest > 0 ? a : "");
    fr2_place("anim-group.rt.rMore", FR_RX + FR_COLW, FR2_Y1 + 4.0f);
    ui_visible("anim-group.rt.rMore", rest > 0);
    ui_visible("anim-group.rt.rEmpty", nf == 0);
    if (!nf) ui_text("anim-group.rt.rEmpty", G2.blk ? FRT("NOBODY IS BLOCKED OR MUTED. A PLAYER'S CARD (FRIENDS > LAST PLAYERS) MUTES OR BLOCKS THEM.", "NIKT NIE JEST ZABLOKOWANY ANI WYCISZONY. KARTA GRACZA (ZNAJOMI > OSTATNI GRACZE) GO WYCISZA LUB BLOKUJE.")
                                       : FRT("NO FRIENDS YET. ADD ONE ON THE INVITES TAB (F) OR FROM A PLAYER'S CARD IN LAST PLAYERS.", "JESZCZE NIE MASZ ZNAJOMYCH. DODAJ KOGOŚ W ZAKŁADCE ZAPROSZENIA (F) LUB Z KARTY GRACZA W OSTATNICH GRACZACH."));
    int first = 0; for (int k = 0; k < F13.off[1] && k < ne; k++) if (e[k].kind != FR2_E_HDR) first++;
    nr_scroll_v("anim-group.rt.rSc", 3694.0f, FR2_Y0, FR2_Y1, FR2_Y1 - FR2_Y0, first, nf - first - rest, nf);
}
// ------------------------------------------------------------------ the mouse
static int fr2_scan(float cx, float cy, int *col, int *row) {    // 1 = the cursor is on a right entry / a card row / a tab
    G2.hv_tab = -1;
    if (!G2.blk && cy >= FR_SEC_Y - 34.0f && cy <= FR_SEC_Y + 34.0f) for (int k = 0; k < 3; k++) if (cx >= G2.tab_x[k] - 10.0f && cx <= G2.tab_x[k] + G2.tab_w[k] + 10.0f) { G2.hv_tab = k; return 1; }
    for (int i = 0; i < G2.nvis; i++) if (cx >= G2.vis[i].x && cx <= G2.vis[i].x + G2.vis[i].w && cy >= G2.vis[i].y && cy <= G2.vis[i].y + G2.vis[i].h) { *col = 1; *row = G2.vis[i].foc; return 1; }
    if (fr2_card_vis() && cx >= FR_LX && cx <= FR_LX + FR_COLW) {
        int a[FR2_PC_NR], n = fr2_card_acts(a);
        for (int k = 0; k < n; k++) { float y = fr2_card_ry(a, n, k); if (cy >= y && cy <= y + FR2_PC_RH) { *col = 0; *row = k; return 1; } }
    }
    return 0;
}
// ------------------------------------------------------------------ actions
static const char *fr2_okmsg(void) { return G2.okmsg; }
static void fr2_write(int code, int sub, const char *arg, const char *ok) { snprintf(G2.okmsg, sizeof G2.okmsg, "%s", ok ? ok : ""); fr_act_queue(code, sub, arg); }
static void fr2_pm_set(const char *id, char what, int on, const char *ok) {
    char a[64];
    snprintf(a, sizeof a, "%s\n%c=%d", id, what, on);
    fr2_write(A_PM, 27, a, ok);
}
static void fr2_tab_set(int t) {
    if (t == G2.tab) return;
    G2.tab = t; F13.foc[1] = 0; F13.off[1] = 0; G2.lpoff = 0;
    if (G2.card && t != FR2_T_LAST) G2.card = 0;
    if (F13.col == 2 && t == FR2_T_LAST) F13.col = 1;
    if (F13.col == 0 && t == FR2_T_LAST) F13.col = 1;
    fr_sfx(); F13.dirty = 1;
}
static void fr2_open_card_friend(const fr_f_t *x) {
    fr2_card_set(x->id, x->name, x->fac, -1, -1);
    G2.card = 1; F13.col = 0; F13.foc[0] = 0; F13.dirty = 1;
    ui_sfx("sfx-select");
}
// the right column's primary / second action names (prompts) and doers. foc = the focus index.
static void fr2_entry_acts(int foc, int *pri, int *sec) {
    *pri = *sec = A_NONE;
    if (!G2.blk && G2.tab == FR2_T_LAST) { if (foc < fr2_nfoc()) { *pri = A_CARD; *sec = A_REPORT; } return; }
    fr2_e_t e[FR2_NE];
    int ne = fr2_entries(e, FR2_NE), i = fr2_foc_entry(e, ne, foc);
    if (i < 0) return;
    switch (e[i].kind) {
    case FR2_E_BLK: *pri = A_UNBLOCK; break;
    case FR2_E_MORE: *pri = A_MORE; break;
    case FR2_E_INV: { fr_row_t r[1 + 2 * FR_NPI + 2 * FR_NR]; int nr = fr2_inv_rows(r, (int)(sizeof r / sizeof r[0])); fr_row_actions(1, e[i].idx, r, nr, pri, sec); break; }
    default: {
        const fr_f_t *f = &g_f13.f[e[i].idx];
        int fj = fr13_friend_join(f);
        *pri = fj == 1 ? (fr13_presence(f->status) == 4 ? A_JOINM : A_PJOIN) : fj == 2 ? A_PASK : fr13_can_invite(&g_f13, f) ? A_INVITE : A_NONE;
        *sec = A_CARD;
    }
    }
}
static void fr2_entry_do(int code, int foc) {
    if (code == A_NONE) return;
    if (!G2.blk && G2.tab == FR2_T_LAST) {
        if (code == A_CARD || code == A_REPORT) { F13.col = 0; F13.foc[0] = 0; G2.crep = code == A_REPORT; G2.rsel = -1; F13.dirty = 1; ui_sfx("sfx-select"); }
        return;
    }
    fr2_e_t e[FR2_NE];
    int ne = fr2_entries(e, FR2_NE), i = fr2_foc_entry(e, ne, foc);
    if (i < 0) return;
    if (e[i].kind == FR2_E_MORE) { G2.unfold = 1; F13.dirty = 1; ui_sfx("sfx-select"); return; }
    if (e[i].kind == FR2_E_BLK) { fr2_pm_set(g_f13.pm[e[i].idx].id, 'k', 0, g_f13.pm[e[i].idx].k ? FRT("UNBLOCKED", "ODBLOKOWANO") : FRT("UNMUTED", "WYCISZENIE WYŁĄCZONE")); return; }
    if (e[i].kind == FR2_E_INV) { fr_row_t r[1 + 2 * FR_NPI + 2 * FR_NR]; int nr = fr2_inv_rows(r, (int)(sizeof r / sizeof r[0])); fr_do(code, 1, e[i].idx, r, nr); return; }
    const fr_f_t *f = &g_f13.f[e[i].idx];
    if (code == A_CARD) { fr2_open_card_friend(f); return; }
    if (code == A_INVITE) { fr_act_queue(code, 6, f->id); return; }
    if (code == A_PJOIN || code == A_PASK || code == A_JOINM) { fr_act_queue(code == A_JOINM ? A_PJOIN : code, 25, f->id); return; }
}
static const char *fr2_label(int a) {
    switch (a) {
    case A_CARD: return FRT("PLAYER CARD", "KARTA GRACZA");
    case A_REPORT: return FRT("REPORT", "ZGŁOŚ");
    case A_MORE: return FRT("SHOW ALL", "POKAŻ WSZYSTKICH");
    case A_UNBLOCK: return FRT("UNBLOCK / UNMUTE", "ODBLOKUJ / WYŁĄCZ WYCISZENIE");
    case A_JOINM: return FRT("JOIN MATCH", "DOŁĄCZ DO MECZU");
    default: return fr_label(a);
    }
}
static void fr2_card_do(int k) {                              // the card's row k (SELECT)
    int a[FR2_PC_NR], n = fr2_card_acts(a);
    if (k < 0 || k >= n) return;
    int c = a[k];
    const fr_f_t *f = fr2_friend(G2.cid);
    const fr_pm_t *pm = fr2_pm(G2.cid);
    char m[160];
    switch (c) {
    case C_JOIN: if (f) fr_act_queue(A_PJOIN, 25, f->id); break;
    case C_ADD: fr2_write(A_ADD, 3, G2.cid, NULL); break;
    case C_ACCEPT: fr_act_queue(A_ACCEPT, 4, G2.cid); break;
    case C_INVITE: fr_act_queue(A_INVITE, 6, G2.cid); break;
    case C_MSG: if (f) { fm_open_id(f->id); G2.card = 0; } break;
    case C_STATS: G2.cstats = !G2.cstats; ui_sfx("sfx-select"); break;
    case C_MV: snprintf(m, sizeof m, "%s", pm && pm->v ? FRT("VOICE UNMUTED", "GŁOS WŁĄCZONY") : FRT("VOICE MUTED - YOU DO NOT HEAR THEM", "GŁOS WYCISZONY - NIE SŁYSZYSZ GO")); fr2_pm_set(G2.cid, 'v', !(pm && pm->v), m); break;
    case C_MC: snprintf(m, sizeof m, "%s", pm && pm->c ? FRT("CHAT UNMUTED", "CZAT WŁĄCZONY") : FRT("CHAT MUTED - THEIR MESSAGES ARE HIDDEN", "CZAT WYCISZONY - JEGO WIADOMOŚCI SĄ UKRYTE")); fr2_pm_set(G2.cid, 'c', !(pm && pm->c), m); break;
    case C_BLOCK:
        if (pm && pm->k) { fr2_pm_set(G2.cid, 'k', 0, FRT("UNBLOCKED", "ODBLOKOWANO")); break; }
        if (f && !fr2_armed(C_BLOCK)) { snprintf(G2.arm, sizeof G2.arm, "%s", G2.cid); G2.arm_code = C_BLOCK; G2.arm_ms = GetTickCount64(); ui_sfx("sfx-cycle"); fr_msg(FRT("BLOCKING ENDS THE FRIENDSHIP - PRESS AGAIN TO BLOCK", "BLOKADA KOŃCZY ZNAJOMOŚĆ - NACIŚNIJ PONOWNIE"), 0); break; }
        G2.arm[0] = 0;
        fr2_pm_set(G2.cid, 'k', 1, FRT("BLOCKED - NO INVITES, MESSAGES OR VOICE FROM THEM", "ZABLOKOWANO - BEZ ZAPROSZEŃ, WIADOMOŚCI I GŁOSU"));
        break;
    case C_REMOVE:
        if (!fr2_armed(C_REMOVE)) { snprintf(G2.arm, sizeof G2.arm, "%s", G2.cid); G2.arm_code = C_REMOVE; G2.arm_ms = GetTickCount64(); ui_sfx("sfx-cycle"); break; }
        G2.arm[0] = 0;
        fr_act_queue(A_REMOVE, 5, G2.cid);
        break;
    case C_RSEND:
        if (G2.rsel < 0 || G2.rep_out) { ui_sfx("sfx-menu-error"); break; }
        if (rp_send_named(G2.cname, G2.rsel)) { G2.rep_out = 1; ui_sfx("sfx-select"); fr_msg(FRT("SENDING THE REPORT", "WYSYŁANIE ZGŁOSZENIA"), 1); }
        else { ui_sfx("sfx-menu-error"); fr_msg(FRT("A REPORT IS ALREADY BEING SENT - WAIT A MOMENT", "ZGŁOSZENIE JUŻ SIĘ WYSYŁA - POCZEKAJ"), 0); }
        break;
    case C_RCANCEL: G2.crep = 0; G2.rsel = -1; F13.foc[0] = 0; ui_sfx("sfx-select"); break;
    default: if (c >= C_R0 && c < C_R0 + 7) { G2.rsel = c - C_R0; ui_sfx("sfx-cycle"); } break;
    }
    F13.dirty = 1;
}
static int fr2_card_pri(int k) {                              // the SELECT prompt's word on card row k (A_* or -1 = the card's own label)
    int a[FR2_PC_NR], n = fr2_card_acts(a);
    return k >= 0 && k < n ? a[k] : -1;
}
// LAST PLAYERS: up / down / left / right on the tile grid; returns the new focus (or -1 = leave the grid to the left)
static int fr2_lp_nav(int foc, int dx, int dy) {
    fr2_tile_t t[FR_NLP * FR_NLPP];
    int n = fr2_tiles(t, FR_NLP * FR_NLPP);
    if (!n) return foc;
    if (foc < 0 || foc >= n) return 0;
    fr2_tile_t c = t[foc];
    if (dx) {
        int s = c.side + dx;
        if (s < 0) return -1;
        if (s > 1) return foc;
        int best = -1;
        for (int i = 0; i < n; i++) if (t[i].m == c.m && t[i].side == s && (best < 0 || abs(t[i].k - c.k) < abs(t[best].k - c.k))) best = i;
        return best >= 0 ? best : foc;
    }
    // up / down: the same side, the next row; past a block's end into the next block (that side, else the other)
    int order[FR_NLP * FR_NLPP], no = 0;
    for (int m = 0; m < g_fr2_nlp; m++) {
        int ns = 0; for (int i = 0; i < n; i++) if (t[i].m == m && t[i].side == c.side) ns++;
        for (int i = 0; i < n; i++) if (t[i].m == m && (ns ? t[i].side == c.side : t[i].side != c.side)) order[no++] = i;
    }
    for (int i = 0; i < no; i++) if (order[i] == foc) { int j = i + dy; if (j < 0) j = 0; if (j >= no) j = no - 1; return order[j]; }
    return foc;
}
static void fr2_lp_card_follow(void) {                        // LAST PLAYERS: the card shows the focused tile's player
    if (G2.blk || G2.tab != FR2_T_LAST || F13.col != 1) return;
    fr2_tile_t t[FR_NLP * FR_NLPP];
    int n = fr2_tiles(t, FR_NLP * FR_NLPP), f = F13.foc[1];
    if (f < 0 || f >= n) return;
    const fr_lp_t *L = &g_fr2_lp[t[f].m];
    const fr_lpp_t *P = &L->p[t[f].p];
    fr2_card_set(P->id, P->name, P->fac, t[f].side, t[f].m);
}
// ------------------------------------------------------------------ the line: reads (LAST PLAYERS, PLAYER INFO) and the replies
static void fr2_on_reply(const fr13_t *d) {
    if (d->has_lp) { g_fr2_nlp = d->nlp; memcpy(g_fr2_lp, d->lp, sizeof g_fr2_lp); G2.lp_have = 1; F13.dirty = 1; }
    if (d->pi.has) { g_fr2_pi = d->pi; F13.dirty = 1; }
}
static int fr2_net_rd(uint64_t now) {                          // fr_net_tick: 1 = a read went out (or waits for the line)
    if (G2.rd_lp) { if (fr_start(28, "")) { G2.rd_lp = 0; G2.lp_ms = now; } return 1; }
    if (G2.rd_pi) { if (fr_start(29, G2.rd_arg)) G2.rd_pi = 0; return 1; }
    return 0;
}
static void fr2_tick(uint64_t now) {                           // fr_page_tick: what to ask for, the card report's answer
    if (!G2.blk && G2.tab == FR2_T_LAST && (!G2.lp_have || now - G2.lp_ms > 20000) && !G2.rd_lp && now - G2.lp_ms > 3000) { G2.rd_lp = 1; G2.lp_ms = now; }
    fr2_lp_card_follow();
    if (G2.card && G2.tab != FR2_T_LAST && F13.col != 0) G2.card = 0;
    if (fr2_card_vis() && G2.cid[0] && now - G2.cid_ms >= 200 && (strcmp(G2.pi_for, G2.cid) || now - G2.pi_ms > 15000) && !G2.rd_pi) {
        snprintf(G2.pi_for, sizeof G2.pi_for, "%s", G2.cid); snprintf(G2.rd_arg, sizeof G2.rd_arg, "%s", G2.cid);
        G2.rd_pi = 1; G2.pi_ms = now;
    }
    if (G2.arm[0] && now - G2.arm_ms >= 4000) { G2.arm[0] = 0; F13.dirty = 1; }
    if (G2.rep_out) {
        const char *why = "";
        int r = rp_named_poll(&why);
        if (r) {
            G2.rep_out = 0; F13.dirty = 1;
            if (r == 1) { fr_msg(FRT("THANK YOU. EVERY REPORT IS REVIEWED.", "DZIĘKUJEMY. KAŻDE ZGŁOSZENIE JEST SPRAWDZANE."), 1); G2.crep = 0; G2.rsel = -1; F13.foc[0] = 0; ui_sfx("sfx-select"); }
            else {
                char m[200];
                snprintf(m, sizeof m, "%s %s", FRT("REPORT NOT SENT.", "ZGŁOSZENIE NIE ZOSTAŁO WYSŁANE."), why && why[0] ? loc_tr(why) ? loc_tr(why) : why : "");
                fr_msg(m, 0); ui_sfx("sfx-menu-error");
            }
        }
    }
}
