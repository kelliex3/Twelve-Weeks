// net-replication-events-chat.cpp - chat receive events (the chat domain of
// the net-replication registry split).

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/chat/chat.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>

namespace net::replication::events {

    namespace {

        void EvtChat(Ctx& c)
        {
            char msg[201] = {};
            memcpy(msg, c.data, (std::min<size_t>)(c.size, 200));
            TO1_LOG("[CHAT] %s: %s\n", c.sender ? c.sender->name : "?", msg);
        }

        void EvtChatC7(Ctx& c)
        {
            // Build 199..201 in-game chat. The legacy NEVT_CHAT (0x01) string log
            // stays untouched; chat's own packet is validated in its core.
            net::chat::NotePeer(c.senderSlot, c.data, c.size);
        }

    } // namespace

    void RegisterChatEvents()
    {
        Register(static_cast<uint8_t>(NEVT_CHAT),    EvtChat,   "chat");
        Register(static_cast<uint8_t>(NEVT_CHAT_C7), EvtChatC7, "chat_c7");
    }

} // namespace net::replication::events
