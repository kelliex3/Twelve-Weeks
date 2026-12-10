#pragma once

#include "engine/input/pad/pad-act.hpp"

#include <atomic>
#include <cstdint>

// The command-watch table of the virtual pad (ext padinj_w), shared by
// pad.cpp's hook bodies and pad-commands.cpp. pad.hpp stays the public API;
// this is the internal contract between the pad modules.
namespace engine::pad {

    constexpr int kMaxEntries = 8;   // command-table entries per watch
    constexpr int kMaxWatches = 48;

    // The engine's command-table entry kinds: press kinds win, then the
    // alternate press kinds, then the held kinds.
    enum CommandKind : uint32_t {
        kKindHeld     = 2,
        kKindHeldAlt  = 4,
        kKindPress    = 8,
        kKindPressAlt = 0x20,
    };

    // The input-bit field: one bit per engine input, OR-ed across a command's
    // entries. Bit 63 is the engine's "must not be injected" marker.
    inline constexpr uint64_t kMaskNotInjectable = 1ull << 63;

    inline uint64_t LowestBit(uint64_t mask) noexcept { return mask & (~mask + 1); }
    inline bool Injectable(uint64_t mask) noexcept { return mask && !(mask & kMaskNotInjectable); }

    // One entry of the engine command table.
    struct CommandEntry {
        uint32_t kind;       // CommandKind
        float    threshold;
        uint64_t mask;       // input bit(s), see kMaskNotInjectable
    };
    static_assert(sizeof(CommandEntry) == 16);

    // One watched command.
    struct CommandWatch {
        uint64_t              sid = 0;
        char                  name[24]{};
        std::atomic<uint64_t> mask{ 0 };   // learned input bitfield (bit 63 never injectable)
        uint32_t              kind = 0;
        std::atomic<void*>    joypad{ nullptr };
        std::atomic<uint32_t> readsTrue{ 0 };
        std::atomic<uint32_t> readsAll{ 0 };
        uint64_t              learnedMs = 0;
        std::atomic<uint64_t> seenMs{ 0 };
        std::atomic<int>      learnLog{ 0 };
        uint32_t              entryCount = 0;
        CommandEntry          entries[kMaxEntries]{};
        activity::AnswerSlot  si[2]{};   // Steam Input answer baseline per joypad
    };

    namespace commands {

        CommandWatch* Find(uint64_t sid);
        void          WatchDefaults();   // the melee / dodge / common watches
        // Learn a command's input bit from the engine command table (reader hook).
        void          Learn(CommandWatch* w, void* joypad, uint32_t count, const uint8_t* entries);
        CommandWatch* Melee();          // the melee-attack watch, null = none
        uint64_t      DodgeMask();       // every dodge watch entry's bit
        int           IndexOf(CommandWatch* w);
        void          LogLearned();      // the per-frame "learned ..." lines

        // pad.cpp: record the learned joypad (Learn calls it).
        void NotePrimaryJoypad(void* joypad, uint64_t learnedMs);

    } // namespace commands

} // namespace engine::pad
