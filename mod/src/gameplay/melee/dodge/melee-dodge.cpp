// ported from tools/ext/melee_dodge.c (the timing / state core)

#include "gameplay/melee/dodge/melee-dodge.hpp"

#include "gameplay/melee/env/melee-tell.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/anim/paired.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/player/net-player.hpp"
#include "gameplay/perks/skill-sync-core.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "net/online/session/net-session.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/input/pad/padinject.hpp"
#include "sid/sid.hpp"

#include "engine/input/pad/pad.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "net/audio/vox/vox-effort.hpp"
#include "engine/core/config/window.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

// The dodge root-motion table is private generated data: use it when the build
// puts it on the include path (never committed), stay inert without it.
#if __has_include("melee_dodge_rm.h")
#include "melee_dodge_rm.h"   // the ext's generated dodge root-motion table + lookups
#define TO1_MDG_RM 1
#elif __has_include("mdg_rm.h")
#include "mdg_rm.h"
#define TO1_MDG_RM 1
#else
#define TO1_MDG_RM 0
#endif

namespace gameplay::melee_dodge {

    // ext g_mdg (the cadence fields) and the fallback own-clip flag. Read by the
    // helpers below, so they are defined before them.
    Cadence g_cad;
    bool g_mdFbOn = false;   // g_md_fb.on (fallback dodge own clip)
    uint64_t g_whiffLast[9] = {};
    uint64_t g_pupAnimMs[kMaxPeers] = {};   // ext g_mdg_pup_anim_ms
    uint64_t g_rxHeavy[kMaxPeers] = {}, g_rxHeavySid[kMaxPeers] = {};   // ext g_mdg_rx_heavy
    PuppetDodge g_pp[kMaxPeers];   // ext g_mdg_pp / g_mhr.pd

    // ext g_mds_say[who]: the pending dodge grunt (who = slot, kMaxPeers = us)
    struct PendingSay { uint64_t at = 0, ent = 0; };
    PendingSay g_say[kMaxPeers + 1];

    namespace {

        Sink* g_sink = nullptr;
        WindowOverrides g_overrides;

        // ext mdg_stick_dir. kb -> pad-engine -> XInput -> (dev #ifndef TO1_RELEASE padinj_bot_stick).
        // out sx,sy; returns 0 up/W,1 left/A,2 right/D,3 back/S or stick<0.3.
        constexpr float kStickDead = 0.3f;   // ext stick deadzone

        int MdgStickDir(float* sx, float* sy)
        {
            float x = 0.0f, y = 0.0f;
            if (engine::window::Focused()) {
                x = float((engine::window::KeyDown('D') ? 1 : 0) - (engine::window::KeyDown('A') ? 1 : 0));
                y = float((engine::window::KeyDown('W') ? 1 : 0) - (engine::window::KeyDown('S') ? 1 : 0));
            }
            float ex = 0.0f, ey = 0.0f;
            if (x == 0.0f && y == 0.0f && engine::window::Focused()
                && engine::pad::LeftStick(ex, ey) && ::engine::math::SqLen2(ex, ey) >= kStickDead * kStickDead) { x = ex; y = ey; }
            // XInput pad_state fallback: engine::pad raw left stick already covered by LeftStick.
#ifndef TO1_RELEASE
            if (x == 0.0f && y == 0.0f && engine::pad::NofocusOn()) {
                float bx = 0.0f, by = 0.0f;
                if (engine::pad::BotStick(&bx, &by) && ::engine::math::SqLen2(bx, by) >= kStickDead * kStickDead) { x = bx; y = by; }
            }
#endif
            if (sx) *sx = x;
            if (sy) *sy = y;
            if (::engine::math::SqLen2(x, y) < kStickDead * kStickDead) return 3;
            if (::engine::math::Abs(x) > ::engine::math::Abs(y)) return x > 0 ? 2 : 1;
            return y > 0 ? 0 : 3;
        }

        struct Swing {
            uint64_t ms = 0;       // ext g_mdg.sw[s].ms (arrival of the swing announce)
            uint64_t landedMs = 0; // ext landed_ms
            uint64_t openMs = 0;   // ext open_ms (first moment it could be dodged)
            uint64_t holdUntil = 0;// ext g_mdh.until (late-blow grace)
            uint16_t seq = 0;
            uint8_t  kind = 0;
            uint8_t  cls = 0;      // ext sw[s].cls: the swing's class (0 h / 1 down / 2 up)
            uint8_t  hand = 0;     // ext sw[s].hand (0 left / 1 right)
            uint8_t  handReal = 0; // ext sw[s].hand_real: measured, not just announced
        };

