#pragma once

#include <cstddef>
#include <cstdint>

// The engine Subtitles singleton and its line queue (documented in
// engine/core/diag/sub-diag.cpp, the ext's exe+0x8d38010 + 0x20c78 / +0x22ef9).
// Every field is static_assert-pinned.
// Twelve-Weeks-Main carries no subtitle layout source (its subtitle references
// are voice-line text tooling only), so these offsets stay engine-data derived.
namespace engine::types {

    struct SubtitleSlot {
        std::uint64_t id;                   ///< <c>0x00</c>: shown voice id (0 = gone)
        std::uint8_t  reserved08[0xd8 - 0x08];
    };
    static_assert(offsetof(SubtitleSlot, id) == 0x00);
    static_assert(sizeof(SubtitleSlot) == 0xd8);

    // The subtitle line queue the ext validates as one 0xfe0-byte span: the
    // two displayed slots, then the queued / displayed counts.
    struct SubtitleQueue {
        std::uint8_t reserved000[0xe00];
        SubtitleSlot slots[2];              ///< <c>0xe00</c>: the displayed slots
        std::uint8_t reservedBeyondSlots[0xfb8 - (0xe00 + 2 * 0xd8)];
        std::int32_t queued;                ///< <c>0xfb8</c>: lines queued
        std::int32_t displayed;             ///< <c>0xfbc</c>: lines displayed
        std::uint8_t reservedFC0[0xfe0 - 0xfc0];
    };
    static_assert(offsetof(SubtitleQueue, slots) == 0xe00);
    static_assert(offsetof(SubtitleQueue, queued) == 0xfb8);
    static_assert(offsetof(SubtitleQueue, displayed) == 0xfbc);
    static_assert(sizeof(SubtitleQueue) == 0xfe0);

    // The Subtitles singleton at engine::addresses::kSubtitles: the line queue at
    // +0x20c78 and the mode byte at +0x22ef9 (the ext's exe+0x8d38010 +
    // 0x20c78 / exe+0x8d5af09).
    struct Subtitles {
        std::uint8_t  reserved00000[0x20c78];
        SubtitleQueue queue;                ///< <c>0x20c78</c>: the line queue
        std::uint8_t  reservedToMode[0x22ef9 - (0x20c78 + 0xfe0)];
        std::uint8_t  modeByte;             ///< <c>0x22ef9</c>: subtitle mode
    };
    static_assert(offsetof(Subtitles, queue) == 0x20c78);
    static_assert(offsetof(Subtitles, modeByte) == 0x22ef9);

    // One entry as Subtitles::Show receives it (a pointer into the queue).
    struct SubtitleShowEntry {
        std::uint64_t sid;                  ///< <c>0x00</c>: subtitle id
        std::uint8_t  reserved08[0x35 - 0x08];
        std::uint8_t  flag35;               ///< <c>0x35</c>
        std::uint8_t  reserved36[0x58 - 0x36];
        std::uint64_t uniqueId;             ///< <c>0x58</c>: voice unique id
        const char*   text;                 ///< <c>0x60</c>: the subtitle text
        std::uint8_t  flag68;               ///< <c>0x68</c>
        std::uint8_t  reserved69[0x70 - 0x69];
    };
    static_assert(offsetof(SubtitleShowEntry, sid) == 0x00);
    static_assert(offsetof(SubtitleShowEntry, flag35) == 0x35);
    static_assert(offsetof(SubtitleShowEntry, uniqueId) == 0x58);
    static_assert(offsetof(SubtitleShowEntry, text) == 0x60);
    static_assert(offsetof(SubtitleShowEntry, flag68) == 0x68);

} // namespace engine::types
