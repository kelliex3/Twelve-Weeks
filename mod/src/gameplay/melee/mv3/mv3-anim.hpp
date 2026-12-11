#pragma once

#include <cstdint>

// mv3_anim.c: D - the sim's clip + phase + root motion on our body and the
// puppets, engine melee suppressed (t2r-mv3-animtest.txt). Pad + hook. Log "mv3a:".
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::mv3_anim {

    inline constexpr int   kMaxPeers = 8;

    bool On() noexcept;        // off under t2r-mv3-animtest.txt

    // Apply the sim's clip + phase + root motion to `ent` (our body or a puppet).
    void ApplySim(uint64_t ent, uint64_t clipSid, float phase, const float root[3]);

    // Suppress the engine's own melee animation on `ent`.
    void SuppressEngineMelee(uint64_t ent, bool on);

    void Tick();
    void Reset();

    bool SimActive(uint64_t ent) noexcept;

    // ---- native seams (engine / anim) ----------------------------------
    uint64_t GetClipSid(const char* name) noexcept;   // clip name -> sid
    void AnimateEx(uint64_t ent, uint64_t clipSid, float phase, float blend) noexcept;
    void SetRootMotion(uint64_t ent, const float root[3]) noexcept;
    void EngineMeleeSuppress(uint64_t ent, bool on) noexcept;

} // namespace gameplay::mv3_anim
