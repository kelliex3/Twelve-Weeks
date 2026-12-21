#pragma once

#include "engine/core/exec/patterns.hpp"

#include <cstdint>
#include <vector>

// Rel32 call-site discovery in the game's executable pages: the shared
// replacement for ext-era hardcoded site RVAs. One implementation for every
// hook owner that needs "every place that calls this function".
namespace engine::scan {

    // Every E8 (call) / E9 (jmp) rel32 in the game's executable image pages
    // whose target is `fn`, sorted and deduped. Empty when `fn` is null.
    std::vector<std::uint8_t*> CallSites(std::uint8_t* fn);

    // Does `pat` match at exactly `at`? The pinned-RVA check (the address is
    // known); it never scans. Use it instead of local memcmp arrays.
    bool Pinned(const Patterns::Pattern& pat, std::uintptr_t at);

    // The UNIQUE match of `pat` in the game image, or nullptr (none / not unique).
    std::uint8_t* Unique(const Patterns::Pattern& pat);

    // The target of the rel32 operand at `at + rel32Offset` (0 when unreadable).
    std::uintptr_t Rel32Target(std::uintptr_t at, std::size_t rel32Offset) noexcept;

    // Does the rel32 operand at `at + rel32Offset` resolve to `target`?
    // (The next instruction is at `at + rel32Offset + 4`.) One named home for
    // call-site displacement checks.
    bool Rel32Targets(std::uintptr_t at, std::size_t rel32Offset, std::uintptr_t target);

} // namespace engine::scan
