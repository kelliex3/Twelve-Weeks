// Match replay HUD (replay_widgets.py: hud-root t2rReplay). Real gui2 widgets, driven from here every frame of a replay:
//   - title (map / mode), roster per team with the followed player marked, timeline with the played part, the dot, the down / execution
//     marks (hub command "marks"), the time under the cursor;
//   - the control row: every control is a button with hover (mouse), focus (pad / keyboard: one outline moved to it), press and a
//     tooltip (name + key): play / pause, back 5 s, forward 5 s, previous / next player, speed (1/4x .. 8x), view (free / third /
//     first person), leave the replay (a second press within 3 s);
//   - the timeline takes a click (seek there) or a drag (the dot follows, the seek goes out on release).
// Mouse: the replay is a spectator, so the pointer is free; the camera looks only while the right button is held (or with the right
// stick). Our wrappers of the exe's SetCursorPos / ClipCursor keep the engine from re-centring / clipping the pointer meanwhile. When the
// system cursor stays hidden (the engine hid it for the match), rCursor draws the pointer.
// M (or the middle mouse button) locks the cursor: the mouse then always turns the camera (the engine re-centres and clips the pointer
// as in a match), no pointer, no hover; the buttons keep the pad / keyboard focus. M again unlocks it: the pointer is free for the buttons.
// Pad: d-pad left / right moves the focus along the row, up / down between the row and the timeline (on the timeline left / right
// skip 5 s, held: repeats), A presses, B drops the focus. Keyboard: the old keys (replay.c) keep working; Enter presses the focus.
// Without the widgets (an older data build) replay.c's text line is drawn instead (rh_ready() = 0). Log "replay hud:".
// Key legend: a left column under the title, one row per control - the key's
// native glyph (pc/html/pc/*.svg, or the connected pad's own set while the pad is in use) + what it does (replay_widgets rLeg). On a data
// build without rLeg the glyphs borrow the last timeline mark images (rMk36..47) and the labels are winmm text (rh_leg_text_draw).
// HIDE HUD (H / pad Y, replay.c): the whole t2rReplay root hidden, the pointer given back to the camera (as the M lock) until shown again.

#define RH_SKIP 5
#define RH_NBTN 17
#define RH_MARKS 48
#define RH_ROOT "t2rReplay"
#define RH_BAR  "t2rReplay.rBar."

typedef struct { const char *name, *tip, *key; } rh_btn_t;
static const rh_btn_t RH_BTN[RH_NBTN] = {
    {"Play", "PAUSE", "K"}, {"Back", "BACK 5 S, HOLD TO REWIND", "J / HOLD LEFT"}, {"Fwd", "FORWARD 5 S, HOLD TO FAST FORWARD", "L / HOLD RIGHT"}, {"Prev", "PREVIOUS PLAYER", "SHIFT TAB"}, {"Next", "NEXT PLAYER", "TAB"},
    {"Spd0", "SPEED 1/4X", "["}, {"Spd1", "SPEED 1/2X", "["}, {"Spd2", "SPEED 1X", "[ ]"}, {"Spd3", "SPEED 2X", "]"}, {"Spd4", "SPEED 4X", "]"}, {"Spd5", "SPEED 8X", "]"},
    {"View0", "FREE CAMERA", "V"}, {"View1", "THIRD PERSON", "V"}, {"View2", "FIRST PERSON", "V"}, {"Exit", "LEAVE THE REPLAY", "ESC MENU"},
    {NULL, NULL, ""}, {NULL, NULL, ""}};
#define RH_NB 15                                       // buttons in use (the row order is the focus order)
static const double RH_SPEEDS[6] = {0.25, 0.5, 1.0, 2.0, 4.0, 8.0};

// key legend: replay_widgets LEG_* (same numbers)
#define RH_LEG_N 10
#define RH_LEG_X 228.0f
#define RH_LEG_Y0 380.0f
#define RH_LEG_PITCH 62.0f
#define RH_LEG_G 50.0f
#define RH_LEG_GAP 8.0f
#define RH_LEG_TX (RH_LEG_X + 2 * RH_LEG_G + RH_LEG_GAP + 24.0f)
#define RH_LEG_MK0 36                                  // no rLeg widgets: rMk36..47 carry the glyphs, the timeline marks keep rMk0..35
typedef struct { int vk[2]; const char *pad[2]; const char *label; } rh_leg_t;
static const rh_leg_t RH_LEG_KB[] = {
    {{'K', 0}, {0}, "PLAY / PAUSE"},
    {{'J', 'L'}, {0}, "BACK / FORWARD 5 S  (SHIFT: 30 S)"},
    {{0, 0}, {0}, "HOLD LEFT / RIGHT ARROW: REWIND / FAST FORWARD"},      // (the game has no glyph for the arrow keys)
    {{VK_OEM_4, VK_OEM_6}, {0}, "SLOWER / FASTER"},
    {{VK_TAB, 0}, {0}, "NEXT PLAYER  (SHIFT: PREVIOUS)"},
    {{'V', 0}, {0}, "CAMERA: FREE / THIRD / FIRST PERSON"},
    {{VK_RBUTTON, 0}, {0}, "HOLD: LOOK AROUND"},
    {{'M', 0}, {0}, "LOCK CURSOR: THE MOUSE ALWAYS LOOKS"},
    {{'H', 0}, {0}, "HIDE HUD"},
    {{VK_HOME, 0}, {0}, "BACK TO THE START"},
};
static const rh_leg_t RH_LEG_PAD[] = {
    {{0}, {"dpad-horizontal", NULL}, "MOVE ALONG THE BUTTONS"},
    {{0}, {"dpad-up", NULL}, "TIMELINE  (THEN LEFT / RIGHT: 5 S)"},
    {{0}, {"x", NULL}, "PRESS"},
    {{0}, {"circle", NULL}, "LET GO OF THE BUTTONS"},
    {{0}, {"l1", "r1"}, "HOLD: REWIND / FAST FORWARD"},
    {{0}, {"analog-right", NULL}, "LOOK AROUND"},
    {{0}, {"triangle", NULL}, "HIDE HUD"},
};

