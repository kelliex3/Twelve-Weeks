#pragma once

// Shared seam of the net-player split TUs (registry helpers). Not part of the
// public net-player.hpp.

#include "net/match/player/net-player.hpp"
#include "net/match/flow/match.hpp"

namespace net::match::npdetail {

    inline NetPlayer* Players() { return net::match::Get().players; }
    inline void EnsureInit() { net::match::Get().EnsurePlayersInit(); }

} // namespace net::match::npdetail
