#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed views of the held-weapon process, the item controller and the weapon
// list, modelled from the offsets net-engine / net-hooks / shoulder read.
// Every field is pinned by offsetof; validate any pointer with
// engine::ptr::Readable() before dereferencing.
namespace engine::types {

    // The held-weapon process fields the mod reads: the art def sid and the
    // launch data the fire-shot event replicates.
    struct WeaponView : EngineObject {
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

    // The player's item / weapon controller. Twelve-Weeks-Main confirms the
    // owner at +0x68 (== the player process) and the held-weapon handle at
    // +0x70 ("player_weapon = controller+0x70 handle"); the engine object is at
    // least 0x150 readable. The later words are modelled from their engine use.
    struct ItemController : EngineObject {
        std::uint8_t   reserved00[0x68];
        Process*       owner;             // +0x68
        HandleSlot*    handle;            // +0x70  handle slot (slot+0x8 = process)
        std::uint32_t  id;                // +0x78
        std::uint8_t   reserved7C[0x80 - 0x7c];
        std::uint32_t  arm;               // +0x80
        std::uint8_t   mirror;            // +0x84
        std::uint8_t   reserved85[0x88 - 0x85];
        std::int32_t   valid;             // +0x88
        std::uint8_t   reserved8C[0x90 - 0x8c];
        // ext wpw watch names these: +0x90 override handle, +0x98 its id,
        // +0xA8 slot, +0xB0 flag.
        std::uint64_t  overrideHandle;    // +0x90
        std::int32_t   overrideId;        // +0x98
        std::uint8_t   reserved9C[0xA8 - 0x9c];
        std::int32_t   slot;              // +0xA8
        std::uint8_t   reservedAC[0xB0 - 0xac];
        std::uint8_t   flag;              // +0xB0
        std::uint8_t   reservedB1[0x150 - 0xb1];   // the engine object is >= 0x150 readable
    };
    static_assert(offsetof(ItemController, owner) == 0x68);
    static_assert(offsetof(ItemController, handle) == 0x70);
    static_assert(offsetof(ItemController, id) == 0x78);
    static_assert(offsetof(ItemController, arm) == 0x80);
    static_assert(offsetof(ItemController, mirror) == 0x84);
    static_assert(offsetof(ItemController, valid) == 0x88);
    static_assert(offsetof(ItemController, overrideHandle) == 0x90);
    static_assert(offsetof(ItemController, overrideId) == 0x98);
    static_assert(offsetof(ItemController, slot) == 0xA8);
    static_assert(offsetof(ItemController, flag) == 0xB0);

    // The local player's inventory (Player +0x2ec8): a vtable object whose
    // +0x1d0 entry returns the entry list.
    struct Inventory : EngineObject {
        void* const* vtable;             // +0x00
    };

    // One inventory entry (stride 0x38): the process handle slot and its id.
    struct InventoryEntry : EngineObject {
        std::uint64_t item;              // +0x00  the inventory item id
        std::uint8_t reserved08[0x28 - 0x08];
        HandleSlot*  handle;             // +0x28
        std::uint32_t id;                // +0x30
        std::uint8_t reserved34[0x38 - 0x34];
    };
    static_assert(sizeof(InventoryEntry) == 0x38);
    static_assert(offsetof(InventoryEntry, item) == 0x00);
    static_assert(offsetof(InventoryEntry, handle) == 0x28);
    static_assert(offsetof(InventoryEntry, id) == 0x30);

    struct InventoryList : EngineObject {
        std::uint32_t    count;          // +0x00
        std::uint32_t    reserved04;
        InventoryEntry*  entries;        // +0x08
    };
    static_assert(offsetof(InventoryList, entries) == 0x08);

    // A weapon definition: the look set at +0x150.
    struct WeaponSet : EngineObject {
        std::uint8_t reserved00[0x40];
        StringId64   pointName;          // +0x40
        std::uint8_t reserved48[0x58 - 0x48];
        void*        point;              // +0x58
    };
    static_assert(offsetof(WeaponSet, pointName) == 0x40);
    static_assert(offsetof(WeaponSet, point) == 0x58);

    struct WeaponDef : EngineObject {
        std::uint8_t reserved000[0x150];
        WeaponSet*   set;                // +0x150
    };
    static_assert(offsetof(WeaponDef, set) == 0x150);

    // The item controller's state machine (starts at controller + 8): the
    // pending state descriptor at +0x10, 0 for a machine's first request.
    struct ItemStateMachine : EngineObject {
        std::uint8_t  reserved00[0x10];
        std::uint64_t state;              // +0x10
    };
    static_assert(offsetof(ItemStateMachine, state) == 0x10);

    // The weapon list hanging off the player: a count then the entries.
    struct WeaponList : EngineObject {
        std::uint8_t  reserved000[0xA0];
        std::uint32_t count;             // +0xA0
    };
    static_assert(offsetof(WeaponList, count) == 0xA0);


    // The fire-args object hk_Shot reads: the shooter instance id.
    struct FireArgsView : EngineObject {
        std::uint8_t  reserved00[0x48];
        std::uint32_t ownerInstance;     // +0x48
    };
    static_assert(offsetof(FireArgsView, ownerInstance) == 0x48);

} // namespace engine::types
