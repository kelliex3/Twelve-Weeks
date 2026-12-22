// melee-duel-parry-press.cpp - first-wins / void rulings, a partner swing, our press and the turn lock.
// Part of the melee_duel_parry port (tools/ext/melee_duel_parry.c); the
// public surface is melee-duel-parry.hpp.

#include "gameplay/melee/duel/melee-duel-parry-internal.hpp"
#include "net/match/flow/match-liveness.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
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

    void LoserCut44(uint32_t slot, bool weLost, int theirTcLeft)
    {
        if (Flag("t2r-duel-loser-cut-old.txt")) { Log("DUEL: first-wins loser cut OFF (t2r-duel-loser-cut-old.txt) - the losing wind-up plays to its contact (ps44 T4)"); return; }
        const uint64_t n = Ms();
        if (weLost) {
            if (!MduOn() || !MduSwOn() || MduSwDone() || MduSlot() != static_cast<int>(slot)) return;
            const bool fin = gMdfwuOn || MduSwLethal();
            const int ms = static_cast<int>(n - MduSwT0());
            const uint64_t cr = CancelMeleeAction();
            if (fin) MduOwnSwingCancel("first wins: their swing started first - our wind-up ends at the ruling (ps44 T4)");
            else MduSwingStop("first wins: their swing started first - our wind-up ends at the ruling (ps44 T4)");
            Log("DUEL: first-wins LOSER CUT: our %s%s ended at +%d ms at the ruling (cancel-melee-action -> %llx), slot %u's blow lands on us in ~%d ms (ps44 T4)",
                "swing", fin ? " (lethal / finisher wind-up)" : "", ms, static_cast<unsigned long long>(cr), slot, theirTcLeft);
            return;
        }
        // the winner's screen stops the loser's swing replica on its puppet.
        if (!DtlOn() || DtlRunSrc() != DtlSrcSwing() || DtlRunSlot() != static_cast<int>(slot) ||
            n >= DtlRunEnd() || !DtlRunEnt() || !DtlRunSid()) return;
        if (DtlRunT0() < g.pT0) {
            Log("DUEL: first-wins LOSER CUT: slot %u's running replica %llx started %lld ms before this swing's start - the previous step's, left to play (ps44 T4)",
                slot, static_cast<unsigned long long>(DtlRunSid()), static_cast<long long>(g.pT0 - DtlRunT0()));
            return;
        }
        const float bl = kLoserBlendS;
        MhrStop(DtlRunEnt(), DtlRunSid(), bl);
        Log("DUEL: first-wins LOSER CUT: slot %u's swing replica %llx on its puppet stopped over %.2f s at the ruling - our blow lands on a body out of its swing (ps44 T4)",
            slot, static_cast<unsigned long long>(DtlRunSid()), static_cast<double>(bl));
        DtlRunEndAt(n);
        DtlRunCancelAt(n);
        const int cc = MctCancelCarry44(slot, "first-wins loser cut (ps44 T4)");
        Log("DUEL: first-wins LOSER CUT: slot %u's contact carry %s (ps44 T4)", slot, cc ? "fades out at the ruling" : "was not running");
    }

    void FirstWins(uint32_t slot, int64_t theyMinusUs, uint64_t now, int theirTcLeft)
    {
        if (Flag("t2r-duel-trades.txt")) return;
        const bool weWin = theyMinusUs > 40 || (theyMinusUs >= -40 && MexSelf() < static_cast<int>(slot));
        if (weWin) {
            Log("DUEL: CLASH cooldown: their swing started %lld ms after ours - FIRST WINS: ours lands, theirs loses its blow", static_cast<long long>(theyMinusUs));
            LoserCut44(slot, false, theirTcLeft);
            return;
        }
        gBeatenSlot = static_cast<int>(slot);
        gBeatenUntil = now + static_cast<uint64_t>(theirTcLeft > 0 ? theirTcLeft : 0) + 400;
        Log("DUEL: CLASH cooldown: their swing started %lld ms before ours - FIRST WINS: ours loses its blow (no trade)", static_cast<long long>(-theyMinusUs));
        LoserCut44(slot, true, theirTcLeft);
    }

    bool Beaten(int slot, uint64_t now) noexcept { return slot == gBeatenSlot && now < gBeatenUntil; }
    bool ClashVoid(int slot, uint64_t now) noexcept { return slot == gVoidSlot && now < gVoidUntil; }

    void Expect(int s, uint64_t now, const char* why)
    {
        const int ow = PsyncOneway(s);
        int ms = kHoldMs + 2 * ow;
        if (ms > kExpMaxMs) ms = kExpMaxMs;
        g.expUntil = now + static_cast<uint64_t>(ms);
        Log("DUEL: PARRY CLASH expected from the lower slot %d (%s) - our contact is held up to %d ms for its pair", s, why, ms);
    }

    // ---- note a partner swing ----------------------------------------------------------
    void NoteSwing(uint32_t slot, int row, int tcMs, uint64_t now)
    {
        if (row < 0 || row >= MduRowCount() || slot >= kMaxPeers) return;
        g.pRow = row; g.pSlot = static_cast<int>(slot); g.pT0 = now - static_cast<uint64_t>(PsyncOneway(static_cast<int>(slot)));
        if (g.parEnd && g.parSlot == static_cast<int>(slot)) {
            if (now < g.parEnd + kFuMs) {
                const char* db = MdgBusy();
                Log("DUEL: PARRY follow-up from slot %u (ps28): its swing %s reached us %+d ms from the parry pair's hand-off, contact on us in ~%d ms; our melee press is %s (%d ms left), our dodge is %s",
                    slot, MDU_MOVES[row].move, static_cast<int>(static_cast<int64_t>(now) - static_cast<int64_t>(g.parEnd)), tcMs,
                    gInitUntil > now ? "still locked: dodge it" : "free again",
                    gInitUntil > now ? static_cast<int>(gInitUntil - now) : 0, db ? db : now < MdgCooldownUntil() ? "on its cooldown" : "available");
            }
            g.parEnd = 0; g.parSlot = -1;
        }
        if (BqReady()) return;   // melee_beat: no local clash detection
        if (MduOn() && MduSwOn() && g.myT0 && MduSlot() == static_cast<int>(slot) && !g.pend && !MduPairOn()) {
            int64_t dt = static_cast<int64_t>(g.pT0) - static_cast<int64_t>(g.myT0);
            const int ow = PsyncOneway(static_cast<int>(slot));
            const int til = dt >= 0
                ? static_cast<int>(static_cast<int64_t>(MduSwTc()) - static_cast<int64_t>(now)) + ow
                : static_cast<int>(static_cast<int64_t>(g.pT0) + tcMs - static_cast<int64_t>(now));
            const int64_t sdt = dt;
            if (dt < 0) dt = -dt;
            if (dt <= ClashMs() && now < g.clashCool[slot])
                FirstWins(slot, sdt, now, static_cast<int>(static_cast<int64_t>(g.pT0) + tcMs - static_cast<int64_t>(now)));
            if (dt <= ClashMs() && ClashOk(static_cast<int>(dt), til, ow) && now >= g.clashCool[slot]) {
                const int ws = ClashWeStart(slot, g.myRow, row);
                if (ws < 0) {
                    if (!Flag("t2r-duel-clash-void.txt") && !Flag("t2r-duel-clash-all-old.txt")) {
                        g.clashCool[slot] = now + 1200;
                        Log("DUEL: CLASH with no SP pair (set %d vs set %d, their %s %d ms from ours): FIRST WINS",
                            g.myRow >= 0 ? MDU_MOVES[g.myRow].set : -1, MDU_MOVES[row].set, MDU_MOVES[row].move, static_cast<int>(dt));
                        FirstWins(slot, sdt, now, static_cast<int>(static_cast<int64_t>(g.pT0) + tcMs - static_cast<int64_t>(now)));
                    } else if (!Flag("t2r-duel-clash-all-old.txt")) {
                        gVoidSlot = static_cast<int>(slot);
                        gVoidUntil = now + 700;
                        g.clashCool[slot] = now + 1200;
                        Log("DUEL: CLASH VOID: their swing %s started %d ms from ours (set %d vs set %d: no SP clash / parry pair) - both contacts are void, no damage either way",
                            MDU_MOVES[row].move, static_cast<int>(dt), g.myRow >= 0 ? MDU_MOVES[g.myRow].set : -1, MDU_MOVES[row].set);
                    } else {
                        Log("DUEL: PARRY CLASH skipped: their swing %s started %d ms from ours, but SP has no clash / parry pair for set %d vs set %d - both blows go on",
                            MDU_MOVES[row].move, static_cast<int>(dt), g.myRow >= 0 ? MDU_MOVES[g.myRow].set : -1, MDU_MOVES[row].set);
                    }
                } else if (ws) {
                    Log("DUEL: PARRY CLASH seen: their swing %s started %d ms from ours (latency corrected, one-way %d ms, first contact %d ms ahead) - our swing is the SP swinger (%s), we start it",
                        MDU_MOVES[row].move, static_cast<int>(dt), ow, til - ow, MexSelf() < static_cast<int>(slot) ? "lower slot" : "their weapon has no row as the swinger");
                    g.pend = 1; g.pendKind = kClash; g.pendBset = MDU_MOVES[row].set; g.pendRel = static_cast<int>(dt);
                    g.pendSw = g.myRow; g.pendAt = now; g.gateTries = 0; g.pendPr = -1;
                } else {
                    Expect(static_cast<int>(slot), now, "their swing started inside the clash rule of ours");
                }
            }
        }
    }

    // ---- our press --------------------------------------------------------------------
    void Press(int row, uint64_t now) { Press2(row, now, false); }

    int Press2(int row, uint64_t now, bool dry)
    {
        if (!dry) gTl = 0;
        if (row < 0 || row >= MduRowCount()) return 0;
        if (!dry) { g.myRow = row; g.myT0 = now; }
        if (!dry && g.fuUntil) {
            if (now < g.fuUntil && MduSlot() == g.fuSlot) {
                Log("DUEL: PARRY follow-up (ps28): our swing %s starts %+d ms from the parry pair's hand-off on slot %d - an ordinary duel swing (contact in ~%d ms, its dodge window as always); its melee press comes back %d ms after the hand-off",
                    MDU_MOVES[row].move, static_cast<int>(static_cast<int64_t>(now) - static_cast<int64_t>(g.fuFrom)), g.fuSlot, Mw45ContactMs() + 20);
                g.fuSw = now;
            }
            g.fuUntil = 0;
        }
        if (BqReady()) return 0;   // melee_beat: the press is an ATTACK intent, the owner rules
        if (!MduOn() || MduSlot() < 0 || g.pSlot != MduSlot() || g.pRow < 0 || g.pend || MduPairOn() ||
            (!dry && !net::match::liveness::Live())) return 0;
        if (dry && (!gIn.frame || Frame() - gIn.frame > 2 || gIn.keyS != MduSlot() ||
                    gIn.keyRow != g.pRow || gIn.keyT0 != g.pT0)) return 0;
        const int s = MduSlot();
        const MduRowT& pm = MDU_MOVES[g.pRow];
        const MduRowT& me = MDU_MOVES[row];

        // the dodge counter cannot be parried (t2r-counter-parry-ps50.txt = parryable again)
        if (!Flag("t2r-counter-parry-ps50.txt") && Md56CounterFrom(static_cast<uint32_t>(s), now)) {
            if (!dry) Log("DUEL: no parry - slot %d's swing is its dodge counter on us (it dodged our blow %llu ms ago): a counter cannot be parried",
                          s, static_cast<unsigned long long>(now - Md56DodgedMs(static_cast<uint32_t>(s))));
            return 0;
        }

        const int ptc = MduPartnerTc(s, g.pRow);
        const int since = static_cast<int>(static_cast<int64_t>(now) - static_cast<int64_t>(g.pT0));
        const int til = ptc - since;
        if (since > ptc + 100 || since < -ClashMs()) return 0;   // no partner swing in progress
        if (!dry && since <= ClashMs() && since <= ptc && now < g.clashCool[s])
            FirstWins(static_cast<uint32_t>(s), -static_cast<int64_t>(since), now, ptc - since);

        float d = 99.0f, dot = -1.0f;
        bool havePos = false, down = false;
        if (dry) {
            d = gIn.d; dot = gIn.dot; havePos = gIn.pos != 0; down = gIn.down != 0;
        } else {
            float pl8[8], ml8[8];
            const uint64_t h = PuppetHandle(static_cast<uint32_t>(s));
            const bool okPl = h && PuppetLocator(h, pl8);
            const bool okMl = MyLoc(ml8);
            if (okPl && okMl && ::engine::math::IsFinite(pl8[0]) && ::engine::math::IsFinite(ml8[0])) {
                const float dx = pl8[0] - ml8[0], dz = pl8[2] - ml8[2];
                d = ::engine::math::Len2(dx, dz);
                const float fx = 2.0f * (ml8[4] * ml8[6] + ml8[7] * ml8[5]);
                const float fz = 1.0f - 2.0f * (ml8[4] * ml8[4] + ml8[5] * ml8[5]);
                const float fl = ::engine::math::Len2(fx, fz);
                if (d > 0.05f && fl > 1e-3f) dot = (fx * dx + fz * dz) / (fl * d);
            }
            havePos = okPl && okMl;
            down = Downed() || LocalHp() <= 0.0f;
        }

        const int ow = PsyncOneway(s);
        const int til1 = since >= 0 ? til : MduMyTc(row) + since;
        int kind = ClashOk(since, til1, ow) ? kClash : kParry;
        const int lb = Lb(ow), seen = til + ow;
        const bool og = OldGate();
        const int hi50 = Md50Narrow() ? Lo(ow) + Md50ParryWMs() : lb + (kMaxLeadMs - kMinLeadMs);
        bool lateClash = false;
        if (!og && kind == kClash && since > kClashBaseMs && seen > Lo(ow) && seen <= hi50) { kind = kParry; lateClash = true; }

        int ws = -1;
        for (;;) {
            const char* no = nullptr;
            ws = -1;
            if (down) no = "we are down";
            else if (!havePos) no = "no positions";
            else if (d > kMduReach + 0.3f) no = "out of reach";
            else if (dot < 0.0f) no = "not facing the attacker within 90 deg (SP melee-direction-check-locator-90s)";
            else if (kind == kParry && now < g.coolUntil[s]) no = "parry cooldown (SP 4 s)";
            else if (kind == kClash && now < g.clashCool[s]) no = "clash cooldown (3 s, no clash chains)";
            else if (kind == kParry && og && til - ow <= kMinLeadMs) no = "too late: frames-til-hit <= 4 once the claim reaches the attacker";
            else if (kind == kParry && !og && seen <= Lo(ow)) no = MwStrict() ? "too late: the contact as we saw it was inside the latency-compensated gate (133 ms, claim must reach the attacker 30 ms before its contact)" : "too late: the contact as we saw it was already due (claim would reach the attacker after its contact; looser late edge)";
            else if (kind == kParry && !og && seen > hi50) no = "too early: SP accepts the parry only 133-300 ms before the contact, this press is an ordinary swing";
            else if (kind == kParry && MduSwOn()) no = "our own swing already runs (parry is a reaction)";
            if (!no && kind == kClash) {
                ws = dry ? gIn.ws[row] : ClashWeStart(static_cast<uint32_t>(s), row, g.pRow);
                if (ws < 0) no = "SP has no clash / parry pair for these two weapons (both blows go on)";
            }
            if (!no && kind == kParry && (dry ? !gIn.par[me.set] : !Flag("t2r-duel-parry-nearest.txt") && RowFor(g.pRow, me.set) < 0))
                no = "SP has no parry pair for their weapon against ours";
            if (no && lateClash && kind == kParry && !Flag("t2r-duel-late-clash-old.txt")) {
                if (!dry) Log("DUEL: PARRY not possible (%s) - the press is inside the clash rule (%+d ms from their swing start): judged as the CLASH", no, since);
                kind = kClash; lateClash = false; continue;
            }
            // ps41 turn lock
            if (dry) {
                if (!(no && since > ow && since <= ptc)) return 0;
                gTlSince = since; gTlNo = no; gTlUntil = now + static_cast<uint64_t>(ptc - since);
                return 1;
            }
            if (no && since > ow && since <= ptc) { gTl = 1; gTlSince = since; gTlNo = no; gTlUntil = now + static_cast<uint64_t>(ptc - since); }
            if (no) {
                Log("DUEL: PARRY no claim vs %s: %s (press %+d ms from their swing start, frames-til-hit %.1f, dist %.2f m, facing %.2f; contact as we saw it %d ms ahead, window %d..%d ms, one-way %d%s)",
                    pm.move, no, since, static_cast<double>(til) * 0.03, static_cast<double>(d), static_cast<double>(dot), seen,
                    og ? kMinLeadMs + 2 * ow : Lo(ow), og ? kMaxLeadMs : lb + (kMaxLeadMs - kMinLeadMs), ow, MwStrict() ? ", strict" : ", loose");
                return 0;
            }
            uint8_t p[5] = { static_cast<uint8_t>(kind), static_cast<uint8_t>(me.set),
                             static_cast<uint8_t>(since & 0xff), static_cast<uint8_t>((since >> 8) & 0xff),
                             static_cast<uint8_t>(row) };
            MduSend(kMdpoClaim, p, 5);
            g.claimAt = now; g.claimKind = kind;
            Log("DUEL: PARRY %sclaim sent vs %s: our press %+d ms from their swing start (one-way %d ms already subtracted), frames-til-hit %.1f (gate > 4), dist %.2f m, facing %.2f; our set %d; contact as we saw it %d ms ahead (window %d..%d ms%s%s)",
                KindTag(kind), pm.move, since, ow, static_cast<double>(til) * 0.03, static_cast<double>(d), static_cast<double>(dot), me.set, seen,
                og ? kMinLeadMs + 2 * ow : Lo(ow), og ? kMaxLeadMs : lb + (kMaxLeadMs - kMinLeadMs), og ? ", OLD gate" : "", MwStrict() ? ", strict" : ", loose");
            if (kind == kClash && ws == 1) {
                g.pend = 1; g.pendKind = kind; g.pendBset = pm.set; g.pendRel = since; g.pendSw = row; g.pendAt = now; g.gateTries = 0; g.pendPr = -1;
            } else if (kind == kClash) {
                Expect(s, now, "our clash claim");
            }
            return 0;
        }
    }

    // ---- turn lock inputs ---------------------------------------------------------------
    void TlInputs(uint64_t now)
    {
        gIn.frame = 0;
        if (!MduOn() || MduSlot() < 0 || g.pSlot != MduSlot() || g.pRow < 0 || g.pRow >= MduRowCount() ||
            !g.pT0 || !net::match::liveness::Live() || !MduTurnLockOn() || MduTlCancelOld()) return;
        const int s = MduSlot();
        if (static_cast<int64_t>(now - g.pT0) > static_cast<int64_t>(MduPartnerTc(s, g.pRow)) + 100) return;
        const uint64_t h = PuppetHandle(static_cast<uint32_t>(s));
        float pl8[8], ml8[8];
        const bool okPl = h && PuppetLocator(h, pl8);
        const bool okMl = MyLoc(ml8);
        gIn.d = 99.0f; gIn.dot = -1.0f; gIn.pos = (okPl && okMl) ? 1 : 0;
        if (okPl && okMl && ::engine::math::IsFinite(pl8[0]) && ::engine::math::IsFinite(ml8[0])) {
            const float dx = pl8[0] - ml8[0], dz = pl8[2] - ml8[2];
            gIn.d = ::engine::math::HDistance(pl8, ml8);
            float fwd[2];
            ::engine::math::QForwardXZ(ml8 + 4, fwd);   // our facing, from the locator quaternion
            const float fl = ::engine::math::Len2(fwd[0], fwd[1]);
            if (gIn.d > 0.05f && fl > 1e-3f)
                gIn.dot = (fwd[0] * dx + fwd[1] * dz) / (fl * gIn.d);
        }
        gIn.down = (Downed() || LocalHp() <= 0.0f) ? 1 : 0;
        if (gIn.keyS != s || gIn.keyRow != g.pRow || gIn.keyT0 != g.pT0) {
            gIn.keyS = s; gIn.keyRow = g.pRow; gIn.keyT0 = g.pT0;
            for (int i = 0; i < MduRowCount(); ++i) gIn.ws[i] = static_cast<int8_t>(ClashWeStart(static_cast<uint32_t>(s), i, g.pRow));
            for (int ps = 0; ps < kMduSetN; ++ps) gIn.par[ps] = static_cast<int8_t>(Flag("t2r-duel-parry-nearest.txt") || RowFor(g.pRow, ps) >= 0);
        }
        gIn.frame = Frame() ? Frame() : 1;
    }

    bool TlCand(uint64_t aname)
    {
        if (!aname || !MduOn() || MduSlot() < 0 || !gIn.frame || g.pSlot != MduSlot() || MduPairOn()) return false;
        return MduRowOf(aname) >= 0;
    }

    bool TlVeto(uint64_t aname)
    {
        const int r = MduRowOf(aname);
        const uint64_t now = Ms();
        if (r < 0 || gP31rOn || PulAttActive() || gMdfwuOn || MpnHoldAtt() || DcArmedAt(now) || MdgAtkLockUntil() > now)
            return false;
        if (now - gNextMs < 300 || now - gP31DirectMs < 300 || (gWinEnd > now && gNextMove)) return false;
        if (!Press2(r, now, true)) return false;
        static uint64_t lastf = 0;
        if (lastf != Frame()) {
            lastf = Frame(); ++gTlHookN;
            Log("DUEL: press during slot %d's swing (+%d ms) - no swing of ours: their turn (parry not available: %s); dodge is open (%s refused in the move search - nothing started, nothing cancelled; melee presses off for %d ms; ps41b #%d)",
                MduSlot(), gTlSince, gTlNo ? gTlNo : "?", MDU_MOVES[r].move, gTlUntil > now ? static_cast<int>(gTlUntil - now) : 0, gTlHookN);
        }
        gTlHookMs = now;
        return true;
    }

    // ---- receive a CLAIM ----------------------------------------------------------------
    int Recv(uint32_t slot, int op, const uint8_t* buf, uint64_t len)
    {
        if (op != kMdpoClaim || len < 9 || slot >= kMaxPeers || !MduOn()) return 0;
        if (BqReady()) return 1;   // melee_beat: claims are not used in beat mode
        const uint64_t now = Ms();
        const int kind = buf[4], bset = buf[5];
        const int rel = static_cast<int16_t>(buf[6] | (buf[7] << 8));
        int sw = -1;
        if (kind > kClash || bset >= kMduSetN) return 1;
        const char* no = nullptr;
        if (MduSlot() != static_cast<int>(slot) || !net::match::liveness::Live()) no = "not in a duel with that slot";
        else if (Downed() || LocalHp() <= 0.0f) no = "we are down";
        else if (g.pend || MduPairOn() || (PsOurs() && !MduSwOn())) no = "another pair runs / is being placed";
        else if (kind == kClash && ClashWeStart(slot, MduSwOn() ? MduSwRow() : g.myRow, buf[8]) != 1) no = "clash: their swing is the SP swinger (or SP has no pair for these weapons) - their pair / no clash";
        else if (kind == kParry && now < (Ps27() ? g.coolUntil[slot] : g.coolThem[slot])) no = "parry cooldown (SP 4 s)";
        else if (kind == kClash && now < g.clashCool[slot]) no = "clash cooldown (3 s, no clash chains)";
        else if (kind == kParry && !MduSwOn()) no = "our swing is not running (it already landed / ended)";
        else if (kind == kClash && !MduSwOn() && !(g.myT0 && now - g.myT0 < 600)) no = "no swing of ours near this clash";
        if (!no) {
            sw = MduSwOn() ? MduSwRow() : g.myRow;
            if (sw < 0) no = "no swing row";
            else if (kind == kParry) {
                const int til = MduMyTc(sw) - rel;
                const int left = static_cast<int>(static_cast<int64_t>(MduSwTc()) - static_cast<int64_t>(now));
                if (!OldGate() && !MwStrict()) {
                    if (left < 0) no = "late: our contact already passed (looser late edge: a claim up to the contact itself)";
                    else Log("DUEL: PARRY claim from slot %u accepted on our timeline (loose late edge): their press at +%d ms of our swing %s (tc %d ms), contact in %d ms (window ends at the contact)", slot, rel, MDU_MOVES[sw].move, MDU_MOVES[sw].tc_ms, left);
                } else if (til <= kMinLeadMs - (OldGate() ? 0 : PsyncOneway(static_cast<int>(slot))))
                    no = "late: frames-til-hit <= 4 on our swing timeline";
                else if (left < (OldGate() || MwStrict() ? 30 : 0)) no = "late: our contact is due";
                else Log("DUEL: PARRY claim from slot %u accepted on our timeline: their press at +%d ms of our swing %s (tc %d ms, one-way already subtracted by them), frames-til-hit %.1f > 4, contact in %d ms", slot, rel, MDU_MOVES[sw].move, MDU_MOVES[sw].tc_ms, static_cast<double>(til) * 0.03, left);
            }
        }
        if (no) {
            Log("DUEL: PARRY %sclaim from slot %u refused: %s (rel %+d ms, contact in %d ms, %s) - the blow goes on",
                KindTag(kind), slot, no, rel, MduSwOn() ? static_cast<int>(static_cast<int64_t>(MduSwTc() - now)) : -9999, MwStrict() ? "strict" : "loose");
            return 1;
        }
        g.pend = 1; g.pendKind = kind; g.pendBset = bset; g.pendRel = rel; g.pendSw = sw; g.pendAt = now; g.gateTries = 0; g.pendPr = -1;
        return 1;
    }

    // ---- hold our contact ---------------------------------------------------------------

} // namespace gameplay::melee_duel_parry
