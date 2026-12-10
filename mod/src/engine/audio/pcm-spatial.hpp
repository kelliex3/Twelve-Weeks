#pragma once

#include "sid/sid.hpp"

// 3D placement of our mixer's voices (ext SfxSpatial / SfxLr / MixRangeGain).
// The listener is the game camera; the source is a body or a world position.
namespace engine::pcm {

    struct Placement {
        float gain = 0.0f;   // distance gain, 0..1
        float pan = 0.0f;    // -0.85 left .. +0.85 right
        float dist = 0.0f;   // listener to source, metres
        float pos[3] = {};   // the resolved source position
    };

    // Resolve `ent` (SID("player") = our body, a puppet sid) or `wpos` against the
    // listener. Falls back to the body's last known position, then `wpos`.
    // false = the sound is dropped (no source position and no listener).
    bool ResolvePlacement(StringId64 ent, const float* wpos, Placement& out, const char** why);

    // Short-range gain: full within rnear of OUR body, squared roll-off to silent
    // at rfar (ext MixRangeGain).
    float RangeGain(const float* wp, float rnear, float rfar);

    // Equal-power stereo pair from a base gain, spatial gain and pan (centre =
    // 1.0 on both channels; ext SfxLr).
    void ToStereo(float base, float gain, float pan, float* l, float* r);

} // namespace engine::pcm
