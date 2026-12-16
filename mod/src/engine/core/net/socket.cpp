#include "engine/core/net/socket.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>

namespace engine::net {

    Socket OpenUdp() noexcept
    {
        return static_cast<Socket>(::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP));
    }

    bool Connect(Socket s, const UdpAddr& to) noexcept
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = ::htons(to.port);
        a.sin_addr.s_addr = ::htonl(to.ip);
        return ::connect(static_cast<SOCKET>(s), reinterpret_cast<sockaddr*>(&a), sizeof a) == 0;
    }

    bool NonBlocking(Socket s) noexcept
    {
        unsigned long nb = 1;
        return ::ioctlsocket(static_cast<SOCKET>(s), FIONBIO, &nb) == 0;
    }

    int Send(Socket s, const void* b, int n) noexcept
    {
        return ::send(static_cast<SOCKET>(s), static_cast<const char*>(b), n, 0);
    }

    void Close(Socket s) noexcept
    {
        if (s != kInvalid)
            ::closesocket(static_cast<SOCKET>(s));
    }

} // namespace engine::net
