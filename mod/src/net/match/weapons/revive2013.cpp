#include "engine/core/time/frame.hpp"
#include "net/match/weapons/revive2013.hpp"
#include "net/match/flow/match.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/script/script.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/config/window.hpp"
#include "engine/input/pad/pad.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid.hpp"

#include <windows.h>

namespace net::match::revive2013 {

    namespace {

        struct Runtime {
            int vic = 0;                // our own body is the revived half
            int unarm = 0;              // reviver holstered weapon (native seam)
            uint64_t unarmTried = 0;    // the weapon already put away this move
            uint64_t t0 = 0;
            uint32_t uid = 0;
            bool fin = false;           // revive booked -> FINISH segment
            uint64_t finMs = 0;
            bool rvnr = false;          // kneel help-up chain
            bool prone = false;         // prone reviver / prone variant
            uint32_t rvnrSet = 0;
        };

        Runtime g;

        const net::anim::paired::State& Ps() { return net::anim::paired::Get(); }

        // ext RV_TAIL_MS: FINISH when the revive is due within this window.
        constexpr double kTailMs = 800.0;

        // ext RvLoopTail: the loop ran out before the revive's due time -
        // FINISH instead of a second give.
        bool LoopTail(uint64_t now) noexcept
        {
            if (!VictimMove()) return false;
            const double due = static_cast<double>(g.t0) + core::kReviveSeconds * 1000.0;
            const double left = due - static_cast<double>(now);
            if (!(left > 0.0) || left > kTailMs) return false;
            TO1_LOG("[REVIVE2013] loop ran out %.0f ms before the revive's due time - FINISH\n",
                left);
            return true;
        }

        // ext RvPsStarted: the move plays here - uid / t0 (already set by Start).
        // The ext's UC4 loop stop on the victim puppet has no native owner yet.
        void PsStarted() noexcept
        {
            g.uid = Ps().uid;
            g.t0 = engine::frame::Ms();
        }

        // ext RvRawInput: any movement / aim / fire / button input of the local
        // player, through the engine input abstractions.
        bool RawInput() noexcept
        {
            if (!engine::window::Focused()) return false;
            static const int kKeys[] = {
                'W', 'A', 'S', 'D', VK_LBUTTON, VK_RBUTTON, VK_SPACE,
                VK_LSHIFT, VK_LCONTROL, 'C'
            };
            for (const int k : kKeys)
                if (engine::window::KeyDown(k)) return true;
            float lx = 0.0f, ly = 0.0f;
            if (engine::pad::LeftStick(lx, ly)
                && (lx > 0.37f || lx < -0.37f || ly > 0.37f || ly < -0.37f))
                return true;   // stick past the dead zone
            return engine::pad::MeleeHeld() || engine::pad::DodgeHeld();
        }

    } // namespace

    // ---- sidecars ------------------------------------------------------------

    bool Off() { return engine::flag::Present("t2r-old-revive.txt"); }   // old gesture hand-out
    bool ReviveNr() { return !engine::flag::Present("t2r-revive-2013.txt"); }   // kneel help-up; sidecar = 2013 pair
    bool ProneReviver() { return g.prone; }

    // ---- pure timing (also in revive2013-core.hpp) --------------------------

    double LeftMs(int /*vic*/, float progress, float sum)
    {
        if (sum <= 0.0f) return core::kReviveSeconds * 1000.0;
        const double left = (1.0 - progress) / sum * 1000.0;
        return left > 0.0 ? left : 0.0;
    }

    // ---- psync pair (ENTER -> LOOP -> FINISH), native `paired` bridge -------

