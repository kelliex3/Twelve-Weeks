// replay.c - match replay viewer (re/match-replay.md). Included by t2r-ext.c right before feature_freecam, which it drives.
//
// A reviewer plays a recorded dedicated match (matchd-replay, tools/matchd-rs) into this client: the replay hub is this client's match
// server, so every recorded player is a normal puppet and the world events arrive as they did live. This file only adds the viewer:
//   - t2r-replay.txt next to the exe turns it on: "host=<hub address>" (default 127.0.0.1) and "port=<command port>" (default 7004);
//   - the reviewer is a spectator for the whole replay: the free camera starts by itself and cannot be turned off, own body hidden,
//     own input off, cannot die / be hit; the match HUD stays (only the own weapon / ammo / health go);
//   - every seek: the hub re-sends each player's life state (grant, then death / downed); here the per-puppet downed flags and epochs
//     reset and the kill feed is muted for a moment, so a jump back shows a dead player alive again;
//   - keys: K pause / play, J / L back / forward 5 s (Shift 30 s), [ / ] speed half / double, Home restart, Tab next player to follow,
//     V view: free / third person / first person (the followed player's own camera = what they saw), 1-8 follow that slot;
//   - the hub's status line (4 times a second over UDP) gives the timeline drawn at the top of the screen.
// Nothing is sent to the live servers; without t2r-replay.txt nothing here runs.

static volatile int g_rpl_on;                 // t2r-replay.txt present (or a local replay runs)
static volatile int g_rpl_local_on;           // replay_local.c: WATCH REPLAY started a local replay hub (no t2r-replay.txt needed)
static int rpl_local_session(void);                              // replay_local.c: winmm is in a local replay's match flow
static int rpl_local_hub_is(const char *ip, uint16_t port);      // dedicated.c: the local replay hub counts as a match server
static const char *rpl_local_ext_at(const char *what, double t); // interrogation.c: the recorded poll answer at replay time t
static void rpl_cap_ext(const char *what, const char *text);     // interrogation.c: record a poll answer with the match
static uint64_t rpl_match_utc(int fresh);                        // ml_tick: the match log id's UTC, shared with the replay file name
static uint64_t g_kf_mute_until;              // killfeed.c: no entries until then (a seek's re-sent deaths / downs)
static int g_rpl_seeks = -1;
static void rpl_reset_puppets(const char *why);                  // the hub's seek counter (status "seek="): a change = a seek happened
static void rh_marks(const char *b);                             // replay_hud.c: the hub's timeline marks line
static void rh_tick(int live);                                   // replay_hud.c: the HUD buttons, every frame of a match
static int rh_ready(void);                                       // replay_hud.c: the t2rReplay buttons exist (else the text line below)
static void rh_leg_text_draw(void);                              // replay_hud.c: the key legend's labels when hud-root has no rLeg widgets
static int g_rpl_hud_off;                     // HIDE HUD (H / pad Y): the whole replay HUD hidden, the mouse turns the camera
static int g_rpl_autostart;                   // feature_freecam: start the free camera once in this match
static int g_rpl_view;                        // 0 free, 1 third person, 2 first person
static int g_rpl_target = -1;                 // followed slot
static float g_rpl_dist = 3.2f;               // third person orbit distance
static struct {
    double t, dur, speed;
    int paused, slot, map, have;
    int can_scrub, fm;                       // the hub has frame mode ("scrub=" not "x"); it is in it now (scrub= a number)
    double scrub;                            // frame mode: the hub's cursor rate (0 = holding a frame, < 0 backwards)
    int n, slots[8], teams[8];
    char names[8][24], mode[24];
    uint64_t at;                             // GetTickCount64 of the last status
} g_rpl_st;
static char g_rpl_host[64] = "127.0.0.1";
static uint16_t g_rpl_port = 7004;

