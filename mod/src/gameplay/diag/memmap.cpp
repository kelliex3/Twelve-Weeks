// memmap.cpp - virtual-memory summary of this process
// (port of tools/ext/memmap.c). Opt-in t2r-memmap.txt.
//
// Output (TO1_LOG "memmap:"): per-class commit / reserve / sampled resident
// totals (image / mapped / private), private commit split by protection
// (RW / RW|WRITECOMBINE / other), and the top allocation bases by commit with
// their owner module / mapped file. K32QueryWorkingSetEx and
// K32GetMappedFileNameA are resolved from kernel32 (no new link dependency).
// Not runtime-verified.

#include "gameplay/diag/memmap.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/match-liveness.hpp"

#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::memmap {

    namespace {

        constexpr int kTop = 20;
        constexpr int kMaxBases = 4096;

        struct Ab { uint64_t base = 0, commit = 0, reserve = 0, res = 0; DWORD type = 0; DWORD protOr = 0; int wc = 0; char owner[96] = {}; };
        Ab g_ab[kMaxBases];
        volatile LONG g_busy = 0;
        const char* const kLabels[] = { "menu", "match+45s", "match end" };

        bool Cmp(const Ab& a, const Ab& b)
        {
            if (a.commit != b.commit) return a.commit < b.commit;
            return a.commit + a.reserve < b.commit + b.reserve;
        }

        uint64_t ResidentSample(uint64_t base, uint64_t size, uint64_t* sampled)
        {
            struct Wsx { void* va; ULONG_PTR attr; };
            using FnQws = BOOL(WINAPI*)(HANDLE, void*, DWORD);
            static FnQws q = nullptr;
            static int tried = 0;
            if (!tried) {
                tried = 1;
                HMODULE k = GetModuleHandleA("kernel32.dll");
                q = k ? reinterpret_cast<FnQws>(reinterpret_cast<void*>(GetProcAddress(k, "K32QueryWorkingSetEx"))) : nullptr;
            }
            if (!q || size < 0x40000) return 0;
            const uint64_t n = size >> 18;
            uint64_t hit = 0, done = 0;
            Wsx buf[256];
            for (uint64_t i = 0; i < n;) {
                const uint64_t c = n - i > 256 ? 256 : n - i;
                for (uint64_t j = 0; j < c; ++j) {
                    buf[j].va = reinterpret_cast<void*>(static_cast<uintptr_t>(base + ((i + j) << 18)));
                    buf[j].attr = 0;
                }
                if (!q(GetCurrentProcess(), buf, static_cast<DWORD>(c * sizeof buf[0]))) break;
                for (uint64_t j = 0; j < c; ++j)
                    if (buf[j].attr & 1) ++hit;
                done += c;
                i += c;
            }
            *sampled += done << 18;
            return hit << 18;
        }

        void Run(int label)
        {
            static const char* const T[] = { "image", "mapped", "private" };
            uint64_t c[3] = {}, r[3] = {}, pcRw = 0, pcWc = 0, pcOth = 0, res[3] = {}, smp[3] = {};
            int nb = 0;
            const uint64_t t0 = GetTickCount64();
            MEMORY_BASIC_INFORMATION m{};
            uint8_t* a = nullptr;
            std::memset(g_ab, 0, sizeof g_ab);
            while (VirtualQuery(a, &m, sizeof m) == sizeof m) {
                uint8_t* next = static_cast<uint8_t*>(m.BaseAddress) + m.RegionSize;
                if (m.State != MEM_FREE) {
                    const int ti = m.Type == MEM_IMAGE ? 0 : m.Type == MEM_MAPPED ? 1 : 2;
                    const bool cm = m.State == MEM_COMMIT;
                    if (cm) c[ti] += m.RegionSize; else r[ti] += m.RegionSize;
                    const uint64_t rs = cm ? ResidentSample(reinterpret_cast<uint64_t>(m.BaseAddress), m.RegionSize, &smp[ti]) : 0;
                    res[ti] += rs;
                    if (cm && ti == 2) {
                        if (m.Protect & PAGE_WRITECOMBINE) pcWc += m.RegionSize;
                        else if ((m.Protect & 0xFF) == PAGE_READWRITE) pcRw += m.RegionSize;
                        else pcOth += m.RegionSize;
                    }
                    const uint64_t ab = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(m.AllocationBase ? m.AllocationBase : m.BaseAddress));
                    int k = -1;
                    for (int i = nb - 1; i >= 0 && i >= nb - 8; --i)
                        if (g_ab[i].base == ab) { k = i; break; }
                    if (k < 0)
                        for (int i = 0; i < nb; ++i)
                            if (g_ab[i].base == ab) { k = i; break; }
                    if (k < 0 && nb < kMaxBases) {
                        k = nb++;
                        g_ab[k].base = ab;
                        g_ab[k].type = m.Type;
                        if (m.Type != MEM_PRIVATE) {
                            using FnName = DWORD(WINAPI*)(HANDLE, LPVOID, LPSTR, DWORD);
                            static FnName nm = nullptr;
                            if (!nm) {
                                HMODULE k32 = GetModuleHandleA("kernel32.dll");
                                nm = k32 ? reinterpret_cast<FnName>(reinterpret_cast<void*>(GetProcAddress(k32, "K32GetMappedFileNameA"))) : nullptr;
                            }
                            char path[MAX_PATH] = "";
                            if (nm && nm(GetCurrentProcess(), m.BaseAddress, path, sizeof path)) {
                                const char* s = std::strrchr(path, '\\');
                                std::snprintf(g_ab[k].owner, sizeof g_ab[k].owner, "%s", s ? s + 1 : path);
                            }
                        }
                    }
                    if (k >= 0) {
                        if (cm) {
                            g_ab[k].commit += m.RegionSize;
                            g_ab[k].res += rs;
                            if (m.Protect & PAGE_WRITECOMBINE) g_ab[k].wc = 1;
                        } else {
                            g_ab[k].reserve += m.RegionSize;
                        }
                        g_ab[k].protOr |= cm ? (m.Protect & 0xFF) : 0;
                    }
                }
                if (next <= a) break;
                a = next;
                if (reinterpret_cast<uintptr_t>(a) >= 0x7FFFFFFF0000ull) break;
            }
            std::sort(g_ab, g_ab + nb, Cmp);
            const double MB = 1048576.0;
            char line[900];
            int o = std::snprintf(line, sizeof line, "memmap: %s totals (MB commit/reserve, resident = sampled estimate):", kLabels[label]);
            for (int i = 0; i < 3; ++i)
                o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o), " %s %.0f/%.0f res~%.0f;", T[i],
                    c[i] / MB, r[i] / MB, smp[i] ? res[i] / MB * (static_cast<double>(c[i]) / static_cast<double>(smp[i])) : 0.0);
            o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                " private commit by protection: RW %.0f, RW|WRITECOMBINE %.0f, other %.0f | %d allocation bases, walk %llu ms",
                pcRw / MB, pcWc / MB, pcOth / MB, nb, static_cast<unsigned long long>(GetTickCount64() - t0));
            TO1_LOG("%s", line);
            for (int i = 0; i < nb && i < kTop; ++i) {
                const Ab* b = &g_ab[i];
                if (!b->commit && !b->reserve) break;
                TO1_LOG("memmap: %s #%d base %016llx commit %.0f MB reserve %.0f MB %s%s prot %02x resident~%.0f MB %s",
                    kLabels[label], i + 1, static_cast<unsigned long long>(b->base), b->commit / MB, b->reserve / MB,
                    b->type == MEM_IMAGE ? "image" : b->type == MEM_MAPPED ? "mapped" : "private",
                    b->wc ? " write-combine" : "", static_cast<unsigned>(b->protOr), b->res / MB,
                    b->owner[0] ? b->owner : "-");
            }
        }

        DWORD WINAPI Worker(LPVOID arg)
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            Run(static_cast<int>(reinterpret_cast<intptr_t>(arg)));
            InterlockedExchange(&g_busy, 0);
            return 0;
        }

        void Launch(int label)
        {
            if (InterlockedCompareExchange(&g_busy, 1, 0)) return;
            HANDLE t = CreateThread(nullptr, 0, Worker, reinterpret_cast<LPVOID>(static_cast<intptr_t>(label)), 0, nullptr);
            if (t) CloseHandle(t); else InterlockedExchange(&g_busy, 0);
        }

    } // namespace

    void Tick()
    {
        static int on = -1, menuDone = 0, wasIn = 0, plusDone = 0;
        static uint64_t inAt = 0;
        if (on < 0) {
            if (engine::frame::Count() < 300) return;
            on = engine::flag::Present("t2r-memmap.txt") ? 1 : 0;
            if (on) TO1_LOG("memmap: t2r-memmap.txt present - memory map summaries on (menu ~60 s after boot, match+45s, match end)");
        }
        if (!on) return;
        const bool in = net::match::liveness::Live();
        const uint64_t now = GetTickCount64();
        if (in && !wasIn) { inAt = now; plusDone = 0; }
        if (!in && wasIn) Launch(2);
        wasIn = in ? 1 : 0;
        if (in && !plusDone && now - inAt >= 45000) { plusDone = 1; Launch(1); }
        if (!in && !menuDone && engine::frame::Count() > 3600) { menuDone = 1; Launch(0); }
    }

    void Reset() {}

} // namespace gameplay::memmap
