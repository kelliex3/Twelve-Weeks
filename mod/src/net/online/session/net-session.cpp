#include "net/online/session/net-session-internal.hpp"

namespace net::session {

    namespace detail {

    [[maybe_unused]] static const char* PacketTypeName(NetPacketType t)
    {
        switch (t) {
        case NetPacketType::Hello:   return "Hello";
        case NetPacketType::Welcome: return "Welcome";
        case NetPacketType::Reject:  return "Reject";
        case NetPacketType::Roster:  return "Roster";
        case NetPacketType::State:   return "State";
        case NetPacketType::Goodbye: return "Goodbye";
        case NetPacketType::AnimCmd: return "AnimCmd";
        default:                     return "?";
        }
    }

    void NoteDatagram(NetPacketType type, size_t datagram, size_t payloadLen)
    {
        const size_t idx = static_cast<size_t>(type);
        if (idx >= (sizeof(g_mtuWarn) / sizeof(g_mtuWarn[0]))) return;

        MtuWarnState& w = g_mtuWarn[idx];
        if (datagram > w.peak) w.peak = datagram;
        if (datagram <= kPathMtuPayload) return;

        w.over++;
        w.overTotal++;

        const float now = Now();
        if (w.lastLog >= 0.0f && (now - w.lastLog) < kMtuWarnSeconds) return;
        w.lastLog = now;

        TO1_LOG("[NET][WARN] %s packet OVER MTU: %zu B datagram > %zu B "
                "(payload %zu + %d hdr + %d relay); peak %zu B; %u breach%s since last warning. "
                "Sent anyway -- IP will fragment it, which raises effective packet loss.\n",
            PacketTypeName(type), datagram, kPathMtuPayload,
            payloadLen, static_cast<int>(sizeof(NetPacketHeader)),
            transport::DatagramOverhead(), w.peak,
            w.over, (w.over == 1) ? "" : "es");

        w.over = 0;   // peak/overTotal deliberately NOT reset: both are session-wide
    }

    void ReportMtuWarnings()
    {
        for (size_t i = 0; i < (sizeof(g_mtuWarn) / sizeof(g_mtuWarn[0])); i++) {
            const MtuWarnState& w = g_mtuWarn[i];
            if (!w.peak) continue;   // type never sent

            if (w.overTotal) {
                TO1_LOG("[NET][WARN] MTU: %s peaked at %zu B, %zu OVER the %zu B limit "
                        "(%u breach%s this session -- those datagrams were IP-fragmented)\n",
                    PacketTypeName(static_cast<NetPacketType>(i)),
                    w.peak, w.peak - kPathMtuPayload, kPathMtuPayload,
                    w.overTotal, (w.overTotal == 1) ? "" : "es");
            }
            else {
                TO1_LOG("[NET] MTU: %s peaked at %zu B (%zu B headroom under %zu)\n",
                    PacketTypeName(static_cast<NetPacketType>(i)),
                    w.peak, kPathMtuPayload - w.peak, kPathMtuPayload);
            }
        }
    }

    void ResetMtuWarnings()
    {
        for (MtuWarnState& w : g_mtuWarn) w = MtuWarnState{};
    }

    void SendRaw(NetPeer& peer, NetPacketType type, uint8_t senderSlot, uint32_t sequence,
        const void* payload, size_t payloadLen)
    {
        NetPacketHeader hdr{};
        hdr.magic = kNetMagic;
        hdr.version = kProtocolVersion;
        hdr.type = static_cast<uint8_t>(type);
        hdr.senderSlot = senderSlot;
        hdr.sequence = sequence;

        size_t total = sizeof(hdr) + payloadLen;
        if (total > sizeof(g_sendBuf)) return;

        // Track the TRUE datagram size (payload + our header + whatever framing the
        // transport adds) and warn if it crosses the MTU. Advisory only -- never drops.
        NoteDatagram(type, total + static_cast<size_t>(transport::DatagramOverhead()),
                     payloadLen);

        memcpy(g_sendBuf, &hdr, sizeof(hdr));
        if (payloadLen) memcpy(g_sendBuf + sizeof(hdr), payload, payloadLen);

        if (transport::Send(peer.addr, g_sendBuf, static_cast<int>(total)) >= 0) {
            peer.lastSend = Now();
            g_pktOut++;
            g_txBytes += total + static_cast<size_t>(transport::DatagramOverhead());
        }
        else {
            TO1_LOG("[NET] send error: %d\n", transport::LastError());
        }
    }

