#pragma once

#include "engine/types/process.hpp"

#include <cstddef>
#include <cstdint>

// Typed views of an animation control and its layer table, and the few layer
// fields a weight fade touches. Modelled from the ext's mhr_wp_scan / mhr_wp_fade
// (tools/ext/melee_hitreact.c), which walk the same memory by raw offsets.
//
// The layout is only what those functions read / write; each struct stops after
// its last modelled field, so a game update that moves something past it fails
// its static_assert instead of reading garbage.
namespace engine::types {

    // One entry of the layer table (0x20 bytes), as mhr_wp_scan walks it.
    struct AnimLayerEntry {
        std::uint64_t sid;         // +0x00  layer name id
        std::uint8_t* layer;       // +0x08  the layer object
        std::uint8_t  reserved10[4];
        std::uint8_t  inUse;       // +0x14
        std::uint8_t  reserved15[0x20 - 0x15];
    };
    static_assert(sizeof(AnimLayerEntry) == 0x20);
    static_assert(offsetof(AnimLayerEntry, sid) == 0x00);
    static_assert(offsetof(AnimLayerEntry, layer) == 0x08);
    static_assert(offsetof(AnimLayerEntry, inUse) == 0x14);

    // The animation control prefix: layer count and layer table.
    struct AnimControl {
        std::uint8_t    reserved00[0x20];
        std::uint32_t   layerCount;   // +0x20
        std::uint32_t   reserved24;
        AnimLayerEntry* layers;       // +0x28
        std::uint8_t    reserved30[0x60 - 0x30];
        std::uint64_t*  holder;       // +0x60 the current animation holder
    };
    static_assert(offsetof(AnimControl, layerCount) == 0x20);
    static_assert(offsetof(AnimControl, layers) == 0x28);
    static_assert(offsetof(AnimControl, holder) == 0x60);

    struct AnimTable;   // opaque: handed whole to the engine's lookup

    // A playing animation instance: the vtable-bearing object at +0 and the
    // clip sid at +0x78 (paired-probe reads both).
    struct AnimInstance : EngineObject {
        void*         object;      // +0x00 the object whose vtable resolves the phase
        std::uint8_t  reserved08[0x78 - 0x08];
        std::uint64_t animSid;     // +0x78
    };
    static_assert(offsetof(AnimInstance, animSid) == 0x78);

    // A layer's base fields (mhr_wp_fade writes +0x2c/+0x30/+0x34/+0x48 and
    // reads +0x44). `type` 1 = simple, 2 = state. Names follow paired.c: +0x2c
    // timer left, +0x30 length, +0x34 start, +0x48 target; +0x40 the engine's
    // ramped weight; +0x44 current blend = lerp(timer <= 0); effective blend =
    // +0x44 * +0x40. A simple layer's instance (+0x58) is valid while +0x94 is
    // non-zero; a state layer has its instances at +0x638 and count at +0x640.
    // 4-byte packed: the engine object is 0x4c bytes even though the table
    // pointer is 8-byte wide.
#pragma pack(push, 4)
    struct AnimLayerBase {
        std::uint8_t reserved00[0x08];
        std::int32_t type;          // +0x08
        std::uint8_t reserved0c[0x10 - 0x0c];
        AnimTable*     table;       // +0x10 the layer's AnimTable
        std::uint8_t reserved18[0x2c - 0x18];
        float        fadeTimer;     // +0x2c
        float        fadeLen;    // +0x30
        float        fadeStart;       // +0x34
        std::uint8_t reserved38[0x3c - 0x38];
        std::uint8_t f3c;           // +0x3c
        std::uint8_t flag3d;        // +0x3d
        std::uint8_t reserved3e[0x40 - 0x3e];
        float        weight;         // +0x40
        float        blendCur;     // +0x44
        float        fadeTime;  // +0x48
        std::uint8_t reserved4c[0x58 - 0x4c];
        AnimInstance*  inst;        // +0x58 the playing instance (type 1)
        std::uint8_t reserved60[0x94 - 0x60];
        std::int32_t simpleValid;       // +0x94 (type 1)
        std::uint8_t reserved98[0x640 - 0x98];
        std::int32_t stateCount;        // +0x640 (type 2)
    };
    static_assert(offsetof(AnimLayerBase, type) == 0x08);
    static_assert(offsetof(AnimLayerBase, table) == 0x10);
    static_assert(offsetof(AnimLayerBase, fadeTimer) == 0x2c);
    static_assert(offsetof(AnimLayerBase, fadeLen) == 0x30);
    static_assert(offsetof(AnimLayerBase, fadeStart) == 0x34);
    static_assert(offsetof(AnimLayerBase, flag3d) == 0x3d);
    static_assert(offsetof(AnimLayerBase, f3c) == 0x3c);
    static_assert(offsetof(AnimLayerBase, weight) == 0x40);
    static_assert(offsetof(AnimLayerBase, inst) == 0x58);
    static_assert(offsetof(AnimLayerBase, simpleValid) == 0x94);
    static_assert(offsetof(AnimLayerBase, stateCount) == 0x640);
    static_assert(offsetof(AnimLayerBase, blendCur) == 0x44);
    static_assert(offsetof(AnimLayerBase, fadeTime) == 0x48);
#pragma pack(pop)

    // The instance an animation phase-update receives: the layer it updates sits
    // at +0x140 (the agility perk compares it with the local body's base layer).
    struct AnimPhaseInstance {
        std::uint8_t   reserved000[0x140];
        AnimLayerBase* layer;        // +0x140
    };
    static_assert(offsetof(AnimPhaseInstance, layer) == 0x140);

    // A Process's animation control pointer sits just past the modelled
    // Process prefix (+0x1b8): an overlay, like the widget hover view.
    struct ProcessAnim {
        std::uint8_t  reserved000[0x1b8];
        AnimControl*  anim;         // +0x1b8
    };
    static_assert(offsetof(ProcessAnim, anim) == 0x1b8);

    // The anim leaf lookup result the door hook reads: the resolved state at +0x10.
    struct AnimLeafResult {
        std::uint8_t  reserved00[0x10];
        std::uint64_t state;             // +0x10
    };
    static_assert(offsetof(AnimLeafResult, state) == 0x10);

    // The animation-parameter blob the shoulder owner pushes params into. Only
    // the slot high-water counters and the slot allocator state are touched; the
    // engine keeps the high-water in both +0x10 and +0xF8 and the higher wins.
    struct AnimParamBlob {
        std::uint8_t   reserved00[0x10];
        std::uint64_t  paramHigh;     // +0x10
        std::uint8_t   reserved18[0xB8 - 0x18];
        std::uintptr_t slotAlloc;     // +0xB8  opaque allocator word: only its address is passed
        std::uint8_t   reservedC0[0xF8 - 0xC0];
        std::uint64_t  paramHigh2;    // +0xF8
    };
    static_assert(offsetof(AnimParamBlob, paramHigh) == 0x10);
    static_assert(offsetof(AnimParamBlob, slotAlloc) == 0xB8);
    static_assert(offsetof(AnimParamBlob, paramHigh2) == 0xF8);

} // namespace engine::types
