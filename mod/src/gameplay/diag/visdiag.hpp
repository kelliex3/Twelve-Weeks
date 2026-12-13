#pragma once

#include <cstdint>

// visdiag.c: visibility diagnostics - which of the things that decide whether a
// body is drawn flips when a character flickers / vanishes. Every frame in a
// match, for our body and every puppet, the process, root position (a jump >
// 0.75 m in one frame, NaN, or the world origin), the pelvis height over the
// root (a collapsed pose) and the paired-move context are compared, and every
// change is logged with that context.
//
// The ext's draw-control / mesh-entry internals need engine offsets that have no
// owner in this checkout; the identity / position / pose / context signals are
// native here. The file is split into visdiag.cpp (change log, pose pop, public
// API), visdiag-torso.cpp (the torso keep pass) and visdiag-visor.cpp (the
// broken-helmet visor hide).
// t2r-no-visdiag.txt next to the exe = off. Log "visdiag:" (at most 4000 lines).
namespace gameplay::visdiag {

    bool On() noexcept;

    // One body's state, as read this frame.
    struct Body {
        uint64_t h = 0;
        uint64_t proc = 0;
        float    pos[3] = {};
        float    pelvisOverRoot = 0.0f;   // < 0 = no pelvis locator
        int      dc48 = -1;              // the draw control's visibility byte (+0x48), -1 = none
        int      meshVis = -1, meshN = 0; // visible mesh instances of the draw control, -1 = none
        int      coatVis = -1;            // visible meshes of both coat props, -1 = not applicable
        float    coatDist = -1.0f;        // nearest coat prop from the body, < 0 = unknown
        int      coatFar = -1;           // coatDist > 1.5 m (the coat left the body), -1 unknown
        int      hid = 0;                // hidden by our hide-object-for-one-frame this/last frame
        void*    hideRA = nullptr;       // the calling address of that hide
        uint32_t ctx = 0;
        int      valid = 0;
    };

    // who: -1 = our own body, 0..7 = puppet slot.
    bool ReadBody(int who, Body* out) noexcept;

    // The paired-move context bits (ext vd_ctx): 0 psync, 4 downed, 5 dying,
    // 7 ctxdown hands. Bits whose owner is absent here stay 0.
    uint32_t CtxBits(int who) noexcept;

    // hide-object-for-one-frame: records that our own code hid `h` this frame
    // (caller's return address) and dispatches the DC native. HiddenByUs() then
    // answers for the current and previous frame so the torso keeper can skip
    // pieces we hid ourselves.
    void HideObjectForOneFrame(uint64_t h) noexcept;
    bool HiddenByUs(uint64_t h, void** ra = nullptr) noexcept;

    // The broken-helmet visor hide (ext vz_*): when a producer marks a body's
    // visor broken via SetVisorBroken, the helmet's visor draw index count is
    // zeroed so nothing is drawn; restored when whole again. Off by default,
    // t2r-visor-hide.txt next to the exe turns it on.
    void SetVisorBroken(int who, bool on) noexcept;

    void Tick();
    void Reset();

} // namespace gameplay::visdiag