    void BuildRoster(RosterPayload& out, uint8_t forSlot)
    {
        out = {};
        out.yourSlot = forSlot;
        out.count = kMaxNetPlayers;
        for (int i = 0; i < kMaxNetPlayers; i++) {
            NetPlayer& p = NetPlayers::BySlot(i);
            RosterEntry& e = out.players[i];
            e.slot = static_cast<uint8_t>(i);
            e.active = p.active ? 1 : 0;
            const int t = net::matchmaking::SlotTeam(i);
            e.team = (t >= 0) ? static_cast<uint8_t>(t) : kTeamUnknown;
            strncpy_s(e.name, p.name, _TRUNCATE);
            strncpy_s(e.look, p.look, _TRUNCATE);
        }
    }

    void BroadcastRoster()
    {
        if (g_role != NetRole::Host) return;
        for (int s = 1; s < kMaxNetPlayers; s++) {
            if (!g_peers[s].active) continue;
            RosterPayload r;
            BuildRoster(r, g_peers[s].slot);
            SendRaw(g_peers[s], NetPacketType::Roster, static_cast<uint8_t>(g_mySlot), 0, &r, sizeof(r));
        }
    }

    NetPeer* PeerForAddr(const ::engine::net::UdpAddr& addr)
    {
        for (int s = 0; s < kMaxNetPlayers; s++)
            if (g_peers[s].active && transport::SameAddr(g_peers[s].addr, addr))
                return &g_peers[s];
        return nullptr;
    }

    void ResetPerSessionStatics();
    void LeaveInternal(bool sendGoodbye)
    {
        if (g_role == NetRole::None) return;
        NetAnimDictReset();
        NetAnimResetSessionResiduals();

        if (sendGoodbye && transport::IsOpen()) {
            for (int s = 0; s < kMaxNetPlayers; s++)
                if (g_peers[s].active)
                    SendRaw(g_peers[s], NetPacketType::Goodbye, static_cast<uint8_t>(g_mySlot), 0, nullptr, 0);
        }

        NetPlayers::Reset();
        replication::ResetRuntime();
        transport::Close();

        for (int s = 0; s < kMaxNetPlayers; s++) {
            g_peers[s] = NetPeer{};
            g_peers[s].chan.Reset();
        }
        g_role = NetRole::None;
        g_mySlot = kInvalidSlot;
        g_welcomed = false;
        g_myStateSeq = 0;
        ResetPerSessionStatics();
        if (g_localLookAuto) {
            g_localLook[0] = '\0';
            g_localLookAuto = false;
        }
        ReportMtuWarnings();
        ResetMtuWarnings();
        TO1_LOG("[NET] session closed\n");
    }

    void DropPeer(int slot, const char* reason)
    {
        if (slot <= 0 || slot >= kMaxNetPlayers || !g_peers[slot].active) return;
        TO1_LOG("[NET] dropping peer slot %d (%s)\n", slot, reason);
        g_peers[slot] = NetPeer{};
        g_peers[slot].chan.Reset();
        NetAnimClearSlot(slot);
        NetPlayers::OnPeerDropped(slot);
        BroadcastRoster();
    }

    } // namespace detail

    using namespace detail;

    float Now()
    {
        using namespace std::chrono;
        return duration<float>(steady_clock::now().time_since_epoch()).count();
    }

    bool PeerActive(int slot)
    {
        return slot > 0 && slot < kMaxNetPlayers && g_peers[slot].active;
    }

    float PeerSilence(int slot)
    {
        if (!PeerActive(slot))
            return -1.0f;
        float age = Now() - g_peers[slot].lastRecv;
        return age > 0.0f ? age : 0.0f;
    }

    void DropPeerForReaper(int slot, const char* reason)
    {
        // Same drop path as a timeout / goodbye: clears the peer, the replay bank and
        // the engine's puppet, and rebroadcasts the roster.
        DropPeer(slot, reason ? reason : "ghost roster");
    }

