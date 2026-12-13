#include "engine/core/memory/patch.hpp"

#include <windows.h>

#include <cstring>
#include <limits>

namespace engine::patch {

    namespace {

        // AllocNear scan: 16 MB steps out to ~1.75 GB each way (inside the
        // signed 32-bit rip displacement), stopping at the first free region.
        constexpr std::uintptr_t kAllocStep  = 0x1000000;
        constexpr std::uintptr_t kAllocReach = 0x70000000;

    } // namespace

    bool WriteCode(void* at, const void* src, std::size_t bytes) noexcept
    {
        if (!at || !src || !bytes)
            return false;
        DWORD old = 0;
        if (!VirtualProtect(at, bytes, PAGE_EXECUTE_READWRITE, &old))
            return false;
        std::memcpy(at, src, bytes);
        VirtualProtect(at, bytes, old, &old);
        FlushInstructionCache(GetCurrentProcess(), at, bytes);
        return true;
    }

    bool WriteData(void* at, const void* src, std::size_t bytes) noexcept
    {
        if (!at || !src || !bytes)
            return false;
        DWORD old = 0;
        if (!VirtualProtect(at, bytes, PAGE_READWRITE, &old))
            return false;
        std::memcpy(at, src, bytes);
        VirtualProtect(at, bytes, old, &old);
        return true;
    }

    bool RepointRip32(std::uint8_t* instruction, std::size_t dispOffset, const void* target) noexcept
    {
        if (!instruction || !target)
            return false;
        const auto next = reinterpret_cast<std::intptr_t>(instruction + dispOffset + sizeof(std::int32_t));
        const auto dest = reinterpret_cast<std::intptr_t>(target);
        const std::intptr_t rel = dest - next;
        if (rel < std::numeric_limits<std::int32_t>::min() || rel > std::numeric_limits<std::int32_t>::max())
            return false;
        const auto disp = static_cast<std::int32_t>(rel);
        return WriteCode(instruction + dispOffset, &disp, sizeof disp);
    }

    void* Alloc(std::size_t bytes)
    {
        return bytes ? VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
                     : nullptr;
    }

    void Free(void* p) noexcept
    {
        if (p)
            VirtualFree(p, 0, MEM_RELEASE);
    }

    void* AllocNear(const void* anchor, std::size_t bytes) noexcept
    {
        if (!anchor || !bytes)
            return nullptr;
        SYSTEM_INFO si{};
        GetSystemInfo(&si);
        const std::uintptr_t gran = si.dwAllocationGranularity ? si.dwAllocationGranularity : 0x10000;
        const std::uintptr_t lo = reinterpret_cast<std::uintptr_t>(anchor);
        for (std::uintptr_t off = kAllocStep; off < kAllocReach; off += kAllocStep) {
            for (int dir = 0; dir < 2; ++dir) {
                std::uintptr_t hint = dir ? lo + off : (lo > off ? lo - off : 0);
                hint &= ~(gran - 1);
                if (!hint)
                    continue;
                void* p = VirtualAlloc(reinterpret_cast<void*>(hint), bytes,
                                       MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
                if (p)
                    return p;
            }
        }
        return nullptr;
    }

} // namespace engine::patch
