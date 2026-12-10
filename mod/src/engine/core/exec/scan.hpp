#pragma once

#include <cstdint>
#include <vector>

// Rel32 call-site discovery in the game's executable pages: the shared
// replacement for ext-era hardcoded site RVAs. One implementation for every
// hook owner that needs "every place that calls this function".
namespace engine::scan {

    // Every E8 (call) / E9 (jmp) rel32 in the game's executable image pages
    // whose target is `fn`, sorted and deduped. Empty when `fn` is null.
    std::vector<std::uint8_t*> CallSites(std::uint8_t* fn);

} // namespace engine::scan
