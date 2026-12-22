#pragma once

// Shared seam of the net-session split TUs.

#include "engine/core/net/socket.hpp"
#include <chrono>
#include <atomic>
#include <intrin.h>

#include "net/online/session/net-session.hpp"
#include "engine/core/time/perf.hpp"
#include "anim.hpp"
#include "net/online/session/net-transport.hpp"
#include "net/protocol/net-events.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/flow/match.hpp"
#include "net-replication.hpp"
#include "net-direct.hpp"
#include "net-matchmaking.hpp"
#include "net-account.hpp"
#include "net-debug.hpp"
#include "net/game/smooth/net-smooth-bridge.hpp"
#include "net/match/flow/dedicated.hpp"
#include "net/match/items/medkits.hpp"


namespace net::session {
    namespace detail {


    struct NetPeer {
        bool            active = false;
        uint8_t         slot = kInvalidSlot;
        ::engine::net::UdpAddr     addr{};
        float           lastRecv = 0.0f;
        float           lastSend = 0.0f;
        NetEventChannel chan;
    };

    inline NetRole     g_role = NetRole::None;
    inline int         g_mySlot = kInvalidSlot;
    inline bool        g_welcomed = false;
    inline ::engine::net::UdpAddr g_hostAddr{};
    inline float       g_joinStartTime = 0.0f;
    inline float       g_lastHelloTime = 0.0f;
    inline uint32_t    g_myStateSeq = 0;

    inline char g_localLook[kNetLookLen] = "";
    inline bool g_localLookAuto = false;

    inline NetPeer g_peers[kMaxNetPlayers];

    inline uint64_t g_pktIn = 0, g_pktOut = 0;
    // Cumulative wire bytes the host really sent (host-bw demand).
    inline uint64_t g_txBytes = 0;

    inline constexpr size_t kMaxPayloadBytes =
        (sizeof(PlayerNetState) > sizeof(AnimCmdPayload)) ? sizeof(PlayerNetState)
                                                          : sizeof(AnimCmdPayload);
    inline uint8_t g_sendBuf[sizeof(NetPacketHeader) + kMaxPayloadBytes + 64];
    inline uint8_t g_recvBuf[sizeof(NetPacketHeader) + kMaxPayloadBytes + 64];
    static_assert(sizeof(NetPacketHeader) + sizeof(AnimCmdPayload) <= 4096,
                  "AnimCmd packet must fit the relay's RELAY_MAX_PAYLOAD (4096)");


    // ---------------------------------------------------------------------------
    // datagram size tracking + over-MTU warning
    //
    // The warning is ADVISORY ONLY -- the packet is still sent. Crossing kPathMtuPayload
    // is not an error, it just means IP will fragment the datagram, which for per-frame
    // state costs extra effective packet loss rather than raising any visible failure.
    // sendto() cannot report it, so without this it degrades completely silently.
    //
    // The PEAK is tracked on every send, not only on oversized ones, because otherwise a
    // session that tops out one byte under the limit is indistinguishable from one that
    // never got close. Nothing else in the codebase keeps a high-water mark, so this is
    // the only place the real maximum is observable.
    //
    // Breach warnings are throttled per packet type: an oversized packet is usually
    // oversized every frame and would otherwise flood the log at the send rate. The first
    // breach prints immediately, then at most one line per kMtuWarnSeconds, each carrying
    // the peak and the suppressed count so the throttle loses nothing.
    // ---------------------------------------------------------------------------
    inline constexpr float kMtuWarnSeconds = 5.0f;

    struct MtuWarnState {
        size_t   peak = 0;        // largest datagram of this type seen this session
        uint32_t over = 0;        // breaches since the last line was printed
        uint32_t overTotal = 0;   // breaches this session
        float    lastLog = -1.0f; // -1 = never logged, so the first breach prints at once
    };

    inline MtuWarnState g_mtuWarn[16];

    // Only ever used to label diagnostics

    // Called for EVERY outgoing datagram with its true on-wire size. Records the peak
    // always; warns (throttled) only on a breach.

