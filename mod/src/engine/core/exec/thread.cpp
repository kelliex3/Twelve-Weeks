#include "engine/core/exec/thread.hpp"

#include <windows.h>

namespace engine::thread {

    unsigned long CurrentId() noexcept
    {
        return ::GetCurrentThreadId();
    }

} // namespace engine::thread
