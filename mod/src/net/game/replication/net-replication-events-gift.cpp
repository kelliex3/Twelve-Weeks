// net-replication-events-gift.cpp - the gift receive events (the gift domain
// of the net-replication registry split).

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/items/gift.hpp"
#include "net/match/player/net-player.hpp"

namespace net::replication::events {

    namespace {

        // Crafter gift stock / give / ACK. The bridge yields entirely while the
        // legacy ext owns the same three bytes.
        void EvtGift(Ctx& c)
        {
            // peertrust wire/sk_gift: basic shape; gift semantics are owner-validated.
            if (c.size < 1) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }
            // sk_gift (LOG): a gift should come from a teammate (ext trust model).
            if ((c.type == static_cast<uint8_t>(NEVT_GIFT) || c.type == static_cast<uint8_t>(NEVT_GIFT_ACK))
                    && !NetPlayers::SlotIsFriendly(static_cast<int>(c.senderSlot))) {
                net::peertrust::Deny(net::peertrust::core::kSkGift, c.senderSlot, c.ptNow);
                // log-only default: fall through
            }
            net::gift::OnEvent(c.senderSlot, c.type, c.data, c.size);
        }

    } // namespace

    void RegisterGiftEvents()
    {
        Register(static_cast<uint8_t>(NEVT_GIFT_STOCK), EvtGift, "gift_stock");
        Register(static_cast<uint8_t>(NEVT_GIFT),       EvtGift, "gift");
        Register(static_cast<uint8_t>(NEVT_GIFT_ACK),   EvtGift, "gift_ack");
    }

} // namespace net::replication::events