    using namespace detail;

    void HostGame()
    {
        net::session::LeaveInternal(true);

        if (!transport::Open(kNetDefaultPort)) {
            int err = transport::LastError();
            if (err == WSAEADDRINUSE) {
                HUD::SHOW_NOTIFICATION("Port 7777 already in use!", 5.0f);
            }
            else {
                char msg[64];
                sprintf_s(msg, "Bind failed (error %d)", err);
                HUD::SHOW_NOTIFICATION(msg, 5.0f);
            }
            return;
        }

        g_role = NetRole::Host;
        g_mySlot = 0;
        g_welcomed = true;

        net::match::Match& M = net::match::Get();
        M.info = {};
        M.info.map = static_cast<uint8_t>(-1);
        M.source = net::match::Source::DirectIp;

        NetPlayers::Reset();
        NetPlayers::SetupLocal(0, LocalName(), g_localLook);

        TO1_LOG("[NET] HOST READY on port %u\n", kNetDefaultPort);
        HUD::SHOW_NOTIFICATION("Hosting on port 7777 - waiting for players...", 5.0f);
    }

    void JoinGame(const char* hostIP)
    {
        net::session::LeaveInternal(true);

        if (!hostIP || !hostIP[0]) {
            HUD::SHOW_NOTIFICATION("No IP address provided!", 5.0f);
            return;
        }
        ::engine::net::UdpAddr addr;
        if (!transport::MakeAddr(hostIP, kNetDefaultPort, &addr)) {
            TO1_LOG("[NET] invalid IP address: %s\n", hostIP);
            HUD::SHOW_NOTIFICATION("Invalid IP address!", 5.0f);
            return;
        }
        if (!transport::Open(0)) {
            HUD::SHOW_NOTIFICATION("Failed to create socket!", 5.0f);
            return;
        }

        g_role = NetRole::Client;
        g_mySlot = kInvalidSlot;
        g_welcomed = false;
        g_hostAddr = addr;
        g_joinStartTime = Now();

        net::match::Match& M = net::match::Get();
        M.info = {};
        M.info.map = static_cast<uint8_t>(-1);
        M.source = net::match::Source::DirectIp;

        NetPlayers::Reset();

        g_peers[0] = NetPeer{};
        g_peers[0].active = true;
        g_peers[0].slot = 0; // host is always slot 0
        g_peers[0].addr = addr;
        g_peers[0].lastRecv = Now();
        g_peers[0].chan.Reset();

        TO1_LOG("[NET] CLIENT connecting to %s:%u\n", hostIP, kNetDefaultPort);
        SendHello();
        HUD::SHOW_NOTIFICATION("Connecting to host...", 5.0f);
    }

    void HostGameRelay(const char* relayIp, uint16_t relayPort, uint32_t sessionId)
    {
        net::session::LeaveInternal(true);

        if (!transport::OpenRelay(relayIp, relayPort, sessionId, /*mySlot=*/0)) {
            HUD::SHOW_NOTIFICATION("Failed to reach relay!", 5.0f);
            return;
        }

        g_role = NetRole::Host;
        g_mySlot = 0;
        g_welcomed = true;

        NetPlayers::Reset();
        EnsureLocalTeamLook();
        NetPlayers::SetupLocal(0, LocalName(), g_localLook);

        TO1_LOG("[NET] HOST READY via relay (session %u)\n", static_cast<unsigned>(sessionId));
        HUD::SHOW_NOTIFICATION("Hosting via relay - waiting for players...", 5.0f);
    }

