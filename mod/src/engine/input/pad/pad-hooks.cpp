// The engine Pad hook bodies of the virtual pad (ext the update / reader /
// Steam Input callbacks). Installed by pad.cpp.

#include "engine/input/pad/pad-hooks.hpp"

#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/pad-activity.hpp"
#include "engine/input/pad/pad-apply.hpp"
#include "engine/input/pad/pad-commands.hpp"
#include "engine/input/pad/pad-internal.hpp"
#include "engine/input/pad/pad-raw.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace engine::pad {

    // Defined here (the Update hook writes it), read by Tick in pad.cpp.
    std::atomic<uint32_t> g_updateOther{ 0 };

    namespace hooks {

        namespace {

            // The watch whose reader call is in flight on this thread, for the
            // return-value probe.
            thread_local CommandWatch* t_pendingReadWatch = nullptr;

            // The command reader's stack arguments at the hook entry, by name
            // instead of ctx.rsp + a raw offset. [rsp+0x20] is the entry array.
            struct ReaderStack {
                uint8_t        reserved00[0x20];
                const uint8_t* entries;   // +0x20
            };
            static_assert(offsetof(ReaderStack, entries) == 0x20);

            // One reader call: the register arguments and the stack array.
            struct ReaderArgs {
                void*          joypad = nullptr;    // rcx
                uint64_t       sid = 0;             // r8
                uint32_t       count = 0;           // r9
                const uint8_t* entries = nullptr;   // [rsp+0x20]
            };

        } // namespace

        void UpdateCall(SafetyHookContext& ctx)
        {
            void* jp = reinterpret_cast<void*>(ctx.rcx);
            uint8_t* pad = reinterpret_cast<uint8_t*>(ctx.rdx);
            const uint64_t now = engine::frame::Ms();

            // Every Joypad::Update call is a real-input source, whatever joypad it is
            // for. Read the device BEFORE Apply() so a dev bot's injected press never
            // masquerades as player pad activity.
            if (jp && engine::ptr::Readable(pad, sizeof(Pad))) {
                const Pad* pd = reinterpret_cast<const Pad*>(pad);
                const uint64_t bm = engine::ptr::Load<uint64_t>(&pd->buttons);
                track::NotePad(jp, pad, bm, pd->stick, now);
            }

            raw::Observe(jp, pad, now);
            if (jp != g_primaryJoypad.load(std::memory_order_relaxed))
                g_updateOther.fetch_add(1, std::memory_order_relaxed);

            if (now < apply::ActivityUntil())
                apply::Apply(jp, pad, now,
                    jp == g_primaryJoypad.load(std::memory_order_relaxed));
            else
                apply::ClearActivity();
        }

        void ReaderCall(SafetyHookContext& ctx)
        {
            ReaderArgs call;
            call.joypad = reinterpret_cast<void*>(ctx.rcx);
            call.sid = static_cast<uint64_t>(ctx.r8);
            call.count = static_cast<uint32_t>(ctx.r9);
            if (const auto* stack = reinterpret_cast<const ReaderStack*>(ctx.rsp);
                engine::ptr::Readable(stack, sizeof *stack))
                call.entries = stack->entries;

            CommandWatch* found = commands::Find(call.sid);
            t_pendingReadWatch = found;
            if (!found)
                return;

            found->readsAll.fetch_add(1, std::memory_order_relaxed);
            const uint64_t now = engine::frame::Ms();
            if (now - found->seenMs.load(std::memory_order_relaxed) > 1000 ||
                call.joypad != found->joypad.load(std::memory_order_relaxed)) {
                found->seenMs.store(now, std::memory_order_relaxed);
                commands::Learn(found, call.joypad, call.count, call.entries);
            }
        }

        // The call hook runs before the reader; this one runs at the next instruction
        // and sees its return value in RAX. If the site was a tail jmp it never fires,
        // which only costs the diagnostic readsTrue counter.
        void ReaderReturn(SafetyHookContext& ctx)
        {
            CommandWatch* w = t_pendingReadWatch;
            if (!w)
                return;
            t_pendingReadWatch = nullptr;
            if (ctx.rax)
                w->readsTrue.fetch_add(1, std::memory_order_relaxed);
        }

        // Steam Input command path (ext padinj_si_hook). In pad mode the engine reads
        // commands through Steam Input actions and never calls the reader we hook for
        // learning. A changed answer on a watched command is a real press / release, so
        // it stamps AFK activity even if Steam Input never fills the engine Pad. The
        // answer baselines are game-thread only, like the reader hook's learn table.
        uint8_t __fastcall SteamCommand(void* jp, void* cmd, uint64_t sid, uint64_t r9)
        {
            const uint8_t answer = g_steamHook.fastcall<uint8_t>(jp, cmd, sid, r9);
            CommandWatch* w = commands::Find(sid);
            track::NoteSteamRead(jp, w ? &w->si : nullptr, answer != 0, engine::frame::Ms());
            if (!w)
                return answer;
            w->readsAll.fetch_add(1, std::memory_order_relaxed);
            if (answer)
                w->readsTrue.fetch_add(1, std::memory_order_relaxed);
            return answer;
        }

    } // namespace hooks

} // namespace engine::pad
