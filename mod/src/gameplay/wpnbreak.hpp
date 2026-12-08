#pragma once

#include <cstdint>

// wpnbreak.c: melee weapon break like SP - sfx-<weapon>-hit-break at the break,
// Ellie's drop-broken-weapon gesture 0.41 s later, the item leaves the hand;
// puppets via MSG_WPNBREAK (t2r-no-break-sfx.txt). Log "wpnbreak:". Net.
// Transcribed to native engine conventions; not runtime-verified.
namespace gameplay::wpnbreak {

    inline constexpr int   kGestureMs = 410;   // drop-broken-weapon gesture delay
    inline constexpr int   kMaxPeers  = 8;

    bool On() noexcept;        // off under t2r-no-break-sfx.txt

    // Our own melee swing started at `nowMs` (net-hooks): the break detector's contact stamp.
    void NoteSwing(uint64_t nowMs);

    // Report that `slot`'s `weapon` broke. Plays the break sfx and schedules the
    // drop gesture.
    void NoteBreak(uint32_t slot, uint64_t weapon, uint64_t nowMs);

    // Wire receive for MSG_WPNBREAK (puppet copy of a remote break).
    void Recv(uint8_t sender, const uint8_t* data, uint8_t size);

    void Tick(uint64_t nowMs);
    void Reset();

    bool GesturePending(uint32_t slot) noexcept;

    // ---- native seams (engine / audio / net) ---------------------------
    void PlayBreakSfx(uint64_t weapon) noexcept;          // sfx-<weapon>-hit-break
    void PlayDropGesture(uint32_t slot) noexcept;         // Ellie's drop gesture
    void DropItem(uint32_t slot) noexcept;                // item leaves the hand
    void SendBreak(uint32_t slot, uint64_t weapon) noexcept; // MSG_WPNBREAK wire

} // namespace gameplay::wpnbreak
