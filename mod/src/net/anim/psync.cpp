// Native psync wire + lifecycle owner (tools/ext/paired.c MSG_PSYNC).

#include "engine/core/math.hpp"
#include "net/anim/anim.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "sid/sid-name.hpp"
#include "net/protocol/features/pairshift.hpp"
#include "net/protocol/features/psync.hpp"

#include "boot.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "net/anim/paired.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>

namespace net::anim::psync {

    namespace {

        Callbacks g_cb;   // the melee owners' lifecycle hooks

        bool NativeOwner() { return true; }

        uint32_t ClockMs()
        {
            const double ms = ::engine::frame::Ms();
            return ms > 0.0 ? static_cast<uint32_t>(ms) : 0u;
        }


        // `sid` lookup. `SID(...)`. We store clip sids as fnv64.
        uint64_t ClipSid(const char* name) { return name ? Fnv64(name) : 0; }

        struct State {
            int       role = 0;
            int       kind = 0;
            uint32_t  uid = 0;
            int       att = -1;
            int       vic = -1;
            uint8_t   pair = kPairNone;
            WireFlags flags{};
            uint64_t  attClip = 0, vicClip = 0;
            float     ap[7] = {};
            float     killS = 0.0f, durS = 0.0f;
            uint64_t  weapon = 0, move = 0;
            uint32_t  t0Ms = 0;          // start on the local clock
            uint32_t  startFrame = 0;
            int       skipFrames = 0;    // receiver start advance
            bool      ackSent = false;
            bool      endSent = false;
            bool      keepVictim = false;
            bool      attOutDone = false;
            bool      outDone0 = false;
        } g;

        // START resend bookkeeping (ext PS resend).
        Wire      g_startCopies[kResend];
        int       g_startN = 0;
        int       g_startSent = 0;
        uint32_t  g_startAt = 0;
        Wire      g_endCopies[kResend];
        int       g_endSent = 0;
        uint32_t  g_endAt = 0;
        bool      g_endPending = false;

        uint32_t LocalSlot() { return static_cast<uint32_t>(std::max(0, net::session::MySlot())); }

        void Send(Op op, uint8_t kind, uint8_t flags, uint8_t pair, uint32_t uid,
                  uint8_t att, uint8_t vic, uint64_t attClip, uint64_t vicClip,
                  const float ap7[7], float killS, float durS, uint32_t sentMs,
                  uint64_t weapon, uint64_t move, uint8_t resend, uint8_t targetSlot)
        {
            Wire w{};
            w.op = op; w.ver = kVer; w.kind = kind; w.flags.raw = flags;
            w.att = att; w.vic = vic; w.pair = pair; w.resend = resend;
            w.uid = uid; w.attClip = attClip; w.vicClip = vicClip;
            if (ap7) std::memcpy(w.ap, ap7, sizeof w.ap);
            w.killS = killS; w.durS = durS; w.sentMs = sentMs;
            w.weapon = weapon; w.move = move;
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                       static_cast<uint8_t>(sizeof w), targetSlot);
        }