    bool Start(uint32_t vic)
    {
        if (Off()) return false;
        if (vic >= kMaxNetPlayers) return false;
        if (net::match::downed::IsDown()) return false;                 // reviver can't be downed
        if (!net::match::Get().InLiveMatch()) return false;

        // ext RvPsStart: the prone flag is read FIRST (a refused pair must not
        // leave it stale) - a prone reviver stays prone: arm-only reach
        // gesture, no crouch pair, no stance change.
        {
            const uint64_t pr = PLAYER::IS_PRONE(0);
            g.prone = pr != ~0ULL && (pr & 0xff) != 0;
        }
        if (g.prone) {
            TO1_LOG("[REVIVE2013] prone reviver - prone variant (arm-only gesture, no pair)\n");
            return false;
        }

        // ext RvPsStart: the anchor check. The revived's net position is
        // preferred over its (lagging) puppet locator, and an anchor more than
        // 3 m from us is stale - the pair is refused.
        {
            const uintptr_t loc = LOCATOR::GET_LOCATOR(SID("player"));
            if (!loc) return false;
            const Vector3 mp = LOCATOR::GET_LOCATOR_POSITION(loc);
            const Quaternion mq = LOCATOR::GET_LOCATOR_ROTATION(loc);
            const NetPlayer& vp = NetPlayers::BySlot(static_cast<int>(vic));
            if (!vp.hasState)
                return false;
            const PlayerNetState& s = vp.State();
            float dx = mp.x - s.posX, dz = mp.z - s.posZ;
            const float d2 = dx * dx + dz * dz;
            if (d2 > 3.0f * 3.0f) {
                TO1_LOG("[REVIVE2013] anchor of slot %u is %.1f m away (stale puppet locator) - no pair\n",
                    vic, std::sqrt(d2));
                return false;
            }
            if (d2 < 0.2f * 0.2f) {      // standing on them: the way we face
                dx = 2.0f * (mq.x * mq.z + mq.w * mq.y);
                dz = 1.0f - 2.0f * (mq.x * mq.x + mq.y * mq.y);
            }
            const float yaw = std::atan2(dx, dz);
            TO1_LOG("[REVIVE2013] ENTER on slot %u (reviver %.2f m away, yaw %.0f)\n",
                vic, std::sqrt(d2), yaw * 57.29578f);
        }

        // ext RvPsStart: the carrier clip must be loaded, else the old gesture.
        if (!(::engine::anim::Len(SID("player"), "revive-enter") > 0.0f)) {
            TO1_LOG("[REVIVE2013] revive-enter clip is not loaded - the old gesture hand-out\n");
            return false;
        }

        // kneel help-up chain when `revive_nr` clips are loaded; native table seam.
        g.rvnr = ReviveNr();
        g.rvnrSet = g.prone ? 1u : 0u;

        net::anim::paired::BeginRevive(
            net::session::MySlot(),
            static_cast<int>(vic),
            NetPlayers::BySlot(vic).npcSid,
            SID("revive-enter"),
            core::kReviveSeconds);

        g.t0 = engine::frame::Ms();
        g.uid = Ps().uid;
        g.fin = false;

        // ext RvUnarm: put the reviver's weapon away for the move (once).
        const uint64_t cur = PLAYER::GET_WEAPON_ID();
        if (cur && cur != ~0ULL && cur != SID("abby-unarmed") && !g.unarm) {
            g.unarm = 1;
            g.unarmTried = cur;
            PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
            // ext FemUnarmEmptyHands: the hands are held empty for the move -
            // the punch's melee unholster must not draw the fists back.
            (void)DC::Call<"player-disable-unholstering">();
        }
        return true;                                                    // no raw psync; `paired::kRevive`
    }

    void Cancel(const char* why)                                        // `psync_abort`, both halves blend out
    {
        TO1_LOG("[REVIVE2013] cancel: %s\n", why ? why : "?");
        if (MoveMine() && !g.fin) net::anim::paired::End(true);
    }

    bool Complete(uint32_t who)                                         // `rv_ps_complete`
    {
        if (!MoveMine() || Ps().vic != static_cast<int>(who)) return false;
        if (!g.fin) { g.fin = true; g.finMs = engine::frame::Ms(); }
        return true;                                                    // a move of ours handles the stand-up
    }

    void FinishRemote(uint32_t target)                                  // `rv_ps_finish_remote` (MSG_REVIVE)
    {
        if (!MoveActive() || Ps().vic != static_cast<int>(target) || g.fin) return;
        g.fin = true;
        g.finMs = engine::frame::Ms();
    }

    // ---- revive sound (ext Rvsnd*): the engine's bandage foley on the body ----
    // The PCM-mixer half needs the private heal blob, which is not in this tree.
    uint64_t g_rvsndNext[kMaxNetPlayers] = {};
    bool     g_rvsndOn[kMaxNetPlayers] = {};

