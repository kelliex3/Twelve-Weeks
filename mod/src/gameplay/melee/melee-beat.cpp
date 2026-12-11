// melee_beat.c transcribed to native engine conventions.
// The melee BEAT QUEUE: a duel arbitrated by its OWNER, client to client.
// Log "beat:". Opt-out `t2r-melee-beat-off.txt`; `t2r-melee-beat-on.txt` enables
// (OFF by default). Native `gameplay::melee_duel`, `net::anim::{paired,psync}`,
// `gameplay::melee_dodge`, `melee_duel_parry`, `engine::anim`, `engine::padinject`.
// No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-beat.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/net-player.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "net/match/skill-sync.hpp"
#include "net/online/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/melee/ctxdown.hpp"
#include "gameplay/melee/dcounter.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "net/match/match-liveness.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {
#define CD_RAW_PAIR(att, vic, spd, cut) { att, vic, (spd), (cut) }
#include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#undef CD_RAW_PAIR
}

namespace gameplay::melee_beat {

    namespace {

        // ---- the beat record (ext g_bq) ---------------------------------------------
        struct Qent { int8_t slot = 0, kind = 0, row = 0, step = 0; int32_t stamp = 0; int16_t tce = 0, dir = 0; };
        struct Consent { int8_t slot = 0, kind = 0; int32_t stamp = 0; uint64_t at = 0; };
        struct Resend { uint8_t b[14] = {}; uint64_t at = 0; int used = 0; };
        struct Result2 { uint8_t b[37] = {}; int n = 0; uint64_t at = 0; int used = 0; };
        struct Align { int valid = 0, att = 0, vic = 0, logged = 0; float x = 0, z = 0, yaw = 0; uint64_t until = 0; };

        struct Record {
            int valid = 0, partner = -1, ownerSelf = 0, active = 0;
            uint16_t uid = 0;
            uint64_t t0 = 0, born = 0, lastAct = 0, idleLog = 0, fbUntil = 0;
            Qent q[kQN] = {};
            int nq = 0;
            Consent cons[kCN] = {};
            int ci = 0;
            Resend rs[2] = {};
            Result2 r2 = {};
            Align al = {};
            int16_t ridSeen[8] = {};
            int ridI = 0;
            int swPending = 0, cr = 0;
            uint64_t swT0 = 0, goAt = 0, expectBy = 0, parryAt = 0, shiftUntil = 0;
            int32_t swStamp = 0;
            int shiftSlot = -1;
            int parryKind = 0, parryBset = 0, parrySw = 0, parryRel = 0;
            int vfSlot = -1, nfSlot = -1;
            uint64_t vfUntil = 0, nfUntil = 0;
            int wuOn = 0;
            uint64_t wuClip = 0, wuLast = 0;
            float wuBase = 0, wuRel = 0, wuProg = 0, wuTce = 0;
            int wuN = 0;
            uint8_t rid = 0;
            int deadN = 0, nlog = 0;
        };
        Record g;

        // smooth:windup rate band (ext BQ_WU_*)
        inline constexpr float kWuSlowI = 0.8f, kWuFastI = 1.25f, kWuMinI = 0.6f;

        inline bool Off() { return !engine::flag::Present("t2r-melee-beat-on.txt"); } // bq_off: OFF by default

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        uint64_t Frame() { return engine::frame::Count(); }

        int ClampI(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

        int OnewayMs(int slot)
        {
            const int ping = NetPlayers::BySlot(slot).PingMs();
            return ClampI(ping > 0 ? ping / 2 : 0, 0, 250);
        }

        int32_t Dt(uint64_t now) { return static_cast<int32_t>(static_cast<int64_t>(now) - static_cast<int64_t>(g.t0)); }
        bool Fb(uint64_t now) { return now < g.fbUntil; }

        // ---- duel accessors ---------------------------------------------------------
        bool MduOn() { return melee_duel::Active(); }
        int  MduSlot() { return melee_duel::State().slot; }
        bool MduSwOn() { return melee_duel::State().swOn; }
        uint64_t MduSwT0() { return melee_duel::State().swT0; }
        bool MduPairOn() { return net::anim::paired::Active(); }
        int  MduPairRole() { return net::anim::paired::Get().role; }
        int  MduPairRow()
        {
            // ext g_ps.pair_row: the CD_PAIRS row of the running pair.
            const uint64_t move = net::anim::paired::Get().move;
            for (int i = 0; i < ctxdown::Count(); ++i)
                if (SID(ctxdown::At(i).name) == move) return i;
            return -1;
        }
        uint64_t MduPairMs()
        {
            // ext g_ps.pair_ms: the pair clock in ms since its start.
            const auto& ps = net::anim::paired::Get();
            if (!ps.t0Ms) return 0;
            const double now = net::anim::paired::Ms();
            return now > ps.t0Ms ? static_cast<uint64_t>(now - ps.t0Ms) : 0;
        }
        uint64_t MduSwMove() { return melee_duel::State().move; }
        uint64_t MduSwClip()
        {
            const uint64_t move = melee_duel::State().move;
            for (size_t i = 0; i < MDU_MOVES_N; ++i)
                if (SID(MDU_MOVES[i].move) == move) return SID(MDU_MOVES[i].swing);
            return 0;
        }
        float MduSwSp() { return 1.0f; }

        bool Ready0()
        {
            return g.valid && g.active && !Fb(NowMs()) && MduOn() &&
                   MduSlot() == g.partner && !Off();
        }

        void Send(uint32_t slot, const uint8_t* b, int n)
        {
            if (!b || n <= 0) return;
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX), b,
                                       static_cast<uint8_t>(n), static_cast<uint8_t>(slot));
        }

        void CapSend(int slot, int bits)
        {
            uint8_t b[5] = { static_cast<uint8_t>(kBqMexFamily), static_cast<uint8_t>(kBqoCap),
                             static_cast<uint8_t>(g.uid), static_cast<uint8_t>(g.uid >> 8),
                             static_cast<uint8_t>(bits) };
            Send(static_cast<uint32_t>(slot), b, 5);
        }

