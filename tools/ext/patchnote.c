// Patch notes: the update's notes once per update, closed at any time, scrollable, with pictures: to1/patch-notes (tools/features/notice_widgets2.py from
// tools/features/patch_notes.py; look = the message box, mbox.c), after the UNFINISHED notice and the RULES box.
//   - every launch (PN_EVERY_LAUNCH; was once per update): CLOSE / back / a click writes t2r-patch-notes.txt ("seen <PN_VER>"); PN_VER = patch_notes.VERSION (tests check it).
//   - no lock, no timer (a held button from the box before does not close it: edges only, plus PN_LOCK_MS).
//   - scrolling: the wheel, up / down (keys, d-pad), Page Up / Page Down, either stick; held arrow keys scroll on. The column pnCont moves inside
//     pnView (clip group pnClip). The blocks' places are read from the engine once the page is up (ui_rect_ss at scroll 0); blocks that cross
//     the view's edge fade (also keeps the box clean if the clip did not apply). Scroll bar = pnTrack + pnThumb, hidden when it all fits.
//   - while due / up ln_busy() is true (the kick box, reconnect box and clan pages wait).
// t2r-test-autofind.txt: scrolls to the end and closes by itself.   Logs: 'patch notes: ...'.   Included from t2r-ext.c after rulesnote.c.
#define PN_VER 204                     // = tools/features/patch_notes.py VERSION
#define PN_LOCK_MS 400
#define PN_EVERY_LAUNCH 1             // 1 = the box every game launch, 0 = once per update (t2r-patch-notes.txt "seen <PN_VER>")
#define PN_VIEW_H 1188.0f              // = notice_widgets2.VIEW_H
#define PN_SB_X (MB_FW + 44.0f)        // = notice_widgets2.SB_X
#define PN_THUMB_H0 100.0f
#define PN_MAXB 128
#define PN_STEP 150.0f                 // one wheel notch / key press
#define PN_PANEL "anim-group.pnBox"
#define PN_CONT PN_PANEL ".pnView.pnCont"
static struct { int st, pushes; uint64_t pushed_at; } g_pn;     // st: 0 unknown, 1 due, 2 pushed, 3 up, 4 done
static uint64_t g_pn_page;
static mb_t g_pn_mb;
static void pn_init(void) {
    if (g_pn.st) return;
    if (!g_pn_page) g_pn_page = page_id("patch-notes");
    if (!g_pn_page) { g_pn.st = 4; xlog("patch notes: no to1/patch-notes page (older gui2-widgets.pak) - not shown"); return; }
    int v = 0;
    FILE *f = exe_side_open("t2r-patch-notes.txt", "r");
    if (f) { if (fscanf(f, "seen %d", &v) != 1) v = 0; fclose(f); }
    // Every game launch (once per launch: st 4 after CLOSE). PN_EVERY_LAUNCH 0 or t2r-patch-notes-once.txt = once per update.
    int once = !PN_EVERY_LAUNCH || GetFileAttributesA("t2r-patch-notes-once.txt") != INVALID_FILE_ATTRIBUTES;
    if (once && v >= PN_VER) { g_pn.st = 4; xlog("patch notes: not shown (t2r-patch-notes.txt: seen %d)", v); }
    else { g_pn.st = 1; xlog("patch notes: due this launch (update %d, seen %d%s)", PN_VER, v, once ? "" : ", shown every launch"); }
}
static int pn_busy(void) { pn_init(); return g_pn.st >= 1 && g_pn.st <= 3; }
static int notes_up(void) { ru_init(); pn_init(); return (g_ru.st >= 2 && g_ru.st <= 3) || (g_pn.st >= 2 && g_pn.st <= 3); }   // pushed / on screen (not only due)
static void pn_page(int entered) {
    static uint64_t t0, out_at; static int h_sel, h_back, h_u, h_d, h_pu, h_pd, gone, hov_last, nb, measured, tries, hint_pad;
    static float s, target, total, by0[PN_MAXB], by1[PN_MAXB], ba[PN_MAXB], a_grp, a_dim, last_s, held_ms;
    static double pdt;
    uint64_t now = GetTickCount64();
    char p[160];
    if (entered) {
        g_pn.st = 3; g_pn.pushes = 0;
        t0 = now; out_at = 0; gone = 0; hov_last = -1; nb = 0; measured = 0; tries = 0; hint_pad = -1;
        h_sel = h_back = h_u = h_d = h_pu = h_pd = 1;      // whatever is held when the page opens
        s = target = total = 0.0f; last_s = -1.0f; held_ms = 0.0f; pdt = 0.0;
        a_grp = a_dim = -1.0f;
        for (int i = 0; i < PN_MAXB; i++) ba[i] = -1.0f;
        mb_begin(&g_pn_mb, MB_TOP - MB_CY + PN_VIEW_H + 30.0f);
        w_pivot(ui_w(PN_CONT), 0.0f, 0.0f);
        xlog("patch notes: page up (update %d)", PN_VER);
    }
    static const char *const PN_BTNS[1] = {"CLOSE"};
    char title[48]; snprintf(title, sizeof title, "UPDATE %d", PN_VER);
    mb_draw(&g_pn_mb, PN_PANEL, "pn", title, PN_BTNS, 1, g_pad_mode || hov_last == 1 ? 0 : -1);
    if (gone) { w_alpha(ui_w("anim-group"), 0.0f); w_alpha(ui_w("pnDimG"), 0.0f); return; }
    if (out_at) {                                   // leaving: box + dim fade out in 0.25 s, then the page pops
        float f = 1.0f - (float)(now - out_at) / 250.0f;
        if (f < 0.0f) f = 0.0f;
        w_alpha(ui_w("anim-group"), f); w_alpha(ui_w("pnDimG"), f);
        if (now - out_at >= 250) {
            gone = 1; g_pn.st = 4; pop_page();
            FILE *fo = exe_side_open("t2r-patch-notes.txt", "w");
            if (fo) { fprintf(fo, "seen %d\n", PN_VER); fclose(fo); }
            xlog("patch notes: closed at %.0f of %.0f (t2r-patch-notes.txt %s)", s, total, fo ? "written" : "NOT written");
        }
        return;
    }
    // the blocks' places, read once the page is laid out (scroll 0): content units from the view's top
    if (!measured && now - t0 > 120 && tries < 40 && !(g_frame % 3)) {
        tries++;
        float vx0, vy0, vx1, vy1, x0, y0, x1, y1;
        if (ui_rect_ss(ui_w(PN_PANEL ".pnView"), &vx0, &vy0, &vx1, &vy1)) {
            int n = 0;
            for (; n < PN_MAXB; n++) {
                snprintf(p, sizeof p, PN_CONT ".pnBlk%d", n);
                uint64_t w = ui_w(p);
                if (!w || !ui_rect_ss(w, &x0, &y0, &x1, &y1)) break;
                float k = PN_VIEW_H / (vy1 - vy0);          // (screen-space rects of a smaller window: back to canvas units)
                by0[n] = (y0 - vy0) * k; by1[n] = (y1 - vy0) * k;
            }
            if (n > 0) { nb = n; total = by1[n - 1]; measured = 1; xlog("patch notes: %d blocks, content %.0f high, view %.0f", nb, total, PN_VIEW_H); }
        }
        if (!measured && tries == 40) { total = 6000.0f; xlog("patch notes: block places not readable - scrolling without fades, limit %.0f", total); }
    }
    float maxs = total > PN_VIEW_H ? total - PN_VIEW_H : 0.0f;
    // input
    int sel = menu_edge(0x6695c5b7921bb5ddULL /* menu-select */, &h_sel);
    int back = menu_edge(fnv64("menu-back"), &h_back);
    int up = menu_edge(0xb470a102b9a3f2d0ULL /* menu-up */, &h_u), dn = menu_edge(0x14d6eedde980c845ULL /* menu-down */, &h_d);
    int pu = ne_key_edge(VK_PRIOR, &h_pu), pd = ne_key_edge(VK_NEXT, &h_pd);
    float dt = pad_ui_dt(&pdt);
    int wn = wheel_notches();
    target -= (float)wn * PN_STEP;
    if (up) target -= PN_STEP;
    if (dn) target += PN_STEP;
    if (pu) target -= PN_VIEW_H * 0.85f;
    if (pd) target += PN_VIEW_H * 0.85f;
    if (game_focused()) {                                   // arrow keys held: scroll on after 0.3 s
        int ku = (GetAsyncKeyState(VK_UP) & 0x8000) != 0, kd = (GetAsyncKeyState(VK_DOWN) & 0x8000) != 0;
        if (ku != kd) { held_ms += dt * 1000.0f; if (held_ms > 300.0f) target += (kd ? 1.0f : -1.0f) * 1400.0f * dt; } else held_ms = 0.0f;
    }
    {   WORD pb = 0; BYTE l, r; SHORT lx, ly;                   // either stick (up = back towards the top)
        if (pad_ui(&pb, &l, &r, &lx, &ly)) {
            int v = abs(ly) > abs(g_pad_rs[1]) ? ly : g_pad_rs[1];
            if (abs(v) > 8000) { float f = ((float)abs(v) - 8000.0f) / 24767.0f; target += (v > 0 ? -1.0f : 1.0f) * f * f * 2200.0f * dt; }
        }
    }
    if (g_test_autofind && now - t0 > 1500) target += 2000.0f * dt;
    if (target < 0.0f) target = 0.0f;
    if (target > maxs) target = maxs;
    s += (target - s) * (dt * 14.0f > 1.0f ? 1.0f : dt * 14.0f);
    if (fabsf(target - s) < 0.5f) s = target;
    if (s != last_s) {
        last_s = s;
        w_pivot(ui_w(PN_CONT), 0.0f, -floorf(s + 0.5f));
        for (int i = 0; i < nb; i++) {                      // blocks across an edge fade by how much of them is out
            float y0 = by0[i] - s, y1 = by1[i] - s, h = y1 - y0 > 1.0f ? y1 - y0 : 1.0f;
            float vis = (fminf(y1, PN_VIEW_H) - fmaxf(y0, 0.0f)) / h;
            float a = vis >= 0.999f ? 1.0f : (vis - 0.15f) / 0.6f;
            a = a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a;
            if (a != ba[i]) { ba[i] = a; snprintf(p, sizeof p, PN_CONT ".pnBlk%d", i); w_alpha(ui_w(p), a); }
        }
        // scroll bar
        int bar = maxs > 1.0f;
        mb_vis(PN_PANEL ".pnTrack", bar); mb_vis(PN_PANEL ".pnThumb", bar);
        if (bar) {
            float th = PN_VIEW_H * PN_VIEW_H / total; if (th < 60.0f) th = 60.0f;
            uint64_t tw = ui_w(PN_PANEL ".pnThumb");
            w_scale(tw, 1.0f, th / PN_THUMB_H0);
            w_pivot(tw, PN_SB_X - 2.0f, MB_TOP + (PN_VIEW_H - th) * s / maxs);
        }
    }
    if (hint_pad != (int)g_pad_mode || mb_settle()) {
        hint_pad = g_pad_mode;
        mb_text(PN_PANEL ".pnFoot.pnHint", maxs > 1.0f ? (g_pad_mode ? "RIGHT STICK: SCROLL" : "MOUSE WHEEL: SCROLL") : "");
    }
    // close: select / back / a click on CLOSE (never in the first PN_LOCK_MS)
    int hov = mb_hover(&g_pn_mb) == 0;
    if (hov && hov != hov_last) ui_sfx("sfx-cycle");
    hov_last = hov;
    int act = now - t0 >= PN_LOCK_MS && ((g_click_edge && hov) || (sel && !ui_select_is_mouse()) || back);
    if (g_test_autofind && now - t0 > 1500 && s >= maxs - 1.0f && measured) { act = 1; xlog("test autofind: patch notes closed"); }
    if (act) { out_at = now; ui_sfx("sfx-select"); }
    float fin = (float)(now - t0) / 300.0f; if (fin > 1.0f) fin = 1.0f;
    ln_put("anim-group", &a_grp, fin);
    ln_put("pnDimG", &a_dim, fin);
}
static int pn_click_hit(void) { return mb_hover(&g_pn_mb) == 0; }
// once a frame (main tick, after ru_tick): push the page when the MP menu is on top, the title has gone, the launch notice and the rules are done
static void pn_tick(void) {
    pn_init();
    uint64_t top = top_page(), now = GetTickCount64();
    if (g_pn.st == 4) {
        if (g_pn_page && top == g_pn_page) { w_alpha(ui_w("anim-group"), 0.0f); w_alpha(ui_w("pnDimG"), 0.0f); }
        return;
    }
    static uint64_t PMAIN, last_top;
    if (!PMAIN) PMAIN = page_id("main-menu");
    int entered = top != last_top;
    last_top = top;
    if (top == g_pn_page) { pn_page(entered || g_pn.st != 3); return; }
    if (g_pn.st == 3) { g_pn.st = 4; xlog("patch notes: page gone (closed another way)"); return; }
    if (ru_busy() || !notes_ready(top, PMAIN, now)) return;
    if (g_pn.st == 2) {
        if (now - g_pn.pushed_at <= 1500) return;
        if (g_pn.pushes >= 3) { g_pn.st = 4; xlog("patch notes: to1/patch-notes never came up - dropped"); return; }
    }
    push_page("to1/patch-notes");
    g_pn.st = 2; g_pn.pushes++; g_pn.pushed_at = now;
    xlog("patch notes: to1/patch-notes pushed (try %d)", g_pn.pushes);
}
