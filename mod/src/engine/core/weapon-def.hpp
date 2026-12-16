#pragma once

// Sanctioned weapon-definition lookup used by peertrust (pstow_def). Wraps the
// exe's def resolver (addresses::kWeaponDefLookup) and the ext's readability
// gate: a def is acceptable only when the resolver returns a readable pointer
// covering the probed def header (0x160 bytes), matching tools/ext/t2r-ext.c.

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"

#include <cstdint>

namespace engine::weapon_def {

    // Resolve a weapon def by SID. nullptr when the id has no readable definition.
    inline const void* Resolve(std::uint64_t sid) noexcept
    {
        if (sid == 0) return nullptr;
        using Fn = void* (*)(std::uint64_t);
        const auto fn = ::engine::exe::Function<Fn>(::engine::addresses::kWeaponDefLookup);
        void* def = fn ? fn(sid) : nullptr;
        if (!def) return nullptr;
        if (!::engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(def),
                                     ::engine::addresses::kWeaponDefProbeBytes))
            return nullptr;
        return def;
    }

    inline bool Exists(std::uint64_t sid) noexcept { return Resolve(sid) != nullptr; }

} // namespace engine::weapon_def
