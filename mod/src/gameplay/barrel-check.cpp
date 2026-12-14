// barrel-check.cpp - the barrel check's public surface (the globals the
// registry and the debug page set) and its per-frame entry.
//
// The work is split: barrel-check-barrel.cpp (the line of fire) and
// barrel-check-reticle.cpp (the reticle override it drives).

#include "barrel-check.hpp"

#include "barrel-check-internal.hpp"

namespace gameplay::barrelcheck {

    bool g_enabled  = true;
    bool g_drawDebug = false;

    float g_rHandVOffset = 0.07f;
    float g_rHandHOffset = 0.00f;

    void Tick()
    {
        detail::BarrelTick();
    }

} // namespace gameplay::barrelcheck
