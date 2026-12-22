// ported from tools/ext/melee_duel.c (the fair-window / dodge-window core + the duel wire)

#include "engine/core/math.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/duel/melee-beat.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "gameplay/melee/drop/melee-autodraw.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "gameplay/melee/ctxdown-rows/mduel_moves.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gameplay::melee_duel {

    namespace {

        bool     g_on = false;
        int      g_slot = -1;
        uint64_t g_at[kMaxPeers] = {};   // ext g_mdu.vsw_at[s]
        uint64_t g_end[kMaxPeers] = {};  // ext g_mdu.vsw_end[s]

        // ext g_mdu_plain_* (victim side): the partner's last MDUO_PLAIN
        uint64_t g_plainAt[kMaxPeers] = {};
        int      g_plainStep[kMaxPeers] = {};
        int      g_plainRow[kMaxPeers] = {};
        // ext g_mdu_late_rx[s]
        uint64_t g_lateRx[kMaxPeers] = {};
        // ext g_mdu.cool_until[s]
        uint64_t g_coolUntil[kMaxPeers] = {};

        int Round(float v)
        {
            return static_cast<int>(std::lround(v));
        }

        uint64_t Ms()
        {
            const double m = engine::frame::Ms();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        uint64_t OnewayMs(int slot)
        {
            const int ping = NetPlayers::BySlot(slot).PingMs();
            const int ow = ping > 0 ? ping / 2 : 0;
            return static_cast<uint64_t>(ow < 0 ? 0 : ow > 250 ? 250 : ow);
        }

    } // namespace

    int VicExitMs(float endSeconds, float reactRate)
    {
        if (!(reactRate > 0.0f))
            reactRate = kReactRate;
        const int exitMs = Round(static_cast<float>(kVicDodgeExitMs) / reactRate);
        const int handoffMs = endSeconds > 0.0f ? Round(endSeconds * 1000.0f) : 0;
        return handoffMs > 0 && handoffMs < exitMs ? handoffMs : exitMs;
    }

    int AttLead(float onewayMs, bool oldLead)
    {
        if (!(onewayMs >= 0.0f))
            onewayMs = 0.0f;
        if (onewayMs > kOwlCapMs)
            onewayMs = kOwlCapMs;
        const int r = Round((oldLead ? kAttLeadOldMs : kAttLeadMs) - 2.0f * onewayMs);
        return r < kAttFloorMs ? kAttFloorMs : r;
    }

    int VicLead(float onewayMs, bool oldLead)
    {
        if (!(onewayMs >= 0.0f))
            onewayMs = 0.0f;
        return AttLead(onewayMs, oldLead) + Round(2.0f * onewayMs) + kJitterMs;
    }

    int FairGateMs(float onewayMs, int exitMs, int nextContactMs, int baseMs, int recoveryMs,
                   bool fair45Old, bool uncapped)
    {
        int effective = std::max(baseMs, recoveryMs);
        if (nextContactMs <= 0)
            return effective;
        const int lead = fair45Old
            ? Round(2.0f * onewayMs) + kVicDodgeLeadMs
            : VicLead(onewayMs) + kFairSlackMs;
        int fair = exitMs + lead - nextContactMs;
        if (fair <= baseMs || fair <= recoveryMs)
            return effective;                 // the floor never shortens an earned gate
        if (fair > kFairCapMs)
            fair = kFairCapMs;
        if (!uncapped && fair > baseMs + kFairMaxAddMs)
            fair = baseMs + kFairMaxAddMs;
        return std::max(effective, fair);
    }

    int NextBaseMs(int chainStep, bool breath, bool next2Old)
    {
        if (chainStep < kVicFreeStep)
            return kNextMs;
        return (!breath || next2Old) ? kNext2Ms : kNext2BreathMs;
    }

    void SetEnabled(bool enabled) noexcept { g_on = enabled; }
    void SetSlot(int slot) noexcept { g_slot = slot; }

    void NoteSwing(int slot, uint64_t atMs, uint64_t endMs)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return;
        g_at[slot] = atMs;
        g_end[slot] = endMs;
    }

    void EndSwing(int slot)
    {
        if (slot < 0 || slot >= kMaxPeers)
            return;
        g_at[slot] = g_end[slot] = 0;
    }

    void EndDuel()
    {
        g_on = false;
        g_slot = -1;
        std::memset(g_at, 0, sizeof g_at);
        std::memset(g_end, 0, sizeof g_end);
    }

    int WindowEnd(int slot, uint64_t nowMs, uint64_t dodgeSwingMs, uint64_t* end)
    {
        if (!g_on || slot < 0 || slot >= kMaxPeers || slot != g_slot || !g_end[slot])
            return 0;
        if (!dodgeSwingMs)
            return 0;
        const uint64_t delta = g_at[slot] > dodgeSwingMs
            ? g_at[slot] - dodgeSwingMs : dodgeSwingMs - g_at[slot];
        if (delta > kSwingMatchMs)
            return 0;                         // a different swing (or a stale dodge announce)
        if (nowMs > g_end[slot])
            return 2;                         // the duel window closed at its contact
        if (end)
            *end = g_end[slot];
        return 1;
    }

    bool Active() noexcept { return g_on; }

    void Reset()
    {
        g_on = false;
        g_slot = -1;
        std::memset(g_at, 0, sizeof g_at);
        std::memset(g_end, 0, sizeof g_end);
        std::memset(g_plainAt, 0, sizeof g_plainAt);
        std::memset(g_plainStep, 0, sizeof g_plainStep);
        std::memset(g_plainRow, 0, sizeof g_plainRow);
        std::memset(g_lateRx, 0, sizeof g_lateRx);
        std::memset(g_coolUntil, 0, sizeof g_coolUntil);
    }


    namespace {
        DuelState g_mdu;
        bool g_pressLatched = false;
        uint64_t Fnv(const char* s) noexcept { return Fnv64(s); }
    }

    DuelState& State() noexcept { return g_mdu; }
    bool PressLatched() noexcept { return g_pressLatched; }
    void SetPressLatched(bool v) noexcept { g_pressLatched = v; }

    int RowOf(uint64_t move) noexcept
    {
        for (size_t i = 0; i < MDU_MOVES_N; ++i)
            if (Fnv(MDU_MOVES[i].move) == move)
                return static_cast<int>(i);
        return -1;
    }
    bool IsMduMove(uint64_t move) noexcept { return RowOf(move) >= 0; }
    int RowCount() noexcept { return static_cast<int>(MDU_MOVES_N); }
    uint64_t RowSwingSid(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? SID(MDU_MOVES[row].swing) : 0;
    }
    const char* RowSwingName(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? MDU_MOVES[row].swing : nullptr;
    }
    const char* RowMoveName(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? MDU_MOVES[row].move : nullptr;
    }
    uint64_t RowPairSid(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? SID(MDU_MOVES[row].pair) : 0;
    }
    int RowTcMs(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? MDU_MOVES[row].tc_ms : 0;
    }
    int RowHw0(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? MDU_MOVES[row].hw0 : 0;
    }
    float RowDist(int row) noexcept
    {
        return row >= 0 && row < static_cast<int>(MDU_MOVES_N) ? MDU_MOVES[row].dist : 0.0f;
    }

    int PlainStr(int slot) noexcept
    {
        // ext mdu_plain_str: strength of the partner's plain duel blow on us (-1 = none).
        if (slot < 0 || slot >= kMaxPeers || !g_plainAt[slot]) return -1;
        if (Ms() - g_plainAt[slot] >= 500) return -1;
        if (engine::flag::Present("t2r-duel-no-plain-react.txt")) return -1;
        const int st = g_plainStep[slot];
        return st >= 4 ? 2 : st == 3 ? 1 : 0;
    }

    int PlainRow(int slot) noexcept
    {
        if (slot < 0 || slot >= kMaxPeers || !g_plainAt[slot]) return -1;
        return g_plainRow[slot];
    }

    int Recv(uint32_t slot, const uint8_t* buf, uint64_t len)
    {
        // ext mdu_recv (MSG_MEX family 5 ops 0..5; 6+ are parry / pin / pullout).
        if (slot >= kMaxPeers || !buf || len < 4) return 0;
        const int op = buf[1];
        const uint16_t uid = static_cast<uint16_t>(buf[2] | (buf[3] << 8));
        if (op > 5) return 0;   // not a duel op
        if (!engine::flag::Present("t2r-melee-duel.txt")) return 1;   // the feature is off (ext mdu_on): consumed, nothing done
        const uint64_t now = Ms();
        if (op == 0) {                   // MDUO_LATE
            g_lateRx[slot] = now;
            melee_dodge::NoteLateRelease(now);
            TO1_LOG("DUEL: u%04x slot %u ruled our dodge press TOO LATE - its blow lands", uid, slot);
            return 1;
        }
        if (op == 5) {                   // MDUO_PLAIN
            if (g_slot != static_cast<int>(slot)) return 1;
            if (engine::flag::Present("t2r-duel-no-plain-react.txt")) return 1;
            g_plainAt[slot] = now ? now : 1;
            g_plainStep[slot] = len >= 6 ? buf[5] : 1;
            g_plainRow[slot] = len >= 6 ? buf[4] : -1;
            TO1_LOG("DUEL: u%04x slot %u's blow (step %d) landed without a pair - the SP hit reaction takes it",
                uid, slot, g_plainStep[slot]);
            return 1;
        }
        if (op == 1 || op == 2) {         // MDUO_ENGAGE / MDUO_SWING
            if (g_slot >= 0 && g_slot != static_cast<int>(slot)) {
                TO1_LOG("DUEL: op %d from slot %u ignored - in a duel with slot %d", op, slot, g_slot);
                return 1;
            }
            if (g_slot < 0) {
                if (g_coolUntil[slot] && now < g_coolUntil[slot]) {
                    TO1_LOG("DUEL: ENGAGE from slot %u during the cooldown - ignored", slot);
                    return 1;
                }
                SetEnabled(true);
                SetSlot(static_cast<int>(slot));
                TO1_LOG("DUEL: u%04x engaged with slot %u (%s)", uid, slot, op == 1 ? "ENGAGE" : "SWING");
            }
            // melee_beat.c: the partner capability bit
            melee_beat::RecvEngage(slot, op == 1 ? (len >= 7 ? buf[6] : 0) : (len >= 12 ? buf[11] : 0), uid, now, op);
            // v5-mdraw: the swing is on its way - ready the melee weapon we carry
            melee_autodraw::Note(static_cast<int>(slot),
                op == 1 ? "duel ENGAGE: its swing is on us" : "duel SWING on us");
            if (op == 2 && len >= 8 && buf[4] < MDU_MOVES_N) {
                const MduRowT& m = MDU_MOVES[buf[4]];
                // ps56: a SWING that names a dodge-attack row is a counter swing
                gameplay::melee_dodge::NoteMd56Swing(static_cast<int>(slot), m.move, now);
                const int tce = buf[6] | (buf[7] << 8);
                // sptl: the partner's swing arrival (replica clock)
                melee_duel_sptl::NoteRemoteSwing(slot, buf[4], tce);
                const int tc = tce > m.tc_ms && tce <= m.tc_ms + 800 ? tce : m.tc_ms;
                // the dodge window closes at its contact on our screen (+ the 30 ms tie grace)
                NoteSwing(static_cast<int>(slot), now, now + static_cast<uint64_t>(tc > 0 ? tc : 0) + 30u);
                // ps50: the dodger's priority - its swing started inside our MISS lock
                if (!engine::flag::Present("t2r-duel-turnlock-ps40.txt")) {
                    const uint64_t lock = melee_dodge::CadenceState().atkLockUntil;
                    if (lock > now) {
                        int tc50 = tc - static_cast<int>(OnewayMs(slot));
                        if (tc50 < 0) tc50 = 0;
                        if (tc50 > 900) tc50 = 900;
                        const uint64_t e50 = now + static_cast<uint64_t>(tc50) + 100;
                        if (e50 > g_mdu.md50PriUntil) {
                            g_mdu.md50PriUntil = e50;
                            TO1_LOG("DUEL: u%04x ps50 DODGER PRIORITY: slot %u countered inside our MISS lock - we stay locked to its contact +100 ms", uid, slot);
                        }
                    }
                }
                TO1_LOG("DUEL: u%04x slot %u swings %s (step %d), contact on us in ~%d ms, dodge window to +%d ms",
                    uid, slot, m.move, buf[5], tc - static_cast<int>(OnewayMs(slot)), tc + 30);
            }
            return 1;
        }
        if ((op == 3 || op == 4) && g_slot == static_cast<int>(slot)) {   // MDUO_END / MDUO_BREAK
            TO1_LOG("DUEL: %s with slot %u", op == 4 ? "BROKEN" : "END", slot);
            g_coolUntil[slot] = op == 4 ? now + kCoolMs : 0;
            EndDuel();
        }
        return 1;
    }

    void NoteLocalSwing(uint32_t mySlot, int row, uint64_t now)
    {
        if (!engine::flag::Present("t2r-melee-duel.txt") || row < 0 || row >= static_cast<int>(MDU_MOVES_N)) return;
        const MduRowT& m = MDU_MOVES[row];
        int slot = g_slot;
        if (slot < 0) {
            // the target: nearest standing enemy puppet inside the duel reach and the soft-lock cone
            const Transform mt = LOCATOR::GET_TRANSFORM(SID("player"));
            if (!::engine::math::IsFinite(mt.Position.x)) return;
            const Vector3 f = mt.Rotation.rotate(Vector3{ 0.0f, 0.0f, 1.0f });
            const float fl = ::engine::math::Len2(f.x, f.z);
            float best = kReachM;
            for (int s = 0; s < kMaxPeers; ++s) {
                if (s == static_cast<int>(mySlot)) continue;
                const NetPlayer& p = NetPlayers::BySlot(s);
                if (!p.IsActiveRemote() || !p.npcSid || p.dead) continue;
                if (NetPlayers::SlotIsFriendly(s)) continue;
                const Transform pt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(p.npcSid));
                if (!::engine::math::IsFinite(pt.Position.x)) continue;
                const float dx = pt.Position.x - mt.Position.x, dz = pt.Position.z - mt.Position.z;
                const float d = ::engine::math::Len2(dx, dz);
                if (d > best || d < kMinDistM) continue;
                if (fl > 1e-3f && (f.x * dx + f.z * dz) / (fl * d) < kConeCos) continue;
                best = d; slot = s;
            }
            if (slot < 0) return;
            SetEnabled(true); SetSlot(slot);
            g_mdu.uid = static_cast<uint16_t>((now & 0x7fffu) | 1u);
            TO1_LOG("DUEL: engaged with slot %d (%s)", slot, m.move);
        }
        const uint16_t uid = g_mdu.uid;
        auto sendOp = [slot](int op, uint16_t u, const uint8_t* p, int n) {
            uint8_t b[16] = { 5, static_cast<uint8_t>(op), static_cast<uint8_t>(u), static_cast<uint8_t>(u >> 8) };
            if (n > 12) n = 12;
            if (p && n > 0) std::memcpy(b + 4, p, static_cast<size_t>(n));
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX), b,
                                       static_cast<uint8_t>(4 + n), static_cast<uint8_t>(slot));
        };
        if (!g_mdu.swOn) {
            uint8_t ep[3] = { static_cast<uint8_t>(row), static_cast<uint8_t>(m.set), 0 };
            sendOp(1, uid, ep, 3);
        }
        g_mdu.swOn = true; g_mdu.swDone = false; g_mdu.swT0 = now;
        g_mdu.move = SID(m.move);
        g_mdu.swEnd = now + m.tc_ms;
        const int tce = m.tc_ms;
        uint8_t sp[8] = { static_cast<uint8_t>(row), static_cast<uint8_t>(m.step),
                          static_cast<uint8_t>(tce), static_cast<uint8_t>(tce >> 8), 0, 0, 0, 0 };
        sendOp(2, uid, sp, 8);
    }
    void NoteSwing2(int slot, uint64_t now, uint64_t move) noexcept {
        g_mdu.on=true; g_mdu.slot=slot; g_mdu.swOn=true; g_mdu.swT0=now; g_mdu.move=move;
        NoteSwing(slot, now, g_mdu.swEnd);
    }
    bool SwingLethal() noexcept { return g_mdu.swLethal; }
    bool SwingDone() noexcept { return g_mdu.swDone; }
    void MdgWhiffWhoosh(uint64_t ent, uint64_t weapon, int slot) {
        gameplay::melee_dodge::MdgWhiffWhoosh(ent, weapon, slot);
    }
    void PairDodgedAbort() { gameplay::melee_dodge::PairDodgedAbort(); }
    int PsAbDodged() noexcept { return gameplay::melee_dodge::kPsAbDodged; }
} // namespace gameplay::melee_duel
