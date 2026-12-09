#pragma once

#include <cstdint>

// sub_diag.c: subtitle diagnostics (subtitles vanished instead of fading).
// Inline hooks on the engine's Subtitles::Clear / ClearUniqueId / Show log who
// removes what with the return address and the displayed slot fields, plus a
// raw dump of the two displayed slots. Opt-in: t2r-sub-diag.txt next to the exe
// (nothing is patched in normal play). Log "sub diag:".
namespace gameplay::sub_diag {

    // Install the hooks (idempotent; no-op unless the sidecar exists).
    void Install();
    // Per frame: the queue / slot dump.
    void Tick();
    void Reset();

} // namespace gameplay::sub_diag
