#pragma once

#include <cstddef>
#include <cstdint>

// The Win32 mechanics behind "write this code / data" and "put a code cave
// within rel32 reach of the image": page-protection changes, the instruction
// cache flush, and the near-image allocation scan.
//
// Feature code expresses the intent (WriteCode, WriteData, RepointRip32,
// AllocNear); VirtualProtect / FlushInstructionCache / VirtualAlloc /
// GetSystemInfo stay here. This is not a portable-memory abstraction -- the
// mod is Windows-only -- it is where the OS detail is allowed to live.
namespace engine::patch {

    // Overwrite `bytes` at `at` as executable code: make it writable, copy,
    // restore the protection, flush the instruction cache. False when the
    // protection change was refused.
    bool WriteCode(void* at, const void* src, std::size_t bytes) noexcept;

    // Overwrite `bytes` at `at` as data (a vtable slot, a constant): make it
    // writable, copy, restore. No instruction-cache flush.
    bool WriteData(void* at, const void* src, std::size_t bytes) noexcept;

    // Write one pointer-sized entry (a vtable slot).
    inline bool WritePointer(void** slot, void* value) noexcept
    {
        return WriteData(slot, &value, sizeof value);
    }

    // Repoint the disp32 of a rip-relative instruction at `instruction`:
    // the operand starts at `instruction + dispOffset` and the next
    // instruction at `instruction + dispOffset + 4`. Fails when `target` is
    // outside the signed 32-bit displacement range. Validating the instruction
    // (and its current target) is the caller's job -- engine::scan has that.
    bool RepointRip32(std::uint8_t* instruction, std::size_t dispOffset, const void* target) noexcept;

    // Reserve `bytes` of committed executable memory within +/-2 GB of `anchor`
    // (the reach of a rip-relative displacement), or nullptr. Scans outward in
    // allocation-granularity-aligned steps.
    // A private read/write page allocation (freed by Free).
    void* Alloc(std::size_t bytes);
    void  Free(void* p) noexcept;

    void* AllocNear(const void* anchor, std::size_t bytes) noexcept;

} // namespace engine::patch
