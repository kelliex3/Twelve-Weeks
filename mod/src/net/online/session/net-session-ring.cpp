#include "net/online/session/net-session-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "net/game/smooth/net-smooth-core.hpp"

namespace net::session::detail {

    void NoteEventRingOverflow()
    {
        const long n = g_evtOverflow.fetch_add(1, std::memory_order_relaxed) + 1;
#ifdef TO1_DEBUG
        if (IsDebuggerPresent()) __debugbreak();   // sizing bug -- the ring must never fill
#endif
        if (n == 1 || (n % 64) == 0)               // count-throttled: hook paths must not log-spam
            TO1_LOG("[NET][BUG] event ring OVERFLOW (%ld total) — an event was lost. "
                    "This is a sizing bug (kEvtRingCap), not load.\n", n);
    }
    void RouteRingEvent(const RingEvent& e)
    {
        if (g_role == NetRole::Client) {
            // The host routes; we just hand it to our one link.
            if (g_peers[0].active)
                g_peers[0].chan.Queue(e.type, e.sender, e.target, e.data, e.size, e.now);
            return;
        }

        for (int s = 1; s < kMaxNetPlayers; s++) {
            NetPeer& peer = g_peers[s];
            if (!peer.active) continue;
            if (e.target != kBroadcastSlot && e.target != peer.slot) continue;
            peer.chan.Queue(e.type, e.sender, e.target, e.data, e.size, e.now);
        }
    }
    void DrainEventRing()
    {
        const uint32_t gen  = g_evtGen.load(std::memory_order_relaxed);
        uint64_t       tail = g_evtTail.load(std::memory_order_relaxed);
        const uint64_t head = g_evtHead.load(std::memory_order_acquire);
        while (tail != head) {
            RingEvent& e = g_evtRing[tail % kEvtRingCap];
            if (!e.ready.load(std::memory_order_acquire))
                break;                                 // mid-write producer: preserve FIFO, stop
            if (e.gen == gen && g_role != NetRole::None)
                RouteRingEvent(e);                     // dead-generation entries are discarded
            e.ready.store(0, std::memory_order_relaxed);
            ++tail;
            g_evtTail.store(tail, std::memory_order_release);
        }
    }
    void SendHello()
    {
        HelloPayload hello{};
        strncpy_s(hello.name, LocalName(), _TRUNCATE);
        strncpy_s(hello.look, g_localLook, _TRUNCATE);
        SendRaw(g_peers[0], NetPacketType::Hello, kInvalidSlot, 0, &hello, sizeof(hello));
        g_lastHelloTime = Now();
    }
    // Host relay dedup (ext netsmooth.c ns_dd_t, core in net-smooth-core.hpp):
    // winmm's SendPhase re-sends every other player's last state every frame; a
    // repeated (peer, sender, seq) is dropped, one keepalive every 250 ms.
    // t2r-no-relay-dedup.txt = off.
    static ::net::netsmooth::core::RelayDedup s_relayDedup;

    void SendPhase()
    {
        float now = Now();
        const bool dedupOff = engine::flag::Present("t2r-no-relay-dedup.txt", 120);
        const uint64_t nowMs = static_cast<uint64_t>(now * 1000.0f);

        static PlayerNetState myState;
        const bool captured = replication::CaptureLocalState(myState);

        if (captured) { s_lastGood = myState; s_haveLastGood = true; }
        else if (s_haveLastGood) myState = s_lastGood;

        bool canSend = IsConnected() && (captured || s_haveLastGood);
        // Shared msg-5 + msg-7 send gate (netsmooth, commit 5c1f540): one decision per frame;
        // 0 skips the State + AnimCmd pair. Default is every frame; t2r-net-sendcap.txt opts in.
        const bool sendState = canSend && net::netsmooth::NsSendGate() != 0;
        if (sendState)
            g_myStateSeq++;

        static AnimCmdPayload s_anim;
        if (canSend && captured) {
            s_anim.bits = NetGetLocalAnimCmds(s_anim.data, static_cast<uint16_t>(kMaxAnimCmdBytes), &s_anim.skelId, &s_anim.dictEpoch);
            s_anim.sendMs = static_cast<uint32_t>(engine::frame::Ms() & 0xFFFFFFFFull);
        }
        else
            s_anim.bits = 0;

        for (int s = 0; s < kMaxNetPlayers; s++) {
            NetPeer& peer = g_peers[s];
            if (!peer.active) continue;

            if (canSend) {
                if (sendState) {
                    myState.eventBytes = static_cast<uint16_t>(
                        peer.chan.WriteBlock(myState.eventBuf, sizeof(myState.eventBuf), now));
                    SendRaw(peer, NetPacketType::State, static_cast<uint8_t>(g_mySlot), g_myStateSeq,
                        &myState, NetStateWireSize(myState.eventBytes));

                    if (s_anim.bits)
                        SendRaw(peer, NetPacketType::AnimCmd, static_cast<uint8_t>(g_mySlot),
                            g_myStateSeq, &s_anim, NetAnimCmdWireSize(s_anim.bits));
                }
            }
            else if (now - peer.lastSend > 1.0f) {
                if (g_role == NetRole::Client) {
                    SendHello();
                }
                else {
                    RosterPayload r;
                    BuildRoster(r, peer.slot);
                    SendRaw(peer, NetPacketType::Roster, static_cast<uint8_t>(g_mySlot), 0, &r, sizeof(r));
                }
            }

            if (g_role == NetRole::Host) {
                for (int r = 0; r < kMaxNetPlayers; r++) {
                    if (r == g_mySlot || r == peer.slot) continue;
                    NetPlayer& rp = NetPlayers::BySlot(r);
                    if (!rp.active || !rp.hasState) continue;
                    rp.stateNew.eventBytes = 0;
                    if (!s_relayDedup.Allow(peer.slot, r, rp.lastSequence, nowMs, dedupOff))
                        continue;
                    SendRaw(peer, NetPacketType::State, static_cast<uint8_t>(r), rp.lastSequence,
                        &rp.stateNew, NetStateWireSize(0));
                }
            }
        }
    }
    void ResetPerSessionStatics()
    {
        s_rosterActive = 0;
        s_lastGood     = PlayerNetState{};
        s_haveLastGood = false;
        g_pktIn  = 0;
        g_pktOut = 0;
        g_evtGen.fetch_add(1, std::memory_order_relaxed);
    }

} // namespace net::session::detail
