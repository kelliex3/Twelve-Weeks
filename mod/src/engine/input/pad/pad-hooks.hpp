#pragma once

#include <cstdint>

#include <safetyhook.hpp>

// The engine Pad hooks that feed the virtual pad:
//   UpdateCall     every Joypad::Update call: real-input tracking, raw
//                  readers, then injection for the learned joypad;
//   ReaderCall     the command reader: learns a command's input bit;
//   ReaderReturn   the reader's return value (diagnostic readsTrue);
//   SteamCommand   the Steam Input command path (answer flips).
// Installed by pad.cpp's Install(); bodies live in pad-hooks.cpp.
namespace engine::pad::hooks {

    void UpdateCall(SafetyHookContext& ctx);
    void ReaderCall(SafetyHookContext& ctx);
    void ReaderReturn(SafetyHookContext& ctx);
    std::uint8_t __fastcall SteamCommand(void* joypad, void* cmd, std::uint64_t sid, std::uint64_t r9);

} // namespace engine::pad::hooks
