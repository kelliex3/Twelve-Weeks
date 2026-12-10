// ported from tools/ext/t2r-ext.c (AnimateFrom / AnimateAt / AnimLen / AllocEntryBad)

#include "engine/script/anim-prims.hpp"

#include "log.hpp"             // TO1_LOG must precede engine/script.hpp
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace engine::anim {

    namespace {

        // tools/ext/paired.h: the engine rejects an animate_ ap-reference whose first
        // two dwords are not this magic. The frame is unbound (world space); the
        // parent locator stays identity and the local locator is the apReference.
        struct alignas(16) BoundFrame {
            uint32_t magic[2];
            uint64_t binding;
            float    parent[8];
            float    local[8];
        };

        static_assert(sizeof(BoundFrame) == 0x50);

        void FillFrame(BoundFrame& bf, const float ap7[7])
        {
            bf.magic[0] = bf.magic[1] = 0x7fccccccu;
            bf.binding = 0;
            std::memset(bf.parent, 0, sizeof bf.parent);
            bf.parent[7] = 1.0f;
            std::memset(bf.local, 0, sizeof bf.local);
            bf.local[0] = ap7[0];
            bf.local[1] = ap7[1];
            bf.local[2] = ap7[2];
            bf.local[3] = 1.0f;
            for (int k = 0; k < 4; ++k) bf.local[4 + k] = ap7[3 + k];
        }

    } // namespace

    bool AllocEntryBad(const void* hdr, const void* entry, size_t n)
    {
        if (!entry)
            return true;
        // The entries of an array the engine's script allocator just handed us live in the
        // same arena as the array header; a fresh page was a cold bad-write probe the ext
        // measured stalling frames. Anything within 1 MB of the header is trusted.
        const intptr_t d = reinterpret_cast<intptr_t>(entry) - reinterpret_cast<intptr_t>(hdr);
        if (d > -(1 << 20) && d < (1 << 20))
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
        // #%alloc-array(single-frame, 16, 2, 1): two 16-byte entries.
        const uint64_t arr = MEMORY::ALLOC_ARRAY(16, 2, 1);
        if (!arr || arr == ~0ULL || !engine::ptr::Readable(static_cast<uintptr_t>(arr), 8))
            return ~0ULL;
        uint64_t* tab = *reinterpret_cast<uint64_t**>(static_cast<uintptr_t>(arr));
        if (!tab || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(tab), 16))
            return ~0ULL;
        uint8_t* e0 = reinterpret_cast<uint8_t*>(tab[0]);
        uint8_t* e1 = reinterpret_cast<uint8_t*>(tab[1]);
        if (!e0 || !e1 || AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), e0, 16) ||
            AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), e1, 16))
            return ~0ULL;
        const int32_t k0 = 28;      // blend-in seconds
        std::memcpy(e0, &k0, 4);
        std::memcpy(e0 + 8, &blend, 4);
        const int32_t k1 = 58;      // start phase 0..1
        std::memcpy(e1, &k1, 4);
        std::memcpy(e1 + 8, &phase, 4);
        return DC::Call<"animate_">(entity, animSid, arr);
    }

    uint64_t AnimateAt(StringId64 entity, const char* anim, float blend, const float ap7[7])
    {
        if (!anim || !ap7)
            return ~0ULL;
        const uint64_t arr = MEMORY::ALLOC_ARRAY(16, 3, 1);
        if (!arr || arr == ~0ULL || !engine::ptr::Readable(static_cast<uintptr_t>(arr), 8))
            return ~0ULL;
        uint64_t* tab = *reinterpret_cast<uint64_t**>(static_cast<uintptr_t>(arr));
        if (!tab || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(tab), 24))
            return ~0ULL;
        uint8_t* e[3] = {
            reinterpret_cast<uint8_t*>(tab[0]),
            reinterpret_cast<uint8_t*>(tab[1]),
            reinterpret_cast<uint8_t*>(tab[2]),
        };
        for (uint8_t* p : e)
            if (!p || AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), p, 16))
                return ~0ULL;

        static std::atomic<uint32_t> s_frame{ 0 };
        alignas(16) static BoundFrame s_frames[4];
        BoundFrame& frame = s_frames[s_frame.fetch_add(1, std::memory_order_relaxed) & 3];
        FillFrame(frame, ap7);

        const int32_t k0 = 28;      // blend-in seconds
        std::memcpy(e[0], &k0, 4);
        std::memcpy(e[0] + 8, &blend, 4);
        const int32_t k1 = 10;      // ap-reference (BoundFrame)
        std::memcpy(e[1], &k1, 4);
        const uint64_t framePtr = reinterpret_cast<uintptr_t>(&frame);
        std::memcpy(e[1] + 8, &framePtr, 8);
        const int32_t k2 = 32;      // hold the final pose
        std::memcpy(e[2], &k2, 4);
        std::memset(e[2] + 8, 1, 1);

        return DC::Call<"animate_">(entity, SID(anim), arr);
    }

    float Duration(StringId64 entity, const char* clip)
    {
        if (!clip) return 0.0f;
        const uint64_t rd = DC::Call<"get-animation-duration">(entity, SID(clip));
        float dur = 0.0f;
        const uint32_t dl = static_cast<uint32_t>(rd);
        std::memcpy(&dur, &dl, 4);
        return rd != ~0ULL && dur > 0.0f ? dur : 0.0f;
    }

    // ---- faithful port of tools/ext/paired.c `psync_pair_end` (+ locator math) --------
    namespace {
        const uint64_t kSidPlayer = SID("player");            // ext SID_PLAYER
        constexpr uint64_t kAlign = 0x509903bb65ac341eULL;     // ext 'align'
        constexpr uint64_t kApRef = 0x05fed8d7a1d8cf89ULL;     // ext 'apReference'

        inline bool LocOk(const float* l) noexcept            // ps_loc_ok
        {
            for (int i = 0; i < 8; ++i) if (i != 3 && !std::isfinite(l[i])) return false;
            const float n = l[4]*l[4] + l[5]*l[5] + l[6]*l[6] + l[7]*l[7];
            return n > 0.25f && n < 4.0f && std::fabs(l[0]) < 1e5f &&
                   std::fabs(l[1]) < 1e5f && std::fabs(l[2]) < 1e5f;
        }
        inline void QMul(const float* a, const float* b, float* o) noexcept   // ps_qmul
        {
            const float x = a[3]*b[0] + a[0]*b[3] + a[1]*b[2] - a[2]*b[1];
            const float y = a[3]*b[1] - a[0]*b[2] + a[1]*b[3] + a[2]*b[0];
            const float z = a[3]*b[2] + a[0]*b[1] - a[1]*b[0] + a[2]*b[3];
            const float w = a[3]*b[3] - a[0]*b[0] - a[1]*b[1] - a[2]*b[2];
            o[0]=x; o[1]=y; o[2]=z; o[3]=w;
        }
        inline void QRot(const float* q, const float* v, float* o) noexcept   // ps_qrot: o = q v q*
        {
            const float t[3] = { 2.0f*(q[1]*v[2]-q[2]*v[1]), 2.0f*(q[2]*v[0]-q[0]*v[2]), 2.0f*(q[0]*v[1]-q[1]*v[0]) };
            o[0] = v[0] + q[3]*t[0] + (q[1]*t[2] - q[2]*t[1]);
            o[1] = v[1] + q[3]*t[1] + (q[2]*t[0] - q[0]*t[2]);
            o[2] = v[2] + q[3]*t[2] + (q[0]*t[1] - q[1]*t[0]);
        }
        inline void Compose(const float* a, const float* b, float* o) noexcept // ps_compose: o = a o b
        {
            float p[3], q[4];
            QRot(a + 4, b, p);
            QMul(a + 4, b + 4, q);
            o[0]=a[0]+p[0]; o[1]=a[1]+p[1]; o[2]=a[2]+p[2]; o[3]=1.0f;
            std::memcpy(o + 4, q, 16);
        }
        inline void Inverse(const float* a, float* o) noexcept                 // ps_inverse
        {
            const float qi[4] = { -a[4], -a[5], -a[6], a[7] };
            const float p[3] = { -a[0], -a[1], -a[2] };
            float r[3];
            QRot(qi, p, r);
            o[0]=r[0]; o[1]=r[1]; o[2]=r[2]; o[3]=1.0f;
            std::memcpy(o + 4, qi, 16);
        }
        inline void Ap8(const float ap7[7], float* o) noexcept                 // ps_ap8
        {
            o[0]=ap7[0]; o[1]=ap7[1]; o[2]=ap7[2]; o[3]=1.0f;
            std::memcpy(o + 4, ap7 + 3, 16);
        }
        inline float Wrap(float a) noexcept                                   // uc4_wrap
        {
            if (!(a==a) || a > 1e6f || a < -1e6f) return 0.0f;
            if (a > 180.0f || a < -180.0f) { a = std::fmod(a, 360.0f); if (a>180.0f) a-=360.0f; else if (a<-180.0f) a+=360.0f; }
            return a;
        }
        inline float Yaw(const float* loc) noexcept                            // uc4_yaw
        {
            const float fx = 2.0f*(loc[4]*loc[6] + loc[7]*loc[5]);
            const float fz = 1.0f - 2.0f*(loc[4]*loc[4] + loc[5]*loc[5]);
            return std::atan2(fx, fz) * 57.29578f;
        }

        // `psync_bf_make` into `id7`. `BfMakeLocal` builds a world BoundFrame.
        struct Bf { uint32_t magic[2]; uint64_t binding; float parent[8]; float local[8]; };

        // `psync_expected`: engine `get-channel-locator-from-ap-ref`. `align` + `apReference`.
        bool Expected(uint64_t ent, uint64_t sid, const Bf& bf, float phase, float out[8]) noexcept
        {
            uint64_t a[6] = { ent, sid, reinterpret_cast<uintptr_t>(&bf), 0, kAlign, kApRef };
            const uint32_t ph = std::bit_cast<uint32_t>(phase);
            std::memcpy(&a[3], &ph, 4);
            const uint64_t r = DC::Call<"get-channel-locator-from-ap-ref">(
                ent, sid, reinterpret_cast<uintptr_t>(&bf), phase, kAlign, kApRef);
            (void)a;
            if (!r || r == ~0ULL || !engine::ptr::Readable(static_cast<uintptr_t>(r), 0x50)) return false;
            const Bf* res = reinterpret_cast<const Bf*>(static_cast<uintptr_t>(r));
            // world locator; `ps_loc_ok`. (engine fn-loc composes parent; unbound pairs
            // have identity parent). read `local` (+ `parent` when bound).
            float loc[8];
            if (res->binding == 0) { std::memcpy(loc, res->local, 32); }
            else { Compose(res->parent, res->local, loc); }
            if (!LocOk(loc)) return false;
            std::memcpy(out, loc, 32);
            return true;
        }

        bool PsyncOffsetInner(uint64_t ent, uint64_t sid, float c[8]) noexcept // psync_offset
        {
            const float id7[7] = { 0,0,0, 0,0,0,1 };
            Bf bf{};
            bf.magic[0]=bf.magic[1]=0x7fccccccu; bf.binding=0;
            for (int i=0;i<8;i++) bf.parent[i]=0.0f; bf.parent[7]=1.0f;
            bf.local[0]=id7[0]; bf.local[1]=id7[1]; bf.local[2]=id7[2]; bf.local[3]=1.0f;
            bf.local[4]=id7[3]; bf.local[5]=id7[4]; bf.local[6]=id7[5]; bf.local[7]=id7[6];
            return Expected(ent, sid, bf, 0.0f, c);
        }
    }

    bool PsLocOk(const float l[8]) noexcept { return LocOk(l); }
    void PsCompose(const float a[8], const float b[8], float out[8]) noexcept { Compose(a, b, out); }
    void PsInverse(const float a[8], float out[8]) noexcept { Inverse(a, out); }
    void PsAp8(const float ap7[7], float out[8]) noexcept { Ap8(ap7, out); }
    float Uc4Yaw(const float loc8[8]) noexcept { return Yaw(loc8); }
    float Uc4Wrap(float deg) noexcept { return Wrap(deg); }

    bool PsyncExpected(uint64_t ent, uint64_t sid, float phase, float out[8]) noexcept
    {
        Bf id{}; id.magic[0]=id.magic[1]=0x7fccccccu; id.binding=0;
        for (int i=0;i<8;i++) id.parent[i]=0.0f; id.parent[7]=1.0f;
        id.local[3]=1.0f; id.local[7]=1.0f;
        return Expected(ent, sid, id, phase, out);
    }
    bool PsyncOffset(uint64_t ent, uint64_t sid, float out[8]) noexcept
    {
        return PsyncOffsetInner(ent, sid, out);
    }

    // `psync_pair_end`: where a pair's two halves END at phase `ph` for `ap7`, read
    // through `SID_PLAYER`. `att_sid`/`vic_sid`; `gun` uses gun-execution tracks.
    // bit k = half k readable; 0 on failure. `out[k][8]`. No fabricated endpoint.
    int PairEnd(const float ap7[7], StringId64 att, StringId64 vic, float ph,
                int, float out[2][8])
    {
        if (!ap7) return 0;
        float a8[8]; Ap8(ap7, a8);
        Bf id{};
        id.magic[0]=id.magic[1]=0x7fccccccu; id.binding=0;
        for (int i=0;i<8;i++) id.parent[i]=0.0f; id.parent[7]=1.0f;
        id.local[0]=id.local[1]=id.local[2]=0.0f; id.local[3]=1.0f;
        id.local[4]=id.local[5]=id.local[6]=0.0f; id.local[7]=1.0f;
        const float phase = ph < 0.0f ? 0.0f : ph > 1.0f ? 1.0f : ph;
        int got = 0;
        for (int k = 0; k < 2; ++k) {
            const uint64_t sid = k ? vic : att;
            float c0[8], ic0[8];
            if (!PsyncOffsetInner(kSidPlayer, sid, c0)) continue;
            Inverse(c0, ic0);
            float hy = 0.0f, s8[8] = {0};
            int steps = 1 + static_cast<int>(phase / 0.02f), ok = 1;
            for (int i = 1; i <= steps && ok; ++i) {
                const float p = phase * static_cast<float>(i) / static_cast<float>(steps);
                float e[8], m[8];
                if (!Expected(kSidPlayer, sid, id, p, e)) { ok = 0; break; }
                Compose(ic0, e, m);
                const float th = Yaw(m);
                const float a = Wrap(th * 0.5f), b = Wrap(th * 0.5f + 180.0f);
                const float y = std::fabs(Wrap(a - hy)) <= std::fabs(Wrap(b - hy)) ? a : b;
                hy = y;
                const float r = y * 0.0174533f, cs = std::cos(r), sn = std::sin(r);
                const float a11 = 1.0f + cs, a12 = sn, a21 = -sn, a22 = 1.0f + cs, det = a11*a22 - a12*a21;
                if (std::fabs(det) < 1e-4f) { ok = 0; break; }
                s8[0] = (m[0]*a22 - a12*m[2]) / det;
                s8[2] = (a11*m[2] - a21*m[0]) / det;
                s8[1] = m[1] * 0.5f; s8[3] = 1.0f;
                s8[4]=0.0f; s8[5]=std::sin(r*0.5f); s8[6]=0.0f; s8[7]=std::cos(r*0.5f);
            }
            if (!ok) continue;
            float pid[8];
            Compose(c0, s8, pid);
            Compose(a8, pid, out[k]);
            if (LocOk(out[k])) got |= (1 << k);
        }
        return got;
    }

    float Len(StringId64 entity, const char* clip)
    {
        if (!clip)
            return 0.0f;
        const uint64_t rd = DC::Call<"get-animation-duration">(entity, SID(clip));
        float dur = 0.0f;
        const uint32_t dl = static_cast<uint32_t>(rd);
        std::memcpy(&dur, &dl, 4);
        return rd != ~0ULL && dur > 0.2f && dur < 30.0f ? dur : 0.0f;
    }

}
