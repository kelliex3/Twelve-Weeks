#pragma once

#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>

// Ported from tools/ext/t2r-ext.c (AnimateFrom / AnimateAt / AnimLen / AllocEntryBad).
// The animation primitives every ported feature needs on a body or a prop, kept out of
// the net layer so engine-side features share them:
//
//   AnimateFrom  the ext's animate_ recipe with a blend-in and a start phase (the plain
//                ANIMATION::ANIMATE has neither, so a puppet clip always snapped to 0).
//                The script array the engine's #%alloc-array hands back is written
//                directly (entry 0 = key 28, blend seconds; entry 1 = key 58, phase 0..1).
//   AnimateAt    the CUSTOMIZE stage pose recipe: blend, ap-reference BoundFrame and
//                hold. The engine copies the frame during animate_, so a small rotating
//                set of aligned frames is enough (entry 0 = 28, 1 = 10, 2 = 32).
//   Len          get-animation-duration decoded to a float; 0 = the clip is unknown on
//                that body / not loaded (the ext's gate for "can this clip play here?").
//   AllocEntryBad  a script-array entry the allocator just returned sits in the same arena
//                as its header; anything within 1 MB of the header is trusted without the
//                (cold, slow) writability probe the ext measured stalling frames.

namespace engine::anim {

    // animate_ with a blend-in (seconds) and a start phase (0..1). ~0ULL on failure (no
    // array / bad entries / no native). ext AnimateFrom.
    uint64_t AnimateFrom(StringId64 entity, const char* anim, float blend, float phase);

    // AnimateFrom with an already-hashed clip SID (no name round-trip).
    uint64_t AnimateFromSid(StringId64 entity, StringId64 animSid, float blend, float phase);

    // animate_ with an ap-reference BoundFrame and a hold flag (ext czs_pose_play).
    // `ap7` is pos xyz + quat xyzw in world space; ~0ULL on failure.
    uint64_t AnimateAt(StringId64 entity, const char* anim, float blend, const float ap7[7]);

    // get-animation-duration(entity, clip) as a float. 0 when the call failed or the
    // duration is outside the plausible 0.2..30 s band (the ext's exact gate).
    float Len(StringId64 entity, const char* clip);

    // Is a script-array entry unusable? Entries within 1 MB of `hdr` are trusted (the
    // ext's perf workaround); farther ones get the full writability probe.
    bool AllocEntryBad(const void* hdr, const void* entry, size_t n);

    // Native seam for ext `psync_dur`: a clip's duration in seconds on `entity`
    // (Len with a looser caller-applied band). 0 = unknown.
    float Duration(StringId64 entity, const char* clip);


    // ---- faithful psync locator math (tools/ext/paired.c) -----------------------------
    bool PsLocOk(const float l[8]) noexcept;
    void PsCompose(const float a[8], const float b[8], float out[8]) noexcept; // ps_compose
    void PsInverse(const float a[8], float out[8]) noexcept;                   // ps_inverse
    void PsAp8(const float ap7[7], float out[8]) noexcept;                     // ps_ap8
    float Uc4Yaw(const float loc8[8]) noexcept;                                // uc4_yaw (deg)
    float Uc4Wrap(float deg) noexcept;                                         // uc4_wrap
    // `psync_expected` native root-channel read. `sid` clip, `phase`, identity-ap `bf`.
    bool PsyncExpected(uint64_t ent, uint64_t sid, float phase, float out[8]) noexcept;
    // `psync_offset`: half `sid` align at phase 0 for identity ap.
    bool PsyncOffset(uint64_t ent, uint64_t sid, float out[8]) noexcept;

    // Native seam for ext `psync_pair_end`: evaluate the authored paired root
    // path of `att` + `vic` at phase `ph` (0..1, `gun` uses the gun-execution
    // tracks) with ap `ap7`, writing `out[2][8]`. Returns a bitmask: bit 0 =
    // attacker endpoint filled, bit 1 = victim. 0 = the engine cannot evaluate
    // root motion in this checkout (pair shift then falls back to the plain
    // gate); callers must NOT fabricate endpoints.
    int PairEnd(const float ap7[7], StringId64 att, StringId64 vic, float ph,
                int gun, float out[2][8]);

}
