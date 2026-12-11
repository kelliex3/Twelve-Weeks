// ported from tools/ext/t2r-ext.c (AnimateFrom / AnimateAt / AnimLen / AllocEntryBad)

#include "engine/script/anim/anim-prims.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/bound-frame.hpp"

#include <windows.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace engine::anim {

    namespace {

        using engine::types::BoundFrame;

        // One animate_ parameter entry: key + value, 16 bytes.
        struct AnimParamEntry {
            uint32_t key;
            uint32_t reserved;
            uint64_t value;
        };
        static_assert(sizeof(AnimParamEntry) == 16);
        static_assert(offsetof(AnimParamEntry, value) == 8);

        // The animate_ parameter keys the recipes below write.
        enum AnimParamKey : uint32_t {
            kParamApRef   = 10,   // ap-reference (BoundFrame)
            kParamBlendIn = 28,   // blend-in seconds
            kParamHold    = 32,   // hold the final pose
            kParamPhase   = 58,   // start phase 0..1
        };

        // The value slot's byte offset inside one entry.
        constexpr std::size_t kValueOffset = offsetof(AnimParamEntry, value);

        template <typename T>
        void WriteValue(uint8_t* e, T v)
        {
            engine::ptr::Store(e + kValueOffset, v);
        }

        // The script array MEMORY::ALLOC_ARRAY hands back: an array header whose
        // first qword is a table of `count` entry pointers.
        uint8_t** AllocEntries(uint64_t& arr, uint32_t count)
        {
            arr = MEMORY::ALLOC_ARRAY(sizeof(AnimParamEntry), count, 1);
            if (!arr || arr == ~0ULL
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(arr), 8))
                return nullptr;
            auto* tab = *reinterpret_cast<uint64_t**>(static_cast<uintptr_t>(arr));
            if (!tab || !engine::ptr::Readable(tab, count * sizeof *tab))
                return nullptr;
            return reinterpret_cast<uint8_t**>(tab);
        }

        // Every entry pointer must be usable before anything is written.
        bool EntriesOk(uint64_t arr, uint8_t* const* tab, uint32_t count)
        {
            for (uint32_t i = 0; i < count; ++i)
                if (!tab[i]
                    || AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)),
                           tab[i], sizeof(AnimParamEntry)))
                    return false;
            return true;
        }

        // An unbound world frame at the ap reference.
        void FillFrame(BoundFrame& bf, const float ap7[7])
        {
            const float local[8] = { ap7[0], ap7[1], ap7[2], 1.0f,
                                     ap7[3], ap7[4], ap7[5], ap7[6] };
            engine::types::BfMakeUnbound(bf, local);
        }

        // The engine's duration answer decoded to seconds; 0 when refused.
        float DurationRaw(StringId64 entity, StringId64 clipSid)
        {
            const uint64_t rd = ANIMATION::GET_DURATION(entity, clipSid);
            if (rd == ~0ULL)
                return 0.0f;
            float dur = 0.0f;
            const uint32_t lo = static_cast<uint32_t>(rd);
            std::memcpy(&dur, &lo, sizeof dur);
            return dur;
        }

    } // namespace

    bool AllocEntryBad(const void* hdr, const void* entry, size_t n)
    {
        if (!entry)
            return true;
        // The entries of an array the engine's script allocator just handed us live in the
        // same arena as the array header; a fresh page was a cold bad-write probe the ext
        // measured stalling frames. Anything within 1 MB of the header is trusted.
        constexpr intptr_t kTrustArenaBytes = 1 << 20;
        const intptr_t d = reinterpret_cast<intptr_t>(entry) - reinterpret_cast<intptr_t>(hdr);
        if (d > -kTrustArenaBytes && d < kTrustArenaBytes)
            return false;
        return !engine::ptr::Writable(reinterpret_cast<uintptr_t>(entry), n);
    }

    uint64_t AnimateFrom(StringId64 entity, const char* anim, float blend, float phase)
    {
        if (!anim)
            return ~0ULL;
        return AnimateFromSid(entity, SID(anim), blend, phase);
    }

    uint64_t AnimateFromSid(StringId64 entity, StringId64 animSid, float blend, float phase)
    {
        if (!animSid)
            return ~0ULL;
        uint64_t arr = 0;
        uint8_t** tab = AllocEntries(arr, 2);
        if (!tab || !EntriesOk(arr, tab, 2))
            return ~0ULL;
        engine::ptr::Store(tab[0], static_cast<uint32_t>(kParamBlendIn));
        WriteValue(tab[0], blend);
        engine::ptr::Store(tab[1], static_cast<uint32_t>(kParamPhase));
        WriteValue(tab[1], phase);
        return DC::Call<"animate_">(entity, animSid, arr);
    }

    uint64_t AnimateAt(StringId64 entity, const char* anim, float blend, const float ap7[7])
    {
        if (!anim || !ap7)
            return ~0ULL;
        uint64_t arr = 0;
        uint8_t** tab = AllocEntries(arr, 3);
        if (!tab || !EntriesOk(arr, tab, 3))
            return ~0ULL;

        // The engine copies the frame during animate_, so a small rotating set
        // of aligned frames is enough.
        static std::atomic<uint32_t> s_frame{ 0 };
        alignas(16) static BoundFrame s_frames[4];
        BoundFrame& frame = s_frames[s_frame.fetch_add(1, std::memory_order_relaxed) & 3];
        FillFrame(frame, ap7);

        engine::ptr::Store(tab[0], static_cast<uint32_t>(kParamBlendIn));
        WriteValue(tab[0], blend);
        engine::ptr::Store(tab[1], static_cast<uint32_t>(kParamApRef));
        WriteValue(tab[1], reinterpret_cast<uintptr_t>(&frame));
        engine::ptr::Store(tab[2], static_cast<uint32_t>(kParamHold));
        WriteValue(tab[2], static_cast<uint8_t>(1));
        return DC::Call<"animate_">(entity, SID(anim), arr);
    }

    float Duration(StringId64 entity, const char* clip)
    {
        if (!clip)
            return 0.0f;
        const float d = DurationRaw(entity, SID(clip));
        return d > 0.0f ? d : 0.0f;
    }

    float Len(StringId64 entity, const char* clip)
    {
        if (!clip)
            return 0.0f;
        const float d = DurationRaw(entity, SID(clip));
        return d > 0.2f && d < 30.0f ? d : 0.0f;   // the ext's plausible band
    }

} // namespace engine::anim
