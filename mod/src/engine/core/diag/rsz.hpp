#pragma once

#include <cstdint>
#include "sid/sid.hpp"

// RSZ: the SP sandbox's lighting / weather zone tracker (from immersion.c).
//
// Every 250 ms in a match it reads the renderer's live render settings at the
// camera with `get-render-setting-value-float`: "RSZ" when a value changed and
// "RSZFULL" every 5 s. Same keys and line format as the SP reference, so an MP
// run can be diffed against it at the same camera positions.
//
// Opt-out t2r-no-rsz.txt. Release builds also need t2r-rsdiag.txt
// (rsdiag::TrackingOn); rslog, RSZL and rsdump share the same gate.
namespace engine::rsz {

    // Once per frame from boot (in a match).
    void Tick(bool inMatch);
    void Reset();

    // The camera position the tracker last sampled. False until it has one.
    // rslog stamps its call lines with it so a settings change and a camera
    // position can be lined up in the log.
    bool Camera(Vector3& out) noexcept;

    // The RSZ key name whose SID is `sid`, or nullptr. rslog names a setting
    // argument with it when the engine's SID database does not know the hash.
    const char* KeyName(std::uint64_t sid) noexcept;

} // namespace engine::rsz
