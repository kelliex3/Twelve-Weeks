// ported from tools/ext/netdirect.c

#include "net-direct.hpp"

#include <winsock2.h>
#include <windows.h>

#include "log.hpp"
#include "net-protocol.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/net/socket.hpp"
#include "engine/core/time/perf.hpp"
#include "net/online/session/net-transport.hpp"
#include "net/online/session/net-session.hpp"
#include "net-gui2.hpp"
#include "net/match/player/net-player.hpp"
#include "net-replication.hpp"
#include "net/match/flow/dedicated.hpp"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace net::direct {

    namespace {

        // ext ND_WINDOW_MS / ND_RING and the wire opcodes
        constexpr uint64_t kWindowMs   = 800;
        constexpr int      kRing       = 128;
        constexpr int      kMaxPayload = 120;
        constexpr int      kMaxWire    = 160;
        constexpr uint8_t  kHello      = static_cast<uint8_t>(NetDirectOp::kHello);
        constexpr uint8_t  kAck        = static_cast<uint8_t>(NetDirectOp::kAck);
        constexpr uint8_t  kData       = static_cast<uint8_t>(NetDirectOp::kData);
        constexpr uint8_t  kKindMessage = 1;
        constexpr uint8_t  kKindPing   = 2;
        constexpr uint8_t  kKindPong   = 3;
        constexpr uint8_t  kKindVoice  = 4;   // voice.c voice packet (kind 4 in/out; never gated by voiceOnly)

        // ---- helper wire (release/client/steam/t2r-steam.h) ---------------------
        //   [06]                    client hello
        //   [07]                    helper ack
        //   [05][slot][kind][...]   data; kind 1 [type][payload], 2 [f64 t] ping,
        //                           3 [f64 t] pong, 4 voice
        // The header is naturally 3 bytes (all u8 fields), so the payload starts
        // right after it with no packing pragma.
        struct HelperOp {
            uint8_t op;      // kHello / kAck
        };
        static_assert(sizeof(HelperOp) == 1, "HelperOp layout");

        struct DirectHead {
            uint8_t op;      // kData
            uint8_t slot;    // sender slot
            uint8_t kind;    // kKind*
        };
        static_assert(sizeof(DirectHead) == 3, "DirectHead layout");

        struct PingTime {
            double t;        // kind 2 / 3 payload: the sender's frame clock
        };
        static_assert(sizeof(PingTime) == 8, "PingTime layout");

        struct MessageHead {
            uint8_t type;    // kind 1 payload: the event type that follows
        };
        static_assert(sizeof(MessageHead) == 1, "MessageHead layout");

        // kind 1 payload: the event type then its bytes (at most kMaxPayload).
        struct MessagePayload {
            MessageHead head;
            uint8_t     body[kMaxPayload];
        };

        // One data frame with room for `PayloadCap` payload bytes.
        template <std::size_t PayloadCap>
        struct DirectFrame {
            DirectHead head;
            uint8_t    payload[PayloadCap];
        };
        static_assert(sizeof(DirectFrame<4>) == sizeof(DirectHead) + 4, "DirectFrame layout");

        // ---- dedicated match (commit 5c1f540; tools/ext/dedicated.c rel202, ported as net/match/flow/dedicated.*) ----
        //
        // In a dedicated match the game's relay is the region's matchd, not the Steam helper. The daemon
        // still sends the helpers the slot table (0xF2), so the path opens to the helper's own port for
        // VOICE ONLY when not a Steam-helper match: pings from slot 0 too (slot 0 is a player there),
        // kind-4 voice in and out, no melee copies either way. Voice stays P2P over Steam, never matchd.
        int Dedicated()        // tools/ext/netdirect.c nd_dedicated
        {
            return net::match::dedicated::IsDedicated() ? 1 : 0;
        }

        // ---- voice.c seam: the voice owner is net/audio/vox/voice.*, this is only its transport hook ----
        //
        // kind 4 = a voice packet (any role: the host opens the path too). Upstream voice.c consumes
        // it into per-talker jitter rings; we forward to the registered sink (net::voice::Receive).
        // Nothing here fabricates a voice packet.
        VoiceSink g_voiceSink = nullptr;
        void VoiceReceive(uint32_t src, const uint8_t* b, int n, int path)
        {
            if (g_voiceSink) g_voiceSink(src, b, n, path);
        }

        // t2r-voice.txt next to the exe: `helper=<port>` = the Steam helper's loopback port.
        // Default kDefaultVoiceHelperPort (7777); only 1..65535 accepted; missing file -> default.
        constexpr int kDefaultVoiceHelperPort = 7777;   // voice.c vc_helper_port
        constexpr const char* kVoiceFile = "t2r-voice.txt";
        constexpr const char* kVoiceHelperKey = "helper";
        int VoiceHelperPort()
        {
            int port = kDefaultVoiceHelperPort;
            if (std::FILE* f = engine::exe_side::Open(kVoiceFile, "r")) {
                char ln[512];
                while (std::fgets(ln, sizeof ln, f)) {
                    ln[std::strcspn(ln, "\r\n")] = 0;
                    char* v = std::strchr(ln, '=');
                    if (v) *v++ = 0;
                    if (std::strcmp(ln, kVoiceHelperKey) == 0 && v) {
                        const int pt = std::atoi(v);
                        if (pt > 0 && pt < 65536)
                            port = pt;
                    }
                }
                std::fclose(f);
            }
            return port;
        }

        constexpr uint64_t kOpenMs     = 2000;   // ext: retry the helper every 2 s
        constexpr uint64_t kHelloMs    = 1000;   // ...every 1 s until it answers
        constexpr uint64_t kHelloUpMs  = 5000;   // ...every 5 s while it is up
        constexpr uint64_t kPingMs     = 500;    // direct RTT probe cadence
        constexpr uint64_t kPongFreshMs = 3000;  // a peer needs a recent pong to be used
        constexpr uint64_t kLogMs      = 20000;  // re-log a stable ON decision
        constexpr int      kFlagFrames = 300;    // ~5 s sidecar re-check

        struct DupEntry {
            uint64_t ms = 0;
            uint32_t h = 0;
            uint8_t  slot = 0, type = 0, path = 0, matched = 0;
        };

        struct State {
            int     off = -1, up = 0, delivering = 0;
            int     voiceOnly = 0;   // dedicated match: the helper carries voice only (no melee, slot 0 is a player)
            engine::net::Socket s = engine::net::kInvalid;
            uint64_t nextOpen = 0, nextHello = 0, nextPing = 0;
            float   rtt[kMaxNetPlayers]{};
            uint64_t pongMs[kMaxNetPlayers]{};
            int     use[kMaxNetPlayers]{};
            uint64_t logMs[kMaxNetPlayers]{};
            uint32_t tx[kMaxNetPlayers]{}, rx[kMaxNetPlayers]{}, dup[kMaxNetPlayers]{};
            DupEntry ring[kRing];
            int      ri = 0;
        } g_nd;

        // The melee-critical message ids that ALSO go straight to the peer through the helper
        // (the relay copy still goes out; the receiver keeps the first of the two, see Dup).
        // This is the ext's NdTypeOk set, with the exact opcodes pinned in net-protocol.hpp:
        //   0x6C hit-rel, 0x97/0x98/0x99 dodge swing/res/press, 0x9A hitreact2, 0x9C MEX,
        //   0x4B PSYNC (except its PING/PONG) and 0x9E MV3 (except its PING/PONG).
        // The two mod-native events (PLAYER_MELEE_ATTACK / TAKE_DAMAGE) are the mod's own melee
        // contacts and keep the same low-latency path.
        //
        // PSYNC / MV3 PING / PONG measure the RELAY clock, so sending them over the direct path
        // would corrupt that measurement -- the ext filters them and so do we. This is purely a
        // transport decision: it is independent of net::match::melee_bridge::kEnabled (which
        // gates whether the ported CORES consume these messages). Keeping it unconditional
        // preserves the ext's wire behaviour during the coexistence window.
        constexpr uint8_t kPsyncPing = 4;   // ext PS_OP_PING (tools/ext/paired.h)
        constexpr uint8_t kPsyncPong = 5;   // ext PS_OP_PONG
        constexpr uint8_t kMv3Ping   = 11;  // ext MV3N_OP_PING (tools/ext/mv3_net_core.h)
        constexpr uint8_t kMv3Pong   = 12;  // ext MV3N_OP_PONG

        bool Eligible(uint8_t type, const uint8_t* buf, uint8_t len)
        {
            if (!buf || len < 1 || len > kMaxPayload)
                return false;
            switch (type) {
            case NEVT_PLAYER_MELEE_ATTACK:   // mod-native melee contact
            case NEVT_TAKE_DAMAGE:           // mod-native damage contact
            case NEVT_HIT_REL:               // 0x6C
            case NEVT_DODGE_SWING:           // 0x97
            case NEVT_DODGE_RES:             // 0x98
            case NEVT_DODGE_PRESS:           // 0x99
            case NEVT_HITREACT2:             // 0x9A
            case NEVT_MEX:                   // 0x9C
                return true;
            case NEVT_PSYNC:                 // 0x4B -- the ping/pong measure the relay clock
                return buf[0] != kPsyncPing && buf[0] != kPsyncPong;
            case NEVT_MV3:                   // 0x9E -- same: MV3N PING/PONG stay on the relay
                return buf[0] != kMv3Ping && buf[0] != kMv3Pong;
            default:
                return false;
            }
        }

        uint32_t Hash(uint8_t type, const uint8_t* b, uint8_t len)
        {
            uint32_t h = 2166136261u ^ type;
            for (uint8_t i = 0; i < len; i++)
                h = (h ^ b[i]) * 16777619u;
            return h;
        }

        // 1 = this copy came over the other path within the window (drop it)
        bool Dup(int slot, uint8_t type, const uint8_t* buf, uint8_t len, int path)
        {
            if (slot < 0 || slot >= kMaxNetPlayers)
                return false;
            const uint64_t now = ::engine::frame::Ms();
            const uint32_t h = Hash(type, buf, len);
            for (int k = 0; k < kRing; k++) {
                int i = (g_nd.ri - 1 - k + kRing * 2) % kRing;
                const DupEntry& e = g_nd.ring[i];
                if (!e.ms || now - e.ms > kWindowMs)
                    break;
                if (e.slot == slot && e.type == type && e.h == h
                    && e.path != path && !e.matched) {
                    g_nd.ring[i].matched = 1;
                    g_nd.dup[slot]++;
                    return true;
                }
            }
            const int i = g_nd.ri;
            g_nd.ri = (g_nd.ri + 1) % kRing;
            g_nd.ring[i].ms = now;
            g_nd.ring[i].h = h;
            g_nd.ring[i].slot = static_cast<uint8_t>(slot);
            g_nd.ring[i].type = type;
            g_nd.ring[i].path = static_cast<uint8_t>(path);
            g_nd.ring[i].matched = 0;
            return false;
        }

        bool Use(int slot)
        {
            if (!g_nd.up || slot <= 0 || slot >= kMaxNetPlayers || g_nd.rtt[slot] <= 0.0f)
                return false;
            // ext: g_psRtt[slot] (the psync RTT through the host). The mod does not port the
            // psync RTT table; the per-peer state-packet ping is the closest relay measurement.
            const int ping = NetPlayers::BySlot(slot).PingMs();
            const float rel = ping > 0 ? static_cast<float>(ping) : 0.0f;
            const uint64_t now = ::engine::frame::Ms();
            const bool ok = now - g_nd.pongMs[slot] < kPongFreshMs
                && (rel <= 0.0f || g_nd.rtt[slot] < rel * 0.9f);
            if (ok != (g_nd.use[slot] != 0)
                || (ok && now - g_nd.logMs[slot] > kLogMs)) {
                TO1_LOG("direct melee path slot %d: rtt %.0f vs relay %.0f ms -> %s (sent %u, got %u, relay copies dropped %u)\n",
                    slot, g_nd.rtt[slot], rel, ok ? "ON" : "off",
                    g_nd.tx[slot], g_nd.rx[slot], g_nd.dup[slot]);
                g_nd.use[slot] = ok ? 1 : 0;
                g_nd.logMs[slot] = now;
            }
            return ok;
        }

        void Raw(int dst, uint8_t kind, const void* pl, int plen)
        {
            using Frame = DirectFrame<kMaxWire - sizeof(DirectHead)>;
            Frame f{};
            if (g_nd.s == engine::net::kInvalid || !pl || plen < 0
                || plen > static_cast<int>(sizeof f.payload))
                return;
            f.head = DirectHead{ kData, static_cast<uint8_t>(dst), kind };
            if (plen)
                memcpy(f.payload, pl, static_cast<size_t>(plen));
            engine::net::Send(g_nd.s, &f, static_cast<int>(sizeof f.head) + plen);
        }

        void Open()
        {
            sockaddr_in a{};
            engine::net::UdpAddr to{};
            int vo = 0;
            // not a Steam-helper match (ip != 127.0.0.1 || !port): a server-relay match has nothing,
            // EXCEPT a dedicated match, where voice still goes direct to the helper's own port.
            const bool steamHelper = net::transport::RelayEndpoint(&a) && engine::net::FromNetwork16(a.sin_port) != 0;
            if (!steamHelper) {
                if (!Dedicated() || VoiceHelperPort() <= 0)
                    return;                      // not a Steam-helper match / dedicated voice off
                to.ip = 0x7f000001u;              // 127.0.0.1
                to.port = static_cast<uint16_t>(VoiceHelperPort());
                vo = 1;                          // voice only: no melee either way
            } else {
                to.ip = engine::net::FromNetwork32(a.sin_addr.s_addr);
                to.port = engine::net::FromNetwork16(a.sin_port);
            }
            if (net::EnsureWinsock() != 0)
                return;

            const engine::net::Socket s = engine::net::OpenUdp();
            if (s == engine::net::kInvalid)
                return;
            engine::net::NonBlocking(s);
            if (!engine::net::Connect(s, to)) {
                engine::net::Close(s);
                return;
            }
            g_nd.s = s;
            g_nd.up = 0;
            g_nd.nextHello = 0;
            g_nd.voiceOnly = vo;
            TO1_LOG(vo
                    ? "direct path (dedicated match, voice only): socket to the helper on 127.0.0.1:%u\n"
                    : "direct melee path: socket to the helper on 127.0.0.1:%u\n",
                static_cast<unsigned>(to.port));
        }

        void Close()
        {
            if (g_nd.s != engine::net::kInvalid) {
                engine::net::Close(g_nd.s);
                g_nd.s = engine::net::kInvalid;
            }
            g_nd.up = 0;
            memset(g_nd.rtt, 0, sizeof g_nd.rtt);
            memset(g_nd.pongMs, 0, sizeof g_nd.pongMs);
            memset(g_nd.use, 0, sizeof g_nd.use);
        }

        void HandleDatagram(const uint8_t* b, int n, uint64_t now)
        {
            if (!b || n < static_cast<int>(sizeof(HelperOp)))
                return;
            HelperOp op{};
            memcpy(&op, b, sizeof op);
            if (op.op == kAck) {
                if (!g_nd.up) {
                    g_nd.up = 1;
                    TO1_LOG("direct melee path: helper supports it\n");
                }
                return;
            }
            if (op.op != kData || n < static_cast<int>(sizeof(DirectHead)) + 1)
                return;
            engine::perf::CostScope cost5(engine::perf::kCostApply5);   // msg 5 (direct payload) apply

            DirectHead h{};
            memcpy(&h, b, sizeof h);
            const uint8_t* pay = b + sizeof h;
            const int plen = n - static_cast<int>(sizeof h);
            const int src = h.slot;
            if (src >= kMaxNetPlayers)
                return;   // ext accepts slot 0 too: voice is direct from every role

            if (h.kind == kKindPing && plen >= static_cast<int>(sizeof(PingTime))) {
                Raw(src, kKindPong, pay, sizeof(PingTime));
                return;
            }
            if (h.kind == kKindPong && plen >= static_cast<int>(sizeof(PingTime))) {
                PingTime pt{};
                memcpy(&pt, pay, sizeof pt);
                const double rtt = ::engine::frame::Ms() - pt.t;
                if (rtt > 0.0 && rtt < 3000.0) {
                    g_nd.rtt[src] = g_nd.rtt[src] > 0.0f
                        ? g_nd.rtt[src] * 0.75f + static_cast<float>(rtt) * 0.25f
                        : static_cast<float>(rtt);
                    g_nd.pongMs[src] = now;
                }
                return;
            }
            if (h.kind == kKindVoice && plen > 0) {   // kind 4 voice
                VoiceReceive(static_cast<uint32_t>(src), pay, plen, 1);
                return;
            }
            if (h.kind == kKindMessage && plen >= static_cast<int>(sizeof(MessageHead)) + 1
                && !g_nd.voiceOnly) {   // no melee copies in a voice-only match
                MessageHead mh{};
                memcpy(&mh, pay, sizeof mh);
                const uint8_t type = mh.type;
                const uint8_t len = static_cast<uint8_t>(plen - static_cast<int>(sizeof mh));
                if (!Eligible(type, pay + sizeof mh, len))
                    return;
                g_nd.rx[src]++;
                if (Dup(src, type, pay + sizeof mh, len, 1))
                    return;                      // the relay copy came first
                g_nd.delivering = 1;
                net::replication::HandleNetEvent(static_cast<uint8_t>(src), type, pay + sizeof mh, len);
                g_nd.delivering = 0;
            }
        }

    }

    void Tick()
    {
        const bool present = engine::flag::Present("t2r-no-direct-melee.txt", kFlagFrames);
        const int off = present ? 1 : 0;
        if (off != g_nd.off) {
            g_nd.off = off;
            if (off) {
                Close();
                TO1_LOG("direct melee path OFF (t2r-no-direct-melee.txt)\n");
            }
            else {
                TO1_LOG("direct melee path ON (t2r-no-direct-melee.txt absent)\n");
            }
        }
        if (g_nd.off)
            return;

        const uint64_t now = ::engine::frame::Ms();
        // voice-1124: substate==6 && role != 0 - the host too (voice packets go direct from every
        // player); nd_out (melee) stays client-only. (was role == Client)
        const bool inMatch = net::gui2::InMatch()
            && net::session::Role() != NetRole::None;
        if (!inMatch) {
            if (g_nd.s != engine::net::kInvalid)
                Close();
            return;
        }
        if (g_nd.s == engine::net::kInvalid) {
            if (now < g_nd.nextOpen)
                return;
            g_nd.nextOpen = now + kOpenMs;
            Open();
            if (g_nd.s == engine::net::kInvalid)
                return;
        }
        if (now >= g_nd.nextHello) {
            const uint8_t h = kHello;
            engine::net::Send(g_nd.s, &h, 1);
            g_nd.nextHello = now + (g_nd.up ? kHelloUpMs : kHelloMs);
        }
        if (g_nd.up && now >= g_nd.nextPing) {
            g_nd.nextPing = now + kPingMs;
            const PingTime t{ ::engine::frame::Ms() };
            const int me = net::session::MySlot();
            for (int s = g_nd.voiceOnly ? 0 : 1; s < kMaxNetPlayers; s++)   // slot 0 is a player in a dedicated match
                if (s != me)
                    Raw(s, kKindPing, &t, sizeof t);
        }

        for (int k = 0; k < 64; k++) {
            uint8_t b[700];   // kind-4 voice packets are larger than melee (was 400)
            const int n = engine::net::Recv(g_nd.s, b, static_cast<int>(sizeof b));
            if (n <= 0)
                break;
            HandleDatagram(b, n, now);
        }
    }

    void Reset()
    {
        Close();
        g_nd.nextOpen = 0;
        g_nd.nextHello = 0;
        g_nd.nextPing = 0;
        memset(g_nd.pongMs, 0, sizeof g_nd.pongMs);
        memset(g_nd.tx, 0, sizeof g_nd.tx);
        memset(g_nd.rx, 0, sizeof g_nd.rx);
        memset(g_nd.dup, 0, sizeof g_nd.dup);
        memset(g_nd.ring, 0, sizeof g_nd.ring);
        g_nd.ri = 0;
    }

    void OnSend(uint8_t type, const void* data, uint8_t size, uint8_t targetSlot)
    {
        engine::perf::CostScope cost(engine::perf::kCostLowSend);
        if (!g_nd.up || g_nd.voiceOnly || g_nd.delivering || !data)   // voice-only match: no melee copies
            return;
        if (!Eligible(type, static_cast<const uint8_t*>(data), size))
            return;
        if (net::session::Role() != NetRole::Client)
            return;                              // the host already talks to everybody

        const int me = net::session::MySlot();
        MessagePayload m{};
        m.head.type = type;
        memcpy(m.body, data, size);
        for (int s = 1; s < kMaxNetPlayers; s++) {
            if (targetSlot != kBroadcastSlot && targetSlot != s)
                continue;
            if (s == me || !Use(s))
                continue;
            Raw(s, kKindMessage, &m, sizeof m.head + size);
            g_nd.tx[s]++;
        }
    }

    bool RelayIn(uint8_t senderSlot, uint8_t type, const uint8_t* data, uint8_t size)
    {
        if (!g_nd.up || g_nd.voiceOnly || g_nd.delivering || !data)   // voice-only match: no melee copies
            return false;
        if (!Eligible(type, data, size))
            return false;
        return Dup(senderSlot, type, data, size, 0);
    }

    void SendVoice(uint8_t dst, const uint8_t* pl, int plen)
    {
        constexpr int kVoiceWire = 700;   // voice packets are larger than melee (ext uint8_t m[700])
        using Frame = DirectFrame<kVoiceWire - sizeof(DirectHead)>;
        Frame f{};
        if (g_nd.s == engine::net::kInvalid || !pl || plen < 0
            || plen > static_cast<int>(sizeof f.payload))
            return;
        f.head = DirectHead{ kData, dst, kKindVoice };
        if (plen)
            memcpy(f.payload, pl, static_cast<size_t>(plen));
        engine::net::Send(g_nd.s, &f, static_cast<int>(sizeof f.head) + plen);
    }

    bool VoiceDirectOk(uint8_t slot)
    {
        if (!g_nd.up || g_nd.s == engine::net::kInvalid || slot >= kMaxNetPlayers) return false;
        return g_nd.pongMs[slot] != 0 && ::engine::frame::Ms() - g_nd.pongMs[slot] < kPongFreshMs;
    }

    void SetVoiceSink(VoiceSink sink) { g_voiceSink = sink; }

}
