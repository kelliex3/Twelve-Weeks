#pragma once

#include <cstdint>

// melee_npcwind.c: NPC WINDUP TELL - a blunt-weapon opener plays the SP NPC
// -enter clip first, on both screens (t2r-no-npc-windup.txt). Log "npcwind:".
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::melee_npcwind {

    inline constexpr int   kEnterMs     = 300;   // NPC enter clip lead
    inline constexpr int   kCooldownMs  = 1200;  // per-attacker cooldown
    inline constexpr int   kMaxPeers    = 8;

    bool On() noexcept;        // off under t2r-no-npc-windup.txt

    // Called on a melee swing start. Plays the blunt NPC -enter clip once per
    // attacker per cooldown, on both screens.
    void NoteSwingStart(uint32_t slot, uint64_t weapon);
    // The tell half of NEVT_DODGE_SWING (buf[0] bit 7): 1 = it was a tell.
    bool RecvTell(uint32_t slot, const uint8_t* buf, uint64_t len);

    void Tick();
    void Reset();

    // ---- native seams (engine) -----------------------------------------
    bool IsBlunt(uint64_t weapon) noexcept;          // weapon class is blunt
    uint64_t PuppetHandle(uint32_t slot) noexcept;   // puppet_handle
    void AnimateClip(uint64_t ent, uint64_t clipSid, float blend) noexcept; // mhr_animate

} // namespace gameplay::melee_npcwind
