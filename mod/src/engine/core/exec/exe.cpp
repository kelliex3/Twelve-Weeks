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

    std::uint8_t* Bytes() noexcept
    {
        return reinterpret_cast<std::uint8_t*>(GameModule());
    }

} // namespace engine::exe
