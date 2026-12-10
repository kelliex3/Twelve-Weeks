#pragma once

// The engine's "Enable Joypad w/o Focus" debug byte: the one pinned data
// address of the virtual pad, guarded by the exe version. Split from pad.cpp.
namespace engine::pad::nofocus {

    bool On();
    void Set(bool on);

} // namespace engine::pad::nofocus
