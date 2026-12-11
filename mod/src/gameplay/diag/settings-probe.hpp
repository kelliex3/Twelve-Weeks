#pragma once

#include <cstdint>

// settings_probe.c: ND SettingsControl slot-pool probe (a leak shows as a pool
// whose count rises at every menu world load and never falls) and the settings
// pool fail-soft (a full bucket drops the new setting instead of the int3 at
// exe+1552b4d). Opt-outs: t2r-settings-probe.txt (probe on),
// t2r-no-settings-failsoft.txt. Log "settings probe:" / "settings fail-soft:".
namespace gameplay::settings_probe {

    // Install the fail-soft patch (idempotent; dev builds).
    void Install();
    // Every frame: the 5 s pool report.
    void Tick();
    void Reset();

} // namespace gameplay::settings_probe