        Swing    g_swings[kMaxPeers];
        uint16_t g_seqNext = 0;
        uint16_t g_seqUsed = 0;
        uint64_t g_winEnd = 0;
        uint64_t g_lastDodgeMs = 0;
        uint64_t g_hitMs = 0;
        uint64_t g_pressMs = 0;
        uint64_t g_iframeUntil = 0;
        float    g_hpLast = -1.0f;
        int      g_charges = kCharges;
        int      g_streakN = 0;
        bool     g_strict = true;
        bool     g_windowOpen = false;  // ext g_mdg.window_open (the loose geometry flag)
        bool     g_held = false;        // ext g_mdh.on
        bool     g_replay = false;      // ext g_mdhReplay (a replayed blow is never held again)
        HeldBlow g_heldBlow;
        struct { uint64_t until = 0; uint8_t dir = 0xff; } g_imm[kMaxPeers];

        uint64_t CooldownLen()
        {
            // ext sk_footwork_mul: Dodge cooldown x0.90 / 0.85 / 0.80 by level.
            const int l = gameplay::perks::skill_sync::LocalEffectiveLevel(
                gameplay::perks::skill_sync::core::kFootwork);
            const float mul = l >= 3 ? 0.80f : l == 2 ? 0.85f : l == 1 ? 0.90f : 1.0f;
            return static_cast<uint64_t>(static_cast<float>(g_strict ? 2500 : 1500) * mul);
        }

        uint16_t StreakWindow(uint64_t nowMs)
        {
            if (!g_lastDodgeMs || nowMs - g_lastDodgeMs >= kStreakMs)
                return kWindowMs;
            static constexpr uint16_t kStreak[] = { kWindowMs, kWindow2Ms, 180, 130 };
            int n = std::clamp(g_streakN, 1, 3);
            return kStreak[n];
        }

    } // namespace

    void SetSink(Sink* sink) { g_sink = sink; }
    void SetWindowOverrides(const WindowOverrides& overrides) { g_overrides = overrides; }

    bool GeometryOk(const Pose& self, const Pose& peer, uint64_t swingMs, uint64_t nowMs,
                    bool loose, float* dist)
    {
        for (float v : self.pos)
            if (!::engine::math::IsFinite(v))
                return false;
        for (float v : peer.pos)
            if (!::engine::math::IsFinite(v))
                return false;
        for (float v : peer.rot)
            if (!::engine::math::IsFinite(v))
                return false;
        const float dx = self.pos[0] - peer.pos[0];
        const float dz = self.pos[2] - peer.pos[2];
        const float d = ::engine::math::HDistance(self.pos, peer.pos);
        if (d > (loose ? kLooseReachM : kReachM)
            || ::engine::math::Abs(self.pos[1] - peer.pos[1]) > kHeightTolM)
            return false;
        if (dist)
            *dist = d;
        if (d < kNearDistM)
            return true;
        const float* q = peer.rot;    // ext q = locator + 4, quaternion x,y,z,w
        float fwd[2];
        ::engine::math::QForwardXZ(q, fwd);
        const float fx = fwd[0], fz = fwd[1];
        const float fl = ::engine::math::Len2(fx, fz);
        if (!(fl > 1e-3f))
            return false;
        const float cosv = (fx * dx + fz * dz) / (fl * d);
        // The puppet body is still turning towards us for MD_TURN_MS after the swing note.
        if (swingMs && nowMs >= swingMs && nowMs - swingMs < kTurnMs)
            return cosv >= 0.0f;
        return cosv >= (loose ? kLooseConeCos : kConeCos);
    }

    bool HoldBlow(const HeldBlow& blow, uint64_t nowMs, float onewayMs, float playoutMs)
    {
        if (g_replay || g_held || !(blow.damage > 0.0f) || blow.damage >= 200.0f
            || blow.slot < 0 || blow.slot >= kMaxPeers || Iframes(nowMs))
            return false;
        if (Window(nowMs, nullptr) != blow.slot)
            return false;          // only a blow of the swing whose window is open right now
        float ow = onewayMs;
        if (!(ow > 0.0f) || ow > 250.0f)
            ow = 40.0f;            // ext PsyncOneway fallback
        float po = playoutMs > 0.0f ? playoutMs : 40.0f;
        if (po > 150.0f)
            po = 150.0f;           // ext g_ns[slot].dcur clamp
        int grace = static_cast<int>(std::lround(ow + po));
        grace = std::clamp(grace, 40, 90);
        g_heldBlow = blow;
        g_heldBlow.graceMs = grace;
        g_heldBlow.t0 = nowMs;
        g_heldBlow.until = nowMs + static_cast<uint64_t>(grace);
        g_held = true;
        g_swings[blow.slot].holdUntil = g_heldBlow.until;
        return true;
    }

