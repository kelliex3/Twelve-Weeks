#include "engine/core/exec/thread.hpp"

#include <windows.h>

namespace engine::thread {

    unsigned long CurrentId() noexcept
    {
        return ::GetCurrentThreadId();
    }

    Handle Event() noexcept
    {
        return ::CreateEventA(nullptr, FALSE, FALSE, nullptr);
    }

    void Signal(Handle h) noexcept
    {
        if (h)
            ::SetEvent(h);
    }

    bool Wait(Handle h, unsigned long ms) noexcept
    {
        return h && ::WaitForSingleObject(h, ms) == WAIT_OBJECT_0;
    }

    Handle Start(unsigned long(__stdcall* fn)(void*), void* arg) noexcept
    {
        return fn ? ::CreateThread(nullptr, 0, fn, arg, 0, nullptr) : nullptr;
    }

    void PriorityAboveNormal(Handle h) noexcept
    {
        if (h)
            ::SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL);
    }

    void PriorityBelowNormal(Handle h) noexcept
    {
        ::SetThreadPriority(h ? h : ::GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    }

    void YieldCpu() noexcept
    {
        ::Sleep(0);
    }

    void Close(Handle h) noexcept
    {
        if (h)
            ::CloseHandle(h);
    }

} // namespace engine::thread
