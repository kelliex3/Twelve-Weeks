#include "engine/core/exec/exe.hpp"

#include <windows.h>

#include <cstring>

namespace engine::exe {

    std::uintptr_t GameModule() noexcept
    {
        static const std::uintptr_t base =
            reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        return base;
    }

    std::uintptr_t OwnModule() noexcept
    {
        static const std::uintptr_t self = [] {
            HMODULE m = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
                    | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&OwnModule), &m);
            return reinterpret_cast<std::uintptr_t>(m);
        }();
        return self;
    }

    bool InImage(std::uintptr_t p) noexcept
    {
        const std::uintptr_t base = GameModule();
        if (!base || p < base)
            return false;
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE)
            return false;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
        return p < base + nt->OptionalHeader.SizeOfImage;
    }

    std::uint8_t* Bytes() noexcept
    {
        return reinterpret_cast<std::uint8_t*>(GameModule());
    }

    Section FindSection(const char* name) noexcept
    {
        return FindSection(name, GameModule());
    }

    Section FindSection(const char* name, std::uintptr_t base) noexcept
    {
        Section out;
        if (!base || !name)
            return out;
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE)
            return out;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE)
            return out;
        const auto* sec = IMAGE_FIRST_SECTION(nt);
        for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            char secName[IMAGE_SIZEOF_SHORT_NAME + 1] = {};
            std::memcpy(secName, sec[i].Name, IMAGE_SIZEOF_SHORT_NAME);
            if (std::strcmp(secName, name) != 0)
                continue;
            out.base = reinterpret_cast<std::uint8_t*>(base + sec[i].VirtualAddress);
            out.size = sec[i].Misc.VirtualSize;
            return out;
        }
        return out;
    }

} // namespace engine::exe
