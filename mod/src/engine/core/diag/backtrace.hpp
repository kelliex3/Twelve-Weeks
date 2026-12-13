#pragma once

// The one place the mod walks the native call stack. RtlCaptureStackBackTrace
// stays in the .cpp; callers get a plain frame array and never see the Win32
// types.
namespace engine::diag {

    // Capture up to `max` return addresses into `frames`, skipping `skip`
    // frames (1 = the caller of CaptureStack). Returns the number written.
    int CaptureStack(void** frames, int max, int skip = 1) noexcept;

} // namespace engine::diag
