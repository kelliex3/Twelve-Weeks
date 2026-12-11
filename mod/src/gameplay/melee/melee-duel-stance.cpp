// melee_duel_stance.c transcribed to native engine conventions.
// DUEL FIGHTING STANCE between blows (v5-feel3). Presentation only: no position,
// timing, damage or window changes. Log "mst:".
// Opt-out `t2r-duel-no-stance.txt`; opt-in `t2r-duel-stance.txt`; re-read every 2 s.
// `mst_on`, `mst_pick`, `mst_busy`, `mst_stop`, `mst_drop`, `mst_note_move`,
// `mst_speed`, `mst_face`, `mst_body`, `mst_tick`, `mst_unarmed`.
// `mhr_animate`/`mhr_stop`, `psync_phase`, `mo_write`, `mhr`; native
// `gameplay::melee_dodge`, `net::anim::{paired,psync}`, `engine::padinject`,
// `engine::anim::AnimateFrom`, `LOCATOR`, `SID`, `gameplay::melee_duel`.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-duel-stance.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "net/game/net-engine.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "gameplay/melee/melee-duel-tl.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_stance {

    namespace {
        State g;                                   // g_mst
        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
    }

    // ---- native seams ---------------------------------------------------------------
    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend);  // native `mhr_animate`
    void MhrStop(uint64_t ent, uint64_t sid, float blend) { gameplay::melee_hit_react::MhrStop(ent, sid, blend); }
    float PsyncPhase(uint64_t ent, uint64_t sid); // native `psync_phase` (-1 unreadable)
    void MoWriteFace(uint64_t ent, float pos[3], float yaw); // `mo_write` MO_SRC("duel.stance_face")
    bool PadInjLeftStick(float* sx, float* sy);   // `padinj_left_stick`
    uint64_t DcWeapon() { return net::engine::GetPlayerWeaponId(NetPlayers::LocalPtr()); } // `dc_weapon`
    bool InMeleeAttack(uint64_t me) { return DC::Call<"character-in-melee-attack?">(static_cast<StringId64>(me)) != 0; } // `SID_IN_MELEE_ATTACK`
    bool DuelActive() { return gameplay::melee_duel::Active(); } // `mdu_on`
    int DuelSlot() { return gameplay::melee_duel::State().slot; }
    bool PeerUnarmed(int s);                      // `cd_dis_peer_weapon` + `mst_unarmed`
    bool PeerDowned(int s) { return NetPlayers::BySlot(s).dead; }   // `g_peer_downed`
    bool PuppetDeadHere(int s) { return NetPlayers::BySlot(s).dead; } // `g_puppet_dead_here`
    bool PsyncBusySlot(int s) { return net::anim::psync::BusySlot(s); } // `psync_busy_slot`
    bool PsyncOwn() { return net::anim::paired::Active() || net::anim::psync::Active(); } // `g_ps.role`
    uint64_t PuppetHandle(uint32_t s) { return NetPlayers::BySlot(static_cast<int>(s)).npcSid; } // `puppet_handle`
    bool PuppetLocator(uint64_t h, float out8[8]) {
        if (!h || !out8) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
        if (!std::isfinite(t.Position.x)) return false;
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    } // `puppet_locator`
    bool PlayerLocator(float out8[8]) {
        if (!out8) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        if (!std::isfinite(t.Position.x)) return false;
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    }   // `player_locator`
    float LocalHp() { return engine::local_player::Health(); }
    bool MatchLive() { return net::match::liveness::Live(); }
    bool Downed() { return net::match::downed::IsDown(); }
    float Uc4Yaw(const float loc8[8]) noexcept
    {
        const float fx = 2.0f*(loc8[4]*loc8[6] + loc8[7]*loc8[5]);
        const float fz = 1.0f - 2.0f*(loc8[4]*loc8[4] + loc8[5]*loc8[5]);
        return ::atan2f(fx, fz) * 57.29578f;    // `uc4_yaw`
    }
    bool MduSwingOn() { return gameplay::melee_duel::State().swOn; } // `g_mdu.sw_on`
    uint64_t MduPressMs() { return gameplay::melee_dodge::CadenceState().atkLockUntil; } // `g_mdg.press_ms`
    // `g_dtl`, `g_mhr.pd`, `g_mdg.pd`, `g_mdu.vsw_at` dtl/reaction seams.
    bool DtlRunning(int s); bool DtlQueued(int s); bool ReactionOrDodgeClip(int s); uint64_t MdgVswAt(int s);


    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend) {
        if (!ent || !sid) return 0;
        return engine::anim::AnimateFromSid(static_cast<StringId64>(ent), static_cast<StringId64>(sid), blend, phase);
    } // native `mhr_animate`
    float PsyncPhase(uint64_t ent, uint64_t sid) {
        if (!ent || !sid) return -1.0f;
        const auto& ps = net::anim::paired::Get();
        if (ps.move == sid && ps.role != 0) return 0.0f;
        return -1.0f;
    }            // native `psync_phase`
    void MoWriteFace(uint64_t ent, float pos[3], float yaw) {
        if (!ent || !pos) return;
        // Write a face locator for the entity at the given position/yaw.
        Quaternion q(0.0f, 0.0f, std::sin(yaw * 0.5f), std::cos(yaw * 0.5f));
        Vector3 p{pos[0], pos[1], pos[2]};
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent),
                                    MEMORY::ALLOC_BOUND_FRAME(p, q));
    } // `mo_write` MO_SRC("duel.stance_face")
    bool PadInjLeftStick(float* sx, float* sy) {
        if (!sx || !sy) return false;
        // Read the left stick from the virtual / real pad.
        return engine::pad::LeftStick(*sx, *sy);
    } // `padinj_left_stick`
    bool DtlRunning(int s) {
        (void)s;
        return gameplay::melee_duel_tl::On();
    }
    bool DtlQueued(int s) {
        return gameplay::melee_duel_tl::Queued(s);
    }
    bool ReactionOrDodgeClip(int) { return gameplay::melee_hit_react::ReactionActive(); }
    uint64_t MdgVswAt(int slot) {
        if (slot < 0 || slot >= kMaxPeers) return 0;
        return gameplay::melee_duel::State().swT0;
    }
    uint64_t MdgClipLen(uint64_t sid) {
        if (!sid) return 0;
        return static_cast<uint64_t>(engine::anim::Len(static_cast<StringId64>(sid), "") * 1000.0f);
    }
    // `mdg_clip_len`: native `engine::anim::Len`.
    // ---- mst_on --------------------------------------------------------------------
    bool MstOn()
    {
        const uint64_t now = NowMs();
        if (!g.cfgAt || now - g.cfgAt >= 2000) {
            g.cfgAt = now ? now : 1;
            // opt-in until fixed (keyboard moves never released it); `t2r-duel-no-stance.txt` off.
            const bool o = engine::flag::Present("t2r-duel-stance.txt") &&
                           !engine::flag::Present("t2r-duel-no-stance.txt");
            g.on = o;
        }
        return g.on && DuelActive();
    }

    bool Unarmed(uint64_t w) noexcept
    {
        return !w || w == ~0ULL || w == SID("abby-unarmed") || w == SID("ellie-unarmed");
    }
    bool PeerUnarmed(int s) {
        if (s < 0 || s >= kMaxPeers) return false;
        const NetPlayer& p = NetPlayers::BySlot(s);
        if (!p.IsActiveRemote() || !p.spawned || !p.npcSid) return false;
        // A peer is unarmed if their current weapon is a fist/unarmed SID.
        const uint64_t w = net::engine::GetPlayerWeaponId(reinterpret_cast<uintptr_t>(p.npcSid));
        return w == SID("abby-unarmed") || w == SID("ellie-unarmed") || w == 0;
    }   // `cd_dis_peer_weapon`

    // ---- mst_pick: first resident clip of kClips (asked once per load) -------------
    bool MstPick()
    {
        if (g.picked >= 0) return g.sid != 0;
        for (int i = 0; i < kClipCount; ++i) {
            const uint64_t sid = SID(kClips[i]);
            const float l = static_cast<float>(MdgClipLen(sid));   // `mdg_clip_len` -> `engine::anim::Len`; resident check
            if (!g.sid && l > 0.3f) { g.sid = sid; g.name = kClips[i]; g.len = l; }
        }
        g.picked = 1;
        return g.sid != 0;
    }

    // ---- mst_stop / mst_drop -------------------------------------------------------
    void MstStop(int k, float bl, const char*)
    {
        if (!g.b[k].on) return;
        MhrStop(g.b[k].ent, g.b[k].sid, bl);
        g.b[k].on = false; g.b[k].freeSince = 0;
    }
    void MstDrop(int k, const char*)
    {
        if (!g.b[k].on) return;
        g.b[k].on = false; g.b[k].freeSince = 0;   // new clip took the layer; no stop-animating
    }

    // ---- mst_speed (smoothed velocity, <200ms) ------------------------------------
    float MstSpeed(int k, const float* l, uint64_t now)
    {
        Body& b = g.b[k];
        if (b.pOk && now > b.lastT && now - b.lastT < 200) {
            const float dt = (float)(now - b.lastT) / 1000.0f;
            const float dx = l[0] - b.p[0], dz = l[2] - b.p[2], v = std::sqrt(dx*dx + dz*dz) / dt;
            b.spd += (v - b.spd) * 0.35f;
        } else b.spd = 0.0f;
        b.p[0]=l[0]; b.p[1]=l[1]; b.p[2]=l[2]; b.pOk=true; b.lastT=now;
        return b.spd;
    }

    // ---- mst_busy: why body k may not show the stance (nullptr = free) -------------
    const char* MstBusy(int k, uint32_t s, uint64_t now, float spd)
    {
        if (!MatchLive()) return "not in a match";
        if (k == 0) {
            if (DcWeapon() != SID("abby-unarmed")) return "not fists";
            if (Downed() || LocalHp() <= 0.0f) return "downed";
            if (PsyncOwn()) return "paired move";
            if (MduSwingOn()) return "swinging";
            if (InMeleeAttack(SID("player"))) return "melee move";
            if (MduPressMs() && now - MduPressMs() < 1000) return "dodging";
            if (now < g.hitUntil) return "hit";
            float sx = 0.0f, sy = 0.0f; if (PadInjLeftStick(&sx, &sy) && sx*sx + sy*sy > 0.09f) return "moving (stick)";
            if (spd > kSpeed) return "moving";
            return nullptr;
        }
        if (!PeerUnarmed((int)s)) return "not fists";
        if (PeerDowned((int)s) || PuppetDeadHere((int)s)) return "downed";
        if (PsyncBusySlot((int)s)) return "paired move";
        if (DtlRunning((int)s)) return "dtl clip";
        if (DtlQueued((int)s)) return "dtl queue";
        if (ReactionOrDodgeClip((int)s)) return "reaction / dodge clip";
        if (MdgVswAt((int)s) && now - MdgVswAt((int)s) < 700) return "its swing";
        if (spd > kSpeed) return "moving";
        return nullptr;
    }

    // ---- mst_face: turn body to face partner <= kTurnDps ---------------------------
    void MstFace(const float* me, const float* them, uint64_t, float dt)
    {
        const float dx = them[0] - me[0], dz = them[2] - me[2];
        if (dx*dx + dz*dz < 0.04f) return;
        const float want = ::atan2f(dx, dz);
        const float cur = Uc4Yaw(me) / 57.29578f;
        float dy = std::remainder(want - cur, 6.2831853f);
        if (std::fabs(dy) < 0.12f) return;                       // ~7 deg
        const float mx = kTurnDps / 57.29578f * dt; dy = dy > mx ? mx : dy < -mx ? -mx : dy;
        const float yaw = cur + dy;
        float l8[8] = { me[0], me[1], me[2], 1.0f, 0.0f, ::sinf(yaw*0.5f), 0.0f, ::cosf(yaw*0.5f) };
        MoWriteFace(SID("player"), l8, yaw);                     // `psync_bf_from_loc` + `mo_write`
    }

    // ---- mst_body ------------------------------------------------------------------
    void MstBody(int k, uint32_t s, uint64_t ent, const float* l, const float* other, uint64_t now)
    {
        Body& b = g.b[k];
        float dt = b.lastT && now > b.lastT ? (float)(now - b.lastT) / 1000.0f : 0.016f; if (dt > 0.1f) dt = 0.1f;
        const float spd = MstSpeed(k, l, now);
        const char* why = MstBusy(k, s, now, spd);
        if (b.on && b.ent != ent) { b.on = false; b.freeSince = 0; }   // a new puppet: respawn
        if (why) {
            if (b.on) {
                const bool took = std::strcmp(why,"paired move")==0 || std::strcmp(why,"dtl clip")==0 ||
                                  std::strcmp(why,"reaction / dodge clip")==0 || std::strcmp(why,"melee move")==0;
                if (took && k == 1) MstDrop(k, why);
                else MstStop(k, std::strcmp(why,"moving")==0 || std::strcmp(why,"moving (stick)")==0 ? kBlendWalk : kBlendMove, why);
            }
            b.freeSince = 0; return;
        }
        if (!b.freeSince) b.freeSince = now ? now : 1;
        if (!b.on) {
            if (now - b.freeSince < (uint64_t)kSettleMs) return;
            const uint64_t r = MhrAnimate(ent, g.sid, 0.0f, kBlendIn);
            if (r == ~0ULL) { b.freeSince = now + 2000; return; }
            b.on = true; b.ent = ent; b.sid = g.sid; b.t0 = now; b.loops = 0; b.starts++;
            return;
        }
        const float ph = PsyncPhase(ent, b.sid);
        if (ph < 0.0f && now - b.t0 > 300) { MstDrop(k, "another clip (the layer no longer has it)"); return; }
        if (ph >= kLoopPh) { MhrAnimate(ent, b.sid, 0.0f, kBlendIn); b.loops++; }   // crossfade restart
        if (k == 0) MstFace(l, other, now, dt);
    }

    // ---- mst_tick ------------------------------------------------------------------
    void Tick()
    {
        if (!MstOn()) { for (int k = 0; k < 2; ++k) if (g.b[k].on) MstStop(k, kBlendWalk, "switched off"); return; }
        const uint64_t now = NowMs();
        // hit taken resets
        const float hp = LocalHp();
        if (g.hpLast > 0.0f && hp < g.hpLast - 0.5f) { g.hitUntil = now + kHitHoldMs; if (g.b[0].on) MstStop(0, kBlendMove, "hit taken"); }
        g.hpLast = hp;
        const int duelSlot = DuelSlot();
        if (duelSlot < 0 || !MatchLive()) { for (int k = 0; k < 2; ++k) if (g.b[k].on) MstStop(k, 0.40f, "the duel ended"); return; }
        const uint32_t s = (uint32_t)duelSlot;
        if (g.b[1].on && g.slot != s) MstStop(1, kBlendWalk, "a new partner");
        g.slot = s;
        if (!MstPick()) return;
        const uint64_t h = PuppetHandle(s);
        float mb[16], pb[16];
        float me8[8], pl8[8];
        const bool haveMe = PlayerLocator(mb) && PlayerLocator(me8);
        const bool haveThem = h && PuppetLocator(h, pb) && PuppetLocator(h, pl8);
        if (!haveMe) return;   // no body locator this frame
        // `mst_body` on our body + partner puppet; locators `player_locator`/`puppet_locator`.
        MstBody(0, s, SID("player"), me8, haveThem ? pl8 : me8, now);
        if (haveThem) MstBody(1, s, h, pl8, me8, now);
    }

    void Reset() { g = State{}; }

    void NoteMove(bool started)
    {
        if (!started) return;
        if (g.b[0].on) { MhrStop(g.b[0].ent, g.b[0].sid, kBlendMove); g.b[0].on = false; g.b[0].freeSince = 0; }
        g.b[0].freeSince = 0;   // `mdu_swing_note`
    }

} // namespace gameplay::melee_duel_stance