        void SendAllCopies(const Wire& base, uint8_t target)
        {
            for (uint8_t r = 0; r < kResend; ++r) {
                Wire w = base; w.resend = r;
                uint8_t pkt[sizeof(Wire) + net::anim::pairshift::kPwsTrailerLen] = {};
                std::memcpy(pkt, &w, sizeof w);
                int n = static_cast<int>(sizeof w);
                if (w.op == kOpStart)
                    n += net::anim::pairshift::PackTrailer(pkt + sizeof w);
                net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), pkt,
                                           static_cast<uint8_t>(n), target);
            }
        }

        void MirrorIntoPaired()
        {
            net::anim::paired::SetDurS(g.durS);   // ext g_ps.dur_s
            net::anim::paired::SetPairId(static_cast<uint8_t>(g.pair));   // ext g_ps.pair
            net::anim::paired::SetChar(0, engine::object::ProcessOf(
                static_cast<StringId64>(net::anim::paired::Get().entAtt)));   // ext c_att
            net::anim::paired::SetChar(1, engine::object::ProcessOf(
                static_cast<StringId64>(net::anim::paired::Get().entVic)));   // ext c_vic
            // the shift profile of this START, stamped once on the pair
            {
                const net::anim::pairshift::RxProfile pwt = net::anim::pairshift::TakeProfile();
                if (pwt.ok && pwt.uid == g.uid)
                    net::anim::paired::SetShiftProfile(pwt.dyn, pwt.tend, pwt.S);
            }
            // Keep `net::anim::paired` State in lockstep with the received wire.
            const uint64_t attSid = SID("player");
            const uint64_t vicSid = SID("player");
            if (g.role == 1)
                net::anim::paired::BeginAttacker(g.att, g.vic, vicSid, g.weapon, g.move, g.killS);
            else if (g.role == 2)
                net::anim::paired::BeginVictim(g.att, g.vic, attSid, g.move, g.killS);
                if (g_cb.victimStart) g_cb.victimStart(g.move);
            net::anim::paired::SetKind(g.kind);
            // mct_note_pair: on the victim screen the START of the blow the replica was swinging
            if (g.role == 2 && g_cb.notePair)
                g_cb.notePair(static_cast<uint32_t>(g.att));
        }

    } // namespace

    void BfFromLoc(BoundFrame& bf, const float loc8[8]) noexcept
    {
        const float a[7] = { loc8[0], loc8[1], loc8[2], loc8[4], loc8[5], loc8[6], loc8[7] };
        BfMake(bf, a);
    }

    bool SolveAp(uint64_t ent, uint64_t sid, const float anchor[3], float ap7[7]) noexcept
    {
        // ext psync_solve_ap: the apReference the pair is placed around. It needs
        // the clip's authored apReference at phase 0 (engine root motion); this
        // checkout has no native root-motion evaluator, so it falls back to
        // engine::anim::PairEnd and never fabricates an ap.
        if (!anchor || !ap7)
            return false;
        for (int i = 0; i < 8; ++i)
            if (i != 3 && !::engine::math::IsFinite(anchor[i]))
                return false;
        {
            const float n = anchor[4] * anchor[4] + anchor[5] * anchor[5]
                          + anchor[6] * anchor[6] + anchor[7] * anchor[7];
            if (!(n > 0.25f && n < 4.0f))
                return false;
        }

        // C = the clip's authored `align` at phase 0 for identity ap (via PairEnd).
        const float ident[7] = { 0, 0, 0, 0, 0, 0, 1 };
        float probe[2][8] = {};
        if (!(engine::anim::PairEnd(ident, sid, sid, 0.0f, 0, probe) & 1))
            return false;
        const float* c = probe[0];

        // upright C / anchor: drop the non-yaw rotation (uc4_yaw).
        const float ryc[3] = { 0.0f, ::engine::math::YawFromQuat(c + 4), 0.0f };
        const float rya[3] = { 0.0f, ::engine::math::YawFromQuat(anchor + 4), 0.0f };
        float qc[4], qa[4], ic[4];
        ::engine::math::RotVecToQuat(ryc, qc);
        ::engine::math::RotVecToQuat(rya, qa);
        ::engine::math::QConj(qc, ic);

        // ps_compose(au, ic): rotation qa * ic, position anchor + ic * (-C.pos).
        float qr[4];
        ::engine::math::QMul(qa, ic, qr);
        const float negC[3] = { -c[0], -c[1], -c[2] };
        float icPos[3];
        ::engine::math::QRotate(ic, negC, icPos);

        ap7[0] = anchor[0] + icPos[0];
        ap7[1] = anchor[1] + icPos[1];
        ap7[2] = anchor[2] + icPos[2];
        for (int i = 0; i < 4; ++i)
            ap7[3 + i] = qr[i];
        (void)ent;
        return true;
    }

    float Dur(uint64_t ent, uint64_t sid) noexcept
    {
        // The clip's duration on the body: the engine keys it by name, so the
        // sid is resolved first (0 = unknown).
        const char* n = sid ? engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
        return ent && n ? engine::anim::Len(static_cast<StringId64>(ent), n) : 0.0f;
    }

    bool Start(int kind, uint32_t vicSlot, const char* attClip, const char* vicClip,
               const float ap7[7], float killS, int flags, int pair,
               uint64_t weapon, uint64_t move)
    {
        if (!NativeOwner() || !ap7) return false;
        Reset();
        g.role = 1;
        g.kind = kind;
        g.uid = (LocalSlot() << 24) | (net::anim::paired::NextUidSeed());
        g.att = static_cast<int>(LocalSlot());
        g.vic = static_cast<int>(vicSlot);
        g.pair = static_cast<uint8_t>(pair);
        g.flags.raw = static_cast<uint8_t>(flags);
        g.attClip = ClipSid(attClip); g.vicClip = ClipSid(vicClip);
        std::memcpy(g.ap, ap7, sizeof g.ap);
        g.killS = killS; g.weapon = weapon; g.move = move;
        g.t0Ms = ClockMs(); g.startFrame = ::engine::frame::Count();

        // the attacker's hit-confirm wait: the victim's START arrives one-way late
        if (g_cb.hitstopArm) {
            const int ping = vicSlot < kMaxNetPlayers ? NetPlayers::BySlot(static_cast<int>(vicSlot)).PingMs() : 0;
            g_cb.hitstopArm(ping > 0 ? static_cast<float>(ping) * 0.5f : 0.0f);
        }

        // durations: longer half
        float da = engine::anim::Duration(SID("player"), attClip);
        float dv = engine::anim::Duration(SID("player"), vicClip);
        if (!(da > 0.2f)) da = dv; if (!(dv > 0.2f)) dv = da;
        g.durS = da > dv ? da : dv;

        Wire base{};
        base.op = kOpStart; base.ver = kVer; base.kind = static_cast<uint8_t>(kind);
        base.flags.raw = static_cast<uint8_t>(flags);
        base.att = static_cast<uint8_t>(LocalSlot());
        base.vic = static_cast<uint8_t>(vicSlot);
        base.pair = static_cast<uint8_t>(pair);
        base.uid = g.uid; base.attClip = g.attClip; base.vicClip = g.vicClip;
        std::memcpy(base.ap, g.ap, sizeof base.ap);
        base.killS = killS; base.durS = g.durS; base.sentMs = g.t0Ms;
        base.weapon = weapon; base.move = move;
        for (int i = 0; i < kResend; ++i) g_startCopies[i] = base;
        g_startN = kResend; g_startSent = 0; g_startAt = g.t0Ms;
        // first copy now
        Wire w = base; w.resend = 0;
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                   static_cast<uint8_t>(sizeof w), static_cast<uint8_t>(vicSlot));
        g_startSent = 1;
        return true;
    }

    bool ReceiveLegacy(uint32_t attSlot, int kind, const char* attClip, const char* vicClip,
                       const float ap7[7], float killS, int pair, uint64_t weapon, uint64_t move)
    {
        if (!NativeOwner() || !ap7) return false;
        Reset();
        g.role = 2;
        g.kind = kind;
        g.uid = 0;   // legacy has no uid
        g.att = static_cast<int>(attSlot);
        g.vic = static_cast<int>(LocalSlot());
        g.pair = static_cast<uint8_t>(pair);
        g.attClip = ClipSid(attClip); g.vicClip = ClipSid(vicClip);
        std::memcpy(g.ap, ap7, sizeof g.ap);
        g.killS = killS; g.weapon = weapon; g.move = move;
        g.t0Ms = ClockMs(); g.startFrame = ::engine::frame::Count();
        return true;
    }

    void Abort(const char*, bool notify, uint8_t reason)
    {
        if (!g.role) return;
        const int att = g.att, vic = g.vic; const uint32_t uid = g.uid; const int kind = g.kind;
        if (notify && NativeOwner()) {
            Wire w{};
            w.op = kOpAbort; w.ver = kVer; w.kind = static_cast<uint8_t>(kind);
            w.att = static_cast<uint8_t>(std::max(0, att)); w.vic = static_cast<uint8_t>(std::max(0, vic));
            w.pair = g.pair; w.uid = uid; w.flags.raw = static_cast<uint8_t>(reason); // abort reason in flags
            const uint32_t sentMs = ClockMs();
            w.sentMs = sentMs;
            // broadcast
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                       static_cast<uint8_t>(sizeof w), kBroadcastSlot);
        }
        if (reason == kAbDodge)
            NoteDodgedAbort(static_cast<uint32_t>(std::max(0, att)), g.role);
        net::anim::paired::End(true);
        Reset();
    }

    void Tick()
    {
        net::anim::paired::TickSegment();
        net::anim::paired::TickHold();
        if (!g.role) return;
        // START resends (ext PS resend: copies at 0/100/250 ms)
        if (g.role == 1 && g_startSent < g_startN) {
            static const int kAt[kResend] = { 0, 100, 250 };
            const int since = static_cast<int>(ClockMs() - g_startAt);
            while (g_startSent < g_startN && since >= kAt[g_startSent]) {
                Wire w = g_startCopies[g_startSent]; w.resend = static_cast<uint8_t>(g_startSent);
                w.sentMs = ClockMs();
                net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                           static_cast<uint8_t>(sizeof w),
                                           static_cast<uint8_t>(g.vic));
                ++g_startSent;
            }
        }
        // END resends
        if (g_endPending && g_endSent < kResend) {
            static const int kAt[kResend] = { 0, 100, 250 };
            const int since = static_cast<int>(ClockMs() - g_endAt);
            while (g_endSent < kResend && since >= kAt[g_endSent]) {
                Wire w = g_endCopies[g_endSent]; w.resend = static_cast<uint8_t>(g_endSent);
                net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                           static_cast<uint8_t>(sizeof w), kBroadcastSlot);
                ++g_endSent;
            }
            if (g_endSent >= kResend) g_endPending = false;
        }
        // watchdog: a pair can't outlive its duration + margin
        if (g.durS > 0.0f) {
            const uint32_t now = ClockMs();
            const uint32_t cap = g.t0Ms + static_cast<uint32_t>((g.durS + 3.0f) * 1000.0f);
            if (now > cap) Abort("watchdog", true, kAbTimeout);
        }
    }

    int Recv(uint32_t from, const uint8_t* buf, size_t len)
    {
        if (!NativeOwner() || !buf || len < sizeof(Wire)) return 0;
        Wire w; std::memcpy(&w, buf, sizeof w);
        if (len > sizeof(Wire))
            net::anim::pairshift::ReadTrailer(w.uid, buf + sizeof(Wire), len - sizeof(Wire));
        if (w.ver != kVer) return 0;
        // peertrust wire: slots and kind/range on the common header.
        const uint64_t ptNow = ::engine::frame::Ms();
        const bool slotsOk = w.att < net::peertrust::core::kSlots && w.vic < net::peertrust::core::kSlots;
        if (!slotsOk) { net::peertrust::Deny(net::peertrust::core::kWire, from, ptNow); return 1; }
        if (w.kind == 0 || w.kind > 20) { // sanity: known kinds are small
            if (net::peertrust::Deny(net::peertrust::core::kPsyncKind, from, ptNow)) return 1;
        }
        switch (w.op) {
        case kOpStart: {
                // victim / third-party receive START. Only accept if not already in it.
                const int kind = w.kind;
                // `from` must be the attacker slot
                if (from != w.att) return 1;
                // peertrust psync_team (LOG): a move on us is an enemy's, a revive a teammate's.
                // Best-effort: if the victim is us and the attacker is friendly, flag it.
                const int local = net::session::MySlot();
                if (static_cast<int>(w.vic) == local && NetPlayers::SlotIsFriendly(static_cast<int>(from))) {
                    // friendly attacker targeting us: suspicious for a hostile paired move
                    net::peertrust::Deny(net::peertrust::core::kPsyncTeam, from, ptNow);
                    // log-only default: keep going
                }
                Reset();
                g.role = 2; g.kind = kind; g.uid = w.uid;
                g.att = w.att; g.vic = w.vic; g.pair = w.pair; g.flags = w.flags;
                g.attClip = w.attClip; g.vicClip = w.vicClip;
                std::memcpy(g.ap, w.ap, sizeof g.ap);
                g.killS = w.killS; g.durS = w.durS; g.weapon = w.weapon; g.move = w.move;
                // receiver start phase advanced by one-way latency
                float oneway = 0.0f;
                if (w.att < kMaxNetPlayers) {
                    const int ping = NetPlayers::BySlot(w.att).PingMs();
                    oneway = ping > 0 ? static_cast<float>(ping) * 0.5f : 0.0f;
                }
                const uint32_t sentMs = w.sentMs;
                const uint32_t arrive = ClockMs();
                const uint32_t delta = arrive >= sentMs ? arrive - sentMs : 0;
                const uint32_t advance = delta + static_cast<uint32_t>(oneway);
                g.t0Ms = arrive >= advance ? arrive - advance : 0;
                g.startFrame = ::engine::frame::Count() >= advance / 17 ? ::engine::frame::Count() - advance / 17 : 0;
                int skip = std::min(kSkipFramesMax, static_cast<int>(advance * 60 / 1000));
                // mct_pin_from0: a duel pin blow on us starts at frame 0 (its replica is at contact)
                if (g_cb.pinFrom0 && g_cb.pinFrom0(g.move, static_cast<float>(advance)))
                skip = 0;
                g.skipFrames = skip;
                // ACK back to attacker
                if (NativeOwner()) {
                    Wire ack = w; ack.op = kOpAck; ack.att = w.att; ack.vic = w.vic;
                    ack.sentMs = arrive;
                    net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &ack,
                                           static_cast<uint8_t>(sizeof ack), static_cast<uint8_t>(w.att));
                }
                g.ackSent = true;
                // duplicate START copies (resend) ignored on uid match
                net::anim::paired::SetSentMs(sentMs);
                MirrorIntoPaired();
                return 1;
            }
        case kOpAbort: {
                if (w.uid != g.uid && g.uid) return 1;
                net::anim::paired::End(true);
                Reset();
                return 1;
            }
        case kOpEnd: {
                if (w.uid != g.uid && g.uid) return 1;
                // native END-att-out
                if (w.flags.raw == kPsEndAttOut || w.killS == static_cast<float>(kPsEndAttOut)) {
                    OnAttOut(w.uid, from);
                    return 1;
                }
                net::anim::paired::End(false);
                Reset();
                return 1;
            }
        case kOpPing: {
                Wire pong = w; pong.op = kOpPong; pong.sentMs = ClockMs();
                net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &pong,
                                       static_cast<uint8_t>(sizeof pong), static_cast<uint8_t>(from));
                return 1;
            }
        case kOpPong:
            return 1;   // latency estimation consumer
        case kOpAck:
            net::anim::paired::SetAcked();   // ext g_ps.acked
            return 1;   // attacker learns the victim accepted
        default:
            return 0;
        }
    }

    bool Active() noexcept { return g.role != 0; }
    int  Role() noexcept { return g.role; }
    int  AttackedSlot() noexcept { return g.role == 1 ? g.vic : g.role == 2 ? g.att : -1; }
    void PuppetSuspend(int slot, bool on) noexcept { ::SetPuppetSuspended(slot, on); }
    bool PuppetSuspended(int slot) noexcept { return ::PuppetSuspended(slot); }

    bool BusySlot(int slot) noexcept
    {
        return g.role != 0 && (slot == g.att || slot == g.vic);
    }
    bool VicKillPassed(int slot) noexcept
    {
        if (g.role == 0 || slot != g.vic) return false;
        if (!g.flags.bits.lethal || g.killS <= 0.0f) return false;
        const uint32_t now = ClockMs();
        return now >= g.t0Ms + static_cast<uint32_t>(g.killS * 1000.0f);
    }
    bool KeepVictim() noexcept { return g.keepVictim; }
    void KeepVictim(const char*) { g.keepVictim = true; }
    int  SkipFrames() noexcept { return g.role == 2 ? g.skipFrames : 0; }
    int  ExecHoldSlot() noexcept { return g.role == 1 ? g.vic : -1; }
    uint32_t Uid() noexcept { return g.uid; }
    int  Kind() noexcept { return g.kind; }
    const float* Ap() noexcept { return g.ap; }

    void NoteThirdPartyHit(int slot)
    {
        if (!g.role) return;
        if (slot == g.att || slot == g.vic) return;   // a participant's hit is its own
        Abort("third-party hit", true, kAbThirdParty);
    }

    // The END-att-out copies (the message itself is built by its owner,
    // net::anim::paired::AttOut).
    void SendEndCopies(const Wire& w)
    {
        for (int i = 0; i < kResend; ++i) g_endCopies[i] = w;
        g_endSent = 1; g_endAt = ClockMs(); g_endPending = true;
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_PSYNC), &w,
                                   static_cast<uint8_t>(sizeof w), kBroadcastSlot);
    }

    void OnAttOut(uint32_t uid, uint32_t from)
    {
        if (!g.role) return;
        if (g.uid != uid) return;
        if (g.att >= 0 && from != static_cast<uint32_t>(g.att)) return;
        if (g.outDone0) return;
        g.outDone0 = true;
        // `psync_att_out`: net replay under fading clip; keep victim
        g.keepVictim = true;
    }

    void Reset()
    {
        g = State{};
        g_startN = 0; g_startSent = 0; g_endSent = 0; g_endPending = false;
    }

    void SetCallbacks(const Callbacks& cb)
    {
        // merge: several owners register their own callbacks
        if (cb.notePair) g_cb.notePair = cb.notePair;
        if (cb.pinFrom0) g_cb.pinFrom0 = cb.pinFrom0;
        if (cb.hitstopArm) g_cb.hitstopArm = cb.hitstopArm;
        if (cb.dodgedAbort) g_cb.dodgedAbort = cb.dodgedAbort;
        if (cb.victimStart) g_cb.victimStart = cb.victimStart;
    }
    void NoteDodgedAbort(uint32_t attSlot, int role)
    {
        if (g_cb.dodgedAbort)
            g_cb.dodgedAbort(attSlot, role);
    }

} // namespace net::anim::psync
