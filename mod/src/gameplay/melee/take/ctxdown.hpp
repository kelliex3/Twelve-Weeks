#pragma once

#include <cstdint>

// Ported from tools/ext/ctxdown.c: the contextual melee down pair table (CD_PAIRS) and the
// pure helpers over it (CdBaseLen / CdSameMove / CdIsMove / CdHasPush / CdSegLen / CdFinLen /
// CdChainTotal). The melee hit that DOWNS a standing enemy looks at what is right behind the
// victim, the way TLOU2 single-player melee does for a fist "wall" / "low-cover" opener
// finisher: each row is a CHAIN of resident clip PAIRS (attacker half / victim half) played by
// psync on one clock.
//
// The row data is generated (tools/mv3/gen_duel_*.py) plus hand-authored; both live verbatim
// in gameplay/ctxdown-rows/ and are included into the table exactly as ctxdown.c includes
// them. Only the pure helpers are here: the picking / execution logic (the wall probe, the
// loaded check, the contextual swing) belongs to the ctxdown feature and is not part of this
// dependency module.

namespace gameplay::ctxdown {

    inline constexpr int kMaxSeg = 5;   // ext CD_MAXSEG

    // One segment of a chain: the pair of resident clips (attacker half / victim half), the
    // authored speed and the clip seconds played before the switch (0 = the shorter half's
    // whole clip). ext CdSeg.
    struct Seg {
        const char* att;
        const char* vic;
        float       spd;
        float       cut;
    };

    // One contextual-down row. ext CD_PAIRS element.
    inline constexpr int kPairPullout = 8;   // Pair::kind: prone pull-out

    struct Pair {
        const char* name;
        int         kind;       // 1 wall, 2 low cover / ledge, 3+ the dodge counters, 7 duel, 8 prone pull-out
        float       dmax;       // wall-dist-max of the move's start lambda
        float       end_s;      // the finisher's victim pelvis on the floor
        int         style;      // -1 unarmed fists, 3 = Ellie's knife set
        int         nseg;
        Seg         seg[kMaxSeg];
    };

    int         Count();
    // ext dc_lag_row: the victim half's start delay (s) of a dodge-counter pair
    // (a chain waits through segment 0 instead).
    float       VicLagOf(const Pair& p) noexcept;
    const Pair& At(int i);

    // "move~variant": the base name of a row (variants differ only in their push). ext CdBaseLen.
    int  BaseLen(const char* n);

    // Do rows a and b share a base name? ext CdSameMove.
    bool SameMove(int a, int b);

    // Is `base` the base name of row p? ext CdIsMove.
    bool IsMove(const char* base, int p);

    // Is row p a COMBO move (its first segment is the push, a "-hit" reaction pair)? ext CdHasPush.
    bool HasPush(int p);

    // Real-time length (s) of segment i: the shorter half / speed, capped by the segment's cut.
    // Reads the clips' durations through engine::anim::Len. ext CdSegLen.
    float SegLen(int p, int i);
    // ext cd_mf_intro: a finisher row ("mf-") with SP's intro - a 2-segment
    // chain (segment 0 is the attacker-only windup, segment 1 the -sync pair).
    bool  MfIntroOf(const Pair& p) noexcept;

    // The finisher's real seconds to the hand-off (pelvis on the floor + CD_SLIDE_EXTRA).
    // ext CdFinLen.
    float FinLen(int p);

    // The whole takedown in real seconds (the segments before the last + the finisher).
    // ext CdChainTotal.
    float ChainTotal(int p);

    // ---- pure pick / classify / anchor -------------------------------------------------
    // ext `cd_kind`: 1 wall, 2 low cover / ledge, 3+ dodge counters, 7 duel, 8 prone pull-out.
    // `kind==0` = open ground (no contextual down).
    enum class CtxKind : int {
        kOpen = 0, kWall = 1, kLowCover = 2, kDodgeCounter = 3,
        kWallCounter = 4, kLowCounter = 5, kDuel = 7, kPronePullOut = 8,
    };