        void RecEnd0(const char* why)
        {
            if (!g.valid) return;
            TO1_LOG("beat: duel ended (%s) with slot %d, owner %s, record age %llu s",
                why, g.partner, g.ownerSelf ? "us" : "them",
                static_cast<unsigned long long>((NowMs() - g.born) / 1000));
            if (g.wuOn) { melee_dodge::MstagSpeed(g.wuClip, 1.0f); g.wuOn = 0; }
            const int nl = g.nlog;
            g = Record{};
            g.nlog = nl;
            g.vfSlot = g.nfSlot = g.shiftSlot = -1;
        }

        void NoteEngage0(int s, bool ownerSelf, uint16_t uid, uint64_t now)
        {
            if (Off() || s < 0 || s >= kMaxPeers) return;
            if (g.valid) {
                g.fbUntil = 0;   // the next ENGAGE clears a fallback
                if (g.partner != s) {
                    TO1_LOG("beat: engage with slot %d while the beat duel with slot %d stands - this fight runs the old path", s, g.partner);
                    return;
                }
                TO1_LOG("beat: duel kept (re-engage after %llu ms idle, owner %s)",
                    static_cast<unsigned long long>(now - g.lastAct), g.ownerSelf ? "us" : "them");
                g.lastAct = now;
                if (ownerSelf && g.ownerSelf) {
                    g.uid = uid; g.t0 = now; g.nq = 0;
                    g.swPending = 0; g.cr = 0;
                    CapSend(s, 2);
                }
                return;
            }
            g = Record{};
            g.vfSlot = g.nfSlot = g.shiftSlot = -1;
            g.valid = 1; g.partner = s; g.ownerSelf = ownerSelf ? 1 : 0; g.uid = uid;
            g.born = g.lastAct = g.idleLog = now;
            g.t0 = ownerSelf ? now : now - static_cast<uint64_t>(OnewayMs(s));
            TO1_LOG("beat: duel record u%04x with slot %d, owner %s, T0 %s (cap exchange pending)",
                uid, s, ownerSelf ? "us" : "them", ownerSelf ? "= our ENGAGE" : "= their ENGAGE arrival - one-way");
            if (ownerSelf) CapSend(s, 2);
        }

        void RecvEngage0(uint32_t slot, int flags, uint16_t uid, uint64_t now, int op)
        {
            if (!g.valid || g.partner != static_cast<int>(slot) || !(flags & 1) || Off()) return;
            const bool claim = (flags & 2) != 0;
            if (op == 1) g.fbUntil = 0;
            if (g.ownerSelf) {
                if (claim && g.rid == 0 && g.nq == 0 && net::session::MySlot() > static_cast<int>(slot)) {
                    g.ownerSelf = 0; g.uid = uid;
                    g.t0 = now - static_cast<uint64_t>(OnewayMs(static_cast<int>(slot)));
                    g.active = 1; g.swPending = 0; g.cr = 0;
                    CapSend(static_cast<int>(slot), 1);
                    TO1_LOG("beat: two owners (simultaneous engage) with slot %u - the lower slot owns: owner is THEM now, beat mode on", slot);
                } else if (!g.active) {
                    g.active = 1;
                    TO1_LOG("beat: slot %u runs the beat queue (its flags) - beat mode on, we own", slot);
                }
                return;
            }
            if (claim && op == 1) { g.uid = uid; g.t0 = now - static_cast<uint64_t>(OnewayMs(static_cast<int>(slot))); }
            if (claim && !g.active) {
                g.active = 1;
                CapSend(static_cast<int>(slot), 1);
                TO1_LOG("beat: owner slot %u runs the beat queue - beat mode on, CAP sent", slot);
            }
        }

        bool PeerHere(int s)
        {
            return NetPlayers::BySlot(s).Exists();
        }

        // ---- the owner's queue -------------------------------------------------------
        int BeatOf0(int32_t st)
        {
            const int m = st % kBeatMs;
            return (m > kBeatMs - kLockMs) ? st / kBeatMs + 1 : st / kBeatMs;
        }

        bool WasConsumed(int slot, int kind, int32_t stamp)
        {
            const uint64_t now = NowMs();
            for (int i = 0; i < kCN; ++i)
                if (g.cons[i].at && g.cons[i].slot == slot && g.cons[i].kind == kind &&
                    g.cons[i].stamp == stamp && now - g.cons[i].at < 8000)
                    return true;
            return false;
        }

        void Consume(int slot, int kind, int32_t stamp)
        {
            Consent& c = g.cons[g.ci % kCN];
            c.slot = static_cast<int8_t>(slot); c.kind = static_cast<int8_t>(kind);
            c.stamp = stamp; c.at = NowMs();
            ++g.ci;
        }

        void QDel(int i)
        {
            for (int k = i; k + 1 < g.nq; ++k) g.q[k] = g.q[k + 1];
            --g.nq;
        }

        void QAdd(int slot, int kind, int32_t stamp, int row, int step, int tce, int dir)
        {
            if (kind == kWithdraw) {
                for (int i = g.nq - 1; i >= 0; --i)
                    if (g.q[i].slot == slot && g.q[i].kind == kAttack &&
                        g.q[i].stamp - stamp <= 40 && stamp - g.q[i].stamp <= 40) {
                        Consume(slot, kAttack, g.q[i].stamp);
                        QDel(i);
                        TO1_LOG("beat: attack of slot %d stamped %d withdrawn (its swing ended)", slot, stamp);
                    }
                Consume(slot, kAttack, stamp);
                return;
            }
            if (WasConsumed(slot, kind, stamp)) return;
            const int beat = BeatOf0(stamp);
            for (int i = 0; i < g.nq; ++i)
                if (g.q[i].slot == slot && g.q[i].kind == kind && BeatOf0(g.q[i].stamp) == beat) {
                    g.q[i].stamp = stamp; g.q[i].row = static_cast<int8_t>(row);
                    g.q[i].step = static_cast<int8_t>(step); g.q[i].tce = static_cast<int16_t>(tce);
                    g.q[i].dir = static_cast<int16_t>(dir);
                    return;
                }
            if (g.nq >= kQN) {
                std::memmove(g.q, g.q + 1, sizeof g.q[0] * (kQN - 1));
                g.nq = kQN - 1;
            }
            Qent& e = g.q[g.nq];
            e.slot = static_cast<int8_t>(slot); e.kind = static_cast<int8_t>(kind);
            e.stamp = stamp; e.row = static_cast<int8_t>(row); e.step = static_cast<int8_t>(step);
            e.tce = static_cast<int16_t>(tce); e.dir = static_cast<int16_t>(dir);
            ++g.nq;
        }