static struct {
    int ready, shown, miss_logged;
    uint64_t check_at;
    int hover, focus, focus_vis, tl_focus, tl_hover, drag;      // hover / focus button (-1 none), the pad focus shown, the timeline focused / hovered / dragged
    float drag_t, tl_hover_t;
    uint64_t press_flash_at; int press_flash;
    uint64_t exit_armed;                                // first EXIT press: a second one within 3 s leaves
    uint64_t mouse_at, pad_at;                          // last mouse move / pad use (which focus look to show)
    float mcx, mcy; int lb, rb, pa, pb_, pl, pr, pu, pd, ent;   // last pointer, held flags (edges)
    uint64_t rep_at;                                    // timeline skip repeat (d-pad held)
    int look, ptr;                                      // the camera looks now (right button / stick), the pointer is ours
    int lock; uint64_t lock_at;                         // cursor locked (M / middle button): the mouse always looks; when it last changed
    int hold_btn; uint64_t hold_at;                     // -5 / +5 pressed with the mouse (index, when): a click skips, held past RH_HOLD_MS scrubs
    POINT look_from;                                    // the pointer where the right button went down (put back on release)
    float rect[RH_NB][4]; uint64_t rect_fr;             // button rects (canvas units), this frame
    struct { float t; int kind, actor, victim; } mk[RH_MARKS]; int nmk, marks_have; uint64_t marks_ask;
} RH = {.hover = -1, .focus = 0, .tl_hover = 0, .hold_btn = -1};
#define RH_HOLD_MS 300

// ------------------------------------------------------------------ widget handles + write-on-change (a hud text set every frame flickers)
static uint64_t rh_lookup(const char *rel) {                    // as hudw (canvas.hudRoot + path), without filling hudw's small shared cache
    uint64_t pa[9] = {fnv64("canvas.hudRoot"), (uint64_t)rel, 0, 0, 0, 0, 0, 0, 0};
    uint64_t w = dc_call(fnv64("gui2-build-widget-path"), 9, pa);
    return w == ~0ULL ? 0 : w;
}
static uint64_t rh_w(const char *rel) {
    static struct { uint64_t h, w; } C[256];
    uint64_t h = fnv64_rt(rel);
    size_t i = (size_t)(h >> 3) & 255;
    for (int n = 0; n < 8; n++, i = (i + 1) & 255) {
        if (C[i].h == h) return C[i].w;
        if (!C[i].h) break;
    }
    uint64_t w = rh_lookup(rel);
    if (!w) return 0;
    i = (size_t)(h >> 3) & 255;
    for (int n = 0; n < 8; n++, i = (i + 1) & 255) if (!C[i].h || C[i].h == h) { C[i].h = h; C[i].w = w; break; }
    return w;
}
typedef struct { uint64_t w, v, at; } rh_wc_t;
static rh_wc_t g_rh_wc[4][512];
static int rh_due(int kind, uint64_t w, uint64_t v) {          // the widget's last write of this kind differs (or is 3 s old)
    rh_wc_t *C = g_rh_wc[kind];
    size_t i = (size_t)((w >> 4) * 0x9E3779B97F4A7C15ULL >> 40) & 511;
    uint64_t now = GetTickCount64();
    for (int n = 0; n < 16; n++, i = (i + 1) & 511) {
        if (C[i].w == w) { if (C[i].v == v && now - C[i].at < 3000) return 0; C[i].v = v; C[i].at = now; return 1; }
        if (!C[i].w) { C[i].w = w; C[i].v = v; C[i].at = now; return 1; }
    }
    return 1;
}
static void rh_reset_cache(void) { memset(g_rh_wc, 0, sizeof g_rh_wc); }
static void rh_vis(const char *rel, int on) {
    uint64_t w = rh_w(rel);
    if (!w || !rh_due(0, w, (uint64_t)(on != 0))) return;
    uint64_t a[2] = {w, (uint64_t)(on != 0)};
    dc_call(0xccf99aa7589d1af9ULL /* gui2-set-widget-visible */, 2, a);
}
static void rh_alpha(const char *rel, float al) {
    uint64_t w = rh_w(rel);
    union { float f; uint32_t u; } q = {al};
    if (!w || !rh_due(1, w, q.u)) return;
    uint64_t a[2] = {w, q.u};
    dc_call(0x48d6c1859a4eba13ULL /* gui2-set-widget-alpha */, 2, a);
}
static void rh_text(const char *rel, const char *t) {
    uint64_t w = rh_w(rel);
    if (!w) return;
    uint64_t h = fnv64_rt(t);
    if (!rh_due(2, w, h)) return;
    ((fn_settext_t)VMA(0x180064450))(w, t);
}
static void rh_image(const char *rel, const char *path) {
    uint64_t w = rh_w(rel);
    if (!w || !rh_due(3, w, fnv64_rt(path) ^ 1)) return;
    ((fn_settext_t)VMA(0x180068260))(w, path);
}
static void rh_tint(const char *rel, const char *palette) {
    uint64_t w = rh_w(rel);
    if (!w || !rh_due(2, w ^ 0x5bd1e995ULL, fnv64_rt(palette))) return;
    uint64_t a[2] = {w, fnv64_rt(palette)};
    dc_call(fnv64("gui2-set-widget-palette-tint"), 2, a);
}
static void rh_pos(const char *rel, float x, float y) {         // canvas x (3840 space; the bottom widgets are centre-anchored), y from the top
    uint64_t w = rh_w(rel);
    union { float f; uint32_t u; } qx = {x - 1920.0f}, qy = {y};
    if (!w || !rh_due(1, w ^ 0x9E3779B9ULL, ((uint64_t)qx.u << 32) | qy.u)) return;
    uint64_t g[1] = {w};
    uint64_t xf = dc_call(SID_GUI2_GET_WIDGET_TRANSFORM, 1, g);
    if (!xf || xf == ~0ULL || IsBadReadPtr((void *)(uintptr_t)xf, 0x28)) return;
    __attribute__((aligned(16))) float v[4] = {x - 1920.0f, y, 0.0f, 0.0f};
    uint64_t a[2] = {xf, (uint64_t)(uintptr_t)v};
    dc_call(SID_GUI2_RXFM_SET_PIVOT_AS, 2, a);
}
static void rh_scale(const char *rel, float sx, float sy) {
    uint64_t w = rh_w(rel);
    union { float f; uint32_t u; } qx = {sx}, qy = {sy};
    if (!w || !rh_due(3, w ^ 0x7F4A7C15ULL, ((uint64_t)qx.u << 32) | qy.u)) return;
    w_scale(w, sx, sy);
}
static const char *rh_p(const char *fmt, ...) {                 // a widget path in a small ring of buffers (several per call site)
    static char b[8][96]; static int k;
    char *o = b[k++ & 7];
    va_list ap; va_start(ap, fmt); vsnprintf(o, 96, fmt, ap); va_end(ap);
    return o;
}

