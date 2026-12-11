// melee_duel_sptl.c: melee DUEL SP TIMELINE (sptl).
// Every half of a duel exchange plays at SP's time on both screens, and every exchange
// is logged against SP's measured timeline (re/melee-sp-timeline.md).
//
// Ported here: the SP reference numbers, the family classification, the per-exchange
// measurement (anchor, attacker / victim half times, impact time) and the "sptl:" line
// with its 30 s summary. The pair-half BLEND hooks (own_att_blend / pup_att_blend /
// vic_drive / seg_att_blend) run inside paired.c's animation player, which this
// checkout does not have, so they are not wired here.

#include "gameplay/melee/melee-duel-sptl.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/ctxdown.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_duel_sptl {

    namespace {

        inline constexpr float    kImpactMs = 35.0f;   // SPTL_IMPACT_MS
        inline constexpr uint64_t kSumMs    = 30000;    // SPTL_SUM_MS

        inline bool Off() { return engine::flag::Present("t2r-duel-no-sptl.txt"); }
        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }
        double NowS() { return static_cast<double>(ClockMs()) / 1000.0; }

        // ---- SP reference numbers (ms from the press) --------------------------------
        int SpDcTc(const char* name)
        {
            if (!name) return -1;
            if (std::strcmp(name, "dc-fist-back") == 0) return 433;      // VERIFIED
            if (std::strcmp(name, "dc-1hblunt-back") == 0) return 522;   // VERIFIED
            return -1;                                                   // not recorded
        }

        enum { kHit, kFin, kDc, kPin, kOther };
        int Family(const char* n)
        {
            if (!n) return kOther;
            if (std::strncmp(n, "md-", 3) == 0) return kHit;
            if (std::strncmp(n, "mf-", 3) == 0) return kFin;
            if (std::strncmp(n, "dc-", 3) == 0) return kDc;
            if (std::strncmp(n, "mp-", 3) == 0) return kPin;
            return kOther;
        }

        int CtPairOfMove(uint64_t move)
        {
            for (int i = 0; i < ctxdown::Count(); ++i)
                if (SID(ctxdown::At(i).name) == move) return i;
            return -1;
        }
        // the duel row whose -hit pair is ctxdown row `cd`
        int RowOfPair(int cd)
        {
            if (cd < 0 || cd >= ctxdown::Count()) return -1;
            const uint64_t pairSid = SID(ctxdown::At(cd).name);
            for (int i = 0; i < melee_duel::RowCount(); ++i)
                if (melee_duel::RowPairSid(i) == pairSid) return i;
            return -1;
        }

        // ---- state ---------------------------------------------------------------------
        struct Meas {
            uint32_t uid = 0;
            int  role = 0, fam = kOther, row = -1, cd = -1, done = 0, stretch = 0;
            double anchor = 0.0, tPair = 0.0, tVic = -1.0, tImp = -1.0;
            float impMs = 0.0f, vlag = 0.0f, hs = 0.0f;
            const char* anchorWhat = "the pair start";
            int spA = -1, spV = -1, spC = -1;
        };

        struct S {
            int on = 0, cfgLogged = 0;
            uint64_t cfgAt = 0;
            // our duel swing (attacker screen)
            int swRow = -1, swN = 0, engHit = 0;
            double swT0 = 0.0;
            float swSp = 1.0f;
            // the partner's duel swing as it reached us (victim screen)
            double rswT[kMaxPeers] = {};
            int rswRow[kMaxPeers] = {};
            int rswTce[kMaxPeers] = {};
            Meas m;
            uint32_t n = 0, nC = 0;
            double sumA = 0.0, sumV = 0.0, sumC = 0.0;
            uint64_t sumAt = 0;
        } g;

        bool Cfg()
        {
            const uint64_t now = ClockMs();
            if (!g.cfgAt || now - g.cfgAt >= 2000) {
                g.cfgAt = now ? now : 1;
                const bool o = !engine::flag::Present("t2r-duel-no-sptl.txt");
                if (o != (g.on != 0) || !g.cfgLogged) {
                    TO1_LOG("sptl: %s", o
                        ? "ON - duel halves on SP's timeline; one 'sptl:' line per exchange vs SP (t2r-duel-no-sptl.txt = off)"
                        : "OFF (t2r-duel-no-sptl.txt)");
                    g.cfgLogged = 1;
                }
                g.on = o ? 1 : 0;
            }
            return g.on != 0;
        }

    } // namespace

    bool On() { return Cfg(); }

    // ext sptl_cue_k: the swing's cue times x this (the windup runs at tc / tce)
    float CueScale(int tc, int tce)
    {
        if (!Cfg() || tc <= 0 || tce <= tc || tce > tc + 250) return 1.0f;
        return static_cast<float>(tce) / static_cast<float>(tc);
    }

    // our swing started (ext sptl_note_swing)
    void NoteSwingStart(int row, float speed)
    {
        if (!Cfg()) return;
        g.swRow = row;
        g.swT0 = NowS();
        g.swSp = speed > 0.05f ? speed : 1.0f;
        ++g.swN;
        g.engHit = 0;
    }

    // the partner's SWING reached us now (the replica starts here, contact = now + tce)
    void NoteRemoteSwing(uint32_t slot, int row, int tce)
    {
        if (!Cfg() || slot >= static_cast<uint32_t>(kMaxPeers)) return;
        g.rswT[slot] = NowS();
        g.rswRow[slot] = row;
        g.rswTce[slot] = tce;
    }

    // the pair just started on this screen (ext sptl_note_pair)
    void NotePairStart()
    {
        if (!Cfg()) return;
        if (!net::anim::psync::Active()) return;
        const auto& ps = net::anim::paired::Get();
        if (ps.kind != net::anim::psync::kCtxdown || (ps.role != 1 && ps.role != 2)) return;
        const int cd = CtPairOfMove(ps.move);
        if (cd < 0) return;
        const int fam = Family(ctxdown::At(cd).name);
        if (fam == kOther) return;
        Meas m;
        const double now = NowS();
        m.uid = ps.uid;
        m.role = ps.role;
        m.fam = fam;
        m.cd = cd;
        m.tPair = now;
        m.tVic = -1.0;
        m.tImp = -1.0;
        m.row = fam == kHit ? RowOfPair(cd) : -1;
        // the swing that really ran on this screen wins when it plays this pair
        if (fam == kHit) {
            const int sr = ps.role == 1 ? g.swRow : (ps.att >= 0 && ps.att < kMaxPeers ? g.rswRow[ps.att] : -1);
            if (sr >= 0 && sr < melee_duel::RowCount() && melee_duel::RowPairSid(sr) == SID(ctxdown::At(cd).name))
                m.row = sr;
        }
        m.anchor = now;
        m.anchorWhat = ps.role == 1 ? "the pair start" : "the START arrival";
        if (ps.role == 1 && (fam == kHit || fam == kFin || fam == kPin) && g.swT0 > 0.0 && now - g.swT0 < 1.5) {
            m.anchor = g.swT0;
            m.anchorWhat = "our press (swing start)";
        }
        if (ps.role == 2 && ps.att >= 0 && ps.att < kMaxPeers && fam == kHit &&
            g.rswT[ps.att] > 0.0 && now - g.rswT[ps.att] < 1.5) {
            m.anchor = g.rswT[ps.att];
            m.anchorWhat = "its SWING arrival (= its press here)";
        }
        if (fam == kHit && m.row >= 0)
            m.stretch = ps.role == 1 ? 0
                : ps.att >= 0 && ps.att < kMaxPeers ? g.rswTce[ps.att] - melee_duel::RowTcMs(m.row) : 0;

        m.spA = m.spV = m.spC = -1;
        if (fam == kHit) {
            m.impMs = kImpactMs;
            if (m.row >= 0 && melee_duel::RowTcMs(m.row) > 0) {
                m.spA = m.spV = melee_duel::RowTcMs(m.row);
                m.spC = m.spA + 35;
            }
        } else if (fam == kFin) {
            const int il = static_cast<int>(ctxdown::SegLen(cd, 0) * 1000.0f + 0.5f);
            m.impMs = ctxdown::At(cd).dmax * 1000.0f;
            m.spA = 0;
            m.spV = il;
            m.spC = il + static_cast<int>(m.impMs + 0.5f);
        } else if (fam == kDc) {
            m.impMs = ctxdown::At(cd).dmax * 1000.0f;
            const int tc = SpDcTc(ctxdown::At(cd).name);
            if (tc > 0) { m.spA = 0; m.spV = tc; m.spC = tc + 36; }
        } else {
            m.impMs = ctxdown::At(cd).dmax * 1000.0f;
        }
        // the victim half on this screen
        if (ctxdown::At(cd).nseg <= 1) m.tVic = now;
        g.m = m;
    }

    void Emit(const char* why)
    {
        Meas& m = g.m;
        if (!m.uid || m.done) return;
        m.done = 1;
        const int cd = m.cd;
        if (cd < 0 || cd >= ctxdown::Count()) return;
        const char* mv = m.fam == kHit && m.row >= 0 ? melee_duel::RowMoveName(m.row) : ctxdown::At(cd).name;
        const char* ca = m.fam == kFin && ctxdown::At(cd).nseg > 1 ? ctxdown::At(cd).seg[0].att
            : ctxdown::At(cd).nseg > 0 ? ctxdown::At(cd).seg[0].att : ctxdown::At(cd).name;
        const char* cv = ctxdown::At(cd).nseg > 0 ? ctxdown::At(cd).seg[ctxdown::At(cd).nseg - 1].vic : ctxdown::At(cd).name;
        const int a = static_cast<int>(m.tPair - m.anchor + 0.5);
        const int v = m.tVic >= 0.0 ? static_cast<int>(m.tVic - m.anchor + 0.5) : -1;
        const int c = m.tImp >= 0.0 ? static_cast<int>(m.tImp - m.anchor + 0.5) : -1;
        char sa[16], sv[16], sc[16], pv[16], pc[16], spa[16];
        std::snprintf(spa, sizeof spa, m.spA >= 0 ? "+%d" : "+?", m.spA);
        std::snprintf(pv, sizeof pv, m.spV >= 0 ? "+%d" : "+?", m.spV);
        std::snprintf(pc, sizeof pc, m.spC >= 0 ? "+%d" : "+?", m.spC);
        std::snprintf(sa, sizeof sa, "+%d", a);
        std::snprintf(sv, sizeof sv, v >= 0 ? "+%d" : "+?", v);
        std::snprintf(sc, sizeof sc, c >= 0 ? "+%d" : "+?", c);
        TO1_LOG("sptl: %s attacker %s @%s ms, victim %s @%s ms (SP: %s / %s), contact @%s (SP %s) | %s screen (role %d), times from %s, windup stretch +%d ms, hit-confirm wait %.0f ms at x%.2f, engine -hit %s%s",
            mv, ca, sa, cv, sv, spa, pv, sc, pc,
            m.role == 1 ? "attacker" : "victim", m.role, m.anchorWhat, m.stretch,
            static_cast<double>(m.vlag * 1000.0f), static_cast<double>(m.hs),
            m.role != 1 || !g.engHit ? "none" : "its frame = the duel contact (no rewind)",
            why ? why : "");
        ++g.n;
        if (m.spA >= 0) g.sumA += std::fabs(static_cast<double>(a - m.spA));
        if (m.spV >= 0 && v >= 0) g.sumV += std::fabs(static_cast<double>(v - m.spV));
        if (m.spC >= 0 && c >= 0) { g.sumC += std::fabs(static_cast<double>(c - m.spC)); ++g.nC; }
    }

    void Tick(uint64_t nowMs)
    {
        if (!Cfg()) return;
        const uint64_t nowt = nowMs ? nowMs : ClockMs();
        const double now = NowS();
        if (!g.sumAt) g.sumAt = nowt;

        // the running exchange
        Meas& m = g.m;
        if (m.uid && !m.done) {
            const auto& ps = net::anim::paired::Get();
            const bool run = ps.role == m.role && ps.uid == m.uid && ps.kind == net::anim::psync::kCtxdown;
            if (!run) Emit(", pair ended before its impact frame");
            else {
                // the victim half started on this screen (role 2 = our own body at the START)
                if (m.tVic < 0.0 && m.role == 2) m.tVic = now;
                const float du = ps.attDur;
                if (du > 0.0f && m.tImp < 0.0 && m.impMs >= 0.0f) {
                    const double el = now - static_cast<double>(ps.t0Ms) / 1000.0;
                    if (el * 1000.0 >= static_cast<double>(m.impMs)) m.tImp = now;
                }
                if (m.tImp >= 0.0 && m.tVic >= 0.0) Emit(nullptr);
                else if (now - m.tPair > (m.fam == kFin ? 3.0 : 1.5)) Emit(", no impact frame seen");
            }
        }
        if (nowt - g.sumAt >= kSumMs) {
            if (g.n)
                TO1_LOG("sptl: 30 s summary - %u exchanges vs SP: |attacker half start - SP| avg %.0f ms, |victim half start - SP| avg %.0f ms, |contact - SP| avg %.0f ms over %u",
                    g.n, static_cast<double>(g.sumA / g.n), static_cast<double>(g.sumV / g.n),
                    g.nC ? static_cast<double>(g.sumC / g.nC) : 0.0, g.nC);
            g.n = g.nC = 0;
            g.sumA = g.sumV = g.sumC = 0.0;
            g.sumAt = nowt;
        }
    }

    // NoteExchangeHalf stays the bridge's entry: it stamps an exchange half.
    void NoteExchangeHalf(uint32_t slot, uint64_t nowMs, bool attacker)
    {
        if (!Cfg() || slot >= static_cast<uint32_t>(kMaxPeers)) return;
        TO1_LOG("sptl: slot%u %s half at %llu", slot, attacker ? "attacker" : "defender",
            static_cast<unsigned long long>(nowMs));
    }

    void NoteImpact(uint32_t slot, uint64_t nowMs)
    {
        if (!Cfg() || slot >= static_cast<uint32_t>(kMaxPeers) || !Active(slot)) return;
        TO1_LOG("sptl: slot%u impact at %llu", slot, static_cast<unsigned long long>(nowMs));
    }

    void NoteSwing(uint32_t slot, uint64_t nowMs)
    {
        if (!Cfg() || slot >= static_cast<uint32_t>(kMaxPeers) || !Active(slot)) return;
        TO1_LOG("sptl: slot%u swing at %llu", slot, static_cast<unsigned long long>(nowMs));
    }

    void Reset()
    {
        g = S{};
    }

    bool Active(uint32_t slot) noexcept
    {
        if (!net::anim::psync::Active()) return false;
        const auto& ps = net::anim::paired::Get();
        return ps.att == static_cast<int>(slot) || ps.vic == static_cast<int>(slot);
    }

    // ---- native seams (engine / psync / log) ---------------------------
    void LogSptl(uint32_t slot, const char* text) noexcept
    {
        TO1_LOG("sptl: slot%d %s", slot, text);
    }
    bool PsyncActive(uint32_t slot) noexcept
    {
        if (slot >= static_cast<uint32_t>(kMaxPeers)) return false;
        return net::anim::paired::Active() &&
               (net::anim::paired::Get().att == static_cast<int>(slot) ||
                net::anim::paired::Get().vic == static_cast<int>(slot));
    }

} // namespace gameplay::melee_duel_sptl
