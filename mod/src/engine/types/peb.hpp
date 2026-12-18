#pragma once

#include <winternl.h>
#include "engine/types/process.hpp"

#include <cstddef>
#include <cstdint>

// winternl.h models the PEB (BeingDebugged among its fields). The fields it
// leaves reserved are pinned here as an overlay on that real type - nothing
// here re-declares the PEB itself.
namespace engine::types {

    struct PebDebugFields : EngineObject {
        std::uint8_t  reserved000[0xbc];
        std::uint32_t ntGlobalFlag;   // +0xbc, inside winternl's PEB::Reserved9
    };
    static_assert(offsetof(PebDebugFields, ntGlobalFlag) == 0xbc);
    static_assert(sizeof(PebDebugFields) <= sizeof(PEB), "the overlay stays inside winternl's PEB");

} // namespace engine::types