// ------------------------------------------------------------------ the exe's cursor calls: the replay's pointer stays free (no re-centre, no clip)
static volatile int g_rh_ptr;                            // 1 = the pointer is ours this frame (a replay, focused, right button up)
static BOOL (WINAPI *g_rh_scp)(int, int);
static BOOL (WINAPI *g_rh_clip)(const RECT *);
static BOOL (WINAPI *g_rh_pscp)(int, int);
static volatile LONG g_rh_n[3];                         // re-centres / clips held back: SetCursorPos, SetPhysicalCursorPos, ClipCursor
static BOOL WINAPI rh_scp_w(int x, int y) { if (g_rh_ptr) { InterlockedIncrement(&g_rh_n[0]); return TRUE; } return g_rh_scp(x, y); }
static BOOL WINAPI rh_pscp_w(int x, int y) { if (g_rh_ptr) { InterlockedIncrement(&g_rh_n[1]); return TRUE; } return g_rh_pscp(x, y); }     // the exe also re-centres through SetPhysicalCursorPos
static BOOL WINAPI rh_clip_w(const RECT *r) { if (g_rh_ptr && r) InterlockedIncrement(&g_rh_n[2]); return g_rh_clip(g_rh_ptr ? NULL : r); }
static int rh_exe_iat(const char *dll, const char *fn, void *wrap, void **orig) {      // the exe's import of dll!fn -> wrap (by name; no address map row)
    uint8_t *b = (uint8_t *)GetModuleHandleW(NULL);
    IMAGE_NT_HEADERS64 *nt = (IMAGE_NT_HEADERS64 *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew);
    IMAGE_DATA_DIRECTORY dd = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dd.VirtualAddress) return 0;
    for (IMAGE_IMPORT_DESCRIPTOR *d = (IMAGE_IMPORT_DESCRIPTOR *)(b + dd.VirtualAddress); d->Name; d++) {
        if (_stricmp((const char *)(b + d->Name), dll)) continue;
        IMAGE_THUNK_DATA64 *on = (IMAGE_THUNK_DATA64 *)(b + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk));
        IMAGE_THUNK_DATA64 *ft = (IMAGE_THUNK_DATA64 *)(b + d->FirstThunk);
        for (; on->u1.AddressOfData; on++, ft++) {
            if (IMAGE_SNAP_BY_ORDINAL64(on->u1.Ordinal)) continue;
            IMAGE_IMPORT_BY_NAME *nm = (IMAGE_IMPORT_BY_NAME *)(b + on->u1.AddressOfData);
            if (strcmp((const char *)nm->Name, fn)) continue;
            DWORD old;
            if (!VirtualProtect(&ft->u1.Function, 8, PAGE_READWRITE, &old)) return 0;
            *orig = (void *)(uintptr_t)ft->u1.Function;
            InterlockedExchangePointer((void **)&ft->u1.Function, wrap);
            VirtualProtect(&ft->u1.Function, 8, old, &old);
            return 1;
        }
    }
    return 0;
}
static void rh_cursor_install(void) {
    static int done;
    if (done) return;
    done = 1;
    int a = rh_exe_iat("user32.dll", "SetCursorPos", (void *)rh_scp_w, (void **)&g_rh_scp);
    int b = rh_exe_iat("user32.dll", "ClipCursor", (void *)rh_clip_w, (void **)&g_rh_clip);
    int c = rh_exe_iat("user32.dll", "SetPhysicalCursorPos", (void *)rh_pscp_w, (void **)&g_rh_pscp);
    if (!a) g_rh_scp = SetCursorPos;
    if (!b) g_rh_clip = ClipCursor;
    if (!c) g_rh_pscp = SetPhysicalCursorPos;
    xlog("replay hud: exe SetCursorPos %s, SetPhysicalCursorPos %s, ClipCursor %s (the replay pointer stays free unless the right button is held)",
         a ? "wrapped" : "NOT wrapped", c ? "wrapped" : "NOT wrapped", b ? "wrapped" : "NOT wrapped");
}
// feature_freecam asks: no look from the mouse this frame (the pointer is on the HUD); the right stick still looks
static int rh_look_blocked(void) { return rpl_live() && RH.ready && !RH.look; }

// ------------------------------------------------------------------ hub marks ("T2RM t:kind:actor:victim,...")
static void rh_marks(const char *b) {
    if (strncmp(b, "T2RM", 4)) return;
    const char *p = b + 4;
    RH.nmk = 0;
    while (*p == ' ') p++;
    while (*p && RH.nmk < RH_MARKS) {
        float t = (float)atof(p); int k = 0, a = 255, v = 255;
        const char *c = strchr(p, ':'); if (!c) break; k = atoi(c + 1);
        c = strchr(c + 1, ':'); if (!c) break; a = atoi(c + 1);
        c = strchr(c + 1, ':'); if (!c) break; v = atoi(c + 1);
        RH.mk[RH.nmk].t = t; RH.mk[RH.nmk].kind = k; RH.mk[RH.nmk].actor = a; RH.mk[RH.nmk].victim = v; RH.nmk++;
        p = strchr(c, ','); if (!p) break; p++;
    }
    RH.marks_have = 1;
    xlog("replay hud: %d timeline marks", RH.nmk);
}

// ------------------------------------------------------------------ state helpers
static double rh_now_t(void) {                            // the replay time now (between two status lines it runs on at the speed)
    double t = g_rpl_st.t;
    double dt = (double)(GetTickCount64() - g_rpl_st.at) / 1000.0;
    if (g_rpl_scrub != 0) t += dt * (g_rpl_st.fm && g_rpl_st.scrub != 0 ? g_rpl_st.scrub : g_rpl_scrub);   // held scrub (frame mode rate)
    else if (g_rpl_st.fm) t += dt * g_rpl_st.scrub;
    else if (!g_rpl_st.paused) t += dt * (g_rpl_st.speed > 0 ? g_rpl_st.speed : 1.0);
    return t < 0 ? 0 : t > g_rpl_st.dur ? g_rpl_st.dur : t;
}
static int rh_speed_idx(void) {
    int best = 2; double bd = 1e9;
    for (int k = 0; k < 6; k++) { double d = fabs(RH_SPEEDS[k] - g_rpl_st.speed); if (d < bd) { bd = d; best = k; } }
    return best;
}
static int rh_team_of(int slot) {
    for (int i = 0; i < g_rpl_st.n; i++) if (g_rpl_st.slots[i] == slot) return g_rpl_st.teams[i];
    return -1;
}
static void rh_mmss(double t, char *o, size_t n) { int s = (int)(t < 0 ? 0 : t); snprintf(o, n, "%02d:%02d", s / 60, s % 60); }
static int rh_rect(const char *rel, float *r) {
    uint64_t w = rh_w(rel);
    return w && ui_rect_ss(w, &r[0], &r[1], &r[2], &r[3]);
}
static void rh_rects(void) {
    if (RH.rect_fr == g_frame) return;
    RH.rect_fr = g_frame;
    for (int i = 0; i < RH_NB; i++) if (!rh_rect(rh_p(RH_BAR "b%s.%sBg", RH_BTN[i].name, RH_BTN[i].name), RH.rect[i])) RH.rect[i][2] = -1.0f;
}

