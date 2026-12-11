// Camera share (a barrel check that blocks the shot while both players clearly see each other is wrong). Every player sends its camera
// position (MSG_CAMOFS 0x9F: 3 x f32 world position) 10 times a second while alive in a match. winmm's barrel check (barrel-check.cpp) asks
// t2r_peer_cam(aimed point) for the camera of the player at the aimed point: the shot goes when THAT camera sees our head, gun-side shoulder
// or chest. Doorway with both in view: both shoot. Hugging a corner with only the gun out: their camera sees no body, blocked. No fresh
// camera for the target (older client, packet lost > 600 ms) = 0, the barrel check's own rays.
// (Was a 3 x int8 offset from the sender's body, added to the receiver's md_loc(slot) - that reads a remote player's body as a
// fixed point (A saw B at 65.22 2.65 434.24 the whole match while B moved), so the aimed point never matched. Absolute position now.
// 4v4: the message also carries the sender's own body position (its own
// player_locator is live), and the lookup takes the player whose BODY holds the aimed point - not the nearest camera, which in a 4v4 can be a
// teammate's or another enemy's standing next to the target.
#define MSG_CAMOFS 0x9F                // peer msg (ours): [f32 cam x, y, z, f32 body x, y, z] world positions [+ f32 peek shift x, y, z]
static const float *player_locator(float *buf);
static struct { float p[3], b[3]; uint64_t ms; } g_camofs[T2R_MAX_PEERS];
static void psh_recv(uint32_t from, const uint8_t *buf, uint64_t len);
static float g_psh_tx[3];               // our peek shift (world metres), sent with the camera (peekshift.c)
static int g_camofs_now;                // 1 = send at once (the peek shift changed)

static void camofs_recv(uint32_t from, const uint8_t *buf, uint64_t len) {
    if (from >= T2R_MAX_PEERS || len < 24) return;
    float p[6];
    memcpy(p, buf, 24);
    if (!pt_v3_ok(p, 1e5f) || !pt_v3_ok(p + 3, 1e5f)) return;
    memcpy(g_camofs[from].p, p, 12);
    memcpy(g_camofs[from].b, p + 3, 12);
    g_camofs[from].ms = GetTickCount64();
    psh_recv(from, buf, len);
    static int nl; if (LOGCAP(nl, 8)) xlog("camshare: slot %u camera at (%.2f %.2f %.2f)", from, p[0], p[1], p[2]);
}

static void camofs_tick(void) {
    static uint64_t next;
    if (g_camofs_now) { g_camofs_now = 0; next = 0; }
    if (match_substate() != 6 || !g_send_tramp) return;
    uint64_t now = GetTickCount64();
    if (now < next) return;
    next = now + 100;
    if (local_hp() <= 0.0f) return;
    float m[9], cd[3], lb[16];
    const float *l = player_locator(lb);
    if (!l || !pt_v3_ok(l, 1e5f) || !cam_pos_dir(m, cd) || !pt_v3_ok(m, 1e5f)) return;
    m[3] = l[0]; m[4] = l[1]; m[5] = l[2];
    memcpy(m + 6, g_psh_tx, 12);            // peek shift (older receivers read the first 24 bytes only)
    g_send_tramp(MSG_CAMOFS, (uint8_t *)m, 36, 0xff);
    float *cp = m;
    static int nl; if (LOGCAP(nl, 4)) xlog("camshare: sent our camera (%.2f %.2f %.2f)", cp[0], cp[1], cp[2]);
}

// winmm (barrel check, game thread): the camera of the other player whose body holds the aimed point (horizontal 1.0 m, -0.4..2.3 m over the
// body locator; the nearest such body), fresh within 600 ms. Returns slot + 1, or 0 (no such player / no fresh camera = the old rays).
__declspec(dllexport) int t2r_peer_cam(const float *aim, float *out) {
    static uint64_t lg; static int nl;
    uint64_t now = GetTickCount64();
    int dbg = now - lg > 1000 && LOGCAP(nl, 40);
    if (dbg) lg = now;
    if (!aim || !out || match_substate() != 6) return 0;
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    int best = -1; float bd = 1.0f;
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        if (s == me || !g_camofs[s].ms || now - g_camofs[s].ms > 600) continue;
        const float *c = g_camofs[s].b;
        float dx = aim[0] - c[0], dy = aim[1] - c[1], dz = aim[2] - c[2], d2 = dx * dx + dz * dz;
        if (dbg) xlog("camshare: lookup slot %u body (%.2f %.2f %.2f) aim (%.2f %.2f %.2f) -> flat %.2f m, up %.2f m", s, c[0], c[1], c[2], aim[0], aim[1], aim[2], __builtin_sqrtf(d2), dy);
        if (dy < -0.4f || dy > 2.3f || d2 >= bd) continue;
        bd = d2; best = (int)s;
    }
    if (best < 0) return 0;
    memcpy(out, g_camofs[best].p, 12);
    return best + 1;
}
