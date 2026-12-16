// net-replication-registration.cpp - where every receive-event domain is
// wired into net::replication::events. net-replication.cpp only runs the
// registry; this file says what is in it (the feature_registration.cpp shape).
//
// Adding a domain: include its registration declaration in the events header
// and add one Register...() line below.

#include "net-replication-events.hpp"

namespace net::replication::events {

    void RegisterAll()
    {
        RegisterOwnerEvents();
        RegisterChatEvents();
        RegisterPeerTrustEvents();
        RegisterDownedEvents();
        RegisterMeleeEvents();
        RegisterGiftEvents();
        RegisterDamageEvents();
        RegisterMiscEvents();
        RegisterCombatEvents();
        RegisterSessionEvents();
    }

} // namespace net::replication::events
