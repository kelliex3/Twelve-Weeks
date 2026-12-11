// mem-probe.cpp - the "mem:" line and the own-resource summary
// (port of tools/ext/mem_probe.c's VRAM probe and own summary).
//
// DXGI is loaded dynamically and called through raw vtable slots (no header /
// import dependency): the biggest adapter is cached, QueryVideoMemoryInfo gives
// local (VRAM) and non-local (shared) budget / usage. Any failure is one log
// line and the VRAM part is dropped. The own-resource summary runs on a worker
// thread and logs handles / GDI / USER / threads (the ext's engine-object and
// table counters have no owner in this checkout).
//
// Log "mem:". Not runtime-verified.

#include "gameplay/diag/mem-probe.hpp"

#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/match-liveness.hpp"

#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::mem_probe {

    namespace {

        struct Vmi { uint64_t budget, usage, avail, reserved; };

        void* g_adapter = nullptr;   // IDXGIAdapter3 of the biggest adapter (cached)
        int   g_vramState = 0;       // 0 untried, 1 ok, -1 unavailable

        void VramInit()
        {
            g_vramState = -1;
            HMODULE d = LoadLibraryA("dxgi.dll");
            using FnCf = long(__stdcall*)(const GUID*, void**);
            FnCf cf = d ? reinterpret_cast<FnCf>(reinterpret_cast<void*>(GetProcAddress(d, "CreateDXGIFactory1"))) : nullptr;
            if (!cf) { TO1_LOG("mem: vram probe unavailable (no dxgi.dll / CreateDXGIFactory1)"); return; }
            static const GUID IID_F1 = { 0x770aae78, 0xf26f, 0x4dba, { 0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87 } };
            static const GUID IID_A3 = { 0x645967a4, 0x1392, 0x4310, { 0xa7, 0x98, 0x80, 0x53, 0xce, 0x3e, 0x93, 0xfd } };
            void** fac = nullptr;
            if (cf(&IID_F1, reinterpret_cast<void**>(&fac)) < 0 || !fac) { TO1_LOG("mem: vram probe unavailable (factory)"); return; }
            using FnEnum = long(__stdcall*)(void*, unsigned, void**);
            using FnQi = long(__stdcall*)(void*, const GUID*, void**);
            using FnDesc1 = long(__stdcall*)(void*, void*);
            using FnRel = unsigned long(__stdcall*)(void*);
            FnEnum en = reinterpret_cast<FnEnum>((reinterpret_cast<void**>(*fac))[12]);   // IDXGIFactory1::EnumAdapters1
            void* best = nullptr;
            unsigned long long bestMem = 0;
            char bestName[64] = "";
            for (unsigned i = 0; i < 16; ++i) {
                void** ad = nullptr;
                if (en(fac, i, reinterpret_cast<void**>(&ad)) < 0 || !ad) break;
                struct Desc { WCHAR name[128]; UINT ven, dev, sub, rev; SIZE_T ded, sys, shared; LUID luid; UINT flags; } desc;
                std::memset(&desc, 0, sizeof desc);
                void** a3 = nullptr;
                if (reinterpret_cast<FnDesc1>((reinterpret_cast<void**>(*ad))[10])(ad, &desc) >= 0
                    && !(desc.flags & 2) && desc.ded >= bestMem
                    && reinterpret_cast<FnQi>((reinterpret_cast<void**>(*ad))[0])(ad, &IID_A3, reinterpret_cast<void**>(&a3)) >= 0 && a3) {
                    if (best) reinterpret_cast<FnRel>((reinterpret_cast<void**>(*reinterpret_cast<void**>(best)))[2])(best);
                    best = a3;
                    bestMem = desc.ded;
                    WideCharToMultiByte(CP_ACP, 0, desc.name, -1, bestName, sizeof bestName, nullptr, nullptr);
                }
                reinterpret_cast<FnRel>((reinterpret_cast<void**>(*ad))[2])(ad);
            }
            reinterpret_cast<FnRel>((reinterpret_cast<void**>(*fac))[2])(fac);
            if (!best) { TO1_LOG("mem: vram probe unavailable (no IDXGIAdapter3)"); return; }
            g_adapter = best;
            g_vramState = 1;
            TO1_LOG("mem: vram probe on '%s' (%llu MB dedicated)", bestName, static_cast<unsigned long long>(bestMem >> 20));
        }

        bool Vram(int group, Vmi* o)
        {
            using FnQ = long(__stdcall*)(void*, UINT, int, Vmi*);
            if (!g_adapter) return false;
            return reinterpret_cast<FnQ>((reinterpret_cast<void**>(*reinterpret_cast<void**>(g_adapter)))[14])(g_adapter, 0, group, o) >= 0;   // QueryVideoMemoryInfo(node 0, group)
        }

        // ---- the own-resource summary (worker thread: it walks every thread) ----
        volatile LONG g_busy = 0;
        int g_overLogged = 0;

        void OwnSummary(int atStart, int selfThread)
        {
            DWORD hc = 0;
            GetProcessHandleCount(GetCurrentProcess(), &hc);
            const DWORD gdi = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
            const DWORD usr = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
            int thr = 0;
            HANDLE sn = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
            if (sn != INVALID_HANDLE_VALUE) {
                THREADENTRY32 te;
                te.dwSize = sizeof te;
                const DWORD pid = GetCurrentProcessId();
                for (BOOL ok = Thread32First(sn, &te); ok; ok = Thread32Next(sn, &te))
                    if (te.th32OwnerProcessID == pid) ++thr;
                CloseHandle(sn);
            }
            if (thr >= selfThread) thr -= selfThread;
            TO1_LOG("mem: %s own: handles %lu, gdi %lu, user %lu, threads %d",
                atStart ? "[match start]" : "[match end]",
                static_cast<unsigned long>(hc), static_cast<unsigned long>(gdi),
                static_cast<unsigned long>(usr), thr);
        }

        DWORD WINAPI OwnWorker(LPVOID arg)
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            OwnSummary(static_cast<int>(reinterpret_cast<intptr_t>(arg)), 1);
            InterlockedExchange(&g_busy, 0);
            return 0;
        }

        void OwnLaunch(int atStart)
        {
            if (InterlockedCompareExchange(&g_busy, 1, 0)) return;
            HANDLE t = CreateThread(nullptr, 0, OwnWorker, reinterpret_cast<LPVOID>(static_cast<intptr_t>(atStart)), 0, nullptr);
            if (t) CloseHandle(t);
            else { InterlockedExchange(&g_busy, 0); OwnSummary(atStart, 0); }
        }

    } // namespace

    void Tick()
    {
        static uint64_t lastMs = 0, pfPrev = 0;
        static int wasIn = 0;
        const bool in = net::match::liveness::Live();
        const uint64_t now = GetTickCount64();
        const int edge = in != (wasIn != 0);
        wasIn = in ? 1 : 0;

        // the DXGI enumeration is a few ms of driver calls: run it in the menus
        if (!g_vramState && !in && !edge && engine::frame::Count() > 600) VramInit();
        if (!in && !edge) return;
        if (!edge && now - lastMs < 10000) return;
        lastMs = now;
        if (!g_vramState) VramInit();

        PROCESS_MEMORY_COUNTERS_EX pmc;
        std::memset(&pmc, 0, sizeof pmc);
        pmc.cb = sizeof pmc;
        using FnMem = BOOL(WINAPI*)(HANDLE, PROCESS_MEMORY_COUNTERS*, DWORD);
        static FnMem fn = nullptr;
        if (!fn) {
            HMODULE k32 = GetModuleHandleA("kernel32.dll");
            fn = k32 ? reinterpret_cast<FnMem>(reinterpret_cast<void*>(GetProcAddress(k32, "K32GetProcessMemoryInfo"))) : nullptr;
        }
        if (!fn || !fn(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof pmc)) return;

        const uint64_t pf = pmc.PageFaultCount;
        const uint64_t dpf = pfPrev && pf >= pfPrev ? pf - pfPrev : 0;
        pfPrev = pf;

        char v[160] = "vram n/a";
        Vmi l{}, nl{};
        if (g_vramState == 1 && Vram(0, &l) && Vram(1, &nl)) {
            std::snprintf(v, sizeof v, "vram used %llu / budget %llu MB (local), non-local %llu / %llu MB",
                static_cast<unsigned long long>(l.usage >> 20), static_cast<unsigned long long>(l.budget >> 20),
                static_cast<unsigned long long>(nl.usage >> 20), static_cast<unsigned long long>(nl.budget >> 20));
            if (l.budget && l.usage > l.budget && !g_overLogged) {
                g_overLogged = 1;
                TO1_LOG("mem: budget exceeded - local vram used %llu MB > budget %llu MB (the driver pages video memory: stutters)",
                    static_cast<unsigned long long>(l.usage >> 20), static_cast<unsigned long long>(l.budget >> 20));
            }
        }
        TO1_LOG("mem: %s ws %llu MB, private %llu MB, commit %llu MB, pagefaults +%llu/10s, %s",
            edge ? (in ? "[match start]" : "[match end]") : "",
            static_cast<unsigned long long>(pmc.WorkingSetSize >> 20),
            static_cast<unsigned long long>(pmc.PrivateUsage >> 20),
            static_cast<unsigned long long>(pmc.PagefileUsage >> 20),
            static_cast<unsigned long long>(dpf), v);
        if (edge) OwnLaunch(in ? 1 : 0);
    }

    void Reset()
    {
        // the VRAM adapter cache is process-wide; nothing per session
    }

} // namespace gameplay::mem_probe
