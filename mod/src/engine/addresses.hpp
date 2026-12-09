#pragma once

#include <cstdint>

// One registry for every raw exe address the mod's engine layer knows.
//
// Feature code must not spell an RVA itself: resolve it here (or through a
// wrapper in engine/ that does), so a game update or a re-derivation touches
// one file instead of every feature. Each entry names what the address is and
// which wrapper owns it.
//
// RVAs are relative to the shipped tlou-ii.exe (image base 0x140000000,
// build 1.6.10721). Every consumer still validates the bytes it reads before
// calling through them (engine::ptr::Readable); an address here is a hint,
// never a guarantee.

namespace engine::addresses {

    // ---- object / draw control (engine/object.cpp) ------------------------------------
    inline constexpr std::uintptr_t kDrawControlMeshIndex  = 0x1482160;  // (dc, sid) -> mesh index
    inline constexpr std::uintptr_t kDrawControlMeshHidden = 0x1483960;  // (dc, idx, -1) -> hidden
    inline constexpr std::uintptr_t kDrawControlHideMesh   = 0x1482a30;  // (dc, sid, -1, 0)
    inline constexpr std::uintptr_t kDrawControlShowMesh   = 0x1488380;  // (dc, sid, -1, 0)

    // ---- throwable spawn chain (engine/spawn.cpp; ext throwtest.c) ----------------------
    inline constexpr std::uintptr_t kSpawnThrowable       = 0x654cd0;   // DC throw-projectile wrapper
    inline constexpr std::uintptr_t kCastThrowable        = 0x11c7070;  // spawned object -> projectile
    inline constexpr std::uintptr_t kSetThrowableVelocity = 0x11c8b00;  // (projectile, velocity)

} // namespace engine::addresses
