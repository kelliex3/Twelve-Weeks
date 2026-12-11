// Peek shift: when a player aims past a corner with only a sliver showing, enemies draw that player shifted sideways out of cover just
// enough to be visible; the peeker's own screen stays the same. Only while aiming. Included right after camshare.c.
//
// Line of sight works both ways: a ray from a point on our body to the victim's camera is clear exactly when the victim can see that
// point. While we hold a gun we cast PSH_N rays from points across our
// shoulder line (gun-side shoulder -> other shoulder) to the camera of the enemy nearest our crosshair and count the clear ones from the
// gun side: that is how much of our upper body that enemy can see past the corner. When it is less than `need`, we send a sideways
// shift (towards the gun side, out past the corner) of need - shown metres, capped at `max`, on the camera message (camshare.c).
// Every enemy client draws our body moved by that shift (netsmooth.c ns_locator); their hits on it count, since hits are decided by
// the shooter's client. On our own screen nothing moves. Not aiming or no enemy in front: shift 0. (No barrel-check gate: it lagged the shift while the gun came up.)
// t2r-peekshift.txt next to the exe (re-read every 3 s), lines "key value": off 1, need 0.28, max 0.35, up 45 (spring ms, eases out), down 120 (blend ms),
// cone 20 (degrees around the crosshair), range 80 (m), hold 150 (ms the shift stays out after aim comes up).
#define PSH_N 5
static struct { int off; float need, max, up, down, cone, range, hold; } g_pshc = {0, 0.28f, 0.35f, 45.0f, 120.0f, 20.0f, 80.0f, 150.0f};
static struct { float want[3], cur[3], vel[3]; uint64_t ms; int shown; } g_psh_rx[T2R_MAX_PEERS];
static struct { int phase; uint64_t job[PSH_N]; float axis[3], step; uint32_t victim; float dist; uint64_t sent_ms; float sent[3], ready[3]; } g_psh;

static void psh_cfg(void) {
    static uint64_t chk;
    uint64_t now = GetTickCount64();
    if (now < chk) return;
    chk = now + 3000;
    FILE *f = exe_side_open("t2r-peekshift.txt", "r");
    if (!f) return;
    char k[32]; float v;
    while (fscanf(f, "%31s %f", k, &v) == 2) {
        if (!strcmp(k, "off")) g_pshc.off = v != 0.0f;
        else if (!strcmp(k, "need")) g_pshc.need = v < 0.0f ? 0.0f : v > 0.8f ? 0.8f : v;
        else if (!strcmp(k, "max")) g_pshc.max = v < 0.0f ? 0.0f : v > 0.6f ? 0.6f : v;
        else if (!strcmp(k, "up")) g_pshc.up = v < 1.0f ? 1.0f : v;
        else if (!strcmp(k, "down")) g_pshc.down = v < 1.0f ? 1.0f : v;
        else if (!strcmp(k, "cone")) g_pshc.cone = v < 1.0f ? 1.0f : v > 60.0f ? 60.0f : v;
        else if (!strcmp(k, "range")) g_pshc.range = v < 1.0f ? 1.0f : v;
        else if (!strcmp(k, "hold")) g_pshc.hold = v < 0.0f ? 0.0f : v > 3000.0f ? 3000.0f : v;
    }
    fclose(f);
    static float last[8] = {-1};
    float now7[8] = {(float)g_pshc.off, g_pshc.need, g_pshc.max, g_pshc.up, g_pshc.down, g_pshc.cone, g_pshc.range, g_pshc.hold};
    if (memcmp(last, now7, sizeof last)) {
        memcpy(last, now7, sizeof last);
        xlog("peekshift: settings off %d need %.2f m max %.2f m blend up %.0f / down %.0f ms cone %.0f deg range %.0f m hold %.0f ms",
             g_pshc.off, g_pshc.need, g_pshc.max, g_pshc.up, g_pshc.down, g_pshc.cone, g_pshc.range, g_pshc.hold);
    }
}

// The shift is measured all the time we hold a gun (rays every second frame) and kept ready in g_psh.ready; only what we SEND is
// gated by aiming. So the frame aim goes down the ready shift goes out at once (no ray round trip, no wait for the next camera
// message) - otherwise the delay would be aim press -> rays -> next send -> blend.
static void psh_send(const float *v, int force) {   // our shift to send; at once when it moved more than 4 cm (at most 30 times a second) or forced
    memcpy(g_psh_tx, v, 12);
    float dx = v[0] - g_psh.sent[0], dy = v[1] - g_psh.sent[1], dz = v[2] - g_psh.sent[2];
    uint64_t now = GetTickCount64();
    if ((force || dx * dx + dy * dy + dz * dz > 0.04f * 0.04f) && (force || now - g_psh.sent_ms >= 33)) {
        g_psh.sent_ms = now; memcpy(g_psh.sent, v, 12);
        g_camofs_now = 1; camofs_tick();    // this frame, not the next
    }
}

