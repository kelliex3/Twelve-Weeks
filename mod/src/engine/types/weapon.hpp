#pragma once

#include <cstddef>
#include <cstdint>

// Typed views of the held-weapon process, the item controller and the weapon
// list, modelled from the offsets net-engine / net-hooks / shoulder read.
// Every field is pinned by offsetof; validate any pointer with
// engine::ptr::Readable() before dereferencing.
namespace engine::types {

    // The held-weapon process fields the mod reads: the art def sid and the
    // launch data the fire-shot event replicates.
    struct WeaponView {
        std::uint8_t  reserved000[0x840];
        std::uint64_t artDefSid;          // +0x840
        std::uint8_t  reserved848[0xDB0 - 0x848];
        std::uint8_t  reservedDB0[0x48];
        std::uint32_t ownerInstance;      // +0xDF8  (weapon + 0xDB0 + 0x48)
        std::uint8_t  reservedDFC[0xF10 - 0xDFC];
        float         launchOrigin[4];     // +0xF10
        float         launchDir[4];        // +0xF20
        std::uint8_t  launchArmed;         // +0xF30
        std::uint8_t  reservedF31[0xF40 - 0xF31];
        float         launchVelocity[4];   // +0xF40
    };
    static_assert(offsetof(WeaponView, artDefSid) == 0x840);
    static_assert(offsetof(WeaponView, ownerInstance) == 0xDF8);
    static_assert(offsetof(WeaponView, launchOrigin) == 0xF10);
    static_assert(offsetof(WeaponView, launchDir) == 0xF20);
    static_assert(offsetof(WeaponView, launchArmed) == 0xF30);
    static_assert(offsetof(WeaponView, launchVelocity) == 0xF40);

    // The player's item / weapon controller.
    struct ItemController {
        std::uint8_t   reserved00[0x68];
        std::uintptr_t owner;             // +0x68
        std::uintptr_t handle;            // +0x70  handle slot (slot+0x8 = process)
        std::uint32_t  id;                // +0x78
        std::uint8_t   reserved7C[0x80 - 0x7c];
        std::uint32_t  arm;               // +0x80
        std::uint8_t   mirror;            // +0x84
        std::uint8_t   reserved85[0x88 - 0x85];
        std::int32_t   valid;             // +0x88
    };
    static_assert(offsetof(ItemController, owner) == 0x68);
    static_assert(offsetof(ItemController, handle) == 0x70);
    static_assert(offsetof(ItemController, id) == 0x78);
    static_assert(offsetof(ItemController, arm) == 0x80);
    static_assert(offsetof(ItemController, mirror) == 0x84);
    static_assert(offsetof(ItemController, valid) == 0x88);

    // The weapon list hanging off the player: a count then the entries.
    struct WeaponList {
        std::uint8_t  reserved000[0xA0];
        std::uint32_t count;             // +0xA0
    };
    static_assert(offsetof(WeaponList, count) == 0xA0);

    // The player slot that points at the weapon list.
    struct PlayerInventoryView {
        std::uint8_t reserved000[0x3020];
        WeaponList*  weapons;            // +0x3020
    };
    static_assert(offsetof(PlayerInventoryView, weapons) == 0x3020);

    // The fire-args object hk_Shot reads: the shooter instance id.
    struct FireArgsView {
        std::uint8_t  reserved00[0x48];
        std::uint32_t ownerInstance;     // +0x48
    };
    static_assert(offsetof(FireArgsView, ownerInstance) == 0x48);

} // namespace engine::types
