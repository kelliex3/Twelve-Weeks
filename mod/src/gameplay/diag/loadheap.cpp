// loadheap.cpp - the level / PSO / render-buffer heap figures
// (port of tools/ext/loadheap.c, same game build).
//
// The level heap (exe+0x4896760) and the PSO pre-loading heap (exe+0x48963b0) are
// the engine's LoadingHeap objects: page size at +0x40, pages in use at +0x48,
// pool pages at +0x124, engine peak at +0x114. The render-buffer allocator is
// exe+0x45280b0 (+0xc8 total, +0xd0/+0xd8/+0xe0 counters), its CPU base
// exe+0x45284e8. A `.t2rlh` section in our own module reports the level-heap
// patch state. Log "loading heap (...)" / "render buffer (...)". Not runtime-verified.

#include "gameplay/diag/loadheap.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace gameplay::loadheap {

    namespace {

        constexpr uintptr_t kHeap = 0x4896760;   // LH_HEAP
        constexpr uintptr_t kPso  = 0x48963b0;   // LH_PSO
        constexpr uintptr_t kRbObj = 0x45280b0;  // RB_OBJ
        constexpr uintptr_t kRbBase = 0x45284e8; // RB_BASE

        uint8_t* Self()
        {
            static HMODULE m = nullptr;
            if (!m) GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(reinterpret_cast<uintptr_t>(&Self)), &m);
            return reinterpret_cast<uint8_t*>(m);
        }

        const char* WinmmState()
        {
            static char s[112];
            if (s[0]) return s;
            const uint8_t* m = Self();
            std::snprintf(s, sizeof s, "no .t2rlh in winmm (stock heap sizes)");
            if (!m || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(m), 0x400)) return s;
            const uint8_t* nt = m + *reinterpret_cast<const uint32_t*>(m + 0x3c);
            const uint16_t nsec = *reinterpret_cast<const uint16_t*>(nt + 6);
            const uint16_t optsz = *reinterpret_cast<const uint16_t*>(nt + 20);
            const uint8_t* sh = nt + 24 + optsz;
            for (int i = 0; i < nsec; ++i, sh += 40) {
                if (std::memcmp(sh, ".t2rlh", 7) != 0) continue;
                const uint8_t* sec = m + *reinterpret_cast<const uint32_t*>(sh + 12);
                if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(sec), 0x18)
                    || *reinterpret_cast<const uint32_t*>(sec) != 0x484C3254) {
                    std::snprintf(s, sizeof s, ".t2rlh without its header");
                    break;
                }
                static const char* const st[] = { "not run", "patched", "exe bytes differ, not patched", "VirtualProtect failed", "no exe module", "budget written, rows not" };
                const uint32_t v = *reinterpret_cast<const uint32_t*>(sec + 8);
                const uint32_t ver = *reinterpret_cast<const uint32_t*>(sec + 4);
                if (ver >= 3 && engine::ptr::Readable(reinterpret_cast<uintptr_t>(sec), 0x20))
                    std::snprintf(s, sizeof s, "winmm level heap patch v%u: %s (+%llu MB, render buffer +%llu MB)", ver, v < 6 ? st[v] : "?",
                        static_cast<unsigned long long>(*reinterpret_cast<const uint64_t*>(sec + 0x10) >> 20),
                        static_cast<unsigned long long>(*reinterpret_cast<const uint64_t*>(sec + 0x18) >> 20));
                else
                    std::snprintf(s, sizeof s, "winmm level heap patch: %s (+%llu MB)", v < 6 ? st[v] : "?",
                        static_cast<unsigned long long>(*reinterpret_cast<const uint64_t*>(sec + 0x10) >> 20));
                break;
            }
            return s;
        }

        bool ReadHeap(uintptr_t at, int64_t* used, int* maxPages, uint32_t* peak)
        {
            const uint8_t* h = engine::exe::Bytes() + at;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(h), 0x130) || *reinterpret_cast<const uint64_t*>(h + 0x40) != 0x200000) return false;
            *used = *reinterpret_cast<const int64_t*>(h + 0x48);
            *maxPages = *reinterpret_cast<const int32_t*>(h + 0x124);
            *peak = *reinterpret_cast<const uint32_t*>(h + 0x114);
            return true;
        }

        bool ReadRb(uint64_t* tot, uint64_t* a, uint64_t* b, uint64_t* c)
        {
            const uint8_t* o = engine::exe::Bytes() + kRbObj;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(o), 0xe8)) return false;
            *tot = *reinterpret_cast<volatile const uint64_t*>(o + 0xc8);
            *a = *reinterpret_cast<volatile const uint64_t*>(o + 0xd0);
            *b = *reinterpret_cast<volatile const uint64_t*>(o + 0xd8);
            *c = *reinterpret_cast<volatile const uint64_t*>(o + 0xe0);
            return *tot != 0;
        }

        void RbNote(const char* why)
        {
            uint64_t t = 0, a = 0, b = 0, c = 0;
            if (!ReadRb(&t, &a, &b, &c)) { TO1_LOG("render buffer (%s): not set up yet", why); return; }
            static int memSaid = 0;
            char mem[160] = "";
            if (!memSaid) {
                memSaid = 1;
                void* base = *reinterpret_cast<void* const*>(engine::exe::Bytes() + kRbBase);
                MEMORY_BASIC_INFORMATION mi{};
                if (base && VirtualQuery(base, &mi, sizeof mi))
                    std::snprintf(mem, sizeof mem, " | base %p: region %llu MB from %p, state %lx protect %lx type %lx",
                        base, static_cast<unsigned long long>(mi.RegionSize >> 20), mi.AllocationBase, mi.State, mi.Protect, mi.Type);
                else
                    std::snprintf(mem, sizeof mem, " | base %p (not queryable)", base);
            }
            TO1_LOG("render buffer (%s): total %llu MB, +d0 %llu MB, +d8 %llu MB, +e0 %llu MB%s", why,
                static_cast<unsigned long long>(t >> 20), static_cast<unsigned long long>(a >> 20),
                static_cast<unsigned long long>(b >> 20), static_cast<unsigned long long>(c >> 20), mem);
        }

        void RbTick()
        {
            static uint64_t hi[3] = {};
            static int nl = 0;
            if (engine::frame::Count() % 30) return;   // 2 Hz
            uint64_t t = 0, v[3] = {};
            if (!ReadRb(&t, &v[0], &v[1], &v[2])) return;
            static int first = 0;
            if (!first) { first = 1; RbNote("set up"); std::memcpy(hi, v, sizeof hi); return; }
            for (int i = 0; i < 3; ++i)
                if (v[i] >= hi[i] + (32ull << 20)) {
                    std::memcpy(hi, v, sizeof hi);
                    if (nl++ < 300) RbNote("+32 MB");
                    break;
                }
        }

    } // namespace

    void Note(const char* why)
    {
        RbNote(why);
        int64_t u = 0, pu = 0;
        int mx = 0, pmx = 0;
        uint32_t pk = 0, ppk = 0;
        if (!ReadHeap(kHeap, &u, &mx, &pk)) { TO1_LOG("loading heap (%s): not readable", why); return; }
        if (!ReadHeap(kPso, &pu, &pmx, &ppk)) { pu = 0; pmx = 0; ppk = 0; }
        TO1_LOG("loading heap (%s): main %lld / %d pages (engine peak %u), PSO pre-loading %lld / %d (peak %u) (2 MB pages; %s)",
            why, static_cast<long long>(u), mx, pk, static_cast<long long>(pu), pmx, ppk, WinmmState());
    }

    void Tick()
    {
        static int started = 0, nl = 0;
        static int64_t loggedMain = 0, loggedPso = 0;
        RbTick();
        if (!started) { started = 1; Note("start"); }
        if (engine::frame::Count() % 6) return;   // 10 Hz
        int64_t u = 0, pu = 0;
        int mx = 0, pmx = 0;
        uint32_t pk = 0, ppk = 0;
        if (!ReadHeap(kHeap, &u, &mx, &pk)) return;
        if (!ReadHeap(kPso, &pu, &pmx, &ppk)) pu = 0;
        if (u >= loggedMain + 16) { loggedMain = u; if (nl++ < 200) Note("new main high"); }
        else if (pu >= loggedPso + 16) { loggedPso = pu; if (nl++ < 200) Note("new PSO high"); }
    }

    void Reset() {}

} // namespace gameplay::loadheap
