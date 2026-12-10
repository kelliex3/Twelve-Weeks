#pragma once

#include <atomic>
#include <cstdint>
#include <cstring>

#include <safetyhook.hpp>

// The few atoms the split virtual-pad modules share. Not public API (pad.hpp).
namespace engine::pad {

    // The learned joypad (written by commands::NotePrimaryJoypad in pad.cpp,
    // read by every hook).
    extern std::atomic<void*>    g_primaryJoypad;
    extern std::atomic<uint64_t> g_primaryJoypadMs;

    // The optional Steam Input command reader (installed in pad.cpp, called by
    // the hook).
    extern SafetyHookInline      g_steamHook;
    extern std::atomic<bool>     g_steamHooked;

    // Update-hook counter for calls on a joypad that is not the learned one
    // (defined by pad-hooks.cpp, read by the heartbeat).
    extern std::atomic<uint32_t> g_updateOther;

    inline uint64_t LoadU64(const void* p)
    {
        uint64_t v{};
        std::memcpy(&v, p, sizeof v);
        return v;
    }

} // namespace engine::pad