typedef struct { uint16_t family, port; uint32_t addr; char zero[8]; } rpl_sin;
static struct {
    HMODULE ws;
    uintptr_t s;
    uintptr_t (WINAPI *socket)(int, int, int);
    int (WINAPI *sendto)(uintptr_t, const char *, int, int, const void *, int);
    int (WINAPI *recvfrom)(uintptr_t, char *, int, int, void *, int *);
    int (WINAPI *ioctlsocket)(uintptr_t, long, unsigned long *);
    unsigned long (WINAPI *inet_addr)(const char *);
} g_rpln;

static int rpl_net(void) {
    if (g_rpln.s) return 1;
    static char wsa[512];
    if (!g_rpln.ws) {
        g_rpln.ws = LoadLibraryA("ws2_32.dll");
        if (!g_rpln.ws) return 0;
        ((int (WINAPI *)(WORD, void *))GetProcAddress(g_rpln.ws, "WSAStartup"))(0x0202, wsa);
        g_rpln.socket = (void *)GetProcAddress(g_rpln.ws, "socket");
        g_rpln.sendto = (void *)GetProcAddress(g_rpln.ws, "sendto");
        g_rpln.recvfrom = (void *)GetProcAddress(g_rpln.ws, "recvfrom");
        g_rpln.ioctlsocket = (void *)GetProcAddress(g_rpln.ws, "ioctlsocket");
        g_rpln.inet_addr = (void *)GetProcAddress(g_rpln.ws, "inet_addr");
    }
    if (!g_rpln.socket || !g_rpln.sendto || !g_rpln.recvfrom || !g_rpln.ioctlsocket || !g_rpln.inet_addr) return 0;
    uintptr_t s = g_rpln.socket(2 /* AF_INET */, 2 /* SOCK_DGRAM */, 17 /* UDP */);
    if (s == (uintptr_t)~0ULL) return 0;
    unsigned long nb = 1;
    g_rpln.ioctlsocket(s, (long)0x8004667E /* FIONBIO */, &nb);
    g_rpln.s = s;
    return 1;
}

static int g_rpl_cmd_quiet;                  // rpl_send: no log line (a held scrub's keep-alive repeats)
static void rpl_send(const char *cmd) {
    if (!rpl_net()) return;
    rpl_sin a = {2, (uint16_t)((g_rpl_port >> 8) | (g_rpl_port << 8)), (uint32_t)g_rpln.inet_addr(g_rpl_host), {0}};
    g_rpln.sendto(g_rpln.s, cmd, (int)strlen(cmd), 0, &a, sizeof a);
    if (strcmp(cmd, "status") && !g_rpl_cmd_quiet) xlog("replay: command '%s'", cmd);
    // (frame mode: a seek only moves the hub's cursor, and the hub sends the life changes it crosses itself - nothing to start over)
    if ((!strncmp(cmd, "seek", 4) || !strncmp(cmd, "skip", 4)) && !g_rpl_st.fm) rpl_reset_puppets(cmd);
}

// Hold to scrub: Left / pad LB / the -5 button held = time runs backwards through the recorded frames, Right / pad RB / the +5 button
// held = forwards (the hub's frame mode: every player's recorded State at the cursor, poses exact). The rate grows the longer it is
// held (backwards 1x, 2x, 4x; forwards 2x, 4x, 8x), Shift = 4 times that. Let go = back to what it did before (playing, or holding).
static double g_rpl_scrub;                   // the rate held now (0 = none): the HUD shows it at once
static int g_rh_hold_dir;                    // replay_hud.c: a -5 / +5 button held past a click (-1 / +1)
static void rpl_scrub_tick(uint64_t now) {
    static int dir0;
    static uint64_t since, sent_at;
    static double sent;
    if (!g_rpl_st.can_scrub) { g_rpl_scrub = 0; return; }
    WORD pb = 0; BYTE lt = 0, rt = 0; SHORT lx = 0, ly = 0;
    pad_state(&pb, &lt, &rt, &lx, &ly);
    int l = fc_key(VK_LEFT) || (pb & 0x0100) || g_rh_hold_dir < 0, r = fc_key(VK_RIGHT) || (pb & 0x0200) || g_rh_hold_dir > 0;
    int dir = l && !r ? -1 : r && !l ? 1 : 0;
    if (dir != dir0) {
        if (dir0) { rpl_send("scrub end"); g_rpl_cmd_quiet = 1; rpl_send("scrub end"); g_rpl_cmd_quiet = 0; }   // (twice: a lost UDP end would run on)
        dir0 = dir; since = now; sent = 0; g_rpl_scrub = 0;
    }
    if (!dir) return;
    double held = (double)(now - since) / 1000.0;
    double m = dir < 0 ? (held < 1.0 ? 1.0 : held < 2.5 ? 2.0 : 4.0) : (held < 1.0 ? 2.0 : held < 2.5 ? 4.0 : 8.0);
    if (fc_key(VK_SHIFT)) m *= 4.0;
    double rate = dir * m;
    g_rpl_scrub = rate;
    if (rate != sent || now - sent_at > 400) {
        char cmd[32];
        snprintf(cmd, sizeof cmd, "scrub %g", rate);
        g_rpl_cmd_quiet = rate == sent;
        rpl_send(cmd);
        g_rpl_cmd_quiet = 0;
        sent = rate; sent_at = now;
    }
}

