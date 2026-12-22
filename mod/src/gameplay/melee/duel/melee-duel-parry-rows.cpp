// melee-duel-parry-rows.cpp - the generated duel tables, pair-row helpers and their sound cues.
// Part of the melee_duel_parry port (tools/ext/melee_duel_parry.c); the
// public surface is melee-duel-parry.hpp.

#include "engine/core/math.hpp"
#include "gameplay/melee/duel/melee-duel-parry-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/game/session/net-engine.hpp"
#include "net/protocol/net-protocol.hpp"
#include "engine/input/pad/padinject.hpp"
#include "sid/sid.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"
#include "gameplay/melee/duel/melee-beat.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "gameplay/melee/hit/melee-hitfx.hpp"
#include "gameplay/melee/env/motion.hpp"
#include "gameplay/melee/take/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_parry {

    const MduRow& MduRowAt(int i) noexcept
    {
        static thread_local MduRow r;
        const MduRowT& s = MDU_MOVES[i];
        r = MduRow{ s.move, s.set, s.kind, s.step, s.tc_ms, static_cast<int>(s.dist), 0 };
        return r;
    }

    int RowCount() noexcept { return static_cast<int>(MDP_ROWS_N); }

    const Row& RowAt(int i) noexcept
    {
        static thread_local Row r;
        const MdpRowT& s = MDP_ROWS[i];
        r = Row{ s.pair, s.aset, s.pcls, s.side, s.snd, s.aset, s.dur_ms, s.px_ms, s.sx_ms, s.mp };
        return r;
    }

    // ---- pair-row helpers -------------------------------------------------------------
    int Side(const MduRow& m) noexcept
    {
        const char* mv = m.move ? m.move : "";
        return std::strstr(mv, "left") || std::strcmp(mv, "fists-stun-combo-1") == 0 ? 0
             : std::strcmp(mv, "fists-stun-combo-2") == 0 || std::strcmp(mv, "1hblunt-stun-breaker-combo-2-breaker") == 0 ? 1
             : (m.step & 1) ? 1 : 0;
    }

    int Pcls(int bset, int aset) noexcept
    {
        if (bset == MDU_FIST) return 0;
        if (bset == MDU_KNIFE) return aset == MDU_FIST ? 3 : 1;
        if (bset == MDU_2H) return 2;
        return 1;
    }

    int RowOfPair(int pr) noexcept
    {
        if (pr < 0) return -1;
        const char* n = CdName(pr);
        if (!n) return -1;
        for (int i = 0; i < RowCount(); ++i)
            if (std::strcmp(n, MDP_ROWS[i].pair) == 0) return i;
        return -1;
    }

    bool IsPair(int pr) noexcept
    {
        return pr >= 0 && pr < ctxdown::Count() && ctxdown::At(pr).kind == 7 && RowOfPair(pr) >= 0;
    }

    int Pick(int aset, int side, int pcls, bool* exact) noexcept
    {
        static const int8_t AS[kMduSetN][3] = {
            { MDU_FIST, -1, -1 },
            { MDU_1HBLUNT, MDU_1HBLADE, MDU_KNIFE },
            { MDU_1HBLADE, MDU_KNIFE, MDU_1HBLUNT },
            { MDU_1HBLUNT, MDU_1HBLADE, MDU_KNIFE },
            { MDU_KNIFE, MDU_1HBLADE, MDU_1HBLUNT },
        };
        static const int8_t PC[4][4] = { { 0, 1, 2, 3 }, { 1, 2, 0, 3 }, { 2, 1, 0, 3 }, { 3, 1, 2, 0 } };
        if (aset < 0 || aset >= kMduSetN || pcls < 0 || pcls >= 4) return -1;
        for (int a = 0; a < 3; ++a) {
            if (AS[aset][a] < 0) break;
            for (int c = 0; c < 4; ++c)
                for (int sd = 0; sd < 2; ++sd)
                    for (int i = 0; i < RowCount(); ++i) {
                        const MdpRowT& r = MDP_ROWS[i];
                        if (r.aset != AS[aset][a] || r.pcls != PC[pcls][c] || r.side != (sd ? 1 - side : side)) continue;
                        const int pr = CdPairOfMove(SID(r.pair));
                        if (pr < 0 || !CdPairLoaded(pr)) continue;
                        if (exact) *exact = a == 0 && c == 0 && sd == 0;
                        return i;
                    }
        }
        return -1;
    }

    int RowExact(int aset, int side, int pcls) noexcept
    {
        for (int sd = 0; sd < 2; ++sd)
            for (int i = 0; i < RowCount(); ++i) {
                const MdpRowT& r = MDP_ROWS[i];
                if (r.aset != aset || r.pcls != pcls || r.side != (sd ? 1 - side : side)) continue;
                const int pr = CdPairOfMove(SID(r.pair));
                if (pr >= 0 && CdPairLoaded(pr)) return i;
            }
        return -1;
    }

    int RowFind(int aset, int side, int pcls) noexcept
    {
        for (int i = 0; i < RowCount(); ++i) {
            const MdpRowT& r = MDP_ROWS[i];
            if (r.aset != aset || r.pcls != pcls || r.side != side) continue;
            const int pr = CdPairOfMove(SID(r.pair));
            if (pr >= 0 && CdPairLoaded(pr)) return i;
        }
        return -1;
    }

    void Fam28(int aset, int pset, int* fa, int* fc, bool* exact) noexcept
    {
        const int c = pset == MDU_2H ? 2 : pset == MDU_FIST ? (aset == MDU_FIST ? 1 : 4) : 1;
        const int a = aset == MDU_FIST ? MDU_FIST
                    : (aset == MDU_KNIFE || c == 4) ? MDU_KNIFE
                    : aset == MDU_1HBLADE ? (c == 2 ? MDU_1HBLADE : MDU_KNIFE)
                    : MDU_1HBLUNT;
        if (fa) *fa = a;
        if (fc) *fc = c;
        if (exact) *exact = a == aset && pset != MDU_FIST && pset != MDU_KNIFE;
    }

    int Row28(int sw, int pset, float d, uint64_t h, bool* exact, float* auth) noexcept
    {
        if (exact) *exact = false;
        if (auth) *auth = 0.0f;
        if (sw < 0 || sw >= MduRowCount() || pset < 0 || pset >= kMduSetN) return -1;
        const MduRowT& m = MDU_MOVES[sw];
        int fa = 0, fc = 0, ex = 0;
        const int sd = Side(MduRowAt(sw));
        bool fex = false;
        Fam28(m.set, pset, &fa, &fc, &fex);
        ex = fex ? 1 : 0;
        const int r0 = RowFind(fa, sd, fc), r1 = RowFind(fa, 1 - sd, fc);
        int ri = r0 >= 0 ? r0 : r1;
        float a0 = 0.0f, a1 = 0.0f;
        if (h && d > 0.0f) {
            if (r0 >= 0) a0 = MduAuthDist(CdPairOfMove(SID(MDP_ROWS[r0].pair)), h);
            if (r1 >= 0) a1 = MduAuthDist(CdPairOfMove(SID(MDP_ROWS[r1].pair)), h);
            if (r0 >= 0 && r1 >= 0 && a0 > 0.0f && a1 > 0.0f &&
                ::engine::math::Abs(d - a0) > kStartOffM && ::engine::math::Abs(d - a1) <= kStartOffM)
                ri = r1;
        }
        if (exact) *exact = ex && ri >= 0 && ri == r0;
        if (auth) *auth = ri < 0 ? 0.0f : ri == r0 ? a0 : a1;
        return ri;
    }

    int RowFor(int sw, int pset) noexcept
    {
        if (!Ps27()) return Row28(sw, pset, -1.0f, 0, nullptr, nullptr);
        if (sw < 0 || sw >= MduRowCount() || pset < 0 || pset >= kMduSetN) return -1;
        const MduRowT& m = MDU_MOVES[sw];
        return RowExact(m.set, Side(MduRowAt(sw)), Pcls(pset, m.set));
    }

    int ClashWeStart(uint32_t slot, int myRow, int theirRow) noexcept
    {
        const bool lo = MexSelf() < static_cast<int>(slot);
        if (Flag("t2r-duel-parry-nearest.txt")) return lo ? 1 : 0;
        if (myRow < 0 || myRow >= MduRowCount() || theirRow < 0 || theirRow >= MduRowCount()) return -1;
        const int mine = RowFor(myRow, MDU_MOVES[theirRow].set);
        const int theirs = RowFor(theirRow, MDU_MOVES[myRow].set);
        if (mine >= 0 && theirs >= 0) return lo ? 1 : 0;
        if (mine >= 0) return 1;
        if (theirs >= 0) return 0;
        if (!Flag("t2r-duel-no-unarmed-clash.txt") && RowExact(MDU_FIST, 1, 0) >= 0) return lo ? 1 : 0;
        return -1;
    }

    bool ClashOk(int since, int til, int ow) noexcept
    {
        const int a = since < 0 ? -since : since;
        if (a <= kClashBaseMs) return true;
        return a <= ClashMs() && til - ow > kClashLeadMs;
    }

    // ---- sounds ------------------------------------------------------------------------
    void Cue(uint64_t at, uint64_t ent, int snd, int aset)
    {
        for (int i = 0; i < 6; ++i)
            if (!g.q[i].at) { g.q[i].at = at ? at : 1; g.q[i].ent = ent; g.q[i].snd = static_cast<int8_t>(snd); g.q[i].aset = static_cast<int8_t>(aset); return; }
    }

    void Fire(int i)
    {
        const uint64_t ent = g.q[i].ent;
        const int snd = g.q[i].snd, aset = g.q[i].aset;
        g.q[i].at = 0;
        if (!ent || ent == ~0ULL) return;
        const char* ev = snd == 0 ? "sfx-grab-face-skin"
            : (aset == MDU_1HBLUNT || aset == MDU_2H) ? "sfx-weapon-club-1h-clash-hit" : "sfx-weapon-hatchet-clash-hit";
        if (EsfxPlay(ev, ent, "spined")) return;
        if (snd == 0) { gPunchThud = true; MhrPunchAt(ent, 1, "duel parry"); gPunchThud = false; }
        else HitFx(ent, 0);
    }

    // ---- first-wins / void ---------------------------------------------------------------

} // namespace gameplay::melee_duel_parry
