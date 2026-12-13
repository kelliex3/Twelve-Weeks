#include "engine/core/exec/module.hpp"

#include "engine/core/exec/exe.hpp"

#include <windows.h>

#include <cstdio>

namespace engine::module {

    std::uintptr_t Of(std::uintptr_t address) noexcept
    {
        if (!address)
            return 0;
        HMODULE m = nullptr;
        if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
                | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCSTR>(address), &m) || !m)
            return 0;
        return reinterpret_cast<std::uintptr_t>(m);
    }

    Owner Which(std::uintptr_t address) noexcept
    {
        const std::uintptr_t m = Of(address);
        if (!m)
            return Owner::kNone;
        if (m == engine::exe::GameModule())
            return Owner::kGame;
        if (m == engine::exe::OwnModule())
            return Owner::kOwn;
        return Owner::kOther;
    }

    bool Name(std::uintptr_t module, char* out, std::size_t cap) noexcept
    {
        if (!out || !cap)
            return false;
        out[0] = 0;
        if (!module)
            return false;
        char path[MAX_PATH];
        const DWORD n = GetModuleFileNameA(reinterpret_cast<HMODULE>(module), path, sizeof path);
        const char* base = path;
        for (DWORD i = 0; i < n; ++i)
            if (path[i] == '\\' || path[i] == '/')
                base = path + i + 1;
        std::snprintf(out, cap, "%s", base);
        return true;
    }

    int Describe(std::uintptr_t address, char* out, std::size_t cap) noexcept
    {
        const std::uintptr_t m = Of(address);
        if (!m)
            return std::snprintf(out, cap, "%llx", static_cast<unsigned long long>(address));
        char name[MAX_PATH];
        if (!Name(m, name, sizeof name) || !name[0])
            return std::snprintf(out, cap, "%llx", static_cast<unsigned long long>(address));
        return std::snprintf(out, cap, "%s+%llx", name,
            static_cast<unsigned long long>(address - m));
    }

} // namespace engine::module
