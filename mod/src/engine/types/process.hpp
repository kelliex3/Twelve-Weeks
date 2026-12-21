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

    // The player stealth controller (GoProne).
    namespace stealth {
        inline constexpr std::size_t kGoProne = 0x1f0;
    }

    // The death-action controller vtable (Install checks its Start slot).
    namespace death_comp {
        inline constexpr std::size_t kStart = 0x28;
    }

} // namespace engine::vtable_slots

namespace engine::types {

    // Defined later in this header or in a sibling view header; referenced as
    // pointers by the early structs.
    struct Process;
    struct AimController;
    struct BackpackAnimCtrl;
    struct BlendNode;
    struct CharacterView;
    struct DeathStateData;
    struct DeathStateRef;
    struct ItemController;
    struct PoseSource;
    struct AnimCommandList;
    struct AnimParamBlob;
    struct StealthHandleSlot;
    struct RagdollCtrl;
    struct PathfindRequest;
    struct HandleSlot;
    struct SlotTable;
    struct CproneSubsystem;
    struct DeathActionComp;
    struct DeathStateHolder;
    struct WeaponList;
    struct StealthHandleSlot;

    // The root of the engine-object hierarchy: an empty marker the object
    // views inherit. It adds no data, so a derived view stays standard-layout
    // and its offsetof pins keep working; the parent relationship is real C++
    // inheritance instead of documentation.
    struct EngineObject {};

    // The engine's mesh-instance table caps at this many entries.
    inline constexpr std::uint32_t kMaxMeshInstances = 256;
    // A mesh instance has at most this many LOD / sub-mesh objects.
    inline constexpr int kMaxSubMeshes = 19;

    // Opaque engine material. Only its pointer table is ever inspected
    // (the visor hide scans it for a name), so it stays incomplete.
    struct Material;

    // ---- DrawEntry (stride 0x200): one draw of a render mesh -------------------------
    struct DrawEntry : EngineObject {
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
    struct RenderMesh : EngineObject {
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

    struct SubMesh : EngineObject {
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

    struct MeshInstance : EngineObject {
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

    struct DrawControl : EngineObject {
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

    // The blood module pool (the particle module holder) and the global slot
    // that points at it.
    struct BloodPool : EngineObject {
        std::uint8_t reserved000[0x300];
        volatile std::int32_t busy;   // +0x300
    };
    static_assert(offsetof(BloodPool, busy) == 0x300);

    struct BloodPoolSlot : EngineObject {
        std::uint8_t reserved000[0x70];
        BloodPool*   pool;           // +0x70
    };
    static_assert(offsetof(BloodPoolSlot, pool) == 0x70);

    // A region aux SfxProcess: the magic at +0, the handle at +0x18 (a
    // HandleSlot) and the process id at +0x20.
    struct AuxSfxProcess : EngineObject {
        std::uint64_t  magic;           // +0x00
        std::uint8_t   reserved08[0x18 - 0x08];
        HandleSlot*    handle;          // +0x18
        std::uint32_t  id;              // +0x20
    };
    static_assert(offsetof(AuxSfxProcess, handle) == 0x18);
    static_assert(offsetof(AuxSfxProcess, id) == 0x20);


    // The death-state chain: Process +0x98 -> holder -> state ref (+0x10 data)
    // -> data (+0x18 name). DeathState() walks it to the current state's name.
    struct DeathStateHolder : EngineObject {
        DeathStateRef* state;            // +0x00
    };
    struct DeathStateRef : EngineObject {
        std::uint8_t   reserved00[0x10];
        DeathStateData* data;            // +0x10
    };
    struct DeathStateData : EngineObject {
        std::uint8_t   reserved00[0x18];
        std::uint64_t  name;             // +0x18
    };

