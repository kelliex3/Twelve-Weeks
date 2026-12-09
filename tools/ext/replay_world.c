// replay_world.c - the world track of a local replay capture (the match replay design notes: record world state, play it kinematically). Included by t2r-ext.c right after
// replay_local.c (uses rl_put / RL / RW / g_rl_watch_on), after replay.c (g_rpl_st, rpl_live) and the bomb code (g_ob, g_rproj, ob_proc).
//
// Why: in normal playback the recorded network data already drives the thrown copies (the thrower's MSG_BOMB_TRACK stream steers each copy
// onto the real path, its MSG_BOMB_BURST places the burst). In frame mode (hold to rewind, pause, frame steps) the hub sends no events, so
// a bomb in the air at that moment was simply gone. The recorder now keeps what its own screen showed: every live bomb (its own ones and
// every copy of the others') at 30 Hz. Frame mode shows each one as a ghost bomb on that path, forwards and backwards. A ghost never
// bursts (expl_hook swallows it) and leaves when frame mode ends; normal playback goes on with the recorded network data.
//
// Cost: one engine handle lookup + one locator read per live bomb, 30 times a second, only while a bomb lives (usually 0-3). The time spent
// is measured; past RWD_BUDGET_US on average the recording of the world track stops by itself ("replay world: ... off"). Ghosts exist only
// in frame mode. Opt-out: t2r-no-replay-world.txt next to the exe (no recording, no ghosts).
//
// RL_K_WORLD record ([kind 10][slot 0][len][t_ms] as every record):
//   [u8 1][u8 n] n x { [u8 thrower slot][u8 code][u16 id][f32 x][f32 y][f32 z] }   the live bombs at t (every 33 ms while any lives)
//   [u8 2][u8 thrower slot][u8 code][u16 id][f32 x][f32 y][f32 z]                   track id ended at t (burst, or gone) at that point
// code: 1 nail bomb, 2 stun bomb, 3 molotov, 4 smoke bomb. The hub skips record kinds it does not know (import.rs), so older hubs play it.
#define RL_K_WORLD 10
#define RWD_SAMPLE_MS 33
#define RWD_BUDGET_US 150.0          // mean cost of one sample above this = the world track stops for this match
#define RWD_LIVE_MAX 32
#define RWD_GHOST_MAX 12
#define RWD_SID_STUN 0x8502a9c43b674354ULL
#define RWD_SID_SMOKE 0xa2aa922866d0479dULL
#define RWD_SID_MOLOTOV 0x2a3164cb4a1c95d9ULL

static int g_rwd_off = -1;           // t2r-no-replay-world.txt
static int rwd_opt_out(void) {
    if (g_rwd_off < 0) { FILE *f = exe_side_open("t2r-no-replay-world.txt", "r"); g_rwd_off = f != NULL; if (f) fclose(f); if (g_rwd_off) xlog("replay world: off (t2r-no-replay-world.txt)"); }
    return g_rwd_off;
}
static int rwd_code(uint64_t sid) {
    return sid == SID_PIPE_BOMB_PROJ ? 1 : sid == RWD_SID_STUN ? 2 : sid == RWD_SID_MOLOTOV ? 3 : sid == RWD_SID_SMOKE ? 4 : 0;
}
static uint64_t rwd_sid(int code) {
    return code == 1 ? SID_PIPE_BOMB_PROJ : code == 2 ? RWD_SID_STUN : code == 3 ? RWD_SID_MOLOTOV : code == 4 ? RWD_SID_SMOKE : 0;
}
static const char *rwd_name(int code) { return code == 1 ? "nail bomb" : code == 2 ? "stun bomb" : code == 3 ? "molotov" : code == 4 ? "smoke bomb" : "?"; }

// ---------------------------------------------------------------- recording (the recorder's own screen)
static struct {
    struct { uint64_t h; uint16_t id; uint8_t code, slot, seen; float last[3]; } live[RWD_LIVE_MAX];
    uint16_t next_id;
    uint32_t sid;                    // the capture session these ids belong to
    uint32_t last_ms;
    double cost_us; int cost_n;
    int stopped;                     // over budget: no more samples in this session
    uint32_t samples, tracks;
} RWR;

