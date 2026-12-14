// ported from tools/ext/ctxdown.c (CD_PAIRS + the pure helpers over it)

#include "gameplay/melee/take/ctxdown.hpp"

#include "engine/script/anim/anim-prims.hpp"
#include "sid/sid.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/pairshift.hpp"
#include "net/anim/psync.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"

#include <cstring>

namespace gameplay::ctxdown {

    namespace {

        // ---- the row data ----------------------------------------------------------------
        // The same macro vocabulary ctxdown.c defines before including its generated rows.
        // CD_*_PAIR are data-shaping macros (SCREAMING_SNAKE_CASE per the mod convention).

#define CD_ABBY_PAIR(base, spd, cut) \
    { "abby-fist-" base "--abby", "abby-fist-" base "--npc-f", (spd), (cut) }
#define CD_ELLIE_PAIR(base, spd, cut) \
    { "ellie-knife-" base "--ellie", "ellie-knife-" base "--npc-f", (spd), (cut) }
#define CD_RAW_PAIR(att, vic, spd, cut) { att, vic, (spd), (cut) }
#define CD_WPN_PAIR(base, spd, cut) \
    { "ellie-" base "--ellie", "ellie-" base "--npc-f", (spd), (cut) }
#define CD_WPNA_PAIR(base, spd, cut) \
    { "abby-" base "--abby", "abby-" base "--npc-f", (spd), (cut) }

        // The generated row macros (tools/mv3/gen_duel_*.py), verbatim data.
#include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#include "gameplay/melee/ctxdown-rows/mduel_fin.h"
#include "gameplay/melee/ctxdown-rows/mduel_pins.h"
#include "gameplay/melee/ctxdown-rows/pullout_rows.h"
#include "gameplay/melee/ctxdown-rows/mduel_parry.h"

        // ext CD_PAIRS[] -- the hand-authored rows plus the generated row macros, verbatim
        // from ctxdown.c (rows 197-570). Same include technique as the ext.
        const Pair kPairs[] = {
#include "gameplay/melee/ctxdown-rows/cd-pairs.inc"
        };

        constexpr int kCount = static_cast<int>(sizeof kPairs / sizeof kPairs[0]);

        // ext CD_SLIDE_EXTRA: the victim went to the downed pose too instantly, the slide
        // plays a bit longer.
        constexpr float kSlideExtra = 0.70f;

    }

    int Count()
    {
        return kCount;
    }

    const Pair& At(int i)
    {
        return kPairs[i];
    }

    int BaseLen(const char* n)
    {
        const char* t = std::strchr(n, '~');
        return t ? static_cast<int>(t - n) : static_cast<int>(std::strlen(n));
    }

    bool SameMove(int a, int b)
    {
        const int la = BaseLen(kPairs[a].name);
        return la == BaseLen(kPairs[b].name)
            && !std::strncmp(kPairs[a].name, kPairs[b].name, static_cast<size_t>(la));
    }

    bool IsMove(const char* base, int p)
    {
        const int l = BaseLen(kPairs[p].name);
        return static_cast<int>(std::strlen(base)) == l
            && !std::strncmp(base, kPairs[p].name, static_cast<size_t>(l));
    }

    bool HasPush(int p)
    {
        return kPairs[p].nseg > 1
            && std::strstr(kPairs[p].seg[0].att, "-enter") != nullptr
            && std::strstr(kPairs[p].seg[0].att, "-hit") != nullptr;
    }

    float SegLen(int p, int i)
    {
        const Seg& s = kPairs[p].seg[i];
        const float a = engine::anim::Len(SID("player"), s.att);
        const float v = engine::anim::Len(SID("player"), s.vic);
        const float spd = s.spd > 1.001f ? s.spd : 1.0f;
        float l = a < v ? a : v;
        if (s.cut > 0.0f && s.cut < l)
            l = s.cut;
        return l / spd;
    }

    float FinLen(int p)
    {
        const Pair& r = kPairs[p];
        if (r.kind >= 3)
            return r.end_s;         // dodge counter rows: the hand-off is the row's end
        const int l = r.nseg - 1;
        const float a = engine::anim::Len(SID("player"), r.seg[l].att);
        const float v = engine::anim::Len(SID("player"), r.seg[l].vic);
        const float m = a < v ? a : v;
        float want = r.end_s + kSlideExtra;
        if (m > 0.0f && want > m - 0.05f)
            want = m - 0.05f;
        return want > r.end_s + 0.10f ? want : r.end_s + 0.10f;
    }

