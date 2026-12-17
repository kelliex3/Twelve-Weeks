#pragma once

#include "net/match/player/net-player.hpp"

#include <cstdint>
#include <cstring>

// Feature-registry-inspired dispatch for net-replication's receive path
// (modelled on loader/boot.cpp + loader/feature_registration.cpp): a domain
// registers each event type once, and HandleNetEvent asks the registry before
// its remaining switch. Moving an event out of the switch is then a handler
// function + one registration line, with no edit to net-replication.cpp.
namespace net::replication::events {

    // One receive event: everything HandleNetEvent has resolved so far.
    struct Ctx {
        uint8_t        senderSlot = 0;
        uint8_t        type = 0;
        const uint8_t* data = nullptr;
        uint8_t        size = 0;
        uint64_t       ptNow = 0;
        NetPlayer*     sender = nullptr;
    };

    using Handler = void (*)(Ctx& c);

    // Copy a fixed-size pod out of the event payload (bounds-checked).
    template <typename T>
    bool ReadPod(const uint8_t* data, uint8_t size, T& out)
    {
        if (!data || size < sizeof(T)) return false;
        std::memcpy(&out, data, sizeof(T));
        return true;
    }

    // Register one handler for a type. A type is owned once: a later
    // registration for the same type is ignored.
    void Register(uint8_t type, Handler fn, const char* name);

    // Run the handler for c.type when one is registered (true = handled).
    bool Dispatch(Ctx& c);

    // Filled by net-replication-registration.cpp.
    void RegisterAll();

    // Per-domain registration functions (called from RegisterAll).
    void RegisterOwnerEvents();
    void RegisterChatEvents();
    void RegisterPeerTrustEvents();
    void RegisterDownedEvents();
    void RegisterMeleeEvents();
    void RegisterGiftEvents();
    void RegisterDamageEvents();
    void RegisterMiscEvents();
    void RegisterCombatEvents();
    void RegisterSessionEvents();

} // namespace net::replication::events

// Owners shared by the receive-event TUs (defined in net-replication.cpp).
namespace net::replication {

    void HostGrantRespawn(int slot);
    void ApplyRespawnGrant(int slot, uint64_t spawnerSid, int absTeam);
    void ApplyConfirmedDeath(int victimSlot, int killerSlot, uint64_t weaponSID, bool headshot);
    uint32_t NowMs();
    // ext xb_send (MSG_XBOLT): [state][shoulder][shooter][pull]. Defined in net-replication.cpp.
    void SendCrossbowBolt(uint8_t state, int shooter, bool pulledOut);

} // namespace net::replication
