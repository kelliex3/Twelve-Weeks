#include "net/online/session/net-session-internal.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "net/game/smooth/host-bw-core.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace net::session::detail {

    void HandleHello(const NetPacketHeader& hdr, const uint8_t* body, size_t len,
        const ::engine::net::UdpAddr& from)
    {
        if (g_role != NetRole::Host) return;
        float now = Now();

        if (NetPeer* peer = PeerForAddr(from)) {
            peer->lastRecv = now;
            NetAnimTxReset();
            NetPlayers::BySlot(peer->slot).hasSequence = false;
            RosterPayload r;
            BuildRoster(r, peer->slot);
            SendRaw(*peer, NetPacketType::Welcome, static_cast<uint8_t>(g_mySlot), 0, &r, sizeof(r));
            return;
        }

        if (hdr.version != kProtocolVersion) {
            NetPeer tmp{}; tmp.addr = from;
            RejectPayload rj{ static_cast<uint8_t>(NetRejectReason::VersionMismatch), kProtocolVersion };
            SendRaw(tmp, NetPacketType::Reject, static_cast<uint8_t>(g_mySlot), 0, &rj, sizeof(rj));
            TO1_LOG("[NET] rejected join: version %u != %u\n", hdr.version, kProtocolVersion);
            return;
        }

        int slot = -1;
        if (net::transport::IsRelay()) {
            uint8_t rslot = 0;
            if (net::transport::RelaySlotForAddr(from, &rslot) &&
                rslot >= 1 && rslot < kMaxNetPlayers && !g_peers[rslot].active)
                slot = static_cast<int>(rslot);
        } else {
            for (int s = 1; s < kMaxNetPlayers; s++)
                if (!g_peers[s].active) { slot = s; break; }
        }

        if (slot < 0) {
            NetPeer tmp{}; tmp.addr = from;
            RejectPayload rj{ static_cast<uint8_t>(NetRejectReason::ServerFull), kProtocolVersion };
            SendRaw(tmp, NetPacketType::Reject, static_cast<uint8_t>(g_mySlot), 0, &rj, sizeof(rj));
            TO1_LOG("[NET] rejected join: session full\n");
            return;
        }

        HelloPayload hello{};
        if (len >= sizeof(HelloPayload)) memcpy(&hello, body, sizeof(HelloPayload));
        hello.name[kNetNameLen - 1] = 0;
        hello.look[kNetLookLen - 1] = 0;
        if (!hello.name[0]) sprintf_s(hello.name, "Player %d", slot + 1);
        if (!hello.look[0]) strncpy_s(hello.look, NetPlayers::DefaultLook(slot), _TRUNCATE);

        NetPeer& peer = g_peers[slot];
        peer = NetPeer{};
        peer.active = true;
        peer.slot = static_cast<uint8_t>(slot);
        peer.addr = from;
        peer.lastRecv = now;
        peer.chan.Reset();

        NetPlayer& p = NetPlayers::BySlot(slot);
        p.active = true;
        p.isLocal = false;
        strncpy_s(p.name, hello.name, _TRUNCATE);
        strncpy_s(p.look, hello.look, _TRUNCATE);
        p.team = net::matchmaking::SlotTeam(slot);
        p.ResetRuntime();

        TO1_LOG("[NET] \"%s\" joined as slot %d\n", p.name, slot);
        HUD::SHOW_NOTIFICATION((std::string(p.name) + " connected!").c_str(), 5.0f);

        RosterPayload r;
        BuildRoster(r, static_cast<uint8_t>(slot));
        SendRaw(peer, NetPacketType::Welcome, static_cast<uint8_t>(g_mySlot), 0, &r, sizeof(r));
        BroadcastRoster();
        NetAnimTxReset();
        net::match::medkits::ResyncTo(slot);   // the newcomer gets the host's kit cycles
    }
    void HandleWelcome(const uint8_t* body, size_t len)
    {
        if (g_role != NetRole::Client || len < sizeof(RosterPayload)) return;
        RosterPayload r;
        memcpy(&r, body, sizeof(r));

        bool firstWelcome = !g_welcomed;
        g_mySlot = r.yourSlot;
        g_welcomed = true;
        g_peers[0].lastRecv = Now();
        NetPlayers::ApplyRoster(r, g_mySlot);

        if (firstWelcome) {
            TO1_LOG("[NET] connected, assigned slot %d\n", g_mySlot);
            char msg[64];
            sprintf_s(msg, "Connected! You are player %d", g_mySlot + 1);
            HUD::SHOW_NOTIFICATION(msg, 5.0f);
        }
    }
    void HandleRoster(const uint8_t* body, size_t len)
    {
        if (g_role != NetRole::Client || len < sizeof(RosterPayload)) return;
        RosterPayload r;
        memcpy(&r, body, sizeof(r));
        NetPlayers::ApplyRoster(r, g_mySlot);
        const int nowActive = NetPlayers::ActiveCount();
        if (nowActive > s_rosterActive) NetAnimTxReset();
        s_rosterActive = nowActive;
    }
    void HandleReject(const uint8_t* body, size_t len)
    {
        if (g_role != NetRole::Client) return;
        NetRejectReason reason = NetRejectReason::ServerFull;
        if (len >= 1) reason = static_cast<NetRejectReason>(body[0]);

        const char* msg = (reason == NetRejectReason::VersionMismatch)
            ? "Join rejected: version mismatch (update both sides)"
            : "Join rejected: session is full";
        TO1_LOG("[NET] %s\n", msg);
        HUD::SHOW_NOTIFICATION(msg, 6.0f);
        net::match::Get().Reset(net::match::ResetReason::SessionLost);
    }
    void HandleGoodbye(const ::engine::net::UdpAddr& from)
    {
        if (g_role == NetRole::Host) {
            if (NetPeer* peer = PeerForAddr(from))
                DropPeer(peer->slot, "goodbye");
        }
        else if (g_role == NetRole::Client) {
            if (transport::SameAddr(from, g_hostAddr)) {
                HUD::SHOW_NOTIFICATION("Host ended the session", 5.0f);
                net::match::Get().Reset(net::match::ResetReason::SessionLost);
            }
        }
    }
    void HandleState(const NetPacketHeader& hdr, const uint8_t* body, size_t bodyLen,
        const ::engine::net::UdpAddr& from)
    {
        constexpr size_t kFixedPart = offsetof(PlayerNetState, eventBuf);
        if (bodyLen < kFixedPart) return;

        float now = Now();
        NetEventChannel* linkChan = nullptr;
        NetPeer* originPeer = nullptr;

        if (g_role == NetRole::Host) {
            originPeer = PeerForAddr(from);
            if (!originPeer) return;
            if (hdr.senderSlot != originPeer->slot) return;
            originPeer->lastRecv = now;
            linkChan = &originPeer->chan;
        }
        else {
            if (!transport::SameAddr(from, g_hostAddr)) return;
            if (!g_welcomed) return;
            if (hdr.senderSlot >= kMaxNetPlayers || hdr.senderSlot == g_mySlot) return;
            g_peers[0].lastRecv = now;
            linkChan = &g_peers[0].chan;
        }

        static PlayerNetState st;
        memset(&st, 0, kFixedPart);
        size_t copyLen = (std::min)(bodyLen, sizeof(PlayerNetState));
        memcpy(&st, body, copyLen);

        if (kFixedPart + st.eventBytes != bodyLen)
            st.eventBytes = 0;

        NetPlayer& p = NetPlayers::BySlot(hdr.senderSlot);

        // dedicated match: matchd's carrier State (marker body or a repeated sequence) is
        // not a real player pose. Drop the body before the puppet/row/team path (and do not
        // mark a free slot active), but keep reading its event block below (that is how a
        // lone player receives server events).
        const bool carrierSkip = net::match::dedicated::CarrierSkip(hdr.senderSlot, st.posX, st.posY, st.posZ, hdr.sequence);
        if (!carrierSkip && !p.active && !p.isLocal)
            p.active = true;

        if (!carrierSkip) {
            p.PushState(st, hdr.sequence, now);
            net::match::dedicated::NoteAccepted(hdr.senderSlot, hdr.sequence);

            // netsmooth: stamp this state on the sender's timeline. The AnimCmd (msg 7) packet
            // carries the matching sender clock; either packet may arrive first and the core
            // pairs them by sequence.
            net::netsmooth::bridge::OnState(hdr.senderSlot, hdr.sequence, &st.posX, &st.rotX);
        }

        if (st.eventBytes > 0 && linkChan) {
            linkChan->ReadBlock(st.eventBuf, st.eventBytes,
                [&](uint8_t type, uint8_t sender, uint8_t target, const uint8_t* data, uint8_t sz)
                {
                    bool forMe = (target == kBroadcastSlot) ||
                        (target == static_cast<uint8_t>(g_mySlot));
                    // netdirect: drop the relayed copy when the direct one already delivered
                    // it here. Host forwarding below still happens: other peers may not have
                    // a direct path and still need the relay copy.
                    if (forMe && !net::direct::RelayIn(sender, type, data, sz))
                        replication::HandleNetEvent(sender, type, data, sz);

                    if (g_role == NetRole::Host) {
                        for (int s = 1; s < kMaxNetPlayers; s++) {
                            NetPeer& pr = g_peers[s];
                            if (!pr.active) continue;
                            if (originPeer && pr.slot == originPeer->slot) continue;
                            if (target != kBroadcastSlot && target != pr.slot) continue;
                            pr.chan.Queue(type, sender, target, data, sz, now);
                        }
                    }
                });
        }
    }
    void HandleAnimCmd(const NetPacketHeader& hdr, const uint8_t* body, size_t bodyLen,
        const ::engine::net::UdpAddr& from)
    {
        if (bodyLen < offsetof(AnimCmdPayload, data)) return;

        // same origin checks the State path uses
        if (g_role == NetRole::Host) {
            NetPeer* originPeer = PeerForAddr(from);
            if (!originPeer) return;
            if (hdr.senderSlot != originPeer->slot) return;
        }
        else {
            if (!transport::SameAddr(from, g_hostAddr)) return;
            if (!g_welcomed) return;
            if (hdr.senderSlot >= kMaxNetPlayers || hdr.senderSlot == g_mySlot) return;
        }

        if (!NetAnimRxIngest(hdr.senderSlot, hdr.sequence)) return;

        uint16_t bits;  uint32_t skelId;  uint8_t epoch;
        memcpy(&bits,   body + offsetof(AnimCmdPayload, bits),      sizeof(bits));
        memcpy(&skelId, body + offsetof(AnimCmdPayload, skelId),    sizeof(skelId));
        memcpy(&epoch,  body + offsetof(AnimCmdPayload, dictEpoch), sizeof(epoch));
        uint32_t sendMs = 0;
        memcpy(&sendMs, body + offsetof(AnimCmdPayload, sendMs),    sizeof(sendMs));
        if (bits == 0 || bits > (uint32_t)kMaxAnimCmdBytes * 8u) return;
        if (NetAnimCmdWireSize(bits) != bodyLen) return;        // truncated / malformed

        // netsmooth: sendMs is the sender's engine::frame::Ms() & 0xffffffff. Rebase +
        // 15.625 ms dequantisation happen in the core (ext PaRecvHook -> NsRebase/NsDequant).
        net::netsmooth::bridge::OnAnim(hdr.senderSlot, hdr.sequence, sendMs);

        NetSetRemoteAnimCmds(hdr.senderSlot, body + offsetof(AnimCmdPayload, data), bits, skelId, epoch, sendMs);

        if (g_role == NetRole::Host) {
            // Host upload budget (ext hostbw.h), default OFF.
            static net::netsmooth::hostbw::State g_hbw;
            static bool g_hbwInit = false;
            if (!g_hbwInit) {
                g_hbwInit = true;
                bool on = false;
                double kb = 600.0;
                if (engine::flag::Present("t2r-host-bw.txt")) {
                    on = true;
                    if (FILE* f = engine::exe_side::Open("t2r-host-bw.txt", "r")) {
                        char ln[64]{};
                        if (std::fgets(ln, sizeof ln, f)) {
                            const double v = std::atof(ln);
                            if (v >= 1.0) kb = v;
                        }
                        std::fclose(f);
                    }
                } else if (const char* e = std::getenv("T2R_HOST_BW");
                           e && *e && std::atof(e) >= 50.0) {
                    on = true;
                    kb = std::atof(e);
                }
                net::netsmooth::hostbw::Init(g_hbw, on, kb);
                if (on) TO1_LOG("[NET] host upload budget on: %.0f KB/s\n", kb);
            }
            const uint64_t nowMs = engine::frame::Ms();
            for (int s = 1; s < kMaxNetPlayers; ++s) {
                if (s == hdr.senderSlot) continue;
                if (!g_peers[s].active) continue;
                float dist = -1.0f;
                const NetPlayer& rs = NetPlayers::BySlot(hdr.senderSlot);
                const NetPlayer& rd = NetPlayers::BySlot(s);
                if (rs.hasState && rd.hasState) {
                    const float dx = rs.stateNew.posX - rd.stateNew.posX;
                    const float dy = rs.stateNew.posY - rd.stateNew.posY;
                    const float dz = rs.stateNew.posZ - rd.stateNew.posZ;
                    dist = ::engine::math::Length3(dx, dy, dz);
                }
                if (!net::netsmooth::hostbw::Msg7(g_hbw, static_cast<double>(nowMs),
                        hdr.senderSlot, s, dist,
                        static_cast<uint32_t>(bodyLen + sizeof(NetPacketHeader)),
                        g_txBytes))
                    continue;
                SendRaw(g_peers[s], NetPacketType::AnimCmd, hdr.senderSlot, hdr.sequence, body, bodyLen);
            }
        }
    }
    void HandlePacket(const uint8_t* buf, int len, const ::engine::net::UdpAddr& from)
    {
        if (len < static_cast<int>(sizeof(NetPacketHeader))) return;
        NetPacketHeader hdr;
        memcpy(&hdr, buf, sizeof(hdr));
        if (hdr.magic != kNetMagic) return;
        g_pktIn++;

        const uint8_t* body = buf + sizeof(hdr);
        size_t bodyLen = static_cast<size_t>(len) - sizeof(hdr);

        switch (static_cast<NetPacketType>(hdr.type)) {
        case NetPacketType::Hello:   HandleHello(hdr, body, bodyLen, from); break;
        case NetPacketType::Welcome: HandleWelcome(body, bodyLen); break;
        case NetPacketType::Roster:  HandleRoster(body, bodyLen); break;
        case NetPacketType::Reject:  HandleReject(body, bodyLen); break;
        case NetPacketType::State:   HandleState(hdr, body, bodyLen, from); break;
        case NetPacketType::AnimCmd: HandleAnimCmd(hdr, body, bodyLen, from); break;
        case NetPacketType::Goodbye: HandleGoodbye(from); break;
        default: break;
        }
    }

} // namespace net::session::detail
