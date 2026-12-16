#pragma once

#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>

// Typed views of the engine objects the mod reads through a raw pointer.
//
// They are *views*: each struct models exactly the byte range the mod relies
// on and stops there (sizeof is the modelled prefix, not the engine's real
// object size). Every field carries its offset and a static_assert pins it, so
// a wrong layout fails the build instead of corrupting a read at runtime.
//
// Several views can describe the SAME engine object at different offsets
// (Process, Player, BackpackPropProcess, PropProcess, SfxParams, CharacterView).
// They are alternatives, never composed: the fields interleave (e.g. id at
// +0x94 is inside Process's modelled prefix), so pick the view that covers the
// range you read.
//
// And they must not INHERIT from each other either. Inheritance of binary views
// makes offsetof conditionally supported (the derived type is no longer
// standard-layout) and lets a base-layout change silently shift every derived
// offset. Player below composes Process as its first member instead: identical
// layout, standard-layout offsets, and every field is static_assert-pinned.
//
// Consumers must validate a pointer with engine::ptr::Readable() before
// dereferencing; these types do no validation themselves.
//
// Layout source: tools/ext/t2r-ext.c (draw control / mesh instance / render
// mesh walks in visdiag.c, armor_rig.c, backpack.c) against tlou-ii.exe
// 1.6.10721. Re-derive before trusting on another build.

namespace engine::types {

    // The engine's mesh-instance table caps at this many entries.
    inline constexpr std::uint32_t kMaxMeshInstances = 256;
    // A mesh instance has at most this many LOD / sub-mesh objects.
    inline constexpr int kMaxSubMeshes = 19;

    // Opaque engine material. Only its pointer table is ever inspected
    // (the visor hide scans it for a name), so it stays incomplete.
    struct Material;

    // ---- DrawEntry (stride 0x200): one draw of a render mesh -------------------------
    struct DrawEntry {
        std::uint8_t  reserved00[0x40];
        Material*     material;                 // +0x40
        std::uint8_t  reserved48[0xd8 - 0x48];
        std::uint32_t indexCount;               // +0xd8  (0 = nothing drawn)
        std::uint8_t  reservedDC[0x200 - 0xdc];

        std::uint32_t IndexCount() const noexcept { return indexCount; }
        void SetIndexCount(std::uint32_t n) noexcept { indexCount = n; }
    };
    static_assert(sizeof(DrawEntry) == 0x200);
    static_assert(offsetof(DrawEntry, material) == 0x40);
    static_assert(offsetof(DrawEntry, indexCount) == 0xd8);

    // ---- RenderMesh: the per-LOD draw table -------------------------------------------
    struct RenderMesh {
        std::uint8_t reserved000[0x140];
        DrawEntry*   entries;                   // +0x140
        std::uint8_t reserved148[0x170 - 0x148];
        std::uint32_t entryCountAndFlags;       // +0x170  (low 17 bits = count)

        int EntryCount() const noexcept { return static_cast<int>(entryCountAndFlags & 0x1ffffu); }
        DrawEntry* Entry(int i) const noexcept { return entries + i; }
    };
    static_assert(sizeof(RenderMesh) == 0x178);   // 0x174 modelled + ABI padding to 8
    static_assert(offsetof(RenderMesh, entries) == 0x140);
    static_assert(offsetof(RenderMesh, entryCountAndFlags) == 0x170);

    // ---- SubMesh: one LOD object under a mesh instance --------------------------------
    // +0x1b4 sub-mesh flags. Only the camera-hidden bit is named.
    union SubMeshFlagBits {
        std::uint8_t raw;
        struct {
            std::uint8_t reserved0    : 4;
            std::uint8_t cameraHidden : 1;   // bit 4 (0x10)
            std::uint8_t reserved5    : 3;
        };
    };

    struct SubMesh {
        std::uint8_t reserved000[0x1b0];
        std::uint8_t drawn;                     // +0x1b0  final draw byte
        std::uint8_t reserved1B1[3];
        SubMeshFlagBits flags;                  // +0x1b4
        std::uint8_t reserved1B5[0x1e0 - 0x1b5];
        RenderMesh*  renderMesh;                // +0x1e0

        bool IsDrawn() const noexcept { return drawn != 0; }
        void SetDrawn(bool on) noexcept { drawn = on ? 1 : 0; }
        bool CameraHidden() const noexcept { return flags.cameraHidden != 0; }
        void ClearCameraHidden() noexcept { flags.cameraHidden = 0; }
    };
    static_assert(sizeof(SubMesh) == 0x1e8);
    static_assert(offsetof(SubMesh, drawn) == 0x1b0);
    static_assert(offsetof(SubMesh, flags) == 0x1b4);
    static_assert(offsetof(SubMesh, renderMesh) == 0x1e0);