// ------------------------------------------------------------------ actions
static void rh_press(int i) {
    const char *n = RH_BTN[i].name;
    char cmd[48];
    RH.press_flash = i; RH.press_flash_at = GetTickCount64();
    if (strcmp(n, "Exit")) RH.exit_armed = 0;
    if (!strcmp(n, "Play")) rpl_send("toggle");
    else if (!strcmp(n, "Back")) { snprintf(cmd, sizeof cmd, "skip %d", -RH_SKIP); rpl_send(cmd); }
    else if (!strcmp(n, "Fwd")) { snprintf(cmd, sizeof cmd, "skip %d", RH_SKIP); rpl_send(cmd); }
    else if (!strcmp(n, "Prev")) rpl_follow_next(-1);
    else if (!strcmp(n, "Next")) rpl_follow_next(1);
    else if (!strncmp(n, "Spd", 3)) { snprintf(cmd, sizeof cmd, "speed %g", RH_SPEEDS[n[3] - '0']); rpl_send(cmd); }
    else if (!strncmp(n, "View", 4)) {
        g_rpl_view = n[4] - '0';
        if (g_rpl_view && g_rpl_target < 0) rpl_follow_next(1);
        xlog("replay: view %s (button)", (const char *[]){"free", "third person", "first person"}[g_rpl_view]);
    } else if (!strcmp(n, "Exit")) {
        uint64_t now = GetTickCount64();
        if (!RH.exit_armed || now - RH.exit_armed > 3000) { RH.exit_armed = now; xlog("replay hud: EXIT armed (press again within 3 s)"); }
        else {
            RH.exit_armed = 0;
            uint8_t *lc = lobby_obj();
            xlog("replay hud: EXIT - leaving the replay");
            if (lc && g_me_orig) lq_leave_now(lc);
        }
    }
    ui_sfx("sfx-select");
}
static void rh_seek(double t) {
    char cmd[48];
    if (t < 0) t = 0;
    if (t > g_rpl_st.dur) t = g_rpl_st.dur;
    snprintf(cmd, sizeof cmd, "seek %.2f", t);
    rpl_send(cmd);
}

