#pragma once

#include <cstdint>

// The socket seam: the UDP transport the voice helper talks over. The WinAPI is
// the only implementation; features ask here instead of calling it themselves.
namespace engine::net {

    using Socket = std::uintptr_t;
    inline constexpr Socket kInvalid = ~Socket{ 0 };

    // A UDP endpoint (IPv4, host byte order).
    struct UdpAddr {
        std::uint32_t ip = 0;
        std::uint16_t port = 0;
    };

    // Network-byte-order fields (WinAPI addresses) -> host order. These live with
    // the socket seam, not in math: byte order is a transport concept and only this
    // seam sees the WinAPI.
    std::uint16_t FromNetwork16(std::uint16_t v) noexcept;
    std::uint16_t ToNetwork16(std::uint16_t v) noexcept;
    std::uint32_t ToNetwork32(std::uint32_t v) noexcept;
    std::uint32_t FromNetwork32(std::uint32_t v) noexcept;

    Socket OpenUdp() noexcept;
    bool   Bind(Socket s, const UdpAddr& to) noexcept;
    bool   Connect(Socket s, const UdpAddr& to) noexcept;
    // TCP: open, start a non-blocking connect, then wait for it.
    Socket OpenTcp() noexcept;
    bool   ConnectStart(Socket s, const UdpAddr& to) noexcept;  // true = connected at once
    bool   WaitConnect(Socket s, int ms) noexcept;              // true = connected
    int    SendTcp(Socket s, const void* b, int n) noexcept;
    int    RecvTcp(Socket s, void* b, int n) noexcept;
    bool   NonBlocking(Socket s) noexcept;
    int    Send(Socket s, const void* b, int n) noexcept;
    int    SendTo(Socket s, const UdpAddr& to, const void* b, int n) noexcept;
    int    RecvFrom(Socket s, UdpAddr& from, void* b, int n) noexcept;
    int    Recv(Socket s, void* b, int n) noexcept;
    void   Close(Socket s) noexcept;

    // The last socket error, and the "would block" test (WSAGetLastError /
    // WSAEWOULDBLOCK stay inside the seam).
    std::uint32_t LastError() noexcept;
    void          SetLastError(std::uint32_t e) noexcept;
    bool          WouldBlock(std::uint32_t e) noexcept;

    // The ws2_32 export by name (diagnostics need the originals to wrap).
    void* Proc(const char* name) noexcept;

} // namespace engine::net