    // The character controller prefix voxchar reads.
    struct CharacterController : EngineObject {
        std::uint8_t   reserved00[0x50];
        SlotTable*     slot;        // +0x50 the slot table
        std::uint32_t  ownerId;     // +0x58 matched against the process id
        std::uint8_t   reserved5c[0x660 - 0x5c];
        CharacterView* character;   // +0x660
    };
    static_assert(offsetof(CharacterController, slot) == 0x50);
    static_assert(offsetof(CharacterController, ownerId) == 0x58);
    static_assert(offsetof(CharacterController, character) == 0x660);

    // The slot table a character controller points at: the process in the
    // second word (voxchar reads it).
    struct SlotTable : EngineObject {
        std::uintptr_t reserved0;
        Process* process;   // +0x08
    };
    static_assert(offsetof(SlotTable, process) == 0x08);

    // The held-weapon frame the ammo natives read (0xB30 bytes). Only its
    // vtable and size are modelled: no field is read by offset.
    struct WeaponFrame : EngineObject {
        void* const* vtable;             // +0x00
        std::uint8_t reserved008[0xb30 - 0x08];
    };
    static_assert(sizeof(WeaponFrame) == 0xb30);

    // The world-transform sub-object a Process carries at +0x100. Opaque:
    // only the engine's locator reader interprets its contents.
    struct WorldTransform : EngineObject {
        std::uint8_t opaque00[0x30];
        // The Level process's background pointer (ext Process +0x130). Other
        // processes keep engine transform data here; the field is shared
        // because the offset lives inside the common Process prefix.
        void*        background;   // +0x30
        std::uint8_t opaque38[0x18];
    };
    static_assert(sizeof(WorldTransform) == 0x50);
    static_assert(offsetof(WorldTransform, background) == 0x30);

    // ---- Process: the prefix every body / prop object shares ---------------------------
    // The Process flags word (+0x180) as a bitfield.
    struct ProcessFlagBits {
        std::uint64_t reserved0 : 1;
        std::uint64_t inUse     : 1;   // bit1: the weather voice path sets it
        std::uint64_t rest      : 62;
    };
    static_assert(sizeof(ProcessFlagBits) == 8);

    union ProcessFlags {
        std::uint64_t   raw;          // the whole word
        ProcessFlagBits bits;
    };
    static_assert(sizeof(ProcessFlags) == 8);

    struct Process : EngineObject {
        void* const*   vtable;                // +0x00
        std::uint8_t   reserved008[0x32 - 0x08];
        std::uint8_t   handleResolved;          // +0x32  set by the engine's handle resolve
        std::uint8_t   reserved033[0x80 - 0x33];
        HandleSlot*    handleSlot;             // +0x80  process handle slot (slot+0x8 = process)
        std::uint8_t   reserved088[0x94 - 0x88];
        std::uint32_t  id;                      // +0x94  process id
        DeathStateHolder* deathState;          // +0x98  the state chain root
        std::uint8_t   reserved0A0[0xc0 - 0xa0];
        std::uint64_t  levelSid;                // +0xc0  the object's level-name sid
        std::uint8_t   reservedc8[0x100 - 0xc8];
        WorldTransform world;                  // +0x100
        std::uint8_t   reserved150[0x180 - 0x150];
        ProcessFlags   flags;                  // +0x180
        std::uint8_t   reserved188[0x1b0 - 0x188];
        DrawControl*   drawControl;            // +0x1b0
    };
    static_assert(sizeof(Process) == 0x1b8);    // modelled prefix only
    static_assert(offsetof(Process, vtable) == 0x00);
    static_assert(offsetof(Process, handleResolved) == 0x32);
    static_assert(offsetof(Process, handleSlot) == 0x80);
    static_assert(offsetof(Process, id) == 0x94);
    static_assert(offsetof(Process, deathState) == 0x98);
    static_assert(offsetof(Process, levelSid) == 0xc0);
    static_assert(offsetof(Process, world) == 0x100);
    static_assert(offsetof(Process, flags) == 0x180);
    static_assert(offsetof(Process, drawControl) == 0x1b0);


