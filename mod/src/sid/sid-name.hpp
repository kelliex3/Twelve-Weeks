#pragma once

#include "sid/sid.hpp"

#include <cstddef>

// Reverse lookup for a raw SID hash: the registered name when the database
// knows it, and a clearly prefixed placeholder when it does not. This is for
// diagnostics and readable call sites - a runtime name still resolves to a
// runtime hash, so it does not change how a native is dispatched.
namespace engine::sid {

    // The registered name of `id`, or nullptr when the database is unavailable
    // or does not know it.
    const char* Name(StringId64 id);

    // Name(id), or "<unknown sid 0x...>" written into buf. Never null.
    const char* NameOrUnknown(StringId64 id, char* buf, std::size_t cap);

} // namespace engine::sid
