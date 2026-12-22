// ported from tools/ext/melee_exchange.c (the state machine / wire core)

#include "gameplay/melee/duel/melee-exchange.hpp"
#include "gameplay/melee/dodge/melee-qte.hpp"

#include <algorithm>
#include <cstring>

namespace gameplay::melee_exchange {

    namespace {

        Sink* g_sink = nullptr;
        Tune  g_tune;

        struct State {
            Role    role = kIdle;
            Beat    beat = kNone;
            Verdict verdict = kNoneVerdict;
            uint8_t slot = 255;
            uint8_t blow = 0;
            uint8_t wcls = 0;
            uint16_t uid = 0;
            unsigned ctr = 0;

            bool acked = false;
            bool contact = false;
            bool missDone = false;
            bool hitGot = false;
            bool burnt = false;
            bool fired = false;
            bool swingSeen = false;
            bool resPending = false;
            bool startPending = false;

            uint64_t tBegin = 0, t0 = 0, winHi = 0, rdue = 0;
            uint64_t hardDl = 0, verdictDue = 0, startAt = 0, resAt = 0;
            uint64_t firedAt = 0, comboUntil = 0, contactMs = 0;
            int      lat = 0, visMs = 0, tcMs = 0;

            uint64_t pairCool[kMaxPeers] = {};
        } g;

        // ---- wire (MSG_MEX 0x9C, the exchange ops) --------------------------------
        // The ext's byte layout as packed structs; every field is a raw memcpy.
#pragma pack(push, 1)
        struct StartWire {
            uint8_t  op;        // 1
            uint16_t uid;
            uint8_t  target, blow, wcls;
            uint16_t t0In, tc;
            uint8_t  qteFlags;  // QteBits
            uint16_t qtePress;
        };
        struct AckWire { uint8_t op; uint16_t uid; uint8_t ok, reason, cap; };
        struct ResWire { uint8_t op; uint16_t uid; uint8_t verdict, blow; uint16_t in; };
        struct EndWire { uint8_t op; uint16_t uid; uint8_t pad; };
#pragma pack(pop)
        static_assert(sizeof(StartWire) == 13, "START wire");
        static_assert(sizeof(AckWire) == 6, "ACK wire");
        static_assert(sizeof(ResWire) == 7, "RES wire");
        static_assert(sizeof(EndWire) == 4, "END wire");
        // every offset the old byte code spelled inline
        static_assert(offsetof(StartWire, op) == 0 && offsetof(StartWire, uid) == 1);
        static_assert(offsetof(StartWire, target) == 3 && offsetof(StartWire, blow) == 4);
        static_assert(offsetof(StartWire, wcls) == 5 && offsetof(StartWire, t0In) == 6);
        static_assert(offsetof(StartWire, tc) == 8);
        static_assert(offsetof(StartWire, qteFlags) == 10, "QTE tail");
        static_assert(offsetof(StartWire, qtePress) == 11, "QTE tail");
        static_assert(offsetof(AckWire, op) == 0 && offsetof(AckWire, uid) == 1);
        static_assert(offsetof(AckWire, ok) == 3 && offsetof(AckWire, reason) == 4 && offsetof(AckWire, cap) == 5);
        static_assert(offsetof(ResWire, op) == 0 && offsetof(ResWire, uid) == 1);
        static_assert(offsetof(ResWire, verdict) == 3 && offsetof(ResWire, blow) == 4 && offsetof(ResWire, in) == 5);
        static_assert(offsetof(EndWire, op) == 0 && offsetof(EndWire, uid) == 1 && offsetof(EndWire, pad) == 3);

        // ext MQF_*: the QTE tail's flag byte.
        union QteBits {
            uint8_t raw;
            struct { uint8_t qte : 1; uint8_t forced : 1; uint8_t rest : 6; };
        };
        // the exchange uid: [3 bits slot][13 bits counter]
        union UidBits {
            uint16_t raw;
            struct { uint16_t ctr : 13; uint16_t slot : 3; };
        };

        // The QTE tail (bytes 10..12) is optional; old builds read 10 bytes and ignore it.
        uint8_t TailLen() { return sizeof(StartWire) - offsetof(StartWire, qteFlags); }

