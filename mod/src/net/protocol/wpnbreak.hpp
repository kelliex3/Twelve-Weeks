#pragma once

#include <cstdint>

// wpnbreak.c: melee weapon break like SP - sfx-<weapon>-hit-break at the break,
// Ellie's drop-broken-weapon gesture 0.41 s later, the item leaves the hand;
// puppets via MSG_WPNBREAK (t2r-no-break-sfx.txt). Log "wpnbreak:". Net.
//
// Wire (ext): MSG_WPNBREAK 0x9B = [u8 flags: bit0 break sound, bit1 gesture,
// bit2 two-handed][u64 weapon sid] - 9 bytes, sent twice (a lost datagram =
// a silent break).
//
// Native seams: weapon-health read / write, holster / inventory removal,
// draw-control visibility byte, and the gesture player are all real engine
// seams; nothing is a void stub here.

namespace gameplay::wpnbreak {

    // MSG_WPNBREAK 0x9B: the flags byte and the weapon.
    union BreakFlags {
        uint8_t raw;
        struct { uint8_t broke : 1; uint8_t gesture : 1; uint8_t twoHanded : 1; uint8_t rest : 5; };
    };
#pragma pack(push, 1)
    struct BreakWire { uint8_t flags; uint64_t weapon; };
#pragma pack(pop)
    static_assert(sizeof(BreakWire) == 9, "WPNBREAK wire");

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

    // ---- the ext's internal API (used by melee_duel.c, melee_duel_pin.c) ----
    // The break at the HIT (SP: the broken weapon stays in the hand through
    // the drop gesture and leaves it at the drop-broken-weapon event).
    void BreakWeapon(uint64_t w, const char* why);
    // The broken weapon's last point goes (the engine takes the item out of the hand) at the drop frame.
    void ZeroPoint(const char* why);
    // Empty the hand (holster) and remove the item from the inventory.
    void TakeOut(uint64_t w, const char* why);
    // A swing started on the weapon's last durability point: 1 point lent so the
    // engine's contact cannot remove the weapon first.
    void SwingStart(uint64_t w, int64_t hp);
    // melee_duel.c gates: presses wait while the gesture / drop is pending;
    // the break owns the last point now.
    int  Pending() noexcept;
    int  HoldLastPoint() noexcept;
    // Hide our own broken item via the draw-control visibility byte.
    void HideOwn() noexcept;

    // ---- native seams (engine / audio / net) ---------------------------
    void PlayBreakSfx(uint64_t weapon) noexcept;          // sfx-<weapon>-hit-break
    void PlayDropGesture(uint32_t slot) noexcept;         // Ellie's drop gesture
    void DropItem(uint32_t slot) noexcept;                // item leaves the hand
    void SendBreak(uint32_t slot, BreakFlags flags, uint64_t weapon) noexcept; // MSG_WPNBREAK wire

} // namespace gameplay::wpnbreak
