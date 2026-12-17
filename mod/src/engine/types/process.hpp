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

// ---- named vtable slots --------------------------------------------------------------
// The SDK's vtable map lives with the object views it describes (Unreal-style: the
// object and its slots in one header). Add a slot here once; every consumer shares
// the name through engine::vtable::Slot / Function.
namespace engine::vtable_slots {

    // The Player / Character interface.
    namespace character {
        inline constexpr std::size_t kLook            = 0x390;  // look-sid getter
        inline constexpr std::size_t kEffectInfoBuilder = 0x508; // the character's effect-info builder
        inline constexpr std::size_t kGetJointModifiers = 0x540; // the joint-modifier container getter
        inline constexpr std::size_t kPropSet         = 0x620;  // prop-set table getter
        inline constexpr std::size_t kVoxController     = 0x648; // the body's VoxController getter
        inline constexpr std::size_t kUsesAmmo        = 0xBF8;  // uses-ammo? vfunc
        inline constexpr std::size_t kHeldWeapon      = 0xD38;  // held-weapon getter
        inline constexpr std::size_t kMeleeAction     = 0xE90;  // the melee-action getter
    }

    // A joint modifier (the grip gate re-seeds the weapon modifier's weight).
    namespace modifier {
        inline constexpr std::size_t kUpdate = 0x98;   // the modifier's Update slot
    }

    // The EffectControl (the object a character's effect events go through).
    namespace effect_control {
        inline constexpr std::size_t kFireEffect = 0x48;
    }

    // An animation instance (the layer's playing clip).
    namespace anim_instance {
        inline constexpr std::size_t kPhase = 0x28;   // phase getter
    }

    // The VoxController slots the lipsync owner swaps.
    namespace lipsync {
        inline constexpr std::size_t kArt  = 0xf0;   // the articulation blend
        inline constexpr std::size_t kTalk = 0x140;  // the talk blend
    }

