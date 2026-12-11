// sub-diag.cpp - subtitle diagnostics (port of tools/ext/sub_diag.c).
//
// The engine's subtitles are its own line queue: a voice line's subtitle leaves
// by (a) its end time in LineQueue::Update (the fade), (b) Subtitles::ClearUniqueId
// (a hard removal of every entry of that voice id, called when a voice instance is
// stopped before it started) or (c) Subtitles::Clear (level teardown). Hooking the
// three names which path cuts a line. The hooks preserve the original return value
// (ClearUniqueId returns a bool its callers may test).
//
// Opt-in t2r-sub-diag.txt. Log "sub diag:". Not runtime-verified.

#include "gameplay/diag/sub-diag.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <utility>

namespace gameplay::sub_diag {

    namespace {

        using FnClear = uint64_t (*)(uint64_t, uint64_t);
        using FnShow = uint64_t (*)(uint64_t, uint64_t*);

        safetyhook::InlineHook g_clear, g_clearUid, g_show;
        int g_n = 0;

        void Ret(void* ra, char* out, size_t n)
        {
            const uint8_t* exe = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
            HMODULE self = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(reinterpret_cast<uintptr_t>(&Ret)), &self);
            const uint8_t* p = reinterpret_cast<const uint8_t*>(ra);
            if (p >= exe && p < exe + 0x9000000)
                std::snprintf(out, n, "exe+%llx", static_cast<unsigned long long>(p - exe));
            else if (self && p >= reinterpret_cast<const uint8_t*>(self))
                std::snprintf(out, n, "mod+%llx", static_cast<unsigned long long>(p - reinterpret_cast<const uint8_t*>(self)));
            else
                std::snprintf(out, n, "%llx", static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(ra)));
        }

        uint64_t ClearHook(uint64_t self, uint64_t flag)
        {
            char r[96];
            Ret(__builtin_return_address(0), r, sizeof r);
            if (LOGCAP(g_n, 300))
                TO1_LOG("sub diag: Subtitles::Clear(%llu) from %s", static_cast<unsigned long long>(flag), r);
            return g_clear.call<uint64_t>(self, flag);
        }

        uint64_t ClearUidHook(uint64_t self, uint64_t id)
        {
            char r[96];
            Ret(__builtin_return_address(0), r, sizeof r);
            if (LOGCAP(g_n, 300))
                TO1_LOG("sub diag: Subtitles::ClearUniqueId(%llx) from %s", static_cast<unsigned long long>(id), r);
            return g_clearUid.call<uint64_t>(self, id);
        }

        uint64_t ShowHook(uint64_t self, uint64_t* p)
        {
            char r[96];
            Ret(__builtin_return_address(0), r, sizeof r);
            if (g_n++ < 300 && p) {
                const uint64_t txp = p[0xc];
                const char* tx = txp && engine::ptr::Readable(static_cast<uintptr_t>(txp), 8)
                    ? reinterpret_cast<const char*>(txp) : "";
                TO1_LOG("sub diag: Subtitles::Show sid %llx uniqueId %llx flag35 %d flagD %d text '%.50s' from %s",
                    static_cast<unsigned long long>(p[0]), static_cast<unsigned long long>(p[0xb]),
                    reinterpret_cast<const uint8_t*>(p)[0x35], reinterpret_cast<const uint8_t*>(p)[0x68], tx, r);
            }
            return g_show.call<uint64_t>(self, p);
        }

        bool Sidecar()
        {
            return engine::flag::Present("t2r-sub-diag.txt");
        }

        bool HookAt(uintptr_t rva, const uint8_t* expect, int n, safetyhook::InlineHook& out, void* fn, const char* what)
        {
            uint8_t* f = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr)) + rva;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(f), static_cast<size_t>(n))
                || std::memcmp(f, expect, static_cast<size_t>(n)) != 0) {
                TO1_LOG("HOOK FAIL sub diag: %s prologue differs, not hooked", what);
                return false;
            }
            auto r = safetyhook::InlineHook::create(reinterpret_cast<void*>(f), fn);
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
        static const uint8_t cl[14] = { 0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x56, 0x57, 0x41, 0x56 };
        static const uint8_t cu[15] = { 0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20 };
        static const uint8_t sh[16] = { 0x48, 0x89, 0x5C, 0x24, 0x18, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57 };
        const bool a = HookAt(0x153B920, cl, 14, g_clear, reinterpret_cast<void*>(&ClearHook), "Clear");
        const bool b = HookAt(0x153BDF0, cu, 15, g_clearUid, reinterpret_cast<void*>(&ClearUidHook), "ClearUniqueId");
        const bool c = HookAt(0x153EA30, sh, 16, g_show, reinterpret_cast<void*>(&ShowHook), "Show");
        TO1_LOG("sub diag: Subtitles Clear/ClearUniqueId/Show hooks %s/%s/%s",
            a ? "on" : "-", b ? "on" : "-", c ? "on" : "-");
    }

    void Tick()
    {
        static int on = -1;
        static uint64_t lastSlot[2] = {}, tDump[2] = {};
        static int lastQ = -1, lastD = -1, logged = 0;
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        if (on < 0) {
            on = Sidecar() ? 1 : 0;
            TO1_LOG("sub diag: slot dump %s (file t2r-sub-diag.txt next to the exe turns it on)", on ? "on" : "off");
        }
        if (!on || logged > 1500) return;
        uint8_t* g = exe + 0x8D38010 + 0x20C78;
        if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(g), 0xfe0)) return;
        const int q = *reinterpret_cast<int*>(g + 0xfb8), d = *reinterpret_cast<int*>(g + 0xfbc);
        if (q != lastQ || d != lastD) {
            TO1_LOG("sub diag: queued %d displayed %d (mode byte %d)", q, d, exe[0x8D5AF09]);
            lastQ = q; lastD = d; logged++;
        }
        for (int i = 0; i < 2; ++i) {
            uint8_t* e = g + 0xe00 + i * 0xd8;
            const uint64_t id = *reinterpret_cast<uint64_t*>(e), now = GetTickCount64();
            if (id != lastSlot[i]) {
                TO1_LOG("sub diag: slot %d %s id %llx", i, id ? "SHOWN" : "GONE",
                    static_cast<unsigned long long>(id ? id : lastSlot[i]));
                logged++;
                if (id) tDump[i] = 0;
                lastSlot[i] = id;
            }
            if (id && now - tDump[i] >= 150) {
                tDump[i] = now;
                char b[0xd8 * 2 + 1];
                for (int k = 0; k < 0xd8; ++k) std::sprintf(b + k * 2, "%02x", e[k]);
                TO1_LOG("sub diag: slot %d raw %s", i, b);
                logged++;
            }
        }
    }

    void Reset() {}

} // namespace gameplay::sub_diag
