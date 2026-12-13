#pragma once

#include <cstdint>

#include "gameplay/diag/visdiag.hpp"

// Shared between the visdiag TUs. The public surface is visdiag.hpp; this is
// the private seam: the body slot model and the two engine-writing passes.
namespace gameplay::visdiag {

    // The ext's vd_ctx bits (visdiag.c). CtxBits sets only the ones with an
    // owner in this port; all are named so masks read as intent.
    enum CtxBit : uint32_t {
        kCtxPsync       = 1u << 0,   // paired sync running
        kCtxGx          = 1u << 1,   // gx role window
        kCtxSpecialExec = 1u << 2,   // special execution
        kCtxExecDowned  = 1u << 3,   // execution while downed
        kCtxDowned      = 1u << 4,   // downed
        kCtxDying       = 1u << 5,   // dying
        kCtxBusySlot    = 1u << 6,   // psync busy slot
        kCtxPaired      = 1u << 7,   // ctxdown hands / paired
    };
    inline constexpr uint32_t kCtxAny = 0xff;                 // any context bit
    inline constexpr uint32_t kCtxCollapse = kCtxAny & ~kCtxDying;  // the ext's collapse hint mask

    namespace detail {

        // Bodies: slots 0..7 then us at kUs (the ext's T2R_MAX_PEERS then T2R_US).
        inline constexpr int kSlots = 8;
        inline constexpr int kUs = kSlots;
        inline constexpr int kBodies = kSlots + 1;

        inline int BodyIndex(int who) { return who < 0 ? kUs : who; }
        inline const char* WhoLabel(int who) { return who < 0 ? "own" : "slot "; }
        inline int WhoNumber(int who) { return who < 0 ? 0 : who; }
        uint64_t WhoHandle(int who);

        // hidden-by-us ring (visdiag.cpp): did our own code hide `h` this or last frame?
        bool HiddenByUsImpl(uint64_t h, void** ra) noexcept;

        // The torso keep pass (visdiag-torso.cpp) and the broken-helmet visor
        // hide (visdiag-visor.cpp), with their session state resets.
        void TorsoPass();
        void ResetTorso();
        void VisorTick();
        void ResetVisor();

    } // namespace detail
}