static void psh_tick(void) {
    static const float zero[3] = {0, 0, 0};
    static int aiming;
    psh_cfg();
    if (match_substate() != 6) { g_psh.phase = 0; memset(g_psh.ready, 0, 12); memset(g_psh_tx, 0, 12); aiming = 0; return; }
    uint64_t w = current_weapon();
    int gun = !g_pshc.off && local_hp() > 0.0f && !g_downed && w && w != ~0ULL && base_weapon_is_gun(w);
    // Tap-aim flicker: after aim comes up the shift stays out `hold` ms (150; 700 felt too long) and only then blends back.
    static uint64_t hold_until;
    int held = pad_cmd_on("aim");
    if (gun && held) hold_until = GetTickCount64() + (uint64_t)g_pshc.hold;
    int aim = gun && (held || GetTickCount64() < hold_until);
    if (!gun) hold_until = 0;
    if (aim != aiming) {
        aiming = aim;
        static int nl;
        float r = sqrtf(g_psh.ready[0] * g_psh.ready[0] + g_psh.ready[2] * g_psh.ready[2]);
        if (LOGCAP(nl, 300)) xlog("peekshift: aim %s at %llu ms, shift sent %.2f m", aim ? "down" : "up (after hold)", (unsigned long long)GetTickCount64(), aim ? r : 0.0f);
        psh_send(aim ? g_psh.ready : zero, 1);
    }
    if (g_psh.phase == 1) {                  // read last frame's rays
        g_psh.phase = 0;
        int n = 0;
        for (int k = 0; k < PSH_N; k++) {
            float t = ray_t(g_psh.job[k]);
            int clear = g_psh.job[k] && !g_ray_err && !(t >= 0.0f && t < 0.97f);   // t = hit fraction along the ray (a miss reads < 0 or >= 1)
            if (!clear) break;
            n++;
        }
        float shown = n * g_psh.step, s = n >= PSH_N ? 0.0f : g_pshc.need - shown;
        if (s < 0.0f) s = 0.0f;
        if (s > g_pshc.max) s = g_pshc.max;
        g_psh.ready[0] = g_psh.axis[0] * s; g_psh.ready[1] = 0.0f; g_psh.ready[2] = g_psh.axis[2] * s;
        if (aim) psh_send(g_psh.ready, 0);
        static int lastn = -1, nl; static uint32_t lastv = 999;
        if (aim && (n != lastn || g_psh.victim != lastv) && LOGCAP(nl, 200)) {
            xlog("peekshift: aiming at slot %u (%.1f m): %d/%d shoulder-line points in their sight (%.2f m shown) -> shift %.2f m",
                 g_psh.victim, g_psh.dist, n, PSH_N, shown, s);
            lastn = n; lastv = g_psh.victim;
        }
        return;
    }
    if (!aim) psh_send(zero, 0);
    if (!gun) { memset(g_psh.ready, 0, 12); return; }
    float cp[3], cd[3];
    if (!cam_pos_dir(cp, cd) || !pt_v3_ok(cp, 1e5f)) { memset(g_psh.ready, 0, 12); return; }
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    uint64_t now = GetTickCount64();
    float cosc = cosf(g_pshc.cone * 0.0174533f), best = cosc; int bs = -1; float bdist = 0.0f;
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        if (s == me || !g_camofs[s].ms || now - g_camofs[s].ms > 600 || same_team(me, s)) continue;
        const float *vc = g_camofs[s].p;
        float d[3] = {vc[0] - cp[0], vc[1] - cp[1], vc[2] - cp[2]}, dl = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (dl < 1.0f || dl > g_pshc.range) continue;
        float c = (d[0] * cd[0] + d[1] * cd[1] + d[2] * cd[2]) / dl;
        if (c > best) { best = c; bs = (int)s; bdist = dl; }
    }
    if (bs < 0) { memset(g_psh.ready, 0, 12); if (aim) psh_send(zero, 0); return; }
    float L[3], R[3];
    if (!gx_joint_pos(SID_PLAYER, "l_shoulder", L) || !gx_joint_pos(SID_PLAYER, "r_shoulder", R)) return;
    float dl2 = (cp[0] - L[0]) * (cp[0] - L[0]) + (cp[2] - L[2]) * (cp[2] - L[2]), dr2 = (cp[0] - R[0]) * (cp[0] - R[0]) + (cp[2] - R[2]) * (cp[2] - R[2]);
    const float *G = dr2 <= dl2 ? R : L, *O = dr2 <= dl2 ? L : R;     // gun side = the shoulder the camera sits over
    float ax[3] = {G[0] - O[0], 0.0f, G[2] - O[2]}, al = sqrtf(ax[0] * ax[0] + ax[2] * ax[2]);
    if (al < 0.15f || al > 0.8f) return;
    g_psh.axis[0] = ax[0] / al; g_psh.axis[1] = 0.0f; g_psh.axis[2] = ax[2] / al;
    g_psh.step = al / (PSH_N - 1);
    const float *vc = g_camofs[bs].p;
    int ok = 1;
    for (int k = 0; k < PSH_N; k++) {
        float f = (float)k / (PSH_N - 1), P[3] = {G[0] + (O[0] - G[0]) * f, G[1] + (O[1] - G[1]) * f, G[2] + (O[2] - G[2]) * f};
        g_psh.job[k] = world_ray_kick_m(P, vc, 0, 0x207);
        if (!g_psh.job[k]) ok = 0;
    }
    if (!ok) return;                         // keep the last shift; try again next frame
    g_psh.victim = (uint32_t)bs; g_psh.dist = bdist; g_psh.phase = 1;
}

