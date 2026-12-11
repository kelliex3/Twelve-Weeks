// melee_duel_parry.c transcribed to native engine conventions.
// The melee DUEL's PARRY / CLASH beat. Log "DUEL: PARRY ...".
// Native `gameplay::melee_duel`, `gameplay::ctxdown`, `net::anim::{paired,psync}`,
// `gameplay::melee_dodge`, `gameplay::melee_beat`, `engine::anim`, `LOCATOR`.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-duel-parry.hpp"
#include "engine/core/time/perf.hpp"
#include "gameplay/melee/melee-hit-react.hpp"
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

#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-contact.hpp"
#include "gameplay/melee/melee-beat.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-duel-tl.hpp"
#include "gameplay/melee/dcounter.hpp"
#include "gameplay/melee/melee-hitfx.hpp"
#include "gameplay/melee/motion.hpp"
#include "gameplay/melee/ctxdown.hpp"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

// ---- the generated duel tables (verbatim data already in the checkout) ----------
namespace {
#define CD_RAW_PAIR(att, vic, spd, cut) { att, vic, (spd), (cut) }
#include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#include "gameplay/melee/ctxdown-rows/mduel_parry.h"
}

namespace gameplay::melee_duel_parry {

    namespace {

        // ---- duel engine constants (melee_duel.c) -----------------------------------
        inline constexpr float kMduReach = 2.4f;   // ext MDU_REACH
        inline constexpr int   kMduSetN   = 5;      // MDU_NSET

        // ---- our state (ext g_mdp) ---------------------------------------------------
        State g;

        // first-wins / clash-void rulings
        uint64_t gBeatenUntil = 0;
        int      gBeatenSlot = -1;
        uint64_t gVoidUntil = 0;
        int      gVoidSlot = -1;

        // turn lock
        int      gTl = 0;
        int      gTlSince = 0;
        const char* gTlNo = nullptr;
        uint64_t gTlUntil = 0;
        uint64_t gTlHookMs = 0;
        int      gTlHookN = 0;

        // the dry judge's cached inputs (g_mdp_in)
        struct TlCache {
            uint64_t frame = 0, keyT0 = 0;
            int keyRow = -1, keyS = -1, pos = 0, down = 0;
            float d = 99.0f, dot = -1.0f;
            int8_t ws[256] = {};
            int8_t par[kMduSetN] = {};
        };
        TlCache gIn;

        // misc native state
        bool     gPunchThud = false;
        uint64_t gSwingT0 = 0;
        uint64_t gNextMs = 0, gWinEnd = 0, gNextMove = 0;
        bool     gP31rOn = false; uint64_t gP31DirectMs = 0;
        bool     gMdfwuOn = false;
        bool     gPairOn = false;
        int      gPairRole = 0;
        int      gPairRow = -1;
        uint64_t gPairMs = 0;
        uint64_t gLockUntil = 0;
        uint64_t gInitUntil = 0;
        int      gMduRole = 0;
        int      gMduKind = 0;
        uint64_t gMduKillS = 0;

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        uint64_t Frame() { return engine::frame::Count(); }

        float LocalHp() { return engine::local_player::Health(); }
        bool  Downed() { return net::match::downed::IsDown(); }
        bool  MduPartnerOk(int s) { return s >= 0 && s < kMaxPeers; }

        bool Flag(const char* f) { return engine::flag::Present(f); }

        float Wrap180(float a) { while (a > 180.0f) a -= 360.0f; while (a < -180.0f) a += 360.0f; return a; }

        uint64_t Fnv64Rt(const char* s) noexcept
        {
            uint64_t h = 14695981039346656037ull;
            for (; s && *s; ++s) { h ^= static_cast<unsigned char>(*s); h *= 1099511628211ull; }
            return h;
        }

        bool PsOurs() { return net::anim::paired::Get().role != 0 && net::anim::paired::Get().role != 3; } // PS_OURS
        int  PsRole() { return net::anim::paired::Get().role; }
        int  PsKind() { return net::anim::paired::Get().kind; }
        uint64_t PsUid() { return net::anim::paired::Get().uid; }

