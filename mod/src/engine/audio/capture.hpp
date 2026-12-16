#pragma once

#include <cstdint>

// The microphone capture seam (waveIn). engine::pcm owns playback; this owns
// recording. The WinAPI is the only implementation; features ask here.
namespace engine::audio::capture {

    using Handle = void*;
    inline constexpr Handle kNone = nullptr;

    // The capture format.
    struct Format {
        std::uint32_t rate = 0;
        std::uint16_t channels = 0;
        std::uint16_t bits = 0;
    };

    // One capture buffer: the caller's sample memory plus the seam's own header
    // storage (opaque to the caller).
    struct Buffer {
        void*         data = nullptr;
        std::uint32_t bytes = 0;
        std::uint32_t recorded = 0;
        alignas(16) std::uint8_t header[64] = {};
    };

    // Open a capture device (device < 0 = the mapper) whose buffers signal
    // `event`. kNone when no device could be opened.
    Handle Open(const Format& f, void* event, int device = -1);
    void   Close(Handle h);

    bool   Prepare(Handle h, Buffer& b);
    bool   Unprepare(Handle h, Buffer& b);
    bool   Queue(Handle h, Buffer& b);
    bool   Start(Handle h);
    void   Stop(Handle h);              // waveInReset
    bool   Done(Buffer& b);             // the device filled it (b.recorded is refreshed)
    void   Requeue(Handle h, Buffer& b);  // clear done + queue again

} // namespace engine::audio::capture