    void HeldTick(uint64_t nowMs, bool matchLive, bool busy)
    {
        if (!g_held)
            return;
        const bool pressed = g_pressMs >= g_heldBlow.t0 && Iframes(nowMs);
        const bool gone = !matchLive;
        if (!pressed && !gone && nowMs < g_heldBlow.until && !busy)
            return;
        const HeldBlow h = g_heldBlow;
        g_held = false;
        if (h.slot >= 0 && h.slot < kMaxPeers
            && g_swings[h.slot].holdUntil == h.until)
            g_swings[h.slot].holdUntil = 0;   // no longer keeps the dodge window open
        if (gone)
            return;
        g_replay = true;                       // a replayed blow must never be held again
        if (g_sink)
            g_sink->ReplayBlow(h);
        g_replay = false;
    }

    bool HeldActive() noexcept { return g_held; }

    void NoteSwing(int slot, uint64_t nowMs, uint16_t seq)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return;
        Swing& s = g_swings[slot];
        s.ms = nowMs;
        s.openMs = 0;
        s.landedMs = 0;
        s.holdUntil = 0;
        s.seq = seq ? seq : ++g_seqNext;
    }

    void NoteSwingLanded(int slot, uint64_t nowMs)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return;
        g_swings[slot].landedMs = nowMs;
    }

    void HoldSwing(int slot, uint64_t untilMs)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return;
        g_swings[slot].holdUntil = untilMs;
    }

    int Window(uint64_t nowMs, uint16_t* winMs)
    {
        const uint16_t streakWin = StreakWindow(nowMs);
        uint16_t win = streakWin;
        uint16_t react = win < kWindowMs ? win : kReactMs;
        {
            const uint64_t tw = melee_tell::WinMs(), tr = melee_tell::ReactMs();
            if (tw && win > tw)
                win = static_cast<uint16_t>(tw);
            if (tr && react > tr)
                react = static_cast<uint16_t>(tr);
        }
        if (winMs)
            *winMs = win;
        int best = -1;
        uint64_t bestMs = 0, bestEnd = 0;
        for (int s = 0; s < kMaxPeers; ++s) {
            Swing& sw = g_swings[s];
            const bool held = sw.holdUntil && nowMs < sw.holdUntil;
            if (!sw.ms || (nowMs - sw.ms > kWindowHardMs && !held)
                || sw.seq == g_seqUsed)
                continue;
            if (sw.landedMs >= sw.ms)
                continue;                       // this blow already resolved
            if (g_overrides.geometry
                && !g_overrides.geometry(s, nowMs, g_windowOpen, nullptr))
                continue;                       // ext MdgGeomOk
            if (!sw.openMs || sw.openMs < sw.ms)
                sw.openMs = nowMs;
            uint64_t end = sw.ms + win;
            if (sw.openMs + react > end)
                end = sw.openMs + react;
            if (end > sw.ms + kWindowHardMs)
                end = sw.ms + kWindowHardMs;
            uint64_t xend = 0;
            int xr = 0;
            if (g_overrides.exchange) {
                xr = g_overrides.exchange(s, &xend);  // ext MexWindowEnd
                if (xr == 2)
                    continue;
                if (xr == 1)
                    end = xend;
            }
            if (!xr && g_overrides.duel) {
                uint64_t dend = 0;
                const int dr = g_overrides.duel(s, nowMs, sw.ms, &dend); // ext MduWindowEnd
                if (dr == 1)
                    end = dend;
                else if (dr == 2 && !held)
                    continue;
            }
            if (nowMs > end && !held)
                continue;
            if (!held && streakWin < kWindowMs && nowMs + streakWin < end)
                continue;                       // a streak dodge opens only in its last `win` ms
            if (sw.ms > bestMs) {
                bestMs = sw.ms;
                best = s;
                bestEnd = end;
            }
        }
        g_winEnd = best >= 0 ? bestEnd : 0;
        g_windowOpen = best >= 0;
        return best;
    }

    uint64_t WindowEnd() { return g_winEnd; }

    bool Press(uint64_t nowMs, Direction dir, uint64_t clipSid)
    {
        // ext anti-mash: a press in the lock is ignored
        if (MashLocked(nowMs)) {
            TO1_LOG("dodge: press %llu ms into the mash lock (%d early presses) - ignored",
                static_cast<unsigned long long>(nowMs - (g_cad.mashUntil - kMashMs)), g_cad.mashN);
            return false;
        }
        uint16_t winMs = 0;
        if (Window(nowMs, &winMs) < 0 && nowMs >= CooldownUntil())
            NoteEarlyPress(nowMs);   // no window: an early press
        if (g_charges <= 0 || (g_pressMs && nowMs - g_pressMs < 120))
            return false;
        --g_charges;
        g_cad.barT0 = g_charges > 0 ? 0 : nowMs;   // the bar = the real cooldown: only after the last charge
        if (g_lastDodgeMs && nowMs - g_lastDodgeMs < kStreakMs)
            ++g_streakN;
        else
            g_streakN = 1;
        g_lastDodgeMs = nowMs;
        g_pressMs = nowMs;
        g_cad.lastDir = static_cast<int>(dir);  // ext g_mdg.combat_dir (dc_arm reads it)
        g_cad.mashN = 0;                        // a real dodge clears the streak
        g_iframeUntil = nowMs + kIframeMs;      // + MD_PRESS_MARGIN_MS on the attacker's copy
        if (g_sink)
            g_sink->SendPress(0xFF, 1, static_cast<uint8_t>(dir), clipSid);
        return true;
    }

    bool Iframes(uint64_t nowMs)
    {
        return g_iframeUntil && nowMs >= g_pressMs && nowMs <= g_iframeUntil;
    }

    int Charges() noexcept { return g_charges; }

    void NoteHit(uint64_t nowMs, float hp)
    {
        if (g_hpLast > 0.0f && hp > 0.0f && hp < g_hpLast - 0.5f) {
            g_hitMs = nowMs;
            g_charges = std::min(g_charges, 1);  // a hit taken cuts the charges to one
        }
        if (hp > 0.0f)
            g_hpLast = hp;
    }

    void SetStrictCooldown(bool strict) { g_strict = strict; }

    void NoteDodged(uint64_t nowMs, int attackerSlot)
    {
        if (g_sink && attackerSlot >= 0 && attackerSlot < kMaxPeers)
            g_sink->SendResult(static_cast<uint8_t>(attackerSlot));
        // ext mdg_hit_dodged -> dc_arm: a blow we really dropped arms the dodge counter.
        dcounter::Arm(attackerSlot, nowMs);
        // ps56: the attacker who was dodged cannot dodge our counter back
        NoteMd56Dodged(attackerSlot, nowMs);
    }

    // ---- ps56: a dodge counter cannot be dodged --------------------------------------
    namespace {
        uint64_t g_md56Ctr[kMaxPeers] = {};
        uint64_t g_md56Dodged[kMaxPeers] = {};
        uint64_t g_md56CtrSw[kMaxPeers] = {};
        bool Md56Off()
        {
            static int v = -1;
            static uint64_t at = 0;
            const uint64_t now = (uint64_t)engine::frame::Ms();
            if (v < 0 || now - at > 2000) { at = now ? now : 1; v = engine::flag::Present("t2r-dc-dodgeable.txt") ? 1 : 0; }
            return v != 0;
        }
    }
    bool Md56CtrName(const char* move) noexcept
    {
        if (!move) return false;
        return std::strncmp(move, "dc-", 3) == 0 || std::strncmp(move, "pe-", 3) == 0 ||
               (std::strstr(move, "dodge-") && std::strstr(move, "attack"));
    }
    void NoteMd56Dodged(int slot, uint64_t nowMs)
    {
        if (slot >= 0 && slot < kMaxPeers) g_md56Dodged[slot] = nowMs ? nowMs : 1;
    }
    void NoteMd56Swing(int slot, const char* move, uint64_t nowMs)
    {
        if (slot < 0 || slot >= kMaxPeers) return;
        g_md56CtrSw[slot] = Md56CtrName(move) ? (nowMs ? nowMs : 1) : 0;
    }
    void NoteMd56Counter(int slot, uint64_t nowMs)
    {
        if (slot >= 0 && slot < kMaxPeers) { g_md56Ctr[slot] = nowMs ? nowMs : 1; g_imm[slot].until = 0; }
    }
    bool Md56WindowFrom(int slot, uint64_t nowMs) noexcept
    {
        return slot >= 0 && slot < kMaxPeers && !Md56Off() && g_md56Dodged[slot] &&
               nowMs - g_md56Dodged[slot] < kMd56DodgedMs;
    }
    bool Md56CounterFrom(int slot, uint64_t nowMs) noexcept
    {
        if (!Md56WindowFrom(slot, nowMs)) return false;
        if (engine::flag::Present("t2r-md56-time-only.txt")) return true;
        return g_md56CtrSw[slot] && nowMs - g_md56CtrSw[slot] < kMd56CtrSwMs;
    }
    uint64_t Md56DodgedMs(int slot) noexcept
    {
        return slot >= 0 && slot < kMaxPeers ? g_md56Dodged[slot] : 0;
    }

    bool RecvSwing(int slot, uint64_t nowMs, const uint8_t* buf, size_t len)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return false;
        NoteSwing(slot, nowMs, 0);
        Swing& s = g_swings[slot];
        s.kind = len >= 1 && buf ? (buf[0] & 1u) : 0;
        s.cls = len >= 2 && buf && buf[1] < 3 ? buf[1] : 0;
        s.hand = len >= 3 && buf ? (buf[2] & 1u) : 0;
        s.handReal = len >= 3 && buf ? (buf[2] >> 1) & 1u : 0;
        return true;
    }

    bool RecvPress(int slot, uint64_t nowMs, const uint8_t* buf, size_t len)
    {
        if (slot < 0 || slot >= kMaxPeers || !buf || len < 2)
            return false;
        const bool immune = (buf[0] & 1u) != 0;
        const bool heavy = (buf[0] & 2u) != 0;   // ps46: the dodger's heavy dodge
        uint64_t sid = 0;
        for (int i = 0; len >= 10 && i < 8; ++i)
            sid |= static_cast<uint64_t>(buf[2 + i]) << (8 * i);
        if (heavy)
            NoteRxHeavy(slot, sid, nowMs);
        g_imm[slot].dir = buf[1] < 4 ? buf[1] : 0xff;
        g_imm[slot].until = immune ? nowMs + kIframeMs + 120 : 0;
        return true;
    }

    uint64_t SwingMs(int slot) noexcept
    {
        return slot >= 0 && slot < kMaxPeers ? g_swings[slot].ms : 0;
    }
    namespace {
        // the most recent announced swing within the ext's 1.5 s window
        const Swing* RecentSwing() noexcept
        {
            const uint64_t now = engine::frame::Ms();
            const Swing* best = nullptr;
            for (const Swing& s : g_swings)
                if (s.ms && now - s.ms < 1500 && (!best || s.ms > best->ms))
                    best = &s;
            return best;
        }
    }
    int LastSwingClass() noexcept
    {
        const Swing* s = RecentSwing();
        return s ? s->cls : -1;
    }
    int LastSwingHand() noexcept
    {
        const Swing* s = RecentSwing();
        return s ? (s->handReal ? (s->hand ? 1 : 0) : -1) : -1;
    }

    bool RecvResult(int slot, uint64_t nowMs, const uint8_t* buf, size_t len)
    {
        // MSG_DODGE_RES 0x98: [] the sender (victim) dodged a blow in time - the attacker
        // plays the miss; or [1][dodgerSlot] = the attacker decided the dodge on its side.
        if (slot < 0 || slot >= kMaxPeers) return false;
        if (NetPlayers::SlotIsFriendly(slot)) return true;
        if (buf && len >= 2 && buf[0] == 1) {
            // the attacker-decided form: for its dodger only, never the old meaning
            if (buf[1] != static_cast<uint8_t>(net::session::MySlot()) ||
                !g_pressMs || nowMs - g_pressMs >= 1500)
                return true;
            // we are the DODGER: the attacker decided our dodge on its side - arm the counter
            const uint64_t aw = NetPlayers::BySlot(slot).puppetWeapon;
            const bool any = engine::flag::Present("t2r-counter-any-dodge.txt");
            namespace bb = net::match::bloodbuild::core;
            const bool meleeW = aw && aw != ~0ULL &&
                (bb::MeleeClassOf(aw) != bb::kNotMelee || bb::MeleeClassOf(bb::BaseWeapon(aw)) != bb::kNotMelee);
            const bool lateOk = gameplay::perks::skill_sync::LocalEffectiveLevel(gameplay::perks::skill_sync::core::kRiposte) >= 2;
            const bool perfect = g_winEnd && g_pressMs && g_winEnd >= g_pressMs &&
                g_winEnd - g_pressMs <= static_cast<uint64_t>(g_strict ? 200 : 350);
            TO1_LOG("dodge: slot %d says our dodge dropped its blow (%llu ms after our press) - %s",
                slot, static_cast<unsigned long long>(nowMs - g_pressMs),
                !meleeW ? "the attacker's blow was unarmed (punches are dodged, never countered)"
                        : perfect ? "perfect dodge, counter armed"
                        : lateOk ? "late dodge, Counter Fighter II arms the counter"
                        : "not a perfect dodge - no counter");
            if (!any && ((!perfect && !lateOk) || !meleeW)) {
                MdgWhiffWhoosh(NetPlayers::BySlot(slot).npcSid, aw, slot);
                return true;
            }
            dcounter::Arm(slot, nowMs);
            return true;
        }
        // the old form: the victim told us our swing was dodged - we play the miss
        if (!g_cad.mySwingMs || nowMs - g_cad.mySwingMs > 1600) return true;
        if (slot >= 0 && slot < kMaxPeers && !g_swings[slot].landedMs)
            g_swings[slot].landedMs = nowMs;
        if (g_sink)
            g_sink->SwingDodged(slot);
        TO1_LOG("dodge: the victim told us our swing was dodged - the miss plays");
        return true;
    }

    bool SlotImmune(int slot, uint64_t nowMs)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return false;
        return g_imm[slot].until && nowMs <= g_imm[slot].until;
    }

    namespace {
        // ext mdg_dodge_say: the 600 ms per-body limiter and the opt-out.
        void DodgeSay(uint32_t who, uint64_t ent) noexcept
        {
            static uint64_t last[kMaxPeers + 1] = {};
            if (who > static_cast<uint32_t>(kMaxPeers) || !ent || ent == ~0ULL
                || engine::flag::Present("t2r-no-dodge-vox.txt")
                || (last[who] && engine::frame::Ms() - last[who] < 600))
                return;
            last[who] = engine::frame::Ms();
            net::audio::effort::SayEffort(ent, "vox-eff-gen-fight-dodge",
                                          net::audio::effort::core::Kind::kGive);
        }
    } // namespace

    void DodgeSayAt(uint32_t who, uint64_t ent, int delayMs) noexcept
    {
        if (who > static_cast<uint32_t>(kMaxPeers)) return;
        if (delayMs <= 0 || engine::flag::Present("t2r-duel-dodge-v4.txt")) { DodgeSay(who, ent); return; }
        g_say[who].at = engine::frame::Ms() + static_cast<uint64_t>(delayMs);
        g_say[who].ent = ent;
    }

    void Tick(uint64_t nowMs)
    {
        for (int i = 0; i <= kMaxPeers; ++i) {
            if (!g_say[i].at || nowMs < g_say[i].at) continue;
            g_say[i].at = 0;
            DodgeSay(static_cast<uint32_t>(i), g_say[i].ent);
        }
        if (g_charges < kCharges
            && g_lastDodgeMs && nowMs >= g_lastDodgeMs + CooldownLen()
            && (!g_hitMs || nowMs >= g_hitMs + CooldownLen())) {
            g_charges = kCharges;
            g_cad.barT0 = 0;
        }
    }

    void Reset()
    {
        for (Swing& s : g_swings)
            s = Swing{};
        g_seqNext = g_seqUsed = 0;
        g_winEnd = g_lastDodgeMs = g_hitMs = g_pressMs = g_iframeUntil = 0;
        g_windowOpen = g_held = g_replay = false;
        g_heldBlow = HeldBlow{};
        g_hpLast = -1.0f;
        g_charges = kCharges;
        g_streakN = 0;
        for (auto& e : g_imm)
            e = { 0, 0xff };
        for (uint64_t& m : g_pupAnimMs)
            m = 0;
        for (PendingSay& s : g_say)
            s = PendingSay{};
        for (uint64_t& m : g_rxHeavy)
            m = 0;
        for (uint64_t& m : g_rxHeavySid)
            m = 0;
        g_cad.mashUntil = 0;
        g_cad.mashN = 0;
        g_cad.lateRelMs = 0;
        ResetPuppetDodges();
    }



