#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Pure core of the build 199..201 in-game chat (tools/ext/chat.c / chat.h). No game
// headers, no Windows: mod/tests/chat_core_test.cpp compiles this file alone.
//
// The ext's peer packet is
//   [u8 ver=1][u8 chan 0 match / 1 team][u16 seq][u16 bytes][bytes of UTF-8 text]
// and is carried on MSG_CHAT 0xC7 (net-protocol.hpp: NEVT_CHAT_C7). The native event
// channel's `size` byte caps one event at 255 bytes, so a line longer than 249 bytes
// is sent as a native v2 fragment group:
//   [u8 ver=2][u8 chan][u16 seq][u16 total bytes][u8 index][u8 count][chunk]
// with a fixed 247-byte chunk. Short lines keep the exact ext v1 layout, so an ext
// client and a native client still understand each other during cutover.

#include "chat-text.hpp"
#include "chat-wire.hpp"
#include "chat-party.hpp"
