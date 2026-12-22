#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>
#include <cstring>
#include <span>

// Typed views of the animation runtime objects anim-fx reads (tools/ext's
// animation effect track and the joint-modifier grip gate). Only the fields the
// mod touches are modelled; each struct stops after its last field and pins its
// offsets, so a game update that moves something fails its static_assert.

namespace engine::types {

    // Defined further down; referenced as pointers above.
    struct EffectArray;
    struct AnimCmdSink;

    // A clip's timing fields.
    struct AnimClip : EngineObject {
        std::uint8_t  reserved00[0x22];
        std::uint16_t frameCount;      // +0x22
        std::uint8_t  reserved24[0x2c - 0x24];
        float         secondsPerFrame; // +0x2c
    };
    static_assert(offsetof(AnimClip, frameCount) == 0x22);
    static_assert(offsetof(AnimClip, secondsPerFrame) == 0x2c);

    // The animation object an entity plays: its clip, effect array and loop flag.
    struct AnimObject : EngineObject {
        std::uint8_t  reserved00[0x34];
        std::uint8_t  loopFlag;        // +0x34 (bit0 = loop)
        std::uint8_t  reserved35[0x38 - 0x35];
        AnimClip* clip;          // +0x38
        std::uint8_t  reserved40[0x58 - 0x40];
        EffectArray* effects;       // +0x58 the effect-track array
    };
    static_assert(offsetof(AnimObject, loopFlag) == 0x34);
    static_assert(offsetof(AnimObject, clip) == 0x38);
    static_assert(offsetof(AnimObject, effects) == 0x58);

    // The effect-track array header.
    struct EffectArray : EngineObject {
        std::uint8_t  reserved00[0x10];
        std::int32_t  count;          // +0x10
    };
    static_assert(offsetof(EffectArray, count) == 0x10);

    // Read a typed value from a command buffer at a dword index.
    template <typename T>
    T CmdGet(const std::uint32_t* d, std::uint32_t at) noexcept
    {
        T v{};
        std::memcpy(&v, &d[at], sizeof v);
        return v;
    }

    // Write a typed value into a command buffer at a dword index.
    template <typename T>
    void CmdPut(std::uint32_t* d, std::uint32_t at, T v) noexcept
    {
        std::memcpy(&d[at], &v, sizeof v);
    }

    // A command buffer under construction: a dword cursor over CmdPut.
    struct AnimCmdWriter : EngineObject {
        std::uint32_t* d = nullptr;
        std::uint32_t  n = 0;

        void Put(std::uint32_t v) noexcept { CmdPut(d, n, v); ++n; }
        // a 64-bit value across two dwords
        void Put64(std::uint64_t v) noexcept { CmdPut(d, n, v); n += 2; }
        void PutF32(float f) noexcept { CmdPut(d, n, f); ++n; }
    };

    // The command-list descriptor a replay reads and advances: the command
    // buffer, its read cursor and the two slots cleared after a commit.
    struct AnimCmdListDesc : EngineObject {
        AnimCmdSink* commands;    // +0x00
        std::uint32_t  reserved08;
        std::uint32_t  cursor;      // +0x0c
        void*          headerSlot;  // +0x10 opaque descriptor slot, NOT an effect-list pointer
        std::uint32_t  state;       // +0x18
        std::uint32_t  reserved1c;
    };
    static_assert(offsetof(AnimCmdListDesc, cursor) == 0x0c);
    static_assert(offsetof(AnimCmdListDesc, headerSlot) == 0x10);
    static_assert(offsetof(AnimCmdListDesc, state) == 0x18);

    // The command-list sink the engine fills each frame.
    struct AnimCmdSink : EngineObject {
        std::uint8_t  reserved00[0x08];
        std::uint32_t capacity;       // +0x08
        std::uint32_t count;          // +0x0c
    };
    static_assert(offsetof(AnimCmdSink, capacity) == 0x08);
    static_assert(offsetof(AnimCmdSink, count) == 0x0c);

    // A joint-modifier: its eased weight and the spring that drives it.
    struct JointModifier : EngineObject {
        std::uint8_t reserved00[0x24];
        float        accum;           // +0x24
        float        weight;          // +0x28
        float        seed;            // +0x2c (slot15 re-zeroes it)
        std::uint8_t reserved30[0x34 - 0x30];
        float        ramp;            // +0x34
        std::uint8_t reserved38[0x3c - 0x38];
        float        spring;          // +0x3c
        float        springK;         // +0x40
        float        springD;         // +0x44
    };
    static_assert(offsetof(JointModifier, accum) == 0x24);
    static_assert(offsetof(JointModifier, weight) == 0x28);
    static_assert(offsetof(JointModifier, seed) == 0x2c);
    static_assert(offsetof(JointModifier, ramp) == 0x34);
    static_assert(offsetof(JointModifier, spring) == 0x3c);
    static_assert(offsetof(JointModifier, springK) == 0x40);
    static_assert(offsetof(JointModifier, springD) == 0x44);