    // The ragdoll motion type that means "the physics drives the body".
    inline constexpr std::uint32_t kMotionPhysicsDriven = 3;

    // The voice process: a Process with the voice id past its prefix (the
    // flags word is Process::flags at +0x180).
    struct VoiceProcess : Process {
        std::uint8_t reserved1B8[0x1d0 - sizeof(Process)];
        std::uint32_t voice;           // +0x1d0
        std::uint8_t reserved1D4[0x490 - 0x1d4];
        float         fade;            // +0x490 the bed fade the update sends
    };
    static_assert(offsetof(VoiceProcess, voice) == 0x1d0);
    static_assert(offsetof(VoiceProcess, fade) == 0x490);

    // ---- NpcRagdoll: the ragdoll-handoff fields of an NPC process ----------------------
    // The death blow sets the ragdoll delay; the dying tick reads the composite's
    // motion type and the allowed bit, and forces the ragdoll on through the ctrl.
    struct RagdollComposite;

    struct NpcRagdoll : Process {              // Process inherited at +0
        std::uint8_t   reserved000[0x898 - sizeof(Process)];
        RagdollComposite* composite;           // +0x898
        std::uint8_t   reserved8A0[0x9FD - 0x8a0];
        struct AllowedBits : EngineObject {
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
    struct RagdollComposite : EngineObject {
        std::uint8_t   reserved00[0x68];
        std::uint32_t  motionType;            // +0x68  kMotionPhysicsDriven = physics
        std::uint8_t   reserved6C[0x140 - 0x6c];
        RagdollCtrl* ctrl;                  // +0x140  RagdollCtrl*
    };
    static_assert(offsetof(RagdollComposite, motionType) == 0x68);
    static_assert(offsetof(RagdollComposite, ctrl) == 0x140);

    // ---- RagdollCtrl: the on/off latch of the ragdoll controller -----------------------
    struct RagdollCtrl : EngineObject {
        std::uint8_t reserved00[0x44];
        struct OnBits : EngineObject {
            std::uint8_t on   : 1;             // bit0  the ragdoll is on
            std::uint8_t rest : 7;
        } flags;                              // +0x44
    };
    static_assert(offsetof(RagdollCtrl, flags) == 0x44);

    // ---- PathfindManager: the nav request-handle allocator -----------------------------
    struct PathfindManager : EngineObject {
        std::uint8_t   reserved00[0x10];
        PathfindRequest* elements;               // +0x10  the request array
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
    struct PathfindRequest : EngineObject {
        std::uint8_t  reserved00[0x31];
        struct FlagBits : EngineObject {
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
    struct NpcPathfind : Process {             // Process inherited at +0
        std::uint8_t  reserved00[0x74F8 - sizeof(Process)];
        std::uint32_t requestHandle;          // +0x74F8  low 16 = index, high 16 = generation
    };
    static_assert(offsetof(NpcPathfind, requestHandle) == 0x74F8);


    // ---- Player: the local / remote body prefix features read --------------------------
    struct PlayerStealthController;
    struct MeleeController;