// A thrown copy is the client's own physics object with
// its own fuse, so a seek, a rewind or a pause would let it fly on and burst. Every copy made in the replay (g_rpl_thrown) and every tracked
// one (g_rproj) is killed, and the queued bursts / fallbacks are dropped. Fire or smoke already burning stays (no native removes it).
static void rpl_purge_throws(const char *why) {
    uint64_t hs[16 + MAX_REMOTE_PROJ]; int nh = 0, n = 0;
    for (int i = 0; i < 16; i++) { if (g_rpl_thrown[i]) hs[nh++] = g_rpl_thrown[i]; g_rpl_thrown[i] = 0; }
    for (int i = 0; i < MAX_REMOTE_PROJ; i++) { if (g_rproj[i].born && g_rproj[i].handle) hs[nh++] = g_rproj[i].handle; g_rproj[i].born = 0; }
    for (int i = 0; i < nh; i++) {
        int dup = 0;
        for (int j = 0; j < i; j++) if (hs[j] == hs[i]) dup = 1;
        if (!dup && ob_proc(hs[i])) { sk_kill(hs[i], "replay: thrown copy"); n++; }
    }
    for (int k = 0; k < 6; k++) g_rv[k].on = 0;
    for (int k = 0; k < 4; k++) g_nb_fb[k].on = 0;
    for (int k = 0; k < MAX_BURSTS; k++) g_bursts[k].ms = 0;
    memset(g_molo_fb_ms, 0, sizeof g_molo_fb_ms); memset(g_molo_auth_ms, 0, sizeof g_molo_auth_ms); memset(g_nail_auth_ms, 0, sizeof g_nail_auth_ms);
    if (n) xlog("replay: %d thrown cop%s killed (%s)", n, n == 1 ? "y" : "ies", why);
}

// a seek: the recorded players' downed state starts over (the hub re-sends the target time's downs / deaths after its respawn grants).
// Epochs forgotten, so a backward seek's older MSG_DOWNED epochs are taken again.
static void rpl_reset_puppets(const char *why) {
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        if (s == me) continue;
        g_peer_downed[s] = 0; g_dn_ep_ms[s] = 0; g_dn_ep_in[s] = 0;
        g_down_end[s] = 0; g_peer_down_at[s] = 0; g_peer_knock_dir[s] = 0;
        g_dn_since[s] = 0; g_dn_since_ms[s] = 0;   // (else the down tick reads the cleared down as 'ended' and plays a get-up / death on the next body)
        rv_clear(s);
    }
    g_kf_mute_until = GetTickCount64() + 1500;
    rpl_purge_throws(why);
    // ragdolls stayed after a rewind: the old bodies waiting in the corpse queue are due now, and the bodies this seek leaves
    // behind (the hub's respawn grants make new puppets) are due at once for 3 s; corpse_tick still kills each in its quiet window
    int nb = 0;
    for (int i = 0; i < CORPSE_N; i++) if (g_corpse[i].h) { g_corpse[i].due = 0; nb++; }
    g_rpl_corpse_fast_until = GetTickCount64() + 3000;
    xlog("replay: puppets reset (%s)%s", why, nb ? " - old bodies due now" : "");
}