        void Intent(int kind, int32_t stamp, int row, int step, int tce, int dir, uint64_t now)
        {
            g.lastAct = now;
            if (g.ownerSelf) {
                QAdd(net::session::MySlot(), kind, stamp, row, step, tce, dir);
                return;
            }
            uint8_t b[14] = { static_cast<uint8_t>(kBqMexFamily), static_cast<uint8_t>(kBqoIntent),
                              static_cast<uint8_t>(g.uid), static_cast<uint8_t>(g.uid >> 8),
                              static_cast<uint8_t>(kind) };
            std::memcpy(b + 5, &stamp, 4);
            b[9] = static_cast<uint8_t>(row); b[10] = static_cast<uint8_t>(step);
            b[11] = static_cast<uint8_t>(tce); b[12] = static_cast<uint8_t>(tce >> 8);
            b[13] = static_cast<uint8_t>(dir);
            Send(static_cast<uint32_t>(g.partner), b, 14);
            if (kind == kAttack || kind == kDodge) {
                const int k = kind == kAttack ? 0 : 1;
                std::memcpy(g.rs[k].b, b, 14);
                g.rs[k].at = now + static_cast<uint64_t>(ClampI(2 * OnewayMs(g.partner), 120, 500));
                g.rs[k].used = 1;
            } else g.rs[0].used = 0;
        }

        // ---- smooth:windup -----------------------------------------------------------
        void WuSpeed(float rel, const char* why)
        {
            if (!g.wuOn) return;
            melee_dodge::MstagSpeed(g.wuClip, g.wuBase * rel);
            if (g.wuN++ < 12)
                TO1_LOG("smooth: windup speed x%.2f (clip %.0f of %.0f ms done, %s)",
                    static_cast<double>(g.wuBase * rel), static_cast<double>(g.wuProg),
                    static_cast<double>(g.wuTce), why);
            g.wuRel = rel;
        }

        void WuEnd(const char* why)
        {
            if (!g.wuOn) return;
            melee_dodge::MstagSpeed(g.wuClip, 1.0f);
            TO1_LOG("smooth: windup stretch ends (%s): clip at %.0f of %.0f ms, speed back to x1.00",
                why, static_cast<double>(g.wuProg), static_cast<double>(g.wuTce));
            g.wuOn = 0;
        }

        void WuBegin(int tce, uint64_t now)
        {
            WuEnd("new swing");
            if (engine::flag::Present("t2r-smooth-windup-off.txt") || tce < 120) return;
            uint64_t clip = 0;   // mstag_clip_of(g_mdu_sw_move) native seam
            if (!clip) return;
            g.wuOn = 1; g.wuClip = clip; g.wuLast = now;
            g.wuBase = MduSwClip() == clip ? MduSwSp() : 1.0f;
            g.wuRel = 1.0f; g.wuProg = 0.0f; g.wuTce = static_cast<float>(tce); g.wuN = 0;
        }

        void WuTick(uint64_t now)
        {
            if (!g.wuOn) return;
            if (!g.swPending || g.swT0 != MduSwT0() || !MduSwOn()) { WuEnd("swing over"); return; }
            g.wuProg += static_cast<float>(now - g.wuLast) * g.wuRel;
            g.wuLast = now;
            float want = 1.0f;
            const char* why = "clip's first half";
            if (g.cr == kNoneR) {
                if (g.wuProg >= 0.5f * g.wuTce) { want = kWuSlowI; why = "contact waits for the RESULT"; }
            } else if (g.cr == kHitR || g.cr == kDodgedR || g.cr == kPairR) {
                const uint64_t tgt = g.cr == kPairR ? g.parryAt : g.goAt;
                const float R = g.wuTce - g.wuProg;
                const int64_t W = static_cast<int64_t>(tgt) - static_cast<int64_t>(now);
                why = "RESULT: contact retimed to PLAY_AT";
                if (R > 5.0f && W > 5) {
                    want = R / static_cast<float>(W);
                    if (want > kWuFastI) want = kWuFastI;
                    if (want < kWuMinI) want = kWuMinI;
                } else why = "RESULT: contact frame reached / PLAY_AT due";
            }
            if (want - g.wuRel > 0.04f || g.wuRel - want > 0.04f) WuSpeed(want, why);
        }

        // ---- our presses ------------------------------------------------------------
        void PressAttack0(int row, int step, int tce, uint64_t now)
        {
            if (!Ready0() || tce < 0 || tce > 3000) return;
            const int ow = OnewayMs(g.partner);
            const int grace = ClampI(2 * ow + kMargin, kMinWait, 420);
            g.swPending = 1; g.swT0 = MduSwT0(); g.swStamp = Dt(now);
            g.cr = kNoneR; g.goAt = 0; g.parryAt = 0;
            g.expectBy = now + static_cast<uint64_t>(tce) +
                         static_cast<uint64_t>(ClampI(grace + ow + 150, 400, 900));
            WuBegin(tce, now);
            TO1_LOG("beat: press ATTACK row %d step %d stamped %d ms (beat %d), contact +%d ms, %s",
                row, step, g.swStamp, g.swStamp / kBeatMs, tce, g.ownerSelf ? "queued (we own)" : "sent to the owner");
            Intent(kAttack, g.swStamp, row, step, tce, 0, now);
        }

        void PressDodge0(uint32_t slot, uint64_t now)
        {
            if (!Ready0() || static_cast<int>(slot) != g.partner) return;
            const int32_t st = Dt(now);
            TO1_LOG("beat: press DODGE stamped %d ms (beat %d), %s", st, st / kBeatMs, g.ownerSelf ? "queued (we own)" : "sent to the owner");
            Intent(kDodge, st, 0, 0, 0, 0, now);
        }

