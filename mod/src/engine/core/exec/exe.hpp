#pragma once

#include <cstddef>
#include <cstdint>

// The two module images the mod runs in, and the typed view onto them.
//
//   GameModule()  the GAME executable (the host process). Every engine RVA in
//                 engine/core/addresses.hpp is relative to this.
//   OwnModule()   the MOD's own module (winmm.dll). Our code and statics are
//                 relative to this. Only needed when the same RVA may live in
//                 either image (e.g. a function the mod replaced).
//
// Mixing them up is the classic address bug, so they are named explicitly and
// never abbreviated to "base". Include this instead of a local GetModuleHandle.
namespace engine::exe {

    // The exe's preferred (link-time) image base. Runtime pointers are
    // GameModule() + rva; a legacy image VA subtracts this.
    inline constexpr std::uintptr_t kPreferredImageBase = 0x140000000;

    // The game exe image base (the host process). Stable for the process.
    std::uintptr_t GameModule() noexcept;

    // The mod's own module base (where our code is mapped).
    std::uintptr_t OwnModule() noexcept;

    // Is `p` inside the game image's mapped range? Uses the PE header's real
    // SizeOfImage, so a vtable / code-pointer bound needs no magic constant.
    bool InImage(std::uintptr_t p) noexcept;

    // The game image as a byte pointer (patch / memcmp sites).
    std::uint8_t* Bytes() noexcept;

    // A function at a GAME RVA.
    template <typename Fn>
    Fn Function(std::uintptr_t rva) noexcept
    {
        return reinterpret_cast<Fn>(GameModule() + rva);
    }

    // An object / code location at a GAME RVA.
    template <typename T = std::uint8_t>
    T* At(std::uintptr_t rva) noexcept
    {
        return reinterpret_cast<T*>(GameModule() + rva);
    }

    // One mapped section of the game image.
    struct Section {
        std::uint8_t* base = nullptr;  // section virtual address
        std::size_t   size = 0;        // VirtualSize
    };

    // The section named `name` (e.g. ".rdata"), or an empty Section. The one
    // place a feature asks the PE header about the image layout.
    Section FindSection(const char* name) noexcept;
    // The same for an explicit module image (e.g. OwnModule()).
    Section FindSection(const char* name, std::uintptr_t module) noexcept;

} // namespace engine::exe