    struct BlendNode;

    // The modifier container: a pointer table, and one blend node after it.
    struct ModifierContainer : EngineObject {
        std::uint8_t    reserved00[0x10];
        JointModifier** entries;      // +0x10
        std::uint8_t    reserved18[0x50 - 0x18];
        BlendNode*      blend;         // +0x50
    };
    static_assert(offsetof(ModifierContainer, entries) == 0x10);
    static_assert(offsetof(ModifierContainer, blend) == 0x50);

    // The blend node behind the modifier.
    struct BlendNode : EngineObject {
        std::uint8_t reserved000[0xa0];
        float        w;               // +0xa0
        std::uint8_t reserved0a4[0x8c0 - 0xa4];
        float        dist;            // +0x8c0
    };
    static_assert(offsetof(BlendNode, w) == 0xa0);
    static_assert(offsetof(BlendNode, dist) == 0x8c0);

    // One entry of a skeleton's local-pose array (48 bytes): the local
    // quaternion at +0x10. Entry 0 is the root, 1..5 are spinea..neck.
    // One bind-pose xform row (p1_skel.py: scale xyz,pad | quat xyzw | pos xyz,pad).
    struct LocalPoseEntry : EngineObject {
        float        scale[4];      // +0x00
        float        quat[4];       // +0x10
        float        pos[4];        // +0x20
    };
    static_assert(offsetof(LocalPoseEntry, quat) == 0x10);
    static_assert(sizeof(LocalPoseEntry) == 0x30);

    struct AnimHierarchy;

    // The skeleton object prefix: its id and the hierarchy it walks.
    struct Skeleton : EngineObject {
        std::uint8_t   reserved00[0x34];
        std::uint32_t  id;          // +0x34 SkeletonId
        std::uint32_t  cachedHierId; // +0x38 the hierarchy id's cached copy (the interpreter re-reads it)
        std::uint8_t   reserved3c[0x50 - 0x3c];
        AnimHierarchy* hierarchy;  // +0x50
    };
    static_assert(offsetof(Skeleton, id) == 0x34);
    static_assert(offsetof(Skeleton, cachedHierId) == 0x38);
    static_assert(offsetof(Skeleton, hierarchy) == 0x50);

    // The hierarchy object: its id (what the interpreter compares), the joint /
    // float / vector counts and the buffer offsets the snapshot service uses.
    //
    // Confirmed by Twelve-Weeks-Main's tools/part1/p1_skel.py (the JOINT_HIERARCHY
    // reader): id +0x04, node count +0x10, animated (xform) count +0x12, the
    // bind-pose block at +0x20 (its "header_size"; 12 floats per animated joint =
    // scale xyzw | quat xyzw | pos xyzw), and the joint/parent hierarchy block at
    // +0x3c.
    struct AnimHierarchy : EngineObject {
        std::uint32_t  reserved0;
        std::uint32_t  id;         // +0x04
        std::uint8_t   reserved8[0x10 - 0x08];
        std::uint16_t  nodeCount;   // +0x10
        std::uint16_t  jointCount;  // +0x12  animated (xform) joints
        std::uint16_t  floatCount;  // +0x14
        std::uint8_t   reserved16[0x18 - 0x16];
        std::uint16_t  vecCount;    // +0x18
        std::uint8_t   reserved1a[0x20 - 0x1a];
        std::uint32_t  bindPoseOff;// +0x20  the bind-pose block
        std::uint32_t  floatOff;   // +0x24
        std::uint8_t   reserved28[0x3c - 0x28];
        std::uint32_t  hierOff;    // +0x3c  the joint/parent hierarchy block
    };

    // The variable blocks the hierarchy offsets point at: plain fields, so a
    // consumer reads bindPose / floats instead of adding raw offsets.
    struct AnimHierarchyBlocks : EngineObject {
        const LocalPoseEntry* bindPose = nullptr;   // null when the header has none
        const float*          floats   = nullptr;   // null when the header has none
        std::uint16_t         jointCount = 0;
        std::uint16_t         floatCount = 0;
    };

