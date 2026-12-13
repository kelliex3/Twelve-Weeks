#pragma once

#include <cstddef>
#include <cstdint>

// Which module image a code pointer belongs to, and how to name it.
//
// Both address spaces the mod runs in (the game exe and our own winmm.dll) are
// asked about by the same question - "which module contains this pointer?" -
// so it lives here instead of one copy per diagnostics file. Containment is
// exact (the module's real mapped range), never a lower-bound guess.
namespace engine::module {

    // The image containing an address. kGame / kOwn are the two the mod runs
    // in (engine::exe); kOther is any other loaded module.
    enum class Owner { kNone, kGame, kOwn, kOther };

    // Which image contains `address`.
    Owner Which(std::uintptr_t address) noexcept;

    // Base address of the module containing `address`, or 0.
    std::uintptr_t Of(std::uintptr_t address) noexcept;

    // Base file name of `module` (no directory), NUL-terminated in out.
    bool Name(std::uintptr_t module, char* out, std::size_t cap) noexcept;

    // "name+offset" for any address; raw hex when no module contains it.
    // snprintf semantics: returns the length it would have written.
    int Describe(std::uintptr_t address, char* out, std::size_t cap) noexcept;

} // namespace engine::module
