// shivkit.cpp - the 2013 shiv execution kit. The generated donor rows live in
// the private shiv_kit.h (gated); the plan / measured pull-out times and the row
// index are native.
//
// Log "shivkit:". Not runtime-verified.

#include "net/audio/shivkit.hpp"
#include "engine/core/time/frame.hpp"

#include <windows.h>

#include "engine/render/clipfx.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/script.hpp"
#include "net/audio/bladesfx.hpp"
#include "log.hpp"

#include <cstring>

#if __has_include("shiv_kit.h")
#include "shiv_kit.h"
#define TO1_SHIV_KIT_DATA 1
#else
#define SHIV_KIT_N 0
#define TO1_SHIV_KIT_DATA 0
#endif

namespace net::audio::shivkit {

    namespace {

#if TO1_SHIV_KIT_DATA
        // the generated donor rows (shiv_kit.h)
        const Row kGen[] = { SHIV_KIT_DATA };
#endif

        // The extra rows the ext appends after the generated ones (index
        // SHIV_KIT_N + i): the PCM flesh thunks and the attacker / victim voice.
        // vk: 0 effort, 1 pain (the blade cue ids are the blade_sfx owner's).
        const Row kXr[] = {
            { kStab, 1, 0, 3, 0, "pcm-stab", 0, "", 0.0f, 0, nullptr, nullptr, 0 },
            { kDeep, 1, 0, 3, 0, "pcm-stab-deep", 0, "", 0.0f, 0, nullptr, nullptr, 0 },
            { kPull, 1, 0, 3, 0, "pcm-pull-out", 0, "", 0.0f, 0, nullptr, nullptr, 0 },
            { kStab, 0, 0, 2, 0, "vox-eff-gen-fight-give-med", 0, "", 0.0f, 0, nullptr, nullptr, 0 },
            { kStab, 1, 0, 2, 0, "vox-eff-gen-fight-take-med-shrp", 0, "", 0.0f, 0, nullptr, nullptr, 1 },
            { kStab, 1, 0, 2, 0, "vox-eff-gen-fight-take-sml-shrp", 0, "", 0.0f, 0, nullptr, nullptr, 1 },
        };
        constexpr int kXrN = static_cast<int>(sizeof kXr / sizeof *kXr);

        // The beats of each 2013 shiv move: {move, kit, contact ms from the move start}.
        struct Plan { const char* move; int kit; uint16_t ms; };
        const Plan kPlan[] = {
            { "fist-insta-shiv-stand-front", kStab, 300 }, { "fist-insta-shiv-stand-front", kStab, 530 }, { "fist-insta-shiv-stand-front", kStab, 820 },
            { "fist-insta-shiv-stand-front", kStab, 1100 }, { "fist-insta-shiv-stand-front", kDeep, 1250 }, { "fist-insta-shiv-stand-front", kDeath, 1250 },
            { "fist-insta-shiv-stand-back", kStab, 230 }, { "fist-insta-shiv-stand-back", kStab, 630 }, { "fist-insta-shiv-stand-back", kStab, 1000 },
            { "fist-insta-shiv-stand-back", kThroat, 1100 }, { "fist-insta-shiv-stand-back", kStab, 1330 }, { "fist-insta-shiv-stand-back", kDeath, 1330 },
            { "shiv-stealth-back", kStab, 300 }, { "shiv-stealth-back", kThroat, 360 }, { "shiv-stealth-back", kDeath, 360 },
            { "shiv-stealth-front", kStab, 540 }, { "shiv-stealth-front", kDeep, 600 }, { "shiv-stealth-front", kDeath, 600 },
            { "shiv-ground-execution-left", kStab, 433 }, { "shiv-ground-execution-left", kStab, 1233 }, { "shiv-ground-execution-left", kStab, 1633 },
            { "shiv-ground-execution-left", kDeep, 1900 }, { "shiv-ground-execution-left", kStab, 2200 }, { "shiv-ground-execution-left", kStab, 2700 },
            { "shiv-ground-execution-left", kDeep, 3133 }, { "shiv-ground-execution-left", kDeath, 3133 },
            { "shiv-ground-execution-right", kThroat, 2200 }, { "shiv-ground-execution-right", kDeath, 2200 },
            { "shiv-interrogate-enter-back", kStab, 2450 }, { "shiv-interrogate-enter-back", kThroat, 2550 }, { "shiv-interrogate-enter-back", kDeath, 2550 },
            { "shiv-interrogate-enter-front-dup", kStab, 2150 }, { "shiv-interrogate-enter-front-dup", kDeep, 2250 }, { "shiv-interrogate-enter-front-dup", kDeath, 2250 },
        };
        constexpr int kPlanN = static_cast<int>(sizeof kPlan / sizeof *kPlan);