        void SendStart()
        {
            if (!g_sink)
                return;
            const uint64_t now = g_sink->Ms();
            uint16_t in = g.t0 > now ? static_cast<uint16_t>(g.t0 - now) : 0;
            if (in > 600)
                in = 600;
            StartWire w{};
            w.op = 1;
            w.uid = g.uid;
            w.target = static_cast<uint8_t>(g.slot);
            w.blow = static_cast<uint8_t>(g.blow);
            w.wcls = static_cast<uint8_t>(g.wcls);
            w.t0In = in;
            w.tc = static_cast<uint16_t>(g.tcMs);
            w.qteFlags = QteBits{ .raw = static_cast<uint8_t>(g_sink->QteFlags()) }.raw;
            w.qtePress = g_sink->QtePressOffset();
            g_sink->Send(g.slot, reinterpret_cast<const uint8_t*>(&w), sizeof w);
        }

        void SendAck(uint8_t dest, uint16_t uid, bool ok, uint8_t reason)
        {
            if (!g_sink)
                return;
            AckWire w{};
            w.op = 2;
            w.uid = uid;
            w.ok = static_cast<uint8_t>(ok);
            w.reason = reason;
            w.cap = static_cast<uint8_t>(ok ? g_sink->QteCap() : 0);
            g_sink->Send(dest, reinterpret_cast<const uint8_t*>(&w), sizeof w);
        }

        void SendRes()
        {
            if (!g_sink)
                return;
            const uint64_t now = g_sink->Ms();
            uint16_t in = (g.verdict == kHit && g.rdue > now)
                ? static_cast<uint16_t>(g.rdue - now) : 0;
            if (in > 1500)
                in = 1500;
            ResWire w{};
            w.op = 3;
            w.uid = g.uid;
            w.verdict = static_cast<uint8_t>(g.verdict);
            w.blow = static_cast<uint8_t>(g.blow);
            w.in = in;
            g_sink->Send(g.slot, reinterpret_cast<const uint8_t*>(&w), sizeof w);
        }

        void DoMiss()
        {
            if (!g.missDone) {
                g_sink->PlayMiss();
                g.missDone = true;
            }
        }

        // ext MexAfterHit: replay the held hit, advance to COMBO (or end after blow 3).
        void AfterHit(uint64_t now)
        {
            g_sink->ReplayHit(g.blow);
            g.contact = false;
            if (g.blow < kMaxBlow) {
                g.beat = kCombo;
                g.comboUntil = now + kComboMs;
            } else {
                g_sink->Log("mex: exchange ended after the final blow");
                g_sink->EndQte(static_cast<uint8_t>(g.slot));
                g.role = kIdle;
                g.beat = kNone;
            }
        }

    } // namespace

    void SetSink(Sink* sink) { g_sink = sink; }
    void SetTune(const Tune& tune) { g_tune = tune; }
    Tune GetTune() { return g_tune; }

    int LatencyBufferMs(float onewayMs)
    {
        int l = static_cast<int>(onewayMs + 40.5f);
        return l < 120 ? 120 : l > 260 ? 260 : l;
    }

    int VisualLagMs(float onewayMs)
    {
        int v = static_cast<int>(onewayMs + 0.5f);
        if (v < 40)
            v = 40;
        if (v > g_tune.maxVis)
            v = g_tune.maxVis;
        return v;
    }

    int ContactMs(int wcls)
    {
        int raw = wcls == 0 ? g_tune.fistTc : wcls == 1 ? g_tune.fistTc - 40
            : wcls == 2 ? g_tune.weaponTc : g_tune.weaponTc + 80;
        return g_sink ? g_sink->TellTc(wcls, static_cast<uint16_t>(raw)) : raw;
    }

    uint8_t BuildStart(uint8_t* out, uint16_t uid, uint8_t target, uint8_t blow,
                       uint8_t wcls, uint16_t t0In, uint16_t tc)
    {
        StartWire w{};
        w.op = 1;
        w.uid = uid;
        w.target = target;
        w.blow = blow;
        w.wcls = wcls;
        w.t0In = t0In;
        w.tc = tc;
        // The QTE tail is filled by SendStart(); 10 bytes for old builds.
        std::memcpy(out, &w, offsetof(StartWire, qteFlags));
        std::memset(out + offsetof(StartWire, qteFlags), 0, TailLen());
        return static_cast<uint8_t>(offsetof(StartWire, qteFlags) + TailLen());
    }

