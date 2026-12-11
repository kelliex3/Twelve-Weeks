// ---------------------------------------------------------------- team location callouts
// TLOU2's own location lines, played where the levels say they apply. vox_loc.h (tools/features/loc_vox.py gen) holds:
//  - the stock location takes as our own vox-info records (dc_data_patches.patch_vox_loc): SEEN "By the truck!" (no pronoun),
//    GONEF "She went behind the truck!", GONEN "They went behind the truck!" (male target: "they" is the neutral form),
//    HIM, WLF only: "There he is!" / "He's over there!" / "That's him!" / "I just saw him!" (said before a SEEN line, two whole lines)
//  - the location volumes of each map: the TLOU2 levels' own rgn-vox-loc regions (the regions the SP vox rules read), per MF_MAPS index.
// What it does:
//  1. our mark line (winmm kind 1, vox_send_hook): when the enemy we just marked stands in a location volume (or well above / below us),
//     the mark line becomes a SEEN line of that word ("Behind that counter!"); WLF + male target, 1 in 3: "There he is!" first.
//  2. lost sight: an enemy marked on our screen that we saw and then lost for 1.5 s, now in another place: "She went into the house!" /
//     "They went into the house!" / "She went that way!" (the teammate nearest to that enemy calls; 10 s per speaker, 6 s after a teammate's).
//  3. receiving: a teammate's / enemy's location line is re-picked for the faction / gender / voice this client shows the speaker in
//     (same family, word and position), like the team lines.
// The lines travel as any team line (peer msg 10, winmm kind 1 = heard by everybody in range). t2r-no-locvox.txt next to the exe = off.
// Log lines "locvox:".
#include "vox_loc.h"
_Static_assert(sizeof VXL_FAM == VXL_N && sizeof VXL_WORD == VXL_N && sizeof VXL_K == VXL_N && sizeof VXL_FGV == VXL_N &&
               sizeof VXL_DUR / sizeof *VXL_DUR == VXL_N && sizeof VXL_LINES / sizeof *VXL_LINES == VXL_N, "vox_loc.h: tables of different lengths (rerun loc_vox.py gen)");
_Static_assert(__builtin_offsetof(__typeof__(VXL_LANGS[0]), name) == 0, "vx_lang_index: the language name must be the first member");
#define LV_ABOVE 2.5f            // m: a target this far above / below the speaker = "Up there!" / "Down there!" when no volume says more
#define LV_STAIRS 1.2f           // m: a target in a stairs volume this far above / below = up / down (stairs has no "seen" line of its own)
#define LV_NEAR 1.5f             // m: a specific volume (an object) counts this far out ("by the truck", not only inside it)
#define LV_LOST_MS 1500          // ms out of sight before the lost-sight call
#define LV_LOST_MAX_MS 4000      // ... and no later (the enemy has long moved on)
#define LV_GONE_CD_MS 10000      // our lost-sight calls at least this far apart
#define LV_HEARD_MS 6000         // no lost-sight call this long after a teammate's location line
#define LV_HIM_GAP_MS 150        // "There he is!" ... "By the truck!"
#define LV_SEEN_PCT 100          // a mark with a location word: this share of marks uses the location line (if it can play a location
                                 // callout, it should; was 70; the generic fallback = the plain mark pool)
