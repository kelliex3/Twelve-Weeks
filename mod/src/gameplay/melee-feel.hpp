#pragma once

#include <cstdint>

// melee_feel.c - SP melee camera kick for attacker / victim / whiff (render camera only).
// The MFK32 measured camera shake curve (roll + pitch, one side, no yaw) is replayed on the
// render camera per landed blow / whiff; tinnitus overlay via melee_hitfx.c for the victim.
// Opt-out t2r-no-melee-shake.txt; scale t2r-melee-shake-scale.txt; t2r-melee-rumble-probe.txt;
// t2r-ps32-cam-shake-native.txt = engine's own camera-animation-enable.
// Log prefix "meleefeel:".
namespace gameplay::melee_feel {

    bool On() noexcept;

    // Report a melee blow that landed (attacker kick) or hurt us (victim jolt) / whiff.
    void Note(uint32_t slot, uint64_t weapon, float dmg, bool whiff);
    void MfkAttackerHit(uint32_t slot, uint64_t weapon, float dmg, int heavy);
    void MfkWhiff();
    void MfkVictimHit(uint32_t slot, uint64_t weapon, float dmg, float hpBefore, float hpAfter);
    // raw kick: amp x the MFK32 curve, roll side, pitch / yaw weights (the shake owner's seam).
    void MfkAdd(float amp, float roll, float pitch, float yaw);

    // per-frame render-camera consumer: adds live kick rotation to rot; returns 1 = any live
    int MfkRotLive(uint64_t now, float* rot);
    // the monotonic millisecond clock the kick curve is sampled on.
    uint64_t NowMs();

    void Tick(float dt);
    void Reset();

    // ---- native seams (engine) --------------------------------------------------
    void  AddCameraOffset(float pitch, float yaw, float roll) noexcept;
    void  StartRumble(int strengthMs) noexcept;
    bool  IsRenderCameraFree() noexcept;

} // namespace gameplay::melee_feel
