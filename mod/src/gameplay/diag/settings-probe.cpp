// settings-probe.cpp - the SettingsControl slot-pool probe and the settings
// pool fail-soft (port of tools/ext/settings_probe.c, same game build).
//
// The control object is the exe global at exe+0x8d60110: pool p owns a 0x200-byte
// used bitmap at obj + p*0x200, its limit is a u32 at obj+0x9990. Every 5 s the
// bitmap popcounts are compared and a changed set is logged.
//
// Fail-soft: AllocSetting (exe+0x15529f0) asserts when a bucket's bitmap has no
// slot under the limit. The first instruction of the assert block
// (exe+0x1552a6c) is redirected to a stub that counts, keeps the slot index (rdi)
// and bucket (r15), returns 0 (no setting) and jumps to the function's own
// epilogue (exe+0x1552b94). NewSetting's callers test rax, so the setting is
// dropped instead of crashing.
//
// The ext's separate NewSetting guard hook (redirect at 75 buckets) needs an
// inline hook with a trampoline; this hook layer only offers mid hooks, so that
// half is not ported here (the fail-soft covers the crash).
//
// Log "settings probe:" / "settings fail-soft:". Not runtime-verified.

#include "gameplay/diag/settings-probe.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <expected>
#include <utility>

namespace gameplay::settings_probe {

    namespace {

        constexpr uintptr_t kObj   = 0x8d60110;   // SettingsControl
        constexpr uintptr_t kSite  = 0x1552a6c;   // the assert block's first insn
        constexpr uintptr_t kEpi   = 0x1552b94;   // the function's epilogue
        constexpr int kPools = 75;

        volatile LONG*   g_cnt = nullptr;
        volatile uint64_t* g_last = nullptr;   // [0] slot index, [1] bucket