#define LV_SAME_WORD_MS 4000     // the same word again within this long: the plain mark line (was 8 s)
#define LV_GRASS_H 0.3f          // m: the static-world ray (0x207, stops on tall grass) ends this far above the shot ray (0x1b07, passes it) = in tall grass
static struct {
    int off;
    uint64_t flag_at;
    int8_t last_word; uint64_t last_word_ms;                 // the word of our last location line (no "By the truck!" three times running)
    uint64_t heard_ms, gone_ms;                              // a teammate's location line heard / our last lost-sight call
    struct { int16_t j; uint64_t due; } chain;               // the SEEN line after "There he is!"
    uint64_t mark_ms; uint32_t mark_slot;                    // our own last mark (mark_local_hook)
    uint64_t seen_ms[T2R_MAX_PEERS];                         // last time each enemy was in our sight (mark_vis_ms)
    float seen_pos[T2R_MAX_PEERS][3];
    int8_t seen_word[T2R_MAX_PEERS];
    uint64_t gr_job[T2R_MAX_PEERS][2], gr_ms[T2R_MAX_PEERS];  // tall-grass probe per enemy: the two rays in flight, last time found in tall grass
    uint64_t gr_frame[T2R_MAX_PEERS]; float gr_feet[T2R_MAX_PEERS];   // the frame the rays went out, the enemy's feet height then
    int gr_nlog;
    uint8_t called[T2R_MAX_PEERS];                           // the lost-sight call for this sighting is done
    int16_t lastk[VXL_NFAM][VXL_NWORD];                      // last position picked per family + word (never twice in a row)
    int nlog;
} g_lv = {.last_word = -1};
static uint64_t mark_vis_ms(uint32_t slot);                  // the mark line-of-sight tick (defined with mark_vis_tick)
static int lv_on(void) {
    if (feel_flag("t2r-no-locvox.txt", &g_lv.flag_at, &g_lv.off, 120)) return 0;
    return !g_vx_off;
}
// the active voice language has a stream for record i (else `say` would play the English one: never used)
static int lv_avail(int i) {
    static int logged;
    int k = VX_LANG_INDEX(VXL_LANGS, "vox_loc.h (location callouts)", &logged);
    return k < 0 || VXL_LANGS[k].tab[i];
}
static int lv_map(void) {
    uint8_t *lc = lobby_obj();
    if (!lc || IsBadReadPtr(lc + 0x18, 1)) return -1;
    int m = lc[0x18];
    return m >= 0 && m < (int)(sizeof VXL_MAP / sizeof *VXL_MAP) ? m : -1;
}
static int lv_in_reg(const vxl_reg_t *r, const float *p, float grow) {
    for (int t = 0; t < 3; t++) if (p[t] < r->lo[t] - grow - 2.0f || p[t] > r->hi[t] + grow + 2.0f) return 0;   // (a quick reject only: a tilted face grown along its normal can reach past the box + grow)
    for (int s = 0; s < r->nsub; s++) {
        const vxl_sub_t *sb = &VXL_SUB[r->sub0 + s];
        int in = 1;
        for (int f = 0; f < sb->nface && in; f++) {
            const float *fc = VXL_FACE[sb->face0 + f];
            if (fc[0] * p[0] + fc[1] * p[1] + fc[2] * p[2] > fc[3] + grow) in = 0;
        }
        if (in) return 1;
    }
    return 0;
}
// the location word at a point (chest height): the smallest specific region holding it (or within LV_NEAR m), else the deepest general
// region (general-3 > -2 > -1 > general); max_tier 3 = ignore the plain "general" areas ("Outside!" is too vague for a mark). -1 = none.
static int lv_locate(const float *p, int max_tier) {
    int m = lv_map();
    if (m < 0) return -1;
    int best = -1, bspec = 0, btier = 9;
    float bsize = 0.0f;
    for (int i = VXL_MAP[m][0]; i < VXL_MAP[m][0] + VXL_MAP[m][1]; i++) {
        const vxl_reg_t *r = &VXL_REG[i];
        if (r->tier > max_tier || !lv_in_reg(r, p, r->spec ? LV_NEAR : 0.0f)) continue;
        int better = best < 0 || (r->spec && !bspec) || (r->spec == bspec && (r->spec ? r->size < bsize : r->tier < btier || (r->tier == btier && r->size < bsize)));
        if (better) { best = i; bspec = r->spec; btier = r->tier; bsize = r->size; }
    }
    return best < 0 ? -1 : VXL_REG[best].word;
}
// Grass callout: there is a tall-grass collision layer, so a player prone or crouched in tall grass can be detected and called out. No map has a grass location volume, so the stock "In the grass!" / "She went into the grass!"
// takes (loc_vox.py RELATIVE word grass) are picked from a probe instead: two straight-down rays at the enemy (its own body ignored) from 1.4 m above
// its feet - 0x207 (static world, stops on the kind-3 tall-grass collision ~0.45 m up) and 0x1b07 (the shot mask, passes grass): the first ending
// LV_GRASS_H higher = tall grass. Every 250 ms per enemy in sight / just lost; a table or roof stops both rays at the same height (no grass).
// (An earlier version gave no grass call at all - the results were read 250 ms after the kick; a ray job is answered on the NEXT frame only, as every
// other ray here reads it. Now: kicked in the 250 ms tick, read by lv_grass_read on the first later frame.)
static void lv_grass_read(void) {
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        if (!g_lv.gr_job[s][0] && !g_lv.gr_job[s][1]) continue;
        if (g_frame <= g_lv.gr_frame[s]) continue;
        float top = g_lv.gr_feet[s] + 1.4f, len = 1.7f;
        float t0 = ray_t(g_lv.gr_job[s][0]), t1 = ray_t(g_lv.gr_job[s][1]);
        g_lv.gr_job[s][0] = g_lv.gr_job[s][1] = 0;
        float h0 = t0 >= 0.0f && t0 < 0.999f ? top - t0 * len : -1e9f, h1 = t1 >= 0.0f && t1 < 0.999f ? top - t1 * len : -1e9f;
        int grass = h0 > -1e8f && h0 - h1 > LV_GRASS_H && h0 > g_lv.gr_feet[s] + 0.15f;
        if (LOGCAP(g_lv.gr_nlog, 40)) xlog("locvox: grass probe slot %u: t 0x207 %.3f, 0x1b07 %.3f -> top %.2f / ground %.2f m over its feet%s", s, (double)t0, (double)t1,
                                          (double)(h0 > -1e8f ? h0 - g_lv.gr_feet[s] : -9.0f), (double)(h1 > -1e8f ? h1 - g_lv.gr_feet[s] : -9.0f), grass ? " = TALL GRASS" : "");
        if (grass) {
            if (!g_lv.gr_ms[s] || GetTickCount64() - g_lv.gr_ms[s] > 3000) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: slot %u in tall grass (grass top %.2f m over its feet)", s, (double)(h0 - g_lv.gr_feet[s])); }
            g_lv.gr_ms[s] = GetTickCount64();
        }
    }
}
static void lv_grass_probe(uint32_t s, const float *p) {
    uint8_t *pe = t2r_peer(s);
    uint64_t h = pe ? *(uint64_t *)(pe + 0x60) : 0;
    if (!h || g_lv.gr_job[s][0] || g_lv.gr_job[s][1]) return;
    float feet = p[1] - 1.0f, top = feet + 1.4f, len = 1.7f;
    float a[3] = {p[0], top, p[2]}, z[3] = {p[0], top - len, p[2]};
    g_lv.gr_feet[s] = feet; g_lv.gr_frame[s] = g_frame;
    g_lv.gr_job[s][0] = world_ray_kick_m(a, z, h, 0x207);
    g_lv.gr_job[s][1] = world_ray_kick_m(a, z, h, 0x1b07);
}
static int lv_in_grass(uint32_t s) { return s < T2R_MAX_PEERS && g_lv.gr_ms[s] && GetTickCount64() - g_lv.gr_ms[s] < 700; }
// the grass word wins over up / down there, the general areas and no word; a specific object ("Behind that counter!") keeps its word
static int lv_grass_word(uint32_t s, int w, const float *p) {
#ifdef VXL_W_GRASS
    if (!lv_in_grass(s)) return w;
    if (w >= 0 && w != VXL_W_ABV && w != VXL_W_BLW && w != VXL_W_AWAY) {
        int sp = lv_locate(p, 3); (void)sp;
        int m = lv_map();
        if (m >= 0) for (int i = VXL_MAP[m][0]; i < VXL_MAP[m][0] + VXL_MAP[m][1]; i++) if (VXL_REG[i].word == w && VXL_REG[i].spec && lv_in_reg(&VXL_REG[i], p, LV_NEAR)) return w;
    }
    return VXL_W_GRASS;
#else
    (void)s; (void)p; return w;
#endif
}
// a word for a target at p seen from me (dy = target height - ours): stairs -> up / down; nothing found + well above / below -> up / down there
static int lv_word_for(const float *p, float dy, int max_tier, int gone) {
    int w = lv_locate(p, max_tier);
    if (w == VXL_W_STAIRS) w = dy > LV_STAIRS ? (gone ? VXL_W_STAIRS : VXL_W_ABV) : dy < -LV_STAIRS ? VXL_W_BLW : -1;   // ("She went upstairs!" only upward)
    if (w < 0 && dy > LV_ABOVE) w = VXL_W_ABV;
    if (w < 0 && dy < -LV_ABOVE) w = VXL_W_BLW;
    return w;
}
// one record of family + word in our own voice (faction / gender / voice); -1 = none (no takes, none in the voice language)
static int lv_pick(int fac, int fem, int v, int fam, int w) {
    if ((fac != 0 && fac != 1) || fem < 0 || fem > 1 || v < 0 || v > 3 || w < 0 || w >= VXL_NWORD) return -1;
    int first = VXL_RANGE[fac][fem][v][fam][w][0], n = VXL_RANGE[fac][fem][v][fam][w][1];
    if (n <= 0) return -1;
    int cand[16], nc = 0;
    for (int k = 0; k < n && nc < 16; k++) if ((n == 1 || k != g_lv.lastk[fam][w]) && lv_avail(first + k)) cand[nc++] = k;
    if (!nc) return -1;
    int k = cand[t2r_rand() % (uint32_t)nc];
    g_lv.lastk[fam][w] = (int16_t)k;
    return first + k;
}
static void lv_say(int j, const char *why) {      // one of OUR location lines now (kind 1: everybody in range hears it, like the marks)
    typedef void (*fn_play)(uint64_t, uint32_t, uint64_t);
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    if (j < 0 || j >= VXL_N || me >= T2R_MAX_PEERS) return;
    g_vx_last_ms = GetTickCount64();
    g_vx_own = 1;
    ((fn_play)VMA(0x18004B800))(1, me, VXL_LINES[j]);
    g_vx_own = 0;                                 // (vox_send_hook noted it: the voice is busy for VXL_DUR, lv_dur)
    if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: %s -> %s '%s' record %d", why, VXL_FAM[j] == VXL_F_HIM ? "lead-in" : VXL_FAM[j] == VXL_F_SEEN ? "seen" : "lost", VXL_WORDS[VXL_WORD[j]], j);
}
// enemy slot s: chest position (and its puppet present + alive); 0 = unknown
static int lv_enemy_pos(uint32_t s, float *out) {
    uint8_t *pe = t2r_peer(s);
    uint64_t h = pe ? *(uint64_t *)(pe + 0x60) : 0;
    float b[16];
    const float *l = h && pe[4] && !pe[5] ? puppet_locator(h, b) : NULL;
    if (!l) return 0;
    out[0] = l[0]; out[1] = l[1] + 1.0f; out[2] = l[2];
    return 1;
}
static void lv_mark_note(uint32_t slot) { g_lv.mark_slot = slot; g_lv.mark_ms = GetTickCount64(); }   // mark_local_hook: we marked this enemy
// vox_send_hook, our winmm mark line: a location line instead, or 0 = keep the mark pool. grass_only (we are UNDETECTED; the quiet pool
// swallowed every grass call): only the grass line passes, and the hook sends it to our team only)
static int64_t lv_mark_line(int fac, int fem, int v, int grass_only) {
    uint64_t now = GetTickCount64();
    if (!lv_on() || now - g_lv.mark_ms > 1500 || g_lv.mark_slot >= T2R_MAX_PEERS) return 0;
    float p[3], mb[16];
    const float *mp = player_locator(mb);
    if (!mp || !lv_enemy_pos(g_lv.mark_slot, p)) return 0;
    int w = lv_grass_word(g_lv.mark_slot, lv_word_for(p, p[1] - 1.0f - mp[1], 3, 0), p);
    if (w < 0) return 0;
#ifdef VXL_W_GRASS
    if (grass_only && w != VXL_W_GRASS) return 0;
#else
    if (grass_only) return 0;
#endif
    if ((int)(t2r_rand() % 100u) >= LV_SEEN_PCT) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: mark of slot %u at '%s': the plain mark line this time", g_lv.mark_slot, VXL_WORDS[w]); return 0; }
    if (w == g_lv.last_word && now - g_lv.last_word_ms < LV_SAME_WORD_MS) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: mark at '%s' again within 4 s - the plain mark line", VXL_WORDS[w]); return 0; }
    int j = lv_pick(fac, fem, v, VXL_F_SEEN, w);
    if (j < 0) return 0;
    g_lv.last_word = (int8_t)w; g_lv.last_word_ms = now;
    int male = !slot_female(g_lv.mark_slot);
    if (fac == 1 && male && t2r_rand() % 3u == 0) {          // WLF, a male target: "There he is!" ... "By the truck!"
        int h = lv_pick(fac, fem, v, VXL_F_HIM, VXL_W_AWAY);
        if (h >= 0) {
            g_lv.chain.j = (int16_t)j; g_lv.chain.due = now + VXL_DUR[h] + LV_HIM_GAP_MS;
            if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: mark of slot %u (male) at '%s': lead-in record %d, the location line in %u ms", g_lv.mark_slot, VXL_WORDS[w], h, VXL_DUR[h] + LV_HIM_GAP_MS);
            return (int64_t)VXL_LINES[h];
        }
    }
    if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: mark of slot %u (%s) at '%s' -> record %d", g_lv.mark_slot, male ? "male" : "female", VXL_WORDS[w], j);
    return (int64_t)VXL_LINES[j];
}
static int lv_index(int64_t line) {
    for (int i = 0; i < VXL_N; i++) if ((int64_t)VXL_LINES[i] == line) return i;
    return -1;
}
static int lv_dur(int64_t line) { int i = lv_index(line); return i < 0 ? 0 : VXL_DUR[i]; }
// vox_recv_hook: a location line from another slot. 1 = handled (played re-picked, or dropped), 0 = not ours
static int lv_recv(uint32_t slot, int64_t line) {
    int i = lv_index(line);
    if (i < 0) return 0;
    int rf = VXL_FGV[i] >> 3, rg = VXL_FGV[i] >> 2 & 1, rv = VXL_FGV[i] & 3, fam = VXL_FAM[i], w = VXL_WORD[i];
    int fac = vx_recv_fac(slot, rf), team2, idx = fl_core_shown(&g_fl, slot, &team2);
    int voice = idx >= 0 && idx < FL_N ? vx_voice_of_body((int)slot, fac, idx) : rv;
    int fem = idx >= 0 ? idx_is_female(idx) : rg;
    if (is_teammate(slot)) g_lv.heard_ms = GetTickCount64();
    if (fac != 0 && fac != 1) fac = rf;
    if (fam == VXL_F_HIM && fac != 1) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: slot %u lead-in dropped (shown as a Seraphite: no 'he' line)", slot); return 1; }
    if (fam != VXL_F_HIM && VXL_RANGE[fac][fem][voice][fam][w][1] <= 0 && fam != VXL_F_SEEN) fam = VXL_F_SEEN;   // no lost-sight take for the word here: the seen one
    int first = VXL_RANGE[fac][fem][voice][fam][w][0], n = VXL_RANGE[fac][fem][voice][fam][w][1];
    if (n <= 0) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: slot %u '%s' has no take in the voice shown here - silent", slot, VXL_WORDS[w]); return 1; }
    int j = -1;
    for (int d = 0; d < n && j < 0; d++) { int c = first + (VXL_K[i] + d) % n; if (lv_avail(c)) j = c; }
    if (j < 0) return 1;
    if (j != i && LOGCAP(g_lv.nlog, 60)) xlog("locvox: slot %u record %d -> %d (faction %d%s voice %c)", slot, i, j, fac, fem ? " female" : "", 'a' + voice);
    g_vox_tramp((uint8_t)slot, (int64_t)VXL_LINES[j]);
    return 1;
}
// the alive teammate (us included) nearest to p: only that one makes the lost-sight call
static int lv_nearest_is_me(const float *p, const float *mp) {
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    float dx = p[0] - mp[0], dz = p[2] - mp[2], mine = dx * dx + dz * dz;
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        if (s == me || !is_teammate(s)) continue;
        uint8_t *pe = t2r_peer(s);
        uint64_t h = pe ? *(uint64_t *)(pe + 0x60) : 0;
        float b[16];
        const float *l = h && pe[4] && !pe[5] ? puppet_locator(h, b) : NULL;
        if (!l) continue;
        float ex = p[0] - l[0], ez = p[2] - l[2];
        if (ex * ex + ez * ez < mine) return 0;
    }
    return 1;
}
static void lv_tick(void) {
    uint64_t now = GetTickCount64();
    if (g_lv.chain.due && now >= g_lv.chain.due) {
        g_lv.chain.due = 0;
        if (match_substate() == 6 && !g_downed && local_hp() > 0.0f) lv_say(g_lv.chain.j, "after the lead-in");
    }
    lv_grass_read();                                // (ray answers: the frame after the kick)
    static uint64_t nxt;
    if (now < nxt) return;
    nxt = now + 250;
    if (match_substate() != 6 || !lv_on()) { memset(g_lv.seen_ms, 0, sizeof g_lv.seen_ms); return; }
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    int fac = vx_own_fac();
    float mb[16];
    const float *mp = player_locator(mb);
    int quiet = g_downed || local_hp() <= 0.0f || now < g_int_quiet_until || (g_exec_until && g_t60 < g_exec_until);
    for (uint32_t s = 0; s < T2R_MAX_PEERS; s++) {
        uint8_t *pe = t2r_peer(s);
        float p[3];
        if (s == me || is_teammate(s) || !pe || !pe[0x9fc] || !mp || !lv_enemy_pos(s, p)) { g_lv.seen_ms[s] = 0; continue; }
        uint64_t vis = mark_vis_ms(s);
        if ((vis && now - vis < 3000) || (g_lv.mark_slot == s && now - g_lv.mark_ms < 3000)) lv_grass_probe(s, p);   // (in sight / marked / just lost)
        if (vis && now - vis < 400) {               // in sight now: remember where
            if (!g_lv.seen_ms[s] || now - g_lv.seen_ms[s] > 1000 || g_lv.called[s]) g_lv.seen_word[s] = (int8_t)lv_grass_word(s, lv_word_for(p, p[1] - 1.0f - mp[1], 4, 1), p);
            g_lv.seen_ms[s] = now; g_lv.called[s] = 0;
            memcpy(g_lv.seen_pos[s], p, sizeof p);
            continue;
        }
        if (!g_lv.seen_ms[s] || g_lv.called[s] || now - g_lv.seen_ms[s] < LV_LOST_MS || now - g_lv.seen_ms[s] > LV_LOST_MAX_MS) continue;
        g_lv.called[s] = 1;                         // one decision per sighting
        if (quiet || (fac != 0 && fac != 1)) continue;
        float dx = p[0] - g_lv.seen_pos[s][0], dz = p[2] - g_lv.seen_pos[s][2], moved = __builtin_sqrtf(dx * dx + dz * dz);
        int w = lv_grass_word(s, lv_word_for(p, p[1] - 1.0f - mp[1], 4, 1), p);
        if (w >= 0 && w == g_lv.seen_word[s] && moved < 3.0f) w = -1;      // still where we saw it: nothing to tell
        if (w < 0 && moved >= 5.0f) w = VXL_W_AWAY;                          // moved, no place word: "She went that way!"
        if (w < 0) continue;
        const char *why = now - g_lv.gone_ms < LV_GONE_CD_MS ? "our cooldown" : now - g_lv.heard_ms < LV_HEARD_MS ? "a teammate just called a place" :
                          now - g_vx_last_ms < VX_GAP_MS || g_vx_busy_until > now ? "a voice is busy" : !lv_nearest_is_me(p, mp) ? "a teammate is nearer" : NULL;
        if (why) { if (LOGCAP(g_lv.nlog, 60)) xlog("locvox: lost sight of slot %u ('%s', moved %.1f m) - no call: %s", s, VXL_WORDS[w], (double)moved, why); continue; }
        int fem = own_female() ? 1 : 0, v = vx_own_voice(), tf = slot_female(s);
        int j = lv_pick(fac, fem, v, tf ? VXL_F_GONEF : VXL_F_GONEN, w);
        if (j < 0 && w != VXL_W_AWAY) j = lv_pick(fac, fem, v, VXL_F_SEEN, w);   // (desk, counter ...: no lost-sight take; "Behind that counter!" reads right)
        if (j < 0) continue;
        g_lv.gone_ms = now; g_lv.last_word = (int8_t)w; g_lv.last_word_ms = now;
        char why2[64];
        snprintf(why2, sizeof why2, "lost sight of slot %u (%s, moved %.1f m)", s, tf ? "female" : "male", (double)moved);
        lv_say(j, why2);
    }
}
