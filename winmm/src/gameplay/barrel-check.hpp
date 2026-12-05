#pragma once

#include <cstdint>

namespace gameplay::barrelcheck {

    extern bool g_enabled;
    extern bool g_drawDebug;
    extern float g_rHandVOffset;
    extern float g_rHandHOffset;
    extern float g_bodyPull;
    extern bool g_headRay;
    extern float g_headSlack;

    void Tick();

    bool ShotBlocked();

    void LatchProjectile(uintptr_t process);

    // fromProjectile: the impact comes from a projectile (arrow, bolt), not a bullet fired this frame.
    bool ImpactBlocked(uintptr_t bulletArgs, bool fromProjectile = false);

    // hk_Shot: a local shot left the weapon (bow / crossbow release included); records the blocked state at that moment.
    void NoteLocalRelease();

    void NotifyDeniedImpact();
}