    // Session-close summary: one line per packet type that was actually sent, giving its
    // high-water mark and the headroom left. This prints even when nothing breached --
    // knowing the peak came within a few bytes of the limit is the useful early warning,
    // and it is the only record of the maximum, since the per-breach lines above are
    // throttled and never fire at all on a clean session.

    // Cleared on leave so a new session starts with a clean high-water mark and the
    // next occurrence warns immediately rather than being eaten by a stale timestamp.











    // ---------------------------------------------------------------------------
    // packet handlers
    // ---------------------------------------------------------------------------


    inline int s_rosterActive = 0;





    // ---- AnimCmd: the sender's captured AnimCmdList for its NPC puppet ----------
    // Its own packet because the list is large and variable (up to ~1000 dwords);
    // inline in PlayerNetState it would force a worst-case fixed array into every
    // state packet. Pure pose data -- unreliable and unordered on the wire, but
    // sequence-GATED on receive so a reorder cannot apply an older pose over a newer
    // one and a duplicate cannot be republished twice.



    inline constexpr uint32_t kEvtRingCap   = 256; // power of two, far past worst case
    inline constexpr uint32_t kEvtRingSlack = 8;   // >= max simultaneous producers

    struct RingEvent {
        std::atomic<uint32_t> ready{ 0 };  // 0 = free / being written, 1 = ready to drain
        uint32_t gen = 0;                  // session generation at enqueue (stale = discarded)
        float    now = 0.0f;               // Now() at enqueue -- channel pacing timestamp
        uint8_t  type = 0;
        uint8_t  sender = 0;               // g_mySlot at enqueue (call-time capture)
        uint8_t  target = 0;
        uint8_t  size = 0;
        uint8_t  data[kMaxEventPayload];
    };
    inline RingEvent             g_evtRing[kEvtRingCap];
    inline std::atomic<uint64_t> g_evtHead{ 0 };     // producers reserve via fetch_add
    inline std::atomic<uint64_t> g_evtTail{ 0 };     // consumer-owned; atomic for the capacity check
    inline std::atomic<uint32_t> g_evtGen{ 0 };      // bumped by LeaveInternal
    static std::atomic<long>     g_evtOverflow{ 0 }; // release-mode overflow counter (never reset)


    // Routing, run at the drain point on the game thread.

    // Game thread only (from Update). Strict FIFO: stops at the first entry a
    // producer is still writing; whatever remains is picked up next drain.

    inline PlayerNetState s_lastGood;
    inline bool           s_haveLastGood = false;





    // ---- cross-TU functions -----------------------------------------------------
    [[maybe_unused]] static const char* PacketTypeName(NetPacketType t);
    static void NoteDatagram(NetPacketType type, size_t datagram, size_t payloadLen);
    static void ReportMtuWarnings();
    static void ResetMtuWarnings();
    static void SendRaw(NetPeer& peer, NetPacketType type, uint8_t senderSlot, uint32_t sequence, const void* payload, size_t payloadLen);
    static void BuildRoster(RosterPayload& out, uint8_t forSlot);
    static void BroadcastRoster();
    static NetPeer* PeerForAddr(const ::engine::net::UdpAddr& addr);
    static void ResetPerSessionStatics();
    static void DropPeer(int slot, const char* reason);
    static void HandleHello(const NetPacketHeader& hdr, const uint8_t* body, size_t len, const ::engine::net::UdpAddr& from);
    static void HandleWelcome(const uint8_t* body, size_t len);
    static void HandleRoster(const uint8_t* body, size_t len);
    static void HandleReject(const uint8_t* body, size_t len);
    static void HandleGoodbye(const ::engine::net::UdpAddr& from);
    static void HandleState(const NetPacketHeader& hdr, const uint8_t* body, size_t bodyLen, const ::engine::net::UdpAddr& from);
    static void HandleAnimCmd(const NetPacketHeader& hdr, const uint8_t* body, size_t bodyLen, const ::engine::net::UdpAddr& from);
    static void HandlePacket(const uint8_t* buf, int len, const ::engine::net::UdpAddr& from);
    static void NoteEventRingOverflow();
    static void RouteRingEvent(const RingEvent& e);
    static void DrainEventRing();
    static void SendHello();
    static void SendPhase();
    static void ResetPerSessionStatics();

    } // namespace detail
} // namespace net::session