    struct Player : Process {                  // Process inherited at +0
        std::uint8_t  reserved1B8[0x1c0 - sizeof(Process)];
        PoseSource*    fgAnimData;              // +0x1c0 the animation data (feather SIDs resolve against it)
        std::uint8_t  reserved1C8[0x610 - 0x1c8];
        DeathActionComp* deathCompRef;       // +0x610  the death-action controller ref
        std::uint8_t  reserved618[0x2f58 - 0x618];
        BackpackAnimCtrl* backpackAnimCtrl;   // +0x2f58  PlayerBackpackAnimCtrl
        ItemController*  itemController;      // +0x2f60  item / weapon controller
        AimController*   aimController;       // +0x2f68  PlayerAimController
        std::uint8_t  reserved2F70[0x2fd0 - 0x2f70];
        DeathActionComp* deathActionCtrl;     // +0x2fd0  the death-action controller
        std::uint8_t  reserved2FD8[0x3020 - 0x2fd8];
        WeaponList*   weapons;               // +0x3020  the weapon list
        std::uint8_t  reserved3028[0x3108 - 0x3028];
        MeleeController* meleeController;     // +0x3108  the melee controller
        std::uint8_t  reserved3110[0x31f8 - 0x3110];
        PlayerStealthController* stealthCtrl;  // +0x31f8  PlayerStealthController
        std::uint8_t  reserved3200[0x50b8 - 0x3200];
        AnimCommandList* animList;            // +0x50b8  the animation command list
    };
    static_assert(offsetof(Player, fgAnimData) == 0x1c0);
    static_assert(offsetof(Player, deathCompRef) == 0x610);
    static_assert(offsetof(Player, backpackAnimCtrl) == 0x2f58);
    static_assert(offsetof(Player, itemController) == 0x2f60);
    static_assert(offsetof(Player, aimController) == 0x2f68);
    static_assert(offsetof(Player, meleeController) == 0x3108);
    static_assert(offsetof(Player, deathActionCtrl) == 0x2fd0);
    static_assert(offsetof(Player, weapons) == 0x3020);
    static_assert(offsetof(Player, stealthCtrl) == 0x31f8);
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

    // A process handle slot: the process pointer at +8, an id alongside.
    struct HandleSlot : EngineObject {
        std::uint8_t reserved00[8];
        Process*     process;      // +0x08
    };
    static_assert(offsetof(HandleSlot, process) == 0x08);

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

    // ---- Pad: the engine Joypad the input hooks read / write ---------------------------
    // Only what the mod touches is named: the four stick pairs at the front, the
    // button mask at +0x528.
    struct Pad : EngineObject {
        float         stick[8];                    // +0x000..0x1f: four stick pairs
        std::uint8_t  reserved020[0x138 - 0x20];
        std::uint64_t heldMask;                    // +0x138 raw held input mask (ext Joypad+0x138)
        std::uint8_t  reserved140[0x528 - 0x140];
        std::uint64_t buttons;                     // +0x528 button mask
        std::uint8_t  tail[0x540 - 0x528 - sizeof(std::uint64_t)];
    };
    static_assert(sizeof(Pad) == 0x540);
    static_assert(offsetof(Pad, heldMask) == 0x138);
    static_assert(offsetof(Pad, buttons) == 0x528);

    // The local player's camera manager (ext IcamManager) and the slot it is
    // reached through.
    struct CameraDestination;   // opaque: only its address is compared

    struct IcamManager : EngineObject {
        std::uint8_t   reserved000[0x94];
        std::int32_t   generation;      // +0x94
        std::uint8_t   reserved098[0x130 - 0x98];
        CameraDestination* mainCamera;  // +0x130 the main view's camera destination
    };
    static_assert(offsetof(IcamManager, generation) == 0x94);
    static_assert(offsetof(IcamManager, mainCamera) == 0x130);

    struct IcamSlot : EngineObject {
        std::uintptr_t reserved0;
        IcamManager*   manager;         // +0x08
    };
    static_assert(offsetof(IcamSlot, manager) == 0x08);

    // One row of the engine's input command table.
    struct PadCommandEntry : EngineObject {
        std::uint32_t kind;        // CommandKind
        float         threshold;
        std::uint64_t mask;        // input bit(s); bit 63 = must not be injected

        constexpr PadCommandEntry() = default;
        constexpr PadCommandEntry(std::uint32_t k, float th, std::uint64_t m)
            : kind(k), threshold(th), mask(m) {}
    };
    static_assert(sizeof(PadCommandEntry) == 16);


