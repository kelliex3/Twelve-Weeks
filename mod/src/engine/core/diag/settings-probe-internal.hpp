#pragma once

#include <cstdint>

#include <windows.h>

// Shared between the settings-probe split translation units: the install / tick
// entry points each half exposes, and the one note the NewSetting guard leaves
// for the fail-soft line. Not public: settings-probe.hpp is the surface.

namespace gameplay::settings_probe::detail {

    // Fail-soft: redirect AllocSetting's assert block (settings-failsoft.cpp).
    void InstallFailSoft();
    void TickFailSoft();

    // NewSetting bucket guard (settings-guard.cpp).
    void InstallGuard();

    // The last NewSetting that returned no setting (the fail-soft, or the
    // engine's own null path): the guard hook notes it, the fail-soft line reports it.
    inline volatile LONG     g_nullSettings = 0;
    inline volatile uint64_t g_nullRa = 0;
    inline volatile uint64_t g_nullVal = 0;
    inline volatile uint64_t g_nullPrio = 0;

} // namespace gameplay::settings_probe::detail