// "T2RR t=12.34 dur=900.00 paused=0 speed=1 slot=3 map=19 mode=- players=0:0:Name,1:1:Name"
static void rpl_parse(const char *b) {
    if (strncmp(b, "T2RR ", 5)) return;
    double t = 0, dur = 0, sp = 1; int pa = 0, sl = -1, mp = 0;
    const char *p;
    if ((p = strstr(b, " t="))) t = atof(p + 3);
    if ((p = strstr(b, " dur="))) dur = atof(p + 5);
    if ((p = strstr(b, " speed="))) sp = atof(p + 7);
    if ((p = strstr(b, " paused="))) pa = atoi(p + 8);
    if ((p = strstr(b, " slot="))) sl = atoi(p + 6);
    if ((p = strstr(b, " map="))) mp = atoi(p + 5);
    int fm0 = g_rpl_st.fm;
    g_rpl_st.can_scrub = 0; g_rpl_st.fm = 0; g_rpl_st.scrub = 0;
    if ((p = strstr(b, " scrub="))) {                     // "-" can scrub, "x" cannot (an old recording), a number = in frame mode at that rate
        p += 7;
        g_rpl_st.can_scrub = *p != 'x';
        if (*p != '-' && *p != 'x') { g_rpl_st.fm = 1; g_rpl_st.scrub = atof(p); }
    }
    if (g_rpl_st.fm && !fm0) rpl_purge_throws("frame mode: pause / rewind");     // (the hub sends no events in frame mode: nothing new is thrown)
    if ((p = strstr(b, " seek="))) {
        int sk = atoi(p + 6);
        if (g_rpl_seeks >= 0 && sk != g_rpl_seeks) rpl_reset_puppets("hub seek");
        g_rpl_seeks = sk;
    }
    g_rpl_st.mode[0] = 0;
    if ((p = strstr(b, " mode="))) { int i = 0; p += 6; while (*p && *p != ' ' && i < 23) g_rpl_st.mode[i++] = *p++; g_rpl_st.mode[i] = 0; }
    g_rpl_st.n = 0;
    if ((p = strstr(b, " players="))) {
        p += 9;
        while (*p && *p != ' ' && g_rpl_st.n < 8) {
            int s = atoi(p), tm = 0;
            const char *c = strchr(p, ':'); if (!c) break;
            tm = atoi(c + 1);
            c = strchr(c + 1, ':'); if (!c) break;
            c++;
            int i = 0; char *nm = g_rpl_st.names[g_rpl_st.n];
            while (*c && *c != ',' && *c != ' ' && i < 23) { nm[i++] = *c == '_' ? ' ' : *c; c++; }
            nm[i] = 0;
            g_rpl_st.slots[g_rpl_st.n] = s; g_rpl_st.teams[g_rpl_st.n] = tm; g_rpl_st.n++;
            p = c; if (*p == ',') p++;
        }
    }
    g_rpl_st.t = t; g_rpl_st.dur = dur; g_rpl_st.speed = sp; g_rpl_st.paused = pa; g_rpl_st.slot = sl; g_rpl_st.map = mp; g_rpl_st.have = 1;
    g_rpl_st.at = GetTickCount64();
}

// a replay hub answered within 3 s: only then does anything here act (a live match server never sends a T2RR status)
static int rpl_live(void) {
    return g_rpl_on && g_rpl_st.have && GetTickCount64() - g_rpl_st.at < 3000;
}

static int rpl_has_slot(int s) {
    for (int i = 0; i < g_rpl_st.n; i++) if (g_rpl_st.slots[i] == s) return 1;
    return 0;
}

static const char *rpl_name(int s) {
    for (int i = 0; i < g_rpl_st.n; i++) if (g_rpl_st.slots[i] == s) return g_rpl_st.names[i];
    return "?";
}

