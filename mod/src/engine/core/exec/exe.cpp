#include "engine/core/exec/exe.hpp"

#include <windows.h>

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

} // namespace engine::exe
