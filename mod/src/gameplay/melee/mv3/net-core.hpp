// Ported verbatim from tools/ext/mv3_net_core.h (melee-v3 bubble session + rollback
// netcode, the engine-free part). Kept header-only with the ext's static functions and
// pinned contract names (the ext includes this in mv3_net.c and tools/mv3/nettest.c); the
// namespace is the only change. Every engine contact is through the Mv3nIo callbacks, so
// the module stays inert until a bridge supplies them. Wire id NEVT_MV3 = 0x9E is reserved
// in net-protocol.hpp. Pads / animation / FX / camera and the ext cutover stay gated.
#pragma once

// This umbrella is the only include point: the parts below are ordered
// fragments of one namespace, not standalone headers.
#include "net-core-types.hpp"
#include "net-core-sync.hpp"
#include "net-core-link.hpp"
#include "net-core-recv.hpp"
#include "net-core-tick.hpp"