    // ---- local attacker --------------------------------------------------------------------

    bool Engage(uint64_t now, uint8_t target, uint8_t wcls, float onewayMs)
    {
        if (!g_sink || g.role != kIdle || target >= kMaxPeers
            || g_sink->LocalSlot() == target || target == 255)
            return false;
        if (wcls > 3)
            return false;

        UidBits ub{};
        ub.slot = static_cast<uint16_t>(g_sink->LocalSlot() & 7u);
        ub.ctr = static_cast<uint16_t>(++g.ctr & 0x1fffu);
        uint16_t uid = ub.raw;
        if (!uid)
            uid = 1;
        g.role = kAttacker;
        g.beat = kEngage;
        g.slot = target;
        g.blow = 1;
        g.uid = uid;
        g.wcls = wcls;
        g.tcMs = ContactMs(wcls);
        g.lat = LatencyBufferMs(onewayMs);
        g.visMs = VisualLagMs(onewayMs);
        g.tBegin = now;
        g.t0 = now;
        g.hardDl = now + kHardDeadlineMs;
        g.acked = false;
        g.fired = false;
        g.verdict = kNoneVerdict;
        g.hitGot = false;
        g.contact = false;
        g.missDone = false;
        g.firedAt = 0;
        g.resPending = false;
        g.startPending = true;
        g.startAt = now + 70;
        g_sink->BeginQte(kAttacker, static_cast<uint8_t>(g.slot));
        SendStart();
        return true;
    }

    bool Contact(uint64_t now, uint8_t slot, uint8_t blow, bool lethal)
    {
        (void)lethal;   // logged only
        if (!g_sink || g.role != kAttacker || slot != g.slot || blow != g.blow)
            return false;
        if (g.beat != kAttack || g.contact) {
            if (g.beat == kCounter && g.verdict == kHit)
                return false;
            g_sink->Log("mex: stray contact dropped - free blows do not leak into an exchange");
            return true;
        }
        g.contact = true;
        g.contactMs = now;
        if (g.verdict == kDodged) {
            DoMiss();
            return true;
        }
        if (g.verdict == kHit && now >= g.rdue) {
            AfterHit(now);
            return false;
        }
        // The contact is held (no send / no sound / no marker) until the verdict is due.
        return true;
    }

    void DefVerdict(uint64_t now, Verdict verdict, const char* why)
    {
        if (!g_sink)
            return;
        g.verdict = verdict;
        const uint64_t close = g.winHi > now ? g.winHi : now;
        g.rdue = verdict == kHit ? close : now;
        SendRes();
        g.resPending = true;
        g.resAt = now + 60;             // RES is sent twice (idempotent on the peer)
        if (why)
            g_sink->Log(why);
    }

    void NoteDodge(uint64_t now, bool immune)
    {
        if (g.role != kDefender || g.beat != kAttack || g.verdict != kNoneVerdict)
            return;
        DefVerdict(now, immune ? kDodged : kHit,
                   immune ? "mex: dodge pressed in the window"
                          : "mex: dodged into the blow - no immunity");
    }

    void NoteEarlyPress()
    {
        if (g.role == kDefender && g.beat == kEngage && !g.burnt) {
            g.burnt = true;             // burnt for this beat
            g_sink->Log("mex: dodge pressed before the window opened - burnt for this beat");
        }
    }

    int WindowEnd(uint8_t slot, uint64_t* end)
    {
        if (g.role != kDefender || slot != g.slot)
            return 0;
        if (g.beat == kAttack && g.verdict == kNoneVerdict && !g.burnt
            && g_sink && g_sink->Ms() <= g.winHi) {
            if (end)
                *end = g.winHi;
            return 1;
        }
        return 2;
    }

    // ---- wire -----------------------------------------------------------------------------

