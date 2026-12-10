// RULES box: after the UNFINISHED notice (launchnote.c), to1/rules-notice (tools/features/notice_widgets2.py; look = the message
// box, mbox.c): voice / text chat (trash talk is fine - mute it with the ESC menu speaker icon, slurs / hate speech / threats are a ban), cheating (permanent ban), exploiting (bans,
// permanent for heavy abuse), bans are final, how to report.
//   - I ACCEPT THE RULES is locked for RU_READ_MS (countdown in its label); CONTINUE is greyed until it is ticked. Back does nothing.
//   - CONTINUE writes t2r-rules.txt ("accepted <RU_VER>") next to the exe: the box comes back only when RU_VER goes up (the rules text changed).
//   - pushed on the MP menu after the TWELVE WEEKS loading screen (notes_ready: the page gone, the entry hand-off over) and the launch notice; while it is due / up ln_busy() is true (the
//     kick box, reconnect box and clan pages wait).
//   - text: English with <font color> emphasis; the loc layer translates it piece by piece (tools/loc/pl/11-notice.txt).
// t2r-test-autofind.txt: ticks + continues by itself once unlocked.   Logs: 'rules: ...'.   Included from t2r-ext.c after launchnote.c.
#define RU_READ_MS 5000
#define RU_VER 1
#define RU_RED "<font color=\"#FD6D51\">"
static struct { int st, pushes; uint64_t pushed_at; } g_ru;     // st: 0 unknown, 1 due, 2 pushed, 3 up, 4 done
static uint64_t g_ru_page;
static mb_t g_ru_mb;
#define RU_H 1572.0f                   // = notice_widgets2.rules_layout()["h"]
static void ru_init(void) {
    if (g_ru.st) return;
    if (!g_ru_page) g_ru_page = page_id("rules-notice");
    if (!g_ru_page) { g_ru.st = 4; xlog("rules: no to1/rules-notice page (older gui2-widgets.pak) - not shown"); return; }
    int v = 0;
    FILE *f = exe_side_open("t2r-rules.txt", "r");
    if (f) { if (fscanf(f, "accepted %d", &v) != 1) v = 0; fclose(f); }
    if (v >= RU_VER) { g_ru.st = 4; xlog("rules: not shown (t2r-rules.txt: accepted, version %d)", RU_VER); }
    else { g_ru.st = 1; xlog("rules: due this launch (version %d, accepted %d)", RU_VER, v); }
}
static int ru_busy(void) { ru_init(); return g_ru.st >= 1 && g_ru.st <= 3; }
// the RULES box and the patch notes come AFTER the TWELVE WEEKS loading screen: the MP menu on top, the loading page gone (g_lds_hold 0), the
// entry hand-off over (g_ent_st 0; a page pushed during it would make the hand-off miss the MP menu) and the launch notice done - all of that
// for NOTES_SETTLE_MS in a row, so the box fades in over the settled menu, not in the hand-off's fade-up
#define NOTES_SETTLE_MS 500
static int notes_ready(uint64_t top, uint64_t pmain, uint64_t now) {
    static uint64_t since;
    // user 12-10 ("i hear the faction pick screen but dont see it"): with no side the notes held CHOOSE YOUR SIDE back, the 8 s veil watchdog
    // showed the MP menu, and the side page later came up over that visible menu. No side: the side page first, the notes after the pick.
    if (top != pmain || g_lds_hold || g_ent_st != 0 || ln_own_busy() || g_side_none) { since = 0; return 0; }
    if (!since) since = now;
    return now - since >= NOTES_SETTLE_MS;
}
static void ru_fill(int left_s) {
    char b[160];
    mb_text("anim-group.ruBox.ruP0", "These rules apply to every match, the voice chat and the text chat.");
    mb_text("anim-group.ruBox.ruB0", LN_EM "Trash talk is fine</font>: ez, noob, you suck, your team sucks. Use common sense. If it bothers you, " LN_EM "mute them</font>: ESC, then the speaker icon next to their name.");
    mb_text("anim-group.ruBox.ruB1", LN_EM "Slurs, hate speech and threats</font> get you " RU_RED "banned</font>: that includes telling someone to kill themselves or that you hope they die. The voice chat of a reported player is kept for review.");
    mb_text("anim-group.ruBox.ruB2", LN_EM "Cheating is strictly forbidden</font>: trainers, aim or wall hacks, speed hacks, modified game files. " RU_RED "Permanent ban</font>.");
    mb_text("anim-group.ruBox.ruB3", LN_EM "Exploiting is strictly forbidden</font>: abusing bugs, going out of the map, into walls or under the floor. Exploit bans are " LN_EM "not permanent</font>, but heavy abuse leads to a " RU_RED "permanent ban</font>.");
    mb_text("anim-group.ruBox.ruB4", LN_EM "Bans are final</font>. No ban is lifted early. A new account of a banned player is banned too.");
    mb_text("anim-group.ruBox.ruP1", "Someone breaking the rules? Report them in the match: ESC, then the " LN_EM "warning icon</font> next to their name.");
    if (left_s > 0) snprintf(b, sizeof b, "I ACCEPT THE RULES (%d)", left_s);
    else snprintf(b, sizeof b, "I ACCEPT THE RULES");
    mb_text("anim-group.ruBox.ruCheck.ruAck", b);
}
static void ru_page(int entered) {
    static uint64_t t0, out_at; static int focus, ticked, h_sel, h_back, h_u, h_d, refill, gone, last_left, hov_last;
    static float a_ck, a_b0, a_fr, a_grp, a_dim; static int v_tick;
    uint64_t now = GetTickCount64();
    if (entered) {
        g_ru.st = 3; g_ru.pushes = 0;
        t0 = now; out_at = 0; focus = 0; ticked = 0; gone = 0; refill = 10; last_left = -1; hov_last = -1;
        h_sel = h_back = h_u = h_d = 1;                  // whatever is held when the page opens
        a_ck = a_b0 = a_fr = a_grp = a_dim = -1.0f; v_tick = -1;
        mb_begin(&g_ru_mb, RU_H);
        ru_fill(RU_READ_MS / 1000);
        xlog("rules: page up - %d s reading lock", RU_READ_MS / 1000);
    } else if (refill && !--refill) ru_fill(last_left > 0 ? last_left : 0);
    if (gone) { w_alpha(ui_w("anim-group"), 0.0f); w_alpha(ui_w("ruDimG"), 0.0f); return; }
    int64_t rd = (int64_t)(now - t0);
    int locked = rd < RU_READ_MS;
    int left = locked ? (int)((RU_READ_MS - rd + 999) / 1000) : 0;
    if (left != last_left) { last_left = left; ru_fill(left); }
    int sel = menu_edge(0x6695c5b7921bb5ddULL /* menu-select */, &h_sel);
    int back = menu_edge(fnv64("menu-back"), &h_back);
    int up = menu_edge(0xb470a102b9a3f2d0ULL /* menu-up */, &h_u), dn = menu_edge(0x14d6eedde980c845ULL /* menu-down */, &h_d);
    if (out_at) {                                   // leaving: box + dim fade out in 0.3 s, then the page pops
        float f = 1.0f - (float)(now - out_at) / 300.0f;
        if (f < 0.0f) f = 0.0f;
        w_alpha(ui_w("anim-group"), f); w_alpha(ui_w("ruDimG"), f);
        if (now - out_at >= 300) {
            gone = 1; g_ru.st = 4; pop_page();
            FILE *fo = exe_side_open("t2r-rules.txt", "w");
            if (fo) { fprintf(fo, "accepted %d\n", RU_VER); fclose(fo); }
            xlog("rules: accepted (t2r-rules.txt %s)", fo ? "written" : "NOT written");
        }
        return;
    }
    // mouse: the control under the cursor takes the focus when the cursor moves onto it; a click acts on the control under the cursor
    int hov = -1;
    if (!locked) {
        if (ui_mouse_over("anim-group.ruBox.ruCheck", 1)) hov = 0;
        else if (ticked && mb_hover(&g_ru_mb) == 0) hov = 1;
    }
    if (hov >= 0 && hov != hov_last && hov != focus) { focus = hov; ui_sfx("sfx-cycle"); }
    hov_last = hov;
    int act = -1;
    if (g_click_edge && hov >= 0) act = hov;
    else if (sel && !ui_select_is_mouse()) act = focus;
    if (g_test_autofind && !locked && rd > RU_READ_MS + 1000) { act = ticked ? 1 : 0; if (ticked) xlog("test autofind: rules accepted"); }
    if (back || (sel && act < 0 && !ui_select_is_mouse())) ui_sfx("sfx-menu-error");
    if (act == 0) {
        if (locked) ui_sfx("sfx-menu-error");
        else { ticked = !ticked; focus = ticked ? 1 : 0; ui_sfx("sfx-select"); xlog("rules: %s", ticked ? "ticked" : "unticked"); }
    } else if (act == 1) {
        if (ticked) { out_at = now; ui_sfx("sfx-select"); }
        else ui_sfx("sfx-menu-error");
    }
    if (!locked && act < 0) {                        // keyboard / pad focus moves (CONTINUE only once ticked)
        int f0 = focus;
        if (ticked) { if (up && focus == 1) focus = 0; else if (dn && focus == 0) focus = 1; }
        else focus = 0;
        if (focus != f0) ui_sfx("sfx-cycle");
    }
    // look
    float fin = (float)(now - t0) / 300.0f; if (fin > 1.0f) fin = 1.0f;
    ln_put("anim-group", &a_grp, fin);
    ln_put("ruDimG", &a_dim, fin);
    ln_put("anim-group.ruBox.ruCheck", &a_ck, locked ? 0.4f : 1.0f);
    ln_put("anim-group.ruBox.ruCheck.ruCheckFr", &a_fr, locked ? 0.35f : focus == 0 ? 1.0f : 0.45f);
    ln_put("anim-group.ruBox.ruFoot.ruBtn0", &a_b0, ticked ? 1.0f : 0.35f);
    ln_vis("anim-group.ruBox.ruCheck.ruTick", &v_tick, ticked);
    static const char *const RU_BTNS[1] = {"CONTINUE"};
    mb_draw(&g_ru_mb, "anim-group.ruBox", "ru", "RULES", RU_BTNS, 1, ticked && focus == 1 ? 0 : -1);
}
// the click gate (ui_click_gate_tick): the box's clickable controls under the cursor
static int ru_click_hit(void) {
    return ui_mouse_over("anim-group.ruBox.ruCheck", 1) || mb_hover(&g_ru_mb) == 0;
}
// once a frame (main tick, after ln_tick): push the box when the MP menu is on top, the title has gone and the launch notice is done
static void ru_tick(void) {
    ru_init();
    uint64_t top = top_page(), now = GetTickCount64();
    if (g_ru.st == 4) {      // done: a popped page can still be drawn 1-2 frames - kept at alpha 0
        if (g_ru_page && top == g_ru_page) { w_alpha(ui_w("anim-group"), 0.0f); w_alpha(ui_w("ruDimG"), 0.0f); }
        return;
    }
    static uint64_t PMAIN, last_top;
    if (!PMAIN) PMAIN = page_id("main-menu");
    int entered = top != last_top;
    last_top = top;
    if (top == g_ru_page) { ru_page(entered || g_ru.st != 3); return; }
    if (g_ru.st == 3) { g_ru.st = 4; xlog("rules: page gone (closed another way)"); return; }
    if (!notes_ready(top, PMAIN, now)) return;
    if (g_ru.st == 2) {
        if (now - g_ru.pushed_at <= 1500) return;
        if (g_ru.pushes >= 3) { g_ru.st = 4; xlog("rules: to1/rules-notice never came up - dropped"); return; }
    }
    push_page("to1/rules-notice");
    g_ru.st = 2; g_ru.pushes++; g_ru.pushed_at = now;
    xlog("rules: to1/rules-notice pushed (try %d)", g_ru.pushes);
}