        // ---- smooth:align -----------------------------------------------------------
        bool LocXz0(int slot, float* x, float* z)
        {
            // native locator seam: world position of the slot's entity.
            float out[8] = {};
            uint64_t ent = slot == net::session::MySlot() ? SID("player") : 0;
            if (!engine::object::EntityWorld(static_cast<StringId64>(ent), out)) return false;
            *x = out[0]; *z = out[2];
            return true;
        }

        bool AlignPick0(int a, int o, float* x, float* z, float* yaw)
        {
            if (engine::flag::Present("t2r-smooth-align-off.txt")) return false;
            float ax = 0, az = 0, vx = 0, vz = 0;
            if (!LocXz0(a, &ax, &az) || !LocXz0(o, &vx, &vz)) return false;
            const float dx = ax - vx, dz = az - vz;
            if (dx * dx + dz * dz < 0.09f || dx * dx + dz * dz > 25.0f) return false;
            float y = ::atan2f(dx, dz);
            if (y < 0.0f) y += 6.2831853f;
            *x = vx; *z = vz; *yaw = y;
            return true;
        }

        void AlignArm(int a, int o, float x, float z, float yaw, uint64_t until)
        {
            g.al.valid = 1; g.al.att = a; g.al.vic = o;
            g.al.x = x; g.al.z = z; g.al.yaw = yaw; g.al.until = until; g.al.logged = 0;
            TO1_LOG("smooth: align point agreed for slot %d -> slot %d: x %.2f z %.2f, bearing %.0f deg",
                a, o, static_cast<double>(x), static_cast<double>(z), static_cast<double>(yaw * 57.29578f));
        }

        bool AlignFit(int vicSlot, const float* vl, const float* me, float* vlOut, float* meOut)
        {
            if (!g.valid || !g.al.valid || !vl || !me) return false;
            if (NowMs() > g.al.until) { g.al.valid = 0; return false; }
            if (g.al.att != net::session::MySlot() || g.al.vic != vicSlot ||
                engine::flag::Present("t2r-smooth-align-off.txt")) return false;
            const float dx = me[0] - vl[0], dz = me[2] - vl[2];
            float d = ::sqrtf(dx * dx + dz * dz);
            d = d < 0.7f ? 0.7f : d > 1.6f ? 1.6f : d;
            std::memcpy(vlOut, vl, 8 * sizeof(float));
            std::memcpy(meOut, me, 8 * sizeof(float));
            vlOut[0] = g.al.x; vlOut[2] = g.al.z;
            meOut[0] = g.al.x + d * ::sinf(g.al.yaw);
            meOut[2] = g.al.z + d * ::cosf(g.al.yaw);
            if (!g.al.logged) {
                g.al.logged = 1;
                TO1_LOG("smooth: align - the pair is placed on the agreed point: victim spot moved %.2f m from our view of it, attacker bearing %+.0f deg from ours",
                    static_cast<double>(::sqrtf((vl[0]-vlOut[0])*(vl[0]-vlOut[0]) + (vl[2]-vlOut[2])*(vl[2]-vlOut[2]))),
                    static_cast<double>(::atan2f(dx, dz) * 57.29578f - (g.al.yaw - ::atan2f(dx, dz)) * 57.29578f));
            }
            return true;
        }

