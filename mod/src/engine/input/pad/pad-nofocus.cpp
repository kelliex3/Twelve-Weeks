// The "Enable Joypad w/o Focus" debug byte and its version guard.

#include "engine/input/pad/pad-nofocus.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "log.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>

namespace engine::pad::nofocus {

    namespace {

        uint8_t          g_prev = 0;
        std::atomic<int> g_set{ 0 };

        // The one pinned address that cannot be pattern-matched: version-guarded.
        uint8_t* Address()
        {
            uint8_t* exe = engine::exe::Bytes();
            if (!exe)
                return nullptr;
            const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(exe);
            const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(exe + dos->e_lfanew);
            if (nt->FileHeader.TimeDateStamp != addresses::kExeTimestamp
                || nt->OptionalHeader.SizeOfImage != addresses::kExeSizeOfImage) {
                static int logged = 0;
                if (!logged++) {
                    logged = 1;
                    TO1_LOG("[padinj] unsupported exe version - unfocused input unavailable\n");
                }
                return nullptr;
            }
            return exe + addresses::kPadNoFocus;
        }

    } // namespace

    bool On()
    {
        return g_set.load(std::memory_order_relaxed) != 0;
    }

    void Set(bool on)
    {
        uint8_t* p = Address();
        if (!p || IsBadWritePtr(p, 1))
            return;
        const int set = g_set.load(std::memory_order_relaxed);
        if (on && !set) {
            g_prev = *p;
            DWORD old{};
            if (!VirtualProtect(p, 1, PAGE_READWRITE, &old))
                return;
            *p = 1;
            VirtualProtect(p, 1, old, &old);
            FlushInstructionCache(GetCurrentProcess(), p, 1);
            g_set.store(1, std::memory_order_relaxed);
            TO1_LOG("[padinj] unfocused-window input ON (rva 0x%X, was %u)\n", addresses::kPadNoFocus, g_prev);
        } else if (!on && set) {
            DWORD old{};
            if (!VirtualProtect(p, 1, PAGE_READWRITE, &old))
                return;
            *p = g_prev;
            VirtualProtect(p, 1, old, &old);
            FlushInstructionCache(GetCurrentProcess(), p, 1);
            g_set.store(0, std::memory_order_relaxed);
            TO1_LOG("[padinj] unfocused-window input restored\n");
        }
    }

} // namespace engine::pad::nofocus
