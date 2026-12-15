// stall-diag.cpp - whole-game stall detector (port of tools/ext/stall_diag.c's
// watchdog half; the frame statistics it also fed now live in engine::perf).
//
// A > 200 ms gap between ticks logs one line with the main thread's CPU time over
// the stall, the page faults and the watchdog samples. The watchdog (40 ms)
// suspends the main thread for a few microseconds, reads RIP + 160 stack words,
// resumes it, and keeps three samples per stall - no locks or allocation while it
// is suspended. Symbols are printed as module+off (engine::module).
//
// Opt-out t2r-no-stall-diag.txt. Log "stall:". Not runtime-verified.

#include "engine/core/diag/stall-diag.hpp"
#include "engine/core/exec/thread.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/module.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/perf.hpp"
#include "log.hpp"

#include <windows.h>
#include <psapi.h>

#include <cstdio>
#include <cstring>

namespace gameplay::stall_diag {

    namespace {

        // ---- tuning -----------------------------------------------------------------

        // The watchdog wakes and samples at this period.
        constexpr DWORD kWatchdogPeriodMs = 40;
        // A thread not ticking for this long is a stall worth sampling.
        constexpr std::int64_t kStallMinMs = 250;
        // Longer gaps are not a stall (clock jumps, debugger stops): 10 minutes.
        constexpr std::int64_t kStallMaxMs = 600000;
        // Minimum spacing of two samples of the same stall.
        constexpr std::int64_t kSampleGapMs = 220;
        // Samples kept per stall, and over the watchdog thread's whole life.
        constexpr std::uint32_t kSamplesPerStall = 3;
        constexpr std::uint32_t kSamplesTotal = 150;
        // Stack words copied per sample (64-bit words) and frames printed.
        constexpr int kStackWords = 160;
        constexpr int kFramesShown = 9;
        // One sample line, and the room its stack tail needs.
        constexpr int kLineCap = 420;
        constexpr int kLineReserve = 60;
        // Below this no user-mode pointer can point.
        constexpr std::uintptr_t kMinUserAddress = 0x10000;
        // Rights the watchdog needs on the sampled thread.
        constexpr DWORD kThreadAccess =
            THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION;

        // A tick gap this long is a stall line.
        constexpr std::int64_t kLogGapMs = 200;
        // Stall lines kept per session.
        constexpr std::uint32_t kMaxStallLines = 60;
        // FILETIME's unit is 100 ns: this many per ms.
        constexpr std::uint64_t kFileTime100nsPerMs = 10000;
        // Below this CPU ms over the stall the thread was blocked, not busy.
        constexpr std::uint64_t kBlockedCpuMs = 10;

        // ---- state ------------------------------------------------------------------

        volatile LONG  g_on = 0;          // the watchdog runs
        volatile int64_t g_beginQ = 0;    // QPC of the current tick's begin (0 = none yet)
        volatile LONG  g_inTick = 0;
        volatile DWORD g_mainTid = 0;
        int64_t g_qf = 1;                // QPC ticks per second
        uint64_t g_cpuStart = 0;          // thread CPU (100 ns) at the tick's begin
        volatile uint64_t g_wdFaults = 0; // page faults when the watchdog first saw this stall
        char g_wdText[kSamplesPerStall][kLineCap];
        volatile LONG g_wdSamples = 0;
        volatile int64_t g_wdFor = 0;     // the g_beginQ the samples belong to
        std::uint32_t g_logged = 0;

        bool Off() { return engine::flag::Present("t2r-no-stall-diag.txt"); }

        // QPC ticks between two counters, as whole ms.
        std::int64_t MsSince(std::int64_t from, std::int64_t to)
        {
            return from ? (to - from) * 1000 / g_qf : 0;
        }

        // The calling thread's CPU time (kernel + user), in 100 ns units.
        uint64_t CpuNow()
        {
            FILETIME c, e, k, u;
            if (!GetThreadTimes(GetCurrentThread(), &c, &e, &k, &u)) return 0;
            const auto toU64 = [](const FILETIME& t) {
                return (static_cast<uint64_t>(t.dwHighDateTime) << 32) | t.dwLowDateTime;
            };
            return toU64(k) + toU64(u);
        }