Cadence& CadenceState() noexcept { return g_cad; }
bool MdgOwnClipOn() noexcept { return g_cad.cmbOn || g_mdFbOn; }
void SetMdgOwnClip(bool on) noexcept { g_cad.cmbOn = on; g_mdFbOn = on; }
uint64_t AtkLockUntil() noexcept { return g_cad.atkLockUntil; }

bool MashOk() noexcept { return engine::flag::Present("t2r-dodge-mash-ok.txt"); }
bool MashLocked(uint64_t nowMs) noexcept
{
    return MashLockedAt(nowMs, g_cad.mashUntil, g_cad.mashN, MashOk());
}
void NoteLateRelease(uint64_t nowMs) noexcept
{
    g_cad.lateRelMs = nowMs;
}
uint64_t LateReleaseMs() noexcept
{
    return g_cad.lateRelMs;
}
void NoteEarlyPress(uint64_t nowMs) noexcept
{
    g_cad.mashN = nowMs < g_cad.mashUntil ? g_cad.mashN + 1 : 1;
    g_cad.mashUntil = nowMs + kMashMs;
    TO1_LOG("dodge: early press (%d in a row) - the dodge locks for %llu ms",
        g_cad.mashN, static_cast<unsigned long long>(kMashMs));
}

uint64_t PupAnimMs(int slot) noexcept
{
    return slot >= 0 && slot < kMaxPeers ? g_pupAnimMs[slot] : 0;
}
void SetPupAnimMs(int slot, uint64_t ms) noexcept
{
    if (slot >= 0 && slot < kMaxPeers)
        g_pupAnimMs[slot] = ms;
}