    // ---- the stealth controller chain (the prone subsystem) ----------------------------
    // Player +0x31f8 -> PlayerStealthController; its handle -> a slot table -> the
    // CharacterProne subsystem at handle.offset, whose id must match handle.id.
    struct StealthHandle : EngineObject {
        StealthHandleSlot* object;             // +0x00
        std::uint32_t  offset;                 // +0x08
        std::uint32_t  id;                     // +0x0C
    };
    static_assert(offsetof(StealthHandle, object) == 0x00);
    static_assert(offsetof(StealthHandle, offset) == 0x08);
    static_assert(offsetof(StealthHandle, id) == 0x0C);

    struct PlayerStealthController : EngineObject {
        std::uint8_t  reserved000[0x118];
        StealthHandle handle;                  // +0x118
    };
    static_assert(offsetof(PlayerStealthController, handle) == 0x118);

    // What handle.object points at: the subsystem pointer at +8.
    struct StealthHandleSlot : EngineObject {
        std::uint8_t   reserved00[8];
        CproneSubsystem* subsystem;              // +0x08
    };
    static_assert(offsetof(StealthHandleSlot, subsystem) == 0x08);

    // The CharacterProne subsystem prefix (its id at +0x78).
    struct CproneSubsystem : EngineObject {
        std::uint8_t  reserved00[0x78];
        std::uint32_t id;                      // +0x78
        std::uint8_t  reserved7C[0x1e1 - 0x7c];
        std::uint8_t  supine;                  // +0x1e1 the supine flag SetSupine writes
    };
    static_assert(offsetof(CproneSubsystem, id) == 0x78);
    static_assert(offsetof(CproneSubsystem, supine) == 0x1e1);

    // ---- BulletArgs: a projectile's bullet-args record, its Process at +0x6C0 ----------
    inline constexpr std::uintptr_t kProjectileBulletArgs = 0x6C0;

    struct BulletArgs : EngineObject {
        std::uint8_t reserved000[kProjectileBulletArgs];
        Process      process;          // +0x6C0
    };
    static_assert(offsetof(BulletArgs, process) == kProjectileBulletArgs);

    // The death-action controller at Player +0x2fd0: its vtable must be the
    // paired comp vtable, and it back-references the player at +0x118.
    struct DeathActionComp : EngineObject {
        void* const*  vtable;                 // +0x00
        std::uint8_t  reserved008[0x40 - 0x08];
        std::int32_t  hp;                    // +0x40 the body's current health
        std::uint8_t  reserved044[0x118 - 0x44];
        Player*        owner;                 // +0x118 the player back-reference
    };
    static_assert(offsetof(DeathActionComp, hp) == 0x40);
    static_assert(offsetof(DeathActionComp, owner) == 0x118);

    // The death action the Start hook receives: three process refs at
    // +0x38/+0x40/+0x48 (the FadeToState animation; all null on the inert
    // move-action the ragdoll itself starts).
    struct DeathAction : EngineObject {
        std::uint8_t   reserved000[0x38];
        Process*       a38;            // +0x38
        Process*       a40;            // +0x40
        void*          fts;            // +0x48  the FadeToState animation
    };
    static_assert(offsetof(DeathAction, a38) == 0x38);
    static_assert(offsetof(DeathAction, a40) == 0x40);
    static_assert(offsetof(DeathAction, fts) == 0x48);

    // ---- further Player views ----------------------------------------------------------
    // Alternatives to Player above (same object, different range): pick the one that
    // covers the fields you read so the Readable(sizeof) probe stays the modelled prefix.

    // Controller shells: the object starts with its vtable pointer.
    struct IkControlVTable;
    struct HealthControlVTable;

    struct IkController : EngineObject {
        IkControlVTable* vtable;            // +0x0
    };
    struct HealthController : EngineObject {
        HealthControlVTable* vtable;        // +0x0
    };

    // The weapon-IK controller pointer.
    struct PlayerIkView : EngineObject {
        std::uint8_t  reserved000[0x2fc8];
        IkController* ikController;         // +0x2fc8
    };
    static_assert(offsetof(PlayerIkView, ikController) == 0x2fc8);