        // The measured moment the blade really leaves the body (ms from the move
        // start), from the baked 2013 clip: the hand prop's distance to the
        // victim's neck / spine / pelvis jumps > 1.2 m within 4 frames.
        struct PullAt { const char* move; uint16_t ms; };
        const PullAt kPullAt[] = {
            { "shiv-stealth-front", 1580 }, { "shiv-stealth-back", 1400 },
            { "shiv-ground-execution-right", 2300 }, { "fist-insta-shiv-stand-front", 1550 },
        };
        constexpr int kPullAtN = static_cast<int>(sizeof kPullAt / sizeof *kPullAt);

        int g_logged = 0;

        // the runner's queue (ext g_sk.ev)
        Ev g_ev[kMaxEv];
        int g_evN = 0;
        int g_neck = 0;   // the move cuts the throat

        // the persistent clipfx entries (FireEffect keeps the pointer) and the
        // throat re-aim table (ext g_sk_ent / g_sk_neck / g_sk_neck_pp)
        constexpr int kMaxRows = 256;
        constexpr uint64_t kJNeck = 0xe58d5bbaa07431f2ULL;
        constexpr uint32_t kNeckHi = 0xe58d5bbaU;
        engine::clipfx::Entry g_ent[kMaxRows];
        engine::clipfx::Entry g_neckEnt[kMaxRows];
        // SP's own throat wound mask (the victim row of ellie-1hblade-hwall-kill-left-neck-chop--npc-f,
        // ctx_fx_events CTX_FXP_499): bm-knife-wound-cloth stamped at the neck - the effect id, the
        // joint and every param carry the neck joint's id (top 32 bits of each value).
        const uint64_t kNeckWound[][2] = {
            { 0xc4bcadba8e631b86ULL, 0xbc7b6e36b713281fULL }, { 0x52e7fc8056bc65d7ULL, 0xe58d5bbaa07431f2ULL },
            { 0xdec598a6c4eb90bcULL, 0xe58d5bba3f800000ULL }, { 0xcb7b3b3576905b9cULL, 0xe58d5bbabdb851ecULL },
            { 0xcb7b3c3576905d4fULL, 0xe58d5bbabcf5c28fULL }, { 0xcb7b3d3576905f02ULL, 0xe58d5bba3d8f5c29ULL },
            { 0x401ab8cd06158638ULL, 0xe58d5bba43340000ULL }, { 0x02751f65f27faaa0ULL, 0xe58d5bba00000000ULL },
            { 0x52b4569b59de042eULL, 0xe58d5bba3f800000ULL }, { 0xea11573f1af59eb5ULL, 0xe58d5bba3ecccccdULL },
            { 0xed7a438e35fb0264ULL, 0xe58d5bba3f000000ULL }, { 0x8c30080da895c1f4ULL, 0xe58d5bba3eb851ecULL },
            { 0x8c300b0da895c70dULL, 0xe58d5bba3f3ae148ULL }, { 0x13b672f7c938286fULL, 0xe58d5bba3f800000ULL },
            { 0x273bd346991fed73ULL, 0xe58d5bba42ea0000ULL }, { 0x273bd246991febc0ULL, 0xe58d5bba43020000ULL },
            { 0x273bd546991ff0d9ULL, 0xe58d5bba42e80000ULL },
        };
        constexpr uint32_t kNeckWoundN = sizeof kNeckWound / sizeof kNeckWound[0];
        uint64_t g_neckPp[kMaxRows][48][2];

        int g_next = 0;
        int g_fired = 0, g_failed = 0;
        uint64_t g_voxMs[2] = {}, g_attVoxMs = 0, g_vicVoxMs = 0;
        uint8_t g_voxTier[2] = {};
        int g_vicDying = 0;

        void Push(int ms, int row)
        {
            if (ms < 0 || g_evN >= kMaxEv) return;
            Ev& e = g_ev[g_evN++];
            e.ms = static_cast<uint16_t>(ms);
            e.role = 0;
            e.row = static_cast<int16_t>(row);
        }

    } // namespace

    bool HaveKitData() noexcept { return TO1_SHIV_KIT_DATA != 0; }

    int RowCount() noexcept { return SHIV_KIT_N + kXrN; }

    const Row* RowAt(int r) noexcept
    {
        if (r < 0) return nullptr;
#if TO1_SHIV_KIT_DATA
        if (r < SHIV_KIT_N) return &kGen[r];
#else
        (void)0;
#endif
        const int i = r - SHIV_KIT_N;
        return i >= 0 && i < kXrN ? &kXr[i] : nullptr;
    }

    const char* KitName(int kit) noexcept
    {
        static const char* const kName[] = { "STAB", "PULL", "DEEP", "THROAT", "DEATH" };
        return kit >= 0 && kit < kN ? kName[kit] : "?";
    }

