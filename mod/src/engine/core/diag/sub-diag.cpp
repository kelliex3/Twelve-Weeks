// sub-diag.cpp - subtitle diagnostics (port of tools/ext/sub_diag.c).
//
// The engine's subtitles are its own line queue: a voice line's subtitle leaves
// by (a) its end time in LineQueue::Update (the fade), (b) engine::types::Subtitles::ClearUniqueId
// (a hard removal of every entry of that voice id, called when a voice instance is
// stopped before it started) or (c) engine::types::Subtitles::Clear (level teardown). Hooking the
// three names which path cuts a line. The hooks preserve the original return value
// (ClearUniqueId returns a bool its callers may test).
//
// The singleton and the three entries are engine::addresses::kSubtitles* reached
// through engine::exe; the object's queue / mode-byte offsets are the typed view
// below (every offset static_assert-pinned) and the hooked prologues are
// Patterns::Subtitles* checked with engine::scan::Pinned.
//
// Opt-in t2r-sub-diag.txt. Log "sub diag:". Not runtime-verified.

#include "engine/core/diag/sub-diag.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/types/subtitles.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/module.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <utility>

namespace gameplay::sub_diag {

    namespace {

        // ---- the engine objects this reads -----------------------------------------

        // One displayed subtitle slot: the voice id first, the rest opaque (dumped
        // raw). Stride 0xd8 in the queue's slot array.


        // ---- tuning -----------------------------------------------------------------

        // Hook log lines kept (Clear / ClearUniqueId / Show share the counter).
        constexpr int kMaxHookLines = 300;
        // Slot-dump lines kept.
        constexpr int kMaxSlotLines = 1500;
        // One raw slot dump per slot per this many ms.
        constexpr std::uint64_t kSlotDumpMs = 150;
        // Slack the return-address text buffer needs.
        constexpr int kReturnAddrCap = 96;
        // Bytes probed at a text pointer before it is trusted as a C string.
        constexpr std::size_t kTextProbeBytes = 8;

        // ---- the hooked functions ---------------------------------------------------

        safetyhook::InlineHook g_clear, g_clearUniqueId, g_show;
        int g_logged = 0;

        // Return address as "exe+off" / "mod+off" / raw hex (the ext's SdRet).
        void Ret(void* ra, char* out, std::size_t n)
        {
            const std::uintptr_t p = reinterpret_cast<std::uintptr_t>(ra);
            switch (engine::module::Which(p)) {
            case engine::module::Owner::kGame:
                std::snprintf(out, n, "exe+%llx",
                    static_cast<unsigned long long>(p - engine::exe::GameModule()));
                break;
            case engine::module::Owner::kOwn:
                std::snprintf(out, n, "mod+%llx",
                    static_cast<unsigned long long>(p - engine::exe::OwnModule()));
                break;
            default:
                std::snprintf(out, n, "%llx", static_cast<unsigned long long>(p));
                break;
            }
        }

        std::uint64_t ClearHook(std::uint64_t self, std::uint64_t flag)
        {
            char from[kReturnAddrCap];
            Ret(__builtin_return_address(0), from, sizeof from);
            if (LOGCAP(g_logged, kMaxHookLines))
                TO1_LOG("sub diag: engine::types::Subtitles::Clear(%llu) from %s",
                    static_cast<unsigned long long>(flag), from);
            return g_clear.call<std::uint64_t>(self, flag);
        }

        std::uint64_t ClearUniqueIdHook(std::uint64_t self, std::uint64_t id)
        {
            char from[kReturnAddrCap];
            Ret(__builtin_return_address(0), from, sizeof from);
            if (LOGCAP(g_logged, kMaxHookLines))
                TO1_LOG("sub diag: engine::types::Subtitles::ClearUniqueId(%llx) from %s",
                    static_cast<unsigned long long>(id), from);
            return g_clearUniqueId.call<std::uint64_t>(self, id);
        }

        std::uint64_t ShowHook(std::uint64_t self, std::uint64_t* p)
        {
            char from[kReturnAddrCap];
            Ret(__builtin_return_address(0), from, sizeof from);
            if (g_logged++ < kMaxHookLines && p) {
                const auto* entry = reinterpret_cast<const engine::types::SubtitleShowEntry*>(p);
                const char* text = entry->text && engine::ptr::Readable(entry->text, kTextProbeBytes)
                    ? entry->text : "";
                TO1_LOG("sub diag: engine::types::Subtitles::Show sid %llx uniqueId %llx flag35 %d flagD %d text '%.50s' from %s",
                    static_cast<unsigned long long>(entry->sid),
                    static_cast<unsigned long long>(entry->uniqueId),
                    entry->flag35, entry->flag68, text, from);
            }
            return g_show.call<std::uint64_t>(self, p);
        }

