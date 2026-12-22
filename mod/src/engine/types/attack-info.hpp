#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// Typed view of the engine AttackInfo the mod builds (net::engine::FireAttack)
// and reads in the hit / melee hooks. Modelled from the offsets those owners
// use; the trailing reserve reaches the 2700-byte buffer the mod allocates.
namespace engine::types {

    // The hit-type byte at +0x9B4: 0x9 is the headshot value the mod reads, and
    // bit 5 (0x20) is the predicted-lethal bit it ORs in for one handler call.
    union AttackHitFlags {
        std::uint8_t raw;
        struct {
            std::uint8_t reserved0       : 5;
            std::uint8_t predictedLethal : 1;   // 0x20
            std::uint8_t reserved6       : 2;
        };

        bool Headshot() const noexcept { return raw == 0x9; }
    };
    static_assert(sizeof(AttackHitFlags) == 1);

    // One hit entry of the damage info (ext: +0x44 u32 entry count, entries of
    // 0x50 at +0x110): world hit point, collision handle, body/joint name and
    // damage. Filled by the bullet hit / shotgun per-target paths.
    struct AttackHitEntry : EngineObject {
        float         worldPoint[4];       // +0x00  vec4 world hit point
        std::uint8_t  reserved10[0x30 - 0x10];
        std::uint64_t collisionHandle;     // +0x30
        std::uint64_t bodyName;            // +0x38  attach / joint name sid
        float         damage;              // +0x40
        std::uint8_t  reserved44[0x50 - 0x44];
    };
    static_assert(sizeof(AttackHitEntry) == 0x50);
    static_assert(offsetof(AttackHitEntry, collisionHandle) == 0x30);
    static_assert(offsetof(AttackHitEntry, bodyName) == 0x38);
    static_assert(offsetof(AttackHitEntry, damage) == 0x40);

    struct AttackInfo : EngineObject {
        std::uint8_t   reserved00[0x08];
        HandleSlot*    attackerHandle;    // +0x08
        std::uint32_t  attackerInstance;  // +0x10
        std::uint8_t   reserved14[0x18 - 0x14];
        std::uint32_t  kind;              // +0x18
        std::uint8_t   reserved1C[0x20 - 0x1c];
        std::uint64_t  weapon;            // +0x20
        std::uint64_t  ammo;              // +0x28
        std::uint8_t   reserved30[0x40 - 0x30];
        float          damage;            // +0x40
        std::uint32_t  hitCount;          // +0x44  hit entries in the damage info
        std::uint8_t   reserved48[0x110 - 0x48];
        // net-engine writes a transform block here; the ext reads the hit-entry
        // array at this offset (AttackHitEntry, 0x50 each, count at +0x44).
        std::uint8_t   targetXform[0x50];  // +0x110
        std::uint8_t   reserved160[0x8E0 - 0x160];
        std::uint8_t   targetXform2[0x50]; // +0x8E0  (net-engine transform write)
        std::uint8_t   reserved930[0x950 - 0x930];
        std::uint8_t   attackerXform[0x50];// +0x950  (net-engine transform write)
        std::uint32_t  projectileType;     // +0x9A0
        std::uint8_t   reserved9A4[0x9A8 - 0x9A4];
        std::uint64_t  weapon2;            // +0x9A8
        std::uint8_t   reserved9B0[0x9B4 - 0x9B0];
        AttackHitFlags hitFlags;          // +0x9B4
        std::uint8_t   reserved9B5[0xA8C - 0x9B5];   // 2700 modelled + ABI padding to 8
    };
    // The engine buffer is 2700 bytes (the mod allocates exactly that).
    inline constexpr std::size_t kAttackInfoBytes = 2700;
    static_assert(sizeof(AttackInfo) == 2704);
    static_assert(offsetof(AttackInfo, attackerHandle) == 0x08);
    static_assert(offsetof(AttackInfo, attackerInstance) == 0x10);
    static_assert(offsetof(AttackInfo, kind) == 0x18);
    static_assert(offsetof(AttackInfo, weapon) == 0x20);
    static_assert(offsetof(AttackInfo, ammo) == 0x28);
    static_assert(offsetof(AttackInfo, damage) == 0x40);
    static_assert(offsetof(AttackInfo, hitCount) == 0x44);
    static_assert(offsetof(AttackInfo, targetXform) == 0x110);
    static_assert(offsetof(AttackInfo, targetXform2) == 0x8E0);
    static_assert(offsetof(AttackInfo, attackerXform) == 0x950);
    static_assert(offsetof(AttackInfo, projectileType) == 0x9A0);
    static_assert(offsetof(AttackInfo, weapon2) == 0x9A8);
    static_assert(offsetof(AttackInfo, hitFlags) == 0x9B4);

} // namespace engine::types