// the followed puppet's feet (locator, as icam_centroid reads it); 0 = none
static int rpl_body_pos(int slot, float *o) {
    typedef void *(*fn_proc)(uint64_t);
    typedef const float *(*fn_loc)(void *, float *);
    uint8_t *peer = slot >= 0 && slot < T2R_MAX_PEERS ? t2r_peer((uint32_t)slot) : NULL;
    if (!peer || IsBadReadPtr(peer, 0x68)) return 0;
    uint64_t h = *(uint64_t *)(peer + 0x60);
    if (!h || !peer[4]) return 0;
    uint8_t *proc = ((fn_proc)VMA(0x18000A200))(h);
    if (!proc) return 0;
    float b[16];
    const float *l = ((fn_loc)((uint8_t *)GetModuleHandleW(NULL) + 0x133db30))(proc + 0x100, b);
    if (!l) return 0;
    for (int i = 0; i < 3; i++) if (!(__builtin_fabsf(l[i]) < 100000.0f)) return 0;
    memcpy(o, l, 12);
    return 1;
}

// the followed player's own camera (winmm camera record +0xa9 position, +0xb5 rotation); 0 = none usable
static int rpl_peer_cam(int slot, float *pos, float *q) {
    uint8_t *peer = slot >= 0 && slot < T2R_MAX_PEERS ? t2r_peer((uint32_t)slot) : NULL;
    if (!peer || IsBadReadPtr(peer + 0xa9, 28)) return 0;
    memcpy(pos, peer + 0xa9, 12);
    memcpy(q, peer + 0xb5, 16);
    if (pos[0] == 0.0f && pos[1] == 0.0f && pos[2] == 0.0f) return 0;
    for (int i = 0; i < 3; i++) if (!(__builtin_fabsf(pos[i]) < 100000.0f)) return 0;
    float qn = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    return qn > 0.8f && qn < 1.2f;
}

// the first person view took the followed player's camera
// record as it came in, a new value per State (30 Hz, plus the hub's send jitter), so the whole view stepped while the puppets (netsmooth)
// moved smoothly. The records are now kept with their arrival time and played RPC_DELAY_MS late, interpolated (position lerp, rotation
// nlerp). A jump over 4 m (seek, respawn) starts over; no new record (pause) holds the last one.
#define RPC_N 16
#define RPC_DELAY_MS 70.0
static struct { int slot, n; double t[RPC_N]; float p[RPC_N][3], q[RPC_N][4], raw[7]; } g_rpcam = {.slot = -1};
static double rpc_now(void) {
    LARGE_INTEGER c, f;
    QueryPerformanceCounter(&c); QueryPerformanceFrequency(&f);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
}
static int rpl_peer_cam_smooth(int slot, float *pos, float *q) {
    float cp[3], cq[4];
    if (!rpl_peer_cam(slot, cp, cq)) { g_rpcam.n = 0; return 0; }
    double now = rpc_now();
    if (slot != g_rpcam.slot) { g_rpcam.slot = slot; g_rpcam.n = 0; }
    float raw[7] = {cp[0], cp[1], cp[2], cq[0], cq[1], cq[2], cq[3]};
    if (!g_rpcam.n || memcmp(raw, g_rpcam.raw, sizeof raw)) {
        if (g_rpcam.n) {
            const float *lp = g_rpcam.p[(g_rpcam.n - 1) % RPC_N];
            float d2 = 0; for (int i = 0; i < 3; i++) d2 += (cp[i] - lp[i]) * (cp[i] - lp[i]);
            if (d2 > 16.0f) g_rpcam.n = 0;
        }
        int i = g_rpcam.n % RPC_N;
        g_rpcam.t[i] = now; memcpy(g_rpcam.p[i], cp, 12); memcpy(g_rpcam.q[i], cq, 16);
        g_rpcam.n++;
        memcpy(g_rpcam.raw, raw, sizeof raw);
    }
    int cnt = g_rpcam.n < RPC_N ? g_rpcam.n : RPC_N, a = -1, b = -1;
    double rt = now - RPC_DELAY_MS;
    for (int k = 0; k < cnt; k++) {                            // newest first: a = the newest record at or before rt, b = the one after it
        int idx = (g_rpcam.n - 1 - k) % RPC_N;
        if (g_rpcam.t[idx] <= rt) { a = idx; break; }
        b = idx;
    }
    if (a < 0) a = (g_rpcam.n - cnt) % RPC_N, b = -1;            // all newer than rt (just started): the oldest, held
    float al = 0.0f;
    if (b >= 0 && g_rpcam.t[b] > g_rpcam.t[a]) al = (float)((rt - g_rpcam.t[a]) / (g_rpcam.t[b] - g_rpcam.t[a]));
    if (b < 0 || !(al > 0.0f)) al = 0.0f, b = a;
    if (al > 1.0f) al = 1.0f;
    float dot = 0; for (int i = 0; i < 4; i++) dot += g_rpcam.q[a][i] * g_rpcam.q[b][i];
    float sg = dot < 0 ? -1.0f : 1.0f, qn = 0;
    for (int i = 0; i < 3; i++) pos[i] = g_rpcam.p[a][i] + (g_rpcam.p[b][i] - g_rpcam.p[a][i]) * al;
    for (int i = 0; i < 4; i++) { q[i] = g_rpcam.q[a][i] * (1.0f - al) + g_rpcam.q[b][i] * sg * al; qn += q[i] * q[i]; }
    if (!(qn > 1e-6f)) { memcpy(q, g_rpcam.q[a], 16); return 1; }
    qn = 1.0f / __builtin_sqrtf(qn);
    for (int i = 0; i < 4; i++) q[i] *= qn;
    return 1;
}