#if TO1_MDG_RM
// ext mdg_sp_flat_s: the time the authored root motion has flattened (>= 85 % of
// its travel at < MDS_FLAT_V), bounded by the clip length and [MD_CLIP_MAX_MS, 1.3 s].
namespace {
    constexpr float kFlatSpeed = 0.35f;    // MDS_FLAT_V
    constexpr float kFlatTravel = 0.85f;
    constexpr float kHoldMaxS = 1.3f;

    float SpFlatS(const MdgRm* rm) noexcept
    {
        if (!rm || rm->n < 3)
            return static_cast<float>(kClipMaxMs) / 1000.0f;
        const float dt = rm->dur / static_cast<float>(rm->n - 1);
        float mx = 0.0f;
        for (int i = 0; i < rm->n; ++i) {
            const float d = ::engine::math::Len2(static_cast<float>(rm->x[i]), static_cast<float>(rm->z[i])) / 100.0f;
            if (d > mx) mx = d;
        }
        float t = 0.0f;
        for (int i = 1; i < rm->n; ++i) {
            const float d = ::engine::math::Len2(static_cast<float>(rm->x[i]), static_cast<float>(rm->z[i])) / 100.0f;
            const float vx = static_cast<float>(rm->x[i] - rm->x[i - 1]);
            const float vz = static_cast<float>(rm->z[i] - rm->z[i - 1]);
            const float v = ::engine::math::Len2(vx, vz) / 100.0f / dt;
            if (d >= kFlatTravel * mx && v < kFlatSpeed) { t = static_cast<float>(i) * dt; break; }
        }
        if (t <= 0.0f) t = kHoldMaxS;
        if (t < static_cast<float>(kClipMaxMs) / 1000.0f) t = static_cast<float>(kClipMaxMs) / 1000.0f;
        if (t > kHoldMaxS) t = kHoldMaxS;
        if (t > rm->dur - 0.05f) t = rm->dur - 0.05f;
        return t;
    }
} // namespace
#endif // TO1_MDG_RM

