// Players walk through their teammates (enemies stay solid: pass_enemy_near). The player's mover (PlayerCollisionOwner, vtable exe+0x2CA41E8) collides with the layers of its filter's mask (bit = the
// engine's Collide::Layer); the other players' bodies are layer 5 (Npc), 6 (AlliedNpc), 26 (SimpleNpc). The engine itself clears those bits in slot 0x1E8
// (exe 0x140B46290) when the player must not touch characters; here they go away in every filter of our own mover:
//   - slot 0x1E8 (the filter's layer setup) and slot 0x128 (exe 0x140B46170, called by the mover on its own copy of the filter before each cast).
// Only our mover: the bodies keep their colliders, so shots, melee hits, grabs and sight lines are unchanged. While we swing in melee the bodies stay solid
// (the engine's attack steps stop at the other body). t2r-solid-players.txt next to the exe: off (bodies block again). Log "pass:".
#define PASS_VT_RVA 0x2CA41E8
#define PASS_SETUP_RVA 0xB46290
#define PASS_CAST_RVA 0xB46170
#define PASS_LAYERS ((1ULL << 5) | (1ULL << 6) | (1ULL << 26) | (1ULL << 41))
typedef void (*fn_pass)(void *, uint8_t *);
static fn_pass g_pass_setup, g_pass_cast;
static volatile int g_pass_on;
static volatile LONG g_pass_n[2], g_pass_cut[2], g_pass_ext[2];
static void pass_cut(int k, uint8_t *flt) {
    if (!g_pass_on || !flt) return;
    InterlockedIncrement(&g_pass_n[k]);
    uint64_t *m = (uint64_t *)flt;                                    // filter: +0 mask, or (byte +0x28 set) a pointer to a shared one with the mask at +0x20
    if (flt[0x28]) {
        InterlockedIncrement(&g_pass_ext[k]);
        uint8_t *sh = *(uint8_t **)flt;
        if (!sh || k) return;                                         // a shared filter is only changed where the engine itself sets it up
        m = (uint64_t *)(sh + 0x20);
    }
    if (*m & PASS_LAYERS) { *m &= ~PASS_LAYERS; InterlockedIncrement(&g_pass_cut[k]); }
}
static void pass_setup_hook(void *self, uint8_t *flt) { g_pass_setup(self, flt); pass_cut(0, flt); }
static void pass_cast_hook(void *self, uint8_t *flt) { g_pass_cast(self, flt); pass_cut(1, flt); }
static int pass_slot(uint8_t *exe, uint32_t off, uint32_t rva, void *fn, fn_pass *orig) {
    void **slot = (void **)(exe + PASS_VT_RVA + off);
    DWORD old;
    if (IsBadReadPtr(slot, 8) || *slot != (void *)(exe + rva)) { hook_fail("pass: the mover's vtable (exe+2ca41e8) differs - not hooked"); return 0; }
    *orig = (fn_pass)*slot;
    if (!VirtualProtect(slot, 8, PAGE_READWRITE, &old)) { hook_fail("pass: vtable slot not writable"); return 0; }
    *slot = fn;
    VirtualProtect(slot, 8, old, &old);
    return 1;
}
// Teammates only (user: "Teammates no longer bump into each other ... to avoid getting stuck in doorways"): the mask has no team, so while an
// ENEMY body is near (XZ < 1.8 m, |dy| < 2 m; back to passing past 2.3 m) the bodies are solid again. Enemies always block; teammates block only
// when an enemy is right there too.
static int pass_enemy_near(int was_near) {
    float mb[16], pb[16];
    const float *mp = player_locator(mb);
    if (!mp) return 0;
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    float r = was_near ? 2.3f : 1.8f;
    for (uint32_t t = 0; t < T2R_MAX_PEERS; t++) {
        if (t == me || same_team(t, me)) continue;
        uint8_t *pt = t2r_peer(t);
        if (!pt || !pt[4]) continue;
        uint64_t h = *(uint64_t *)(pt + 0x60);
        const float *pp = h ? puppet_locator(h, pb) : NULL;
        if (!pp) continue;
        float dx = pp[0] - mp[0], dy = pp[1] - mp[1], dz = pp[2] - mp[2];
        if (dx * dx + dz * dz < r * r && dy > -2.0f && dy < 2.0f) return 1;
    }
    return 0;
}
static void pass_tick(int in_match) {
    static int off = -1, inst, was = -1, nl; static uint64_t at;
    int o = feel_flag("t2r-solid-players.txt", &at, &off, 180);
    if (!inst && in_match) {
        uint8_t *exe = (uint8_t *)GetModuleHandleW(NULL);
        inst = 1;
        if (pass_slot(exe, 0x1E8, PASS_SETUP_RVA, (void *)pass_setup_hook, &g_pass_setup) && pass_slot(exe, 0x128, PASS_CAST_RVA, (void *)pass_cast_hook, &g_pass_cast))
            xlog("pass: players walk through each other (mover slots 1e8 + 128 wrapped)");
    }
    int on = in_match && !o;
    if (on && !(g_t60 & 1)) {
        uint64_t me = SID_PLAYER, r = dc_call(SID_IN_MELEE_ATTACK, 1, &me);
        if (r != ~0ULL && (r & 0xff)) on = 0;
    } else if (on) on = was > 0 || was == -2;
    static int enemy;
    if (on) { enemy = pass_enemy_near(enemy); if (enemy) on = 0; } else enemy = 0;
    g_pass_on = on;
    int st = on ? 1 : enemy ? -2 : 0;
    if (st != was && LOGCAP(nl, 40))
        xlog("pass: other players are %s (setup %ld filters, %ld changed, %ld shared; casts %ld, %ld changed, %ld shared)",
             on ? "passed through (teammates)" : enemy ? "solid (an enemy is near)" : "solid",
             g_pass_n[0], g_pass_cut[0], g_pass_ext[0], g_pass_n[1], g_pass_cut[1], g_pass_ext[1]);
    was = st;
}