static void rwd_end_track(int i) {
    uint8_t b[17] = {2, RWR.live[i].slot, RWR.live[i].code};
    memcpy(b + 3, &RWR.live[i].id, 2); memcpy(b + 5, RWR.live[i].last, 12);
    rl_put(RL_K_WORLD, 0, b, (int)sizeof b);
    RWR.live[i].h = 0;
}
static void rwd_see(uint64_t h, int code, uint32_t slot, uint8_t *rec, int *n) {
    uint8_t *p = ob_proc(h);
    float pos[3];
    if (!p || !proc_pos(p, pos)) return;
    for (int c = 0; c < 3; c++) if (!(__builtin_fabsf(pos[c]) < 1e6f)) return;
    int k = -1, fr = -1;
    for (int i = 0; i < RWD_LIVE_MAX; i++) { if (RWR.live[i].h == h) { k = i; break; } if (!RWR.live[i].h && fr < 0) fr = i; }
    if (k < 0) {
        if (fr < 0) return;
        k = fr;
        RWR.live[k].h = h; RWR.live[k].id = ++RWR.next_id; RWR.live[k].code = (uint8_t)code; RWR.live[k].slot = (uint8_t)slot;
        RWR.tracks++;
    }
    if (RWR.live[k].seen) return;    // the same handle in both tables (a copy we also track as ours): once
    RWR.live[k].seen = 1;
    memcpy(RWR.live[k].last, pos, 12);
    if (*n >= 20) return;            // 2 + 20 x 16 bytes per record at most (more bombs at once than any match has had)
    uint8_t *e = rec + 2 + *n * 16;
    e[0] = (uint8_t)slot; e[1] = (uint8_t)code; memcpy(e + 2, &RWR.live[k].id, 2); memcpy(e + 4, pos, 12);
    (*n)++;
}
static void rwd_record_tick(void) {
    if (!RL.on || RL.stop || !RL.in_match || g_rl_watch_on || match_substate() != 6) return;
    if (RWR.sid != RL.sid) {                                     // a new capture: ids start over
        memset(&RWR, 0, sizeof RWR); RWR.sid = RL.sid;
    }
    if (RWR.stopped) return;
    uint32_t t = rl_ms();
    if (t - RWR.last_ms < RWD_SAMPLE_MS) return;
    RWR.last_ms = t;
    LARGE_INTEGER q0, q1, qf; QueryPerformanceCounter(&q0);
    uint8_t rec[2 + 20 * 16]; int n = 0;
    rec[0] = 1;
    for (int i = 0; i < RWD_LIVE_MAX; i++) RWR.live[i].seen = 0;
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    for (int i = 0; i < OB_MAX; i++) if (g_ob[i].used && g_ob[i].h) { int c = rwd_code(g_ob[i].sid); if (c) rwd_see(g_ob[i].h, c, me, rec, &n); }
    for (int i = 0; i < MAX_REMOTE_PROJ; i++)
        if (g_rproj[i].born && g_rproj[i].handle && !g_rproj[i].keep) { int c = rwd_code(g_rproj[i].sid); if (c) rwd_see(g_rproj[i].handle, c, g_rproj[i].slot, rec, &n); }
    for (int i = 0; i < RWD_LIVE_MAX; i++) if (RWR.live[i].h && !RWR.live[i].seen) rwd_end_track(i);
    if (n) { rec[1] = (uint8_t)n; rl_put(RL_K_WORLD, 0, rec, 2 + n * 16); RWR.samples++; }
    QueryPerformanceCounter(&q1); QueryPerformanceFrequency(&qf);
    double us = (double)(q1.QuadPart - q0.QuadPart) * 1e6 / (double)(qf.QuadPart ? qf.QuadPart : 1);
    RWR.cost_us += us; RWR.cost_n++;
    if (RWR.cost_n >= 256) {
        double mean = RWR.cost_us / RWR.cost_n;
        if (mean > RWD_BUDGET_US) {
            RWR.stopped = 1;
            xlog("replay world: recording off for this match - %.0f us per sample on average (budget %.0f us)", mean, RWD_BUDGET_US);
        }
        RWR.cost_us = 0; RWR.cost_n = 0;
    }
}

// ---------------------------------------------------------------- the track, read from the capture (rw_load_ext)
typedef struct { uint16_t id; uint8_t code, slot; int n, cap; uint32_t *t; float (*p)[3]; int ended; } rwd_track;
static struct {
    rwd_track *tr; int n, cap;
    int last;                        // track of the previous sample entry (most samples repeat the same few ids)
    struct { uint64_t h; int track; int respawn_at_frame; } gh[RWD_GHOST_MAX];
    int ghosts;                      // ghosts alive now
    uint32_t made, moved_far;
    int fm_was;
} RWP;

