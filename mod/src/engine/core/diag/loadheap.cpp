// loadheap.cpp - the level / PSO / render-buffer heap figures
// (port of tools/ext/loadheap.c, same game build).
//
// The engine addresses are in engine/core/exec/addresses.hpp; the engine
// objects are typed views here. Log "loading heap (...)" / "render buffer
// (...)". Not runtime-verified.

#include "engine/core/diag/loadheap.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::loadheap {

    namespace {

        // ---- the engine objects ------------------------------------------------

        constexpr std::uint64_t kBytesPerMb = 1ull << 20;
        // The page size every LoadingHeap hands out (2 MB).
        constexpr std::uint64_t kPageBytes = 0x200000;

        // A LoadingHeap (level / PSO pre-loading).
        struct LoadingHeap {
            std::uint8_t  reserved000[0x40];
            std::uint64_t pageSize;    // +0x40  must be kPageBytes
            std::int64_t  used;        // +0x48
            std::uint8_t  reserved050[0x114 - 0x50];
            std::uint32_t peak;        // +0x114
            std::uint8_t  reserved118[0x124 - 0x118];
            std::int32_t  poolPages;   // +0x124
            std::uint8_t  reserved128[0x130 - 0x128];
        };
        static_assert(sizeof(LoadingHeap) == 0x130);
        static_assert(offsetof(LoadingHeap, pageSize) == 0x40);
        static_assert(offsetof(LoadingHeap, used) == 0x48);
        static_assert(offsetof(LoadingHeap, peak) == 0x114);
        static_assert(offsetof(LoadingHeap, poolPages) == 0x124);

        // The render-buffer allocator.
        struct RenderBufferAllocator {
            std::uint8_t  reserved000[0xc8];
            std::uint64_t total;      // +0xc8
            std::uint64_t grown;      // +0xd0
            std::uint64_t released;   // +0xd8
            std::uint64_t held;       // +0xe0
        };
        static_assert(sizeof(RenderBufferAllocator) == 0xe8);
        static_assert(offsetof(RenderBufferAllocator, total) == 0xc8);
        static_assert(offsetof(RenderBufferAllocator, grown) == 0xd0);
        static_assert(offsetof(RenderBufferAllocator, released) == 0xd8);
        static_assert(offsetof(RenderBufferAllocator, held) == 0xe0);

        // The .t2rlh section our own build writes (level-heap patch state).
        struct T2rlhHeader {
            std::uint32_t magic;         // +0x00  'T2LH'
            std::uint32_t version;       // +0x04
            std::uint32_t state;         // +0x08  see StateName
            std::uint32_t reserved0C;
            std::uint64_t levelAdded;    // +0x10  bytes
            std::uint64_t renderAdded;   // +0x18  bytes
        };
        static_assert(sizeof(T2rlhHeader) == 0x20);
        static_assert(offsetof(T2rlhHeader, state) == 0x08);
        static_assert(offsetof(T2rlhHeader, levelAdded) == 0x10);
        static_assert(offsetof(T2rlhHeader, renderAdded) == 0x18);

        constexpr std::uint32_t kT2rlhMagic = 0x484C3254;   // 'T2LH'
        constexpr std::uint32_t kT2rlhVersionFull = 3;      // state + both sizes

        // The patch states the header carries.
        enum T2rlhState : std::uint32_t {
            kStateNotRun = 0,
            kStatePatched = 1,
            kStateBytesDiffer = 2,
            kStateProtectFailed = 3,
            kStateNoExe = 4,
            kStateBudgetOnly = 5,
        };

        const char* StateName(std::uint32_t v)
        {
            switch (v) {
            case kStateNotRun: return "not run";
            case kStatePatched: return "patched";
            case kStateBytesDiffer: return "exe bytes differ, not patched";
            case kStateProtectFailed: return "VirtualProtect failed";
            case kStateNoExe: return "no exe module";
            case kStateBudgetOnly: return "budget written, rows not";
            default: return "?";
            }
        }

        // The game writes these concurrently: keep the reads volatile.
        template <typename T>
        T ReadVolatile(const T& v)
        {
            return *reinterpret_cast<const volatile T*>(&v);
        }

        // ---- readings ------------------------------------------------------------

        const char* WinmmState()
        {
            static char s[112];
            if (s[0])
                return s;
            std::snprintf(s, sizeof s, "no .t2rlh in winmm (stock heap sizes)");
            const engine::exe::Section sec =
                engine::exe::FindSection(".t2rlh", engine::exe::OwnModule());
            if (!sec.base)
                return s;
            const auto* h = reinterpret_cast<const T2rlhHeader*>(sec.base);
            if (sec.size < sizeof(T2rlhHeader) || !engine::ptr::Readable(h)
                || h->magic != kT2rlhMagic) {
                std::snprintf(s, sizeof s, ".t2rlh without its header");
                return s;
            }
            if (h->version >= kT2rlhVersionFull)
                std::snprintf(s, sizeof s,
                    "winmm level heap patch v%u: %s (+%llu MB, render buffer +%llu MB)",
                    h->version, StateName(h->state),
                    static_cast<unsigned long long>(h->levelAdded / kBytesPerMb),
                    static_cast<unsigned long long>(h->renderAdded / kBytesPerMb));
            else
                std::snprintf(s, sizeof s, "winmm level heap patch: %s (+%llu MB)",
                    StateName(h->state),
                    static_cast<unsigned long long>(h->levelAdded / kBytesPerMb));
            return s;
        }

        bool ReadHeap(std::uintptr_t rva, std::int64_t* used, int* maxPages, std::uint32_t* peak)
        {
            const auto* h = engine::exe::At<LoadingHeap>(rva);
            if (!engine::ptr::Readable(h) || h->pageSize != kPageBytes)
                return false;
            *used = h->used;
            *maxPages = h->poolPages;
            *peak = h->peak;
            return true;
        }

        bool ReadRb(std::uint64_t* tot, std::uint64_t* a, std::uint64_t* b, std::uint64_t* c)
        {
            const auto* o = engine::exe::At<RenderBufferAllocator>(engine::addresses::kRenderBufferObject);
            if (!engine::ptr::Readable(o))
                return false;
            *tot = ReadVolatile(o->total);
            *a = ReadVolatile(o->grown);
            *b = ReadVolatile(o->released);
            *c = ReadVolatile(o->held);
            return *tot != 0;
        }

        constexpr int kRbTickFrames = 30;   // 2 Hz
        constexpr int kHeapTickFrames = 6;  // 10 Hz
        constexpr int kRbLogCap = 300;
        constexpr int kHeapLogCap = 200;
        constexpr std::uint64_t kRbRaiseBytes = 32 * kBytesPerMb;
        constexpr std::int64_t kHeapRaisePages = 16;

        void RbNote(const char* why)
        {
            std::uint64_t t = 0, a = 0, b = 0, c = 0;
            if (!ReadRb(&t, &a, &b, &c)) {
                TO1_LOG("render buffer (%s): not set up yet", why);
                return;
            }
            static int memSaid = 0;
            char mem[160] = "";
            if (!memSaid) {
                memSaid = 1;
                const auto slot = engine::exe::At<std::uintptr_t>(engine::addresses::kRenderBufferBase);
                void* base = reinterpret_cast<void*>(engine::ptr::Load<std::uintptr_t>(slot));
                const engine::ptr::RegionFacts region = engine::ptr::RegionOf(
                    reinterpret_cast<std::uintptr_t>(base));
                if (base && region.base)
                    std::snprintf(mem, sizeof mem,
                        " | base %p: region %llu MB from %p, state %lx protect %lx type %lx",
                        base, static_cast<unsigned long long>(region.size / kBytesPerMb),
                        reinterpret_cast<void*>(region.allocationBase), region.state,
                        region.protect, region.type);
                else
                    std::snprintf(mem, sizeof mem, " | base %p (not queryable)", base);
            }
            TO1_LOG("render buffer (%s): total %llu MB, +d0 %llu MB, +d8 %llu MB, +e0 %llu MB%s", why,
                static_cast<unsigned long long>(t / kBytesPerMb),
                static_cast<unsigned long long>(a / kBytesPerMb),
                static_cast<unsigned long long>(b / kBytesPerMb),
                static_cast<unsigned long long>(c / kBytesPerMb), mem);
        }

        void RbTick()
        {
            static std::uint64_t hi[3] = {};
            static int nl = 0;
            if (engine::frame::Count() % kRbTickFrames)
                return;
            std::uint64_t t = 0, v[3] = {};
            if (!ReadRb(&t, &v[0], &v[1], &v[2]))
                return;
            static int first = 0;
            if (!first) {
                first = 1;
                RbNote("set up");
                std::memcpy(hi, v, sizeof hi);
                return;
            }
            for (int i = 0; i < 3; ++i)
                if (v[i] >= hi[i] + kRbRaiseBytes) {
                    std::memcpy(hi, v, sizeof hi);
                    if (nl++ < kRbLogCap)
                        RbNote("+32 MB");
                    break;
                }
        }

    } // namespace

    void Note(const char* why)
    {
        RbNote(why);
        std::int64_t u = 0, pu = 0;
        int mx = 0, pmx = 0;
        std::uint32_t pk = 0, ppk = 0;
        if (!ReadHeap(engine::addresses::kLoadHeapLevel, &u, &mx, &pk)) {
            TO1_LOG("loading heap (%s): not readable", why);
            return;
        }
        if (!ReadHeap(engine::addresses::kLoadHeapPso, &pu, &pmx, &ppk))
            pu = 0, pmx = 0, ppk = 0;
        TO1_LOG("loading heap (%s): main %lld / %d pages (engine peak %u), PSO pre-loading %lld / %d (peak %u) (2 MB pages; %s)",
            why, static_cast<long long>(u), mx, pk, static_cast<long long>(pu), pmx, ppk, WinmmState());
    }

    void Tick()
    {
        static int started = 0, nl = 0;
        static std::int64_t loggedMain = 0, loggedPso = 0;
        RbTick();
        if (!started) {
            started = 1;
            Note("start");
        }
        if (engine::frame::Count() % kHeapTickFrames)
            return;
        std::int64_t u = 0, pu = 0;
        int mx = 0, pmx = 0;
        std::uint32_t pk = 0, ppk = 0;
        if (!ReadHeap(engine::addresses::kLoadHeapLevel, &u, &mx, &pk))
            return;
        if (!ReadHeap(engine::addresses::kLoadHeapPso, &pu, &pmx, &ppk))
            pu = 0;
        if (u >= loggedMain + kHeapRaisePages) {
            loggedMain = u;
            if (nl++ < kHeapLogCap)
                Note("new main high");
        } else if (pu >= loggedPso + kHeapRaisePages) {
            loggedPso = pu;
            if (nl++ < kHeapLogCap)
                Note("new PSO high");
        }
    }

    void Reset() {}

} // namespace engine::loadheap