    bool PcmOff() noexcept { return engine::flag::Present("t2r-no-shiv-pcm.txt"); }

    int FirstBladeMs(const char* move) noexcept
    {
        if (!move) return -1;
        if (!g_logged && !TO1_SHIV_KIT_DATA) {
            g_logged = 1;
            TO1_LOG("shivkit: shiv_kit.h not present - the generated donor rows are gated; only the plan / timing half runs");
        }
        int best = -1;
        for (const Plan& p : kPlan)
            if (std::strcmp(p.move, move) == 0
                && (p.kit == kStab || p.kit == kDeep || p.kit == kThroat)
                && (best < 0 || p.ms < best))
                best = p.ms;
        return best;
    }

    int PullAtMs(const char* move) noexcept
    {
        if (!move) return 0;
        for (const PullAt& p : kPullAt)
            if (std::strcmp(p.move, move) == 0) return p.ms;
        return 0;
    }

    int VoxTier(const char* n) noexcept
    {
        return n && (std::strstr(n, "gurgle") || std::strstr(n, "throat") || std::strstr(n, "choke")
            || std::strstr(n, "-interrupt")) ? 2 : 1;
    }

    int Arm(const char* move) noexcept
    {
        g_evN = 0;
        g_neck = 0;
        if (!move || PcmOff()) return 0;
        int pullAt = PullAtMs(move);
        int firstHit = 100000;
        for (const Plan& p : kPlan)
            if (std::strcmp(p.move, move) == 0 && p.kit != kDeath && p.ms < firstHit) firstHit = p.ms;
        int voiced[kN] = {};
        for (const Plan& p : kPlan) {
            if (std::strcmp(p.move, move) != 0) continue;
            const int kit = p.kit;
            const int vo = voiced[kit]++;
            if (kit == kThroat) g_neck = 1;
            // the plan beat itself; the donor rows add their own offsets when present
#if TO1_SHIV_KIT_DATA
            for (int r = 0; r < SHIV_KIT_N && g_evN < kMaxEv; ++r) {
                if (kGen[r].kit != kit) continue;
                if (kGen[r].kind == 2 && vo) continue;   // a repeated beat: its voice once
                int m = static_cast<int>(p.ms) + kGen[r].ms;
                if (kit == kDeath && kGen[r].ms >= 333 && pullAt >= static_cast<int>(p.ms) + 60)
                    m += pullAt - (static_cast<int>(p.ms) + 333);
                if (kGen[r].kind == 2 && kGen[r].role == 1 && VoxTier(kGen[r].name) == 2 && m < static_cast<int>(p.ms))
                    m = static_cast<int>(p.ms);
                if (m < 0) continue;
                if (kGen[r].kind == 0 && m < firstHit) continue;
                if (kGen[r].kind == 1 && r < kMaxRows && !g_ent[r].type) {
                    g_ent[r].frame = kGen[r].frame;
                    g_ent[r].n = static_cast<uint32_t>(kGen[r].n);
                    g_ent[r].pairs = kGen[r].pp;
                    g_ent[r].type = engine::clipfx::kType;
                }
                Push(m, r);
            }
#else
            Push(static_cast<int>(p.ms), kit);
#endif
        }
        TO1_LOG("shivkit: armed %s: %d event(s)%s%s", move, g_evN,
            g_neck ? ", throat cut" : "",
            TO1_SHIV_KIT_DATA ? "" : " (plan only: shiv_kit.h absent)");
        return g_evN;
    }