// feature_freecam asks: camera position (and in first person the look) for this frame. fw = the free camera's own look (mouse).
// Returns 0 = free flight, 1 = position set (look stays the mouse's), 2 = position and look set.
static int rpl_cam_override(float *p, float *look, const float *fw) {
    if (!rpl_live() || g_rpl_view == 0 || g_rpl_target < 0) return 0;
    if (g_rpl_view == 2) {
        float cp[3], q[4];
        if (!rpl_peer_cam_smooth(g_rpl_target, cp, q)) return 0;
        static const float Z[3] = {0, 0, 1};
        float fz[3];
        q_rot(q, Z, fz);
        float sg = g_fcam_sign ? (float)g_fcam_sign : 1.0f;     // the render camera's look axis sign (fcam_filter), same convention
        for (int i = 0; i < 3; i++) { p[i] = cp[i]; look[i] = fz[i] * sg; }
        return 2;
    }
    float b[3];
    if (!rpl_body_pos(g_rpl_target, b)) {
        float cp[3], q[4];
        if (!rpl_peer_cam(g_rpl_target, cp, q)) return 0;
        memcpy(b, cp, 12);
        b[1] -= 1.5f;
    }
    float tgt[3] = {b[0], b[1] + 1.55f, b[2]};
    for (int i = 0; i < 3; i++) p[i] = tgt[i] - fw[i] * g_rpl_dist;
    return 1;
}

static void rpl_follow_next(int dir) {
    if (!g_rpl_st.n) return;
    int cur = -1;
    for (int i = 0; i < g_rpl_st.n; i++) if (g_rpl_st.slots[i] == g_rpl_target) cur = i;
    int i = cur < 0 ? 0 : (cur + dir + g_rpl_st.n) % g_rpl_st.n;
    g_rpl_target = g_rpl_st.slots[i];
    if (!g_rpl_view) g_rpl_view = 1;
    xlog("replay: following slot %d '%s' (%s)", g_rpl_target, rpl_name(g_rpl_target), g_rpl_view == 2 ? "first person" : "third person");
}

