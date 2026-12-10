#include "exe.hpp"

#include <windows.h>

namespace engine::exe {

    std::uintptr_t Base() noexcept
    {
        static const std::uintptr_t base =
            reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        return base;
    }

    std::uint8_t* Bytes() noexcept
    {
        return reinterpret_cast<std::uint8_t*>(Base());
    }

} // namespace engine::exe
