// The game's options volume as our mixer gain (ext SfxUserVolume /
// ExmusUserVolume). One 2 s snapshot is shared by every caller.

#include "engine/audio/pcm.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"

#include <cstdint>

namespace engine::pcm {

    namespace {

        // The three option floats: 0 sfx, 1 music, 2 dialogue.
        bool ReadOptions(float* sfx, float* music, float* dialogue)
        {
            using FnTable = uint8_t* (*)(unsigned, unsigned);
            using FnOption = float (*)(uint8_t*, int);
            uint8_t* options = engine::exe::Function<FnTable>(addresses::kPcmOptionsTable)(0xb, 0);
            if (!options || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(options), 0x1d900))
                return false;
            const FnOption get = engine::exe::Function<FnOption>(addresses::kPcmOptionGetter);
            *sfx = get(options, 0);
            *music = get(options, 1);
            *dialogue = get(options, 2);
            return *sfx == *sfx && *sfx >= 0.0f && *sfx <= 1000.0f;
        }

        // Mixer group 64 = the game's GENERAL volume (measured 0.92 at 100 %, 0.09 at 10 %).
        // Our mixer is outside the master bus, so each path multiplies it in.
        float GeneralVolume()
        {
            using FnVolume = float (*)(int);
            const float v = engine::exe::Function<FnVolume>(addresses::kPcmMixerGroupVolume)(64);
            return v == v && v >= 0.0f ? (v > 1.0f ? 1.0f : v) : 1.0f;
        }

        struct Snapshot {
            float sfx = 1.0f, music = 1.0f, dialogue = 0.0f, general = 1.0f;
            bool valid = false;
        };

        const Snapshot& Current()
        {
            static Snapshot cached;
            static uint64_t at = 0;
            const uint64_t now = ::engine::frame::Ms();
            if (at && now - at < 2000)
                return cached;
            at = now;
            cached = Snapshot{};
            cached.valid = ReadOptions(&cached.sfx, &cached.music, &cached.dialogue);
            if (cached.valid)
                cached.general = GeneralVolume();
            return cached;
        }

        // A 0..1 slider gain: values above 1.5 are a 0..100 position, else a 0..1
        // gain. Squared: the slider is a perceptual taper, the mixer takes a
        // linear amplitude (30 % on the slider was ~-10 dB for us).
        float SliderToGain(float raw)
        {
            float v = raw > 1.5f ? raw / 100.0f : raw;
            if (!(v > 0.0f)) v = 0.0f;
            if (v > 1.0f) v = 1.0f;
            return v * v;
        }

    } // namespace

    float SfxUserVolume()
    {
        const Snapshot& o = Current();
        return o.valid ? SliderToGain(o.sfx) * o.general : 1.0f;
    }

    float MusicUserVolume()
    {
        const Snapshot& o = Current();
        return o.valid ? SliderToGain(o.music) * o.general : 1.0f;
    }

} // namespace engine::pcm