    // ---- MeshInstance (stride 0x390): one mesh of the draw control --------------------
    // +0x38a mode-hide bits: bit 0 applies when DrawControl's mode selector
    // (drawFlags bit 2) is set, bit 1 when it is clear.
    union ModeHideBits {
        std::uint8_t raw;
        struct {
            std::uint8_t hideInModeA : 1;   // selected when the mode selector is set
            std::uint8_t hideInModeB : 1;   // selected when it is clear
            std::uint8_t reserved    : 6;
        };
    };
    static_assert(sizeof(ModeHideBits) == 1);

    struct MeshInstance {
        std::uint8_t reserved00[0x28];
        StringId64   sid;                       // +0x28
        SubMesh*     subMeshes[kMaxSubMeshes];  // +0x30, 8 bytes each
        std::uint8_t reservedC8[0x383 - 0xc8];
        std::uint8_t subMeshCount;              // +0x383
        std::uint8_t scriptVisible0;            // +0x384
        std::uint8_t scriptVisible1;            // +0x385
        std::uint8_t scriptVisible2;            // +0x386
        std::uint8_t scriptVisible3;            // +0x387
        std::uint8_t reserved388[2];
        ModeHideBits modeHideFlags;             // +0x38a
        std::uint8_t reserved38B[5];

        // The script mask pair the engine ANDs for the draw decision.
        bool ScriptVisible() const noexcept { return (scriptVisible0 & scriptVisible2) != 0; }
        // The per-piece "hide in this mode" bit, selected by the control's mode flag.
        bool ModeHidden(bool modeFlagBit2) const noexcept
        {
            return modeFlagBit2 ? modeHideFlags.hideInModeA : modeHideFlags.hideInModeB;
        }
    };
    static_assert(sizeof(MeshInstance) == 0x390);
    static_assert(offsetof(MeshInstance, sid) == 0x28);
    static_assert(offsetof(MeshInstance, subMeshCount) == 0x383);
    static_assert(offsetof(MeshInstance, scriptVisible0) == 0x384);
    static_assert(offsetof(MeshInstance, modeHideFlags) == 0x38a);

    // ---- DrawControl: the per-process mesh visibility table ----------------------------
    // +0x40 draw flags. Only bit 2 is understood: it selects which mode-hide bit
    // of MeshInstance applies. The low two bits are folded into visdiag's own
    // signature; the rest are engine-owned.
    union DrawFlagBits {
        std::uint32_t raw;
        struct {
            std::uint32_t low0       : 1;
            std::uint32_t low1       : 1;
            std::uint32_t modeSelect : 1;   // bit 2
            std::uint32_t reserved   : 29;
        };
    };
    static_assert(sizeof(DrawFlagBits) == 4);

    struct DrawControl {
        std::uint8_t  reserved00[8];
        MeshInstance* instances;                // +0x08
        std::uint8_t  reserved10[4];
        std::uint32_t instanceCount;            // +0x14
        std::uint8_t  reserved18[0x40 - 0x18];
        DrawFlagBits  drawFlags;                // +0x40
        std::uint8_t  reserved44[0x48 - 0x44];
        std::uint8_t  visible0;                 // +0x48
        std::uint8_t  visible1;                 // +0x49
        std::uint8_t  visible2;                 // +0x4a
        std::uint8_t  reserved4B[0x50 - 0x4b];
        std::int64_t  hideUntil;                // +0x50  (-1 = no hide-object-for-one-frame pending)

        bool Visible() const noexcept { return visible0 && visible1 && visible2; }
        bool HidePending() const noexcept { return hideUntil != -1; }
        // Nothing drawn yet: the item was never shown (ext pickstow's
        // w+0x1b0 -> dc+0x48 == 0 && dc+0x49 / 0x4a == 0xff).
        bool NeverDrawn() const noexcept { return visible0 == 0 && visible1 == 0xff && visible2 == 0xff; }
        bool ModeFlagBit2() const noexcept { return drawFlags.modeSelect; }
    };
    static_assert(sizeof(DrawControl) == 0x58);
    static_assert(offsetof(DrawControl, instances) == 0x08);
    static_assert(offsetof(DrawControl, instanceCount) == 0x14);
    static_assert(offsetof(DrawControl, drawFlags) == 0x40);
    static_assert(offsetof(DrawControl, visible0) == 0x48);
    static_assert(offsetof(DrawControl, hideUntil) == 0x50);

    // The character controller prefix voxchar reads.
    struct CharacterController {
        std::uint8_t   reserved00[0x50];
        std::uintptr_t slot;        // +0x50 the slot table
        std::uint32_t  ownerId;     // +0x58 matched against the process id
        std::uint8_t   reserved5c[0x660 - 0x5c];
        std::uintptr_t character;   // +0x660
    };
    static_assert(offsetof(CharacterController, slot) == 0x50);
    static_assert(offsetof(CharacterController, ownerId) == 0x58);
    static_assert(offsetof(CharacterController, character) == 0x660);

