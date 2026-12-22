// melee-duel-pin-rows.cpp - the SP pin row table accessors and the pin delivery.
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
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/presentation/bloodbuild.hpp"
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

    int PairOfMove(uint64_t move)
    {
        for (int i = 0; i < ctxdown::Count(); ++i)
            if (SID(ctxdown::At(i).name) == move) return i;
        return -1;
    }
    bool CdPairLoaded(int i)
    {
        if (i < 0 || i >= ctxdown::Count()) return false;
        const auto& p = ctxdown::At(i);
        if (p.nseg <= 0) return false;
        for (int s = 0; s < p.nseg; ++s) {
            if (engine::anim::Len(SID("player"), p.seg[s].att) <= 0.0f) return false;
            if (engine::anim::Len(SID("player"), p.seg[s].vic) <= 0.0f) return false;
        }
        return true;
    }
    void Init()
    {
        if (g_rowInit) return;
        g_rowInit = 1;
        for (size_t i = 0; i < MPN_ROWS_N; ++i)
            g_rowCd[i] = PairOfMove(SID(MPN_ROWS[i].pair));
    }
    // ext mpn_borrow_off / mpn_row_borrowed
    bool BorrowOff() { return engine::flag::Present("t2r-no-pin-borrow.txt"); }
    bool RowBorrowed(int i)
    {
        return MPN_ROWS[i].set != core::kKnife && std::strncmp(MPN_ROWS[i].move, "switchblade-", 12) == 0;
    }
    // ext mpn_rows: the rows of one set / surface / kind (and step for a blow)
    int Rows(int set, int surf, int kind, int step, int* out, int max)
    {
        Init();
        int n = 0;
        for (size_t i = 0; i < MPN_ROWS_N && n < max; ++i)
            if (MPN_ROWS[i].set == set && MPN_ROWS[i].surf == surf && MPN_ROWS[i].kind == kind &&
                (kind == MPN_ENTER || MPN_ROWS[i].step == step) &&
                g_rowCd[i] >= 0 && CdPairLoaded(g_rowCd[i]) &&
                !(RowBorrowed(static_cast<int>(i)) && BorrowOff()))
                out[n++] = static_cast<int>(i);
        return n;
    }
    // ext mpn_max_step
    int MaxStep(int set, int surf)
    {
        int m = 0;
        for (int s = 1; s <= 4; ++s) {
            int r[1];
            if (Rows(set, surf, MPN_BLOW, s, r, 1)) m = s;
            else break;
        }
        return m;
    }
    // ext mpn_row_step: the blows cycle the set's combo steps
    int RowStep(int k)
    {
        int ms = MaxStep(g.set, g.surf);
        if (ms > core::kMaxBlows - 1) ms = core::kMaxBlows - 1;
        return ms < 1 ? 0 : (k - 1) % ms + 1;
    }

    // ext mpn_weapon: the pin's weapon (fists while ours is broken)
    uint64_t Weapon()
    {
        if (g.wbroke) return SID("abby-unarmed");
        const uint64_t w = engine::backpack_prop::CurrentWeapon();
        return (!w || w == ~0ULL) ? SID("abby-unarmed") : w;
    }
    // ext mpn_dmg: one blow of the pinner's class (the 2013 melee table)
    float Dmg(int k)
    {
        (void)k;
        return 20.0f;
    }

    // ext mpn_play: start the pair `row` of the pin on slot s (ap = the pin's wall frame)
    bool Play(int row, int s, uint64_t h, const float* ap, const char* tag)
    {
        (void)tag;   // logged only
        const int cd = g_rowCd[row];
        if (cd < 0 || gameplay::ctxdown::At(cd).nseg <= 0) return false;
        const uint64_t w = Weapon(), mel = w == SID("abby-unarmed") ? 0 : w;
        const float vlDur = engine::anim::Len(static_cast<StringId64>(h), gameplay::ctxdown::At(cd).seg[0].vic);
        float endS = vlDur > 0.3f ? vlDur - 0.15f : 1.2f;
        if (endS > 1.5f) endS = 1.5f;
        if (endS < 0.7f) endS = 0.7f;
        if (net::anim::psync::Role() == 2) { TO1_LOG("mpn: %s refused: we are the victim half of a running pair", tag); return false; }
        DC::Call<"cancel-melee-action">(SID("player"));
        if (!net::anim::psync::Start(net::anim::psync::kCtxdown, static_cast<uint32_t>(s),
                gameplay::ctxdown::At(cd).seg[0].att, gameplay::ctxdown::At(cd).seg[0].vic,
                ap, endS, 0, 0xff, mel, SID(gameplay::ctxdown::At(cd).name))) {
            TO1_LOG("mpn: psync refused %s", tag);
            return false;
        }
        g.pairEndMs = ClockMs() + static_cast<uint64_t>(endS * 1000.0f);
        std::memcpy(g.ap, ap, sizeof g.ap);
        TO1_LOG("mpn: %s: pair %s = %s on us + %s on slot %d, hand-off %.2f s", tag,
            gameplay::ctxdown::At(cd).name, gameplay::ctxdown::At(cd).seg[0].att,
            gameplay::ctxdown::At(cd).seg[0].vic, s, static_cast<double>(endS));
        return true;
    }

    // ext mpn_deliver: blow k through the normal hit path
    void Deliver(int s, int k, const char* why)
    {
        (void)why;   // logged only
        if (s < 0 || s >= kMaxPeers) return;
        const NetPlayer& p = NetPlayers::BySlot(s);
        if (!p.npcSid) return;
        const uintptr_t vic = static_cast<uintptr_t>(DcManager::LookupObject(p.npcSid));
        const uintptr_t att = NetPlayers::LocalPtr();
        if (!vic) return;
        const float dmg = Dmg(k);
        // ext bb_melee_note: the pin blow's wound class on the victim's screen.
        {
            namespace bb = net::match::bloodbuild::core;
            const int mc = bb::MeleeClassOf(bb::BaseWeapon(Weapon()));
            net::match::bloodbuild::NoteMeleeBlow(s,
                mc == bb::k1HBlade || mc == bb::kMachete);
        }
        net::hooks::PuppetTeleportScope allow;
        net::engine::FireAttack(vic, att, Weapon(), 0, dmg, false);
        TO1_LOG("mpn: blow %d dealt %.0f to slot %d (%s)", k + 1, static_cast<double>(dmg), s, why);
    }

} // namespace gameplay::melee_duel_pin