float DodgeFlatS(uint64_t sid) noexcept
{
#if TO1_MDG_RM
    const MdgRm* rm = mdg_rm_find(sid);   // the table header's own lookup, as the ext calls it
    if (rm) return SpFlatS(rm);
#else
    (void)sid;
#endif
    return 0.0f;
}

bool RxHeavy(int slot, uint64_t sid) noexcept
{
    if (slot < 0 || slot >= kMaxPeers || !sid) return false;
    return g_rxHeavy[slot] && g_rxHeavySid[slot] == sid
        && engine::frame::Ms() - g_rxHeavy[slot] < 2500;
}

void NoteRxHeavy(int slot, uint64_t sid, uint64_t nowMs) noexcept
{
    if (slot < 0 || slot >= kMaxPeers) return;
    g_rxHeavy[slot] = nowMs;
    g_rxHeavySid[slot] = sid;
}

PuppetDodge PuppetDodgeAt(int slot) noexcept
{
    return slot >= 0 && slot < kMaxPeers ? g_pp[slot] : PuppetDodge{};
}
void SetPuppetDodgeOn(int slot, bool on) noexcept
{
    if (slot >= 0 && slot < kMaxPeers) g_pp[slot].on = on;
}
void SetPuppetDodgeEnd(int slot, uint64_t endMs) noexcept
{
    if (slot >= 0 && slot < kMaxPeers) g_pp[slot].endMs = endMs;
}
void ResetPuppetDodges() noexcept
{
    for (PuppetDodge& p : g_pp) p = PuppetDodge{};
}