    inline CtxKind KindOf(const Pair& p) noexcept
    {
        switch (p.kind) {
        case 1: return CtxKind::kWall;
        case 2: return CtxKind::kLowCover;
        case 3: return CtxKind::kDodgeCounter;
        case 4: return CtxKind::kWallCounter;
        case 5: return CtxKind::kLowCounter;
        case 7: return CtxKind::kDuel;
        case 8: return CtxKind::kPronePullOut;
        default: return CtxKind::kOpen;
        }
    }

    inline const char* KindName(CtxKind k) noexcept
    {
        switch (k) {
        case CtxKind::kWall: return "wall";
        case CtxKind::kLowCover: return "low cover";
        case CtxKind::kDodgeCounter: return "open ground";
        case CtxKind::kWallCounter: return "high wall";
        case CtxKind::kLowCounter: return "low cover";
        case CtxKind::kDuel: return "duel";
        case CtxKind::kPronePullOut: return "prone pull-out";
        default: return "open";
        }
    }

    // ---- style matching (ext cd_style_ok / CD_WSET_BASE) ------------------------------
    // A current style below kWsetBase is an exact row style (-1 fists, 3 knife); at or
    // above it, it is a weapon-set bit mask over the row styles 0..7.
    inline constexpr int kWsetBase = 100;
    inline bool StyleOk(int cur, int pairStyle) noexcept
    {
        if (cur >= kWsetBase)
            return pairStyle >= 0 && pairStyle < 8 && (((cur - kWsetBase) >> pairStyle) & 1) != 0;
        return cur == pairStyle;
    }

    // `cd_pick` per move: among same-move variants keep the one whose authored
    // start distance `p0` is nearest `idealWallDist` (SP "ideal wall distance").
    // `variantDmax` is each variant row's `dmax`. Returns the chosen row or -1.
    inline int PickVariant(const int* rows, const float* variantDmax, int n,
                           float idealWallDist) noexcept
    {
        if (!rows || n <= 0) return -1;
        int best = -1; float bestErr = 1e30f;
        for (int i = 0; i < n; ++i) {
            const float err = variantDmax ?
                (variantDmax[i] - idealWallDist) * (variantDmax[i] - idealWallDist) : 0.0f;
            if (err < bestErr) { bestErr = err; best = rows[i]; }
        }
        return best;
    }


// ---- native owner seam --------------------------------------------------------------
// `cd_go`: start a contextual down on `vicSlot`. Picks the row (name `name`, or a
// same-move variant via PickVariant), asks net::anim::pairshift::PgGate for the
// anti-wall shift, then `net::anim::psync::Start(kCtxdown)` + `paired::kCtxdown`.
// Returns the started row, or -1 (no row / gate blocked / psync refused). Placement
// + probes are the caller's native seam; `psync_pair_end` root-motion producer not
// in checkout (falls back to the plain gate, no fabricated ap).
int Start(int vicSlot, const char* name, const float ap7[7], const float pv[3],
          const float ml[3], int gun);

// A third-party hit breaks the ctxdown pair (psync::NoteThirdPartyHit passthrough).
void NoteThirdPartyHit(int slot);


    // ---- cd_spots (tools/ext/ctxdown.c) -----------------------------------------------
    // `cd_offset_at`; `cd_spots_at`; `cd_variant_score`. `mv`/`da` xz carried dists;
    // `saOut` attacker spot; `vyawOut` victim facing. false = clips' channels unreadable.
    bool OffsetAt(uint64_t ent, const char* clip, float p0, float c[8]) noexcept;
    struct Spots { bool ok=false; float mv=0, da=0; float sa[3]={}; float vyaw=0; };
    Spots SpotsAt(int pair, uint64_t h, const float ap7[7], const float V[3], const float me[3], float p0) noexcept;
    Spots SpotsSimple(int pair, uint64_t h, const float ap7[7], const float V[3], const float me[3]) noexcept;
    inline float VariantScore(float mv, float da) noexcept { return mv + 0.5f * da; }

} // namespace gameplay::ctxdown
