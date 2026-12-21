// mem-probe.cpp - the "mem:" line and the own-resource summary
// (port of tools/ext/mem_probe.c's VRAM probe and own summary).
//
// DXGI is loaded dynamically (no import dependency) but called through its
// real interfaces (IDXGIFactory1 / IDXGIAdapter1 / IDXGIAdapter3), so no raw
// vtable slots. The biggest adapter is cached; QueryVideoMemoryInfo gives
// local (VRAM) and non-local (shared) budget / usage. Any failure is one log
// line and the VRAM part is dropped. The own-resource summary runs on a worker
// thread and logs handles / GDI / USER / threads.
//
// Log "mem:". Not runtime-verified.

#include "engine/core/data/utf16.hpp"
#include "engine/core/diag/mem-probe.hpp"

#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"

#include <windows.h>

#include <dxgi.h>
#include <dxgi1_4.h>   // IDXGIAdapter3 (QueryVideoMemoryInfo)
#include <psapi.h>
#include <tlhelp32.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::mem_probe {

    namespace {

        constexpr std::uint64_t kBytesPerMb = 1ull << 20;
        constexpr UINT kMaxAdapters = 16;       // enumerate at most this many
        constexpr std::uint64_t kReportMs = 10000;
        constexpr std::uint64_t kVramInitFrame = 600;   // menus are up by then

        // ---- VRAM through DXGI (platform detail, engine-level) -----------------

    struct VideoMemory {
        std::uint64_t localUsed = 0, localBudget = 0;
        std::uint64_t nonLocalUsed = 0, nonLocalBudget = 0;
        bool ok = false;
    };


    namespace {

        enum VramState : int { kVramUntried = 0, kVramOk = 1, kVramUnavailable = -1 };

        IDXGIAdapter3* g_adapter = nullptr;   // biggest adapter (cached)
        int            g_vramState = kVramUntried;

        using FnCreateFactory = HRESULT(WINAPI*)(REFIID, void**);

        bool Vram(DXGI_MEMORY_SEGMENT_GROUP group, DXGI_QUERY_VIDEO_MEMORY_INFO* o)
        {
            return g_adapter && SUCCEEDED(g_adapter->QueryVideoMemoryInfo(0, group, o));
        }

    } // namespace

    void VramInit()
    {
        if (g_vramState != kVramUntried)
            return;
        g_vramState = kVramUnavailable;
        HMODULE d = LoadLibraryA("dxgi.dll");
        const auto cf = d ? reinterpret_cast<FnCreateFactory>(
            reinterpret_cast<void*>(GetProcAddress(d, "CreateDXGIFactory1"))) : nullptr;
        if (!cf) {
            TO1_LOG("mem: vram probe unavailable (no dxgi.dll / CreateDXGIFactory1)");
            return;
        }
        IDXGIFactory1* fac = nullptr;
        if (FAILED(cf(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&fac))) || !fac) {
            TO1_LOG("mem: vram probe unavailable (factory)");
            return;
        }
        IDXGIAdapter3* best = nullptr;
        SIZE_T bestMem = 0;
        char bestName[64] = "";
        for (UINT i = 0; i < kMaxAdapters; ++i) {
            IDXGIAdapter1* ad = nullptr;
            if (fac->EnumAdapters1(i, &ad) < 0 || !ad)
                break;
            DXGI_ADAPTER_DESC1 desc{};
            IDXGIAdapter3* a3 = nullptr;
            if (SUCCEEDED(ad->GetDesc1(&desc))
                && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
                && desc.DedicatedVideoMemory >= bestMem
                && SUCCEEDED(ad->QueryInterface(__uuidof(IDXGIAdapter3),
                       reinterpret_cast<void**>(&a3))) && a3) {
                if (best)
                    best->Release();
                best = a3;
                bestMem = desc.DedicatedVideoMemory;
                std::snprintf(bestName, sizeof bestName, "%s",
                    engine::utf16::WideToAcp(desc.Description).c_str());
            }
            ad->Release();
        }
        fac->Release();
        if (!best) {
            TO1_LOG("mem: vram probe unavailable (no IDXGIAdapter3)");
            return;
        }
        g_adapter = best;
        g_vramState = kVramOk;
        TO1_LOG("mem: vram probe on '%s' (%llu MB dedicated)", bestName,
            static_cast<unsigned long long>(bestMem / kBytesPerMb));
    }

    VideoMemory VramMemory()
    {
        VideoMemory out;
        if (g_vramState != kVramOk)
            return out;
        DXGI_QUERY_VIDEO_MEMORY_INFO l{}, nl{};
        if (!Vram(DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &l)
            || !Vram(DXGI_MEMORY_SEGMENT_GROUP_NON_LOCAL, &nl))
            return out;
        out.localUsed = l.CurrentUsage;
        out.localBudget = l.Budget;
        out.nonLocalUsed = nl.CurrentUsage;
        out.nonLocalBudget = nl.Budget;
        out.ok = true;
        return out;
    }

        // ---- the own-resource summary (worker thread: it walks every thread) ----

        std::atomic<bool> g_busy{ false };
        bool g_overLogged = false;

        int ThreadCount()
        {
            int thr = 0;
            HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
            if (sn == INVALID_HANDLE_VALUE)
                return 0;
            THREADENTRY32 te;
            te.dwSize = sizeof te;
            const DWORD pid = GetCurrentProcessId();
            for (BOOL ok = Thread32First(sn, &te); ok; ok = Thread32Next(sn, &te))
                if (te.th32OwnerProcessID == pid)
                    ++thr;
            CloseHandle(sn);
            return thr;
        }

        void OwnSummary(bool atStart, int selfThreads)
        {
            DWORD hc = 0;
            GetProcessHandleCount(GetCurrentProcess(), &hc);
            const DWORD gdi = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
            const DWORD usr = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
            int thr = ThreadCount();
            if (thr >= selfThreads)
                thr -= selfThreads;
            TO1_LOG("mem: %s own: handles %lu, gdi %lu, user %lu, threads %d",
                atStart ? "[match start]" : "[match end]",
                static_cast<unsigned long>(hc), static_cast<unsigned long>(gdi),
                static_cast<unsigned long>(usr), thr);
        }

        DWORD WINAPI OwnWorker(LPVOID arg)
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            OwnSummary(reinterpret_cast<intptr_t>(arg) != 0, 1);
            g_busy.store(false, std::memory_order_release);
            return 0;
        }

        void OwnLaunch(bool atStart)
        {
            if (g_busy.exchange(true, std::memory_order_acquire))
                return;
            HANDLE t = CreateThread(nullptr, 0, OwnWorker,
                reinterpret_cast<LPVOID>(static_cast<intptr_t>(atStart)), 0, nullptr);
            if (t)
                CloseHandle(t);
            else {
                g_busy.store(false, std::memory_order_release);
                OwnSummary(atStart, 0);
            }
        }

        // K32GetProcessMemoryInfo from kernel32 (no psapi.lib link dependency).
        bool ProcessMemory(PROCESS_MEMORY_COUNTERS_EX& pmc)
        {
            using FnMem = BOOL(WINAPI*)(HANDLE, PROCESS_MEMORY_COUNTERS*, DWORD);
            static FnMem fn = nullptr;
            if (!fn) {
                HMODULE k32 = GetModuleHandleA("kernel32.dll");
                fn = k32 ? reinterpret_cast<FnMem>(
                    reinterpret_cast<void*>(GetProcAddress(k32, "K32GetProcessMemoryInfo"))) : nullptr;
            }
            std::memset(&pmc, 0, sizeof pmc);
            pmc.cb = sizeof pmc;
            return fn && fn(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc),
                sizeof pmc);
        }

    } // namespace

    VramNow VramState() noexcept
    {
        const VideoMemory vm = VramMemory();
        VramNow out;
        out.used = vm.localUsed;
        out.budget = vm.localBudget;
        out.ok = vm.ok;
        return out;
    }

    void Tick()
    {
        static std::uint64_t lastMs = 0, pfPrev = 0;
        static int wasIn = 0;
        const bool in = net::match::liveness::Live();
        const std::uint64_t now = engine::frame::Ms();
        const bool edge = in != (wasIn != 0);
        wasIn = in ? 1 : 0;

        static bool vramTried = false;
        // the DXGI enumeration is a few ms of driver calls: run it in the menus
        if (!vramTried && !in && !edge && engine::frame::Count() > kVramInitFrame) {
            VramInit();
            vramTried = true;
        }
        if (!in && !edge)
            return;
        if (!edge && now - lastMs < kReportMs)
            return;
        lastMs = now;
        if (!vramTried) {
            VramInit();
            vramTried = true;
        }

        PROCESS_MEMORY_COUNTERS_EX pmc;
        if (!ProcessMemory(pmc))
            return;

        const std::uint64_t pf = pmc.PageFaultCount;
        const std::uint64_t dpf = pfPrev && pf >= pfPrev ? pf - pfPrev : 0;
        pfPrev = pf;

        char v[160] = "vram n/a";
        const VideoMemory vm = VramMemory();
        if (vm.ok) {
            std::snprintf(v, sizeof v,
                "vram used %llu / budget %llu MB (local), non-local %llu / %llu MB",
                static_cast<unsigned long long>(vm.localUsed / kBytesPerMb),
                static_cast<unsigned long long>(vm.localBudget / kBytesPerMb),
                static_cast<unsigned long long>(vm.nonLocalUsed / kBytesPerMb),
                static_cast<unsigned long long>(vm.nonLocalBudget / kBytesPerMb));
            if (vm.localBudget && vm.localUsed > vm.localBudget && !g_overLogged) {
                g_overLogged = true;
                TO1_LOG("mem: budget exceeded - local vram used %llu MB > budget %llu MB (the driver pages video memory: stutters)",
                    static_cast<unsigned long long>(vm.localUsed / kBytesPerMb),
                    static_cast<unsigned long long>(vm.localBudget / kBytesPerMb));
            }
        }
        TO1_LOG("mem: %s ws %llu MB, private %llu MB, commit %llu MB, pagefaults +%llu/10s, %s",
            edge ? (in ? "[match start]" : "[match end]") : "",
            static_cast<unsigned long long>(pmc.WorkingSetSize / kBytesPerMb),
            static_cast<unsigned long long>(pmc.PrivateUsage / kBytesPerMb),
            static_cast<unsigned long long>(pmc.PagefileUsage / kBytesPerMb),
            static_cast<unsigned long long>(dpf), v);
        if (edge)
            OwnLaunch(in);
    }

    void Reset()
    {
        // the VRAM adapter cache is process-wide; nothing per session
    }

} // namespace engine::mem_probe
