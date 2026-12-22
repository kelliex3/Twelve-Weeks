#pragma once

// Player and its alternate views, controller shells and the supply box.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"
#include "engine/types/process/core.hpp"

namespace engine::types {

    // ---- Player: the local / remote body prefix features read --------------------------
    struct PlayerStealthController;
    struct MeleeController;

    struct Inventory;   // engine/types/weapon.hpp

    struct Player : Process {                  // Process inherited at +0
        std::uint8_t  reserved1B8[0x1c0 - sizeof(Process)];
        PoseSource*    fgAnimData;              // +0x1c0 the animation data (feather SIDs resolve against it)
        std::uint8_t  reserved1C8[0x1f0 - 0x1c8];
        AttachSystem*  attachTable;           // +0x1f0  the body's attach table (count +4, 0x40-byte entries +8)
        std::uint8_t  reserved1F8[0x610 - 0x1f8];
        DeathActionComp* deathCompRef;       // +0x610  the death-action component (ext g_exhold_comp)
        std::uint8_t  reserved618[0x2ec8 - 0x618];
        Inventory*     inventory;             // +0x2ec8  the weapon inventory
        std::uint8_t  reserved2ED0[0x2f58 - 0x2ed0];
        BackpackAnimCtrl* backpackAnimCtrl;   // +0x2f58  PlayerBackpackAnimCtrl
        ItemController*  itemController;      // +0x2f60  item / weapon controller
        AimController*   aimController;       // +0x2f68  PlayerAimController
        std::uint8_t  reserved2F70[0x2f88 - 0x2f70];
        AimControl*    aimControl;            // +0x2f88  the aim controller
        std::uint8_t  reserved2F90[0x2fd0 - 0x2f90];
        DeathActionComp* deathActionCtrl;     // +0x2fd0  the death-action controller
        std::uint8_t  reserved2FD8[0x3020 - 0x2fd8];
        WeaponList*   weapons;               // +0x3020  the prop control the weapons hang off (ext NdPropControl)
        std::uint8_t  reserved3028[0x3108 - 0x3028];
        MeleeController* meleeController;     // +0x3108  the melee controller
        std::uint8_t  reserved3110[0x31f8 - 0x3110];
        PlayerStealthController* stealthCtrl;  // +0x31f8  PlayerStealthController
        std::uint8_t  reserved3200[0x3218 - 0x3200];
        ArrowController* arrowCtrl;           // +0x3218  the arrow-stuck controller
        std::uint8_t  reserved3220[0x50b8 - 0x3220];
        AnimCommandList* animList;            // +0x50b8  the animation command list
    };
    static_assert(offsetof(Player, fgAnimData) == 0x1c0);
    static_assert(offsetof(Player, attachTable) == 0x1f0);
    static_assert(offsetof(Player, deathCompRef) == 0x610);
    static_assert(offsetof(Player, inventory) == 0x2ec8);
    static_assert(offsetof(Player, backpackAnimCtrl) == 0x2f58);
    static_assert(offsetof(Player, itemController) == 0x2f60);
    static_assert(offsetof(Player, aimController) == 0x2f68);
    static_assert(offsetof(Player, aimControl) == 0x2f88);
    static_assert(offsetof(Player, meleeController) == 0x3108);
    static_assert(offsetof(Player, deathActionCtrl) == 0x2fd0);
    static_assert(offsetof(Player, weapons) == 0x3020);
    static_assert(offsetof(Player, stealthCtrl) == 0x31f8);
    static_assert(offsetof(Player, arrowCtrl) == 0x3218);
    static_assert(offsetof(Player, animList) == 0x50b8);

    // The aim controller's scoped-in byte.
    struct AimController : EngineObject {
        std::uint8_t reserved000[0x698];
        std::uint8_t scopeZoomedIn;             // +0x698
    };
    static_assert(offsetof(AimController, scopeZoomedIn) == 0x698);

    // The engine's TAB backpack controller prefix.
    struct BackpackAnimCtrl : EngineObject {
        std::uint8_t  reserved000[0x118];
        void*         owner;                   // +0x118  the Player it belongs to
        std::uint8_t  reserved120[0x190 - 0x120];
        std::uint32_t active;                  // +0x190  the bag is off, the prop is out
        std::uint8_t  reserved194[0x198 - 0x194];
        HandleSlot*         handleSlot;              // +0x198
        std::uint32_t handleId;                // +0x1a0
    };
    static_assert(sizeof(BackpackAnimCtrl) == 0x1a8);   // 0x1a4 modelled + ABI padding to 8
    static_assert(offsetof(BackpackAnimCtrl, owner) == 0x118);
    static_assert(offsetof(BackpackAnimCtrl, active) == 0x190);
    static_assert(offsetof(BackpackAnimCtrl, handleSlot) == 0x198);
    static_assert(offsetof(BackpackAnimCtrl, handleId) == 0x1a0);

    // The prop process the TAB backpack shows: it IS a Process (inherited at
    // +0), with its visible byte past the Process prefix.
    struct BackpackPropProcess : Process {
        std::uint8_t reserved1B8[0x611 - sizeof(Process)];
        std::uint8_t visible;           // +0x611
    };
    static_assert(offsetof(BackpackPropProcess, visible) == 0x611);

    // The supply box the fill runs on: its slot locator vector (+0x18 begin /
    // +0x20 end) and the spawned-handle vector (+0x30).
    struct SupplyBoxProcess : EngineObject {
        std::uint8_t   reserved000[0x18];
        std::uint64_t* slotsBegin;              // +0x18
        std::uint64_t* slotsEnd;                // +0x20
        std::uint8_t   reserved028[0x30 - 0x28];
        std::uint64_t* spawnedBegin;            // +0x30
        std::uint64_t* spawnedEnd;              // +0x38
        std::uint64_t* spawnedCap;              // +0x40
        std::uint8_t   reserved048[0x48 - 0x48];

        std::size_t SlotCount() const noexcept
        {
            return slotsBegin && slotsEnd && slotsEnd > slotsBegin
                ? static_cast<std::size_t>(slotsEnd - slotsBegin) : 0;
        }
    };
    static_assert(offsetof(SupplyBoxProcess, slotsBegin) == 0x18);
    static_assert(offsetof(SupplyBoxProcess, slotsEnd) == 0x20);
    static_assert(offsetof(SupplyBoxProcess, spawnedBegin) == 0x30);
    static_assert(offsetof(SupplyBoxProcess, spawnedEnd) == 0x38);
    static_assert(offsetof(SupplyBoxProcess, spawnedCap) == 0x40);
} // namespace engine::types
