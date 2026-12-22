// melee-duel-pin-pair.cpp - the victim swing replica, the stowed weapon and the finisher hand-off.
// Part of the melee_duel_pin port (tools/ext/melee_duel_pin.c); the public
// surface is melee-duel-pin.hpp.

#include "gameplay/melee/duel/melee-duel-pin-internal.hpp"

#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/match/player/net-player.hpp"
#include "net/audio/exec/explus.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/game/session/net-engine.hpp"
#include "net/game/hooks/net-hooks.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "net/ui/prompt/prompt-producer.hpp"
#include "gameplay/melee/env/motion.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_pin {

    // ---- the victim's swing replica on the pinner's puppet (ext mpn_vic_swing) -----
    // ps39: the last pair's attacker half is kept under the replica, then let go.
    // The deferred release of the last pair's attacker half under the new replica
    // (ext g_mpn_out39 / MPN_OUT_DEFER_T, "ps39").
    struct AttOutDefer { uint32_t uid = 0; int slot = -1; uint64_t at = 0; } g_attOutDefer;
    // mpn_byst_replica: the windup replica a bystander runs on the pinner's puppet

    bool BystOff()
    {
        static int v = -1;
        static uint64_t at = 0;
        const uint64_t n = ClockMs();
        if (v < 0 || n - at > 2000) {
            at = n;
            const int o = engine::flag::Present("t2r-no-pin-byst-windup.txt") ? 1 : 0;
            if (o != v) TO1_LOG("pin: bystander windup %s", o
                ? "OFF (t2r-no-pin-byst-windup.txt): bystanders get the pair STARTs only"
                : "ON - the pin blow's windup also goes to the other peers (MDPO_BYST), longer entry blend on the pin pair half");
            v = o;
        }
        return v != 0;
    }

    void AttOutDeferTick()
    {
        if (!g_attOutDefer.at || engine::frame::Count() < g_attOutDefer.at)
            return;
        g_attOutDefer.at = 0;
        const auto& ps = net::anim::paired::Get();
        if (ps.role == 2 && ps.uid == g_attOutDefer.uid && ps.att == g_attOutDefer.slot)
            net::anim::paired::AttOut((net::anim::paired::Ms() - ps.t0Ms) / 1000.0);
    }

    uint64_t SwingClip(const MpnRowT* r, uint64_t mv)
    {
        // the move record's clip when the engine has one, else the row's SP clip name
        (void)mv;
        return r && r->swing && r->swing[0] ? SID(r->swing) : 0;
    }

    void VicSwing(uint32_t slot, const MpnRowT* r, int win, uint64_t sentClip)
    {
        const uint64_t ent = melee_duel_parry::PuppetHandle(static_cast<int>(slot));
        const uint64_t clip = sentClip ? sentClip : SwingClip(r, r && r->move[0] ? SID(r->move) : 0);
        if (!ent || !clip || NetPlayers::BySlot(static_cast<int>(slot)).dead) {
            TO1_LOG("mpn: swing %s on slot %u's puppet: %s", r ? r->move : "?", slot,
                !clip ? "no clip for the move here" : "no puppet");
            return;
        }
        const auto& ps = net::anim::paired::Get();
        int overHalf = 0;
        if (ps.role == 2 && ps.att == static_cast<int>(slot) && ps.entAtt == ent) {
            // the last pair's attacker half is kept under the replica for the longer
            // crossfade + 1 tick (ps45/ps39)
            overHalf = 1;
            const int defer = static_cast<int>(0.30f * 60.0f) + 1;
            g_attOutDefer.uid = ps.uid; g_attOutDefer.slot = static_cast<int>(slot);
            g_attOutDefer.at = engine::frame::Count() + static_cast<uint64_t>(defer);
            TO1_LOG("mpn: swing on slot %u's puppet: the last pair's attacker half is kept under it for %d ticks", slot, defer);
        }
        const char* clipName = r && r->swing && r->swing[0] ? r->swing : nullptr;
        const float dur = clipName ? engine::anim::Len(SID("player"), clipName) : 0.0f;
        if (!(dur > 0.2f)) {
            TO1_LOG("mpn: swing %s: clip %llx not loaded here", r ? r->move : "?",
                static_cast<unsigned long long>(clip));
            return;
        }
        const int ping = NetPlayers::BySlot(static_cast<int>(slot)).PingMs();
        const float age = ping > 0 ? static_cast<float>(ping) * 0.5f : 40.0f;
        const float sp = r && r->tc_ms > 0 && win > 0 ? static_cast<float>(r->tc_ms) / static_cast<float>(win) : 1.0f;
        float ph = age * sp / 1000.0f / dur;
        if (ph > 0.5f) ph = 0.5f;
        const bool full = gameplay::melee_duel_tl::Partner(slot);
        if (full) ph = 0.0f;
        const float bl = (overHalf || g_bystCall) ? 0.30f : full ? 0.18f : 0.12f;   // PS45_PIN_SW_BLEND
        const uint64_t res = engine::anim::AnimateFromSid(static_cast<StringId64>(ent),
            static_cast<StringId64>(clip), bl, ph);
        (void)res;   // logged only
        for (int l = 0; l < 4; ++l)
            gameplay::motion::MoRateDc(ent, sp);   // per-layer rate of the replica
        TO1_LOG("mpn: swing %s on slot %u's puppet (clip %llx at phase %.2f, speed x%.2f) -> %llx",
            r ? r->move : "?", slot, static_cast<unsigned long long>(clip),
            static_cast<double>(ph), static_cast<double>(sp), static_cast<unsigned long long>(res));
    }

    // ext mpn_end
    void End(const char* why, int notify)
    {
        (void)why;   // logged only
        if (!g.active) return;
        TO1_LOG("mpn: pin END (%s) after %d blow(s) on slot %u", why, g.blows, g.slot);
        g.active = false;
        g.qteOpen = false;
        g.qteOpenMs = g.qteEndMs = 0;
        g.pinRecentUntil = ClockMs() + 6000;
        g_fin.endMs = ClockMs();
        g.slot = 0;
        (void)notify;
    }

    // ---- the weapon put away for the pin (ext mpn_stow_weapon / mpn_stow_tick) ----
    struct Stow { uint64_t w = 0, endMs = 0, at = 0; int pend = 0, tries = 0; } g_stow;

    void StowWeapon(int set, int uset)
    {
        if (uset == set) return;
        const uint64_t held = PLAYER::GET_WEAPON_ID();
        const uint64_t cw = engine::backpack_prop::CurrentWeapon();
        const uint64_t w = held && held != ~0ULL ? held : (cw && cw != ~0ULL ? cw : 0);
        PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
        if (w) { g_stow.w = w; g_stow.pend = 1; g_stow.tries = 0; g_stow.endMs = 0; g_stow.at = ClockMs(); }
        TO1_LOG("mpn: pin with a melee weapon (%llx, set %d): put away instantly - the pin runs on the %s set, drawn back after it",
            static_cast<unsigned long long>(w), set, uset == core::kKnife ? "knife" : "fist");
    }

    // every frame: the stowed weapon stays away while the pin runs, back after it
    void StowTick(uint64_t now)
    {
        if (!g_stow.pend || !g_stow.w) return;
        if (g.active) {
            const uint64_t held = PLAYER::GET_WEAPON_ID();
            if (held == g_stow.w && g_stow.tries < 3) {
                PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
                g_stow.tries++;
            }
            return;
        }
        if (!g_stow.endMs) g_stow.endMs = now;
        if (net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f) {
            g_stow.pend = 0;
            return;
        }
        if (net::anim::paired::Active() && now - g_stow.endMs < 8000) return;   // the takedown plays first
        const uint64_t w = g_stow.w;
        g_stow.pend = 0;
        PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(w);
        TO1_LOG("mpn: pin over: stowed weapon %llx drawn back", static_cast<unsigned long long>(w));
    }

    // ---- the finisher hand-off (ext mpn_fin_*) -------------------------------------
    // The pin's last blow is the surface's own takedown. The ext re-plays the ctxdown
    // plan the pin started from; natively the takedown is picked fresh over the same
    // surface frame and started through ctxdown::Start.
    bool MyLoc8(float o8[8]);

    int PickTakedown(int slot, uint64_t vh, uint64_t apIn, float ap[7], int surf)
    {
        // a loaded wall / low-cover takedown row of our style that fits the bodies
        const int kind = surf == MPN_WALL ? 1 : 2;
        const uint64_t h = vh;
        float vl[8], me[8];
        if (!h || !MyLoc8(me)) return -1;
        const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
        if (!::engine::math::IsFinite(vt.Position.x)) return -1;
        vl[0] = vt.Position.x; vl[1] = vt.Position.y; vl[2] = vt.Position.z; vl[3] = 1.0f;
        vl[4] = vt.Rotation.x; vl[5] = vt.Rotation.y; vl[6] = vt.Rotation.z; vl[7] = vt.Rotation.w;
        const float V[3] = { vl[0], vl[1], vl[2] };
        (void)apIn;
        int best = -1; float bsc = 1e9f;
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
            const auto& r = gameplay::ctxdown::At(i);
            if (r.kind != kind) continue;
            if (r.nseg <= 0 || engine::anim::Len(SID("player"), r.seg[0].att) <= 0.0f) continue;
            const auto sp = gameplay::ctxdown::SpotsAt(i, h, g.ap, V, me, 0.0f);
            if (!sp.ok || sp.mv > 1.2f || sp.da > 1.4f) continue;
            const float sc = sp.mv + 0.5f * sp.da;
            if (sc < bsc) { bsc = sc; best = i; }
        }
        if (best >= 0) std::memcpy(ap, g.ap, sizeof g.ap);
        (void)slot;
        return best;
    }

    void FinSave()
    {
        g_fin.ok = g.active;
        g_fin.slot = static_cast<int>(g.slot);
        g_fin.endMs = 0;
        std::memcpy(g_fin.ap, g.ap, sizeof g_fin.ap);
    }

    // The ext maps EXS_* finisher labels to explus recipes. The EXS_* vocabulary
    // is a private generated header, so the native site derives the recipe from
    // the pin's weapon set instead.
    int FinisherLabelForSet(int set) noexcept
    {
        switch (set) {
        case core::kFist:   return 1;   // punch
        case core::k1HBlunt: return 2;  // heavy
        case core::k1HBlade: return 5;  // swing
        case core::k2H:     return 2;   // heavy
        case core::kKnife:  return 5;   // swing
        default:            return 0;   // grab
        }
    }

    void FinisherHook(int slot, uint64_t vh, const char* why)
    {
        (void)why;   // logged only
        int ok = 0;
        if (g.active) {
            net::audio::explus::FinisherLabel(FinisherLabelForSet(g.set), SID("player"));
            if (net::anim::psync::Active()) net::anim::psync::Abort("pin finisher", true, net::anim::psync::kAbNone);
            float ap[7];
            const int row = PickTakedown(slot, vh, 0, ap, g.surf);
            if (row >= 0) {
                float vl[8], me[8];
                vl[0] = vl[1] = vl[2] = 0.0f;
                const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(vh));
                if (::engine::math::IsFinite(vt.Position.x)) { vl[0] = vt.Position.x; vl[1] = vt.Position.y; vl[2] = vt.Position.z; }
                MyLoc8(me);
                const float pv[3] = { vl[0], vl[1], vl[2] }, ml[3] = { me[0], me[1], me[2] };
                ok = gameplay::ctxdown::Start(slot, gameplay::ctxdown::At(row).name, ap, pv, ml, 0) >= 0;
            }
        }
        if (!ok) Deliver(slot, g.blows - 1, "pin finisher refused - plain down hit");
        TO1_LOG("mpn: pin final blow on slot %d (%s): %s", slot, why,
            ok ? "the surface takedown started (ctxdown)" : "takedown refused - plain down hit");
        if (ok) return;
        End("lethal blow", 1);
    }

    bool MyLoc8(float o8[8])
    {
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        if (!::engine::math::IsFinite(t.Position.x)) return false;
        o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
        o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
        return true;
    }

 // namespace

bool Off() noexcept { return OffFlag(); }

bool Active() noexcept { return g.active && !Off(); }

uint64_t RingAt() noexcept
{
    // ext mpn_ring_at_f: the prompt's ring starts ring+grace before the contact
    const uint64_t span = static_cast<uint64_t>(core::RingMs(false)) + static_cast<uint64_t>(core::kGraceMs);
    const uint64_t r = g.qteEndMs > span ? g.qteEndMs - span : 0;
    return r < g.qteOpenMs ? g.qteOpenMs : r;
}

bool PressEdge()
{
    // ext mpn_press_edge: a fresh E / interact press
    const bool e = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("interact")) || engine::window::KeyDown('E');
    const bool edge = e && !g.prevPress;
    g.prevPress = e;
    return edge;
}

} // namespace gameplay::melee_duel_pin
