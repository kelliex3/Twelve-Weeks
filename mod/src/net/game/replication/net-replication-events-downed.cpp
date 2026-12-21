// net-replication-events-downed.cpp - the downed / revive / reach receive
// events (the downed domain of the net-replication registry split).

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/downed/downed-bridge.hpp"
#include "net/match/player/net-player.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/ui/killfeed/kill-feed-icons.hpp"

namespace net::replication::events {

    namespace {

        void EvtDownedReviveReach(Ctx& c)
        {
            // peertrust: revive must name a valid slot (wire). Team/distance are world
            // checks the bridge owns; we only gate the pure wire shape here.
            if (c.type == static_cast<uint8_t>(NEVT_REVIVE)) {
                if (c.size < 1 || c.data[0] >= kMaxNetPlayers) {
                    if (net::peertrust::Deny(net::peertrust::core::kRevive, c.senderSlot, c.ptNow)) return;
                }
            }
            // peertrust downed_award / revive_award (LOG default): rate-limit award-bearing
            // messages. Deny() is authoritative: DROP => skip this message; LOG => log+accept.
            if (c.type == static_cast<uint8_t>(NEVT_DOWNED) && c.size >= 2 && c.data[0] == 1) {
                static uint64_t lastDown[net::peertrust::core::kSlots]{};
                if (c.senderSlot < net::peertrust::core::kSlots) {
                    if (lastDown[c.senderSlot] && c.ptNow - lastDown[c.senderSlot] < 3000) {
                        if (net::peertrust::Deny(net::peertrust::core::kDownedAward, c.senderSlot, c.ptNow)) return;
                    }
                    lastDown[c.senderSlot] = c.ptNow ? c.ptNow : 1;
                }
            } else if (c.type == static_cast<uint8_t>(NEVT_REVIVE) && c.size >= 1) {
                static uint64_t lastRev[net::peertrust::core::kSlots]{};
                if (c.senderSlot < net::peertrust::core::kSlots) {
                    if (lastRev[c.senderSlot] && c.ptNow - lastRev[c.senderSlot] < 900) {
                        if (net::peertrust::Deny(net::peertrust::core::kReviveAward, c.senderSlot, c.ptNow)) return;
                    }
                    lastRev[c.senderSlot] = c.ptNow ? c.ptNow : 1;
                }
            }
            net::match::downed_bridge::OnEvent(c.senderSlot, c.type, c.data, c.size);
            if (c.type == static_cast<uint8_t>(NEVT_DOWNED) && c.size >= 2 && c.data[0] == 1) {
                net::ui::killfeed::NoteDownBegin(c.senderSlot, c.data[1]);
                // ext ev_down -> cp_note_down(): the victim is the sender, data[1]
                // is the downer. Our own downs clear the struggle / re-arm help.
                net::clan::perk::NoteDown(c.data[1], c.senderSlot);
            }
            else if (c.type == static_cast<uint8_t>(NEVT_DOWNED) && c.size >= 2
                     && c.data[0] == 0 && c.data[1] == 0xFE) {
                net::ui::killfeed::NoteDownEnd(c.senderSlot);
            }
            else if (c.type == static_cast<uint8_t>(NEVT_REVIVE) && c.size >= 1 &&
                     c.data[0] < kMaxNetPlayers) {
                net::ui::killfeed::NoteDownEnd(c.data[0]);
            }
        }

    } // namespace

    void RegisterDownedEvents()
    {
        Register(static_cast<uint8_t>(NEVT_DOWNED), EvtDownedReviveReach, "downed");
        Register(static_cast<uint8_t>(NEVT_REVIVE), EvtDownedReviveReach, "revive");
        Register(static_cast<uint8_t>(NEVT_REACH),  EvtDownedReviveReach, "reach");
    }

} // namespace net::replication::events