    [[nodiscard]] inline AnimHierarchyBlocks BlocksOf(const AnimHierarchy& h) noexcept
    {
        AnimHierarchyBlocks b;
        b.jointCount = h.jointCount;
        b.floatCount = h.floatCount;
        if (h.bindPoseOff)
            b.bindPose = reinterpret_cast<const LocalPoseEntry*>(
                reinterpret_cast<const std::uint8_t*>(&h) + h.bindPoseOff);
        if (h.floatOff)
            b.floats = reinterpret_cast<const float*>(
                reinterpret_cast<const std::uint8_t*>(&h) + h.floatOff);
        return b;
    }
    static_assert(offsetof(AnimHierarchy, id) == 0x04);
    static_assert(offsetof(AnimHierarchy, nodeCount) == 0x10);
    static_assert(offsetof(AnimHierarchy, jointCount) == 0x12);
    static_assert(offsetof(AnimHierarchy, floatCount) == 0x14);
    static_assert(offsetof(AnimHierarchy, vecCount) == 0x18);
    static_assert(offsetof(AnimHierarchy, bindPoseOff) == 0x20);
    static_assert(offsetof(AnimHierarchy, floatOff) == 0x24);
    static_assert(offsetof(AnimHierarchy, hierOff) == 0x3c);

    // One feather-blend table entry.
    struct FeatherBlendEntry : EngineObject {
        std::uint32_t  skelId;     // +0x00
        std::uint32_t  pad;
        std::uint64_t  sid;        // +0x08
    };
    static_assert(offsetof(FeatherBlendEntry, skelId) == 0x00);
    static_assert(offsetof(FeatherBlendEntry, sid) == 0x08);

    // The anim state instance prefix (the offsets the ext confirmed).
    struct AnimStateInstance : EngineObject {
        std::uint8_t  reserved000[0x108];
        std::uint64_t clip;       // +0x108 resolved clip SID
        std::uint8_t  reserved110[0x128 - 0x110];
        float         cursor;     // +0x128 rendered phase (0..1)
        std::uint8_t  reserved12c[0x1b4 - 0x12c];
        std::uint8_t  gate;       // +0x1b4 freeze gate (clear bits 0-3,7 => & 0x70)
        std::uint8_t  reserved1b5[0x1e4 - 0x1b5];
        float         phaseOvr;   // +0x1e4 phase override (engine blanks to -1 each frame)
        std::int32_t  sharedTi;   // +0x1e8 shared-time index; must be < 0
    };
    static_assert(offsetof(AnimStateInstance, clip) == 0x108);
    static_assert(offsetof(AnimStateInstance, cursor) == 0x128);
    static_assert(offsetof(AnimStateInstance, gate) == 0x1b4);
    static_assert(offsetof(AnimStateInstance, phaseOvr) == 0x1e4);
    static_assert(offsetof(AnimStateInstance, sharedTi) == 0x1e8);

    // An animation asset: the name id and skeleton id that key its registration.
    struct AnimAsset : EngineObject {
        std::uint8_t   reserved00[0x18];
        std::uint64_t  nameId;    // +0x18
        std::uint8_t   reserved20[0x50 - 0x20];
        std::uint32_t  skelId;    // +0x50
    };
    static_assert(offsetof(AnimAsset, nameId) == 0x18);
    static_assert(offsetof(AnimAsset, skelId) == 0x50);

    // The 32-byte result an anim-table lookup fills: the ArtItemAnim pointer
    // sits at +0x10 (the table writes its 24-byte result, the caller keeps 32).
    struct ArtItemAnim;   // opaque lookup result

    struct AnimLookupBuffer : EngineObject {
        std::uint8_t   reserved00[0x10];
        ArtItemAnim*   artItemAnim;   // +0x10
        std::uint8_t   reserved18[0x20 - 0x18];
    };
    static_assert(offsetof(AnimLookupBuffer, artItemAnim) == 0x10);
    static_assert(sizeof(AnimLookupBuffer) == 0x20);

    // One vector-channel mask entry (4 floats).
    struct PoseVecMask : EngineObject { float v[4]; };
    static_assert(sizeof(PoseVecMask) == 16);

    // The object a post-anim pass reads its local pose from.
    struct PoseSource : EngineObject {
        std::uint8_t    reserved000[0xe0];
        LocalPoseEntry* entries;    // +0xe0
    };
    static_assert(offsetof(PoseSource, entries) == 0xe0);

    // The post-anim object: the pose source it holds.
    struct PostAnimObject : EngineObject {
        std::uint8_t  reserved000[0x1c0];
        PoseSource* poseSource;  // +0x1c0
    };
    static_assert(offsetof(PostAnimObject, poseSource) == 0x1c0);

} // namespace engine::types
