// melee_duel_parry.c transcribed to native engine conventions.
// The melee DUEL's PARRY / CLASH beat. Log "DUEL: PARRY ...".
// Native `gameplay::melee_duel`, `gameplay::ctxdown`, `net::anim::{paired,psync}`,
// `gameplay::melee_dodge`, `gameplay::melee_beat`, `engine::anim`, `LOCATOR`.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/duel/melee-duel-parry.hpp"

#include "gameplay/melee/duel/melee-duel-parry-internal.hpp"
#include "engine/core/time/perf.hpp"
#include "gameplay/melee/hit/melee-hit-react.hpp"
#include "net/match/melee-pullout-bridge.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/downed-state.hpp"
#include "engine/script/entity/local-player.hpp"
#include "net/anim/psync.hpp"
#include "net/match/net-player.hpp"
#include "net/match/skills.hpp"
#include "net/match/skill-sync-core.hpp"
#include "net/online/net-session.hpp"
#include "net/game/net-engine.hpp"
#include "net/protocol/net-protocol.hpp"
#include "engine/input/pad/padinject.hpp"
#include "net/anim/pairshift.hpp"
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


    // ---- names -----------------------------------------------------------------------
    const char* KindName(int k) noexcept
    {
        static const char* const kNames[] = { "PARRY", "CLASH" };
        return k >= 0 && k < 2 ? kNames[k] : "?";
    }
    const char* KindTag(int k) noexcept
    {
        static const char* const kTags[] = { "", "CLASH " };
        return k >= 0 && k < 2 ? kTags[k] : "";
    }

    void Log(const char* fmt, ...) noexcept
    {
        char buf[1024];
        va_list ap;
        va_start(ap, fmt);
        std::vsnprintf(buf, sizeof buf, fmt, ap);
        va_end(ap);
        TO1_LOG("%s", buf);
    }

    // ---- gate windows ----------------------------------------------------------------
    bool OldGate() noexcept { return Flag("t2r-parry-old-gate.txt"); }
    bool Ps27() noexcept { return Flag("t2r-parry-ps27.txt"); }

    int Lb(int ow) noexcept
    {
        const int b = 30 + 2 * ow;
        return b > kMinLeadMs ? b : kMinLeadMs;
    }

    int Lo(int ow) noexcept
    {
        return MwStrict() ? Lb(ow) : (ow > 0 ? 2 * ow : 0);
    }

    int ClashMs() noexcept
    {
        return Flag("t2r-clash-ps46-old.txt") ? kClashOldMs : kClash46Ms;
    }

    // ---- table accessors -------------------------------------------------------------
    int MduRowCount() noexcept { return static_cast<int>(sizeof MDU_MOVES / sizeof MDU_MOVES[0]); }

    bool Hold(uint64_t now)
    {
        if (g.pend && now < g.pendAt + kHoldMs) return true;
        return g.expUntil && now < g.expUntil && !MduPairOn();
    }

    // ---- victim cues ---------------------------------------------------------------------
    void VictimCues(uint64_t now, int skipMs, int pr)
    {
        const int ri = RowOfPair(pr);
        if (ri < 0) return;
        const MdpRowT& r = MDP_ROWS[ri];
        const uint64_t t0 = now - static_cast<uint64_t>(skipMs);
        const uint64_t ah = PuppetHandle(static_cast<uint32_t>(MduSlot()));
        const bool p28 = !Ps27();
        const int snd = p28 && g.myRow >= 0 && g.myRow < MduRowCount() && MDU_MOVES[g.myRow].set == MDU_FIST ? 0 : r.snd;
        const int at = snd == 0 ? 20 : 70;
        Cue(t0 + static_cast<uint64_t>(at), SID("player"), snd, r.aset);
        Cue(t0 + static_cast<uint64_t>(at), ah, snd, r.aset);
        const bool claimed = g.claimAt && now - g.claimAt < 1500;
        if (p28) {
            const int endMs = static_cast<int>(PsyncKillS() * 1000.0f) - skipMs;
            g.runUid = static_cast<uint32_t>(PsUid());
            g.runRole = 2; g.runT0 = now; g.runEndMs = endMs; g.runOutMs = endMs - kOutTailMs;
            g.runKind = claimed ? g.claimKind : kClash;
            g.fuUntil = 0; g.fuSw = 0;
            if (claimed && g.claimKind == kParry && MduSlot() >= 0) {
                g.fuSlot = MduSlot();
                g.fuFrom = now + static_cast<uint64_t>(endMs > 0 ? endMs : 0);
                g.fuUntil = g.fuFrom + kFuMs;
                Log("DUEL: PARRY ours (ps28): the clinch %s runs to its exit at %d ms (slot %d's half is released at %d ms, the hand-off frees us); then we have the initiative - its melee press stays locked %d ms past the hand-off, our swing started at once lands %d ms after it",
                    CdName(pr), endMs, MduSlot(), endMs - kOutTailMs, Mw45ContactMs() + 20);
            }
        }
        g.expUntil = 0;
        if (claimed && g.claimKind == kParry && MduSlot() >= 0) g.coolUntil[MduSlot()] = now + kCoolMs;
        if (!(claimed && g.claimKind == kParry) && MduSlot() >= 0) g.clashCool[MduSlot()] = now + kClashCoolMs;
        Log("DUEL: PARRY pair %s on us (parrier half %s) by slot %d: %s, phase offset %d ms, hand-off by the pair; sounds at +%d ms",
            CdName(pr), CdVic0(pr), MduSlot(), claimed ? KindName(g.claimKind) : "their clash", skipMs, at);
    }

    // ---- the initiator ------------------------------------------------------------------
    void Abandon(const char* why)
    {
        Log("DUEL: PARRY %snot started: %s - the swing goes on", KindTag(g.pendKind), why);
        if (g.pendD0 > 0.0f && MduSwOn() && !MduSwDone()) MduSetSwD(g.pendD0);
        g.pendD0 = 0.0f; g.pendAuth = 0.0f;
        g.pend = 0;
    }

    void StartStep(uint64_t now)
    {
        const int s = MduSlot();
        if (!MduOn() || s < 0 || !net::match::liveness::Live()) { Abandon("the duel / partner is gone"); return; }
        if (now > g.pendAt + 450) { Abandon("timeout"); return; }
        if (PsOurs() && !(MduSwOn() && !MduPairOn())) { Abandon("another paired move runs"); return; }
        const MduRowT& sm = MDU_MOVES[g.pendSw];
        const bool p28 = !Ps27() && !Flag("t2r-duel-parry-nearest.txt");
        const uint64_t h = PuppetHandle(static_cast<uint32_t>(s));
        float vl8[8], me8[8];
        const bool okVl = h && PuppetLocator(h, vl8);
        const bool okMe = PlayerLocator(me8);
        if (!okVl || !okMe) { Abandon("no positions"); return; }
        if (g.pendPr < 0 && p28) {
            float dn = std::sqrt((vl8[0] - me8[0]) * (vl8[0] - me8[0]) + (vl8[2] - me8[2]) * (vl8[2] - me8[2])), auth = 0.0f;
            bool exact = false;
            int fa = 0, fc = 0, fex = 0;
            const int ri = Row28(g.pendSw, g.pendBset, dn, h, &exact, &auth);
            if (ri < 0) { Abandon("no clinch pair is loaded for these two weapons (the SP parry paks are not in the level)"); return; }
            bool bEx = false;
            Fam28(sm.set, g.pendBset, &fa, &fc, &bEx);
            fex = bEx ? 1 : 0;
            g.pendPr = CdPairOfMove(SID(MDP_ROWS[ri].pair)); g.pendMr = ri; g.pendExact = exact; g.pendAuth = auth; g.apprLogged = false;
            g.pendD0 = MduSwOn() && !MduSwDone() ? MduSwD() : 0.0f;
            Log("DUEL: PARRY pick (ps28) for swing %s (set %d, %s hand) vs a parrier holding set %d: %s = SP family swinger set %d / parrier class %d (%s%s), clinch-and-shove only; authored start %.2f m, we are %.2f m apart; authored exits parrier %d / swinger %d ms",
                sm.move, sm.set, Side(MduRowAt(g.pendSw)) ? "right" : "left", g.pendBset, MDP_ROWS[ri].pair, fa, fc,
                exact ? "SP's own row for these weapons" : fex ? "SP's row, the other hand" : "substitute: closest class",
                MDP_ROWS[ri].side != Side(MduRowAt(g.pendSw)) ? ", other hand's row" : "", static_cast<double>(auth), static_cast<double>(dn), MDP_ROWS[ri].px_ms, MDP_ROWS[ri].sx_ms);
        }
        if (g.pendPr < 0) {
            bool exact = true;
            int ri = Flag("t2r-duel-parry-nearest.txt") ? Pick(sm.set, Side(MduRowAt(g.pendSw)), Pcls(g.pendBset, sm.set), &exact)
                                                       : RowFor(g.pendSw, g.pendBset);
            if (ri < 0 && !Flag("t2r-duel-parry-nearest.txt") && g.pendKind == kClash && !Flag("t2r-duel-no-unarmed-clash.txt")) {
                ri = RowExact(MDU_FIST, Side(MduRowAt(g.pendSw)), 0); exact = false;
                if (ri >= 0) Log("DUEL: PARRY CLASH: SP has no pair for set %d vs set %d - the unarmed clash %s plays, both weapons stay in the hands",
                                sm.set, g.pendBset, MDP_ROWS[ri].pair);
            }
            if (ri < 0 && !Flag("t2r-duel-parry-nearest.txt")) { Abandon("SP has no parry / clash pair for our swing's set against their weapon"); return; }
            if (ri < 0) { Abandon("no parry pair is loaded for this set (the SP parry paks are not in the level)"); return; }
            g.pendPr = CdPairOfMove(SID(MDP_ROWS[ri].pair)); g.pendMr = ri;
            Log("DUEL: PARRY pick for swing %s (set %d, %s hand) vs a parrier of class %d: %s (%s)",
                sm.move, sm.set, Side(MduRowAt(g.pendSw)) ? "right" : "left", Pcls(g.pendBset, sm.set), MDP_ROWS[ri].pair, exact ? "exact" : "nearest row");
        }
        const int pr = g.pendPr;
        float ap[7], da = 0.0f;
        if (!CdAnchor(pr, h, vl8, me8, 0.0f, ap, &da)) { Abandon("no anchor"); return; }
        const MdpRowT& row = MDP_ROWS[g.pendMr];
        float endS = static_cast<float>(row.dur_ms) / 1000.0f - 0.05f;
        if (endS > kEndS) endS = kEndS;
        if (endS < 0.5f) endS = 0.5f;
        if (p28) {
            endS = static_cast<float>((row.px_ms ? row.px_ms : kPxDefMs) + kOutTailMs) / 1000.0f;
            if (endS > static_cast<float>(row.dur_ms) / 1000.0f - 0.03f) endS = static_cast<float>(row.dur_ms) / 1000.0f - 0.03f;
            if (endS < 0.6f) endS = 0.6f;
            if (g.pendAuth > 0.2f && MduSwOn() && !MduSwDone()) {
                const float e = g.pendAuth - MduSwD();
                MduSetSwD(MduSwD() + (e > kApprStep ? kApprStep : e < -kApprStep ? -kApprStep : e));
            }
        }
        {
            const float vd = PsyncDur(h, SID(CdVic0(pr)));
            SetPgEndPh(vd > 0.2f ? endS / vd : 0.0f);
        }
        const int gate = PgGate(static_cast<uint32_t>(s), CdAtt0(pr), CdVic0(pr), ap, vl8, me8, 0, "melee duel parry");
        SetPgEndPh(0.0f);
        if (gate == 2) { if (++g.gateTries > 24) Abandon("path gate never answered"); return; }
        if (gate == 0) { Abandon("path blocked"); return; }
        if (p28 && da > kApprOkM && MduSwOn() && !MduSwDone() && now + 20 < MduSwTc() && now < g.pendAt + kApprMs) {
            if (!g.apprLogged) {
                g.apprLogged = true;
                Log("DUEL: PARRY approach (ps28): we are %.2f m off the pair's authored spot - the swing's warp closes onto its start distance %.2f m (was %.2f m) for up to %d ms / to one frame before the contact (%d ms away)",
                    static_cast<double>(da), static_cast<double>(g.pendAuth), static_cast<double>(g.pendD0), kApprMs,
                    static_cast<int>(static_cast<int64_t>(MduSwTc() - now)));
            }
            return;
        }
        const uint64_t w = DcWeapon();
        const uint64_t mel = w == SID("abby-unarmed") ? 0 : w;
        CancelMeleeAction();
        if (!PsyncStart(static_cast<int>(net::anim::psync::kCtxdown), static_cast<uint32_t>(s), CdAtt0(pr), CdVic0(pr), ap, endS, 0, 0xff, mel, SID(CdName(pr)))) {
            Abandon("psync refused"); return;
        }
        const int kind = g.pendKind;
        g.pend = 0;
        const float apprD0 = g.pendD0;
        g.pendD0 = 0.0f;
        // the running pair bookkeeping
        gPairOn = true; gPairRole = 1; gPairMs = now; gPairRow = pr;
        gMduRole = 1; gMduKind = kind; gMduKillS = static_cast<uint64_t>(endS * 1000.0f);
        CdHandsBegin(pr);
        SetGVisVicAnim(CdVic0(pr)); SetGVisVicPuppet(h); SetGVisVicFrame(Frame());
        SetGPoseAtt(s);
        FinposBegin(1, s, 0, S60(static_cast<int>(endS * 1000.0f)) + 60, "melee duel parry, swinger");
        // the parrier's initiative
        const bool steady = kind == kParry && SkSteady();
        const int initMs = kind == kParry && !steady ? (p28 ? Mw45ContactMs() + 20 : kInitMs) : 0;
        const int endMs = static_cast<int>(endS * 1000.0f);
        if (steady) TO1_LOG("skills: STEADY STANCE: parried by slot %d - our melee button is free at the hand-off (no %d ms parrier head start)", s, p28 ? Mw45ContactMs() + 20 : kInitMs);
        gLockUntil = now + static_cast<uint64_t>(endMs) + static_cast<uint64_t>(initMs);
        PadInjBlock("melee-attack", gLockUntil);
        if (kind == kParry) { if (!Ps27()) g.coolThem[s] = now + kCoolMs; else g.coolUntil[s] = now + kCoolMs; }
        else if (kind == kClash) g.clashCool[s] = now + kClashCoolMs;
        const int snd = p28 && g.pendBset == MDU_FIST ? 0 : row.snd;
        const int at = snd == 0 ? 20 : 70;
        Cue(now + static_cast<uint64_t>(at), SID("player"), snd, row.aset);
        Cue(now + static_cast<uint64_t>(at), h, snd, row.aset);
        if (p28) {
            gInitUntil = gLockUntil;
            g.runUid = static_cast<uint32_t>(PsUid()); g.runRole = 1; g.runT0 = now;
            g.runEndMs = endMs; g.runOutMs = endMs - kOutTailMs; g.runKind = kind;
            g.parEnd = kind == kParry ? now + static_cast<uint64_t>(endMs) : 0;
            g.parSlot = kind == kParry ? s : -1;
            Log("DUEL: PARRY %sSTARTED (ps28) vs slot %d: clinch pair %s = %s on us + %s on them (%s), start %.2f m off our authored spot (approach: contact distance %.2f -> %.2f m); exit: our half is released at %d ms (0.25 s fade, the clip's root kept), hand-off %d ms (parrier's authored exit %d ms + %d); %s; no damage either way; decision: their press at %+d ms of the swing %s (tc %d), claim to start %d ms",
                KindTag(kind), s, CdName(pr), CdAtt0(pr), CdVic0(pr), g.pendExact ? "SP's own row" : "substitute row", static_cast<double>(da), static_cast<double>(apprD0), static_cast<double>(MduSwD()),
                endMs - kOutTailMs, endMs, row.px_ms, kOutTailMs,
                kind == kClash ? "a clash gives no initiative: our melee is back at the hand-off" : steady ? "Steady Stance: our melee is back at the hand-off" : "INITIATIVE to the parrier: our melee is off to the hand-off + 400 ms (dodge free from the hand-off)",
                g.pendRel, sm.move, sm.tc_ms, static_cast<int>(now - g.pendAt));
            return;
        }
        Log("DUEL: PARRY %sSTARTED vs slot %d: pair %s = %s on us + %s on them (%d ms pair, %s, anchor residual %.2f m), hand-off %.2f s, our presses %s; no damage either way; decision: their press at %+d ms of the swing %s (tc %d), claim to start %d ms",
            KindTag(kind), s, CdName(pr), CdAtt0(pr), CdVic0(pr), row.dur_ms, row.mp ? "MP pak" : "SP pak added to the level", static_cast<double>(da), static_cast<double>(endS),
            kind == kParry ? "blocked +300 ms past the hand-off (the parrier's initiative)" : "free at the hand-off (a clash gives no initiative)",
            g.pendRel, sm.move, sm.tc_ms, static_cast<int>(now - g.pendAt));
    }

    // ---- ps28 hooks ---------------------------------------------------------------------
    float AttFreeMs(int pair)
    {
        if (Ps27() || !IsPair(pair) || !PsRole() || PsKind() != net::anim::psync::kCtxdown) return 0.0f;
        const float k = PsyncKillS() * 1000.0f - static_cast<float>(kOutTailMs);
        return k > 300.0f ? k : 0.0f;
    }

    void FuMiss(const char* why)
    {
        if (!g.fuSw) return;
        Log("DUEL: PARRY follow-up (ps28): DODGED by slot %d %d ms after our swing's start (%s) - the back-and-forth goes on",
            g.fuSlot, static_cast<int>(NowMs() - g.fuSw), why ? why : "?");
        g.fuSw = 0;
    }

    int PartnerRowNow(uint32_t slot)
    {
        const uint64_t now = NowMs();
        return g.pSlot == static_cast<int>(slot) && g.pRow >= 0 && g.pT0 && now - g.pT0 < 1500 ? g.pRow : -1;
    }

    // ---- every frame ----------------------------------------------------------------------
    void Tick(uint64_t now)
    {
        TlInputs(now);
        {
            static bool logged = false;
            if (!logged) {
                logged = true;
                TO1_LOG("duel clash rule: both swings start within %d ms (latency corrected), or within %d ms with the first swing's contact still > %d ms ahead after the one-way; lower slot starts the pair, the higher holds its contact up to %d ms; cooldown %d ms",
                    kClashBaseMs, ClashMs(), kClashLeadMs, kExpMaxMs, kClashCoolMs);
            }
        }
        if (g.expUntil && now >= g.expUntil) { g.expUntil = 0; TO1_LOG("DUEL: PARRY CLASH expected but no pair came - our contact goes on"); }
        if (g.runUid && !(PsRole() && PsUid() == g.runUid)) {
            const int el = static_cast<int>(now - g.runT0);
            (void)el;   // logged only
            TO1_LOG("DUEL: PARRY pair exit (ps28): the %s pair on us (%s half) is over after %d ms - planned hand-off %d ms, swinger half released at %d ms: %s",
                g.runKind == kClash ? "clash" : "parry", g.runRole == 1 ? "swinger" : "parrier", el, g.runEndMs, g.runOutMs,
                el + 60 >= g.runEndMs ? "played to its exit point" : "CUT before its exit point (an abort: see the psync ABORT line)");
            g.runUid = 0;
        }
        if (gInitUntil && now >= gInitUntil) {
            gInitUntil = 0;
            TO1_LOG("DUEL: PARRY initiative lock over (ps28): our melee press is back (%d ms after the parry pair started on us)",
                g.runT0 ? static_cast<int>(now - g.runT0) : -1);
        }
        if (g.fuSw) {
            if (gPairOn && gPairRole == 1 && gPairMs >= g.fuSw) {
                TO1_LOG("DUEL: PARRY follow-up (ps28): %s - our pair %s on slot %d started %d ms after the swing's start",
                    IsPair(gPairRow) ? "PARRIED / CLASHED in turn" : "HIT", gPairRow >= 0 ? CdName(gPairRow) : "?", g.fuSlot,
                    static_cast<int>(gPairMs - g.fuSw));
                g.fuSw = 0;
            } else if (now > g.fuSw + 1200) {
                TO1_LOG("DUEL: PARRY follow-up (ps28): no hit pair and no dodge within 1200 ms of the swing's start (a whiff / out of reach / parried in turn)");
                g.fuSw = 0;
            }
        }
        for (int i = 0; i < 6; ++i) if (g.q[i].at && now >= g.q[i].at) Fire(i);
        if (g.pend) StartStep(now);
    }

    void Reset()
    {
        g = State{};
        gBeatenUntil = 0; gBeatenSlot = -1;
        gVoidUntil = 0; gVoidSlot = -1;
        gTl = 0; gTlSince = 0; gTlNo = nullptr; gTlUntil = 0;
        gTlHookMs = 0; gTlHookN = 0;
        gIn = TlCache{};
        gPunchThud = false;
        gSwingT0 = 0;
        gNextMs = gWinEnd = gNextMove = 0;
        gP31rOn = false; gP31DirectMs = 0;
        gMdfwuOn = false;
        gPairOn = false; gPairRole = 0; gPairRow = -1; gPairMs = 0;
        gLockUntil = 0; gInitUntil = 0;
    }

    State& S() noexcept { return g; }

} // namespace gameplay::melee_duel_parry