    // The skeleton-override byte and the health object.
    struct PlayerBodyView : EngineObject {
        std::uint8_t      reserved000[0x608];
        std::uint8_t      skeleton;          // +0x608  rig override (1 Ellie, 2 Abby)
        std::uint8_t      reserved609[0x610 - 0x609];
        HealthController* health;           // +0x610  health object
    };
    static_assert(offsetof(PlayerBodyView, skeleton) == 0x608);
    static_assert(offsetof(PlayerBodyView, health) == 0x610);

    // The gun-side word (1 = default, 0 = swapped).
    struct PlayerGunSideView : EngineObject {
        std::uint8_t  reserved000[0x4820];
        std::uint32_t gunSide;              // +0x4820
    };
    static_assert(offsetof(PlayerGunSideView, gunSide) == 0x4820);

    // The animation-parameter blob pointer.
    struct PlayerAnimParamsView : EngineObject {
        std::uint8_t   reserved000[0x50b8];
        AnimParamBlob* animParams;          // +0x50b8
    };
    static_assert(offsetof(PlayerAnimParamsView, animParams) == 0x50b8);

    // ---- controller vtables the mod calls through (named slots, no magic offsets) ------
    using ObjectGetterFn = std::uintptr_t(__fastcall*)(std::uintptr_t);
    using FloatGetterFn  = float(__fastcall*)(std::uintptr_t);
    using HealthNotifyFn = void(__fastcall*)(std::uintptr_t);

    struct PlayerVTable : EngineObject {
        std::uint8_t   reserved000[::engine::vtable_slots::character::kHeldWeapon];
        ObjectGetterFn getNpcWeapon;         // +0xD38
        std::uint8_t   reservedD40[
            ::engine::vtable_slots::character::kMeleeAction
            - (::engine::vtable_slots::character::kHeldWeapon + sizeof(std::uintptr_t))];
        ObjectGetterFn getMeleeAction;       // +0xE90
        std::uint8_t   reservedE98[0x1180 - ::engine::vtable_slots::character::kMeleeAction - sizeof(std::uintptr_t)];
        ObjectGetterFn getHealthController;  // +0x1180
    };
    static_assert(offsetof(PlayerVTable, getNpcWeapon) == ::engine::vtable_slots::character::kHeldWeapon);
    static_assert(offsetof(PlayerVTable, getMeleeAction) == ::engine::vtable_slots::character::kMeleeAction);
    static_assert(offsetof(PlayerVTable, getHealthController) == 0x1180);

    struct IkControlVTable : EngineObject {
        std::uint8_t   reserved000[0x238];
        FloatGetterFn  getFade;             // +0x238
    };
    static_assert(offsetof(IkControlVTable, getFade) == 0x238);

    struct HealthControlVTable : EngineObject {
        std::uint8_t   reserved000[0x30];
        HealthNotifyFn notify;              // +0x30
    };
    static_assert(offsetof(HealthControlVTable, notify) == 0x30);

    // ---- process list / GUI owner guards (net-patches) ---------------------------------    // One node of the engine process list: the process word at +0x8.
    struct ProcessListNode : EngineObject {
        std::uint8_t   reserved0[0x8];
        Process*       process;            // +0x8
    };
    static_assert(offsetof(ProcessListNode, process) == 0x8);

    // The list object: the guarded head the singleton relink returns.
    struct ProcessList : EngineObject {
        std::uint8_t   reserved000[0x481568];
        ProcessListNode* head;             // +0x481568
    };
    static_assert(offsetof(ProcessList, head) == 0x481568);

    // The GUI2 owner vtable slot the call guard validates (purecall check).
    struct OwnerVTable : EngineObject {
        std::uint8_t   reserved00[0x30];
        void*          slot30;             // +0x30
    };
    static_assert(offsetof(OwnerVTable, slot30) == 0x30);