static void psh_recv(uint32_t from, const uint8_t *buf, uint64_t len) {
    if (from >= T2R_MAX_PEERS || len < 36) return;
    float v[3];
    memcpy(v, buf + 24, 12);
    if (!pt_v3_ok(v, 1.0f) || v[0] * v[0] + v[1] * v[1] + v[2] * v[2] > 0.6f * 0.6f) return;
    float ow = g_psh_rx[from].want[0] * g_psh_rx[from].want[0] + g_psh_rx[from].want[2] * g_psh_rx[from].want[2], nw = v[0] * v[0] + v[2] * v[2];
    if ((ow < 0.0001f) != (nw < 0.0001f)) { static int nl; if (LOGCAP(nl, 300)) xlog("peekshift: slot %u shift %.2f m received at %llu ms", from, sqrtf(nw), (unsigned long long)GetTickCount64()); }
    memcpy(g_psh_rx[from].want, v, 12);
    g_psh_rx[from].ms = GetTickCount64();
}

// netsmooth.c ns_locator: the offset to add to a remote player's placement this frame (blended; enemies only). 1 = non-zero.
static int psh_offset(uint32_t slot, float *out, double dt_ms) {
    if (slot >= T2R_MAX_PEERS) return 0;
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    float want[3] = {0, 0, 0};
    if (!g_pshc.off && g_psh_rx[slot].ms && GetTickCount64() - g_psh_rx[slot].ms < 500 && match_substate() == 6 && !same_team(me, slot))
        memcpy(want, g_psh_rx[slot].want, 12);
    float *c = g_psh_rx[slot].cur;
    float wl = want[0] * want[0] + want[2] * want[2], cl = c[0] * c[0] + c[2] * c[2];
    float *vl = g_psh_rx[slot].vel;
    if (wl > cl + 1e-6f && dt_ms > 0.0) {
        // going out: critically damped spring (an instant jump out looked abrupt) - starts slow,
        // eases in, no overshoot; `up` = its time constant (half way at ~1.7x, settled at ~5x)
        float w = 1.0f / g_pshc.up, h = (float)(dt_ms > 50.0 ? 50.0 : dt_ms);
        for (int i = 0; i < 3; i++) {
            float acc = w * w * (want[i] - c[i]) - 2.0f * w * vl[i];
            vl[i] += acc * h; c[i] += vl[i] * h;
        }
        float nl2 = c[0] * c[0] + c[2] * c[2];
        if (nl2 > wl) { memcpy(c, want, 12); memset(vl, 0, 12); }
    } else {
        // going back: plain exponential ease
        float a = dt_ms <= 0.0 ? 0.0f : (float)(1.0 - exp(-dt_ms / g_pshc.down));
        for (int i = 0; i < 3; i++) c[i] += (want[i] - c[i]) * a;
        memset(vl, 0, 12);
    }
    int shown = sqrtf(c[0] * c[0] + c[2] * c[2]) > 0.01f;
    if (shown != g_psh_rx[slot].shown) {
        static int nl;
        if (LOGCAP(nl, 200)) xlog("peekshift: slot %u drawn %s (want %.2f m) at %llu ms", slot, shown ? "shifted" : "back in place", sqrtf(wl), (unsigned long long)GetTickCount64());
        g_psh_rx[slot].shown = shown;
    }
    if (!shown) return 0;
    memcpy(out, c, 12);
    return 1;
}