    void JoinGameRelay(const char* relayIp, uint16_t relayPort, uint32_t sessionId, uint8_t mySlot)
    {
        net::session::LeaveInternal(true);

        if (!transport::OpenRelay(relayIp, relayPort, sessionId, mySlot)) {
            HUD::SHOW_NOTIFICATION("Failed to reach relay!", 5.0f);
            return;
        }

        ::engine::net::UdpAddr hostAddr = transport::RelayVirtualAddr(0);

        g_role = NetRole::Client;
        g_mySlot = kInvalidSlot;
        g_welcomed = false;
        g_hostAddr = hostAddr;
        g_joinStartTime = Now();

        NetPlayers::Reset();

        g_peers[0] = NetPeer{};
        g_peers[0].active = true;
		g_peers[0].slot = 0; // host is always slot 0
        g_peers[0].addr = hostAddr;
        g_peers[0].lastRecv = Now();
        g_peers[0].chan.Reset();

        TO1_LOG("[NET] CLIENT connecting via relay (session %u, slot %u)\n",
            static_cast<unsigned>(sessionId), static_cast<unsigned>(mySlot));
        EnsureLocalTeamLook();
        SendHello();
        HUD::SHOW_NOTIFICATION("Connecting via relay...", 5.0f);
    }

    void Leave()
    {
        net::match::Get().Reset(net::match::ResetReason::LeaveToMenu);
    }

    void Update()
    {
        if (g_role == NetRole::None) return;
        float now = Now();

        for (int i = 0; i < 1000; i++) {
            ::engine::net::UdpAddr from{};
            int bytes = transport::Recv(g_recvBuf, sizeof(g_recvBuf), &from);
            if (bytes <= 0) break;
            HandlePacket(g_recvBuf, bytes, from);
        }

        DrainEventRing();

        if (g_role == NetRole::Client && !g_welcomed) {
            if (now - g_joinStartTime > kJoinGiveUpSeconds) {
                TO1_LOG("[NET] join timed out\n");
                HUD::SHOW_NOTIFICATION("Could not reach host (timed out)", 5.0f);
                net::match::Get().Reset(net::match::ResetReason::SessionLost);
                return;
            }
            if (now - g_lastHelloTime > kHelloResendSeconds)
                SendHello();
        }

        if (g_role == NetRole::Host) {
            for (int s = 1; s < kMaxNetPlayers; s++)
                if (g_peers[s].active && now - g_peers[s].lastRecv > kNetTimeoutSeconds)
                    DropPeer(s, "timeout");
        }
        else if (g_role == NetRole::Client && g_welcomed) {
            if (now - g_peers[0].lastRecv > kNetTimeoutSeconds) {
                TO1_LOG("[NET] lost connection to host\n");
                HUD::SHOW_NOTIFICATION("Connection to host lost", 5.0f);
                net::match::Get().Reset(net::match::ResetReason::SessionLost);
                return;
            }
        }

        SendPhase();
    }

    bool    IsRunning() { return g_role != NetRole::None; }

    int MenuSubstate()
    {
        if (IsConnected()) return 2;
        if (IsRunning()) return 1;
        return 0;
    }
    bool    IsHost() { return g_role == NetRole::Host; }
    NetRole Role() { return g_role; }
    int     MySlot() { return g_mySlot; }

    bool IsConnected()
    {
        if (g_role == NetRole::Host) {
            for (int s = 1; s < kMaxNetPlayers; s++)
                if (g_peers[s].active) return true;
            return false;
        }
        if (g_role == NetRole::Client)
            return g_welcomed;
        return false;
    }

    const char* LocalName()
    {
        const char* n = net::account::Name();
        return n[0] ? n : "Player";
    }
    void SetLocalName(const char* name)
    {
        if (!name || !name[0]) return;
        if (name != net::account::Name())
            net::account::SetName(name);
        if (NetPlayer* l = NetPlayers::Local()) {
            strncpy_s(l->name, LocalName(), _TRUNCATE);
            if (g_role == NetRole::Host) BroadcastRoster();
        }
        TO1_LOG("[NET] local name = \"%s\"\n", LocalName());
    }

    const char* LocalLook() { return g_localLook; }
    void SetLocalLook(const char* look)
    {
        strncpy_s(g_localLook, look ? look : "", _TRUNCATE);
        g_localLookAuto = false;
        if (NetPlayer* l = NetPlayers::Local()) {
            strncpy_s(l->look, g_localLook, _TRUNCATE);
            if (g_role == NetRole::Host) BroadcastRoster();
        }
        TO1_LOG("[NET] local look = \"%s\"\n", g_localLook[0] ? g_localLook : "(slot default)");
    }