// ------------------------------------------------------------------ input (every frame of a live replay)
static void rh_input(void) {
    uint64_t now = GetTickCount64();
    int foc = game_focused();
    if (fc_edge('M') | fc_edge(VK_MBUTTON)) {              // cursor lock toggle
        RH.lock = !RH.lock; RH.lock_at = now; RH.drag = 0;
        if (!RH.lock) { RECT wr; HWND hw = GetForegroundWindow(); if (hw && GetWindowRect(hw, &wr)) { g_rh_ptr = 1; SetCursorPos((wr.left + wr.right) / 2, (wr.top + wr.bottom) * 3 / 4); } }
        ui_sfx("sfx-cycle");
        xlog("replay hud: cursor %s (M)", RH.lock ? "LOCKED - the mouse turns the camera" : "UNLOCKED - the pointer is free for the buttons");
    }
    int rb = foc && !RH.lock && (GetAsyncKeyState(VK_RBUTTON) & 0x8000);
    WORD pbtn = 0; BYTE lt = 0, rt = 0; SHORT lx = 0, ly = 0;
    pad_state(&pbtn, &lt, &rt, &lx, &ly);
    int stick = abs(g_pad_rs[0]) > 8000 || abs(g_pad_rs[1]) > 8000;
    // the camera looks while the right button is held; the pointer comes back where it was
    if (rb && !RH.rb) { GetCursorPos(&RH.look_from); }
    if (!rb && RH.rb) { g_rh_ptr = 1; SetCursorPos(RH.look_from.x, RH.look_from.y); }
    RH.rb = rb;
    RH.look = RH.lock || rb || stick;
    g_rh_ptr = foc && !rb && !RH.lock;
    {   static uint64_t at; static LONG last[3];
        if (now - at > 10000 && (g_rh_n[0] != last[0] || g_rh_n[1] != last[1] || g_rh_n[2] != last[2])) {
            at = now; last[0] = g_rh_n[0]; last[1] = g_rh_n[1]; last[2] = g_rh_n[2];
            xlog("replay hud: pointer kept free - held back %ld SetCursorPos, %ld SetPhysicalCursorPos, %ld ClipCursor (focused %d)", last[0], last[1], last[2], foc);
            {   // diagnostics: where the OS pointer really is, whether the system shows it, and what we draw
                POINT pp = {-1, -1}; CURSORINFO ci2 = {sizeof ci2}; RECT cr = {0, 0, 0, 0};
                GetCursorPos(&pp); GetCursorInfo(&ci2); GetClipCursor(&cr);
                xlog("replay hud: pointer state - OS cursor %ld,%ld, system flags %lx hCursor %p, clip %ld,%ld-%ld,%ld, canvas %.0f,%.0f, g_rh_ptr %d, rb %d, lock %d",
                     (long)pp.x, (long)pp.y, (unsigned long)ci2.flags, (void *)ci2.hCursor, (long)cr.left, (long)cr.top, (long)cr.right, (long)cr.bottom,
                     (double)RH.mcx, (double)RH.mcy, (int)g_rh_ptr, RH.rb, RH.lock);
            }
        }
    }
    if (g_rh_ptr && g_rh_clip) g_rh_clip(NULL);
    float cx = -1, cy = -1;
    int have = !rb && !RH.lock && ui_cursor_canvas(&cx, &cy);
    if (have && (fabsf(cx - RH.mcx) > 2.0f || fabsf(cy - RH.mcy) > 2.0f)) { RH.mouse_at = now; RH.focus_vis = 0; RH.tl_focus = 0; }
    RH.mcx = cx; RH.mcy = cy;
    // hover: a button or the timeline under the pointer
    rh_rects();
    RH.hover = -1; RH.tl_hover = 0;
    float tr[4];
    int tl_ok = rh_rect(RH_BAR "rBarEmpty", tr) && tr[2] > tr[0];
    if (have) {
        for (int i = 0; i < RH_NB; i++) {
            float *r = RH.rect[i];
            if (r[2] > r[0] && cx >= r[0] && cx <= r[2] && cy >= r[1] && cy <= r[3]) { RH.hover = i; break; }
        }
        if (tl_ok && cx >= tr[0] - 12 && cx <= tr[2] + 12 && cy >= tr[1] - 34 && cy <= tr[3] + 30) {
            RH.tl_hover = 1;
            float f = (cx - tr[0]) / (tr[2] - tr[0]);
            RH.tl_hover_t = (float)((f < 0 ? 0 : f > 1 ? 1 : f) * g_rpl_st.dur);
        }
    }
    // mouse buttons
    int lb = foc && (GetAsyncKeyState(VK_LBUTTON) & 0x8000);
    if (lb && !RH.lb) {
        int hb = RH.hover >= 0 && (!strcmp(RH_BTN[RH.hover].name, "Back") || !strcmp(RH_BTN[RH.hover].name, "Fwd"));
        if (hb && g_rpl_st.can_scrub) { RH.hold_btn = RH.hover; RH.hold_at = now; RH.press_flash = RH.hover; RH.press_flash_at = now; }
        else if (RH.hover >= 0) rh_press(RH.hover);
        else if (RH.tl_hover && g_rpl_st.dur > 0) { RH.drag = 1; RH.drag_t = RH.tl_hover_t; }
    }
    // -5 / +5 under the mouse: a click skips 5 s, held past RH_HOLD_MS it scrubs (replay.c rpl_scrub_tick) until let go
    g_rh_hold_dir = 0;
    if (RH.hold_btn >= 0) {
        int back = !strcmp(RH_BTN[RH.hold_btn].name, "Back");
        if (!lb) {
            if (now - RH.hold_at < RH_HOLD_MS) rh_press(RH.hold_btn);
            RH.hold_btn = -1;
        } else if (now - RH.hold_at >= RH_HOLD_MS) {
            g_rh_hold_dir = back ? -1 : 1;
            RH.press_flash = RH.hold_btn; RH.press_flash_at = now;
        }
    }
    if (RH.drag) {
        if (have && tl_ok) { float f = (cx - tr[0]) / (tr[2] - tr[0]); RH.drag_t = (float)((f < 0 ? 0 : f > 1 ? 1 : f) * g_rpl_st.dur); }
        if (!lb) { RH.drag = 0; rh_seek(RH.drag_t); }
    }
    RH.lb = lb;
    // pad: d-pad focus, A press, B drop; the right stick / sticks stay the camera's
    int pl = (pbtn & 0x0004) != 0, pr = (pbtn & 0x0008) != 0, pu = (pbtn & 0x0001) != 0, pd = (pbtn & 0x0002) != 0, pa = (pbtn & 0x1000) != 0, pb = (pbtn & 0x2000) != 0;
    int ent = foc && (GetAsyncKeyState(VK_RETURN) & 0x8000);
    int el = pl && !RH.pl, er = pr && !RH.pr, eu = pu && !RH.pu, ed = pd && !RH.pd, ea = (pa && !RH.pa) || (ent && !RH.ent), eb = pb && !RH.pb_;
    if (el || er || eu || ed || ea || eb) { RH.pad_at = now; if (!eb) RH.focus_vis = 1; }
    if (RH.tl_focus) {
        int rep = (pl || pr) && RH.rep_at && now >= RH.rep_at;
        if (el || er || rep) {
            char cmd[32]; snprintf(cmd, sizeof cmd, "skip %d", (pr ? 1 : -1) * RH_SKIP); rpl_send(cmd);
            RH.rep_at = now + (rep ? 180 : 450);
        }
        if (!pl && !pr) RH.rep_at = 0;
        if (ed || eb) RH.tl_focus = 0;
        if (eb) RH.focus_vis = 0;
    } else if (RH.focus_vis) {
        if (el) { RH.focus = (RH.focus + RH_NB - 1) % RH_NB; ui_sfx("sfx-cycle"); }
        if (er) { RH.focus = (RH.focus + 1) % RH_NB; ui_sfx("sfx-cycle"); }
        if (eu) { RH.tl_focus = 1; ui_sfx("sfx-cycle"); }
        if (ea && !el && !er && !eu) rh_press(RH.focus);
        if (eb) RH.focus_vis = 0;
    }
    if (RH.hover >= 0 && !RH.focus_vis) RH.focus = RH.hover;     // the pad starts where the mouse was
    RH.pl = pl; RH.pr = pr; RH.pu = pu; RH.pd = pd; RH.pa = pa; RH.pb_ = pb; RH.ent = ent;
}