        // g_mdu accessors
        uint64_t MduSwT0() { return melee_duel::State().swT0; }
        bool MduSwLethal() { return melee_duel::State().swLethal; }

        // g_mdg accessors (melee_dodge cadence)
        uint64_t MdgCooldownUntil() { return gameplay::melee_dodge::CooldownUntil(); }
        uint64_t MdgPressMs() { return melee_dodge::CadenceState().atkLockUntil; }
        uint64_t MdgAtkLockUntil() { return melee_dodge::CadenceState().atkLockUntil; }
        const char* MdgBusy() { return gameplay::melee_dodge::MdgOwnClipOn() ? "dodge clip" : nullptr; }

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
        const char* MoSrc(const char* name) { return name; }

    } // namespace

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
                std::fabs(d - a0) > kStartOffM && std::fabs(d - a1) <= kStartOffM)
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
    void LoserCut44(uint32_t slot, bool weLost, int theirTcLeft)
    {
        if (Flag("t2r-duel-loser-cut-old.txt")) { Log("DUEL: first-wins loser cut OFF (t2r-duel-loser-cut-old.txt) - the losing wind-up plays to its contact (ps44 T4)"); return; }
        const uint64_t n = NowMs();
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
            if (okPl && okMl && std::isfinite(pl8[0]) && std::isfinite(ml8[0])) {
                const float dx = pl8[0] - ml8[0], dz = pl8[2] - ml8[2];
                d = std::sqrt(dx * dx + dz * dz);
                const float fx = 2.0f * (ml8[4] * ml8[6] + ml8[7] * ml8[5]);
                const float fz = 1.0f - 2.0f * (ml8[4] * ml8[4] + ml8[5] * ml8[5]);
                const float fl = std::sqrt(fx * fx + fz * fz);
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
        if (okPl && okMl && std::isfinite(pl8[0]) && std::isfinite(ml8[0])) {
            const float dx = pl8[0] - ml8[0], dz = pl8[2] - ml8[2];
            gIn.d = std::sqrt(dx * dx + dz * dz);
            const float fx = 2.0f * (ml8[4] * ml8[6] + ml8[7] * ml8[5]);
            const float fz = 1.0f - 2.0f * (ml8[4] * ml8[4] + ml8[5] * ml8[5]);
            const float fl = std::sqrt(fx * fx + fz * fz);
            if (gIn.d > 0.05f && fl > 1e-3f) gIn.dot = (fx * dx + fz * dz) / (fl * gIn.d);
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
        const uint64_t now = NowMs();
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
        const uint64_t now = NowMs();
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

    void PendPair(int kind, int bset, int sw, int rel, uint64_t at) noexcept
    {
        g.pend = 1; g.pendKind = kind; g.pendBset = bset; g.pendSw = sw; g.pendRel = rel;
        g.pendAt = at; g.gateTries = 0; g.pendPr = -1;
    }


    // =====================================================================================
    // Native seams (engine / duel / ctxdown / psync / paired). Facts the ext read through
    // raw engine memory now come from native modules; where this checkout has no producer
    // the seam is conservative and says so - no fabricated bytes.
    // =====================================================================================

    int MduPartnerTc(int, int row) noexcept { return MduRowAt(row).tcMs; }
    int MduMyTc(int row) noexcept { return MduRowAt(row).tcMs; }
    int MduRowOf(uint64_t aname) noexcept { return melee_duel::RowOf(aname); }
    bool MduOn() noexcept { return melee_duel::Active(); }
    int MduSlot() noexcept { return melee_duel::State().slot; }
    bool MduSwOn() noexcept { return melee_duel::State().swOn; }
    bool MduSwDone() noexcept { return melee_duel::State().swDone; }
    int MduSwRow() noexcept
    {
        // Return the row index of the current swing move, or -1 if none.
        const auto& st = gameplay::melee_duel::State();
        if (!st.swOn || !st.move) return -1;
        return gameplay::melee_duel::RowOf(st.move);
    }
    uint64_t MduSwTc() noexcept
    {
        // the running swing's contact on our clock: its start + the row's SP contact time.
        const auto& st = gameplay::melee_duel::State();
        if (!st.swOn) return 0;
        return st.swT0 + static_cast<uint64_t>(gameplay::melee_duel::RowTcMs(gameplay::melee_duel::RowOf(st.move)));
    }
    uint64_t MduSwD() noexcept
    {
        // the swing's SP contact distance: the row's, or the duel's own override
        const auto& st = gameplay::melee_duel::State();
        if (st.swD > 0.0f) return static_cast<uint64_t>(st.swD);
        return static_cast<uint64_t>(gameplay::melee_duel::RowDist(gameplay::melee_duel::RowOf(st.move)));
    }
    void MduSetSwD(float d) noexcept { melee_duel::State().swD = d; }
    bool MduPairOn() noexcept { return gPairOn; }
    void MduSwingStop(const char* why) noexcept
    {
        // our swing record ends (its contact is over / it was cut)
        auto& st = melee_duel::State();
        if (!st.swOn) return;
        st.swOn = false; st.swDone = true;
        TO1_LOG("DUEL: our swing stopped (%s)", why ? why : "?");
    }
    void MduOwnSwingCancel(const char* why) noexcept
    {
        // the engine swing is cancelled but the record's contact still rules
        auto& st = melee_duel::State();
        st.swOn = false;
        TO1_LOG("DUEL: our own swing cancelled (%s)", why ? why : "?");
    }
    void MduSend(int op, const uint8_t* data, int len) noexcept
    {
        // ext mdu_send: family-5 header [5][op][uid lo][uid hi] + up to 12 payload bytes,
        // unicast to the duel partner.
        const auto& st = melee_duel::State();
        if (st.slot < 0) return;
        uint8_t b[16] = { 5, static_cast<uint8_t>(op),
                          static_cast<uint8_t>(st.uid), static_cast<uint8_t>(st.uid >> 8) };
        if (len > 12) len = 12;
        if (len > 0 && data) std::memcpy(b + 4, data, static_cast<size_t>(len));
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX), b,
                                   static_cast<uint8_t>(4 + len), static_cast<uint8_t>(st.slot));
    }
    bool MduTurnLockOn() noexcept { return true; }
    bool MduTlCancelOld() noexcept { return Flag("t2r-turnlock-cancel-old.txt"); }

    int PsyncOneway(int slot) noexcept
    {
        const int ping = NetPlayers::BySlot(slot).PingMs();
        return ping > 0 ? ping / 2 : 0;
    }
    uint64_t PsyncMs() noexcept { return NowMs(); }
    float PsyncDur(uint64_t ent, uint64_t sid) noexcept
    {
        if (!ent || !sid) return 0.0f;
        return net::anim::psync::Dur(ent, sid);
    }
    bool PsyncStart(int kind, uint32_t vicSlot, const char* attClip, const char* vicClip,
                    const float ap7[7], float killS, int flags, int pair, uint64_t weapon,
                    uint64_t move) noexcept
    {
        return net::anim::psync::Start(kind, vicSlot, attClip, vicClip, ap7, killS, flags, pair, weapon, move);
    }
    int PsyncRole() noexcept { return net::anim::paired::Get().role; }
    int PsyncKind() noexcept { return net::anim::paired::Get().kind; }
    uint64_t PsyncUid() noexcept { return net::anim::paired::Get().uid; }
    float PsyncKillS() noexcept { return net::anim::paired::Get().killS; }

    int MexSelf() noexcept { return net::session::MySlot(); }
    bool MwStrict() noexcept { return Flag("t2r-melee-strict.txt"); }
    int Mw45ContactMs() noexcept { return 330; }   // ext mw45_contact_ms (t2r-windup-330-ps45-old.txt = 380)
    bool Md50Narrow() noexcept
    {
        // ps50: the dodger's priority is active (we stay locked to its contact)
        return !Flag("t2r-duel-turnlock-ps40.txt") &&
               gameplay::melee_duel::State().md50PriUntil > NowMs();
    }   // g_md50_narrow (dodger's priority)
    int Md50ParryWMs() noexcept { return 90; }      // MD50_PARRY_W_MS
    bool BqReady() noexcept { return gameplay::melee_beat::DuelActive(); }   // the beat is running for this duel
    bool SkSteady() noexcept { return net::match::skills::Skl(net::match::skill_sync::core::kSteady) > 0; }
    bool SkCounterLate() noexcept { return net::match::skills::Skl(net::match::skill_sync::core::kRiposte) >= 2; }
    bool Md56CounterFrom(uint32_t slot, uint64_t now) noexcept { return gameplay::melee_dodge::Md56CounterFrom(static_cast<int>(slot), now); }
    uint64_t Md56DodgedMs(uint32_t slot) noexcept { return gameplay::melee_dodge::Md56DodgedMs(static_cast<int>(slot)); }

    uint64_t PuppetHandle(uint32_t slot) noexcept { return NetPlayers::BySlot(static_cast<int>(slot)).npcSid; }
    bool PuppetLocator(uint64_t h, float out8[8]) noexcept
    {
        if (!h) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(h);
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    }
    bool MyLoc(float out8[8]) noexcept { return PlayerLocator(out8); }
    bool PlayerLocator(float out8[8]) noexcept
    {
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
        out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
        return true;
    }
    bool PsLocOk(const float l8[8]) noexcept
    {
        for (int i = 0; i < 8; ++i) if (i != 3 && !std::isfinite(l8[i])) return false;
        const float n = l8[4]*l8[4] + l8[5]*l8[5] + l8[6]*l8[6] + l8[7]*l8[7];
        return n > 0.25f && n < 4.0f && std::fabs(l8[0]) < 1e5f && std::fabs(l8[1]) < 1e5f && std::fabs(l8[2]) < 1e5f;
    }

    int CdPairOfMove(uint64_t move) noexcept
    {
        for (int i = 0; i < ctxdown::Count(); ++i) {
            const char* n = ctxdown::At(i).name;
            if (n && Fnv64Rt(n) == move) return i;
        }
        return -1;
    }
    bool CdPairLoaded(int pr) noexcept { return pr >= 0 && pr < ctxdown::Count(); }
    const char* CdName(int pr) noexcept { return pr >= 0 && pr < ctxdown::Count() ? ctxdown::At(pr).name : "?"; }
    const char* CdAtt0(int pr) noexcept
    {
        if (pr < 0 || pr >= ctxdown::Count()) return "";
        const ctxdown::Pair& p = ctxdown::At(pr);
        return p.nseg > 0 ? p.seg[0].att : p.name;
    }
    const char* CdVic0(int pr) noexcept
    {
        if (pr < 0 || pr >= ctxdown::Count()) return "";
        const ctxdown::Pair& p = ctxdown::At(pr);
        return p.nseg > 0 ? p.seg[0].vic : p.name;
    }
    bool CdAnchor(int pr, uint64_t h, const float* vl, const float* me, float p0,
                  float ap7[7], float* da) noexcept
    {
        return CdAnchorAt(pr, h, vl, me, p0, ap7, da, nullptr);
    }
    bool CdAnchorAt(int pr, uint64_t h, const float* vl, const float* me, float p0,
                    float ap7[7], float* da, float saOut[3]) noexcept
    {
        // tools/ext/dcounter.c dc_anchor, on native cd_offset_at + ps_* math.
        if (pr < 0 || pr >= ctxdown::Count() || !vl || !me || !ap7) return false;
        float cv[8], ca[8], a8[8], sv[8], sa[8];
        const int subOff = engine::perf::SubReg("anchor.offset");
        const int64_t qOff = engine::perf::Qpc();
        if (!ctxdown::OffsetAt(h, CdVic0(pr), p0, cv)) return false;
        if (!ctxdown::OffsetAt(SID("player"), CdAtt0(pr), p0, ca)) return false;
        engine::perf::SubCost(subOff, engine::perf::Qpc() - qOff);
        const float dx = me[0] - vl[0], dz = me[2] - vl[2];
        if (dx*dx + dz*dz < 0.0025f) return false;
        const float want = ::atan2f(dx, dz);
        const float got0 = ::atan2f(ca[0] - cv[0], ca[2] - cv[2]);
        float yaw = 0.0f, best = 1e9f;
        const float cand[2] = { want - got0, got0 - want };
        for (int k = 0; k < 2; ++k) {
            const float ap0[7] = { 0, 0, 0, 0, ::sinf(cand[k] * 0.5f), 0, ::cosf(cand[k] * 0.5f) };
            engine::anim::PsAp8(ap0, a8);
            engine::anim::PsCompose(a8, cv, sv);
            engine::anim::PsCompose(a8, ca, sa);
            const float r = std::fabs(Wrap180((want - ::atan2f(sa[0]-sv[0], sa[2]-sv[2])) * 57.29578f));
            if (r < best) { best = r; yaw = cand[k]; }
        }
        if (best > 5.0f) return false;
        const float ap0[7] = { 0, 0, 0, 0, ::sinf(yaw * 0.5f), 0, ::cosf(yaw * 0.5f) };
        engine::anim::PsAp8(ap0, a8);
        engine::anim::PsCompose(a8, cv, sv);
        engine::anim::PsCompose(a8, ca, sa);
        ap7[0] = vl[0] - sv[0]; ap7[1] = vl[1] - sv[1]; ap7[2] = vl[2] - sv[2];
        ap7[3] = 0; ap7[4] = ::sinf(yaw * 0.5f); ap7[5] = 0; ap7[6] = ::cosf(yaw * 0.5f);
        engine::anim::PsAp8(ap7, a8);
        engine::anim::PsCompose(a8, ca, sa);
        if (da) *da = std::sqrt((sa[0]-me[0])*(sa[0]-me[0]) + (sa[2]-me[2])*(sa[2]-me[2]));
        if (saOut) { saOut[0] = sa[0]; saOut[1] = sa[1]; saOut[2] = sa[2]; }
        return true;
    }
    void CdHandsBegin(int) noexcept {}
    float MduAuthDist(int row, uint64_t) noexcept
    {
        // the row's authored contact distance (0 = the pair's own)
        return row >= 0 && row < melee_duel::RowCount()
            ? static_cast<float>(melee_duel::RowDist(row)) : 0.0f;
    }

    void MhrStop(uint64_t ent, uint64_t sid, float blend) noexcept { melee_hit_react::MhrStop(ent, sid, blend); }
    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend) noexcept
    {
        // ext mhr_animate: animate_ with a blend-in and a start phase.
        if (!ent || ent == ~0ULL || !sid || sid == ~0ULL) return ~0ULL;
        return engine::anim::AnimateFromSid(static_cast<StringId64>(ent), static_cast<StringId64>(sid), blend, phase);
    }
    void MhrPunchAt(uint64_t ent, int strength, const char* tag) noexcept
    {
        // ext mhr_punch_at: plays the punch vox on the body (dm_say of the effort line).
        if (!ent || ent == ~0ULL || !tag) return;
        const char* vox = strength >= 2 ? "vox-eff-gen-fight-give-wpn-med" : "vox-eff-gen-fight-give-med";
        DC::Call<"dm_say">(ent, SID(vox), 2);
    }
    bool EsfxPlay(const char* ev, uint64_t ent, const char* joint) noexcept
    {
        // ext esfx_play: the event at the body's joint.
        if (!ev || !ent || ent == ~0ULL) return false;
        const uint64_t r = AUDIO::PLAY_SOUND_AT_JOINT(SID(ev), ent, SID(joint ? joint : "spined"), 0, 0);
        return r != ~0ULL;
    }

    bool DtlOn() noexcept { return gameplay::melee_duel_tl::On(); }
    int DtlRunSrc() noexcept { return gameplay::melee_duel_tl::RunSrc(); }
    int DtlRunSlot() noexcept { return gameplay::melee_duel_tl::RunSlot(); }
    uint64_t DtlRunSid() noexcept { return gameplay::melee_duel_tl::RunSid(); }
    uint64_t DtlRunEnt() noexcept { return gameplay::melee_duel_tl::RunEnt(); }
    uint64_t DtlRunEnd() noexcept { return gameplay::melee_duel_tl::RunEnd(); }
    uint64_t DtlRunT0() noexcept { return gameplay::melee_duel_tl::RunT0(); }
    void DtlRunEndAt(uint64_t ms) noexcept { gameplay::melee_duel_tl::RunEndAt(ms); }
    void DtlRunCancelAt(uint64_t ms) noexcept { gameplay::melee_duel_tl::RunCancelAt(ms); }
    void DtlSpeed(uint64_t ent, uint64_t, float speed) noexcept { gameplay::motion::MoRateDc(ent, speed); }
    int DtlSrcSwing() noexcept { return gameplay::melee_duel_tl::SrcSwing(); }

    int MctCancelCarry44(uint32_t slot, const char* why) noexcept
    {
        return gameplay::melee_duel_contact::CancelCarry(slot, why);
    }

    bool PadInjBlock(const char* command, uint64_t until) noexcept
    {
        const uint64_t now = NowMs();
        if (until <= now) return false;
        return engine::padinject::PressHeld(command, until - now);
    }

    void FinposBegin(int, int, int, uint64_t, const char*) noexcept {}
    uint64_t S60(int ms) noexcept { return ms > 0 ? static_cast<uint64_t>(ms) * 60 / 1000 : 0; }

    void MoWrite(uint64_t ent, const void* buf, const char* src, int a) noexcept
    {
        // every melee body write goes through the one Motion funnel
        gameplay::motion::MoWrite(ent, buf, src, a);
    }
    void PsBfFromLoc(void* bf, const float* l8) noexcept
    {
        if (!bf || !l8) return;
        net::anim::psync::BfFromLoc(*static_cast<net::anim::psync::BoundFrame*>(bf), l8);
    }

    int PgGate(uint32_t slot, const char* att, const char* vic, const float ap7[7],
               const float pv[3], const float ml[3], int gun, const char* tag) noexcept
    {
        return net::anim::pairshift::PgGate(slot, att, vic, ap7, pv, ml, gun, tag);
    }
    void SetPgEndPh(float ph) noexcept { net::anim::pairshift::SetEndPh(ph); }

    uint64_t DcWeapon() noexcept { return net::engine::GetPlayerWeaponId(NetPlayers::LocalPtr()); }
    uint64_t CancelMeleeAction() noexcept { return DC::Call<"cancel-melee-action">(SID("player")); }

    bool PulAttActive() noexcept { return net::match::melee_pullout_bridge::CameraActive(); }
    bool MpnHoldAtt() noexcept { return gameplay::melee_duel_pin::HoldAttOn(); }
    bool DcArmedAt(uint64_t now) noexcept { return gameplay::dcounter::ArmedAt(now); }

    // the shown victim half's state (ext g_vis_vic_* / g_mpose_att_*): one record the
    // other melee owners read
    namespace {
        struct VisVic { const char* anim = nullptr; uint64_t puppet = 0, frame = 0; int poseAtt = 0; } g_vis;
    }
    void SetGVisVicAnim(const char* anim) noexcept { g_vis.anim = anim; }
    void SetGVisVicPuppet(uint64_t h) noexcept { g_vis.puppet = h; }
    void SetGVisVicFrame(uint64_t f) noexcept { g_vis.frame = f; }
    void SetGPoseAtt(int slot) noexcept { g_vis.poseAtt = slot; }
    const char* GVisVicAnim() noexcept { return g_vis.anim; }
    uint64_t GVisVicPuppet() noexcept { return g_vis.puppet; }
    uint64_t GVisVicFrame() noexcept { return g_vis.frame; }
    int GPoseAtt() noexcept { return g_vis.poseAtt; }

    uint64_t MduInitUntil() noexcept { return gInitUntil; }
    void SetMduInitUntil(uint64_t until) noexcept { gInitUntil = until; }
    void SetMduLockUntil(uint64_t until) noexcept { gLockUntil = until; }

} // namespace gameplay::melee_duel_parry
