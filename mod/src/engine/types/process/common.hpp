#pragma once

// The shared base: EngineObject, forward declarations and mesh caps.
// Part of engine/types/process.hpp; include that umbrella header, not this file directly.

#include "engine/types/process/common.hpp"

namespace engine::types {


    // Defined later in this header or in a sibling view header; referenced as
    // pointers by the early structs.
    struct AttachSystem;
    struct Process;
    struct AimControl;
    struct ArrowController;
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
} // namespace engine::types