// ------------------------------------------------------------------ key legend
static int rh_leg_widgets(void) {                              // hud-root has the rLeg rows (a data build with replay_widgets LEG_*)
    static int have = -1; static uint64_t at;
    uint64_t now = GetTickCount64();
    if (have < 0 || now >= at) { at = now + 3000; have = rh_w(RH_ROOT ".rLeg.rLegT0") != 0; }
    return have;
}
static int rh_kb_glyph(int vk, char *b, size_t n) {           // the game's own key cap image (keybind.c kb_glyph's names), 0 = none
    const char *nm = NULL; char one[2] = {0, 0};
    switch (vk) {
    case VK_TAB: nm = "tab"; break;
    case VK_OEM_4: nm = "open-bracket"; break;
    case VK_OEM_6: nm = "close-bracket"; break;
    case VK_HOME: nm = "home"; break;
    case VK_RBUTTON: nm = "mouse-2-click"; break;
    case VK_ESCAPE: nm = "esc"; break;
    }
    if (!nm && vk >= 'A' && vk <= 'Z') { one[0] = (char)(vk - 'A' + 'a'); nm = one; }
    if (!nm) return 0;
    snprintf(b, n, "pc/html/pc/%s.svg", nm);
    return 1;
}
static struct { int n; float y[RH_LEG_N]; const char *t[RH_LEG_N]; } g_rh_legfb;   // fallback labels for rh_leg_text_draw
static void rh_legend(void) {
    const rh_leg_t *R = g_pad_mode ? RH_LEG_PAD : RH_LEG_KB;
    int nr = g_pad_mode ? (int)(sizeof RH_LEG_PAD / sizeof *RH_LEG_PAD) : (int)(sizeof RH_LEG_KB / sizeof *RH_LEG_KB);
    int wid = rh_leg_widgets(), mk = RH_LEG_MK0;
    g_rh_legfb.n = 0;
    for (int k = 0; k < RH_LEG_N; k++) {
        float y = RH_LEG_Y0 + (float)k * RH_LEG_PITCH;
        char g[2][64]; int have[2] = {0, 0};
        if (k < nr) for (int j = 0; j < 2; j++) {
            if (g_pad_mode) { if (R[k].pad[j]) { pad_glyph(g[j], sizeof g[j], R[k].pad[j]); have[j] = 1; } }
            else if (R[k].vk[j]) have[j] = rh_kb_glyph(R[k].vk[j], g[j], sizeof g[j]);
        }
        if (wid) {
            for (int j = 0; j < 2; j++) {
                const char *p = rh_p(RH_ROOT ".rLeg.rLegG%d%c", k, 'a' + j);
                rh_vis(p, have[j]);
                if (have[j]) rh_image(p, g[j]);
            }
            const char *t = rh_p(RH_ROOT ".rLeg.rLegT%d", k);
            rh_vis(t, k < nr);
            if (k < nr) rh_text(t, R[k].label);
            continue;
        }
        if (k >= nr) continue;
        for (int j = 0; j < 2; j++) {
            if (!have[j] || mk >= RH_MARKS) continue;
            const char *p = rh_p(RH_BAR "rMk%d", mk++);
            rh_vis(p, 1);
            rh_image(p, g[j]);
            rh_tint(p, "t2-white");
            rh_pos(p, RH_LEG_X + (float)j * (RH_LEG_G + RH_LEG_GAP), y + 1.0f);
        }
        g_rh_legfb.y[g_rh_legfb.n] = y + RH_LEG_G * 0.5f; g_rh_legfb.t[g_rh_legfb.n] = R[k].label; g_rh_legfb.n++;
    }
    if (!wid) for (; mk < RH_MARKS; mk++) rh_vis(rh_p(RH_BAR "rMk%d", mk), 0);
}
// the fallback labels: winmm text (1280 x 720 HUD space) from replay_draw. A replay holds winmm's text layer off (mp_ui_full_tick:
// g_text_hide, radar alpha 0), so the mask is lifted for these draws only.
static void rh_leg_text_draw(void) {
    typedef void (*fn_txt)(...);
    typedef uint64_t (*fn_meas)(const char *, float);
    if (!RH.ready || !RH.shown || g_rpl_hud_off || rh_leg_widgets() || !g_rh_legfb.n || !rpl_live()) return;
    uint8_t th = g_text_hide, ra = g_radar_alpha, da = g_dui_text_alpha;
    g_text_hide = 0; g_radar_alpha = 255; g_dui_text_alpha = 255;
    const float S = 0.62f;
    for (int i = 0; i < g_rh_legfb.n; i++) {
        uint64_t wh = ((fn_meas)VMA(0x1800051B0))(g_rh_legfb.t[i], S);
        float h; uint32_t hb = (uint32_t)(wh >> 32); memcpy(&h, &hb, 4);
        if (!(h > 2.0f && h < 60.0f)) h = 22.0f * S;
        ((fn_txt)VMA(0x1800039D0))(fbits(RH_LEG_TX / 3.0f), fbits(g_rh_legfb.y[i] / 3.0f - h * 0.5f), fbits(S), (uint64_t)0xFFE6E6E6u, "%s", g_rh_legfb.t[i]);
    }
    g_text_hide = th; g_radar_alpha = ra; g_dui_text_alpha = da;
}