    bool Receive(uint8_t from, const uint8_t* buf, size_t len)
    {
        if (!g_sink || from >= kMaxPeers || from == g_sink->LocalSlot()
            || !buf || len < 4)
            return false;
        const uint64_t now = g_sink->Ms();
        const uint8_t op = buf[0];
        const uint16_t uid = UidBits{ .raw = static_cast<uint16_t>(buf[1] | (buf[2] << 8)) }.raw;

        if (op == 1) {                  // START
            if (len < 10)
                return false;
            StartWire w{};
            std::memcpy(&w, buf, len < sizeof w ? len : sizeof w);
            const uint8_t target = w.target, blow = w.blow, wcls = w.wcls;
            const uint16_t t0In = w.t0In;
            const uint16_t tc = w.tc;
            if (target != g_sink->LocalSlot() || blow < 1 || blow > kMaxBlow
                || wcls > 3 || t0In > 700 || tc < 150 || tc > 1500)
                return false;
            // A repeat of the same START is ACKed again, never applied twice.
            if (g.role && g.slot == from && g.uid == uid && g.blow == blow) {
                SendAck(from, uid, true, 0);
                return true;
            }
            // The next blow of our combo (we are the defender who just took blow N).
            const bool nextBlow = g.role == kDefender && g.slot == from
                && g.uid == uid && blow == g.blow + 1
                && (g.beat == kCombo || (g.beat == kAttack && g.hitGot));
            if (g.role && !nextBlow) {
                SendAck(from, uid, false, 1);
                return false;           // busy in another exchange / beat
            }
            if (!g.role && g.pairCool[from] > now) {
                SendAck(from, uid, false, 1);
                return false;           // 1.2 s partner cooldown
            }
            if (g_sink->PredBlocked(from)) {
                SendAck(from, uid, false, 2);
                return false;           // busy / down / not an enemy in reach
            }

            const bool cont = g.role == kDefender;
            g.role = kDefender;
            g.slot = from;
            g.uid = uid;
            g.blow = blow;
            g.wcls = wcls;
            g.tcMs = tc;
            g.beat = kEngage;
            g.lat = LatencyBufferMs(g_sink->OnewayMs(from));
            g.visMs = VisualLagMs(g_sink->OnewayMs(from));
            int dly = static_cast<int>(t0In) - static_cast<int>(g_sink->OnewayMs(from));
            if (dly < 20)
                dly = 20;
            g.t0 = now + static_cast<uint64_t>(dly);
            g.winHi = g.t0 + static_cast<uint64_t>(tc + g.visMs);
            if (!cont)
                g.tBegin = now;
            g.hardDl = now + kHardDeadlineMs;
            g.verdict = kNoneVerdict;
            g.burnt = QteBits{ .raw = w.qteFlags }.forced != 0;
            g.hitGot = false;
            g.acked = true;
            g.contact = false;
            g.missDone = false;
            g.fired = false;
            g.resPending = false;
            if (!cont)
                g_sink->BeginQte(kDefender, static_cast<uint8_t>(g.slot));
            SendAck(from, uid, true, 0);
            return true;
        }

        if (!g.role || g.slot != from || g.uid != uid)
            return false;
        if (op == 2) {                  // ACK
            if (g.role != kAttacker)
                return false;
            AckWire w{};
            std::memcpy(&w, buf, len < sizeof w ? len : sizeof w);
            if (w.ok) {
                g.acked = true;
                g.startPending = false;
                return true;
            }
            // Refused: the pair goes on cooldown and the held press becomes a free swing.
            g.pairCool[from] = now + 1500;
            const bool wasEngage = g.beat == kEngage && !g.fired;
            Reset("mex: refused by the defender - free swing", false, false);
            g.pairCool[from] = now + 1500;
            if (wasEngage)
                g_sink->PlayFreeSwing();
            return true;
        }
        if (op == 3) {                  // RES
            ResWire w{};
            std::memcpy(&w, buf, len < sizeof w ? len : sizeof w);
            if (g.role != kAttacker || w.blow != g.blow
                || g.verdict != kNoneVerdict
                || (w.verdict != kHit && w.verdict != kDodged)
                || (g.beat != kEngage && g.beat != kAttack))
                return false;
            const uint16_t rin = w.in;
            if (rin > 1500)
                return false;
            g.acked = true;
            g.verdict = static_cast<Verdict>(w.verdict);
            int dr = static_cast<int>(rin)
                - static_cast<int>(g_sink->OnewayMs(from));
            if (dr < 0)
                dr = 0;
            g.rdue = g.verdict == kHit ? now + static_cast<uint64_t>(dr) : now;
            if (g.verdict == kDodged && g.contact)
                DoMiss();
            return true;
        }
        if (op == 4) {                  // END
            Reset("mex: the partner ended it", false, true);
            return true;
        }
        return false;
    }

