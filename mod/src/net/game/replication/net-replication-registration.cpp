// net-replication-registration.cpp - where every receive-event domain is
// wired into net::replication::events. net-replication.cpp only runs the
// registry; this file says what is in it (the feature_registration.cpp shape).
//
// Adding a domain: include its registration declaration in the events header
// and add one Register...() line below.

#include "net-replication-events.hpp"
#include "net-replication-internal.hpp"

#include <span>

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

// The per-frame and reset phase lists, in run order (the boot.cpp /
// feature_registration.cpp shape: the list lives here, the owners in TUs).
namespace net::replication::steps {

    std::span<const TickStep> TickSteps()
    {
        static constexpr TickStep kSteps[] = {
            { "shared",       tick::Shared },
            { "local-death",  tick::LocalDeath },
            { "remotes",      tick::Remotes },
            { "gameplay-hud", tick::GameplayAndHud },
            { "controls",     [](float) { tick::Controls(); } },
        };
        return kSteps;
    }

    std::span<const ResetStep> ResetSteps()
    {
        static constexpr ResetStep kSteps[] = {
            { "local-runtime",   reset::LocalRuntime },
            { "gameplay-owners", reset::GameplayOwners },
            { "session-owners",  reset::SessionOwners },
            { "audio-owners",    reset::AudioOwners },
            { "match-authority", reset::MatchAuthority },
        };
        return kSteps;
    }

} // namespace net::replication::steps
