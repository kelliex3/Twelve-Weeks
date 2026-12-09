#pragma once

#include <cstdint>

// crashguard.c: fail-soft recovery for engine crash sites that read a freed /
// not-built object. When one of the exact guarded instructions faults
// (access violation, or one int3 assert), the engine does what it already does
// for a missing object (a getter returns 0 / -1, the relocator skips the slot,
// the history ring keeps its "no record" mark) and the game goes on.
//
// Sites are found by their bytes (the 201 RVA first, else a unique .text
// search), recoveries are counted per site and logged (the first 6 per site with
// registers, the rest summed). Opt-out t2r-no-crash-guard.txt.
namespace gameplay::crashguard {

    // Find / arm the sites and register the vectored exception handler (once).
    void Install();
    // The summed recovery lines of the sites past their first 6.
    void Tick();
    void Reset();

} // namespace gameplay::crashguard