    void EnsureLocalTeamLook()
    {
        if (g_localLook[0]) return;
        int team = net::matchmaking::MyTeam();
        if (team < 0) return;

        strncpy_s(g_localLook, NetPlayers::RandomLookForTeam(team), _TRUNCATE);
        g_localLookAuto = true;
        if (NetPlayer* l = NetPlayers::Local())
            strncpy_s(l->look, g_localLook, _TRUNCATE);
        TO1_LOG("[NET] team look locked in: \"%s\" (team %s)\n",
            g_localLook, MMTeamName(static_cast<uint8_t>(team)));
    }

    void SendEventRaw(uint8_t type, const void* data, uint8_t size, uint8_t targetSlot)
    {
        engine::perf::CostScope cost(engine::perf::kCostSendGate);
        engine::perf::NoteTxBytes(size);   // the one-way detector's tx total
        if (g_role == NetRole::None) return;

        if (size > kMaxEventPayload)
            size = static_cast<uint8_t>(kMaxEventPayload);

        const uint64_t head = g_evtHead.load(std::memory_order_relaxed);
        const uint64_t tail = g_evtTail.load(std::memory_order_acquire);
        if (head - tail >= static_cast<uint64_t>(kEvtRingCap - kEvtRingSlack)) {
            NoteEventRingOverflow();
            return;
        }

        const uint64_t idx = g_evtHead.fetch_add(1, std::memory_order_acq_rel);
        RingEvent& e = g_evtRing[idx % kEvtRingCap];
        e.gen    = g_evtGen.load(std::memory_order_relaxed);
        e.now    = Now();
        e.type   = type;
        e.sender = static_cast<uint8_t>(g_mySlot);
        e.target = targetSlot;
        e.size   = size;
        if (size && data) memcpy(e.data, data, size);
        e.ready.store(1, std::memory_order_release);

        // The direct copy goes out with the relay copy. The receiver's 800 ms dedupe ring
        // keeps only the first of the two; a repeat on the direct path is a real resend.
        net::direct::OnSend(type, data, size, targetSlot);
    }

    void SendEventString(NetEventType type, const char* str, uint8_t targetSlot)
    {
        if (!str) return;
        size_t len = (std::min)(strlen(str) + 1, static_cast<size_t>(200));
        SendEventRaw(static_cast<uint8_t>(type), str, static_cast<uint8_t>(len), targetSlot);
    }

    void PrintStatus()
    {
        TO1_LOG("\n===== NET STATUS =====\n");
        TO1_LOG("role: %s   mySlot: %d   name: \"%s\"   look: \"%s\"\n",
            g_role == NetRole::Host ? "HOST" : g_role == NetRole::Client ? "CLIENT" : "none",
            g_mySlot, LocalName(), g_localLook[0] ? g_localLook : "(default)");
        TO1_LOG("connected: %s   packets in/out: %llu / %llu\n",
            IsConnected() ? "yes" : "no",
            static_cast<unsigned long long>(g_pktIn),
            static_cast<unsigned long long>(g_pktOut));

        float now = Now();
        for (int i = 0; i < kMaxNetPlayers; i++) {
            NetPlayer& p = NetPlayers::BySlot(i);
            if (!p.active) { TO1_LOG("  slot %d: (empty)\n", i); continue; }
            TO1_LOG("  slot %d: \"%s\"%s  npcSid=0x%llX  spawned=%d  hasState=%d  lastPkt=%.2fs  ping=%dms  ptr=0x%llX\n",
                i, p.name, p.isLocal ? " (you)" : "",
                static_cast<unsigned long long>(p.npcSid), p.spawned ? 1 : 0, p.hasState ? 1 : 0,
                p.hasState ? (now - p.lastPacketTime) : -1.0f,
                p.PingMs(),
                static_cast<unsigned long long>(p.Ptr()));
        }
        for (int s = 0; s < kMaxNetPlayers; s++) {
            if (!g_peers[s].active) continue;
            TO1_LOG("  link[%d]: slot %u  lastRecv %.2fs ago  pendingEvents=%zu\n",
                s, g_peers[s].slot, now - g_peers[s].lastRecv, g_peers[s].chan.PendingCount());
        }
        TO1_LOG("======================\n\n");
    }

}