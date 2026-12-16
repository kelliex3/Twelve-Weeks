#pragma once

// The shared vocabulary of the chat core: the line / packet limits and the
// channels. The rules live in chat-text.hpp, chat-wire.hpp and chat-party.hpp.

#include <cstddef>
#include <cstdint>

namespace net::chat::core {


    constexpr size_t   kMaxChars      = 200;
    constexpr size_t   kLineBytes     = 420;
    constexpr uint8_t  kPacketVer     = 1;
    constexpr uint8_t  kFragmentVer   = 2;
    constexpr size_t   kMaxEventBytes = 255;
    constexpr size_t   kFragmentCap   = kMaxEventBytes - 8;
    constexpr size_t   kMaxPeers      = 8;
    constexpr size_t   kSeenPerPeer   = 24;
    constexpr size_t   kMaxFragments  = 8;
    constexpr size_t   kMaxLines      = 20;

    enum Channel : uint8_t {
        kMatch = 0,
        kTeam  = 1,
        kParty = 2,
        kLobby = 3,
    };

} // namespace net::chat::core
