// chat-worker.cpp - the chat's daemon worker: one UDP request at a time to the
// social daemon, with the request / reply records.
//
// Part of the chat port. Split from chat.cpp; the shared state is in
// chat-internal.hpp.

#include "net/chat/chat-internal.hpp"

#include "net/online/daemon/daemon-rpc.hpp"
#include "net-protocol.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>

#include <cstring>

namespace net::chat::detail {

    // The daemon request / reply: [u16 length][u8 op][body]. `length` counts
    // the op and the body.
#pragma pack(push, 1)
    struct DaemonFrame {
        std::uint16_t len;
        std::uint8_t  op;
        std::uint8_t  body[sizeof(Job::req)];
    };
    struct DaemonReply {
        std::uint16_t len;
        std::uint8_t  op;
        std::uint8_t  body[1];
    };
#pragma pack(pop)

    DWORD WINAPI Worker(LPVOID)
    {
        Job job = g_job;
        int result = 3;
        sockaddr_in a{};
        if (net::daemon::Addr(&a)) {
            DaemonFrame frame{};
            const int n = job.n + 1;
            frame.len = static_cast<std::uint16_t>(n);
            frame.op = static_cast<std::uint8_t>(NetDaemonOp::kFriendsRequest);
            std::memcpy(frame.body, job.req, static_cast<size_t>(job.n));
            alignas(2) char repRaw[kReplyCap + 16];
            int sent = 0;
            const int got = net::daemon::Rpc(a, reinterpret_cast<char*>(&frame), n + 2, repRaw,
                static_cast<int>(sizeof repRaw) - 1, 2500, 3000, 3000, &sent);
            auto* rep = reinterpret_cast<DaemonReply*>(repRaw);
            if (sent) result = 2;
            const int len = got >= 3 ? static_cast<int>(rep->len) : 0;
            if (len >= 2 && got >= len + 2
                && rep->op == static_cast<uint8_t>(NetDaemonOp::kFriendsReply)
                && static_cast<size_t>(len - 1) < kReplyCap) {
                std::memcpy(g_reply, rep->body, static_cast<size_t>(len) - 1);
                g_replyLen.store(len - 1);
                result = 1;
            }
        }
        g_have.store(result);
        g_busy.store(0);
        return 0;
    }

} // namespace net::chat::detail