    // The TAB backpack anim controller.
    namespace backpack {
        inline constexpr std::size_t kEnter = 0xb8;
        inline constexpr std::size_t kLeave = 0xc0;
    }

} // namespace engine::vtable_slots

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
        std::uintptr_t* vtable;                // +0x00
        std::uint8_t   reserved008[0x32 - 0x08];
        std::uint8_t   handleResolved;          // +0x32  set by the engine's handle resolve
        std::uint8_t   reserved033[0x80 - 0x33];
        std::uintptr_t handleSlot;             // +0x80  process handle slot (slot+0x8 = process)
        std::uint8_t   reserved088[0x94 - 0x88];
        std::uint32_t  id;                      // +0x94  process id
        std::uint8_t   reserved098[0xc0 - 0x98];
        std::uint64_t  levelSid;                // +0xc0  the object's level-name sid
        std::uint8_t   reservedc8[0x100 - 0xc8];
        WorldTransform world;                  // +0x100
        std::uint8_t   reserved150[0x1b0 - 0x150];
        DrawControl*   drawControl;            // +0x1b0
    };
    static_assert(sizeof(Process) == 0x1b8);    // modelled prefix only
    static_assert(offsetof(Process, vtable) == 0x00);
    static_assert(offsetof(Process, handleResolved) == 0x32);
    static_assert(offsetof(Process, handleSlot) == 0x80);
    static_assert(offsetof(Process, id) == 0x94);
    static_assert(offsetof(Process, levelSid) == 0xc0);
    static_assert(offsetof(Process, world) == 0x100);
    static_assert(offsetof(Process, drawControl) == 0x1b0);

    // The ragdoll motion type that means "the physics drives the body".
    inline constexpr std::uint32_t kMotionPhysicsDriven = 3;

    // ---- NpcRagdoll: the ragdoll-handoff fields of an NPC process ----------------------
    // The death blow sets the ragdoll delay; the dying tick reads the composite's
    // motion type and the allowed bit, and forces the ragdoll on through the ctrl.
    struct NpcRagdoll {
        std::uint8_t   reserved000[0x898];
        std::uintptr_t composite;              // +0x898  RagdollComposite*
        std::uint8_t   reserved8A0[0x9FD - 0x8a0];
        struct AllowedBits {
            std::uint8_t allowed : 1;          // bit0  ragdoll allowed
            std::uint8_t rest    : 7;
        } allowedFlags;                       // +0x9FD
        std::uint8_t   reserved9FE[0x1C2C - 0x9fe];
        float          delay;                 // +0x1C2C  seconds (-1 = default)
    };
    static_assert(offsetof(NpcRagdoll, composite) == 0x898);
    static_assert(offsetof(NpcRagdoll, allowedFlags) == 0x9FD);
    static_assert(offsetof(NpcRagdoll, delay) == 0x1C2C);

    // ---- RagdollComposite: the ragdoll components of a character ----------------------
    struct RagdollComposite {
        std::uint8_t   reserved00[0x68];
        std::uint32_t  motionType;            // +0x68  kMotionPhysicsDriven = physics
        std::uint8_t   reserved6C[0x140 - 0x6c];
        std::uintptr_t ctrl;                  // +0x140  RagdollCtrl*
    };
    static_assert(offsetof(RagdollComposite, motionType) == 0x68);
    static_assert(offsetof(RagdollComposite, ctrl) == 0x140);

    // ---- RagdollCtrl: the on/off latch of the ragdoll controller -----------------------
    struct RagdollCtrl {
        std::uint8_t reserved00[0x44];
        struct OnBits {
            std::uint8_t on   : 1;             // bit0  the ragdoll is on
            std::uint8_t rest : 7;
        } flags;                              // +0x44
    };
    static_assert(offsetof(RagdollCtrl, flags) == 0x44);

    // ---- PathfindManager: the nav request-handle allocator -----------------------------
    struct PathfindManager {
        std::uint8_t   reserved00[0x10];
        std::uintptr_t elements;               // +0x10  the request array
        std::uint8_t   reserved18[0x20 - 0x18];
        std::uint64_t* bitmap;                 // +0x20  one bit per live request
        std::uint32_t  capacity;               // +0x28
        std::uint8_t   reserved2C[0x38 - 0x2c];
        std::uint32_t  bitmapWords;            // +0x38
        std::uint8_t   reserved3C[0x48 - 0x3c];
        std::uint64_t  stride;                 // +0x48  bytes per request entry
    };
    static_assert(offsetof(PathfindManager, elements) == 0x10);
    static_assert(offsetof(PathfindManager, bitmap) == 0x20);
    static_assert(offsetof(PathfindManager, capacity) == 0x28);
    static_assert(offsetof(PathfindManager, bitmapWords) == 0x38);
    static_assert(offsetof(PathfindManager, stride) == 0x48);

    // ---- PathfindRequest: one entry of the manager's array -----------------------------
    struct PathfindRequest {
        std::uint8_t  reserved00[0x31];
        struct FlagBits {
            std::uint8_t reserved : 1;
            std::uint8_t stale    : 1;         // bit1  the request is no longer live
            std::uint8_t rest     : 6;
        } flags;                              // +0x31
        std::uint8_t  reserved32[0x38 - 0x32];
        std::uint16_t generation;             // +0x38  must equal handle >> 16
    };
    static_assert(offsetof(PathfindRequest, flags) == 0x31);
    static_assert(offsetof(PathfindRequest, generation) == 0x38);

    // ---- NpcPathfind: the NPC process's pathfind request handle ------------------------
    struct NpcPathfind {
        std::uint8_t  reserved00[0x74F8];
        std::uint32_t requestHandle;          // +0x74F8  low 16 = index, high 16 = generation
    };
    static_assert(offsetof(NpcPathfind, requestHandle) == 0x74F8);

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

    // The supply box the fill runs on: its slot locator vector (+0x18 begin /
    // +0x20 end) and the spawned-handle vector (+0x30).
    struct SupplyBoxProcess {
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

    // ---- further Player views ----------------------------------------------------------
    // Alternatives to Player above (same object, different range): pick the one that
    // covers the fields you read so the Readable(sizeof) probe stays the modelled prefix.

    // Controller shells: the object starts with its vtable pointer.
    struct IkControlVTable;
    struct HealthControlVTable;

    struct IkController {
        IkControlVTable* vtable;            // +0x0
    };
    struct HealthController {
        HealthControlVTable* vtable;        // +0x0
    };

    // The weapon-IK controller pointer.
    struct PlayerIkView {
        std::uint8_t  reserved000[0x2fc8];
        IkController* ikController;         // +0x2fc8
    };
    static_assert(offsetof(PlayerIkView, ikController) == 0x2fc8);

    // The skeleton-override byte and the health object.
    struct PlayerBodyView {
        std::uint8_t      reserved000[0x608];
        std::uint8_t      skeleton;          // +0x608  rig override (1 Ellie, 2 Abby)
        std::uint8_t      reserved609[0x610 - 0x609];
        HealthController* health;           // +0x610  health object
    };
    static_assert(offsetof(PlayerBodyView, skeleton) == 0x608);
    static_assert(offsetof(PlayerBodyView, health) == 0x610);

    // The gun-side word (1 = default, 0 = swapped).
    struct PlayerGunSideView {
        std::uint8_t  reserved000[0x4820];
        std::uint32_t gunSide;              // +0x4820
    };
    static_assert(offsetof(PlayerGunSideView, gunSide) == 0x4820);

    // The animation-parameter blob pointer.
    struct PlayerAnimParamsView {
        std::uint8_t   reserved000[0x50b8];
        std::uintptr_t animParams;          // +0x50b8
    };
    static_assert(offsetof(PlayerAnimParamsView, animParams) == 0x50b8);

    // ---- controller vtables the mod calls through (named slots, no magic offsets) ------
    struct PlayerVTable {
        std::uint8_t   reserved000[::engine::vtable_slots::character::kHeldWeapon];
        std::uintptr_t getNpcWeapon;         // +0xD38
        std::uint8_t   reservedD40[
            ::engine::vtable_slots::character::kMeleeAction
            - (::engine::vtable_slots::character::kHeldWeapon + sizeof(std::uintptr_t))];
        std::uintptr_t getMeleeAction;       // +0xE90
        std::uint8_t   reservedE98[0x1180 - ::engine::vtable_slots::character::kMeleeAction - sizeof(std::uintptr_t)];
        std::uintptr_t getHealthController;  // +0x1180
    };
    static_assert(offsetof(PlayerVTable, getNpcWeapon) == ::engine::vtable_slots::character::kHeldWeapon);
    static_assert(offsetof(PlayerVTable, getMeleeAction) == ::engine::vtable_slots::character::kMeleeAction);
    static_assert(offsetof(PlayerVTable, getHealthController) == 0x1180);

    struct IkControlVTable {
        std::uint8_t   reserved000[0x238];
        std::uintptr_t getFade;             // +0x238
    };
    static_assert(offsetof(IkControlVTable, getFade) == 0x238);

    struct HealthControlVTable {
        std::uint8_t   reserved000[0x30];
        std::uintptr_t notify;              // +0x30
    };
    static_assert(offsetof(HealthControlVTable, notify) == 0x30);

    // ---- process list / GUI owner guards (net-patches) ---------------------------------    // One node of the engine process list: the process word at +0x8.
    struct ProcessListNode {
        std::uint8_t   reserved0[0x8];
        std::uintptr_t process;            // +0x8
    };
    static_assert(offsetof(ProcessListNode, process) == 0x8);

    // The list object: the guarded head the singleton relink returns.
    struct ProcessList {
        std::uint8_t   reserved000[0x481568];
        std::uintptr_t head;               // +0x481568
    };
    static_assert(offsetof(ProcessList, head) == 0x481568);

    // The GUI2 owner vtable slot the call guard validates (purecall check).
    struct OwnerVTable {
        std::uint8_t   reserved00[0x30];
        std::uintptr_t slot30;             // +0x30
    };
    static_assert(offsetof(OwnerVTable, slot30) == 0x30);

    // The owner object field the tail guard clears.
    struct OwnerTail {
        std::uint8_t   reserved00[0x98];
        std::uintptr_t field98;            // +0x98
    };
    static_assert(offsetof(OwnerTail, field98) == 0x98);

    // The approximation-path manager the tap guard validates: its mask word at +0x20.
    struct ApproxPathManager {
        std::uint8_t   reserved00[0x20];
        std::uintptr_t mask;             // +0x20
    };
    static_assert(offsetof(ApproxPathManager, mask) == 0x20);

    // ---- physics composite + joint cache (net-hooks guards) ----------------------------
    // One body record of a composite (stride 0x110): its record index at +0x86.
    struct CompositeBodyRecord {
        std::uint8_t  reserved00[0x86];
        std::uint16_t recordIndex;         // +0x86
        std::uint8_t  reserved88[0x110 - 0x88];
    };
    static_assert(sizeof(CompositeBodyRecord) == 0x110);
    static_assert(offsetof(CompositeBodyRecord, recordIndex) == 0x86);

    // The composite body array owner the phys-fx bind guard validates.
    struct CompositeBody {
        std::uint8_t   reserved00[0x8];
        std::uintptr_t owner;             // +0x8
        std::uint8_t   reserved10[0x14 - 0x10];
        std::uint32_t  count;             // +0x14  numBodies
        std::uint32_t  cap;               // +0x18  maxBodies
        std::uint8_t   reserved1C[0x60 - 0x1c];
        std::uintptr_t bodies;            // +0x60
        std::uint8_t   reserved68[0xD8 - 0x68];
        std::uintptr_t records;           // +0xD8
        std::uintptr_t joints;            // +0xE0
    };
    static_assert(offsetof(CompositeBody, owner) == 0x8);
    static_assert(offsetof(CompositeBody, count) == 0x14);
    static_assert(offsetof(CompositeBody, cap) == 0x18);
    static_assert(offsetof(CompositeBody, bodies) == 0x60);
    static_assert(offsetof(CompositeBody, records) == 0xD8);
    static_assert(offsetof(CompositeBody, joints) == 0xE0);

    // The joint cache's joint count (the joint-index guard bound).
    struct JointCache {
        std::uint8_t  reserved00[0x48];
        std::uint64_t jointCount;         // +0x48
    };
    static_assert(offsetof(JointCache, jointCount) == 0x48);

    // The leg-IK modifier: a handle slot and an id resolved to the owning process.
    struct LegModifier {
        std::uint8_t   reserved00[0x38];
        HandleSlot*    handleSlot;        // +0x38
        std::uint32_t  id;                // +0x40
    };
    static_assert(offsetof(LegModifier, handleSlot) == 0x38);
    static_assert(offsetof(LegModifier, id) == 0x40);

    // The foot-plant IK parameters the puppet guard zeroes (the fields are
    // float bit patterns; the named ones are the engine's own defaults).
    struct FootPlantParams {
        std::uint32_t weight;             // +0x0   0.0f
        std::uint32_t blend;              // +0x4   0.2f
        std::uint32_t field08;            // +0x8
        std::uint32_t field0C;            // +0xc
        std::uint32_t exit;               // +0x10  0.05f
    };
    static_assert(offsetof(FootPlantParams, blend) == 0x4);
    static_assert(offsetof(FootPlantParams, exit) == 0x10);

    // The puppet root-locator copy: the guard copies 32 bytes from +0x130 to +0x1E20.
    struct PuppetRoot {
        std::uint8_t reserved000[0x130];
        std::uint8_t src[32];             // +0x130
        std::uint8_t reserved150[0x1E20 - 0x150];
        std::uint8_t dst[32];             // +0x1E20
    };
    static_assert(offsetof(PuppetRoot, src) == 0x130);
    static_assert(offsetof(PuppetRoot, dst) == 0x1E20);

} // namespace engine::types
