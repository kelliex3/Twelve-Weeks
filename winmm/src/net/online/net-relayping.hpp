#pragma once

#include <cstdint>
#include "net-matchmaker-protocol.hpp"

namespace net::relayping {

    void Tick();
    void Fill(uint16_t out[MM_MAX_RELAYS]);

    // Real round trip to the match server of the running relay session, in ms (median of the last probes); -1 = no sample
    // (not in a relay session, or no answer yet). Measured off the game thread, so the frame rate does not add to it.
    int MatchServerPingMs();

}