        bool Sidecar()
        {
            return engine::flag::Present("t2r-sub-diag.txt");
        }

        // Hook the GAME function at `rva` when its prologue still matches `prologue`.
        bool HookAt(const Patterns::Pattern& prologue, std::uintptr_t rva,
                    safetyhook::InlineHook& out, void* fn, const char* what)
        {
            std::uint8_t* site = engine::exe::At(rva);
            if (!engine::scan::Pinned(prologue, reinterpret_cast<std::uintptr_t>(site))) {
                TO1_LOG("HOOK FAIL sub diag: %s prologue differs, not hooked", what);
                return false;
            }
            auto r = safetyhook::InlineHook::create(site, fn);
            if (!r) { TO1_LOG("HOOK FAIL sub diag: %s hook failed", what); return false; }
            out = std::move(*r);
            return true;
        }

        int g_installed = 0;

    } // namespace

    void Install()
    {
        if (g_installed) return;
        g_installed = 1;
        if (!Sidecar()) return;   // diagnostics only: nothing patched in normal play
        const bool a = HookAt(Patterns::SubtitlesClearPrologue, engine::addresses::kSubtitlesClear,
            g_clear, reinterpret_cast<void*>(&ClearHook), "Clear");
        const bool b = HookAt(Patterns::SubtitlesClearUniqueIdPrologue, engine::addresses::kSubtitlesClearUniqueId,
            g_clearUniqueId, reinterpret_cast<void*>(&ClearUniqueIdHook), "ClearUniqueId");
        const bool c = HookAt(Patterns::SubtitlesShowPrologue, engine::addresses::kSubtitlesShow,
            g_show, reinterpret_cast<void*>(&ShowHook), "Show");
        TO1_LOG("sub diag: engine::types::Subtitles Clear/ClearUniqueId/Show hooks %s/%s/%s",
            a ? "on" : "-", b ? "on" : "-", c ? "on" : "-");
    }

    void Tick()
    {
        static int on = -1;
        static std::uint64_t lastSlot[2] = {}, dumpAt[2] = {};
        static int lastQueued = -1, lastDisplayed = -1, logged = 0;
        if (on < 0) {
            on = Sidecar() ? 1 : 0;
            TO1_LOG("sub diag: slot dump %s (file t2r-sub-diag.txt next to the exe turns it on)", on ? "on" : "off");
        }
        if (!on || logged > kMaxSlotLines) return;
        const auto* subtitles = engine::exe::At<engine::types::Subtitles>(engine::addresses::kSubtitles);
        const engine::types::SubtitleQueue* queue = &subtitles->queue;
        if (!engine::ptr::Readable(queue, sizeof *queue)) return;
        const int queued = queue->queued, displayed = queue->displayed;
        if (queued != lastQueued || displayed != lastDisplayed) {
            TO1_LOG("sub diag: queued %d displayed %d (mode byte %d)", queued, displayed, subtitles->modeByte);
            lastQueued = queued;
            lastDisplayed = displayed;
            logged++;
        }
        for (int i = 0; i < static_cast<int>(std::size(queue->slots)); ++i) {
            const engine::types::SubtitleSlot& slot = queue->slots[i];
            const std::uint64_t id = slot.id, now = ::engine::frame::Ms();
            if (id != lastSlot[i]) {
                TO1_LOG("sub diag: slot %d %s id %llx", i, id ? "SHOWN" : "GONE",
                    static_cast<unsigned long long>(id ? id : lastSlot[i]));
                logged++;
                if (id) dumpAt[i] = 0;
                lastSlot[i] = id;
            }
            if (id && now - dumpAt[i] >= kSlotDumpMs) {
                dumpAt[i] = now;
                const auto* bytes = reinterpret_cast<const std::uint8_t*>(&slot);
                char b[sizeof(engine::types::SubtitleSlot) * 2 + 1];
                for (std::size_t k = 0; k < sizeof(engine::types::SubtitleSlot); ++k)
                    std::snprintf(b + k * 2, sizeof b - k * 2, "%02x", bytes[k]);
                TO1_LOG("sub diag: slot %d raw %s", i, b);
                logged++;
            }
        }
    }

    void Reset() {}

} // namespace gameplay::sub_diag