    // The owner object field the tail guard clears.
    struct OwnerTail : EngineObject {
        std::uint8_t   reserved00[0x98];
        void*          field98;            // +0x98
    };
    static_assert(offsetof(OwnerTail, field98) == 0x98);

    // The approximation-path manager the tap guard validates: its mask word at +0x20.
    struct ApproxPathManager : EngineObject {
        std::uint8_t   reserved00[0x20];
        std::uint64_t  mask;             // +0x20
    };
    static_assert(offsetof(ApproxPathManager, mask) == 0x20);

    // ---- physics composite + joint cache (net-hooks guards) ----------------------------
    // One body record of a composite (stride 0x110): its record index at +0x86.
    struct CompositeBodyRecord : EngineObject {
        std::uint8_t  reserved00[0x86];
        std::uint16_t recordIndex;         // +0x86
        std::uint8_t  reserved88[0x110 - 0x88];
    };
    static_assert(sizeof(CompositeBodyRecord) == 0x110);
    static_assert(offsetof(CompositeBodyRecord, recordIndex) == 0x86);

    // The composite body array owner the phys-fx bind guard validates.
    struct CompositeBody : EngineObject {
        std::uint8_t   reserved00[0x8];
        void*          owner;             // +0x8
        std::uint8_t   reserved10[0x14 - 0x10];
        std::uint32_t  count;             // +0x14  numBodies
        std::uint32_t  cap;               // +0x18  maxBodies
        std::uint8_t   reserved1C[0x60 - 0x1c];
        CompositeBodyRecord* bodies;      // +0x60
        std::uint8_t   reserved68[0xD8 - 0x68];
        void*          records;           // +0xD8
        void*          joints;            // +0xE0
    };
    static_assert(offsetof(CompositeBody, owner) == 0x8);
    static_assert(offsetof(CompositeBody, count) == 0x14);
    static_assert(offsetof(CompositeBody, cap) == 0x18);
    static_assert(offsetof(CompositeBody, bodies) == 0x60);
    static_assert(offsetof(CompositeBody, records) == 0xD8);
    static_assert(offsetof(CompositeBody, joints) == 0xE0);

    // The joint cache's joint count (the joint-index guard bound).
    struct JointCache : EngineObject {
        std::uint8_t  reserved00[0x48];
        std::uint64_t jointCount;         // +0x48
    };
    static_assert(offsetof(JointCache, jointCount) == 0x48);

    // The leg-IK modifier: a handle slot and an id resolved to the owning process.
    struct LegModifier : EngineObject {
        std::uint8_t   reserved00[0x38];
        HandleSlot*    handleSlot;        // +0x38
        std::uint32_t  id;                // +0x40
    };
    static_assert(offsetof(LegModifier, handleSlot) == 0x38);
    static_assert(offsetof(LegModifier, id) == 0x40);

    // The foot-plant IK parameters the puppet guard zeroes (the fields are
    // float bit patterns; the named ones are the engine's own defaults).
    struct FootPlantParams : EngineObject {
        std::uint32_t weight;             // +0x0   0.0f
        std::uint32_t blend;              // +0x4   0.2f
        std::uint32_t field08;            // +0x8
        std::uint32_t field0C;            // +0xc
        std::uint32_t exit;               // +0x10  0.05f
    };
    static_assert(offsetof(FootPlantParams, blend) == 0x4);
    static_assert(offsetof(FootPlantParams, exit) == 0x10);

    // The puppet root-locator copy: the guard copies 32 bytes from +0x130 to +0x1E20.
    struct PuppetRoot : EngineObject {
        std::uint8_t reserved000[0x130];
        std::uint8_t src[32];             // +0x130
        std::uint8_t reserved150[0x1E20 - 0x150];
        std::uint8_t dst[32];             // +0x1E20
    };
    static_assert(offsetof(PuppetRoot, src) == 0x130);
    static_assert(offsetof(PuppetRoot, dst) == 0x1E20);

} // namespace engine::types
