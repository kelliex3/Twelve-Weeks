// memmap.cpp - virtual-memory summary of this process
// (port of tools/ext/memmap.c). Opt-in t2r-memmap.txt.
//
// Output (TO1_LOG "memmap:"): per-class commit / reserve / sampled resident
// totals (image / mapped / private), private commit split by protection
// (RW / RW|WRITECOMBINE / other), and the top allocation bases by commit with
// their owner module / mapped file. K32QueryWorkingSetEx and
// K32GetMappedFileNameA are resolved from kernel32 (no new link dependency).
// Not runtime-verified.

#include "engine/core/diag/memmap.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::memmap {

    namespace {

        constexpr int kTop = 20;
        constexpr int kMaxBases = 4096;

        // Working-set sampling: the K32QueryWorkingSetEx granularity is a page.
        constexpr std::uint64_t kSamplePageBytes = 0x40000;   // 256 KB
        constexpr std::uint64_t kSamplePageShift = 18;        // log2(kSamplePageBytes)
        constexpr std::uint64_t kMinSampleBytes  = kSamplePageBytes;
        constexpr int           kSampleBatch     = 256;

        // PSAPI_WORKING_SET_EX_BLOCK.Valid is bit 0.
        constexpr ULONG_PTR     kWsxValid = 1;

        // The page-protection field; the PAGE_* bits above it are modifiers
        // (PAGE_GUARD, PAGE_NOCACHE, PAGE_WRITECOMBINE).
        constexpr DWORD         kProtectMask = 0xFF;

        // The x64 user-mode address limit.
        constexpr std::uint64_t kUserSpaceLimit = 0x7FFFFFFF0000ull;

        constexpr double kMb = 1048576.0;

        // Allocation-base lookup: a short recent window first, then the whole list.
        constexpr int kRecentSpan = 8;

        // When the summaries run.
        constexpr std::uint64_t kFlagAfterFrames = 300;
        constexpr std::uint64_t kMenuMapFrame = 3600;   // ~60 s after boot
        constexpr std::uint64_t kMatchPlusMs = 45000;

        // What one region belongs to. These ARE the Win32 MEM_* types, indexed:
        //   kImage = MEM_IMAGE, kMapped = MEM_MAPPED, kPrivate = MEM_PRIVATE.
        // The raw DWORD stays on Ab::type for the log.
        enum RegionClass : int { kImage = 0, kMapped = 1, kPrivate = 2, kClassCount = 3 };
        const char* const kClassLabel[kClassCount] = { "image", "mapped", "private" };
        RegionClass ClassOf(const engine::ptr::RegionFacts& m)
        {
            return m.type == MEM_IMAGE ? kImage : m.type == MEM_MAPPED ? kMapped : kPrivate;
        }

        struct Ab { uint64_t base = 0, commit = 0, reserve = 0, res = 0; DWORD type = 0; DWORD protOr = 0; int wc = 0; char owner[96] = {}; };
        Ab g_ab[kMaxBases];
        std::atomic<bool> g_busy{ false };
        // When a summary runs.
        enum MapLabel : int { kMenu = 0, kMatchPlus45s = 1, kMatchEnd = 2, kLabelCount = 3 };
        const char* const kLabels[kLabelCount] = { "menu", "match+45s", "match end" };

        // A K32* export from kernel32, resolved once (the K32-prefixed names are
        // the ones kernel32 exports, so there is no psapi link dependency).
        void* K32Proc(const char* name)
        {
            static HMODULE k32 = GetModuleHandleA("kernel32.dll");
            return k32 ? reinterpret_cast<void*>(GetProcAddress(k32, name)) : nullptr;
        }

        bool Cmp(const Ab& a, const Ab& b)
        {
            if (a.commit != b.commit) return a.commit < b.commit;
            return a.commit + a.reserve < b.commit + b.reserve;
        }

        uint64_t ResidentSample(uint64_t base, uint64_t size, uint64_t* sampled)
        {
            struct Wsx { void* va; ULONG_PTR attr; };
            using FnQws = BOOL(WINAPI*)(HANDLE, void*, DWORD);
            static const auto q = reinterpret_cast<FnQws>(K32Proc("K32QueryWorkingSetEx"));
            if (!q || size < kMinSampleBytes) return 0;
            const uint64_t n = size >> kSamplePageShift;
            uint64_t hit = 0, done = 0;
            Wsx buf[kSampleBatch];
            for (uint64_t i = 0; i < n;) {
                const uint64_t c = n - i > kSampleBatch ? kSampleBatch : n - i;
                for (uint64_t j = 0; j < c; ++j) {
                    buf[j].va = reinterpret_cast<void*>(static_cast<uintptr_t>(
                        base + ((i + j) << kSamplePageShift)));
                    buf[j].attr = 0;
                }
                if (!q(GetCurrentProcess(), buf, static_cast<DWORD>(c * sizeof buf[0]))) break;
                for (uint64_t j = 0; j < c; ++j)
                    if (buf[j].attr & kWsxValid) ++hit;
                done += c;
                i += c;
            }
            *sampled += done * kSamplePageBytes;
            return hit * kSamplePageBytes;
        }

        void Run(MapLabel label)
        {
            uint64_t c[kClassCount] = {}, r[kClassCount] = {}, pcRw = 0, pcWc = 0, pcOth = 0;
            uint64_t res[kClassCount] = {}, smp[kClassCount] = {};
            int nb = 0;
            const uint64_t t0 = ::engine::frame::Ms();
            uint8_t* a = nullptr;
            std::memset(g_ab, 0, sizeof g_ab);
            // The one shared definition of "what is at this address" is
            // engine::ptr::RegionOf (it wraps VirtualQuery).
            for (;;) {
                const engine::ptr::RegionFacts m = engine::ptr::RegionOf(
                    reinterpret_cast<uintptr_t>(a));
                if (!m.base)
                    break;
                uint8_t* next = reinterpret_cast<uint8_t*>(m.base) + m.size;
                if (m.state != MEM_FREE) {
                    const RegionClass ti = ClassOf(m);
                    const bool cm = m.state == MEM_COMMIT;
                    if (cm) c[ti] += m.size; else r[ti] += m.size;
                    const uint64_t rs = cm ? ResidentSample(m.base, m.size, &smp[ti]) : 0;
                    res[ti] += rs;
                    if (cm && ti == kPrivate) {
                        if (m.protect & PAGE_WRITECOMBINE) pcWc += m.size;
                        else if ((m.protect & kProtectMask) == PAGE_READWRITE) pcRw += m.size;
                        else pcOth += m.size;
                    }
                    const uint64_t ab = m.allocationBase ? m.allocationBase : m.base;
                    int k = -1;
                    for (int i = nb - 1; i >= 0 && i >= nb - kRecentSpan; --i)
                        if (g_ab[i].base == ab) { k = i; break; }
                    if (k < 0)
                        for (int i = 0; i < nb; ++i)
                            if (g_ab[i].base == ab) { k = i; break; }
                    if (k < 0 && nb < kMaxBases) {
                        k = nb++;
                        g_ab[k].base = ab;
                        g_ab[k].type = m.type;
                        if (m.type != MEM_PRIVATE) {
                            using FnName = DWORD(WINAPI*)(HANDLE, LPVOID, LPSTR, DWORD);
                            static const auto nm = reinterpret_cast<FnName>(K32Proc("K32GetMappedFileNameA"));
                            char path[MAX_PATH] = "";
                            if (nm && nm(GetCurrentProcess(), reinterpret_cast<void*>(m.base), path, sizeof path)) {
                                const char* s = std::strrchr(path, '\\');
                                std::snprintf(g_ab[k].owner, sizeof g_ab[k].owner, "%s", s ? s + 1 : path);
                            }
                        }
                    }
                    if (k >= 0) {
                        if (cm) {
                            g_ab[k].commit += m.size;
                            g_ab[k].res += rs;
                            if (m.protect & PAGE_WRITECOMBINE) g_ab[k].wc = 1;
                        } else {
                            g_ab[k].reserve += m.size;
                        }
                        g_ab[k].protOr |= cm ? (m.protect & kProtectMask) : 0;
                    }
                }
                if (next <= a) break;
                a = next;
                if (reinterpret_cast<uintptr_t>(a) >= kUserSpaceLimit) break;
            }
            std::sort(g_ab, g_ab + nb, Cmp);
            
            char line[900];
            int o = std::snprintf(line, sizeof line, "memmap: %s totals (MB commit/reserve, resident = sampled estimate):", kLabels[label]);
            for (int i = 0; i < kClassCount; ++i)
                o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o), " %s %.0f/%.0f res~%.0f;", kClassLabel[i],
                    c[i] / kMb, r[i] / kMb, smp[i] ? res[i] / kMb * (static_cast<double>(c[i]) / static_cast<double>(smp[i])) : 0.0);
            o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                " private commit by protection: RW %.0f, RW|WRITECOMBINE %.0f, other %.0f | %d allocation bases, walk %llu ms",
                pcRw / kMb, pcWc / kMb, pcOth / kMb, nb, static_cast<unsigned long long>(::engine::frame::Ms() - t0));
            TO1_LOG("%s", line);
            for (int i = 0; i < nb && i < kTop; ++i) {
                const Ab* b = &g_ab[i];
                if (!b->commit && !b->reserve) break;
                TO1_LOG("memmap: %s #%d base %016llx commit %.0f MB reserve %.0f MB %s%s prot %02x resident~%.0f MB %s",
                    kLabels[label], i + 1, static_cast<unsigned long long>(b->base), b->commit / kMb, b->reserve / kMb,
                    b->type == MEM_IMAGE ? "image" : b->type == MEM_MAPPED ? "mapped" : "private",
                    b->wc ? " write-combine" : "", static_cast<unsigned>(b->protOr), b->res / kMb,
                    b->owner[0] ? b->owner : "-");
            }
        }

        DWORD WINAPI Worker(LPVOID arg)
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            Run(static_cast<MapLabel>(reinterpret_cast<intptr_t>(arg)));
            g_busy.store(false, std::memory_order_release);
            return 0;
        }

        void Launch(MapLabel label)
        {
            if (g_busy.exchange(true, std::memory_order_acquire)) return;
            HANDLE t = CreateThread(nullptr, 0, Worker, reinterpret_cast<LPVOID>(static_cast<intptr_t>(label)), 0, nullptr);
            if (t) CloseHandle(t); else g_busy.store(false, std::memory_order_release);
        }

    } // namespace

    void Tick()
    {
        static int on = -1, menuDone = 0, wasIn = 0, plusDone = 0;
        static uint64_t inAt = 0;
        if (on < 0) {
            if (engine::frame::Count() < kFlagAfterFrames) return;
            on = engine::flag::Present("t2r-memmap.txt") ? 1 : 0;
            if (on) TO1_LOG("memmap: t2r-memmap.txt present - memory map summaries on (menu ~60 s after boot, match+45s, match end)");
        }
        if (!on) return;
        const bool in = net::match::liveness::Live();
        const uint64_t now = ::engine::frame::Ms();
        if (in && !wasIn) { inAt = now; plusDone = 0; }
        if (!in && wasIn) Launch(kMatchEnd);
        wasIn = in ? 1 : 0;
        if (in && !plusDone && now - inAt >= kMatchPlusMs) { plusDone = 1; Launch(kMatchPlus45s); }
        if (!in && !menuDone && engine::frame::Count() > kMenuMapFrame) { menuDone = 1; Launch(kMenu); }
    }

    void Reset() {}

} // namespace engine::memmap
