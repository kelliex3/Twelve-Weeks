#include "engine/core/net/socket.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>

namespace engine::net {

    std::uint16_t FromNetwork16(std::uint16_t v) noexcept
    {
        return ::ntohs(v);
    }

    std::uint16_t ToNetwork16(std::uint16_t v) noexcept { return ::htons(v); }
    std::uint32_t ToNetwork32(std::uint32_t v) noexcept { return ::htonl(v); }
    std::uint32_t LastError() noexcept
    {
        return static_cast<std::uint32_t>(::WSAGetLastError());
    }

    void SetLastError(std::uint32_t e) noexcept
    {
        ::WSASetLastError(static_cast<int>(e));
    }

    void* Proc(const char* name) noexcept
    {
        if (!name) return nullptr;
        HMODULE ws = ::GetModuleHandleA("ws2_32.dll");
        return ws ? reinterpret_cast<void*>(::GetProcAddress(ws, name)) : nullptr;
    }

    bool WouldBlock(std::uint32_t e) noexcept
    {
        return e == static_cast<std::uint32_t>(WSAEWOULDBLOCK);
    }

    bool Bind(Socket s, const UdpAddr& to) noexcept
    {
        if (s == kInvalid) return false;
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = ::htons(to.port);
        a.sin_addr.s_addr = ::htonl(to.ip);
        return ::bind(static_cast<SOCKET>(s), reinterpret_cast<sockaddr*>(&a), sizeof a) == 0;
    }

    int SendTo(Socket s, const UdpAddr& to, const void* b, int n) noexcept
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = ::htons(to.port);
        a.sin_addr.s_addr = ::htonl(to.ip);
        return ::sendto(static_cast<SOCKET>(s), static_cast<const char*>(b), n, 0,
            reinterpret_cast<const sockaddr*>(&a), sizeof a);
    }

    int RecvFrom(Socket s, UdpAddr& from, void* b, int n) noexcept
    {
        sockaddr_in a{};
        int len = sizeof a;
        const int r = ::recvfrom(static_cast<SOCKET>(s), static_cast<char*>(b), n, 0,
            reinterpret_cast<sockaddr*>(&a), &len);
        from.ip = ::ntohl(a.sin_addr.s_addr);
        from.port = ::ntohs(a.sin_port);
        return r;
    }

    Socket OpenTcp() noexcept
    {
        return static_cast<Socket>(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    }

    bool ConnectStart(Socket s, const UdpAddr& to) noexcept
    {
        if (s == kInvalid) return false;
        u_long nb = 1;
        ::ioctlsocket(static_cast<SOCKET>(s), FIONBIO, &nb);
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = ::htons(to.port);
        a.sin_addr.s_addr = to.ip;
        return ::connect(static_cast<SOCKET>(s),
                   reinterpret_cast<const sockaddr*>(&a), sizeof a) == 0;
    }

    bool WaitConnect(Socket s, int ms) noexcept
    {
        const SOCKET h = static_cast<SOCKET>(s);
        fd_set wr, er;
        FD_ZERO(&wr); FD_SET(h, &wr);
        FD_ZERO(&er); FD_SET(h, &er);
        timeval tv{ ms / 1000, (ms % 1000) * 1000 };
        const int n = ::select(0, nullptr, &wr, &er, &tv);
        if (n > 0 && FD_ISSET(h, &wr)) {
            int err = 1, len = sizeof err;
            return ::getsockopt(h, SOL_SOCKET, SO_ERROR,
                       reinterpret_cast<char*>(&err), &len) == 0 && err == 0;
        }
        return false;
    }

    int SendTcp(Socket s, const void* b, int n) noexcept
    {
        return ::send(static_cast<SOCKET>(s), static_cast<const char*>(b), n, 0);
    }

    int RecvTcp(Socket s, void* b, int n) noexcept
    {
        return ::recv(static_cast<SOCKET>(s), static_cast<char*>(b), n, 0);
    }

    std::uint32_t FromNetwork32(std::uint32_t v) noexcept
    {
        return ::ntohl(v);
    }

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

    int Recv(Socket s, void* b, int n) noexcept
    {
        return ::recv(static_cast<SOCKET>(s), static_cast<char*>(b), n, 0);
    }

    void Close(Socket s) noexcept
    {
        if (s != kInvalid)
            ::closesocket(static_cast<SOCKET>(s));
    }

} // namespace engine::net
