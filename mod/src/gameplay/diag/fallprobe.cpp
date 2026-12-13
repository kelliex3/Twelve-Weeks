// fallprobe.cpp - the lethal-fall decision (port of tools/ext/fallprobe.c).
//
// The public surface only. Two halves live behind the seam in
// fallprobe-internal.hpp:
//
//   fallprobe-probe.cpp  the mid hooks (die probe, fall controller,
//                        fall-to-ground-die, control-update timer) and the
//                        health apply-damage vtable wrapper.
//   fallprobe-fix.cpp    the fall FIX: the engine's predicted-drop kill
//                        thresholds and the shared G are repointed at our own
//                        values (stock 6.0 m / -10 m/s / G ~5.9 m -> 8.0 m /
//                        -14 m/s / 8.0 m, matching the hard-landing tier).
//
// The probe logging runs through the hook layer's mid hooks; only the landing
// record chooser is unreadable (all its inputs are xmm floats, which a mid
// hook's GP context does not carry).
//
// Switches: t2r-no-fall-fix.txt (all off), t2r-no-fall-sites.txt (the G readers),
// t2r-no-fall-g.txt (the per-frame G set).

#include "gameplay/diag/fallprobe.hpp"
#include "gameplay/diag/fallprobe-internal.hpp"

namespace gameplay::fallprobe {

    namespace {
        int g_installed = 0;
    }

    void Install()
    {
        if (g_installed) return;
        g_installed = 1;
        detail::InstallProbeHooks();
        detail::InstallFallFix();
    }

    void Tick()
    {
        detail::TickFallGravity();
    }

    void Reset()
    {
        detail::ResetFallGravity();
    }

} // namespace gameplay::fallprobe