    // The slot table a character controller points at: the process in the
    // second word (voxchar reads it).
    struct SlotTable {
        std::uintptr_t reserved0;
        std::uintptr_t process;   // +0x08
    };
    static_assert(offsetof(SlotTable, process) == 0x08);

    // The held-weapon frame the ammo natives read (0xB30 bytes). Only its
    // vtable and size are modelled: no field is read by offset.
    struct WeaponFrame {
        void* const* vtable;             // +0x00
        std::uint8_t reserved008[0xb30 - 0x08];
    };
    static_assert(sizeof(WeaponFrame) == 0xb30);

    // The world-transform sub-object a Process carries at +0x100. Opaque:
    // only the engine's locator reader interprets its contents.
    struct WorldTransform {
        std::uint8_t opaque[0x50];
    };
    static_assert(sizeof(WorldTransform) == 0x50);

    // ---- Process: the prefix every body / prop object shares ---------------------------
    struct Process {
        std::uint8_t   reserved000[0x32];
        std::uint8_t   handleResolved;          // +0x32  set by the engine's handle resolve
        std::uint8_t   reserved033[0x94 - 0x33];
        std::uint32_t  id;                      // +0x94  process id
        std::uint8_t   reserved098[0x100 - 0x98];
        WorldTransform world;                  // +0x100
        std::uint8_t   reserved150[0x1b0 - 0x150];
        DrawControl*   drawControl;            // +0x1b0
    };
    static_assert(sizeof(Process) == 0x1b8);    // modelled prefix only
    static_assert(offsetof(Process, handleResolved) == 0x32);
    static_assert(offsetof(Process, id) == 0x94);
    static_assert(offsetof(Process, world) == 0x100);
    static_assert(offsetof(Process, drawControl) == 0x1b0);

    // ---- Player: the local / remote body prefix features read --------------------------
    struct Player {
        Process       process;                 // +0x000
        std::uint8_t  reserved1B8[0x1c0 - 0x1b8];
        std::uintptr_t fgAnimData;              // +0x1c0 the animation data (feather SIDs resolve against it)
        std::uint8_t  reserved1C8[0x2f58 - 0x1c8];
        std::uintptr_t backpackAnimCtrl;        // +0x2f58  PlayerBackpackAnimCtrl
        std::uintptr_t itemController;         // +0x2f60  item / weapon controller
        std::uintptr_t aimController;          // +0x2f68  PlayerAimController
    };
    static_assert(offsetof(Player, fgAnimData) == 0x1c0);
    static_assert(offsetof(Player, backpackAnimCtrl) == 0x2f58);
    static_assert(offsetof(Player, itemController) == 0x2f60);
    static_assert(offsetof(Player, aimController) == 0x2f68);

    // The aim controller's scoped-in byte.
    struct AimController {
        std::uint8_t reserved000[0x698];
        std::uint8_t scopeZoomedIn;             // +0x698
    };
    static_assert(offsetof(AimController, scopeZoomedIn) == 0x698);

    // The engine's TAB backpack controller prefix.
    struct BackpackAnimCtrl {
        std::uint8_t  reserved000[0x118];
        void*         owner;                   // +0x118  the Player it belongs to
        std::uint8_t  reserved120[0x190 - 0x120];
        std::uint32_t active;                  // +0x190  the bag is off, the prop is out
        std::uint8_t  reserved194[0x198 - 0x194];
        void*         handleSlot;              // +0x198
        std::uint32_t handleId;                // +0x1a0
    };
    static_assert(sizeof(BackpackAnimCtrl) == 0x1a8);   // 0x1a4 modelled + ABI padding to 8
    static_assert(offsetof(BackpackAnimCtrl, owner) == 0x118);
    static_assert(offsetof(BackpackAnimCtrl, active) == 0x190);
    static_assert(offsetof(BackpackAnimCtrl, handleSlot) == 0x198);
    static_assert(offsetof(BackpackAnimCtrl, handleId) == 0x1a0);

    // A process handle slot: the process pointer at +8, an id alongside.
    struct HandleSlot {
        std::uint8_t reserved00[8];
        Process*     process;      // +0x08
    };
    static_assert(offsetof(HandleSlot, process) == 0x08);

    // The prop process the TAB backpack shows: its visible byte sits past the
    // Process prefix.
    struct BackpackPropProcess {
        Process      process;          // +0x000
        std::uint8_t reserved1B8[0x611 - 0x1b8];
        std::uint8_t visible;           // +0x611
    };
    static_assert(offsetof(BackpackPropProcess, visible) == 0x611);

} // namespace engine::types