static void feature_replay(void) {
    static int chk_at_frame = -1;
    static uint64_t chk;
    static uint64_t poll_at;
    static int was_in;
    if (chk_at_frame < 0 || g_frame >= chk) {
        chk = g_frame + 120; chk_at_frame = 0;
        FILE *f = exe_side_open("t2r-replay.txt", "r");
        int on = f != NULL;
        if (f) {
            char line[128];
            while (fgets(line, sizeof line, f)) {
                char *e = line + strlen(line);
                while (e > line && (e[-1] == '\n' || e[-1] == '\r' || e[-1] == ' ')) *--e = 0;
                if (!strncmp(line, "host=", 5) && line[5]) snprintf(g_rpl_host, sizeof g_rpl_host, "%s", line + 5);
                else if (!strncmp(line, "port=", 5)) { int p = atoi(line + 5); if (p > 0 && p < 65536) g_rpl_port = (uint16_t)p; }
            }
            fclose(f);
        }
        on |= g_rpl_local_on;
        if (on != g_rpl_on) {
            g_rpl_on = on;
            xlog("replay: %s (hub commands %s:%u; K pause, J/L -5/+5 s (Shift 30 s), [ ] speed, Home restart, Tab follow next, V view, 1-8 follow slot)", on ? "ON" : "off", g_rpl_host, g_rpl_port);
        }
    }
    if (g_rpl_local_on && !g_rpl_on) { g_rpl_on = 1; xlog("replay: ON (local replay, hub commands %s:%u)", g_rpl_host, g_rpl_port); }
    if (!g_rpl_on) { rh_tick(0); return; }
    int in = match_substate() == 6;
    if (in && !was_in) { g_rpl_autostart = 1; g_rpl_view = 0; g_rpl_target = -1; }
    was_in = in;
    uint64_t now = GetTickCount64();
    if (rpl_net()) {
        char b[1024];
        for (int k = 0; k < 8; k++) {
            rpl_sin from; int fl = sizeof from;
            int n = g_rpln.recvfrom(g_rpln.s, b, sizeof b - 1, 0, &from, &fl);
            if (n <= 0) break;
            b[n] = 0;
            if (!strncmp(b, "T2RM", 4)) rh_marks(b);
            else rpl_parse(b);
        }
        if (now >= poll_at) { poll_at = now + 250; rpl_send("status"); }
    }
    if (!in || !rpl_live()) { rh_tick(0); return; }
    {   // spectator guard, every frame whatever the free camera does: cannot die, no input but the camera, the camera comes back
        uint64_t z = 0, only_cam[1] = {fnv64("camera")};
        dc_call(fnv64("set-player-cannot-die"), 0, &z);
        dc_call(fnv64("joypad-disable-all-commands-except"), 1, only_cam);
        if (!g_fcam_on) g_rpl_autostart = 1;
    }
    int sh = fc_key(VK_SHIFT) != 0;
    char cmd[48];
    if (fc_edge('K')) rpl_send("toggle");
    if (fc_edge('J')) { snprintf(cmd, sizeof cmd, "skip %d", sh ? -30 : -5); rpl_send(cmd); }
    if (fc_edge('L')) { snprintf(cmd, sizeof cmd, "skip %d", sh ? 30 : 5); rpl_send(cmd); }
    if (fc_edge(VK_OEM_4)) { snprintf(cmd, sizeof cmd, "speed %g", (g_rpl_st.speed > 0 ? g_rpl_st.speed : 1.0) / 2.0); rpl_send(cmd); }
    if (fc_edge(VK_OEM_6)) { snprintf(cmd, sizeof cmd, "speed %g", (g_rpl_st.speed > 0 ? g_rpl_st.speed : 1.0) * 2.0); rpl_send(cmd); }
    if (fc_edge(VK_HOME)) rpl_send("seek 0");
    if (fc_edge(VK_TAB)) rpl_follow_next(sh ? -1 : 1);
    if (fc_edge('V')) {
        g_rpl_view = (g_rpl_view + 1) % 3;
        if (g_rpl_view && g_rpl_target < 0) rpl_follow_next(1);
        xlog("replay: view %s", (const char *[]){"free", "third person", "first person"}[g_rpl_view]);
    }
    for (int s = 0; s < 8; s++) {
        if (fc_edge('1' + s) && rpl_has_slot(s)) {
            g_rpl_target = s;
            if (!g_rpl_view) g_rpl_view = 1;
            xlog("replay: following slot %d '%s'", s, rpl_name(s));
        }
    }
    // HIDE HUD: H or pad Y / triangle, again to show it
    {   static int py;
        WORD pb = 0; BYTE lt = 0, rt = 0; SHORT lx = 0, ly = 0;
        pad_state(&pb, &lt, &rt, &lx, &ly);
        int y = (pb & 0x8000) != 0, key = fc_edge('H');
        if (key || (y && !py)) {
            g_rpl_hud_off = !g_rpl_hud_off;
            ui_sfx("sfx-cycle");
            xlog("replay: HUD %s (%s)", g_rpl_hud_off ? "HIDDEN" : "shown", key ? "H" : "pad Y");
        }
        py = y;
    }
    rpl_scrub_tick(now);
    if (g_rpl_target >= 0 && g_rpl_st.have && !rpl_has_slot(g_rpl_target) && now - g_rpl_st.at < 1000) {
        xlog("replay: slot %d left the recording - free camera", g_rpl_target);
        g_rpl_target = -1; g_rpl_view = 0;
    }
    rh_tick(1);
}