    float ChainTotal(int p)
    {
        float t = 0.0f;
        for (int i = 0; i + 1 < kPairs[p].nseg; i++)
            t += SegLen(p, i);
        return t + FinLen(p);
    }

    int Start(int vicSlot, const char* name, const float ap7[7], const float pv[3],
              const float ml[3], int gun)
    {
        if (!name || !ap7) return -1;
        int row = -1;
        for (int i = 0; i < Count(); ++i) if (At(i).name && !std::strcmp(At(i).name, name)) { row = i; break; }
        // same-move variant: match base name
        if (row < 0) {
            for (int i = 0; i < Count(); ++i) if (IsMove(name, i)) { row = i; break; }
        }
        if (row < 0) return -1;

        const Pair& p = At(row);
        // anti-wall shift first
        float ap1[7]; std::memcpy(ap1, ap7, sizeof ap1);
        const int gate = net::anim::pairshift::PgGate(
            static_cast<uint32_t>(vicSlot), p.nseg > 0 ? p.seg[0].att : p.name,
            p.nseg > 0 ? p.seg[0].vic : p.name, ap1, pv, ml, gun, "ctxdown");
        if (gate == 0) return -1;   // blocked -> no ctxdown (plain melee instead)
        // take verified shift profile
        float S[6][2]; float tend = 0.0f; bool dyn = false;
        net::anim::pairshift::PwsTake(static_cast<uint32_t>(vicSlot),
            p.nseg > 0 ? p.seg[0].att : p.name, p.nseg > 0 ? p.seg[0].vic : p.name,
            ap1, S, &tend, &dyn);

        const uint64_t vicSid = vicSlot >= 0 && vicSlot < kMaxNetPlayers
            ? NetPlayers::BySlot(vicSlot).npcSid : 0;
        const float killS = ChainTotal(row);
        const uint64_t mv = p.name ? SID(p.name) : 0;   // the move's clip name, the ext's fnv64

        net::anim::paired::BeginCtxdown(net::session::MySlot(), vicSlot, vicSid, mv, killS);
        const bool ok = net::anim::psync::Start(static_cast<int>(net::anim::psync::kCtxdown),
            static_cast<uint32_t>(vicSlot), p.nseg > 0 ? p.seg[0].att : p.name,
            p.nseg > 0 ? p.seg[0].vic : p.name, ap1, killS, 0,
            net::anim::psync::kPairMelee, 0, mv);
        if (!ok) { net::anim::paired::End(true); return -1; }
        return row;
    }

    void NoteThirdPartyHit(int slot)
    {
        net::anim::psync::NoteThirdPartyHit(slot);
    }

    bool OffsetAt(uint64_t ent, const char* clip, float p0, float c[8]) noexcept
    {
        if (!clip) return false;
        const uint64_t sid = SID(clip);
        if (p0 <= 0.0005f)
            return engine::anim::PsyncOffset(ent, sid, c);
        const float L = engine::anim::Len(SID("player"), clip);
        if (L <= 0.0f) return false;
        return engine::anim::PsyncExpected(ent, sid, p0 / L, c);
    }

    Spots SpotsAt(int pair, uint64_t h, const float ap7[7], const float V[3],
                  const float me[3], float p0) noexcept
    {
        Spots r;
        if (pair < 0 || pair >= Count())
            return r;
        const Pair& p = At(pair);
        const char* vicClip = p.nseg > 0 ? p.seg[0].vic : p.name;
        const char* attClip = p.nseg > 0 ? p.seg[0].att : p.name;
        float cv[8], ca[8], a8[8], sv[8], sa[8];
        if (!OffsetAt(h, vicClip, p0, cv))
            return r;
        if (!OffsetAt(SID("player"), attClip, p0, ca))
            return r;
        engine::anim::ApToLoc8(ap7, a8);
        engine::anim::PsCompose(a8, cv, sv);
        engine::anim::PsCompose(a8, ca, sa);
        // horizontal distances only: the pair is placed on the ground plane
        r.mv = engine::math::HDistance(sv, V);
        r.da = engine::math::HDistance(sa, me);
        r.sa[0] = sa[0];
        r.sa[1] = sa[1];
        r.sa[2] = sa[2];
        r.vyaw = engine::anim::YawDeg(sv);
        r.ok = true;
        return r;
    }

    Spots SpotsSimple(int pair, uint64_t h, const float ap7[7], const float V[3], const float me[3]) noexcept
    {
        return SpotsAt(pair, h, ap7, V, me, 0.0f);
    }
}
