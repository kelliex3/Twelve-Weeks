#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>
#include <cstring>

#include "sid/sid.hpp"

// Typed views of the engine's runtime light tables, used by the Part I fire
// flicker (gameplay/p1-fire-flicker.cpp).
//
// Two indirections are involved:
//
//   region manager (addresses::kRegionManager, a pointer global)
//     -> level objects (+0x1c8 count, +0x1d0 array)
//        -> runtime light tables (+0x120, +0x148 count)
//           -> table 0 (+0x10 point count, +0x28 point records)
//              -> point light record (0x54 bytes; intensity at +0x44)
//
// The engine's animated-light update works on exactly these runtime records, so
// a write here is what the renderer sees. Only the fields the mod touches are
// modelled; each struct is a view and stops after its last field.
namespace engine::types {

    // One point light record (stride 0x54). Positions are the record's world
    // point; intensity is the scalar the flicker writes.
    struct PointLight : EngineObject {
        std::uint8_t  reserved00[0x0c];  ///< <c>0x00</c>: colour / type prefix
        float         x;                  ///< <c>0x0c</c>: position x
        float         y;                  ///< <c>0x10</c>: position y
        float         z;                  ///< <c>0x14</c>: position z
        std::uint8_t  reserved18[0x30 - 0x18];
        std::uint32_t flags;              ///< <c>0x30</c>: light flags
        float         radius;             ///< <c>0x34</c>: radius
        std::uint8_t  reserved38[0x44 - 0x38];
        float         intensity;          ///< <c>0x44</c>: intensity (flicker target)
        std::uint8_t  reserved48[0x4c - 0x48];
        float         volumetricScale;    ///< <c>0x4c</c>: volumetric scale word
        std::uint8_t  reserved50[0x54 - 0x50];

        // True when the two records agree everywhere the dev fire probe does not
        // write (intensity and the volumetric scale). The whole record is
        // compared with those two fields neutralised, so the layout stays owned
        // here instead of leaking raw offsets into the caller.
        bool SameExceptProbeFields(const PointLight& other) const noexcept
        {
            PointLight a = *this, b = other;
            a.intensity = b.intensity = 0.0f;
            a.volumetricScale = b.volumetricScale = 0.0f;
            return std::memcmp(&a, &b, sizeof a) == 0;
        }
    };
    static_assert(sizeof(PointLight) == 0x54);
    static_assert(offsetof(PointLight, x) == 0x0c);
    static_assert(offsetof(PointLight, y) == 0x10);
    static_assert(offsetof(PointLight, z) == 0x14);
    static_assert(offsetof(PointLight, flags) == 0x30);
    static_assert(offsetof(PointLight, radius) == 0x34);
    static_assert(offsetof(PointLight, intensity) == 0x44);
    static_assert(offsetof(PointLight, volumetricScale) == 0x4c);

    // One photo-mode stage light slot (stride 0x70) in the photo manager's
    // +0xd40 array. customize-stage fills it from the pure LightSlot rules.
    struct PhotoLightSlot : EngineObject {
        std::uint32_t enabled;             ///< <c>0x00</c>
        std::uint8_t  reserved04[0x0c];
        Vector3       position;            ///< <c>0x10</c>
        float         positionW;           ///< <c>0x1c</c>
        Vector3       target;              ///< <c>0x20</c>
        float         targetW;             ///< <c>0x2c</c>
        Vector3       color;               ///< <c>0x30</c>
        std::uint8_t  reserved3C[4];
        float         intensity;           ///< <c>0x40</c>
        float         intensityScale;      ///< <c>0x44</c>
        float         cone;                ///< <c>0x48</c>
        float         coneInner;           ///< <c>0x4c</c>
        float         soft;                ///< <c>0x50</c>
        std::uint32_t shadows;             ///< <c>0x54</c>
        std::uint8_t  reserved58[0x0c];
        float         bias;                ///< <c>0x64</c>
        std::uint8_t  reserved68[8];
    };
    static_assert(sizeof(PhotoLightSlot) == 0x70);
    static_assert(offsetof(PhotoLightSlot, enabled) == 0x00);
    static_assert(offsetof(PhotoLightSlot, position) == 0x10);
    static_assert(offsetof(PhotoLightSlot, target) == 0x20);
    static_assert(offsetof(PhotoLightSlot, color) == 0x30);
    static_assert(offsetof(PhotoLightSlot, intensity) == 0x40);
    static_assert(offsetof(PhotoLightSlot, cone) == 0x48);
    static_assert(offsetof(PhotoLightSlot, soft) == 0x50);
    static_assert(offsetof(PhotoLightSlot, shadows) == 0x54);
    static_assert(offsetof(PhotoLightSlot, bias) == 0x64);

