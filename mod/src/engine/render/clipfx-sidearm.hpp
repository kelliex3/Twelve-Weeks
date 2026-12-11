#pragma once

#include <cstdint>

// The sidearm foley owner of clipfx (ext the sasfx replay): the queue the
// FireEffect watch fills, the per-frame replay / engine-process check, and the
// diagnostic ring. Split from clipfx.cpp.
namespace engine::clipfx::sidearm {

    // Queue one sidearm sound from the FireEffect watch.
    void Queue(int kind, uint8_t* obj, bool own, const void* out, uint64_t joint) noexcept;

    // Per-frame: replay queued sounds, check engine processes, drain diagnostics.
    void Tick(uint64_t t60);

    void Reset();

} // namespace engine::clipfx::sidearm