static void rpl_mmss(double t, char *o, size_t n) {
    int s = (int)(t < 0 ? 0 : t);
    snprintf(o, n, "%d:%02d", s / 60, s % 60);
}

// top-centre timeline (marker_draw_hook; 1280 x 720 HUD space, the afk_draw text calls)
static void replay_draw(void) {
    typedef void (*fn_txt)(...);
    typedef uint64_t (*fn_meas)(const char *, float);
    if (g_rpl_on && match_substate() == 6 && rh_ready()) { rh_leg_text_draw(); return; }
    if (!g_rpl_on || match_substate() != 6) return;
    char a[32], d[32], l1[160], l2[160], bar[80];
    if (!g_rpl_st.have || GetTickCount64() - g_rpl_st.at > 3000) {
        snprintf(l1, sizeof l1, "REPLAY - NO ANSWER FROM THE REPLAY HUB (%s:%u)", g_rpl_host, g_rpl_port);
        l2[0] = 0; bar[0] = 0;
    } else {
        rpl_mmss(g_rpl_st.t, a, sizeof a); rpl_mmss(g_rpl_st.dur, d, sizeof d);
        snprintf(l1, sizeof l1, "REPLAY  %s / %s  x%g%s", a, d, g_rpl_st.speed, g_rpl_st.paused ? "  PAUSED" : "");
        int w = 48, k = g_rpl_st.dur > 0 ? (int)(g_rpl_st.t / g_rpl_st.dur * w + 0.5) : 0;
        if (k > w) k = w;
        bar[0] = '[';
        for (int i = 0; i < w; i++) bar[1 + i] = i < k ? '=' : i == k ? '|' : '-';
        bar[w + 1] = ']'; bar[w + 2] = 0;
        if (g_rpl_view && g_rpl_target >= 0)
            snprintf(l2, sizeof l2, "%s: %s (slot %d)   K pause  J/L -5/+5 s  [ ] speed  Tab next  V view", g_rpl_view == 2 ? "FIRST PERSON" : "FOLLOWING", rpl_name(g_rpl_target), g_rpl_target);
        else
            snprintf(l2, sizeof l2, "FREE CAMERA   K pause  J/L -5/+5 s  [ ] speed  Tab follow  V view  WASD / mouse fly");
    }
    const char *L[3] = {l1, bar, l2};
    const float S[3] = {0.9f, 0.7f, 0.6f}, Y[3] = {14.0f, 36.0f, 54.0f};
    const uint32_t C[3] = {0xFFE1B23Cu, 0xFFDCE6EAu, 0xFFB0B8BCu};
    for (int i = 0; i < 3; i++) {
        if (!L[i][0]) continue;
        uint64_t wh = ((fn_meas)VMA(0x1800051B0))(L[i], S[i]);
        float w; uint32_t lw = (uint32_t)wh; memcpy(&w, &lw, 4);
        if (!(w > 0.0f && w < 1280.0f)) continue;
        ((fn_txt)VMA(0x1800039D0))(fbits(640.0f - w * 0.5f), fbits(Y[i]), fbits(S[i]), (uint64_t)C[i], "%s", L[i]);
    }
}