    // The photo-mode manager: the three stage light slots at +0xd40.
    struct PhotoManager : EngineObject {
        std::uint8_t   reserved000[0xd40];
        PhotoLightSlot lights[3];   ///< <c>0xd40</c>
    };
    static_assert(offsetof(PhotoManager, lights) == 0xd40);

    // One runtime light table (a 0x68-byte copy made at login). The mod reads
    // version / counts / the point record array only.
    struct LightTable : EngineObject {
        std::uint32_t version;        ///< <c>0x00</c>: 0xa = runtime copy, 0xb = pak table
        std::uint8_t  reserved04[0x10 - 0x04];
        std::uint32_t pointCount;     ///< <c>0x10</c>: point light count
        std::uint32_t spotCount;      ///< <c>0x14</c>: spot light count
        std::uint32_t orthoCount;     ///< <c>0x18</c>: ortho light count
        std::uint8_t  reserved1C[0x28 - 0x1c];
        PointLight*   points;         ///< <c>0x28</c>: point record array
        std::uint8_t  reserved30[0x68 - 0x30];  ///< <c>0x30</c>: rest of the runtime copy
    };
    static_assert(sizeof(LightTable) == 0x68);
    static_assert(offsetof(LightTable, version) == 0x00);
    static_assert(offsetof(LightTable, pointCount) == 0x10);
    static_assert(offsetof(LightTable, spotCount) == 0x14);
    static_assert(offsetof(LightTable, orthoCount) == 0x18);
    static_assert(offsetof(LightTable, points) == 0x28);

    // A level object: the pak's own tables (+0x118) and the runtime copies
    // (+0x120) the renderer reads.
    struct LevelLightObject : EngineObject {
        std::uint8_t   reserved00[0x118];
        LightTable**   pakTables;       ///< <c>0x118</c>: the pak's tables
        LightTable**   runtimeTables;   ///< <c>0x120</c>: runtime copies
        std::uint8_t   reserved128[0x148 - 0x128];
        std::uint8_t   tableCount;      ///< <c>0x148</c>: runtime table count
        std::uint8_t   reserved149[0x150 - 0x149];
    };
    static_assert(offsetof(LevelLightObject, pakTables) == 0x118);
    static_assert(offsetof(LevelLightObject, runtimeTables) == 0x120);
    static_assert(offsetof(LevelLightObject, tableCount) == 0x148);
    static_assert(sizeof(LevelLightObject) == 0x150);

    // The region manager: a count and an array of level objects.
    struct RegionManager : EngineObject {
        std::uint8_t        reserved00[0x1c8];
        std::uint32_t       levelCount;   ///< <c>0x1c8</c>: level object count
        std::uint32_t       reserved1CC;  ///< <c>0x1cc</c>: padding
        LevelLightObject**  levels;       ///< <c>0x1d0</c>: level object array
    };
    static_assert(offsetof(RegionManager, levelCount) == 0x1c8);
    static_assert(offsetof(RegionManager, levels) == 0x1d0);
    static_assert(sizeof(RegionManager) == 0x1d8);

} // namespace engine::types
