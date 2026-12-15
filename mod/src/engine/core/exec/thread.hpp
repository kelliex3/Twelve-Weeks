#pragma once

// The one thread-identity seam: the OS thread id the engine and the mod's
// thread jobs (anim, render) are identified by. Nothing else in the tree wraps
// it, so features ask here instead of calling the WinAPI themselves.
namespace engine::thread {

    unsigned long CurrentId() noexcept;

} // namespace engine::thread
