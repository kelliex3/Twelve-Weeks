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
    std::uint32_t FromNetwork32(std::uint32_t v) noexcept;

    Socket OpenUdp() noexcept;
    bool   Connect(Socket s, const UdpAddr& to) noexcept;
    bool   NonBlocking(Socket s) noexcept;
    int    Send(Socket s, const void* b, int n) noexcept;
    int    Recv(Socket s, void* b, int n) noexcept;
    void   Close(Socket s) noexcept;

} // namespace engine::net