uint64_t SpHoldMs(int slot, uint64_t sid, uint64_t v4) noexcept
{
    if (engine::flag::Present("t2r-duel-dodge-v4.txt")) return v4;
    const float flat = DodgeFlatS(sid);
    const float hk = RxHeavy(slot, sid) ? 1.0f / kHeavyRate : 1.0f;   // ps46b: this slot's own heavy dodge
    return flat > 0.0f ? static_cast<uint64_t>(flat * hk * 1000.0f)
                       : static_cast<uint64_t>(static_cast<float>(v4) * hk);
}
uint64_t PressMs() noexcept { return g_pressMs; }
uint64_t CooldownUntil() noexcept { return g_lastDodgeMs ? g_lastDodgeMs + CooldownLen() : 0; }
uint64_t CooldownMs() noexcept { return CooldownLen(); }
void SetAtkLockUntil(uint64_t v) noexcept { g_cad.atkLockUntil = v; }
void SetExt(uint64_t until, uint64_t clip, uint64_t move) noexcept { g_cad.extUntil=until; g_cad.extClip=clip; g_cad.extMove=move; }
void SetSlow(uint64_t clip, uint64_t until) noexcept { g_cad.slowClip=clip; g_cad.slowUntil=until; }
void SetMissUntil(uint64_t v) noexcept { g_cad.missUntil = v; }
void SetMySwingMs(uint64_t v) noexcept { g_cad.mySwingMs = v; }

