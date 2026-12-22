#pragma once

#include "net/protocol/net-protocol.hpp"
#include <cstdint>

namespace net::match::explosives2013 {

    inline constexpr uint8_t kMsgBlastRes = NEVT_BLASTRES; // victim -> thrower, 5 bytes

    void QueueLauncher(const float pos[3], uint8_t thrower);
    void Tick();
    void OnEvent(uint8_t senderSlot, const uint8_t* data, uint8_t size);

    // A peer's own bomb burst point (MSG_BOMB_BURST / the hit-rel burst body):
    // queued like a local burst so the blast and fire rules run from it.
    void NoteRemoteBurst(uint8_t slot, const float pos[3], uint64_t projectileSid);
    void Reset();

} // namespace net::match::explosives2013
