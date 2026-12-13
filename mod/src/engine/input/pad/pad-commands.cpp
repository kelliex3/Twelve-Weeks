// The command-watch table and its learning (ext padinj_w / Learn / Watch).

#include "engine/input/pad/pad-commands.hpp"

#include "engine/input/pad/pad.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/core/math.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace engine::pad {

    namespace {

        CommandWatch              g_watches[kMaxWatches];
        CommandWatch*             g_meleeWatch = nullptr;
        std::atomic<CommandWatch*> g_dodgeWatches[3]{};



        CommandWatch* FindWatch(uint64_t sid)
        {
            for (CommandWatch& w : g_watches)
                if (w.sid == sid)
                    return &w;
            return nullptr;
        }

        uint64_t DodgeEntryMask(CommandWatch* w)
        {
            uint64_t out = 0;
            if (!w)
                return out;
            for (uint32_t i = 0; i < w->entryCount && i < kMaxEntries; ++i) {
                const uint32_t kind = w->entries[i].kind;
                const uint64_t mask = w->entries[i].mask;
                if ((kind == kKindPress || kind == kKindPressAlt
                        || kind == kKindHeld || kind == kKindHeldAlt)
                    && !(mask & kMaskNotInjectable))
                    out |= mask;
            }
            return out;
        }

    } // namespace

    CommandWatch* Watch(const char* name)
    {
        if (!name || !*name)
            return nullptr;
        const uint64_t sid = ToStringId64(name);
        for (CommandWatch& w : g_watches)
            if (w.sid == sid)
                return &w;
        for (CommandWatch& w : g_watches) {
            if (!w.sid) {
                std::snprintf(w.name, sizeof w.name, "%s", name);
                w.sid = sid;
                return &w;
            }
        }
        return nullptr;
    }

    // Deliberate side effect: one read through the engine's own command reader so
    // the reader hook learns the command's input bit. The answer is not used.
    void ProbeRead(const char* name)
    {
        if (!name || !*name)
            return;
        (void)PADINPUT::JOYPAD_COMMAND_ACTIVE(SID(name));
    }

    uint32_t ReadsTrue(const char* name)
    {
        CommandWatch* w = Watch(name);
        return w ? w->readsTrue.load(std::memory_order_relaxed) : 0;
    }

    namespace commands {

        void WatchDefaults()
        {
            g_meleeWatch = Watch("melee-attack");
            g_dodgeWatches[0].store(Watch("evade"));
            g_dodgeWatches[1].store(Watch("dodge"));
            g_dodgeWatches[2].store(Watch("evade-start"));

            static const char* const kNames[] = {
                "evade", "sprint", "aim", "fire", "crouch-press", "prone-toggle",
                "reload", "interact", "jump", "melee-attack-shiv",
                "weapon-cross-up", "weapon-cross-down", "weapon-cross-left",
                "weapon-cross-right", "fire-press", "fire-hold", "aim-hold"
            };
            for (const char* name : kNames)
                Watch(name);
        }

        CommandWatch* Find(uint64_t sid)
        {
            return FindWatch(sid);
        }

        // Learn the input bit of a command from the engine's own command table. Entries:
        // u32 kind, float threshold, u64 input mask. Press kinds win, then alternate press
        // kinds, then held kinds; the lowest real bit of the first match is the one we
        // inject. Bit 63 marks a mask that must not be injected.
        void Learn(CommandWatch* w, void* jp, uint32_t count, const uint8_t* entries)
        {
            const auto* table = reinterpret_cast<const CommandEntry*>(entries);
            if (!w || count < 1 || count > kMaxEntries
                || !engine::ptr::Readable(table, static_cast<size_t>(count)))
                return;

            uint64_t best = 0;
            uint32_t kind = 0;
            for (int pass = 0; pass < 3 && !best; ++pass) {
                for (uint32_t i = 0; i < count; ++i) {
                    const uint32_t k = table[i].kind;
                    const uint64_t m = table[i].mask;
                    const bool want = pass == 0 ? k == kKindPress
                                    : pass == 1 ? k == kKindPressAlt
                                                : (k == kKindHeld || k == kKindHeldAlt);
                    if (!want || !m || (m & kMaskNotInjectable))
                        continue;
                    best = LowestBit(m);
                    kind = k;
                    break;
                }
            }

            if (best == w->mask.load(std::memory_order_relaxed) &&
                w->joypad.load(std::memory_order_relaxed))
                return;   // keep the first joypad on A/B alternation

            w->entryCount = count;
            for (uint32_t i = 0; i < count; ++i)
                w->entries[i] = table[i];
            w->mask.store(best, std::memory_order_relaxed);
            w->kind = kind;
            w->joypad.store(jp, std::memory_order_relaxed);
            w->learnedMs = ::engine::frame::Ms();
            w->learnLog.store(1, std::memory_order_relaxed);
            if (best)
                NotePrimaryJoypad(jp, w->learnedMs);
        }

        CommandWatch* Melee()
        {
            return g_meleeWatch;
        }

        uint64_t DodgeMask()
        {
            uint64_t dm = 0;
            for (auto& slot : g_dodgeWatches)
                dm |= DodgeEntryMask(slot.load(std::memory_order_relaxed));
            return dm;
        }

        int IndexOf(CommandWatch* w)
        {
            return static_cast<int>(w - g_watches);
        }

        void LogLearned()
        {
            for (CommandWatch& w : g_watches) {
                if (!w.learnLog.exchange(0, std::memory_order_relaxed))
                    continue;
                char buf[400];
                int q = std::snprintf(buf, sizeof buf, "[padinj] learned '%s' on joypad %p: %u entr%s",
                    w.name, w.joypad.load(std::memory_order_relaxed), w.entryCount,
                    w.entryCount == 1 ? "y" : "ies");
                if (q < 0) q = 0;
                if (q > static_cast<int>(sizeof buf) - 1) q = static_cast<int>(sizeof buf) - 1;
                for (uint32_t i = 0; i < w.entryCount && q < static_cast<int>(sizeof buf) - 60; ++i) {
                    const uint64_t mask = w.entries[i].mask;
                    q += std::snprintf(buf + q, sizeof buf - static_cast<size_t>(q),
                        " [kind %u thr %.2f mask %08x%08x]", w.entries[i].kind,
                        w.entries[i].threshold,
                        engine::math::Hi32(mask), engine::math::Lo32(mask));
                    if (q < 0) q = 0;
                }
                std::snprintf(buf + q, sizeof buf - static_cast<size_t>(q),
                    " -> injects input bit %016llx",
                    static_cast<unsigned long long>(w.mask.load(std::memory_order_relaxed)));
                static int logged = 0;
                if (logged++ < 20)
                    TO1_LOG("%s\n", buf);
            }
        }

    } // namespace commands

} // namespace engine::pad
