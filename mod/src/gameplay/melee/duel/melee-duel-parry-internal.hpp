#pragma once

#include "gameplay/melee/duel/melee-duel-parry.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "net/anim/paired.hpp"
#include "net/game/session/net-engine.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/hit/melee-hitfx.hpp"

#include <cstddef>
#include <cstdint>

// Shared between the melee-duel-parry TUs. The public surface is
// melee-duel-parry.hpp; this is the private seam: our parry state, the turn-lock
// cache and the small native helpers every part uses.
// ---- the generated duel tables (verbatim data already in the checkout) ----------
namespace {
#define CD_RAW_PAIR(att, vic, spd, cut) { att, vic, (spd), (cut) }
#include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#include "gameplay/melee/ctxdown-rows/mduel_parry.h"
}

namespace gameplay::melee_duel_parry {

    // ---- duel engine constants (melee_duel.c) -----------------------------------
    inline constexpr float kMduReach = 2.4f;   // ext MDU_REACH
    inline constexpr int   kMduSetN   = 5;      // MDU_NSET

    // ---- our state (ext g_mdp) ---------------------------------------------------
    // MSG_MEX header: [family][op][uid u16], then up to 12 payload bytes.
    // The duel family is 5; each melee owner has its own op set.
    inline constexpr uint8_t kMexFamily = 5;
#pragma pack(push, 1)
    struct MexHeader {
        uint8_t  family;
        uint8_t  op;
        uint16_t uid;
        uint8_t  payload[12];
    };
#pragma pack(pop)
    static_assert(sizeof(MexHeader) == 16, "MEX header");
    static_assert(offsetof(MexHeader, payload) == 4, "MEX payload offset");

    inline State g;

    // first-wins / clash-void rulings
    inline uint64_t gBeatenUntil = 0;
    inline int      gBeatenSlot = -1;
    inline uint64_t gVoidUntil = 0;
    inline int      gVoidSlot = -1;

    // turn lock
    inline int      gTl = 0;
    inline int      gTlSince = 0;
    inline const char* gTlNo = nullptr;
    inline uint64_t gTlUntil = 0;
    inline uint64_t gTlHookMs = 0;
    inline int      gTlHookN = 0;

    // the dry judge's cached inputs (g_mdp_in)
    struct TlCache {
        uint64_t frame = 0, keyT0 = 0;
        int keyRow = -1, keyS = -1, pos = 0, down = 0;
        float d = 99.0f, dot = -1.0f;
        int8_t ws[256] = {};
        int8_t par[kMduSetN] = {};
    };
    inline TlCache gIn;

    // misc native state
    inline bool     gPunchThud = false;
    inline uint64_t gSwingT0 = 0;
    inline uint64_t gNextMs = 0, gWinEnd = 0, gNextMove = 0;
    inline bool     gP31rOn = false; uint64_t gP31DirectMs = 0;
    inline bool     gMdfwuOn = false;
    inline bool     gPairOn = false;
    inline int      gPairRole = 0;
    inline int      gPairRow = -1;
    inline uint64_t gPairMs = 0;
    inline uint64_t gLockUntil = 0;
    inline uint64_t gInitUntil = 0;
    inline int      gMduRole = 0;
    inline int      gMduKind = 0;
    inline uint64_t gMduKillS = 0;

    inline uint64_t Ms() { return engine::frame::Ms(); }
    inline uint64_t Frame() { return engine::frame::Count(); }

    inline float LocalHp() { return engine::local_player::Health(); }
    inline bool  Downed() { return net::match::downed::IsDown(); }
    inline bool  MduPartnerOk(int s) { return s >= 0 && s < kMaxPeers; }

    inline bool Flag(const char* f) { return engine::flag::Present(f); }

    inline float Wrap180(float a) { return ::engine::math::WrapDegrees(a); }

    inline uint64_t Fnv64Rt(const char* s) noexcept
    {
        return s ? ToStringId64(s) : kFnvOffset64;
    }

    inline bool PsOurs() { return net::anim::paired::Get().role != 0 && net::anim::paired::Get().role != 3; } // PS_OURS
    inline int  PsRole() { return net::anim::paired::Get().role; }
    inline int  PsKind() { return net::anim::paired::Get().kind; }
    inline uint64_t PsUid() { return net::anim::paired::Get().uid; }

    // g_mdu accessors
    inline uint64_t MduSwT0() { return melee_duel::State().swT0; }
    inline bool MduSwLethal() { return melee_duel::State().swLethal; }

    // g_mdg accessors (melee_dodge cadence)
    inline uint64_t MdgCooldownUntil() { return gameplay::melee_dodge::CooldownUntil(); }
    inline uint64_t MdgPressMs() { return melee_dodge::CadenceState().atkLockUntil; }
    inline uint64_t MdgAtkLockUntil() { return melee_dodge::CadenceState().atkLockUntil; }
    inline const char* MdgBusy() { return gameplay::melee_dodge::MdgOwnClipOn() ? "dodge clip" : nullptr; }

    // dtl

    void HitFx(uint64_t ent, int kind)
    {
        if (!ent || ent == ~0ULL) return;
        // melee-hitfx single edge: resolve the body's slot and feed its owner.
        int slot = -1;
        if (ent == SID("player")) slot = net::session::MySlot();
        else for (int s = 0; s < kMaxPeers; ++s) if (NetPlayers::BySlot(s).npcSid == ent) { slot = s; break; }
        if (slot < 0) return;
        const uint64_t w = ent == SID("player")
            ? net::engine::GetPlayerWeaponId(NetPlayers::LocalPtr())
            : NetPlayers::BySlot(slot).puppetWeapon;
        gameplay::melee_hitfx::Note(static_cast<uint32_t>(slot), w, kind ? 40.0f : 20.0f);
    }

    // `mo_cam_sid` / `mo_write` MO_SRC
    inline const char* MoSrc(const char* name) { return name; }





} // namespace gameplay::melee_duel_parry
