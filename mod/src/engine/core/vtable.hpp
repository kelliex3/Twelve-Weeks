#pragma once

#include "engine/core/memory/ptr.hpp"

#include <cstddef>
#include <cstdint>

// Typed vtable access. The engine names slots by byte offset (the ext does the
// same), so that is the one place pointer arithmetic happens; callers get a
// validated, typed entry instead of re-deriving `vt[off / 8]`.
namespace engine::vtable {

    // The vtable pointer of `object`, or nullptr when it is unreadable.
    inline void* const* Of(const void* object) noexcept
    {
        if (!object)
            return nullptr;
        if (!engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(object), sizeof(void*)))
            return nullptr;
        auto* vt = *reinterpret_cast<void* const* const*>(object);
        return engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(vt), sizeof(void*)) ? vt : nullptr;
    }

    // The raw entry at a byte offset, or nullptr when the slot is unreadable.
    inline void* Slot(const void* object, std::size_t byteOffset) noexcept
    {
        void* const* vt = Of(object);
        if (!vt)
            return nullptr;
        if (!engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(vt) + byteOffset, sizeof(void*)))
            return nullptr;
        return vt[byteOffset / sizeof(void*)];
    }

    // The entry at a byte offset as a typed callable; nullptr unless it is
    // executable code. Use this before ever calling through a vtable slot.
    template <typename Fn>
    Fn Function(const void* object, std::size_t byteOffset) noexcept
    {
        void* entry = Slot(object, byteOffset);
        if (!entry || !engine::ptr::Executable(reinterpret_cast<std::uintptr_t>(entry)))
            return nullptr;
        return reinterpret_cast<Fn>(entry);
    }

    // A known vtable (not reached through an object): the entry at a byte offset.
    inline void* Entry(void* const* vt, std::size_t byteOffset) noexcept
    {
        if (!vt || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(vt) + byteOffset,
                                         sizeof(void*)))
            return nullptr;
        return vt[byteOffset / sizeof(void*)];
    }

    // The entry as a typed callable; nullptr unless it is executable code.
    template <typename Fn>
    Fn FunctionOf(void* const* vt, std::size_t byteOffset) noexcept
    {
        void* entry = Entry(vt, byteOffset);
        if (!entry || !engine::ptr::Executable(reinterpret_cast<std::uintptr_t>(entry)))
            return nullptr;
        return reinterpret_cast<Fn>(entry);
    }

} // namespace engine::vtable