// ------------------------------------------------------------------ drawing (widget writes on change)
static void rh_draw(void) {
    uint64_t now = GetTickCount64();
    char a[32], d[40];
    // title + roster
    const char *mapn = g_rpl_st.map > 0 ? mf_map_name(g_rpl_st.map) : NULL;
    char title[96];
    snprintf(title, sizeof title, "%s%s%s", mapn && *mapn ? mapn : "MATCH", g_rpl_st.mode[0] && strcmp(g_rpl_st.mode, "-") ? "  /  " : "", g_rpl_st.mode[0] && strcmp(g_rpl_st.mode, "-") ? g_rpl_st.mode : "");
    for (char *c = title; *c; c++) if (*c == '_' || *c == '-') *c = ' ';
    rh_text(RH_ROOT ".rTop.rMap", title);
    rh_text(RH_ROOT ".rRoster.rTeam0", "WLF");
    rh_text(RH_ROOT ".rRoster.rTeam1", "SERAPHITES");
    int row_of[8], nrow[2] = {0, 0}, mark_row = -1;
    for (int i = 0; i < 8; i++) row_of[i] = -1;
    for (int i = 0; i < g_rpl_st.n; i++) {
        int blk = g_rpl_st.teams[i] == 1 ? 0 : 1;          // team 1 = WLF (the top block), team 0 = SERAPHITES (as winmm's match record)
        if (nrow[blk] >= 4) continue;
        int r = blk * 4 + nrow[blk]++;
        row_of[r] = i;
    }
    for (int r = 0; r < 8; r++) {
        const char *p = rh_p(RH_ROOT ".rRoster.rRow%d", r);
        if (row_of[r] < 0) { rh_vis(p, 0); continue; }
        int i = row_of[r];
        rh_vis(p, 1);
        rh_text(p, g_rpl_st.names[i]);
        int me = g_rpl_view && g_rpl_st.slots[i] == g_rpl_target;
        rh_tint(p, me ? "t2-white" : "t2-bright-grey");
        if (me) mark_row = r;
    }
    rh_vis(RH_ROOT ".rRoster.rMark", mark_row >= 0);
    if (mark_row >= 0) {        // replay_widgets: R_TOP 150, header 70, rows R_PITCH 58, block gap 40 (right edge 3612: top-right anchored, x kept)
        float y = 150.0f + 70.0f + (float)(mark_row / 4) * (70.0f + 4 * 58.0f + 40.0f) + (float)(mark_row % 4) * 58.0f + 12.0f;
        uint64_t w = rh_w(RH_ROOT ".rRoster.rMark");
        union { float f; uint32_t u; } qy = {y};
        if (w && rh_due(1, w ^ 0x31, qy.u)) {
            uint64_t g[1] = {w};
            uint64_t xf = dc_call(SID_GUI2_GET_WIDGET_TRANSFORM, 1, g);
            if (xf && xf != ~0ULL && !IsBadReadPtr((void *)(uintptr_t)xf, 0x28)) {
                __attribute__((aligned(16))) float v[4] = {((float *)(uintptr_t)(xf + 0x20))[0], y, 0.0f, 0.0f};
                uint64_t ar[2] = {xf, (uint64_t)(uintptr_t)v};
                dc_call(SID_GUI2_RXFM_SET_PIVOT_AS, 2, ar);
            }
        }
    }
    // timeline: x 140 .. 3700 at y 1912 (replay_widgets TL_*)
    const float X0 = 140.0f, W = 3560.0f, Y = 1912.0f;
    double t = RH.drag ? RH.drag_t : rh_now_t(), dur = g_rpl_st.dur > 0 ? g_rpl_st.dur : 1;
    float f = (float)(t / dur); if (f < 0) f = 0; if (f > 1) f = 1;
    rh_scale(RH_BAR "rBarFull", f > 0.0005f ? f : 0.0005f, 1.0f);
    rh_pos(RH_BAR "rDot", X0 + W * f - 9.0f, Y - 9.0f);
    rh_scale(RH_BAR "rDot", RH.drag || RH.tl_hover || RH.tl_focus ? 1.5f : 1.0f, RH.drag || RH.tl_hover || RH.tl_focus ? 1.5f : 1.0f);
    int tip_tl = RH.drag || RH.tl_hover;
    rh_vis(RH_BAR "rTlGhost", RH.tl_hover && !RH.drag);
    rh_vis(RH_BAR "rTlTip", tip_tl);
    if (tip_tl) {
        float tt = RH.drag ? RH.drag_t : RH.tl_hover_t, gx = X0 + W * (float)(tt / dur);
        rh_pos(RH_BAR "rTlGhost", gx - 9.0f, Y - 9.0f);
        rh_pos(RH_BAR "rTlTip.rTlTipBg", gx - 70.0f, Y - 150.0f);
        rh_pos(RH_BAR "rTlTip.rTlTipTx", gx - 70.0f, Y - 150.0f);
        rh_mmss(tt, a, sizeof a); rh_text(RH_BAR "rTlTip.rTlTipTx", a);
    }
    // marks: free camera every mark; following: the followed player's own downs / kills (and their own deaths)
    {
        float px[RH_MARKS]; int pl_[RH_MARKS], n = 0;
        if (!RH.marks_have && now >= RH.marks_ask) { RH.marks_ask = now + 2000; rpl_send("marks"); }
        int mk_lim = rh_leg_widgets() ? RH_MARKS : RH_LEG_MK0;
        for (int k = 0; k < RH.nmk && n < mk_lim; k++) {
            int ac = RH.mk[k].actor, vi = RH.mk[k].victim;
            if (g_rpl_view && g_rpl_target >= 0 && ac != g_rpl_target && vi != g_rpl_target) continue;
            float x = X0 + W * (float)(RH.mk[k].t / dur) - 24.0f;
            int lane = 0;
            for (int again = 1; again && lane < 3;) { again = 0; for (int j = 0; j < n; j++) if (pl_[j] == lane && fabsf(px[j] - x) < 52.0f) { lane++; again = 1; break; } }
            px[n] = x; pl_[n] = lane;
            const char *p = rh_p(RH_BAR "rMk%d", n);
            rh_vis(p, 1);
            rh_image(p, RH.mk[k].kind == 1 ? "streaming/t2r/icons/fist.png" : "streaming/t2r/icons/killfeed-skull.png");
            int tm = ac < 8 ? rh_team_of(ac) : -1;
            rh_tint(p, tm == 1 ? "t2-blue" : tm == 0 ? "t2-red" : "t2-bright-grey");
            rh_pos(p, x, Y - 64.0f - (float)lane * 54.0f);
            n++;
        }
        for (int k = n; k < mk_lim; k++) rh_vis(rh_p(RH_BAR "rMk%d", k), 0);
    }
    // time + follow line
    rh_mmss(t, a, sizeof a); rh_text(RH_BAR "rTime", a);
    rh_mmss(g_rpl_st.dur, d + 2, sizeof d - 2); d[0] = '/'; d[1] = ' '; rh_text(RH_BAR "rTimeTot", d);
    if (g_rpl_view && g_rpl_target >= 0) rh_text(RH_BAR "rFollow", rpl_name(g_rpl_target));
    else rh_text(RH_BAR "rFollow", "FREE CAMERA");
    rh_image(RH_BAR "bPlay.PlayIc", g_rpl_st.paused ? "streaming/t2r/icons/rpl-play.png" : "hud/video-player/pause.svg");
    // buttons: plate layer alpha = hover / selected / pressed; the picked speed / view underlined and white
    int spd = rh_speed_idx();
    int foc_i = RH.focus_vis ? (RH.tl_focus ? -1 : RH.focus) : -1;
    for (int i = 0; i < RH_NB; i++) {
        const char *n = RH_BTN[i].name;
        int seg = !strncmp(n, "Spd", 3) || !strncmp(n, "View", 4);
        int sel = (!strncmp(n, "Spd", 3) && n[3] - '0' == spd) || (!strncmp(n, "View", 4) && n[4] - '0' == g_rpl_view);
        int hv = i == RH.hover || i == foc_i;
        float al = sel ? 0.18f : 0.0f;
        if (hv) al += 0.12f;
        if (RH.press_flash == i && now - RH.press_flash_at < 140) al += 0.22f;
        if (!strcmp(n, "Exit") && RH.exit_armed && now - RH.exit_armed < 3000) al += 0.10f;
        rh_alpha(rh_p(RH_BAR "b%s.%sHi", n, n), al);
        if (seg) {
            rh_vis(rh_p(RH_BAR "b%s.%sSel", n, n), sel);
            rh_tint(rh_p(RH_BAR "b%s.%sTx", n, n), sel || hv ? "t2-white" : "t2-normal");
        }
    }
    // focus outline (pad / keyboard) around the focused button or the timeline
    float fr[4]; int fo = 0;
    if (RH.focus_vis && RH.tl_focus && rh_rect(RH_BAR "rBarEmpty", fr)) { fr[1] -= 30; fr[3] += 30; fr[0] -= 16; fr[2] += 16; fo = 1; }
    else if (foc_i >= 0 && RH.rect[foc_i][2] > RH.rect[foc_i][0]) { memcpy(fr, RH.rect[foc_i], sizeof fr); fo = 1; }
    rh_vis(RH_BAR "rFocus", fo);
    if (fo) {
        float bw = fr[2] - fr[0], bh = fr[3] - fr[1];
        rh_pos(RH_BAR "rFocus.rFocusT", fr[0], fr[1]);            rh_scale(RH_BAR "rFocus.rFocusT", bw / 100.0f, 1.0f);
        rh_pos(RH_BAR "rFocus.rFocusB", fr[0], fr[3] - 4.0f);     rh_scale(RH_BAR "rFocus.rFocusB", bw / 100.0f, 1.0f);
        rh_pos(RH_BAR "rFocus.rFocusL", fr[0], fr[1]);            rh_scale(RH_BAR "rFocus.rFocusL", 1.0f, bh / 100.0f);
        rh_pos(RH_BAR "rFocus.rFocusR", fr[2] - 4.0f, fr[1]);     rh_scale(RH_BAR "rFocus.rFocusR", 1.0f, bh / 100.0f);
    }
    // tooltip under the hovered / focused button: its name and its key; for 2.5 s after M, the cursor state over the row's middle
    int ti = RH.hover >= 0 ? RH.hover : foc_i;
    if (g_rpl_scrub != 0) {                               // held scrub: which way and how fast, over the row's middle
        char sc[48];
        snprintf(sc, sizeof sc, "%s  %gX", g_rpl_scrub < 0 ? "REWIND" : "FAST FORWARD", fabs(g_rpl_scrub));
        rh_vis(RH_BAR "rTip", 1);
        rh_pos(RH_BAR "rTip.rTipBg", 1920.0f - 220.0f, 2018.0f + 48.0f + 10.0f);
        rh_pos(RH_BAR "rTip.rTipTx", 1920.0f - 220.0f, 2018.0f + 48.0f + 6.0f);
        rh_text(RH_BAR "rTip.rTipTx", sc);
        ti = -1;
    } else if (RH.lock_at && now - RH.lock_at < 2500) {
        rh_vis(RH_BAR "rTip", 1);
        rh_pos(RH_BAR "rTip.rTipBg", 1920.0f - 220.0f, 2018.0f + 48.0f + 10.0f);
        rh_pos(RH_BAR "rTip.rTipTx", 1920.0f - 220.0f, 2018.0f + 48.0f + 6.0f);
        rh_text(RH_BAR "rTip.rTipTx", RH.lock ? "CURSOR LOCKED  (M)" : "CURSOR UNLOCKED  (M)");
        ti = -1;
    } else rh_vis(RH_BAR "rTip", ti >= 0 && RH.rect[ti][2] > RH.rect[ti][0]);
    if (ti >= 0 && RH.rect[ti][2] > RH.rect[ti][0]) {
        char tip[64];
        const char *nm = RH_BTN[ti].tip;
        if (!strcmp(RH_BTN[ti].name, "Play")) nm = g_rpl_st.paused ? "PLAY" : "PAUSE";
        if (!strcmp(RH_BTN[ti].name, "Exit") && RH.exit_armed && now - RH.exit_armed < 3000) snprintf(tip, sizeof tip, "PRESS AGAIN TO LEAVE");
        else snprintf(tip, sizeof tip, "%s  (%s)", nm, RH_BTN[ti].key);
        float cx = (RH.rect[ti][0] + RH.rect[ti][2]) * 0.5f, x = cx - 220.0f;
        if (x < 140.0f) x = 140.0f;
        if (x > 3700.0f - 440.0f) x = 3700.0f - 440.0f;
        rh_pos(RH_BAR "rTip.rTipBg", x, 2018.0f + 48.0f + 10.0f);
        rh_pos(RH_BAR "rTip.rTipTx", x, 2018.0f + 48.0f + 6.0f);
        rh_text(RH_BAR "rTip.rTipTx", tip);
    }
    rh_legend();
    // the pointer: drawn here only while the system cursor is hidden and the pointer is ours
    CURSORINFO ci = {sizeof ci};
    int sys = GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING);
    int ours = g_rh_ptr && !sys && RH.mcx >= 0 && now - RH.mouse_at < 4000 && !RH.focus_vis;
    rh_vis(RH_ROOT ".rCursor", ours);
    if (ours) rh_pos(RH_ROOT ".rCursor", RH.mcx, RH.mcy);
}

