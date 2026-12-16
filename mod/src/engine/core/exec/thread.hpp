#pragma once

// The thread seam: identity, events and thread start / wait. The WinAPI is the
// only implementation; features ask here instead of calling it themselves.
namespace engine::thread {

    using Handle = void*;

    unsigned long CurrentId() noexcept;

    // An auto-reset event (CreateEvent(false, false)).
    Handle Event() noexcept;
    // SetEvent.
    void   Signal(Handle h) noexcept;
    // WaitForSingleObject up to `ms` (true = signalled).
    bool   Wait(Handle h, unsigned long ms) noexcept;

    // Start a thread running fn(arg) (CreateThread); nullptr on failure.
    Handle Start(unsigned long(__stdcall* fn)(void*), void* arg = nullptr) noexcept;
    // The one priority the mod raises to (THREAD_PRIORITY_ABOVE_NORMAL).
    void   PriorityAboveNormal(Handle h) noexcept;
    // CloseHandle.
    void   Close(Handle h) noexcept;

} // namespace engine::thread