static rwd_track *rwd_track_for(uint16_t id, int code, int slot) {
    if (RWP.last >= 0 && RWP.last < RWP.n && RWP.tr[RWP.last].id == id) return &RWP.tr[RWP.last];
    for (int i = RWP.n - 1; i >= 0; i--) if (RWP.tr[i].id == id) { RWP.last = i; return &RWP.tr[i]; }
    if (RWP.n >= RWP.cap) {
        int nc = RWP.cap ? RWP.cap * 2 : 64;
        rwd_track *nt = (rwd_track *)realloc(RWP.tr, (size_t)nc * sizeof(rwd_track));
        if (!nt) return NULL;
        RWP.tr = nt; RWP.cap = nc;
    }
    rwd_track *t = &RWP.tr[RWP.n];
    memset(t, 0, sizeof *t); t->id = id; t->code = (uint8_t)code; t->slot = (uint8_t)slot;
    RWP.last = RWP.n++;
    return t;
}
static void rwd_track_add(rwd_track *t, uint32_t ms, const float *p) {
    if (!t || t->ended) return;
    if (t->n && ms <= t->t[t->n - 1]) return;
    if (t->n >= t->cap) {
        int nc = t->cap ? t->cap * 2 : 64;
        uint32_t *nt = (uint32_t *)realloc(t->t, (size_t)nc * sizeof(uint32_t));
        if (!nt) return;
        t->t = nt;
        float (*np)[3] = (float (*)[3])realloc(t->p, (size_t)nc * sizeof *np);
        if (!np) return;
        t->p = np; t->cap = nc;
    }
    t->t[t->n] = ms; memcpy(t->p[t->n], p, 12); t->n++;
}
// one RL_K_WORLD record of the capture
static void rwd_take(uint32_t ms, const uint8_t *d, uint32_t len) {
    if (len < 2) return;
    if (d[0] == 1) {
        uint32_t n = d[1];
        if (2 + n * 16 > len) return;
        for (uint32_t i = 0; i < n; i++) {
            const uint8_t *e = d + 2 + i * 16;
            uint16_t id; float p[3]; memcpy(&id, e + 2, 2); memcpy(p, e + 4, 12);
            rwd_track_add(rwd_track_for(id, e[1], e[0]), ms, p);
        }
    } else if (d[0] == 2 && len >= 17) {
        uint16_t id; float p[3]; memcpy(&id, d + 3, 2); memcpy(p, d + 5, 12);
        rwd_track *t = rwd_track_for(id, d[2], d[1]);
        rwd_track_add(t, ms, p);
        if (t) t->ended = 1;
    }
}
static void rwd_kill_all(const char *why);
static void rwd_free(void) {
    rwd_kill_all("replay over");
    for (int i = 0; i < RWP.n; i++) { free(RWP.tr[i].t); free(RWP.tr[i].p); }
    free(RWP.tr);
    memset(&RWP, 0, sizeof RWP);
    RWP.last = -1;
}
static void rwd_loaded(void) {
    int s = 0; for (int i = 0; i < RWP.n; i++) s += RWP.tr[i].n;
    if (RWP.n) xlog("replay world: %d thrown bomb tracks (%d samples) in the capture - frame mode shows them", RWP.n, s);
}