        uint8_t* AllocNear(uint8_t* base, size_t size)
        {
            SYSTEM_INFO si{};
            GetSystemInfo(&si);
            const uintptr_t gran = si.dwAllocationGranularity ? si.dwAllocationGranularity : 0x10000;
            const uintptr_t lo = reinterpret_cast<uintptr_t>(base);
            for (uintptr_t off = 0x1000000; off < 0x70000000ull; off += 0x1000000) {
                for (int dir = 0; dir < 2; ++dir) {
                    uintptr_t hint = dir ? lo + off : (lo > off ? lo - off : 0);
                    hint &= ~(gran - 1);
                    if (!hint) continue;
                    void* p = VirtualAlloc(reinterpret_cast<void*>(hint), size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
                    if (p) return static_cast<uint8_t*>(p);
                }
            }
            return nullptr;
        }

        bool Off()
        {
            return engine::flag::Present("t2r-no-settings-failsoft.txt");
        }

        void FailSoftInstall()
        {
            if (Off()) {
                TO1_LOG("settings fail-soft: off (t2r-no-settings-failsoft.txt)");
                return;
            }
            uint8_t* base = engine::exe::Bytes();
            uint8_t* c = base + kSite;
            static const uint8_t wantPre[9] = { 0x48, 0x3b, 0xf8, 0x0f, 0x82, 0xf5, 0x00, 0x00, 0x00 };   // cmp rdi, rax ; jb (slot under the limit)
            static const uint8_t want[7] = { 0x33, 0xd2, 0x48, 0x89, 0x5c, 0x24, 0x50 };                    // xor edx, edx ; mov [rsp+50h], rbx
            static const uint8_t wantEpi[9] = { 0x48, 0x83, 0xc4, 0x30, 0x41, 0x5f, 0x5f, 0x5e, 0xc3 };    // add rsp, 30h ; pop r15 ; pop rdi ; pop rsi ; ret
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(c - 9), 9 + 7)
                || std::memcmp(c - 9, wantPre, 9) || std::memcmp(c, want, 7)
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(base + kEpi), 9)
                || std::memcmp(base + kEpi, wantEpi, 9)) {
                TO1_LOG("HOOK FAIL settings fail-soft: exe code differs, not installed");
                return;
            }
            uint8_t* stub = AllocNear(c, 128);
            if (!stub) { TO1_LOG("HOOK FAIL settings fail-soft: no stub memory"); return; }
            uint8_t* data = stub + 64;
            g_cnt = reinterpret_cast<volatile LONG*>(data);
            g_last = reinterpret_cast<volatile uint64_t*>(data + 8);
            int n = 0;
            stub[n++] = 0xf0; stub[n++] = 0xff; stub[n++] = 0x05;                              // lock inc dword [rip+cnt]
            *reinterpret_cast<int32_t*>(stub + n) = static_cast<int32_t>(data - (stub + n + 4)); n += 4;
            stub[n++] = 0x48; stub[n++] = 0x89; stub[n++] = 0x3d;                              // mov [rip+last], rdi
            *reinterpret_cast<int32_t*>(stub + n) = static_cast<int32_t>((data + 8) - (stub + n + 4)); n += 4;
            stub[n++] = 0x4c; stub[n++] = 0x89; stub[n++] = 0x3d;                              // mov [rip+last+8], r15
            *reinterpret_cast<int32_t*>(stub + n) = static_cast<int32_t>((data + 16) - (stub + n + 4)); n += 4;
            stub[n++] = 0x31; stub[n++] = 0xc0;                                                // xor eax, eax
            stub[n++] = 0xe9;                                                                  // jmp epilogue
            *reinterpret_cast<int32_t*>(stub + n) = static_cast<int32_t>((base + kEpi) - (stub + n + 4)); n += 4;
            FlushInstructionCache(GetCurrentProcess(), stub, static_cast<DWORD>(n));
            DWORD old = 0;
            if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old)) { TO1_LOG("HOOK FAIL settings fail-soft: site not writable"); return; }
            uint8_t j[5] = { 0xe9 };
            *reinterpret_cast<int32_t*>(j + 1) = static_cast<int32_t>(stub - (c + 5));
            std::memcpy(c, j, 5);
            VirtualProtect(c, 5, old, &old);
            FlushInstructionCache(GetCurrentProcess(), c, 5);
            TO1_LOG("settings fail-soft: installed at exe+%x (stub %p) - a full settings bucket drops the new setting instead of the int3 at exe+1552b4d",
                static_cast<unsigned>(kSite), static_cast<void*>(stub));
        }

        void FailSoftReport()
        {
            static LONG seen = 0;
            static ULONGLONG last = 0;
            if (!g_cnt || *g_cnt == seen) return;
            const LONG n = *g_cnt;
            const ULONGLONG t = GetTickCount64();
            if (seen >= 3 && t - last < 5000) return;   // the first 3 at once, then one line per 5 s
            last = t;
            uint8_t* exe = engine::exe::Bytes();
            const uint64_t bucket = g_last[1];
            const uint32_t mx = *reinterpret_cast<volatile uint32_t*>(exe + kObj + 0x9990);
            const uint32_t prio = bucket < 0x4b ? *reinterpret_cast<volatile uint32_t*>(exe + kObj + 0x9860 + bucket * 4) : 0;
            uint8_t* exe2 = engine::exe::Bytes();
            TO1_LOG("settings fail-soft: %ld setting(s) not applied, the settings pool was full (total %ld; bucket %llu priority %u, slot index %llu, max %u; last empty NewSetting: caller exe+%llx, value at exe+%llx, priority %llu, %ld empty so far) - was the exe+1552b4d crash",
                static_cast<long>(n - seen), static_cast<long>(n), static_cast<unsigned long long>(bucket), prio,
                static_cast<unsigned long long>(g_last[0]), mx,
                g_nullRa ? static_cast<unsigned long long>(g_nullRa - reinterpret_cast<uint64_t>(exe2)) : 0ULL,
                g_nullVal ? static_cast<unsigned long long>(g_nullVal - reinterpret_cast<uint64_t>(exe2)) : 0ULL,
                static_cast<unsigned long long>(g_nullPrio), static_cast<long>(g_nullSettings));
            seen = n;
        }

        // ---- the NewSetting guard: log past 40 buckets, redirect at 75 ----
        using FnNewset = uint64_t (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
                                      uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
        safetyhook::InlineHook g_newsetHook;
        volatile LONG g_guardRedirects = 0;
        volatile LONG g_nullSettings = 0;
        volatile uint64_t g_nullRa = 0, g_nullVal = 0, g_nullPrio = 0;
        uint64_t g_lastGuardLog = 0;

        uint64_t NewsetHook(uint64_t obj, uint64_t a2, uint64_t val, uint64_t a4, uint64_t a5,
                            uint64_t a6, uint64_t a7, uint64_t a8, uint64_t prio, uint64_t a10,
                            uint64_t a11, uint64_t a12)
        {
            uint8_t* o = reinterpret_cast<uint8_t*>(obj);
            uint8_t* exe = engine::exe::Bytes();
            if (engine::ptr::Readable(obj + 0x998c, 4) && engine::ptr::Readable(obj + 0x9860, 4 * 0x4b)) {
                const uint32_t n = *reinterpret_cast<volatile uint32_t*>(o + 0x998c);
                if (n > 40 && n <= 0x4b) {
                    const uint32_t adj = static_cast<uint32_t>(prio)
                        + (val >= reinterpret_cast<uint64_t>(exe + 0x834fb70)
                           && val < reinterpret_cast<uint64_t>(exe + 0x83541b0) ? 0x791a : 0);
                    const uint32_t* pl = reinterpret_cast<const uint32_t*>(o + 0x9860);
                    bool found = false;
                    for (uint32_t i = 0; i < n; ++i)
                        if (pl[i] == adj) { found = true; break; }
                    if (!found) {
                        const uint64_t now = GetTickCount64();
                        uint32_t best = adj;
                        bool redirect = false;
                        if (n >= 0x4b) {   // full: the nearest existing priority this address can reach
                            const uint32_t off = adj - static_cast<uint32_t>(prio);
                            uint64_t bd = ~0ULL;
                            for (uint32_t i = 0; i < n; ++i) {
                                if (pl[i] < off) continue;
                                const uint64_t d = pl[i] > adj ? pl[i] - adj : adj - pl[i];
                                if (d < bd) { bd = d; best = pl[i]; }
                            }
                            if (bd != ~0ULL) {
                                prio = (prio & ~0xffffffffULL) | (best - off);
                                redirect = true;
                                InterlockedIncrement(&g_guardRedirects);
                            }
                        }
                        if (now - g_lastGuardLog >= 2000) {
                            g_lastGuardLog = now;
                            char b[760];
                            size_t k = 0;
                            for (uint32_t i = 0; i < n && k < sizeof b - 12; ++i)
                                k += static_cast<size_t>(std::snprintf(b + k, sizeof b - k, " %u", pl[i]));
                            const uintptr_t rr = reinterpret_cast<uintptr_t>(__builtin_return_address(0)) - reinterpret_cast<uintptr_t>(exe);
                            TO1_LOG("settings guard: %u of 75 buckets in use, new priority %u (value at exe+%llx, caller exe+%llx, thread %lu)%s%s; priorities:%s",
                                n, adj, static_cast<unsigned long long>(val - reinterpret_cast<uint64_t>(exe)),
                                static_cast<unsigned long long>(rr), static_cast<unsigned long>(GetCurrentThreadId()),
                                redirect ? " - FULL, REDIRECTED to " : "", redirect ? "the nearest bucket" : "", b);
                            if (redirect)
                                TO1_LOG("settings guard: redirected to priority %u (%ld redirects so far)",
                                    best, static_cast<long>(g_guardRedirects));
                        }
                    }
                }
            }
            const uint64_t r = g_newsetHook.call<uint64_t>(obj, a2, val, a4, a5, a6, a7, a8, prio, a10, a11, a12);
            if (!r) {   // no setting (the fail-soft, or the engine's own null path): note who asked
                g_nullRa = reinterpret_cast<uint64_t>(__builtin_return_address(0));
                g_nullVal = val;
                g_nullPrio = static_cast<uint32_t>(prio);
                InterlockedIncrement(&g_nullSettings);
            }
            return r;
        }

        void GuardInstall()
        {
            static bool done = false;
            if (done) return;
            done = true;
            if (engine::flag::Present("t2r-settings-guard-off.txt")) {
                TO1_LOG("settings guard: off (t2r-settings-guard-off.txt)");
                return;
            }
            // mov [rsp+10h], rbx; push rbp; push rsi; push rdi; push r12; push r13; push r14; push r15
            static const uint8_t P[16] = { 0x48, 0x89, 0x5C, 0x24, 0x10, 0x55, 0x56, 0x57,
                                           0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57 };
            uint8_t* site = engine::exe::Bytes() + 0x15534F0;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(site), 16)
                || std::memcmp(site, P, 16) != 0) {
                TO1_LOG("settings guard: NewSetting prologue mismatch, NOT installed");
                return;
            }
            auto r = safetyhook::InlineHook::create(reinterpret_cast<void*>(site),
                reinterpret_cast<void*>(&NewsetHook));
            if (!r) {
                TO1_LOG("settings guard: NewSetting hook FAILED");
                return;
            }
            g_newsetHook = std::move(*r);
            TO1_LOG("settings guard: NewSetting hook installed (log past 40 buckets, redirect at 75)");
        }

        void PoolReport()
        {
            static uint64_t at = 0;
            static uint16_t last[kPools] = {};
            static int have = 0;
            const uint64_t now = GetTickCount64();
            if (now - at < 5000) return;
            at = now;
            if (!engine::flag::Present("t2r-settings-probe.txt")) return;
            uint8_t* obj = engine::exe::Bytes() + kObj;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(obj) + 0x9608, 0x390)) return;
            const uint32_t mx = *reinterpret_cast<volatile uint32_t*>(obj + 0x9990);
            uint16_t cur[kPools];
            int total = 0, changed = !have, np = 0;
            for (int p = 0; p < kPools; ++p) {
                const uint64_t* bm = reinterpret_cast<const uint64_t*>(obj + static_cast<size_t>(p) * 0x200);
                if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(bm), 0x200)) { cur[p] = 0; continue; }
                int n = 0;
                for (int k = 0; k < 64; ++k) n += __builtin_popcountll(bm[k]);
                cur[p] = static_cast<uint16_t>(n);
                total += n;
                np = p + 1;
                if (cur[p] != last[p]) changed = 1;
            }
            if (!changed) return;
            char b[900];
            size_t o = 0;
            for (int p = 0; p < np && o < sizeof b - 24; ++p)
                if (cur[p]) o += static_cast<size_t>(std::snprintf(b + o, sizeof b - o, " %d:%u", p, static_cast<unsigned>(cur[p])));
            std::memcpy(last, cur, sizeof cur);
            have = 1;
            TO1_LOG("settings probe: max %u, used total %d, pools (index:used)%s", mx, total, b);
        }

    } // namespace

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;
        FailSoftInstall();
        GuardInstall();
    }

    void Tick()
    {
        FailSoftReport();
        PoolReport();
    }

    void Reset() {}

} // namespace gameplay::settings_probe