void MstagSpeed(uint64_t clip, float speed) noexcept
{
    if (!clip) return;
    // `set-animation-speed` over the player's layers.
    DC::Call<"set-animation-speed">(clip, speed);
}


void MdgWhiffWhoosh(uint64_t ent, uint64_t weapon, int slot)
{
    if (!ent || ent == ~0ULL || engine::flag::Present("t2r-no-whiff-whoosh.txt")) return;
    const int k = slot >= 0 && slot < 8 ? slot : 8;
    const double now = engine::frame::Ms();
    if (now - (double)g_whiffLast[k] < 400.0) return;   // 400ms limiter
    g_whiffLast[k] = (uint64_t)now;
    // The swung weapon's own SP whoosh, by melee class (ext SP_MELEE_BANKS / WH table).
    const char* ev = "sfx-unarmed-finisher-whoosh";
    switch (net::match::bloodbuild::core::MeleeClassOf(net::match::bloodbuild::core::BaseWeapon(weapon))) {
    case net::match::bloodbuild::core::k1HBlunt:  ev = "sfx-weapon-crowbar-one-hand-whoosh"; break;
    case net::match::bloodbuild::core::k2HBlunt:  ev = "sfx-weapon-club-2h-whoosh"; break;
    case net::match::bloodbuild::core::k1HBlade:  ev = "sfx-weapon-hatchet-whoosh"; break;
    case net::match::bloodbuild::core::kMachete:  ev = "sfx-weapon-machete-whoosh"; break;
    default: break;
    }
    if (net::match::bloodbuild::core::IsKnife(weapon)) ev = "sfx-weapon-switchblade-whoosh";
    uint64_t a[5] = { SID(ev), ent, SID("r_wrist"), 0, 0 };
    AUDIO::PLAY_SOUND_AT_JOINT(5, a);
}

void JoypadDisable(uint64_t command, bool disable) noexcept
{
    PADINPUT::DISABLE_COMMANDS(command, disable ? 1u : 0u);
}
void PlayerDisableMelee(bool disable) noexcept
{
    DC::Call<"player-disable-melee">(disable ? 1u : 0u);
}
void PadInjBlock(const char* command, uint64_t ms) noexcept
{
    engine::padinject::PressHeld(command, ms);
}
void PairDodgedAbort()
{
    net::anim::psync::Abort("dodged", true, net::anim::psync::kAbDodge);
}
} // namespace gameplay::melee_dodge