    // ext RvsndValid: a revive of slot t is really running (as far as this
    // screen can tell; the reach-table half is owned by downed-state).
    bool RvsndValid(uint32_t t, uint64_t /*now*/)
    {
        if (t >= kMaxNetPlayers) return false;
        const int me = net::session::MySlot();
        if (static_cast<int>(t) == me) {
            if (!net::match::downed::IsDown() || net::match::downed::LocalDying()
                || engine::local_player::Health() <= 0.0f) return false;
        } else {
            if (net::match::downed::PeerState(static_cast<uint8_t>(t))
                    != net::match::downed::kStateDown)
                return false;
            if (!NetPlayers::BySlot(static_cast<int>(t)).npcSid) return false;
        }
        const auto& ps = Ps();
        if (ps.kind == net::anim::paired::kRevive && ps.role
            && ps.vic == static_cast<int>(t) && g.fin)
            return false;   // booked: both stand up, the work is done
        return true;
    }

    // ext RvsndCut: the engine one-shots are left to expire (no native stop seam).
    void RvsndCut(uint32_t t) { g_rvsndOn[t] = false; }

    // ext RvsndTick: play the alternating bandage foley on each revived body.
    void RvsndTick()
    {
        if (engine::flag::Present("t2r-no-revive-sound.txt")) {
            for (uint32_t t = 0; t < kMaxNetPlayers; ++t) RvsndCut(t);
            return;
        }
        const uint64_t now = engine::frame::Ms();
        const int me = net::session::MySlot();
        static unsigned alt;
        for (uint32_t t = 0; t < kMaxNetPlayers; ++t) {
            if (!RvsndValid(t, now)) { RvsndCut(t); continue; }
            if (!g_rvsndOn[t]) { g_rvsndOn[t] = true; g_rvsndNext[t] = 0; }
            if (now < g_rvsndNext[t]) continue;
            const uint64_t ent = static_cast<int>(t) == me
                ? SID("player") : NetPlayers::BySlot(static_cast<int>(t)).npcSid;
            if (!ent) continue;
            const bool rt = (alt++ & 1) != 0;
            (void)AUDIO::PLAY_SOUND_AT_JOINT(
                SID(rt ? "sfx-bandage-ellie-rt-forearm-2-wraps"
                       : "sfx-bandage-ellie-lt-bicep-2-wraps"),
                ent, SID("spined"), 0, 0);
            g_rvsndNext[t] = now + (rt ? 2550 : 2250);
        }
    }

    // ext RvUnarmEnd: release the unarm hold - the weapon draws again after the move.
    static void UnarmEnd()
    {
        if (!g.unarm)
            return;
        g.unarm = 0;
        g.unarmTried = 0;
    }

