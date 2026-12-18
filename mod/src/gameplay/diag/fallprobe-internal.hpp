#pragma once

#include "gameplay/diag/fallprobe.hpp"

#include <cstddef>
#include <cstdint>
#include "engine/types/settings.hpp"

// The seam inside fallprobe: the fall-fix half (fallprobe-fix.cpp, the kill
// thresholds and the G rewrite) and the logging half (fallprobe-probe.cpp, the
// mid hooks and the health vtable wrapper). fallprobe.cpp is only the public
// surface. Nothing here is exported past fallprobe.hpp.

namespace gameplay::fallprobe::detail {

    // The code cave the kill thresholds are repointed at. The engine reads these
    // through rip-relative operands, so the layout is fixed (one float per field,
    // the speed as a 4-float vector):
    //   +0x00 dieMin   the predicted-drop kill distance
    //   +0x04 speed    the fast-fall kill speed (x4)
    //   +0x14 lethalH  the +0x278 fall-height compare
    //   +0x18 g        the shared G readers

    // The engine tuning block lives in engine/types/settings.hpp.
    using engine::types::LethalFallTuning;

    // The cave, once the fall-fix half has allocated it (nullptr before).
    LethalFallTuning* FallTuning() noexcept;

    // The two halves of Install().
    void InstallProbeHooks();
    void InstallFallFix();

    // The G readers' per-frame rewrite and its reset.
    void TickFallGravity();
    void ResetFallGravity();

} // namespace gameplay::fallprobe::detail