// ---------------------------------------------------------------- playback: ghosts in frame mode
static int rwd_is_ghost(uint64_t h) {
    if (!h || !RWP.ghosts) return 0;
    for (int i = 0; i < RWD_GHOST_MAX; i++) if (RWP.gh[i].h == h) return 1;
    return 0;
}
static void rwd_kill_all(const char *why) {
    int n = 0;
    for (int i = 0; i < RWD_GHOST_MAX; i++) {
        if (RWP.gh[i].h && ob_proc(RWP.gh[i].h)) { sk_kill(RWP.gh[i].h, "replay: ghost bomb"); n++; }
        RWP.gh[i].h = 0; RWP.gh[i].track = -1;
    }
    RWP.ghosts = 0;
    if (n) xlog("replay world: %d ghost bomb%s removed (%s)", n, n == 1 ? "" : "s", why);
}
// position of track t at ms (linear between samples); 0 = t not live at ms
static int rwd_at(const rwd_track *t, uint32_t ms, float *o) {
    if (!t->n || ms < t->t[0] || ms > t->t[t->n - 1] + (t->ended ? 0u : 100u)) return 0;
    int lo = 0, hi = t->n - 1;
    while (lo < hi) { int m = (lo + hi + 1) / 2; if (t->t[m] <= ms) lo = m; else hi = m - 1; }
    if (lo >= t->n - 1) { memcpy(o, t->p[t->n - 1], 12); return 1; }
    float a = (float)(ms - t->t[lo]) / (float)(t->t[lo + 1] - t->t[lo] ? t->t[lo + 1] - t->t[lo] : 1);
    for (int c = 0; c < 3; c++) o[c] = t->p[lo][c] + (t->p[lo + 1][c] - t->p[lo][c]) * a;
    return 1;
}
static uint64_t rwd_spawn(int code, const float *at) {
    typedef void *(*fn_cast)(void *);
    typedef void (*fn_vel)(void *, float *);
    uint8_t *exe = (uint8_t *)GetModuleHandleW(NULL);
    static const uint8_t expect[9] = {0x4c, 0x89, 0x44, 0x24, 0x18, 0x55, 0x57, 0x41, 0x54};
    uint64_t sid = rwd_sid(code);
    if (!sid || (!g_spawn_hooked && memcmp(exe + 0x654cd0, expect, sizeof expect))) return 0;
    float start[4] = {at[0], at[1], at[2], 0}, target[4] = {at[0] + 0.3f, at[1], at[2], 0}, vel[4] = {0, 0, 0, 0};
    g_ext_spawn++;                                             // spawn_hook: not a throw of ours
    uint8_t *p = ((fn_spawn_t)(exe + 0x654cd0))(start, target, sid, 0xed417f0ec4a41b7eULL /* ProjectileThrowable */, -1.0f, NULL);
    g_ext_spawn--;
    if (!p || IsBadReadPtr(p, 0xd0)) return 0;
    void *q = ((fn_cast)(exe + 0x11c7070))(p);
    if (q) ((fn_vel)(exe + 0x11c8b00))(q, vel);
    return *(uint64_t *)(p + 0xc0);
}
// steer a ghost onto the path: velocity = the gap closed in 0.1 s (the bomb_track_recv way: one object, no respawn jumps)
static int rwd_steer(uint64_t h, const float *want) {
    typedef void *(*fn_cast)(void *);
    typedef void (*fn_vel)(void *, float *);
    uint8_t *p = ob_proc(h);
    if (!p) return -1;
    float lb[16]; const float *cp = ob_loc(p, lb);
    if (!cp) return -1;
    float d2 = 0; for (int c = 0; c < 3; c++) d2 += (want[c] - cp[c]) * (want[c] - cp[c]);
    if (d2 > 9.0f) return 1;                                   // > 3 m off (a wall between, a long jump of the cursor): made again there
    uint8_t *exe = (uint8_t *)GetModuleHandleW(NULL);
    void *q = ((fn_cast)(exe + 0x11c7070))(p);
    if (!q) return -1;
    float v[4] = {0, 0, 0, 0};
    for (int c = 0; c < 3; c++) v[c] = (want[c] - cp[c]) / 0.1f;
    float sp = __builtin_sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (sp > 40.0f) for (int c = 0; c < 3; c++) v[c] *= 40.0f / sp;
    ((fn_vel)(exe + 0x11c8b00))(q, v);
    return 0;
}
static void rwd_play_tick(void) {
    int fm = RW.sess && g_rpl_local_on && rpl_live() && g_rpl_st.fm && match_substate() == 6 && RWP.n > 0;
    if (!fm) {
        if (RWP.fm_was || RWP.ghosts) rwd_kill_all(RWP.fm_was ? "frame mode over" : "not in frame mode");
        RWP.fm_was = 0;
        return;
    }
    RWP.fm_was = 1;
    double t = g_rpl_st.t + g_rpl_st.scrub * (double)(GetTickCount64() - g_rpl_st.at) / 1000.0;
    if (t < 0) t = 0;
    if (g_rpl_st.dur > 0 && t > g_rpl_st.dur) t = g_rpl_st.dur;
    uint32_t ms = (uint32_t)(t * 1000.0);
    // ghosts whose track is not live at the cursor go
    for (int i = 0; i < RWD_GHOST_MAX; i++) {
        if (!RWP.gh[i].h) continue;
        float w[3];
        int tk = RWP.gh[i].track;
        if (tk < 0 || tk >= RWP.n || !rwd_at(&RWP.tr[tk], ms, w)) {
            if (ob_proc(RWP.gh[i].h)) sk_kill(RWP.gh[i].h, "replay: ghost bomb");
            RWP.gh[i].h = 0; RWP.gh[i].track = -1; RWP.ghosts--;
            continue;
        }
        int r = rwd_steer(RWP.gh[i].h, w);
        if (r) {                                                   // gone, or too far: made again at the path below
            if (r > 0) { sk_kill(RWP.gh[i].h, "replay: ghost bomb (re-placed)"); RWP.moved_far++; }
            RWP.gh[i].h = 0; RWP.gh[i].track = -1; RWP.ghosts--;
        }
    }
    // tracks live at the cursor without a ghost get one (a cheap scan: a match has a few hundred tracks at most)
    for (int k = 0; k < RWP.n; k++) {
        const rwd_track *tr = &RWP.tr[k];
        if (!tr->n || ms < tr->t[0] || ms > tr->t[tr->n - 1]) continue;
        int has = 0, fr = -1;
        for (int i = 0; i < RWD_GHOST_MAX; i++) { if (RWP.gh[i].h && RWP.gh[i].track == k) has = 1; if (!RWP.gh[i].h && fr < 0) fr = i; }
        if (has || fr < 0) continue;
        float w[3];
        if (!rwd_at(tr, ms, w)) continue;
        uint64_t h = rwd_spawn(tr->code, w);
        if (!h) continue;
        RWP.gh[fr].h = h; RWP.gh[fr].track = k; RWP.ghosts++; RWP.made++;
        static int nl;
        if (LOGCAP(nl, 30)) xlog("replay world: ghost %s of slot %u at %.1f s (track %u, %.2f %.2f %.2f)", rwd_name(tr->code), tr->slot, t, tr->id, w[0], w[1], w[2]);
    }
}
// Normal playback: the recorder's own burst points (facts "burst <msg hex> <slot> <hex>", t2r-ext.c rpl_cap_burst) handed to the receive
// path at their recorded time, as if the thrower had sent them to us. A jump of the cursor (seek, frame mode, > 2 s) skips the facts it
// passed: those bombs were purged with the seek.
static int rwd_hex(const char *h, uint8_t *out, int max) {
    int n = 0;
    while (n < max && h[0] && h[1]) {
        int v = 0;
        for (int k = 0; k < 2; k++) { char c = h[k]; v = v * 16 + (c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -100); }
        if (v < 0) break;
        out[n++] = (uint8_t)v; h += 2;
    }
    return n;
}
static void rwd_burst_tick(void) {
    static uint32_t last_ms; static int have, sess_was;
    int on = RW.sess && g_rpl_local_on && rpl_live() && !g_rpl_st.fm && !g_rpl_st.paused && g_rpl_st.have && match_substate() == 6 && RW.ext_n;
    if (!RW.sess) sess_was = 0;
    if (!on) { have = 0; return; }
    if (!sess_was) { sess_was = 1; have = 0; }
    double t = g_rpl_st.t + g_rpl_st.speed * (double)(GetTickCount64() - g_rpl_st.at) / 1000.0;
    if (t < 0) t = 0;
    uint32_t ms = (uint32_t)(t * 1000.0);
    if (!have || ms < last_ms || ms - last_ms > 2000) { have = 1; last_ms = ms; return; }
    if (ms == last_ms) return;
    int lo = 0, hi = RW.ext_n;                                 // first fact after last_ms (facts are in time order)
    while (lo < hi) { int m = (lo + hi) / 2; if (RW.ext_t[m] <= last_ms) lo = m + 1; else hi = m; }
    for (int i = lo; i < RW.ext_n && RW.ext_t[i] <= ms; i++) {
        const char *f = RW.ext_s[i];
        if (strncmp(f, "burst ", 6)) continue;
        unsigned type = 0, slot = 0; int off = 0;
        if (sscanf(f + 6, "%x %u %n", &type, &slot, &off) < 2 || !off || slot >= T2R_MAX_PEERS) continue;
        uint8_t m[32]; int n = rwd_hex(f + 6 + off, m, (int)sizeof m);
        static int nl;
        if (LOGCAP(nl, 60)) xlog("replay world: slot %u's recorded burst point (msg %02x, %d B) at %.2f s", slot, type, n, RW.ext_t[i] / 1000.0);
        if (type == MSG_BOMB_BURST && n >= 20) bomb_burst_recv(slot, m, (uint64_t)n);
        else if (type == MSG_STUN_BURST && n >= 12) stun_burst_recv(slot, m, (uint64_t)n);
    }
    last_ms = ms;
}
static void rwd_tick(void) {
    rwd_burst_tick();                                          // not a world-track feature: runs with t2r-no-replay-world.txt too
    if (rwd_opt_out()) return;
    rwd_record_tick();
    rwd_play_tick();
}
