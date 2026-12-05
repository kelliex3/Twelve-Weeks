// Native dodge-counter owner (tools/ext/dcounter.c). One connected ctxdown row
// (kind 3/4/5 "dc-*") instead of an empty swing; one normal melee blow at the
// authored hit moment; any third party breaks it. Yields while t2r-ext is loaded.

#include "dcounter.hpp"

#include "dcounter-core.hpp"

#include "boot.hpp"
#include "engine/flag.hpp"
#include "engine/frame.hpp"
#include "engine/pad.hpp"
#include "engine/window.hpp"
#include "engine/local-player.hpp"
#include "engine/script.hpp"
#include "gameplay/ctxdown.hpp"
#include "gameplay/melee-dodge.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/audio/xcam.hpp"
#include "net/game/net-engine.hpp"
#include "net/game/net-hooks.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/skill-sync-core.hpp"
#include "net/match/skills.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gameplay::dcounter {

    namespace {
        namespace core = gameplay::dcounter::core;

        bool g_installed = false;

        uint64_t ClockMs()
        {
            const double ms = engine::frame::NowMs();
            return ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull;
        }

        bool NativeOwner()
        {
            return g_installed && !boot::ExtLoaded() && net::match::liveness::Live();
        }

        bool Off()
        {
            return engine::flag::Present("t2r-no-dodge-counter.txt");
        }

        core::Arm   g_arm;
        uint64_t    g_coolUntil = 0;
        uint64_t    g_pinEscMs = 0;
        bool        g_meleePrev = false;

        bool        g_onAtt = false;
        bool        g_onVic = false;
        int         g_row = -1;
        int         g_slot = -1;
        uint64_t    g_move = 0;
        uint64_t    g_t0 = 0;
        float       g_hitS = 0.0f;
        bool        g_hitSent = false;
        uint64_t    g_vicImmUntil = 0;

        int LocalSlot() { return net::session::MySlot(); }

        // ---- ctxdown rows --------------------------------------------------------------
        // kind 3 open ground, 4 high wall, 5 low cover. `name` prefix "dc-*".
        bool IsCounterRow(int kind, const char* name)
        {
            return name && name[0] == 'd' && name[1] == 'c' && name[2] == '-' &&
                   (kind == 3 || kind == 4 || kind == 5);
        }

        int FindCounterRow(int slot, int preferKind)
        {
            const int n = gameplay::ctxdown::Count();
            int best = -1;
            for (int i = 0; i < n; ++i) {
                const gameplay::ctxdown::Pair& p = gameplay::ctxdown::At(i);
                if (!IsCounterRow(p.kind, p.name)) continue;
                if (preferKind && p.kind != preferKind && p.kind != 3) continue;
                best = i;
                if (p.kind == preferKind) break;
            }
            (void)slot;
            return best;
        }

        void SendHit(int slot, uintptr_t att, uintptr_t vic, float dmg, uint64_t weapon)
        {
            if (vic) {
                net::hooks::PuppetTeleportScope allow;
                net::engine::FireAttack(vic, att, weapon, 0, dmg, false);
            }
        }

        void Break(bool aborted, int reason)
        {
            if (g_onAtt || g_onVic)
                TO1_LOG("[dcounter] break (%s)", aborted ? "abort" : "end");
            if (g_onAtt || g_onVic)
                net::anim::psync::Abort(aborted ? "abort" : "end", true,
                                        aborted ? net::anim::psync::kAbThirdParty
                                                : net::anim::psync::kAbNone);
            (void)reason;
            g_onAtt = g_onVic = false;
            g_row = -1;
            g_slot = -1;
            g_hitSent = false;
        }

        void Begin(int slot)
        {
            if (!NativeOwner() || Off())
                return;
            if (g_onAtt || g_onVic || net::anim::paired::Active())
                return;
            if (!core::ArmedAt(g_arm, ClockMs()) || slot != static_cast<int>(g_arm.slot))
                return;
            const uint64_t now = ClockMs();
            if (now < g_coolUntil)
                return;

            NetPlayer& them = NetPlayers::BySlot(slot);
            if (!them.Exists() || !them.spawned || them.dead ||
                NetPlayers::SlotIsFriendly(slot))
                return;

            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const Transform tp = LOCATOR::GET_TRANSFORM(them.npcSid);
            const float dx = me.Position.x - tp.Position.x;
            const float dz = me.Position.z - tp.Position.z;
            const float dist = std::sqrt(dx * dx + dz * dz);
            if (!core::InReach(dist))
                return;   // plain melee hit instead

            int row = FindCounterRow(slot, 0);
            if (row < 0)
                return;
            const gameplay::ctxdown::Pair& p = gameplay::ctxdown::At(row);
            const uint64_t move = core::Fnv64(p.name);
            const float total = gameplay::ctxdown::ChainTotal(row);
            // hit at the victim-contact moment, else the row's first-segment hit
            g_hitS = p.nseg > 0 ? p.seg[0].cut > 0.0f ? p.seg[0].cut : total * 0.4f : total * 0.4f;
            g_hitS = std::min(g_hitS, total);

            g_arm = core::Consume(g_arm);
            g_coolUntil = now + core::CooldownMs(
                net::match::skills::Skl(net::match::skill_sync::core::kRiposte));
            g_onAtt = true;
            g_row = row;
            g_slot = slot;
            g_move = move;
            g_t0 = now;
            g_hitSent = false;

            net::anim::paired::BeginCtxdown(LocalSlot(), slot, them.npcSid, move, total);
            net::anim::paired::SetDurations(total, total);
            // full native psync wire: PS_CTXDOWN START + lifecycle
            {
                float ap7[7];
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                ap7[0] = me.Position.x; ap7[1] = me.Position.y; ap7[2] = me.Position.z;
                ap7[3] = me.Rotation.x; ap7[4] = me.Rotation.y;
                ap7[5] = me.Rotation.z; ap7[6] = me.Rotation.w;
                net::anim::psync::Start(static_cast<int>(net::anim::psync::kCtxdown),
                    static_cast<uint32_t>(slot),
                    p.nseg > 0 ? p.seg[0].att : p.name,
                    p.nseg > 0 ? p.seg[0].vic : p.name,
                    ap7, total, 0, net::anim::psync::kPairMelee, 0, move);
            }
            net::audio::xcam::Dispatch(1, p.name, total, false);

            TO1_LOG("[dcounter] slot %d row %s (kind %d, %.2fs), dist %.2f - hit at %.3fs",
                    slot, p.name, p.kind, total, dist, g_hitS);
        }

    } // namespace

    void Install()
    {
        if (g_installed || boot::ExtLoaded()) return;
        g_installed = true;
        TO1_LOG("[dcounter] native owner installed");
    }

    void Tick()
    {
        if (!NativeOwner()) return;

        // arm from the native dodge seam (ext mdg_hit_dodged -> dc_arm)
        uint16_t win = 0;
        const int slot = melee_dodge::Window(ClockMs(), &win);
        if (slot >= 0 && slot < kMaxNetPlayers && !Off())
            Arm(slot, ClockMs());

        // a melee press inside the armed window starts it; one try per dodge
        const bool meleeDown = engine::window::KeyDown('F') || engine::pad::MeleeHeld();
        const bool meleeEdge = meleeDown && !g_meleePrev;
        g_meleePrev = meleeDown;
        if (meleeEdge && !g_onAtt && !g_onVic) {
            if (core::ArmedAt(g_arm, ClockMs()))
                Begin(static_cast<int>(g_arm.slot));
        }

        if (!g_onAtt) return;

        const uint64_t now = ClockMs();
        // the pair itself runs on paired's clock; break on lost pair
        if (!net::anim::paired::Active()) {
            // ended externally
            g_onAtt = g_onVic = false;
        }
        // one hit at the authored hit moment
        if (g_onAtt && !g_hitSent && now - g_t0 >= static_cast<uint64_t>(g_hitS * 1000.0f)) {
            const NetPlayer& them = NetPlayers::BySlot(g_slot);
            const uintptr_t vic = them.npcSid
                ? static_cast<uintptr_t>(DcManager::LookupObject(them.npcSid)) : 0;
            const uintptr_t att = NetPlayers::LocalPtr();
            const bool pin = g_pinEscMs && now - g_pinEscMs < static_cast<uint64_t>(core::kPinEscWindowMs);
            const float dmg = core::Dmg(pin, g_pinEscMs, now);
            SendHit(g_slot, att, vic, dmg, 0);
            g_hitSent = true;
            TO1_LOG("[dcounter] hit %.1f at %.3fs", dmg, (now - g_t0) / 1000.0f);
        }
    }

    void Arm(int slot, uint64_t nowMs)
    {
        if (Off() || slot < 0 || slot >= kMaxNetPlayers) return;
        g_arm.on = true;
        g_arm.slot = static_cast<uint32_t>(slot);
        g_arm.untilMs = nowMs + core::WindowMs(
            net::match::skills::Skl(net::match::skill_sync::core::kRiposte));
    }

    void NotePinEscape(int, uint64_t nowMs)
    {
        g_pinEscMs = nowMs;
    }

    void Reset()
    {
        g_arm = core::Arm{};
        g_coolUntil = 0;
        g_pinEscMs = 0;
        g_meleePrev = false;
        Break(true, core::kPsAbEscaped);
    }

    bool Installed() noexcept { return g_installed && !boot::ExtLoaded(); }

} // namespace gameplay::dcounter
