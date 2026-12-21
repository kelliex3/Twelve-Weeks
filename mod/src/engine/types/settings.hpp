#pragma once

#include <cstddef>
#include "engine/types/process.hpp"
#include <cstdint>

// The engine's SettingsControl: the global settings slot pool (the exe global
// registered as addresses::kSettingsControl). Each pool owns a 0x200-byte used
// bitmap; the header behind the pools holds each pool's slot array pointer, the
// per-bucket priority list, the buckets-in-use count and the slot limit.
//
// This is a view, not the full object: it models exactly the byte range the
// settings probe / fail-soft / guard reads, every field carries its engine
// offset, and a static_assert pins it.
namespace engine::types {
    // The fall system's tuning block (dieMin +0x00, speed +0x04, lethalH +0x14, g +0x18).
    struct LethalFallTuning {
        float dieMin;      // +0x00
        float speed[4];    // +0x04
        float lethalH;     // +0x14
        float g;           // +0x18
    };
    static_assert(sizeof(LethalFallTuning) == 0x1c);
    static_assert(offsetof(LethalFallTuning, speed) == 0x04);
    static_assert(offsetof(LethalFallTuning, lethalH) == 0x14);
    static_assert(offsetof(LethalFallTuning, g) == 0x18);


    // Pools (buckets) the control tracks - the ext's 75.
    inline constexpr std::uint32_t kSettingsBuckets = 0x4b;

    // One pool's used bitmap: 0x200 bytes, bit set = slot used.
    struct SettingsPool {
        std::uint64_t used[0x200 / sizeof(std::uint64_t)];  ///< <c>0x00</c>: slot used bits
    };
    static_assert(sizeof(SettingsPool) == 0x200);

    // The header the probe validates as one span (the ext's
    // IsBadReadPtr(obj + 0x9608, 0x390)): slot arrays, priorities, counts.
    struct SettingsHeader {
        void*         slots[kSettingsBuckets];     ///< <c>0x000</c>: pool -> slot array (stride 0xA0)
        std::uint32_t priority[kSettingsBuckets];  ///< <c>0x258</c>: one priority per used bucket
        std::uint32_t bucketCount;                 ///< <c>0x384</c>: buckets in use
        std::uint32_t maxSettings;                 ///< <c>0x388</c>: slot limit (m_maxNumSettings)
        std::uint32_t reserved38c;                 ///< <c>0x38c</c>: the validated span runs to 0x390
    };
    static_assert(offsetof(SettingsHeader, priority) == 0x258);
    static_assert(offsetof(SettingsHeader, bucketCount) == 0x384);
    static_assert(offsetof(SettingsHeader, maxSettings) == 0x388);
    static_assert(sizeof(SettingsHeader) == 0x390);

    struct SettingsControl {
        SettingsPool  pools[kSettingsBuckets];  ///< <c>0x0000</c>: one used bitmap per pool
        std::uint8_t  reserved9600[0x9608 - kSettingsBuckets * 0x200];  ///< <c>0x9600</c>
        SettingsHeader header;                 ///< <c>0x9608</c>: slot arrays, priorities, counts
    };
    static_assert(offsetof(SettingsControl, header) == 0x9608);
    static_assert(offsetof(SettingsControl, header) + offsetof(SettingsHeader, maxSettings) == 0x9990);

    // The settings pool object the VOIP owner reads: a ready flag and the
    // per-group user scale (group <= 0x40).
    struct VoipGroupSettings : EngineObject {
        std::uint8_t reserved000[0x80];
        std::uint8_t ready;              // +0x80
        std::uint8_t reserved081[0x1d8f8 - 0x81];
        float        groupScale[0x41];    // +0x1d8f8
    };
    static_assert(offsetof(VoipGroupSettings, ready) == 0x80);
    static_assert(offsetof(VoipGroupSettings, groupScale) == 0x1d8f8);

    // One sound bank in the VOIP owner's list: its magic ('SBlk'), entry count
    // and the next bank.
    struct SoundBank : EngineObject {
        std::uint32_t  magic;        // +0x000
        std::uint8_t   reserved004[0x1d8 - 0x04];
        std::uint16_t  count;        // +0x1d8
        std::uint8_t   reserved1da[0x1e8 - 0x1da];
        SoundBank*     next;         // +0x1e8
    };
    static_assert(offsetof(SoundBank, count) == 0x1d8);
    static_assert(offsetof(SoundBank, next) == 0x1e8);
    inline constexpr std::uint32_t kSoundBankMagic = 0x6b6c4253u;   // 'SBlk'

} // namespace engine::types
