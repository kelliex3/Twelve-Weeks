#include "engine/core/diag/backtrace.hpp"

#include <windows.h>

namespace engine::diag {

    int CaptureStack(void** frames, int max, int skip) noexcept
    {
        if (!frames || max <= 0)
            return 0;
        return static_cast<int>(RtlCaptureStackBackTrace(
            static_cast<DWORD>(skip < 0 ? 0 : skip), static_cast<DWORD>(max), frames, nullptr));
    }

} // namespace engine::diag
