#pragma once

#include <cstdint>

// The game executable: the one module every engine address is relative to.
//
// The RVAs themselves live in engine/core/addresses.hpp. This is only the base
// and the typed view onto it, so no feature re-implements
// GetModuleHandleW(nullptr) + a cast. Include this instead of a local Base().
namespace engine::exe {

    // The game exe image base (the host process). Stable for the process.
    std::uintptr_t Base() noexcept;

    // The same base as a byte pointer (patch / memcmp sites).
    std::uint8_t* Bytes() noexcept;

    // A function at an exe RVA.
    template <typename Fn>
    Fn Function(std::uintptr_t rva) noexcept
    {
        return reinterpret_cast<Fn>(Base() + rva);
    }

    // An object / code location at an exe RVA.
    template <typename T = std::uint8_t>
    T* At(std::uintptr_t rva) noexcept
    {
        return reinterpret_cast<T*>(Base() + rva);
    }

} // namespace engine::exe