    namespace {
        // The throat cut: the donor's victim blood at a hand prop / headb is re-aimed at
        // the neck joint (ext sk_neck_entry, without the mouth-mask swap).
        const engine::clipfx::Entry* NeckEntry(const Row* R, int row, const engine::clipfx::Entry* ev)
        {
            if (!R || row < 0 || row >= kMaxRows || !ev) return ev;
            const char* nm = R->name;
            if (nm && (!std::strcmp(nm, "blood-cough") || !std::strcmp(nm, "blood-splatter-pool-eff"))) return ev;
            if (ev->n == 0 || ev->n > 48 || !ev->pairs) return ev;
            if (!g_neckEnt[row].type) {
                // the mouth mask's art IS the mouth region: re-aiming its joint cannot move it,
                // so on a throat move it is swapped for SP's neck wound (the engine's own
                // self-variant inside clipfx::Fire drops the actor pair for a puppet)
                if (nm && (!std::strcmp(nm, "bm-ellie-melee-mouth")
                           || (!std::strcmp(nm, "bm-knife-wound-cloth") && ev->n > 1 && !ev->pairs[1][1]))) {
                    g_neckEnt[row] = *ev;
                    g_neckEnt[row].pairs = kNeckWound;
                    g_neckEnt[row].n = kNeckWoundN;
                    static int nlm = 0;
                    if (nlm++ < 30) TO1_LOG("shivkit: %s (victim) swapped for SP's neck wound mask (bm-knife-wound-cloth at neck) on throat moves", nm);
                    return &g_neckEnt[row];
                }
                int hit = 0;
                for (uint32_t i = 0; i < ev->n; ++i) {
                    uint64_t v = ev->pairs[i][1];
                    const uint64_t hi = v >> 32;
                    if (v == 0x8b29524672c308d3ULL || v == 0xa139f2b7015119a7ULL || v == 0x8bf9bd94ce265a0dULL) { v = kJNeck; ++hit; }
                    else if (i > 0 && (hi == 0x8b295246U || hi == 0xa139f2b7U || hi == 0x8bf9bd94U)) { v = (static_cast<uint64_t>(kNeckHi) << 32) | (v & 0xffffffffULL); ++hit; }
                    g_neckPp[row][i][0] = ev->pairs[i][0];
                    g_neckPp[row][i][1] = v;
                }
                g_neckEnt[row] = *ev;
                g_neckEnt[row].pairs = reinterpret_cast<const uint64_t(*)[2]>(g_neckPp[row]);
                static int nl = 0;
                if (nl++ < 30) TO1_LOG("shivkit: row %d (victim) re-aimed at the neck for throat moves (%d joint params)", row, hit);
            }
            return &g_neckEnt[row];
        }
    } // namespace

    void FireTick(double moveTimeS, uint64_t att, uint64_t vic) noexcept
    {
        const int ms = static_cast<int>(moveTimeS * 1000.0);
        while (g_next < g_evN && g_ev[g_next].ms <= ms) {
            const Ev& qe = g_ev[g_next++];
            const Row* R = RowAt(qe.row);
            if (!R) continue;
            const uint64_t ent = qe.role ? vic : att;
            if (!ent) continue;
            uint64_t r = 0;
            if (R->kind == 0) {           // sound at a joint
                r = AUDIO::PLAY_SOUND_AT_JOINT(R->sid, ent, R->joint, 0, 0);
            } else if (R->kind == 2) {    // voice: one per speaker, tiered
                const int sp = qe.role ? 1 : 0;
                const int tier = VoxTier(R->name);
                const uint64_t now = static_cast<uint64_t>(engine::frame::Ms());
                uint64_t last = sp ? g_vicVoxMs : g_attVoxMs;
                if (g_voxMs[sp] > last) last = g_voxMs[sp];
                if (g_voxTier[sp] == 2 && tier < 2) return;   // the dying line already played
                if (last && now - last < 380) {
                    if (tier <= g_voxTier[sp]) return;
                    // a choke landing on a grunt still playing cuts it; the stop-vox owner is not exposed here
                }
                g_voxMs[sp] = now;
                if (tier > g_voxTier[sp]) g_voxTier[sp] = static_cast<uint8_t>(tier);
                if (sp && tier == 2) g_vicDying = 1;
                r = AUDIO::PLAY_VOICE_LINE(ent, R->sid);
                if (sp) g_vicVoxMs = now; else g_attVoxMs = now;
            } else if (R->kind == 3) {    // a ripped knife cue on the body (blade PCM)
                r = static_cast<uint64_t>(net::audio::bladesfx::CuePlay(R->vk,
                    net::audio::bladesfx::Master(), ent, nullptr, "shiv-audio"));
            } else {                     // part-effects (clipfx)
                if (engine::clipfx::Off()) continue;
                uint8_t* obj = engine::clipfx::ObjOf(ent);
                if (!obj) continue;
                uint8_t* me = engine::clipfx::ObjOf(SID("player"));
                const bool other = obj != me;
                if (qe.row < 0 || qe.row >= kMaxRows) continue;
                const engine::clipfx::Entry* ev = &g_ent[qe.row];
                if (!ev->type) continue;
                if (g_neck && qe.role && qe.row < (SHIV_KIT_N ? SHIV_KIT_N : 0))
                    ev = NeckEntry(R, qe.row, ev);
                r = engine::clipfx::Fire(obj, SID(R->clip), ev, !other, qe.role == 0);
            }
            if (r && r != ~0ULL) g_fired++; else g_failed++;
        }
    }

    int EventCount() noexcept { return g_evN; }
    const Ev* EventAt(int i) noexcept { return i >= 0 && i < g_evN ? &g_ev[i] : nullptr; }

    void Reset()
    {
        g_evN = 0;
        g_next = 0;
        g_neck = 0;
        g_fired = g_failed = 0;
        g_voxMs[0] = g_voxMs[1] = g_attVoxMs = g_vicVoxMs = 0;
        g_voxTier[0] = g_voxTier[1] = 0;
        g_vicDying = 0;
    }

} // namespace net::audio::shivkit
