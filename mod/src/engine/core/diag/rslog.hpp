#pragma once

#include <cstddef>

// rslog / vislog / vistrace: the "every-logger" for render-settings and level
// calls (port of rslog.c).
//
// Every script / engine native that can change the render settings (tonemap /
// exposure / sun / fog / wetness / snow / wind) is wrapped at its DcValue
// record, so the log names the native, its arguments and the caller that made
// the call. The same wrapper covers the level / streaming / visibility natives
// ("vislog:"), and vislog additionally tracks each level of the loaded level
// set; vistrace logs the camera 10x a second on movement.
//
// Opt-outs: t2r-no-rslog.txt, t2r-no-vislog.txt, t2r-no-vistrace.txt. Release
// builds also need t2r-rsdiag.txt (rsdiag::TrackingOn).
namespace engine::rslog {

    // Once per frame from boot (in a match).
    void Tick(bool inMatch);
    void Reset();

    // The render-settings sources seen in the last 2 s, " native(arg0)[who] xN".
    // RSZ / RSZL append it to their change lines. Empty when rslog is off.
    void RecentSources(char* out, std::size_t cap) noexcept;

} // namespace engine::rslog