        // The process's page-fault count (K32GetProcessMemoryInfo, resolved once).
        uint64_t PfNow()
        {
            using Fn = BOOL(WINAPI*)(HANDLE, PROCESS_MEMORY_COUNTERS*, DWORD);
            static Fn fn = nullptr;
            if (!fn) {
                HMODULE k = GetModuleHandleA("kernel32.dll");
                fn = k ? reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(k, "K32GetProcessMemoryInfo"))) : nullptr;
            }
            PROCESS_MEMORY_COUNTERS pmc{};
            if (!fn || !fn(GetCurrentProcess(), &pmc, sizeof pmc)) return 0;
            return pmc.PageFaultCount;
        }

        DWORD WINAPI Watchdog(LPVOID)
        {
            const DWORD tid0 = g_mainTid;
            HANDLE thread = OpenThread(kThreadAccess, FALSE, tid0);
            if (!thread) return 0;
            std::int64_t lastSample = 0;
            std::uint32_t samples = 0;
            for (;;) {
                Sleep(kWatchdogPeriodMs);
                if (!g_on) break;
                if (g_mainTid != tid0) {   // the tick moved to another thread: sample that one
                    HANDLE next = OpenThread(kThreadAccess, FALSE, g_mainTid);
                    if (next) { CloseHandle(thread); thread = next; }
                }
                const std::int64_t begin = g_beginQ;
                const std::int64_t now = engine::perf::Qpc();
                const std::int64_t ms = MsSince(begin, now);
                if (!begin || ms < kStallMinMs || ms > kStallMaxMs || samples > kSamplesTotal) continue;
                if (g_wdFor != begin) { g_wdFor = begin; g_wdSamples = 0; g_wdFaults = PfNow(); lastSample = 0; }
                if (g_wdSamples >= static_cast<LONG>(kSamplesPerStall)
                    || (lastSample && MsSince(lastSample, now) < kSampleGapMs)) continue;
                CONTEXT ctx;
                std::memset(&ctx, 0, sizeof ctx);
                ctx.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
                uint64_t stack[kStackWords];
                SIZE_T got = 0;
                int ok = 0;
                if (SuspendThread(thread) != static_cast<DWORD>(-1)) {
                    if (GetThreadContext(thread, &ctx))
                        ok = ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(static_cast<uintptr_t>(ctx.Rsp)),
                                 stack, sizeof stack, &got) || got > 0;
                    ResumeThread(thread);
                }
                lastSample = now;
                ++samples;
                if (!ok) continue;
                char text[kLineCap];
                int n = std::snprintf(text, sizeof text, "@%lld ms rip ", static_cast<long long>(ms));
                n += engine::module::Describe(static_cast<std::uintptr_t>(ctx.Rip),
                    text + n, sizeof text - static_cast<std::size_t>(n));
                n += std::snprintf(text + n, sizeof text - static_cast<std::size_t>(n), " stack");
                int shown = 0;
                for (SIZE_T i = 0; i < got / sizeof(uint64_t) && shown < kFramesShown
                        && n < static_cast<int>(sizeof text) - kLineReserve; ++i) {
                    const uint64_t a = stack[i];
                    if (a < kMinUserAddress || !engine::ptr::ExecutableImage(static_cast<uintptr_t>(a))) continue;
                    n += std::snprintf(text + n, sizeof text - static_cast<std::size_t>(n), " ");
                    n += engine::module::Describe(static_cast<std::uintptr_t>(a),
                        text + n, sizeof text - static_cast<std::size_t>(n));
                    ++shown;
                }
                const LONG k = g_wdSamples;
                if (k < static_cast<LONG>(kSamplesPerStall)) {
                    std::snprintf(g_wdText[k], sizeof g_wdText[k], "%s", text);
                    g_wdSamples = k + 1;
                }
            }
            CloseHandle(thread);
            return 0;
        }

    } // namespace

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;
        if (Off()) { TO1_LOG("stall: off (t2r-no-stall-diag.txt)"); return; }
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        g_qf = f.QuadPart ? f.QuadPart : 1;
        g_on = 1;
        HANDLE t = CreateThread(nullptr, 0, Watchdog, nullptr, 0, nullptr);
        if (t) CloseHandle(t);
        TO1_LOG("stall: watchdog on (t2r-no-stall-diag.txt = off)");
    }

    void TickBegin()
    {
        if (Off()) return;
        if (!g_on) Install();
        const std::int64_t now = engine::perf::Qpc();
        const std::int64_t prev = g_beginQ;
        if (prev) {
            const std::int64_t ms = MsSince(prev, now);
            if (ms > kLogGapMs && g_logged++ < kMaxStallLines) {
                const uint64_t cpu = g_cpuStart ? (CpuNow() - g_cpuStart) / kFileTime100nsPerMs : 0;   // ms
                TO1_LOG("stall: %lld ms between ticks | last: between ticks (engine / render / GPU wait) | cpu %llu ms over the stall%s | page faults +%llu",
                    static_cast<long long>(ms), static_cast<unsigned long long>(cpu),
                    cpu < kBlockedCpuMs ? " (blocked waiting)" : " (busy)",
                    static_cast<unsigned long long>(PfNow() > g_wdFaults ? PfNow() - g_wdFaults : 0));
                const LONG n = g_wdSamples;
                for (LONG i = 0; i < n && i < static_cast<LONG>(kSamplesPerStall); ++i)
                    TO1_LOG("stall: main thread %s", g_wdText[i]);
            }
        }
        g_beginQ = now;
        g_mainTid = engine::thread::CurrentId();
        g_cpuStart = CpuNow();
        g_inTick = 1;
    }

    void TickEnd()
    {
        g_inTick = 0;
    }

    void Reset() {}

} // namespace gameplay::stall_diag