    // ext RvAborted: an aborted reviver hands the old reach gesture back to the
    // downed sender (the wire is NEVT_REACH 0x47 [target][1][secs x10][pair]).
    static void Aborted(int role, uint32_t from)
    {
        if (role != 1 || from >= kMaxNetPlayers)
            return;
        if (net::match::downed::PeerState(static_cast<uint8_t>(from))
            != net::match::downed::kStateDown)
            return;
        const float rs = core::kReviveSeconds * 10.0f;
        const uint8_t b[4] = {
            static_cast<uint8_t>(from), 1,
            static_cast<uint8_t>(rs > 255.0f ? 255 : rs), 0
        };
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_REACH),
            b, sizeof b, kBroadcastSlot);
    }

    void Ended(const char* why, bool cancelled)                         // `rv_ps_ended`
    {
        TO1_LOG("[REVIVE2013] move over (%s, %s) - role %d\n",
            why ? why : "?", cancelled ? "cancelled" : "ran to its end", Ps().role);
        if (cancelled && MoveMine() && Ps().vic >= 0)
            Aborted(1, static_cast<uint32_t>(Ps().vic));
        net::anim::paired::End(cancelled);
    }

    bool MoveActive() { return Ps().role != 0 && Ps().kind == net::anim::paired::kRevive; }

    // ext RvPupSlot: that slot's puppet is the revived of the running move.
    // (The ext's PsyncBusySlot check is the move being active, which is the
    // same condition here.)
    bool PupSlot(uint32_t sl)
    {
        return sl < kMaxNetPlayers && MoveActive() && Ps().vic == static_cast<int>(sl);
    }

    // ext RvReviverSlot: the reviver half of the running move is a hittable
    // standing body.
    bool ReviverSlot(uint32_t sl)
    {
        return sl < kMaxNetPlayers && MoveActive() && Ps().att == static_cast<int>(sl);
    }
    bool MoveMine()   { return Ps().role == 1 && Ps().kind == net::anim::paired::kRevive; }
    bool VictimMove() { return Ps().role == 2 && Ps().kind == net::anim::paired::kRevive; }
    bool ProneMove()  { return g.rvnr && g.rvnrSet == 1 && MoveActive(); }

    // ---- revived side --------------------------------------------------------

    bool VictimBegin(uint32_t slot)                                     // `rv_victim_begin`
    {
        if (Off() || slot >= kMaxNetPlayers) return false;
        if (!net::match::downed::IsDown()) return false;                // lying downed, alive
        if (!net::match::Get().InLiveMatch()) return false;
        g.vic = 1;
        return true;                                                    // `paired` victim half; no raw `uc4_stop`
    }

    void VictimCancel(const char* why)
    {
        TO1_LOG("[REVIVE2013] victim cancel: %s\n", why ? why : "?");
        g.vic = 0;
    }

    // ---- per frame -----------------------------------------------------------

    void Tick(uint64_t now)
    {
        RvsndTick();
        if (!MoveActive()) { g.vic = 0; g.fin = false; UnarmEnd(); return; }
        if (VictimMove() && !g.fin && LoopTail(now)) { g.fin = true; g.finMs = now; }

        // ext RvpTick: the abort conditions (a dead / gone body, a half that is
        // no longer down) end the move on every screen, nothing applied.
        const auto& ps = Ps();
        if (VictimMove()) {
            if (engine::local_player::Health() <= 0.0f || net::match::downed::LocalDying()) {
                net::anim::paired::End(true);       // the revived died / is executed
                g.vic = 0;
                return;
            }
            if (!g.fin && !net::match::downed::IsDown()) {
                net::anim::paired::End(true);       // we are not down any more
                g.vic = 0;
                return;
            }
        }
        if (MoveMine() && !g.fin
            && (net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f)) {
            net::anim::paired::End(true);           // the reviver went down
            return;
        }
        {
            const int sl[2] = { ps.att, ps.vic };
            for (int k = 0; k < 2; ++k) {
                if (sl[k] < 0 || sl[k] >= kMaxNetPlayers
                    || sl[k] == net::session::MySlot()) continue;
                const NetPlayer& np = NetPlayers::BySlot(sl[k]);
                if (!np.active || np.dead) {
                    net::anim::paired::End(true);   // the other body is gone / dead
                    return;
                }
            }
            if (!g.fin && ps.vic >= 0 && ps.vic < kMaxNetPlayers
                && ps.vic != net::session::MySlot()
                && net::match::downed::PeerState(static_cast<uint8_t>(ps.vic))
                    != net::match::downed::kStateDown
                && now - g.t0 > 500) {
                net::anim::paired::End(true);       // the revived is not down any more
                return;
            }
        }
        // ext RvpTick: once the revive is booked, any input of the revived cuts
        // the stand-up half at once and gives control back.
        if (g.vic && g.fin && engine::frame::Ms() - g.finMs > 200 && RawInput()) {
            net::anim::paired::End(true);
            g.vic = 0;
            return;
        }
        if (g.unarm) {
            // ext FemUnarmTick: no unholster while the move runs; a weapon that
            // still shows up in the hand is put away again (once per id).
            (void)DC::Call<"player-disable-unholstering">();
            const uint64_t held = PLAYER::GET_WEAPON_ID();
            if (held && held != ~0ULL && held != g.unarmTried) {
                g.unarmTried = held;
                PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
            }
        }
        // ext pair tick: the revived's screen keeps only the camera, and
        // neither half may interact with a cabinet / pickup during the move.
        if (VictimMove()) {
            PADINPUT::DISABLE_COMMANDS(SID("camera"), SID("camera"));
            (void)DC::Call<"disable-interact-one-frame">();
        } else if (MoveMine()) {
            (void)DC::Call<"disable-interact-one-frame">();
        }
    }

    void Reset() { g = Runtime{}; }

} // namespace net::match::revive2013
