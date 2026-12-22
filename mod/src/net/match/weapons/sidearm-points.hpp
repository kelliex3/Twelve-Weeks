#pragma once

#include <cstdint>

// The attach-point resolver swap (ext pist_resolve / BsMap): the engine asks for
// a holster point by name and we answer with the point this look really has
// (its own sidearm point, the thigh pouch, the Seraphite back holster or the
// worn-bag stow points) when that point is present on the body.
//
// The ext installed an asm thunk because the resolver is a leaf. Here a
// SafetyHook mid-hook rewrites the requested SID argument instead: the original
// resolver still runs and writes the index, so no register has to be preserved
// by a C detour.
namespace net::match::weapons::sidearm_points {

    bool Install();

    // Re-assert the swapped locators in one body's attach table (ext
    // PistPatchTable). Call from the main thread's armour pass.
    void PatchTable(int idx, const void* attachTable, int look);

    // Diagnostic name of a sidearm point / holster part (ext PistGunName /
    // PistSecondNameX), or nullptr for an unknown SID.
    const char* PointName(std::uint64_t sid);

}
