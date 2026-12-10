// THANK YOU prompt: "[glyph] Thank you" beside our own character after a teammate helps us. Included by t2r-ext.c after helpcall.c / gift.c.
// When a teammate helps us, the engine's own interactable prompt (the "Call for help" route: Hud2::InteractableIcon over our own body, beside it on the
// screen side) shows the interact glyph (E / triangle, device aware) + "Thank you" for THX_SHOW_MS. A press says our thanks line (VX_THANKS: the
// revive-thanks pool, native say with subtitles, heard by the team and by enemies only up close like before) and the helper gets the notice
// "<name>: Thank you!" when that line reaches them (thx_heard from vox_recv_hook, no new message). It used to be said on its own after a revive or a
// First Aid heal; now it is the player's choice.
// Offered after: a teammate revived us (revived_recv), a teammate's First Aid heal ended (fat_healed_poll), a teammate's gift reached us (gift_recv),
// a teammate killed or downed an enemy who hurt us in the last THX_SAVED_MS (kill_drop_gate / kf_down_note: "saved me").
// Out of the way of everything else on the interact key: not while an engine interactable (pickups, doors, supply boxes) is within THX_CLEAR_M, a
// gift can be given, another of our prompts was up last frame, we are downed / dead / in a paired move, or the key was already held when it came up.
// t2r-no-thanks-prompt.txt = the old automatic thanks after revives and heals (no prompt). Log lines 'thanks: ...'.
#define THX_SHOW_MS 5000            // the prompt stays this long
#define THX_SAVED_MS 4000           // "saved me": the enemy hurt us this recently
#define THX_HELPED_MS 15000         // helper side: a thanks line heard from that teammate this soon after our help shows the notice
#define THX_AGAIN_MS 20000          // one thanks per teammate in this time (no prompt for the same helper right after)
#define THX_CLEAR_M 2.5f            // an engine interactable this close owns the interact key
static int thx_off(void) { static uint64_t at; static int off; return feel_flag("t2r-no-thanks-prompt.txt", &at, &off, 120); }
static struct { uint32_t slot; uint64_t until; const char *why; int armed; } g_thx = {99, 0, NULL, 0};
static uint64_t g_thx_said[T2R_MAX_PEERS];       // when we last thanked this teammate
static uint64_t g_thx_helped_ms[T2R_MAX_PEERS];  // helper side: when we last helped this teammate
static uint64_t g_thx_notice_ms[T2R_MAX_PEERS];  // helper side: notice shown (one per help)

// a teammate helped us. Old behaviour (flag file): the automatic thanks line for revives / heals, nothing for the rest.
static void thx_offer(uint32_t slot, const char *why, int auto_ms) {
    if (slot >= T2R_MAX_PEERS || slot == *(uint32_t *)VMA(0x180138090) || !is_teammate(slot)) return;
    if (thx_off()) { if (auto_ms >= 0) vx_respond(VX_THANKS, auto_ms, -1); return; }
    uint64_t now = GetTickCount64();
    if (g_thx_said[slot] && now - g_thx_said[slot] < THX_AGAIN_MS) { static int nl; if (LOGCAP(nl, 20)) xlog("thanks: %s by slot %u - thanked them %llu ms ago, no prompt", why, slot, (unsigned long long)(now - g_thx_said[slot])); return; }
    g_thx.slot = slot; g_thx.until = now + THX_SHOW_MS; g_thx.why = why; g_thx.armed = 0;
    static int nl; if (LOGCAP(nl, 60)) xlog("thanks: prompt offered (%s by slot %u, %s)", why, slot, hc_name(slot));
}
// helper side: we just helped this teammate (revive booked, heal tick sent, gift taken)
static void thx_helped(uint32_t slot) { if (slot < T2R_MAX_PEERS) { g_thx_helped_ms[slot] = GetTickCount64(); g_thx_notice_ms[slot] = 0; } }
// a teammate's thanks line reached us (vox_recv_hook): the notice, when we helped them just before
static void thx_heard(uint32_t slot) {
    if (slot >= T2R_MAX_PEERS || !g_thx_helped_ms[slot]) return;
    uint64_t now = GetTickCount64();
    if (now - g_thx_helped_ms[slot] > THX_HELPED_MS || g_thx_notice_ms[slot]) return;
    g_thx_notice_ms[slot] = now;
    char m[96]; snprintf(m, sizeof m, loc_keep("%s: Thank you!"), hc_name(slot));
    msg_hook(m, 3.0f, 0, 0);
    xlog("thanks: slot %u thanked us (%llu ms after our help)", slot, (unsigned long long)(now - g_thx_helped_ms[slot]));
}
// a kill / down of `victim` by `killer` (every client sees every one): a teammate took out an enemy who was hurting us
static void thx_saved(uint32_t killer, uint32_t victim, const char *what) {
    uint32_t me = *(uint32_t *)VMA(0x180138090);
    if (killer >= T2R_MAX_PEERS || victim >= T2R_MAX_PEERS || killer == me || victim == me || !is_teammate(killer) || is_teammate(victim)) return;
    if (!g_hit_by_ms[victim] || GetTickCount64() - g_hit_by_ms[victim] > THX_SAVED_MS || g_downed || local_hp() <= 0.0f) return;
    thx_offer(killer, what, -1);
}
static int thx_engine_interactable_near(void) {        // pickups / doors / boxes own the interact key (asked every 6 frames)
    static uint64_t at; static int close_by;
    if (g_frame - at < 6) return close_by;
    at = g_frame;
    uint64_t a[3]; float r = THX_CLEAR_M;
    for (int i = 0; i < 3; i++) { a[i] = 0; memcpy(&a[i], &r, 4); }
    uint64_t h = dc_call(fnv64("get-closest-enabled-interactable"), 3, a);
    close_by = h && h != ~0ULL;
    return close_by;
}
static void thx_tick(void) {
    if (!g_thx.until) return;
    uint64_t now = GetTickCount64();
    const char *lbl = loc_keep("Thank you");
    if (now >= g_thx.until || match_substate() != 6 || g_downed || local_hp() <= 0.0f || g_thx.slot >= T2R_MAX_PEERS) {
        static int nl; if (now >= g_thx.until && LOGCAP(nl, 30)) xlog("thanks: prompt (%s by slot %u) timed out, not pressed", g_thx.why ? g_thx.why : "?", g_thx.slot);
        g_thx.until = 0; return;
    }
    int down = interact_down();
    if (!g_thx.armed) { if (down) return; g_thx.armed = 1; }       // a key held from before (the revive / heal hold) is no press
    // something else owns the interact key right now: hide (the time keeps running)
    int other = g_wpr.frame && g_frame - g_wpr.frame <= 1 && strcmp(g_wpr.label, lbl);
    if (other || psync_active() || g_gift_block_heal || thx_engine_interactable_near()) return;
    world_prompt(SID_PLAYER, "Thank you", -1.0f);
    if (!interact_pressed()) return;
    uint32_t s = g_thx.slot;
    g_thx.until = 0; g_thx_said[s] = now;
    vx_event_ex(VX_THANKS, "thanks prompt", 1);
    xlog("thanks: pressed - thanked slot %u (%s) for %s", s, hc_name(s), g_thx.why ? g_thx.why : "?");
}
