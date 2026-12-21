// Rel32 call-site discovery in the game's executable pages.

#include "scan.hpp"

#include "exe.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"

#include <windows.h>

#include <algorithm>
#include <cstring>

namespace engine::scan {

    namespace {

        bool Executable(DWORD protect)
        {
            return (protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ
                    | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
        }

    }

    std::vector<std::uint8_t*> CallSites(std::uint8_t* fn)
    {
        std::vector<std::uint8_t*> sites;
        if (!fn)
            return sites;
        std::uint8_t* const base = engine::exe::Bytes();
        if (!base)
            return sites;
        const auto size = Utility::memory::get_module_size(
            reinterpret_cast<HMODULE>(base)).value_or(0);
        std::uint8_t* const end = base + size;

        for (uintptr_t addr = reinterpret_cast<uintptr_t>(base);
             addr < reinterpret_cast<uintptr_t>(end);) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (!VirtualQuery(reinterpret_cast<LPCVOID>(addr), &mbi, sizeof mbi))
                break;
            const auto regionSize = mbi.RegionSize;
            if (!regionSize)
                break;

            std::uint8_t* region = static_cast<std::uint8_t*>(mbi.BaseAddress);
            std::uint8_t* begin = region > base ? region : base;
            std::uint8_t* stop = region + regionSize < end ? region + regionSize : end;
            if (mbi.State == MEM_COMMIT && Executable(mbi.Protect) && stop > begin) {
                for (std::uint8_t* p = begin; p + 5 <= stop; ++p) {
                    if (*p != 0xE8 && *p != 0xE9)
                        continue;
                    std::int32_t rel{};
                    std::memcpy(&rel, p + 1, sizeof rel);
                    const auto target = reinterpret_cast<uintptr_t>(p + 5)
                        + static_cast<std::int64_t>(rel);
                    if (target == reinterpret_cast<uintptr_t>(fn))
                        sites.push_back(p);
                }
            }
            addr = reinterpret_cast<uintptr_t>(region + regionSize);
        }

        std::sort(sites.begin(), sites.end());
        sites.erase(std::unique(sites.begin(), sites.end()), sites.end());
        return sites;
    }

    std::uintptr_t Rel32Target(std::uintptr_t at, std::size_t rel32Offset) noexcept
    {
        if (!at) return 0;
        std::int32_t rel = 0;
        if (!engine::ptr::Readable(at + rel32Offset, sizeof rel)) return 0;
        std::memcpy(&rel, reinterpret_cast<const void*>(at + rel32Offset), sizeof rel);
        return at + rel32Offset + sizeof rel
            + static_cast<std::uintptr_t>(static_cast<std::intptr_t>(rel));
    }

    bool Pinned(const Patterns::Pattern& pat, std::uintptr_t at)
    {
        Utility::memory::Pattern p(pat);
        auto* bytes = reinterpret_cast<std::uint8_t*>(at);
        if (!bytes || !engine::ptr::Readable(bytes, pat.size))
            return false;
        return p.find(bytes, pat.size) == bytes;
    }

    std::uint8_t* Unique(const Patterns::Pattern& pat)
    {
        std::uint8_t* const base = engine::exe::Bytes();
        if (!base)
            return nullptr;
        const auto size = Utility::memory::get_module_size(
            reinterpret_cast<HMODULE>(base)).value_or(0);
        if (size < pat.size)
            return nullptr;
        Utility::memory::Pattern p(pat);
        std::uint8_t* hit = p.find(base, size);
        if (!hit)
            return nullptr;
        std::uint8_t* const rest = hit + 1;
        return p.find(rest, size - static_cast<std::size_t>(rest - base)) ? nullptr : hit;
    }

    bool Rel32Targets(std::uintptr_t at, std::size_t rel32Offset, std::uintptr_t target)
    {
        const std::uintptr_t operand = at + rel32Offset;
        if (!engine::ptr::Readable(operand, sizeof(std::int32_t)))
            return false;
        const auto rel = engine::ptr::Load<std::int32_t>(reinterpret_cast<const void*>(operand));
        return operand + sizeof(std::int32_t) + static_cast<std::int64_t>(rel) == target;
    }

} // namespace engine::scan
