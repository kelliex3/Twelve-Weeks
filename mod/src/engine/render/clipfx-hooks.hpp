#pragma once

// The two self-contained hook owners of clipfx, split from clipfx.cpp:
//   InstallSfxJointFallback  the SfxProcess position-update joint fallback;
//   InstallCullLogger        the engine spawn-cull logger feeding voipspike.
// Both are one-time, idempotent, and keep their own hook state.
namespace engine::clipfx {

    void InstallSfxJointFallback();
    void InstallCullLogger();

} // namespace engine::clipfx
