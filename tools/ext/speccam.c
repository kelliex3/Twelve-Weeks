// speccam.c - winmm's kill / spectate camera through the render camera hook instead of the engine's debug camera (included before icam_filter).
//
// Bug: while spectating a teammate (or on winmm's kill camera) the Supermarket showed placements that are never visible in play - the low-LOD
// building boxes that overlap most of the map, a second set of trees. winmm drives that camera with debug-set-camera-position/f every frame
// (src/engine/script.cpp CAMERA::SET_CAMERA_POSITION, called from FUN_180039090 with the smoothed pose of the peer's camera record). The engine
// draws a debug camera without the culling of the game camera. The free camera, the intro / menu / execution cameras and the gameplay camera
// replace the RENDER camera (icam_filter, FUN_141477750) and keep the level's visibility (checked in game: 40 free-camera views, no LOD boxes).
//
// Fix: the native is wrapped at its record (rec+8, as rslog does). In a running match (state 6) the pose winmm passes is kept and NOT handed to
// the engine; scm_filter puts it on the render camera instead. The pose expires 150 ms after the last call, so the camera goes back to the
// game's own as soon as winmm stops calling (spectate off, respawn). Outside a match (the menu lock's shrine pose, states 1 / 2) the native
// runs as before. t2r-spec-debugcam.txt next to the exe = the old path (the engine's debug camera), checked every 2 s.
static fn_dccall g_scm_orig;
static volatile float g_scm_pos[3], g_scm_q[4];
static volatile LONG g_scm_seq;          // odd while the main thread writes the pose
static volatile double g_scm_t;          // gsh_now() of the last kept pose (0 = none)
static volatile int g_scm_old;           // 1 = t2r-spec-debugcam.txt: the engine's debug camera as before
static volatile uint32_t g_scm_kept, g_scm_passed, g_scm_bad, g_scm_drawn;
static uint8_t *volatile g_scm_mgr;

static int scm_live(void) {
    double t = g_scm_t;
    return t > 0.0 && gsh_now() - t < 0.15;
}

static void scm_thunk(uint64_t *ret, int argc, uint64_t *argv, uint64_t sec) {
    if (!g_scm_old && g_icam_tramp && match_substate() == 6 && argc >= 1 && argv) {
        const uint8_t *bf = (const uint8_t *)(uintptr_t)argv[0];
        if (bf && !IsBadReadPtr(bf, 0x50) && *(const uint32_t *)bf == 0x7fccccccu && *(const uint32_t *)(bf + 4) == 0x7fccccccu && *(const uint64_t *)(bf + 8) == 0) {
            const float *L = (const float *)(bf + 0x30);           // local locator (no binding = world): pos xyzw, quat xyzw
            float qq = L[4] * L[4] + L[5] * L[5] + L[6] * L[6] + L[7] * L[7];
            int ok = qq > 0.9f && qq < 1.1f;
            for (int i = 0; i < 3; i++) if (!(__builtin_fabsf(L[i]) < 1e5f)) ok = 0;
            uint8_t *m = ok ? icam_manager() : NULL;
            if (m) {
                g_scm_mgr = m;
                InterlockedIncrement(&g_scm_seq);
                for (int i = 0; i < 3; i++) g_scm_pos[i] = L[i];
                for (int i = 0; i < 4; i++) g_scm_q[i] = L[4 + i];
                InterlockedIncrement(&g_scm_seq);
                g_scm_t = gsh_now();
                g_scm_kept++;
                if (ret) *ret = 0;
                return;                                            // the engine's debug camera stays off: the render camera hook shows the pose
            }
            g_scm_bad++;
        } else g_scm_bad++;
    }
    g_scm_passed++;
    g_scm_orig(ret, argc, argv, sec);
}

static void *scm_filter(uint8_t *dst, const float *loc) {
    static float buf[2][32] __attribute__((aligned(16)));
    uint8_t *m = g_scm_mgr;
    int k = !m ? -1 : dst == m + 0x130 ? 0 : dst == m + 0x550 ? 1 : -1;
    if (k < 0 || IsBadReadPtr(loc, 0x80)) return (void *)loc;
    float p[3], q[4];
    for (int tries = 0; ; tries++) {
        LONG s0 = g_scm_seq;
        if (s0 & 1) { if (tries > 64) return (void *)loc; YieldProcessor(); continue; }
        for (int i = 0; i < 3; i++) p[i] = g_scm_pos[i];
        for (int i = 0; i < 4; i++) q[i] = g_scm_q[i];
        if (g_scm_seq == s0) break;
        if (tries > 64) return (void *)loc;
    }
    memcpy(buf[k], loc, sizeof buf[k]);
    for (int i = 0; i < 3; i++) buf[k][i] = p[i];
    for (int i = 0; i < 4; i++) buf[k][4 + i] = q[i];
    if (k == 0) g_scm_drawn++;
    return buf[k];
}

// main thread, every frame (t2r-ext.c tick): installs the wrap once the native table is up, polls the opt-out file, logs the use once per spectate
static void speccam_tick(void) {
    static int tried;
    static uint64_t poll;
    uint64_t now = GetTickCount64();
    if (now - poll >= 2000) {
        poll = now;
        FILE *f = exe_side_open("t2r-spec-debugcam.txt", "r");
        int o = f != NULL;
        if (f) fclose(f);
        if (o != g_scm_old) { g_scm_old = o; xlog("speccam: %s", o ? "OFF (t2r-spec-debugcam.txt): spectate / kill camera on the engine's debug camera" : "on: spectate / kill camera on the render camera"); }
    }
    if (!tried && match_substate() == 6) {
        tried = 1;
        uint8_t *rec = (uint8_t *)((fn_lookup)VMA(0x18000A190))(fnv64("debug-set-camera-position/f"));
        fn_dccall fn = rec ? *(fn_dccall *)(rec + 8) : NULL;
        if (!fn || !is_code((void *)fn) || !g_icam_tramp) {
            xlog("speccam: NOT installed (native record %p, function %p, render camera hook %d) - spectate stays on the debug camera", (void *)rec, (void *)fn, g_icam_tramp != NULL);
            return;
        }
        if (fn != scm_thunk) {
            g_scm_orig = fn;
            DWORD old; VirtualProtect(rec + 8, 8, PAGE_READWRITE, &old);
            *(fn_dccall volatile *)(rec + 8) = scm_thunk;
            VirtualProtect(rec + 8, 8, old, &old);
        }
        xlog("speccam: debug-set-camera-position/f wrapped - in a match its pose goes to the render camera (t2r-spec-debugcam.txt = old path)");
    }
    static int was;
    int live = scm_live();
    if (live != was) {
        was = live;
        xlog("speccam: %s (poses kept %u, passed to the engine %u, refused %u, drawn %u)", live ? "spectate / kill camera on the render camera" : "back to the game camera",
             g_scm_kept, g_scm_passed, g_scm_bad, g_scm_drawn);
    }
}
