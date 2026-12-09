// stall-diag.cpp - whole-game stall detector (port of tools/ext/stall_diag.c's
// watchdog half; the frame statistics it also fed now live in engine::perf).
//
// A > 200 ms gap between ticks logs one line with the main thread's CPU time over
// the stall, the page faults and the watchdog samples. The watchdog (40 ms)
// suspends the main thread for a few microseconds, reads RIP + 160 stack words,
// resumes it, and keeps three samples per stall - no locks or allocation while it
// is suspended. Symbols are printed as module+off.
//
// Opt-out t2r-no-stall-diag.txt. Log "stall:". Not runtime-verified.

#include "stall-diag.hpp"

#include "engine/core/flag.hpp"
#include "engine/core/ptr.hpp"
#include "log.hpp"

#include <windows.h>
#include <psapi.h>

#include <cstdio>
#include <cstring>

namespace gameplay::stall_diag {

    namespace {

        volatile LONG  g_on = 0;          // the watchdog runs
        volatile int64_t g_beginQ = 0;    // QPC of the current tick's begin (0 = none yet)
        volatile LONG  g_inTick = 0;
        volatile DWORD g_mainTid = 0;
        int64_t g_qf = 1;
        uint64_t g_cpuStart = 0;
        volatile uint64_t g_wdPf = 0;
        char g_wdTxt[3][420];
        volatile LONG g_wdN = 0;
        volatile int64_t g_wdFor = 0;
        uint32_t g_logged = 0;

        bool Off() { return engine::flag::Present("t2r-no-stall-diag.txt"); }

        uint64_t CpuNow()
        {
            FILETIME c, e, k, u;
            if (!GetThreadTimes(GetCurrentThread(), &c, &e, &k, &u)) return 0;
            return ((static_cast<uint64_t>(k.dwHighDateTime) << 32) | k.dwLowDateTime)
                 + ((static_cast<uint64_t>(u.dwHighDateTime) << 32) | u.dwLowDateTime);
        }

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

        int Sym(char* out, int cap, uint64_t a)
        {
            HMODULE m = nullptr;
            if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    reinterpret_cast<LPCSTR>(static_cast<uintptr_t>(a)), &m) || !m)
                return std::snprintf(out, static_cast<size_t>(cap), "%llx", static_cast<unsigned long long>(a));
            char p[MAX_PATH];
            const DWORD n = GetModuleFileNameA(m, p, sizeof p);
            const char* b = p;
            for (DWORD i = 0; i < n; ++i)
                if (p[i] == '\\' || p[i] == '/') b = p + i + 1;
            return std::snprintf(out, static_cast<size_t>(cap), "%s+%llx", b,
                static_cast<unsigned long long>(a - static_cast<uint64_t>(reinterpret_cast<uintptr_t>(m))));
        }

        bool IsCode(uint64_t a)
        {
            MEMORY_BASIC_INFORMATION mi{};
            if (a < 0x10000 || !VirtualQuery(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), &mi, sizeof mi)) return false;
            return mi.State == MEM_COMMIT && mi.Type == MEM_IMAGE
                && (mi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY));
        }

        DWORD WINAPI Watchdog(LPVOID)
        {
            const DWORD t0 = g_mainTid;
            HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, t0);
            if (!th) return 0;
            int64_t lastSample = 0;
            uint32_t samples = 0;
            for (;;) {
                Sleep(40);
                if (!g_on) break;
                if (g_mainTid != t0) {
                    HANDLE nt = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, g_mainTid);
                    if (nt) { CloseHandle(th); th = nt; }
                }
                const int64_t b = g_beginQ;
                LARGE_INTEGER c;
                QueryPerformanceCounter(&c);
                const int64_t ms = (c.QuadPart - b) * 1000 / g_qf;
                if (!b || ms < 250 || ms > 600000 || samples > 150) continue;
                if (g_wdFor != b) { g_wdFor = b; g_wdN = 0; g_wdPf = PfNow(); lastSample = 0; }
                if (g_wdN >= 3 || (lastSample && (c.QuadPart - lastSample) * 1000 / g_qf < 220)) continue;
                CONTEXT ctx;
                std::memset(&ctx, 0, sizeof ctx);
                ctx.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
                uint64_t stk[160];
                SIZE_T got = 0;
                int ok = 0;
                if (SuspendThread(th) != static_cast<DWORD>(-1)) {
                    if (GetThreadContext(th, &ctx))
                        ok = ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(static_cast<uintptr_t>(ctx.Rsp)),
                                 stk, sizeof stk, &got) || got > 0;
                    ResumeThread(th);
                }
                lastSample = c.QuadPart;
                ++samples;
                if (!ok) continue;
                char t[420];
                int n = std::snprintf(t, sizeof t, "@%lld ms rip ", static_cast<long long>(ms));
                n += Sym(t + n, static_cast<int>(sizeof t) - n, ctx.Rip);
                n += std::snprintf(t + n, sizeof t - static_cast<size_t>(n), " stack");
                int shown = 0;
                for (SIZE_T i = 0; i < got / 8 && shown < 9 && n < static_cast<int>(sizeof t) - 60; ++i) {
                    if (!IsCode(stk[i])) continue;
                    n += std::snprintf(t + n, sizeof t - static_cast<size_t>(n), " ");
                    n += Sym(t + n, static_cast<int>(sizeof t) - n, stk[i]);
                    ++shown;
                }
                const LONG k = g_wdN;
                if (k < 3) {
                    std::snprintf(g_wdTxt[k], sizeof g_wdTxt[k], "%s", t);
                    g_wdN = k + 1;
                }
            }
            CloseHandle(th);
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
        LARGE_INTEGER c;
        QueryPerformanceCounter(&c);
        const int64_t prev = g_beginQ;
        const int64_t now = c.QuadPart;
        if (prev) {
            const int64_t ms = (now - prev) * 1000 / g_qf;
            if (ms > 200 && g_logged++ < 60) {
                const uint64_t cpu = g_cpuStart ? (CpuNow() - g_cpuStart) / 10000 : 0;   // ms
                TO1_LOG("stall: %lld ms between ticks | last: between ticks (engine / render / GPU wait) | cpu %llu ms over the stall%s | page faults +%llu",
                    static_cast<long long>(ms), static_cast<unsigned long long>(cpu),
                    cpu < 10 ? " (blocked waiting)" : " (busy)",
                    static_cast<unsigned long long>(PfNow() > g_wdPf ? PfNow() - g_wdPf : 0));
                const LONG n = g_wdN;
                for (LONG i = 0; i < n && i < 3; ++i)
                    TO1_LOG("stall: main thread %s", g_wdTxt[i]);
            }
        }
        g_beginQ = now;
        g_mainTid = GetCurrentThreadId();
        g_cpuStart = CpuNow();
        g_inTick = 1;
    }

    void TickEnd()
    {
        g_inTick = 0;
    }

    void Reset() {}

} // namespace gameplay::stall_diag
