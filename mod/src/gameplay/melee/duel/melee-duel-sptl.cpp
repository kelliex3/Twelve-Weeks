// melee_duel_sptl.c: melee DUEL SP TIMELINE (sptl).
// Every half of a duel exchange plays at SP's time on both screens, and every exchange
// is logged against SP's measured timeline (re/melee-sp-timeline.md).
//
// Ported here: the SP reference numbers, the family classification, the per-exchange
// measurement (anchor, attacker / victim half times, impact time) and the "sptl:" line
// with its 30 s summary. The pair-half BLEND hooks (own_att_blend / pup_att_blend /
// vic_drive / seg_att_blend) run inside paired.c's animation player, which this
// checkout does not have, so they are not wired here.

#include "engine/core/math.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/pairshift.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/dodge/dcounter-core.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "sid/sid.hpp"
#include "sid/sid-name.hpp"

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
            const double m = engine::frame::Ms();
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

        struct SwingStateSPTL {
            int on = 0, cfgLogged = 0;
            uint64_t cfgAt = 0;
            // our duel swing (attacker screen)
            int swRow = -1, swN = 0, engHit = 0;
            double engHitAt = 0.0;   // when the engine switched to its -hit move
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

        // the dodge tail: a dodged swing plays its own swing clip out on the body
        struct Dtail { int on = 0; uint64_t sid = 0, stopAt = 0; double t0q = 0.0; } g_dtail;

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

    bool On() noexcept { return Cfg(); }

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
    struct StartOffset { float loc[8] = {}; float distM = 0.0f, yawDeg = 0.0f; bool ok = false; };
    StartOffset PairStartOffset(int k) noexcept;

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
        m.vlag = melee_duel_contact::HitConfirmMs();
        m.hs = melee_duel_contact::HitConfirmRate();
        g.m = m;
        {
            // the local solve rides the pair (ext sets wsh_ok on its own g_ps)
            const net::anim::pairshift::RxProfile pwt = net::anim::pairshift::TakeProfile();
            if (pwt.ok)
                net::anim::paired::SetShiftProfile(pwt.dyn, pwt.tend, pwt.S);
        }
        // ext g_ps.place / place_ok: the halves' spots at the start
        for (int k = 0; k < 2; ++k) {
            const StartOffset so = PairStartOffset(k);
            if (so.ok) {
                net::anim::paired::SetPlace(k, so.loc);
                net::anim::paired::NoteStartAudit(k, so.yawDeg);
            }
        }
        // ext: the pull lasts as long as the larger offset needs at SP's rate
        // (0.20 s floor; the finisher variant is not applied here)
        {
            float pull = 0.20f;   // PS_SP_PULL_S
            for (int k = 0; k < 2; ++k) {
                const StartOffset so = PairStartOffset(k);
                if (!so.ok) continue;
                const float need = k == 0
                    ? std::fmax(so.distM / 4.15f, so.yawDeg / 210.0f)
                    : std::fmax(so.distM / 1.5f, so.yawDeg / 180.0f);
                if (need > pull) pull = need;
            }
            net::anim::paired::SetPull(pull);
            net::anim::paired::ArmStartDrive();
        }
        CueShift();   // logs the shifted victim cues when a hit-confirm wait is armed
    }

    // ext sptl_cue_shift: with a hit-confirm wait armed on our attacker half, the
    // victim pain / impact / second pain cues shift by the wait (capped 0..300 ms).
    int CueShift() noexcept
    {
        const auto& ps = net::anim::paired::Get();
        if (!Cfg() || ps.role != 1 || ps.uid != melee_duel::State().psUid
            || !(melee_duel_contact::HitConfirmMs() > 0.0f))
            return 0;
        const float w = melee_duel_contact::HitConfirmMs();
        const float hs = melee_duel_contact::HitConfirmRate();
        // (slowed pair: the impact frame at 35 / rate; frozen victim: 35 ms after the wait)
        const float imp = hs > 0.0f ? std::fmin(kImpactMs / hs, w) : w + kImpactMs;
        int sh = static_cast<int>(imp - kImpactMs + 0.5f);
        if (sh < 0) sh = 0;
        if (sh > 300) sh = 300;
        TO1_LOG("sptl: u%08x victim pain / impact / second pain at contact +%d / +%d / +%d ms (the hit-confirm wait %.0f ms shows the impact frame at +%.0f; SP: +4 / +35 / +40 after the switch)",
            ps.uid, sh + 4, sh + 35, sh + 40, static_cast<double>(w), static_cast<double>(imp));
        return sh;
    }

    // The half's yaw offset from its spot at the start (ext g_ps_off_y), at the
    // phase the half actually started on (ext skip_ms, the receiver advance).
    // ext g_ps_off_d / g_ps_off_y: a half's offset from its spot at the start
    // (m / deg) - the placement audit and the deferred-half rule read it.
    StartOffset PairStartOffset(int k) noexcept
    {
        StartOffset o;
        const auto& ps = net::anim::paired::Get();
        const float* ap = net::anim::psync::Ap();
        const int cd = CtPairOfMove(ps.move);
        if (!ap || cd < 0 || ctxdown::At(cd).nseg <= 0 || !ps.startOk[k])
            return o;
        const uint64_t ent = k ? ps.entVic : ps.entAtt;
        const uint64_t sid = SID(k ? ctxdown::At(cd).seg[0].vic : ctxdown::At(cd).seg[0].att);
        if (!ent || !sid)
            return o;
        const float dur = k ? ps.vicDur : ps.attDur;
        const float skipS = static_cast<float>(net::anim::psync::SkipFrames()) / 60.0f;
        const float vlagS = k ? ps.vlag : 0.0f;   // ext g_ps.vlag (the victim half's start delay)
        float ph = dur > 0.0f ? std::fmax(0.0f, skipS - vlagS) / dur : 0.0f;
        if (ph > 0.95f) ph = 0.95f;
        // a deferred victim half is measured where it will start (ext ps39 B)
        if (k && ps.vholdSeg && ph > 0.0f
            && !engine::flag::Present("t2r-start-audit-ps38.txt"))
            ph = 0.0f;
        float a8[8], c[8], w[8];
        engine::anim::ApToLoc8(ap, a8);
        // the fit puts the pair on the two bodies - the wall shift comes on top
        if (ps.wshOk) { a8[0] += ps.wS[0][0]; a8[2] += ps.wS[0][1]; }
        if (!engine::anim::PsyncExpected(ent, sid, ph, c))
            return o;
        engine::anim::PsCompose(a8, c, w);
        for (int i = 0; i < 8; ++i) o.loc[i] = w[i];
        o.distM = ::engine::math::HDistance(w, ps.startLoc[k]);
        o.yawDeg = ::engine::math::Abs(::engine::math::WrapDegrees(
            engine::anim::YawDeg(w) - engine::anim::YawDeg(ps.startLoc[k])));
        o.ok = true;
        return o;
    }

    const char* PsTakeOther(int k, int own) noexcept
    {
        const auto& ps = net::anim::paired::Get();
        if (own && melee_duel::State().swCutMs
            && ClockMs() - melee_duel::State().swCutMs < 100)
            return "inside its own swing (cut on this frame)";
        if (!own && k == 1 && melee_duel_tl::PredictedOn()
            && melee_duel_tl::PredictedSlot() == static_cast<int>(ps.vic))
            return "inside its own swing (its swing replica runs on the puppet)";
        if (own && (melee_dodge::MdgOwnClipOn()
            || (melee_dodge::LateReleaseMs()
                && ClockMs() - melee_dodge::LateReleaseMs() < 400)))
            return "in its dodge clip (running, or released by a TOO LATE ruling under 400 ms ago)";
        if (k == 1 && ps.lastEndMs > 0.0 && (NowS() - ps.lastEndMs) * 1000.0 < 120.0
            && ps.lastEndVicEnt == ps.entVic)
            return "the previous pair's victim half was on it until this frame";
        if (k == 0 && own && g.on && g.engHit && g.swRow >= 0
            && (g.engHitAt - g.swT0) * 1000.0 > static_cast<double>(melee_duel::RowTcMs(g.swRow)) + 50.0
            && (NowS() - g.engHitAt) * 1000.0 < 100.0)
            return "our swing ran more than 50 ms past its SP switch frame";
        if (k == 1 && PairStartOffset(1).yawDeg > 30.0f)
            return "the victim stands more than 30 deg off the half's facing";
        return nullptr;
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
        if (m.spA >= 0) g.sumA += ::engine::math::Abs(static_cast<double>(a - m.spA));
        if (m.spV >= 0 && v >= 0) g.sumV += ::engine::math::Abs(static_cast<double>(v - m.spV));
        if (m.spC >= 0 && c >= 0) { g.sumC += ::engine::math::Abs(static_cast<double>(c - m.spC)); ++g.nC; }
    }

    namespace {
        inline constexpr float kDtailBlend = 0.10f;   // DTAIL_BLEND
        inline constexpr int   kDtailEndMs = 150;      // DTAIL_END_MS
        inline constexpr float kDtailOut = 0.25f;      // DTAIL_OUT
        inline constexpr float kDtailMaxElapsed = 0.50f;
        inline constexpr int   kDtailLogMax = 400;

        int g_dtailNlog = 0;
        void DtailLog(const char* fmt, ...)
        {
            if (g_dtailNlog++ >= kDtailLogMax) return;
            va_list a;
            va_start(a, fmt);
            char b[400];
            std::vsnprintf(b, sizeof b, fmt, a);
            va_end(a);
            TO1_LOG("%s", b);
        }
        // a clip's length (s) by SID: the player's body owns the clip data.
        float ClipLenOf(uint64_t sid)
        {
            const char* n = sid ? engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
            return n ? engine::anim::Len(SID("player"), n) : 0.0f;
        }
    } // namespace

    // ext dtail_play: the swing clip's tail on a body from the contact clip time +
    // how long the pair half already ran. Our body only (slot < 0): the puppet
    // half is the hit-react owner's record. 1 = started.
    int DtailPlay(uint64_t ent, int slot, int row, double elapsedS, const char* what)
    {
        if (!ent || row < 0 || row >= melee_duel::RowCount()) return 0;
        const char* swing = melee_duel::RowSwingName(row);
        const int tcMs = melee_duel::RowTcMs(row);
        if (!swing || tcMs <= 0) return 0;
        const uint64_t clip = SID(swing);
        const float dur = ClipLenOf(clip);
        if (!(dur > 0.2f)) { DtailLog("dtail: %s - swing clip %s not loaded here: the old stop", what, swing); return 0; }
        const float tcs = static_cast<float>(tcMs)
            * static_cast<float>(melee_duel_contact::MduClipKOfRow(row)) / 1000.0f / 1000.0f;
        const float el = elapsedS < 0.0 ? 0.0f
            : elapsedS > kDtailMaxElapsed ? kDtailMaxElapsed : static_cast<float>(elapsedS);
        float at = tcs + el;
        if (tcs > dur - 0.25f) { DtailLog("dtail: %s - %s has no tail (contact %.0f ms of a %.0f ms clip): the old stop", what, swing, static_cast<double>(tcs * 1000.0f), static_cast<double>(dur * 1000.0f)); return 0; }
        if (at > dur - 0.20f) at = dur - 0.20f;
        const uint64_t r = engine::anim::AnimateFromSid(static_cast<StringId64>(ent),
            static_cast<StringId64>(clip), kDtailBlend, at / dur);
        if (r == ~0ULL) { DtailLog("dtail: %s - animate_ refused the swing clip %s: the old stop", what, swing); return 0; }
        const uint64_t now = ClockMs();
        const int remain = static_cast<int>((dur - at) * 1000.0f);
        const int until = remain - kDtailEndMs < 60 ? 60 : remain - kDtailEndMs;
        if (slot >= 0) {
            // the puppet half: the hit-react owner's record
            melee_hit_react::SetPuppetReactionEnd(static_cast<uint8_t>(slot), now + static_cast<uint64_t>(until));
        } else {
            if (g_dtail.on && g_dtail.sid != clip) melee_hit_react::MhrStop(SID("player"), g_dtail.sid, 0.10f);
                g_dtail.on = 1;
            g_dtail.sid = clip;
            g_dtail.stopAt = now + static_cast<uint64_t>(until);
            g_dtail.t0q = net::anim::paired::Ms();
        }
        DtailLog("dtail: %s - %s swing %s plays its tail on our body from %.0f ms of %.0f ms (contact %.0f ms + %.0f ms the half already ran) over %.2f s at x1.00, blend-out in %d ms -> %llx",
            what, swing, static_cast<double>(at * 1000.0f), static_cast<double>(dur * 1000.0f),
            static_cast<double>(tcs * 1000.0f), static_cast<double>(el * 1000.0f),
            static_cast<double>(kDtailBlend), until, static_cast<unsigned long long>(r));
        return 1;
    }

    namespace {
        bool DtailOff() { return engine::flag::Present("t2r-no-dodge-tail.txt"); }
    } // namespace

    // The duel row of the running -hit pair: our own swing's row when it plays the
    // pair, else the first row of the pair (ext dtail_pair_row).
    int DtailPairRow()
    {
        const auto& ps = net::anim::paired::Get();
        const int cd = CtPairOfMove(ps.move);
        if (cd < 0 || Family(ctxdown::At(cd).name) != kHit) return -1;
        const int sr = g.swRow;
        if (ps.role == 1 && sr >= 0 && sr < melee_duel::RowCount()
            && melee_duel::RowPairSid(sr) == SID(ctxdown::At(cd).name)
            && (NowS() - g.swT0) * 1000.0 < 4000.0)
            return sr;
        return RowOfPair(cd);
    }

    // ext dtail_abort: the pair was cut by the victim's DODGED abort (attacker /
    // bystander), called before the half is faded out.
    void DtailAbort(uint32_t attSlot, int role)
    {
        if ((role != 1 && role != 3) || DtailOff()) return;
        const auto& ps = net::anim::paired::Get();
        if (ps.kind != net::anim::psync::kCtxdown || ps.nseg > 1) return;
        if (attSlot >= kMaxPeers) return;
        const uint64_t ent = ps.entAtt;
        if (!ent || (role == 1 && ent != SID("player"))
            || (role == 3 && (ent == SID("player") || !ENTITY::DOES_EXIST(static_cast<StringId64>(ent)))))
            return;
        const int row = DtailPairRow();
        if (row < 0) return;
        const double el = (net::anim::paired::Ms() - ps.t0Ms) / 1000.0;
        const float ph = ps.attDur > 0.0f ? static_cast<float>(el / ps.attDur) : -1.0f;
        if (ph < 0.0f || ph > 0.9f) { DtailLog("dtail: u%08x role %d - the pair half is not running (phase %.2f): no tail", ps.uid, role, static_cast<double>(ph)); return; }
        char what[48];
        std::snprintf(what, sizeof what, "u%08x role %d DODGED abort", ps.uid, role);
        DtailPlay(ent, role == 1 ? -1 : static_cast<int>(attSlot), row, el, what);
    }

    // ext dtail_miss: our swing was ruled DODGED with the engine's own -hit move
    // running. 1 = the tail took over (the caller skips the ps35 cancel).
    int DtailMiss(const char* why) noexcept
    {
        if (DtailOff() || net::match::downed::IsDown() || net::match::downed::LocalDying()) return 0;
        const int row = g.swRow >= 0 ? g.swRow : -1;
        const double el = g.engHitAt > 0.0 ? NowS() - g.engHitAt : 0.0;
        char what[64];
        std::snprintf(what, sizeof what, "ruled DODGED (%.40s), engine -hit move", why ? why : "?");
        return DtailPlay(SID("player"), -1, row, el, what);
    }

    // ext dtail_tick: our body's tail ends with its clip, or at once when
    // something else takes the body.
    void DtailTick()
    {
        if (!g_dtail.on) return;
        const uint64_t now = ClockMs();
        const char* why = nullptr;
        float bl = 0.12f;
        if (now >= g_dtail.stopAt) { why = "its clip is over"; bl = kDtailOut; }
        else if ((net::anim::paired::Get().role == 1 || net::anim::paired::Get().role == 2)
            && net::anim::paired::Get().playMs > g_dtail.t0q)
            why = "a paired move took the body";
        else if (net::match::downed::IsDown() || net::match::downed::LocalDying()) why = "we are down";
        else if (melee_dodge::MdgOwnClipOn()) why = "our dodge clip started";
        if (!why) return;
        melee_hit_react::MhrStop(SID("player"), g_dtail.sid, bl);
        g_dtail.on = 0;
        DtailLog("dtail: our swing tail ends (%s), blend-out %.2f s", why, static_cast<double>(bl));
    }

    void Tick(uint64_t nowMs)
    {
        if (!Cfg()) return;
        const uint64_t nowt = nowMs ? nowMs : ClockMs();
        const double now = NowS();
        if (!g.sumAt) g.sumAt = nowt;
        static bool cbSet = false;
        if (!cbSet) {
            cbSet = true;
            net::anim::psync::Callbacks cb;
            cb.dodgedAbort = &DtailAbort;
            net::anim::psync::SetCallbacks(cb);
        }
        DtailTick();

        // The engine's own contact switches our swing to its -hit move: note it
        // once per swing (ext melee_duel.c g_mdu_ehit_ms + sptl_engine_hit).
        if (!g.engHit && g.swRow >= 0 && g.swT0 > 0.0 && melee_duel::State().swOn) {
            const uint64_t cur = MELEE::GET_CURRENT_MELEE_ACTION(SID("player"));
            if (cur && melee_duel::RowOf(cur) < 0) {
                g.engHit = 1;
                g.engHitAt = now;
            }
        }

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
        g = SwingStateSPTL{};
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