        bool AlignVic(int attSlot)
        {
            if (!g.valid || !g.al.valid || engine::flag::Present("t2r-smooth-align-off.txt")) return false;
            if (NowMs() > g.al.until) { g.al.valid = 0; return false; }
            if (g.al.vic != net::session::MySlot() || g.al.att != attSlot) return false;
            g.al.valid = 0;
            TO1_LOG("smooth: align - the pair on us keeps the agreed ap (no refit on our own view of the two bodies)");
            return true;
        }

    } // namespace

    namespace {

        // ---- resolution (the owner) -------------------------------------------------
        uint64_t PuppetHandle(uint32_t slot) { return NetPlayers::BySlot(static_cast<int>(slot)).npcSid; }

        void Apply0(int outcome, int a, int o, int rowA, int rowO, int perfect,
                    int inMs, int32_t stA, int32_t stO, uint64_t now);

        void SetPair(int kind, int bset, int sw, int rel, uint64_t at)
        {
            g.parryKind = kind; g.parryBset = bset; g.parrySw = sw; g.parryRel = rel;
            g.parryAt = at ? at : 1;
            g.cr = kPairR;
        }

        void Resolve0(uint64_t now)
        {
            const int64_t ndt = Dt(now);
            for (int i = g.nq - 1; i >= 0; --i)
                if (ndt - static_cast<int64_t>(g.q[i].stamp) > 4000) QDel(i);
            int e = -1;
            for (int i = 0; i < g.nq; ++i)
                if (g.q[i].kind == kAttack &&
                    (e < 0 || g.q[i].stamp < g.q[e].stamp ||
                     (g.q[i].stamp == g.q[e].stamp && g.q[i].slot < g.q[e].slot)))
                    e = i;
            if (e < 0) return;

            const int self = net::session::MySlot();
            const int ow = OnewayMs(g.partner);
            const int grace = ClampI(2 * ow + kMargin, kMinWait, 420);
            const int vshift = engine::flag::Present("t2r-beat-no-view-shift.txt") ? 0 : ClampI(ow, 0, 200);
            const int a = g.q[e].slot;
            const int o = a == self ? g.partner : self;
            const int32_t sa = g.q[e].stamp;
            const int64_t contact64 = static_cast<int64_t>(sa) + g.q[e].tce;
            if (ndt < contact64 + grace) return;   // every intent that can still affect this blow arrives in time
            const int32_t contact = static_cast<int32_t>(contact64);
            const int32_t cv = contact + vshift;   // the contact on the answering side's screen
            int ra = g.q[e].row, ro = -1, atkO = -1, dod = -1;
            int32_t so = kNone;
            for (int i = 0; i < g.nq; ++i) {
                if (g.q[i].slot != o) continue;
                if (g.q[i].kind == kAttack && g.q[i].stamp <= cv &&
                    (atkO < 0 || g.q[i].stamp < g.q[atkO].stamp)) atkO = i;
                if (g.q[i].kind == kDodge && g.q[i].stamp <= cv && cv - g.q[i].stamp <= kDodgeWin &&
                    (dod < 0 || g.q[i].stamp > g.q[dod].stamp)) dod = i;
            }
            if (atkO >= 0) { so = g.q[atkO].stamp; ro = g.q[atkO].row; }
            int outcome = kHit, perfect = 0;
            const char* why = "attack, no answer";
            if (dod >= 0) {
                outcome = kDodged;
                perfect = cv - g.q[dod].stamp <= kPerfect ? 1 : 0;
                why = "dodge press inside the dodge window before the contact";
            } else if (atkO >= 0) {
                const int32_t d = so - sa;
                if (d <= kClashMs) { outcome = kClash; why = "both attacks stamped within the clash window"; }
                else if (so <= cv - melee_duel::VicLead(0.0f, false) && so >= cv - kParryWin) {
                    outcome = kParry; why = "the other press inside the parry window before the contact";
                } else { outcome = kTrade; why = "the other press came inside the blow but outside the parry window: the earlier press wins"; }
            }

            int send = ClampI(ow + kMargin, kMinWait, 250);
            int mx = 0;
            for (int s = 0; s < kMaxPeers; ++s)
                if (s != self && PeerHere(s)) { const int w = OnewayMs(s) + kMargin; if (w > mx) mx = w; }
            if (mx > send) send = ClampI(mx, kMinWait, 250);
            const int32_t pa = static_cast<int32_t>(ndt) + send;
            TO1_LOG("beat: owner resolve beat %d: attack slot %d row %d stamp %d (contact %d); inputs: other attack %s (%d), dodge %s (%d) -> %s (%s)%s; PLAY_AT in %d ms (grace %d, one-way %d, view shift %d)",
                sa / kBeatMs, a, ra, sa, contact, atkO >= 0 ? "yes" : "no", atkO >= 0 ? so : 0,
                dod >= 0 ? "yes" : "no", dod >= 0 ? g.q[dod].stamp : 0, OutcomeName(outcome), why,
                perfect ? ", PERFECT dodge" : "", send, grace, ow, vshift);

            Consume(a, kAttack, sa);
            if (atkO >= 0 && outcome != kHit && outcome != kDodged) Consume(o, kAttack, so);
            if (dod >= 0) Consume(o, kDodge, g.q[dod].stamp);
            int del[3] = { e, atkO, dod };
            if (outcome == kHit || outcome == kDodged) del[1] = -1;
            for (int pass = 0; pass < 3; ++pass) {
                int mi = -1;
                for (int k = 0; k < 3; ++k) if (del[k] >= 0 && (mi < 0 || del[k] > del[mi])) mi = k;
                if (mi < 0) break;
                QDel(del[mi]); del[mi] = -1;
            }

            const int32_t nd = static_cast<int32_t>(ndt);
            float alx = 0.0f, alz = 0.0f, aly = 0.0f;
            const bool hasAl = (outcome == kHit || outcome == kTrade) && AlignPick0(a, o, &alx, &alz, &aly);
            uint8_t b[37] = { static_cast<uint8_t>(kBqMexFamily), static_cast<uint8_t>(kBqoResult),
                              static_cast<uint8_t>(g.uid), static_cast<uint8_t>(g.uid >> 8), static_cast<uint8_t>(++g.rid),
                              static_cast<uint8_t>(outcome), static_cast<uint8_t>(a), static_cast<uint8_t>(o),
                              static_cast<uint8_t>(ra), static_cast<uint8_t>(ro < 0 ? 255 : ro), static_cast<uint8_t>(perfect) };
            std::memcpy(b + 11, &pa, 4);
            std::memcpy(b + 15, &sa, 4);
            std::memcpy(b + 19, &so, 4);
            std::memcpy(b + 23, &nd, 4);
            int blen = 27;
            if (hasAl) {
                const uint16_t yq = static_cast<uint16_t>(static_cast<int>(aly * (65536.0f / 6.2831853f) + 0.5f));
                std::memcpy(b + 27, &alx, 4);
                std::memcpy(b + 31, &alz, 4);
                std::memcpy(b + 35, &yq, 2);
                blen = 37;
                AlignArm(a, o, alx, alz, aly, now + static_cast<uint64_t>(send) + 600);
            }
            Send(0xff, b, blen);
            std::memcpy(g.r2.b, b, blen);
            g.r2.n = blen; g.r2.at = now + 60; g.r2.used = 1;   // second copy (lossy; receivers dedupe by rid)
            Apply0(outcome, a, o, ra, ro, perfect, send, sa, so, now);
        }

        void Apply0(int outcome, int a, int o, int rowA, int rowO, int perfect,
                    int inMs, int32_t stA, int32_t stO, uint64_t now)
        {
            const int me = net::session::MySlot();
            if (inMs < 0) inMs = 0;
            if (inMs > 600) inMs = 600;
            const uint64_t pa = now + static_cast<uint64_t>(inMs);
            g.lastAct = now;
            const int mine = me == a ? stA : me == o ? stO : kNone;
            const bool own = g.swPending && g.swT0 == MduSwT0() && mine != kNone &&
                             (mine - g.swStamp <= 40 && g.swStamp - mine <= 40);
            const int other = me == a ? o : a;
            const uint64_t go = inMs > OnewayMs(other) ? pa - static_cast<uint64_t>(OnewayMs(other)) : now;
            TO1_LOG("beat: RESULT %s on slot %d -> slot %d (rows %d / %d)%s received, PLAY_AT in %d ms; we are %s%s",
                OutcomeName(outcome), a, o, rowA, rowO, perfect ? " PERFECT" : "", inMs,
                me == a ? "the attacker" : me == o ? "the other duelist" : "a bystander",
                own ? " with a pending swing" : "");
            if (own) g.rs[0].used = 0;

            if (outcome == kHit || outcome == kTrade) {
                if (me == o) { g.vfSlot = a; g.vfUntil = pa + 800; }
                if (me == a && own) {
                    g.cr = kHitR; g.goAt = go; g.nfSlot = o; g.nfUntil = pa + 900; g.shiftSlot = o;
                } else if (me == o && own) {
                    g.cr = kBeatenR;
                    TO1_LOG("beat: our swing lost the trade - it is cut at its contact, the pair on us comes at PLAY_AT");
                }
            } else if (outcome == kDodged) {
                if (me == a && own) { g.cr = kDodgedR; g.goAt = pa; }
                if (me == o && a >= 0 && a < kMaxPeers) {
                    const uint64_t aw = 0;   // the attacker's carried weapon (peer seam)
                    if (!DcIsMelee(aw)) {
                        TO1_LOG("beat: DODGED - no counter (slot %d's blow was unarmed: punches are dodged, never countered)", a);
                    } else if (!perfect && !SkCounterLate()) {
                        TO1_LOG("beat: DODGED - no counter (not a perfect dodge)");
                    } else {
                        TO1_LOG("beat: DODGED %s - counter armed on slot %d", perfect ? "PERFECT" : "late (Counter Fighter II)", a);
                        DcArm(static_cast<uint32_t>(a));
                    }
                    MdgWhiffWhoosh(PuppetHandle(static_cast<uint32_t>(a)), aw, a);
                }
            } else if (outcome == kParry) {
                if (me == a && own && rowA >= 0 && rowA < DuelRowCount() && rowO >= 0 && rowO < DuelRowCount()) {
                    SetPair(kParry, MDU_MOVES[rowO].set, rowA, stO - stA, go);
                    g.shiftSlot = o;
                } else if (me == o && own) {
                    g.cr = kBeatenR;
                }
            } else if (outcome == kClash) {
                if (own && rowA >= 0 && rowO >= 0 && rowA < DuelRowCount() && rowO < DuelRowCount()) {
                    const int mr = me == a ? rowA : rowO;
                    const int tr = me == a ? rowO : rowA;
                    const int ws = melee_duel_parry::ClashWeStart(static_cast<uint32_t>(other), mr, tr);
                    if (ws == 1) {
                        SetPair(kClash, MDU_MOVES[tr].set, mr, me == a ? stO - stA : stA - stO, go);
                        g.shiftSlot = other;
                    } else if (ws == 0) {
                        g.cr = kBeatenR;
                    } else {
                        g.cr = kHitR; g.goAt = go; g.nfSlot = other; g.nfUntil = pa + 900; g.shiftSlot = other;
                        TO1_LOG("beat: CLASH with no SP pair for these weapons - both blows go on");
                    }
                }
            }
        }

        // ---- every frame ------------------------------------------------------------
        void Tick0(uint64_t now)
        {
            if (!g.valid) return;
            if (MatchSubstate() != 6) { RecEnd0("left the match / match over"); return; }
            if (!PeerHere(g.partner)) { RecEnd0("partner left"); return; }
            if (PuppetDeadHere(g.partner)) { RecEnd0("partner death"); return; }
            if (LocalHp() <= 0.0f && !MduPairOn()) {
                if (++g.deadN >= 3) { RecEnd0("our death"); return; }
            } else g.deadN = 0;
            if (!MduOn() || MduSlot() < 0) {
                if (now - g.idleLog >= 10000) {
                    g.idleLog = now;
                    TO1_LOG("beat: duel kept (idle %llu s, owner %s, partner slot %d)",
                        static_cast<unsigned long long>((now - g.lastAct) / 1000), g.ownerSelf ? "us" : "them", g.partner);
                }
            } else g.idleLog = now;
            if (g.vfSlot >= 0 && now >= g.vfUntil) g.vfSlot = -1;
            if (g.nfSlot >= 0 && now >= g.nfUntil) g.nfSlot = -1;
            for (int k = 0; k < 2; ++k)
                if (g.rs[k].used && now >= g.rs[k].at) {
                    g.rs[k].used = 0;
                    Send(static_cast<uint32_t>(g.partner), g.rs[k].b, 14);
                    TO1_LOG("beat: no RESULT yet - the %s INTENT is sent once more", k ? "DODGE" : "ATTACK");
                }
            if (g.r2.used && now >= g.r2.at) { g.r2.used = 0; Send(0xff, g.r2.b, g.r2.n); }
            if (g.swPending && (!MduSwOn() || g.swT0 != MduSwT0()) && now > g.swT0 + 60 && g.cr == kNoneR) {
                TO1_LOG("beat: our swing ended before its RESULT - intent WITHDRAWN");
                Intent(kWithdraw, g.swStamp, 0, 0, 0, 0, now);
                g.swPending = 0; g.rs[0].used = 0;
            }
            if (g.parryAt && now >= g.parryAt && MduOn() && MduSlot() == g.partner && MduSwOn()) {
                MdpPending(g.parryKind, g.parryBset, g.parrySw, g.parryRel, now);
                g.parryAt = 0; g.shiftUntil = now + 600; g.swPending = 0; g.cr = kNoneR;
                TO1_LOG("beat: PLAY_AT - %s pair start (our swing row %d, partner set %d) handed to melee_duel_parry.c",
                    g.parryKind == kParry ? "PARRY" : "CLASH", g.parrySw, g.parryBset);
            } else if (g.parryAt && (!MduOn() || MduSlot() != g.partner || !MduSwOn())) {
                g.parryAt = 0; g.cr = kNoneR; g.swPending = 0; g.shiftSlot = -1;
                TO1_LOG("beat: parry / clash start dropped - our swing is gone");
            }
            WuTick(now);
            if (g.ownerSelf && g.active) Resolve0(now);
        }

        bool Hold0(uint64_t now)
        {
            if (!g.swPending || g.swT0 != MduSwT0() || !g.valid) return false;
            if (g.cr == kNoneR) {
                if (now > g.expectBy) {
                    TO1_LOG("beat: no RESULT within %lld ms of the contact (owner %s, slot %d) - this swing runs the old rules, beat mode off for %d ms",
                        static_cast<long long>(g.expectBy - g.swT0), g.ownerSelf ? "us" : "them", g.partner, kFbMs);
                    g.fbUntil = now + static_cast<uint64_t>(kFbMs);
                    g.swPending = 0; g.nq = 0; g.rs[0].used = 0;
                    return false;
                }
                return true;
            }
            if (g.cr == kPairR) return true;   // the pair start is handed to melee_duel_parry at PLAY_AT
            if (g.cr == kBeatenR) return false;
            return now < g.goAt;
        }

        int TakeRuling0()
        {
            if (!g.swPending || g.swT0 != MduSwT0()) return kNoneR;
            const int cr = g.cr;
            WuEnd("the contact plays");
            g.swPending = 0; g.cr = kNoneR; g.rs[0].used = 0; g.vfSlot = -1;
            if (cr != kHitR) { g.shiftUntil = 0; g.shiftSlot = -1; g.nfSlot = -1; }
            if (cr == kHitR) {
                g.shiftUntil = NowMs() + 600;
                TO1_LOG("beat: play HIT now (PLAY_AT): the -hit pair starts with the shared clock, damage by the normal hit path");
            } else if (cr == kDodgedR) TO1_LOG("beat: play DODGED now (PLAY_AT): our swing is a miss");
            else if (cr == kBeatenR) TO1_LOG("beat: our swing is consumed (parry / clash / lost trade): no blow");
            return cr == kHitR ? 1 : cr == kDodgedR ? 2 : cr == kBeatenR ? 3 : 0;
        }

        int ShiftNow0(int vicSlot)
        {
            if (!g.valid || !g.shiftUntil) return 0;
            if (NowMs() > g.shiftUntil) { g.shiftUntil = 0; g.shiftSlot = -1; return 0; }
            if (vicSlot != g.shiftSlot) return 0;
            g.shiftUntil = 0; g.shiftSlot = -1;
            return 1;
        }

        bool HitForced0(uint32_t slot) { return g.valid && g.vfSlot == static_cast<int>(slot) && NowMs() < g.vfUntil; }
        bool NotImmune0(uint32_t slot) { return g.valid && g.nfSlot == static_cast<int>(slot) && NowMs() < g.nfUntil; }

        // ---- MSG_MEX receive --------------------------------------------------------
        void Recv0(uint32_t slot, const uint8_t* buf, uint64_t len)
        {
            if (slot >= kMaxPeers || !buf || len < 4 || Off()) return;
            const int op = buf[1];
            const uint64_t now = NowMs();
            const uint16_t uid = static_cast<uint16_t>(buf[2] | (buf[3] << 8));
            if (op == kBqoResult && len >= 23) {
                int32_t pa = 0, sa = 0, so = kNone, od = kNone;
                std::memcpy(&pa, buf + 11, 4);
                std::memcpy(&sa, buf + 15, 4);
                std::memcpy(&so, buf + 19, 4);
                if (len >= 27) std::memcpy(&od, buf + 23, 4);
                const int outcome = buf[5], a = buf[6], o = buf[7];
                const int me = net::session::MySlot();
                if (outcome < kHit || outcome > kTrade || a >= kMaxPeers || o >= kMaxPeers || a == o) return;
                if (!(g.valid && g.partner == static_cast<int>(slot) && !g.ownerSelf && g.active) || (a != me && o != me)) {
                    TO1_LOG("beat: RESULT %s slot %d -> slot %d from slot %u (bystander / not our duel: the pair / miss clips come as before)",
                        OutcomeName(outcome), a, o, slot);
                    return;
                }
                if (uid != g.uid) { TO1_LOG("beat: RESULT with duel uid u%04x ignored (ours u%04x)", uid, g.uid); return; }
                for (int i = 0; i < 8; ++i) if (g.ridSeen[i] == static_cast<int16_t>(buf[4] + 1)) return;
                g.ridSeen[g.ridI++ & 7] = static_cast<int16_t>(buf[4] + 1);
                int inMs = 0;
                if (od != kNone) {
                    inMs = static_cast<int>(static_cast<int64_t>(pa) - static_cast<int64_t>(od) - OnewayMs(static_cast<int>(slot)));
                    const int64_t est = static_cast<int64_t>(now) - OnewayMs(static_cast<int>(slot)) - static_cast<int64_t>(od);
                    const int64_t d = est - static_cast<int64_t>(g.t0);
                    g.t0 = static_cast<uint64_t>(static_cast<int64_t>(g.t0) + ClampI(static_cast<int>(d / 4), -30, 30));
                } else inMs = static_cast<int>(static_cast<int64_t>(g.t0) + pa - static_cast<int64_t>(now));
                if (len >= 37 && (outcome == kHit || outcome == kTrade) && !engine::flag::Present("t2r-smooth-align-off.txt")) {
                    float ax = 0.0f, az = 0.0f; uint16_t yq = 0;
                    std::memcpy(&ax, buf + 27, 4);
                    std::memcpy(&az, buf + 31, 4);
                    std::memcpy(&yq, buf + 35, 2);
                    if (std::isfinite(ax) && std::isfinite(az) && ax > -1e5f && ax < 1e5f && az > -1e5f && az < 1e5f)
                        AlignArm(a, o, ax, az, static_cast<float>(yq) * (6.2831853f / 65536.0f),
                                 now + static_cast<uint64_t>(inMs > 0 ? inMs : 0) + 600);
                }
                Apply0(outcome, a, o, buf[8], buf[9] == 255 ? -1 : buf[9], buf[10], inMs, sa, so, now);
            } else if (op == kBqoIntent && len >= 14) {
                if (!(g.valid && g.ownerSelf && g.partner == static_cast<int>(slot))) return;
                if (uid != g.uid) return;
                int32_t st = 0;
                std::memcpy(&st, buf + 5, 4);
                const int tce = buf[11] | (buf[12] << 8);
                const int kind = buf[4];
                const int64_t age = static_cast<int64_t>(Dt(now)) - st;
                if (kind < kAttack || kind > kWithdraw || age <= -1000 || age >= 2000 || tce < 0 || tce > 3000 ||
                    (kind == kAttack && buf[9] >= DuelRowCount())) {
                    TO1_LOG("beat: intent kind %d from slot %u rejected (stamp %d is %lld ms old, tce %d, row %d)",
                        kind, slot, st, static_cast<long long>(age), tce, buf[9]);
                    return;
                }
                if (!g.active) { g.active = 1; TO1_LOG("beat: first INTENT from slot %u - beat mode on", slot); }
                TO1_LOG("beat: intent %s from slot %u stamp %d (arrived %lld ms later), row %d tce %d",
                    kind == kAttack ? "ATTACK" : kind == kDodge ? "DODGE" : "WITHDRAW", slot, st,
                    static_cast<long long>(age), buf[9], tce);
                QAdd(static_cast<int>(slot), kind, st, buf[9], buf[10], tce, buf[13]);
                g.lastAct = now;
            } else if (op == kBqoCap && len >= 5) {
                if (!g.valid || g.partner != static_cast<int>(slot)) return;
                if (g.ownerSelf && (buf[4] & 1) && !g.active) {
                    g.active = 1;
                    TO1_LOG("beat: CAP from slot %u - both duelists run the beat queue, beat mode on (we own)", slot);
                } else if (!g.ownerSelf && (buf[4] & 2)) {
                    g.uid = uid;
                    if (!g.active) {
                        g.t0 = now - static_cast<uint64_t>(OnewayMs(static_cast<int>(slot)));
                        g.active = 1;
                        CapSend(static_cast<int>(slot), 1);
                        TO1_LOG("beat: owner slot %u announced itself (CAP) - beat mode on, CAP sent", slot);
                    }
                }
            }
        }

    } // namespace

    // ---- public API (thin wrappers over the transcribed internals) -----------------
    const char* OutcomeName(int o) noexcept
    {
        static const char* const kNames[] = { "idle", "HIT", "DODGED", "PARRY", "CLASH", "TRADE" };
        return o >= 0 && o < 6 ? kNames[o] : "?";
    }

    int Clampi(int v, int lo, int hi) noexcept { return ClampI(v, lo, hi); }
    int BeatOf(int32_t st) noexcept { return BeatOf0(st); }
    void NoteEngage(int s, bool ownerSelf, uint16_t uid, uint64_t now) { NoteEngage0(s, ownerSelf, uid, now); }
    void RecvEngage(uint32_t slot, int flags, uint16_t uid, uint64_t now, int op) { RecvEngage0(slot, flags, uid, now, op); }
    void PressAttack(int row, int step, int tce, uint64_t now) { PressAttack0(row, step, tce, now); }
    void PressDodge(uint32_t slot, uint64_t now) { PressDodge0(slot, now); }
    void Tick(uint64_t now) { Tick0(now); }
    bool Hold(uint64_t now) noexcept { return Hold0(now); }
    int TakeRuling() { return TakeRuling0(); }
    int ShiftNow(int vicSlot) { return ShiftNow0(vicSlot); }
    bool HitForced(uint32_t slot) { return HitForced0(slot); }
    bool NotImmune(uint32_t slot) { return NotImmune0(slot); }
    void Recv(uint32_t slot, const uint8_t* buf, uint64_t len) { Recv0(slot, buf, len); }
    void RecEnd(const char* why) { RecEnd0(why); }
    void Reset() { g = Record{}; g.vfSlot = g.nfSlot = g.shiftSlot = -1; }
    bool Ready() noexcept { return Ready0(); }

    // ---- seams (native engine / duel / psync / dodge / parry) ----------------------
    bool DuelActive() noexcept { return melee_duel::Active(); }
    int DuelPartnerSlot() noexcept { return melee_duel::State().slot; }
    uint64_t DuelSwingT0() noexcept { return melee_duel::State().swT0; }
    bool DuelSwingOn() noexcept { return melee_duel::State().swOn; }
    uint64_t DuelSwingMove() noexcept { return melee_duel::State().move; }
    bool InPair() noexcept { return net::anim::paired::Active(); }
    int PsyncSelf() noexcept { return net::session::MySlot(); }
    uint64_t PsyncOnewayMs(int slot) noexcept { return static_cast<uint64_t>(OnewayMs(slot)); }
    bool PuppetDeadHere(int slot) noexcept { return NetPlayers::BySlot(slot).dead; }
    float LocalHp() noexcept { return engine::local_player::Health(); }
    int MatchSubstate() noexcept { return net::match::liveness::Live() ? 6 : 0; }
    void MstagSpeed(uint64_t clip, float speed) noexcept { melee_dodge::MstagSpeed(clip, speed); }
    uint64_t MstagClipOf(uint64_t move) noexcept
    {
        // ext mstag_clip_of(g_mdu_sw_move): the swing clip of the duel move row.
        for (size_t i = 0; i < MDU_MOVES_N; ++i)
            if (SID(MDU_MOVES[i].move) == move)
                return SID(MDU_MOVES[i].swing);
        return 0;
    }
    int MdpClashWeStart(uint32_t other, int mr, int tr) noexcept { return melee_duel_parry::ClashWeStart(other, mr, tr); }
    void MdpPending(int kind, int bset, int sw, int rel, uint64_t at) noexcept { melee_duel_parry::PendPair(kind, bset, sw, rel, at); }
    void MdgWhiffWhoosh(uint64_t puppet, uint64_t aw, int slot) noexcept { melee_dodge::MdgWhiffWhoosh(puppet, aw, slot); }
    bool DcIsMelee(uint64_t w) noexcept
    {
        namespace bb = net::match::bloodbuild::core;
        return w && w != ~0ULL && (bb::MeleeClassOf(w) != bb::kNotMelee || bb::MeleeClassOf(bb::BaseWeapon(w)) != bb::kNotMelee);
    }
    void DcArm(uint32_t slot) noexcept { dcounter::Arm(static_cast<int>(slot), NowMs()); }
    bool SkCounterLate() noexcept { return net::match::skill_sync::LocalEffectiveLevel(net::match::skill_sync::core::kRiposte) >= 2; }
    bool LocXz(int slot, float* x, float* z) noexcept { return LocXz0(slot, x, z); }
    bool AlignPick(int a, int o, float* x, float* z, float* yaw) noexcept { return AlignPick0(a, o, x, z, yaw); }
    int  DuelRowCount() noexcept
    {
        // the generated duel move table already lives in the checkout
        return static_cast<int>(sizeof MDU_MOVES / sizeof MDU_MOVES[0]);
    }
    bool PeerWeapon(int slot, uint64_t* w) noexcept
    {
        if (!w || slot < 0 || slot >= kMaxPeers) return false;
        *w = static_cast<uint64_t>(NetPlayers::BySlot(slot).puppetWeapon);
        return *w != 0 && *w != ~0ULL;
    }

} // namespace gameplay::melee_beat
