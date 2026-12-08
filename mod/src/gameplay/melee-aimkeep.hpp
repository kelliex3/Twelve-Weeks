#pragma once

#include <cstdint>

// melee_aimkeep.c: the player's aim survives a paired move - camera azimuth is
// restored at hand-back (t2r-aimkeep-old.txt, t2r-aimkeep-look-old.txt,
// t2r-aimkeep-nopitch.txt, t2r-aimkeep-s41-old.txt). Log "aimkeep:". Camera +
// pad + hook. Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::melee_aimkeep {

    inline constexpr int   kMaxPeers = 8;

    bool On() noexcept;

    // per-frame keeper: keeps the free aim, snapshots it when a paired move takes the
    // camera and turns the engine camera back onto it at the hand-back.
    void Tick();
    void Reset();

    // the saved aim (yaw, pitch degrees) of the current restore
    void SavedAim(uint32_t slot, float outYawPitch[2]) noexcept;

    // ---- native seams (engine / pad / camera) --------------------------
    uint32_t PairedOwnerSlot() noexcept;     // who owns the paired-move camera
    void GetAim(float outYawPitch[2]) noexcept;   // current camera aim
    void SetAim(float yaw, float pitch) noexcept; // restore camera aim
    bool AimFree() noexcept;                   // pad aim not overridden

} // namespace gameplay::melee_aimkeep
