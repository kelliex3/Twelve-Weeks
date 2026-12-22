// meleeenv.cpp - melee next to a car: the engine's move search must not pick a
// glass-break swing over the enemy swing (port of tools/ext/meleeenv.c).
//
// The ext hooks FindMeleeMove / CanMeleeAttackExecute inline and answers "no"
// per candidate. This checkout has no inline engine hook (the engine layer owns
// that seam), so the veto logic is a real per-candidate function
// (`VetoCandidate`) that the hook calls; `SetInMoveSearch` carries the search
// state the ext kept in g_me_in_find.
//
// Log "melee env:". Not runtime-verified.

#include "engine/core/math.hpp"
#include "gameplay/melee/env/meleeenv.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "net/game/session/player-status.hpp"
#include "net/match/player/net-player.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::meleeenv {

    namespace {

        uint64_t Ms()
        {
            const double m = engine::frame::Ms();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        bool g_inFind = false;
        int  g_cacheSlot = -2;
        uint64_t g_cacheFrame = 0;
        float g_cacheD = 0.0f;
        uint64_t g_lastGlassLog = 0, g_lastGlassSid = 0;
        uint64_t g_lastOpenLog = 0;

        // cached opt-outs (ext re-reads every 2 s)
        struct Cached { int v = -1; uint64_t at = 0; };
        bool FlagCached(Cached& c, const char* name)
        {
            const uint64_t now = Ms();
            if (c.v < 0 || now - c.at >= 2000) {
                c.at = now ? now : 1;
                c.v = engine::flag::Present(name) ? 1 : 0;
            }
            return c.v != 0;
        }
        Cached g_glassOk, g_disOk, g_opOk;

        bool SameSlotFrame(uint64_t frame) { return g_cacheFrame == frame && g_cacheSlot != -2; }

        // ---- ps31 / ps32 / ps33 (melee_duel.c mdu_open_* / mdu_p32_*) ----------
        inline constexpr float kFarMinM     = 3.0f;    // P31_FAR_MIN
        inline constexpr float kLeftM       = 2.0f;    // P31_LEFT_M
        inline constexpr float kLeftEnderM  = 3.0f;    // P31_LEFT_ENDER_M
        inline constexpr uint64_t kEnderMs  = 2500;    // P31_ENDER_MS

        // P31_OPEN: the set's step-1 opener, its -far twin and its left jab
        struct OpenRow { const char* open; const char* farRow; const char* leftRow; };
        const OpenRow kOpen[] = {
            { "fist-light-attack-1", "fist-light-attack-1-far", "fist-light-attack-left-1" },
            { "abby-1h-blunt-light-1", "ellie-1h-blunt-light-1-far", nullptr },
            { "ellie-1h-blunt-light-1", "ellie-1h-blunt-light-1-far", nullptr },
            { "ellie-1h-blade-light-1", "ellie-1h-blade-light-1-far", nullptr },
            { "ellie-2h-blunt-attack-1", "ellie-2h-blunt-attack-1-far", nullptr },
            { "switchblade-light-attack-1", "switchblade-light-attack-1-far", nullptr },
        };
        constexpr int kOpenN = sizeof kOpen / sizeof kOpen[0];

        // mdu_p31_tick's decision inputs, cached once per frame in Tick()
        int g_p31Slot = -1;
        uint64_t g_p31Frame = 0;
        float g_p31D = -1.0f;
        bool g_p31Lethal = false;
        uint64_t g_lastSwT0 = 0, g_lastUid = 0, g_lastStartMs = 0;
        uint64_t g_forceIntroUntil = 0;

        int g_ender = 0;            // 1 = 4-punch, 2 = 4-kick
        uint64_t g_enderMs = 0;
        bool g_p32Done = false, g_p33Done = false;
        uint64_t g_p33EnderMs = 0;
        int g_p33Hand = 0;          // which hand the next 1h blunt blow 5 takes
        uint64_t g_wantSid = 0;
        const char* g_wantName = nullptr;
        const char* g_was = nullptr;
        uint64_t g_vetoMs = 0;
        int g_vetoSlot = -1;
        float g_vetoD = 0.0f;

        float SlotDist(int slot) noexcept
        {
            if (slot < 0 || slot >= kMaxPeers) return -1.0f;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.npcSid) return -1.0f;
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const Transform t = LOCATOR::GET_TRANSFORM(p.npcSid);
            if (!::engine::math::IsFinite(me.Position.x) || !::engine::math::IsFinite(t.Position.x)) return -1.0f;
            const float dx = t.Position.x - me.Position.x, dz = t.Position.z - me.Position.z;
            return ::engine::math::Len2(dx, dz);
        }

        // a row of the generated move table exists here (mdu_row_named + its pair)
        bool RowOkName(const char* n) noexcept
        {
            if (!n) return false;
            return gameplay::melee_duel::RowOf(SID(n)) >= 0;
        }

    } // namespace

    bool On() noexcept { return !GlassOk(); }

    int EnemyAhead(float* dist) noexcept
    {
        if (dist) *dist = kReachM;
        const uint64_t frame = engine::frame::Count();
        if (SameSlotFrame(frame)) { if (dist) *dist = g_cacheD; return g_cacheSlot; }

        int best = -1;
        float bd = kReachM;
        const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
        if (::engine::math::IsFinite(me.Position.x) && ::engine::math::IsFinite(me.Position.z)) {
            float fwd[2];
            ::engine::math::QForwardXZ(&me.Rotation.x, fwd);
            const float fx = fwd[0], fz = fwd[1];
            for (int s = 0; s < kMaxPeers; ++s) {
                if (!net::player_status::PuppetAlive(s)) continue;
                if (NetPlayers::SlotIsFriendly(s)) continue;
                if (net::player_status::PuppetDowned(s)) continue;
                const NetPlayer& p = NetPlayers::BySlot(s);
                if (!p.npcSid) continue;
                const Transform t = LOCATOR::GET_TRANSFORM(p.npcSid);
                if (!::engine::math::IsFinite(t.Position.x) || !::engine::math::IsFinite(t.Position.z)) continue;
                const float dx = t.Position.x - me.Position.x, dz = t.Position.z - me.Position.z;
                const float dy = t.Position.y - me.Position.y;
                const float d = ::engine::math::Len2(dx, dz);
                if (d > bd || dy > kHeightM || dy < -kHeightM) continue;
                if (d > 0.15f && (dx * fx + dz * fz) / d < kConeCos) continue;   // cos 70 deg
                best = s; bd = d;
            }
        }
        g_cacheFrame = frame;
        g_cacheSlot = best;
        g_cacheD = bd;
        if (dist) *dist = bd;
        return best;
    }

    void SetInMoveSearch(bool in) noexcept { g_inFind = in; }
    bool InMoveSearch() noexcept { return g_inFind; }

    bool VetoCandidate(uint64_t moveName) noexcept
    {
        return VetoBefore(moveName) || VetoAfter(moveName);
    }

    bool VetoBefore(uint64_t moveName) noexcept
    {
        if (!moveName) return false;

        // v5-dis3 ENGINE DISARM VETO: every player disarm move answers "no" -
        // the duel / ctxdown disarm rows own disarms.
        if (DisarmMove(moveName) && !DisarmOk()) {
            static uint64_t last = 0, lastSid = 0;
            const uint64_t now = Ms();
            if (moveName != lastSid || now - last > 500)
                TO1_LOG("melee: engine disarm candidate %016llx refused%s - the duel / ctxdown disarm row owns disarms (t2r-engine-disarm-ok.txt = stock)",
                    static_cast<unsigned long long>(moveName), g_inFind ? " in the move search" : " (auto transition / prompt check)");
            last = now; lastSid = moveName;
            return true;
        }

        // ps32: no engine-side stun -hit move (state, "Grab / Strike" prompt) on a player
        if (EngineStunHit(moveName)) {
            static uint64_t last = 0;
            const uint64_t now = Ms();
            if (now - last > 500)
                TO1_LOG("melee: engine -hit candidate %016llx of a fist stun-combo strike refused%s - the duel's synced pair plays both halves (ps32)",
                    static_cast<unsigned long long>(moveName), g_inFind ? " in the move search" : " (auto transition)");
            last = now;
            return true;
        }

        return false;
    }

    bool VetoAfter(uint64_t moveName) noexcept
    {
        if (!moveName) return false;

        // ps41b TURN LOCK: the partner's swing is registered on us and this press
        // would be no parry / clash claim - refuse the row the engine would start.
        if (g_inFind && melee_duel_parry::TlVeto(moveName)) return true;

        // ps31 SP OPENER RULE: only when the engine itself passed the candidate.
        if (g_inFind && OpenerCand(moveName) && OpenerVeto(moveName)) {
            const uint64_t now = Ms();
            if (now - g_lastOpenLog > 250) {
                g_lastOpenLog = now;
                TO1_LOG("melee: opener candidate %016llx passed the engine's own check and is refused in the move search - SP's opener rule wants another row (ps31; t2r-duel-opener-ps30.txt = off)",
                    static_cast<unsigned long long>(moveName));
            }
            return true;
        }

        // glass break: only inside the search, and only next to an enemy in front.
        if (g_inFind && !GlassOk() && GlassMove(moveName)) {
            float d = 0.0f;
            const int s = EnemyAhead(&d);
            const uint64_t now = Ms();
            if (s < 0) {
                if (now - g_lastGlassLog > 500) {
                    g_lastGlassLog = now;
                    TO1_LOG("melee: glass move %016llx allowed (no enemy within 2.5 m in front)",
                        static_cast<unsigned long long>(moveName));
                }
                return false;
            }
            if (now - g_lastGlassLog > 250 || g_lastGlassSid != moveName) {
                g_lastGlassLog = now; g_lastGlassSid = moveName;
                TO1_LOG("melee: env move %016llx (glass break) refused - enemy slot %d at %.2f m",
                    static_cast<unsigned long long>(moveName), s, static_cast<double>(d));
            }
            return true;
        }
        return false;
    }

    void Tick()
    {
        g_cacheSlot = -2;   // the next EnemyAhead rescans this frame
        g_cacheFrame = 0;

        // mdu_p31_tick: the opener-rule decision inputs of this frame (the move
        // search runs later in the frame and reads only these).
        const auto& st = gameplay::melee_duel::State();
        const uint64_t now = Ms();
        if (st.on && st.slot >= 0) {
            g_p31Slot = st.slot;
            g_p31Frame = engine::frame::Count();
            g_p31D = SlotDist(st.slot);
            g_p31Lethal = st.swLethal;
            // a new swing or a new exchange = "a start of our own" (ext g_mdu_next_ms / direct_ms)
            if (st.swT0 && st.swT0 != g_lastSwT0) { g_lastSwT0 = st.swT0; g_lastStartMs = now; }
            if (st.uid && st.uid != g_lastUid) { g_lastUid = st.uid; g_lastStartMs = now; }
        } else {
            g_p31Slot = -1;
            g_p31D = -1.0f;
            g_p31Lethal = false;
        }
    }

    void Reset()
    {
        g_inFind = false;
        g_cacheSlot = -2; g_cacheFrame = 0; g_cacheD = 0.0f;
        g_lastGlassLog = g_lastGlassSid = g_lastOpenLog = 0;
        g_glassOk = Cached{}; g_disOk = Cached{}; g_opOk = Cached{};
        g_ender = 0; g_enderMs = 0; g_p32Done = g_p33Done = false; g_p33Hand = 0; g_p33EnderMs = 0;
        g_wantSid = 0; g_wantName = nullptr; g_was = nullptr;
        g_vetoMs = 0; g_vetoSlot = -1; g_vetoD = 0.0f;
        g_p31Slot = -1; g_p31Frame = 0; g_p31D = -1.0f; g_p31Lethal = false;
        g_lastSwT0 = g_lastUid = g_lastStartMs = 0; g_forceIntroUntil = 0;
    }

    // ---- native seams (engine / other owners) --------------------------
    bool GlassMove(uint64_t moveName) noexcept
    {
        // the glass-break moves of every weapon set (ext me_cand_hook)
        static const char* const kNm[] = {
            "1h-blade-glass-attack-1", "1h-blade-glass-crouch-attack-1", "1h-blade-glass-low-attack-1",
            "1h-blunt-glass-attack-1", "1h-blunt-glass-crouch-attack-1", "1h-blunt-glass-low-attack-1",
            "2h-glass-attack-1", "2h-glass-crouch-attack-1", "2h-glass-low-attack-1",
            "fist-glass-attack-1", "fist-glass-crouched-low-attack-1", "fist-glass-crouched-high-attack-1",
            "rifle-glass-attack-1", "rifle-glass-crouch-attack-1", "rifle-glass-crouch-low-attack-1",
            "switchblade-glass-attack-1", "switchblade-glass-crouch-attack-1", "switchblade-glass-low-attack-1"
        };
        for (const char* n : kNm)
            if (SID(n) == moveName) return true;
        return false;
    }
    bool DisarmMove(uint64_t moveName) noexcept
    {
        // mdis_veto.h (92 engine player disarm moves) is not vendored, but every SP
        // disarm finisher is a ctxdown row: build the veto set from the real row
        // table (the engine's candidate may carry the row name with or without
        // the "mf-" prefix).
        static uint64_t sids[256];
        static int n = -1;
        if (n < 0) {
            n = 0;
            for (int i = 0; i < gameplay::ctxdown::Count() && n < 255; ++i) {
                const char* nm = gameplay::ctxdown::At(i).name;
                if (!nm || !std::strstr(nm, "disarm")) continue;
                sids[n++] = SID(nm);
                if (nm[0] == 'm' && nm[1] == 'f' && nm[2] == '-' && n < 255) sids[n++] = SID(nm + 3);
            }
        }
        for (int i = 0; i < n; ++i)
            if (sids[i] == moveName) return true;
        return false;
    }
    bool EngineStunHit(uint64_t moveName) noexcept
    {
        // ps32 / ps33: the ENGINE's own -hit moves of the stun-combo strikes (the
        // second carries SP's stun state / grab link) and the 1h blunt breaker
        // chain. The duel's synced pair plays both halves, so the engine never
        // needs them. 1 = refuse (not behind the ps32 opt-out: the rows exist
        // either way).
        static uint64_t h[7];
        if (!h[0]) {
            h[0] = SID("fists-stun-combo-hit-1");
            h[1] = SID("fists-stun-combo-2-hit");
            h[2] = SID("1hblunt-stun-breaker-combo-hit-1");
            h[3] = SID("1hblunt-stun-breaker-combo-left-hit-1");
            h[4] = SID("1hblunt-stun-breaker-combo-2-stun");
            h[5] = SID("1hblunt-stun-breaker-combo-2-stun-hit");
            h[6] = SID("1hblunt-stun-breaker-combo-2-breaker-hit");
        }
        if (!gameplay::melee_duel::State().on) return false;
        for (int i = 0; i < 7; ++i)
            if (moveName == h[i]) return true;
        return false;
    }

    bool OpenerCand(uint64_t moveName) noexcept
    {
        // ps31: is this candidate a set's step-1 opener?
        if (!gameplay::melee_duel::State().on || !moveName) return false;
        for (int i = 0; i < kOpenN; ++i)
            if (SID(kOpen[i].open) == moveName) return true;
        return false;
    }

    bool OpenerVeto(uint64_t moveName) noexcept
    {
        // ps31: inside the engine's move search, AFTER the engine's own check passed
        // this opener: 1 = answer "no" (SP's rule wants another row).
        int oi = -1;
        for (int i = 0; i < kOpenN; ++i)
            if (SID(kOpen[i].open) == moveName) { oi = i; break; }
        if (oi < 0 || !gameplay::melee_duel::State().on || OpenerOk()) return false;
        const auto& st = gameplay::melee_duel::State();
        if (st.slot < 0) return false;
        const uint64_t now = Ms();
        // the decision inputs are from this frame (ext: g_frame - dec_frame > 2 = stale)
        if (g_p31Slot < 0 || engine::frame::Count() - g_p31Frame > 2) return false;
        // a combo step / a start of our own (ext g_mdu_next_ms / g_p31.direct_ms)
        if (now - g_lastStartMs < 300) return false;
        // the combo window / a swing under way
        if (st.swEnd > now) return false;
        if ((st.swOn && !st.swDone) || g_p31Lethal) return false;
        // a parry pair or a finisher windup owns the presses (ext g_p31r.on / g_mdfwu.on)
        const auto& ps = melee_duel_parry::S();
        if (ps.parSlot >= 0 && (!ps.parEnd || now < ps.parEnd)) return false;
        if (ps.fuUntil > now) return false;
        // the wanted row's intro is being forced
        if (g_forceIntroUntil > now) return false;
        // the cached decision distance (ext g_p31.dec_d)
        const float d = g_p31D;
        if (!(d >= 0.0f)) return false;

        const int e = (g_ender && now - g_enderMs < kEnderMs) ? g_ender : 0;
        const char* want = nullptr;
        const char* why = nullptr;

        if (d >= kFarMinM) {
            if (RowOkName(kOpen[oi].farRow)) { want = kOpen[oi].farRow; why = "SP: the -far opener at 3-5 m"; }
        } else if ((oi == 1 || oi == 2) && g_p33EnderMs && now - g_p33EnderMs < kEnderMs && !g_p33Done
                   && d < kLeftEnderM) {
            // ps33: after a landed 1h blunt light-4, SP's backhand to the head (in turn)
            const char* n = g_p33Hand ? "1hblunt-stun-breaker-combo-1" : "1hblunt-stun-breaker-combo-left-1";
            if (RowOkName(n)) {
                want = n;
                why = g_p33Hand ? "blow 5 after the 1h blunt ender: SP's right-hand breaker strike (ps33)"
                                : "blow 5 after the 1h blunt ender: SP's left backhand breaker strike (ps33)";
            }
        } else if (oi == 0 && e && !g_p32Done && RowOkName("fists-stun-combo-1") && d < kLeftEnderM) {
            // ps32: the press after a landed 4th-hit ender = blow 5, SP's stun-combo strike
            want = "fists-stun-combo-1";
            why = e == 2 ? "blow 5 after the 4-kick ender: SP's left backhand stun-combo strike (ps32)"
                         : "blow 5 after the 4-punch ender: SP's left backhand stun-combo strike (ps32)";
        } else if (kOpen[oi].leftRow && RowOkName(kOpen[oi].leftRow)) {
            if (e == 2) why = "kept: SP opens with light-1 after a 4-kick ender";
            else if (e == 1 && d < kLeftEnderM) { want = kOpen[oi].leftRow; why = "SP: left-1 after a 4-punch ender (6 of 6)"; }
            else if (d < kLeftM) { want = kOpen[oi].leftRow; why = "SP: the left jab from neutral inside 2.0 m"; }
            else why = "kept: SP opens with light-1 from 2.0-3.0 m";
        }

        if (!want) {
            if (why && why != g_was) {
                static int nk;
                if (nk++ < 200)
                    TO1_LOG("DUEL: opener rule: the engine's %s at %.2f m %s (ps31)",
                        kOpen[oi].open, static_cast<double>(d), why);
            }
            g_was = why;
            return false;
        }
        g_was = nullptr;
        g_vetoMs = now ? now : 1;
        g_wantSid = SID(want);
        g_wantName = want;
        g_vetoSlot = st.slot;
        g_vetoD = d;
        TO1_LOG("DUEL: opener rule: %s vetoed at %.2f m - SP wants %s (%s)", kOpen[oi].open,
            static_cast<double>(d), want, why);
        return true;
    }

    namespace {
        // the MDU row set / kind values (ctxdown-rows/mduel_moves.h: MDU_FIST = 0,
        // MDU_1HBLUNT = 1, MDUK_LIGHT = 0); kept local so the generated table stays
        // in its own TU.
        inline constexpr int kSetFist = 0, kSet1hBlunt = 1, kKindLight = 0;

        int RowNamed(const char* n) noexcept
        {
            if (!n) return -1;
            const int cnt = melee_duel_parry::MduRowCount();
            for (int i = 0; i < cnt; ++i) {
                const auto& m = melee_duel_parry::MduRowAt(i);
                if (m.move && std::strcmp(m.move, n) == 0) return i;
            }
            return -1;
        }
        // 1 = fists-stun-combo-1 (blow 5), 2 = -2 (blow 6), 3 = a 1h blunt blow 5,
        // 4 = the 1h blunt blow 6, 0 = another row (ext mdu_p32_row)
        int P32Row(int row) noexcept
        {
            static int r1 = -2, r2 = -2, r3 = 0, r4 = 0, r5 = 0;
            if (r1 == -2) {
                r1 = RowNamed("fists-stun-combo-1");
                r2 = RowNamed("fists-stun-combo-2");
                r3 = RowNamed("1hblunt-stun-breaker-combo-left-1");
                r4 = RowNamed("1hblunt-stun-breaker-combo-1");
                r5 = RowNamed("1hblunt-stun-breaker-combo-2-breaker");
            }
            if (row < 0) return 0;
            if (row == r1) return 1;
            if (row == r2) return 2;
            if (row == r3 || row == r4) return 3;
            if (row == r5) return 4;
            return 0;
        }
    } // namespace

    void NoteEnder(int kind, uint64_t nowMs) noexcept
    {
        g_ender = kind;
        g_enderMs = nowMs;
        g_p32Done = false;
        g_p33Done = false;
        g_p33Hand ^= 1;
    }

    void NoteLandedRow(int row, uint64_t nowMs) noexcept
    {
        // ext mdu_p31_ender: a duel blow landed
        if (row < 0 || row >= melee_duel_parry::MduRowCount()) return;
        const auto& m = melee_duel_parry::MduRowAt(row);
        const int p32 = P32Row(row);
        if (p32 >= 3) {
            // ps33: the 1h blunt blow 6 (or blow 5 without blow 6) ended the chain
            g_p33Done = true;
            TO1_LOG("DUEL: 1h blunt extra strike %s landed - the chain is over: gap, then the opener; no knee state, no prompt, no guaranteed finisher (ps33)",
                m.move ? m.move : "?");
            return;
        }
        if (m.set == kSet1hBlunt && m.kind == kKindLight) { g_p33EnderMs = nowMs; g_p33Done = false; }
        if (p32) {
            g_p32Done = true;
            if (g_ender) g_enderMs = nowMs;
            TO1_LOG("DUEL: blow 6 %s landed - the chain is over: gap, then SP's opener rule (ender memory: %s); no stun state, no prompt, no guaranteed finisher (ps32)",
                m.move ? m.move : "?",
                g_ender == 2 ? "4-kick -> light-1" : g_ender == 1 ? "4-punch -> the left jab" : "none");
            return;
        }
        if (m.set == kSetFist && m.kind == kKindLight) g_p32Done = false;   // a 4th-hit ender arms blows 5 / 6 once
        if (m.set != kSetFist || m.kind != kKindLight) return;
        g_ender = (m.move && std::strstr(m.move, "kick")) ? 2 : 1;
        g_enderMs = nowMs;
        TO1_LOG("DUEL: combo ender %s landed - SP's next opener: %s (ps31)",
            m.move ? m.move : "?", g_ender == 2 ? "light-1 (after the kick)" : "the left jab inside 3.0 m (after the 4-punch)");
    }
    void ForceOpenerIntro(uint64_t untilMs) noexcept { g_forceIntroUntil = untilMs; }
    uint64_t OpenerWant() noexcept { return g_wantSid; }
    const char* OpenerWhy() noexcept { return g_wantName; }
    void ClearOpenerWant() noexcept { g_wantSid = 0; g_wantName = nullptr; }
    bool GlassOk() noexcept { return FlagCached(g_glassOk, "t2r-melee-env-ok.txt"); }
    bool DisarmOk() noexcept { return FlagCached(g_disOk, "t2r-engine-disarm-ok.txt"); }
    bool OpenerOk() noexcept { return FlagCached(g_opOk, "t2r-duel-opener-ps30.txt"); }

} // namespace gameplay::meleeenv
