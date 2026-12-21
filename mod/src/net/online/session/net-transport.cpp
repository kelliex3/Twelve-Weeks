#include "engine/core/time/frame.hpp"
#include "engine/core/net/socket.hpp"
#include "net/online/session/net-transport.hpp"
#include "net-debug.hpp"
#include "relay-protocol.h"
#include <windows.h>
#include <cstdio>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

namespace net {

    int EnsureWinsock()
    {
        static bool up = false;
        if (up) return 0;
        WSADATA wsa;
        int r = WSAStartup(MAKEWORD(2, 2), &wsa);
        TO1_LOG("[NET] WSAStartup: %d\n", r);
        if (r != 0) return r;
        up = true;
        return 0;
    }

}

namespace net::transport {

    // The engine address of a winsock endpoint.
    static ::engine::net::UdpAddr ToUdp(const sockaddr_in& a)
    {
        ::engine::net::UdpAddr u{};
        u.ip = ::engine::net::FromNetwork32(a.sin_addr.s_addr);
        u.port = ::engine::net::FromNetwork16(a.sin_port);
        return u;
    }

    static sockaddr_in ToSock(const ::engine::net::UdpAddr& u)
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = ::engine::net::ToNetwork16(u.port);
        a.sin_addr.s_addr = ::engine::net::ToNetwork32(u.ip);
        return a;
    }

    static SOCKET g_sock = INVALID_SOCKET;
    static int    g_lastError = 0;

    static bool        g_relayMode = false;
    static sockaddr_in g_relayAddr{};
    static uint32_t    g_relaySession = 0;
    static uint8_t     g_relaySlot = 0;
    static bool        g_relayRegistered = false;
    static uint64_t    g_relayLastReg = 0;

    static const int      kRelayMaxPayload = RELAY_MAX_PAYLOAD;
    static const uint32_t kVirtBase = 0xFF000000u;
    static const uint16_t kVirtPort = 1;

    static sockaddr_in VirtualAddrForSlot(uint8_t slot)
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_addr.s_addr = ::engine::net::ToNetwork32(kVirtBase | slot);
        a.sin_port = ::engine::net::ToNetwork16(kVirtPort);
        return a;
    }

    static bool SlotForVirtualAddr(const sockaddr_in& a, uint8_t* slot)
    {
        uint32_t h = ::engine::net::FromNetwork32(a.sin_addr.s_addr);
        if ((h & 0xFFFFFF00u) != kVirtBase) return false;
        if (slot) *slot = static_cast<uint8_t>(h & 0xFF);
        return true;
    }

    static void SendRegister()
    {
        RelayRegister reg{};
        reg.type = RELAY_REGISTER;
        reg.sessionId = g_relaySession;
        reg.slot = g_relaySlot;
        ::engine::net::UdpAddr to{};
        to.ip = ::engine::net::FromNetwork32(g_relayAddr.sin_addr.s_addr);
        to.port = ::engine::net::FromNetwork16(g_relayAddr.sin_port);
        (void)::engine::net::SendTo(static_cast<::engine::net::Socket>(g_sock), to, &reg, sizeof(reg));
    }

    static void RelayMaintain()
    {
        uint64_t now = engine::frame::Ms();
        uint64_t interval = g_relayRegistered ? 10000ull : 250ull;
        if (now - g_relayLastReg >= interval) {
            SendRegister();
            g_relayLastReg = now;
        }
    }

    bool Open(uint16_t bindPort)
    {
        if (g_sock != INVALID_SOCKET)
            Close();

        if (int r = net::EnsureWinsock(); r != 0) { g_lastError = r; return false; }

        g_sock = static_cast<SOCKET>(::engine::net::OpenUdp());
        if (g_sock == INVALID_SOCKET) {
            g_lastError = static_cast<int>(::engine::net::LastError());
            TO1_LOG("[NET] socket() error: %d\n", g_lastError);
            return false;
        }

        (void)::engine::net::NonBlocking(static_cast<::engine::net::Socket>(g_sock));

        if (bindPort != 0) {
            if (!::engine::net::Bind(static_cast<::engine::net::Socket>(g_sock),
                    ::engine::net::UdpAddr{ 0, bindPort })) {
                g_lastError = static_cast<int>(::engine::net::LastError());
                TO1_LOG("[NET] bind(%u) error: %d\n", bindPort, g_lastError);
                ::engine::net::Close(static_cast<::engine::net::Socket>(g_sock));
                g_sock = INVALID_SOCKET;
                return false;
            }
        }

        g_lastError = 0;
        return true;
    }

    bool OpenRelay(const char* relayIp, uint16_t relayPort, uint32_t sessionId, uint8_t mySlot)
    {
        if (g_sock != INVALID_SOCKET)
            Close();

        if (int r = net::EnsureWinsock(); r != 0) { g_lastError = r; return false; }

        g_sock = static_cast<SOCKET>(::engine::net::OpenUdp());
        if (g_sock == INVALID_SOCKET) {
            g_lastError = static_cast<int>(::engine::net::LastError());
            TO1_LOG("[NET] socket() error: %d\n", g_lastError);
            return false;
        }

        (void)::engine::net::NonBlocking(static_cast<::engine::net::Socket>(g_sock));

        ::engine::net::UdpAddr relayA{};
        if (!MakeAddr(relayIp, relayPort, &relayA)) {
            TO1_LOG("[NET] relay: bad address %s\n", relayIp ? relayIp : "(null)");
            ::engine::net::Close(static_cast<::engine::net::Socket>(g_sock));
            g_sock = INVALID_SOCKET;
            return false;
        }
        g_relayAddr = ToSock(relayA);

        g_relayMode = true;
        g_relaySession = sessionId;
        g_relaySlot = mySlot;
        g_relayRegistered = false;
        g_relayLastReg = engine::frame::Ms();
        SendRegister();

        g_lastError = 0;
        TO1_LOG("[NET] relay mode: %s:%u session=%u slot=%u\n",
            relayIp, relayPort, sessionId, mySlot);
        return true;
    }

    bool RelayEndpoint(::engine::net::UdpAddr* out_)
    {
        sockaddr_in out_s{};
        sockaddr_in* out = out_ ? &out_s : nullptr;
        if (!out || !g_relayMode)
            return false;
        if (::engine::net::FromNetwork32(g_relayAddr.sin_addr.s_addr) != static_cast<uint32_t>(INADDR_LOOPBACK))
            return false;
        *out = g_relayAddr;
        return true;
    
        if (out_) *out_ = ToUdp(out_s);
}

    void Close()
    {
        if (g_sock != INVALID_SOCKET) {
            ::engine::net::Close(static_cast<::engine::net::Socket>(g_sock));
            g_sock = INVALID_SOCKET;
        }
        g_relayMode = false;
        g_relayRegistered = false;
    }

    bool IsOpen() { return g_sock != INVALID_SOCKET; }

    bool IsRelay() { return g_relayMode; }

    int DatagramOverhead()
    {
        return g_relayMode ? static_cast<int>(sizeof(RelayDataHeader)) : 0;
    }

    ::engine::net::UdpAddr RelayVirtualAddr(uint8_t slot) { return ToUdp(VirtualAddrForSlot(slot)); }

    bool RelaySlotForAddr(const ::engine::net::UdpAddr& a_, uint8_t* slot) {
        const sockaddr_in a = ToSock(a_); return SlotForVirtualAddr(a, slot); }

    int Send(const ::engine::net::UdpAddr& to_, const void* data, int len)
    {
        const sockaddr_in to = ToSock(to_);
        if (g_sock == INVALID_SOCKET) return -1;

        if (g_relayMode) {
            uint8_t slot;
            if (!SlotForVirtualAddr(to, &slot)) return -1;
            if (len < 0 || len > kRelayMaxPayload)  return -1;

            uint8_t pkt[sizeof(RelayDataHeader) + kRelayMaxPayload];
            RelayDataHeader hdr{};
            hdr.type = RELAY_DATA;
            hdr.sessionId = g_relaySession;
            hdr.srcSlot = g_relaySlot;
            hdr.destSlot = slot;
            memcpy(pkt, &hdr, sizeof(hdr));
            if (len) memcpy(pkt + sizeof(hdr), data, static_cast<size_t>(len));

            ::engine::net::UdpAddr relayTo{};
            relayTo.ip = ::engine::net::FromNetwork32(g_relayAddr.sin_addr.s_addr);
            relayTo.port = ::engine::net::FromNetwork16(g_relayAddr.sin_port);
            int sent = ::engine::net::SendTo(static_cast<::engine::net::Socket>(g_sock),
                relayTo, pkt, static_cast<int>(sizeof(hdr) + len));
            if (sent == SOCKET_ERROR) { g_lastError = static_cast<int>(::engine::net::LastError()); return -1; }
            return len;
        }

        int sent = ::engine::net::SendTo(static_cast<::engine::net::Socket>(g_sock), ToUdp(to), static_cast<const char*>(data), len);
        if (sent == SOCKET_ERROR) {
            g_lastError = static_cast<int>(::engine::net::LastError());
            return -1;
        }
        return sent;
    }

    int Recv(void* buf, int cap, ::engine::net::UdpAddr* from_)
    {
        sockaddr_in from_s{};
        sockaddr_in* from = from_ ? &from_s : nullptr;
        if (g_sock == INVALID_SOCKET) return -1;

        if (g_relayMode) {
            RelayMaintain();

            for (;;) {
                sockaddr_in src{};
                int srcLen = sizeof(src);
                uint8_t pkt[sizeof(RelayDataHeader) + kRelayMaxPayload];
                ::engine::net::UdpAddr srcA{};
                int n = ::engine::net::RecvFrom(static_cast<::engine::net::Socket>(g_sock),
                    srcA, pkt, sizeof(pkt));
                src.sin_family = AF_INET;
                src.sin_addr.s_addr = ::engine::net::ToNetwork32(srcA.ip);
                src.sin_port = ::engine::net::ToNetwork16(srcA.port);
                if (n == SOCKET_ERROR) {
                    int err = ::engine::net::LastError();
                    if (err != WSAEWOULDBLOCK) g_lastError = err;
                    return -1;
                }
                if (n < 1) continue;

                uint8_t type = pkt[0];
                if (type == RELAY_REGISTER_ACK) { g_relayRegistered = true; continue; }
                if (type == RELAY_DATA) {
                    if (n < static_cast<int>(sizeof(RelayDataHeader))) continue;
                    RelayDataHeader hdr;
                    memcpy(&hdr, pkt, sizeof(hdr));
                    int payloadLen = n - static_cast<int>(sizeof(hdr));
                    if (payloadLen > cap) payloadLen = cap;
                    if (payloadLen > 0) memcpy(buf, pkt + sizeof(hdr), static_cast<size_t>(payloadLen));
                    if (from) *from = VirtualAddrForSlot(hdr.srcSlot);
                    return payloadLen;
                }
                continue;
            }
        }

        sockaddr_in src{};
        int srcLen = sizeof(src);
        int bytes = recvfrom(g_sock, static_cast<char*>(buf), cap, 0,
            reinterpret_cast<sockaddr*>(&src), &srcLen);
        if (bytes == SOCKET_ERROR) {
            int err = ::engine::net::LastError();
            if (err != WSAEWOULDBLOCK)
                g_lastError = err;
            return -1;
        }
        if (from) *from = src;
        return bytes;
    
        if (from_) *from_ = ToUdp(from_s);
}

    int LastError() { return g_lastError; }

    bool SameAddr(const ::engine::net::UdpAddr& a_, const ::engine::net::UdpAddr& b_)
    {
        const sockaddr_in a = ToSock(a_), b = ToSock(b_);
        return a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port;
    }

    bool MakeAddr(const char* ip, uint16_t port, ::engine::net::UdpAddr* out_)
    {
        sockaddr_in out_s{};
        sockaddr_in* out = out_ ? &out_s : nullptr;
        if (!ip || !out) return false;
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = ::engine::net::ToNetwork16(port);
        addr.sin_addr.s_addr = inet_addr(ip);
        if (addr.sin_addr.s_addr == INADDR_NONE)
            return false;
        *out = addr;
        return true;
    
        if (out_) *out_ = ToUdp(out_s);
}

}