    // ---- per-frame -------------------------------------------------------------------------

    void Tick(uint64_t now, bool inputPressed)
    {
        if (!g_sink || g.role == kIdle)
            return;
        const uint8_t slot = g.slot;
        if (now > g.hardDl || g_sink->PredBlocked(slot)) {
            Reset("mex: timeout / partner gone", true, true);
            return;
        }
        if (g.startPending && now >= g.startAt) {
            g.startPending = false;
            if (!g.acked && g.role == kAttacker)
                SendStart();            // retry; the START is idempotent on the peer
        }
        if (g.resPending && now >= g.resAt) {
            g.resPending = false;
            SendRes();
        }

        if (g.role == kAttacker) {
            if (g.beat == kEngage && now >= g.t0) {
                g_sink->FireSwing();
                g.fired = true;
                g.firedAt = now;
                g.swingSeen = false;
                g.contact = false;
                g.missDone = false;
                g.verdict = kNoneVerdict;
                g.beat = kAttack;
                g.verdictDue = g.t0 + static_cast<uint64_t>(g.tcMs + g.visMs
                    + g.lat + g_sink->OnewayMs(slot) + 220);
            } else if (g.beat == kCombo && inputPressed) {
                // The next punch of the combo (blow+1) becomes a new ENGAGE.
                gameplay::melee_qte::Press(static_cast<uint32_t>(slot), now);
                uint8_t next = g.blow + 1;
                Engage(now, slot, g.wcls, g_sink->OnewayMs(slot));
                if (g.role == kAttacker)
                    g.blow = next;
            } else if (g.beat == kAttack && g.contact && g.rdue && now >= g.rdue
                       && g.verdict == kHit && !g.hitGot) {
                g.hitGot = true;
                AfterHit(now);
            } else if (g.beat == kAttack && g.firedAt && now > g.firedAt + 500
                       && !g.swingSeen && !g.contact) {
                Reset("mex: the press was not taken by the engine", true, true);
            }
        } else if (g.role == kDefender) {
            if (g.beat == kEngage && now >= g.t0) {
                g.beat = kAttack;       // the dodge window is now open (WindowEnd feeds dodge)
            } else if (g.beat == kAttack && now > g.winHi
                       && g.verdict == kNoneVerdict) {
                DefVerdict(now, kHit, "mex: window lapsed - HIT (safe default)");
            }
        }
    }

    void Reset(const char* why, bool notify, bool cool)
    {
        const uint8_t slot = g.slot;
        const uint16_t uid = g.uid;
        const unsigned ctr = g.ctr;     // the UID counter survives a reset (ext g_mex.ctr)
        uint64_t pairCool[kMaxPeers];
        std::memcpy(pairCool, g.pairCool, sizeof pairCool);
        if (g.role != kIdle && g_sink) {
            g_sink->EndQte(slot);
            if (why)
                g_sink->Log(why);
        }
        g = State{};
        g.ctr = ctr;
        std::memcpy(g.pairCool, pairCool, sizeof pairCool);
        if (notify && slot < kMaxPeers && g_sink) {
            // ext: END (op 4) to the partner
            const EndWire b{ .op = 4, .uid = uid, .pad = 0 };
            g_sink->Send(slot, reinterpret_cast<const uint8_t*>(&b), sizeof b);
        }
        if (cool && slot < kMaxPeers && g_sink)
            g.pairCool[slot] = g_sink->Ms() + kCoolMs;
    }

    void OnLeftMatch() { Reset("mex: left the match", false, false); }

    int CurrentSlot() noexcept { return g.slot; }
    int CurrentBlow() noexcept { return g.blow; }

    Role CurrentRole() noexcept { return g.role; }
    Beat CurrentBeat() noexcept { return g.beat; }
    Verdict CurrentVerdict() noexcept { return g.verdict; }

} // namespace gameplay::melee_exchange