static int rh_ready(void) { return RH.ready; }
// replay.c feature_replay: every frame of a match while a replay hub answers
static void rh_tick(int live) {
    uint64_t now = GetTickCount64();
    if (!live) {
        g_rh_ptr = 0;
        if (RH.shown) { rh_vis(RH_ROOT, 0); RH.shown = 0; RH.drag = 0; xlog("replay hud: hidden"); }
        g_rpl_hud_off = 0;
        RH.marks_have = 0; RH.nmk = 0;
        return;
    }
    if (!RH.ready || now >= RH.check_at) {
        RH.check_at = now + 2000;
        int r = rh_w(RH_ROOT) && rh_w(RH_BAR "bPlay.PlayBg") && rh_w(RH_BAR "rFocus.rFocusT");
        if (r != RH.ready) {
            RH.ready = r;
            if (r) { rh_reset_cache(); rh_cursor_install(); xlog("replay hud: widgets found - buttons on"); }
            else if (!RH.miss_logged) { RH.miss_logged = 1; xlog("replay hud: no t2rReplay buttons in hud-root (older data build) - text line"); }
        }
    }
    if (!RH.ready) return;
    if (!RH.shown) { rh_reset_cache(); RH.shown = 1; RH.focus = 0; RH.focus_vis = 0; xlog("replay hud: shown"); }
    if (g_rpl_hud_off) {                                  // HIDE HUD: nothing of the replay HUD; the mouse turns the camera (the engine re-centres it)
        rh_vis(RH_ROOT, 0);
        g_rh_ptr = 0; RH.look = 1; RH.drag = 0; RH.hold_btn = -1; RH.hover = -1; g_rh_hold_dir = 0;
        return;
    }
    rh_vis(RH_ROOT, 1);
    rh_input();
    rh_draw();
}
