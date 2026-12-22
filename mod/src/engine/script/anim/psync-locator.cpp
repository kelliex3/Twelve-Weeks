// The faithful psync locator math (tools/ext/paired.c): locator composition,
// yaw, and the native root-channel reads behind psync_pair_end.

#include "engine/script/anim/psync-locator.hpp"

#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/bound-frame.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>

namespace engine::anim {

    namespace {

        using engine::types::BoundFrame;

        constexpr uint64_t kSidPlayer = SID("player");
        constexpr uint64_t kAlign = SID("align");
        constexpr uint64_t kApRef = SID("apReference");

        // ext ps_loc_ok bounds.
        constexpr float kQuatNormMin = 0.25f;
        constexpr float kQuatNormMax = 4.0f;
        constexpr float kMaxCoord = 1e5f;

        bool LocOk(const float l[8]) noexcept   // ps_loc_ok
        {
            for (int i = 0; i < 8; ++i)
                if (i != 3 && !::engine::math::IsFinite(l[i]))
                    return false;
            const float n = l[4] * l[4] + l[5] * l[5] + l[6] * l[6] + l[7] * l[7];
            return n > kQuatNormMin && n < kQuatNormMax
                && ::engine::math::Abs(l[0]) < kMaxCoord
                && ::engine::math::Abs(l[1]) < kMaxCoord
                && ::engine::math::Abs(l[2]) < kMaxCoord;
        }

        void Inverse(const float a[8], float o[8]) noexcept   // ps_inverse
        {
            const float qi[4] = { -a[4], -a[5], -a[6], a[7] };
            const float p[3] = { -a[0], -a[1], -a[2] };
            float r[3];
            engine::math::QRotate(qi, p, r);
            o[0] = r[0]; o[1] = r[1]; o[2] = r[2]; o[3] = 1.0f;
            std::memcpy(o + 4, qi, sizeof qi);
        }

        void Ap8(const float ap7[7], float o[8]) noexcept     // ps_ap8
        {
            o[0] = ap7[0]; o[1] = ap7[1]; o[2] = ap7[2]; o[3] = 1.0f;
            std::memcpy(o + 4, ap7 + 3, 16);
        }

        float Wrap(float a) noexcept                          // uc4_wrap
        {
            if (!(a == a) || a > 1e6f || a < -1e6f)
                return 0.0f;
            return engine::math::WrapDegrees(a);
        }

        float Yaw(const float loc[8]) noexcept                // uc4_yaw (deg)
        {
            const float axis[3] = { 0.0f, 0.0f, 1.0f };
            float f[3];
            engine::math::QRotate(loc + 4, axis, f);
            return engine::math::RadToDeg(std::atan2(f[0], f[2]));
        }

        // `psync_expected`: the engine's get-channel-locator-from-ap-ref. `bf` is
        // the ap reference; align + apReference select the channels.
        bool Expected(uint64_t ent, uint64_t sid, const BoundFrame& bf,
                      float phase, float out[8]) noexcept
        {
            const uint64_t r = DC::Call<"get-channel-locator-from-ap-ref">(
                ent, sid, reinterpret_cast<uintptr_t>(&bf), phase, kAlign, kApRef);
            if (!r || r == ~0ULL || !engine::ptr::Readable(r, sizeof(BoundFrame)))
                return false;
            const auto* res = reinterpret_cast<const BoundFrame*>(r);
            float loc[8];
            if (res->binding == 0)
                std::memcpy(loc, res->local, sizeof loc);
            else
                engine::math::XfMul(res->parent, res->local, loc);
            if (!LocOk(loc))
                return false;
            std::memcpy(out, loc, sizeof loc);
            return true;
        }

        // Yaw-only placement of `m` under a rotation `yawDeg`: solves the 2x2
        // horizontal system and writes the half locator. false = degenerate.
        bool YawSolve(const float m[8], float yawDeg, float s8[8]) noexcept
        {
            const float r = engine::math::DegToRad(yawDeg);
            const float cs = std::cos(r), sn = std::sin(r);
            const float a11 = 1.0f + cs, a12 = sn;
            const float a21 = -sn, a22 = 1.0f + cs;
            const float det = a11 * a22 - a12 * a21;
            if (::engine::math::Abs(det) < 1e-4f)
                return false;
            s8[0] = (m[0] * a22 - a12 * m[2]) / det;
            s8[1] = m[1] * 0.5f;
            s8[2] = (a11 * m[2] - a21 * m[0]) / det;
            s8[3] = 1.0f;
            s8[4] = 0.0f;
            s8[5] = std::sin(r * 0.5f);
            s8[6] = 0.0f;
            s8[7] = std::cos(r * 0.5f);
            return true;
        }

        bool OffsetInner(uint64_t ent, uint64_t sid, float c[8]) noexcept   // psync_offset
        {
            BoundFrame bf{};
            engine::types::BfMakeUnbound(bf, engine::math::kIdentityXf);
            return Expected(ent, sid, bf, 0.0f, c);
        }

    } // namespace

    bool PsLocOk(const float l[8]) noexcept { return LocOk(l); }

    void PsCompose(const float a[8], const float b[8], float out[8]) noexcept
    {
        engine::math::XfMul(a, b, out);
    }

    void PsInverse(const float a[8], float out[8]) noexcept { Inverse(a, out); }

    void ApToLoc8(const float ap7[7], float out[8]) noexcept { Ap8(ap7, out); }

    float YawDeg(const float loc8[8]) noexcept { return Yaw(loc8); }

    float WrapDeg(float deg) noexcept { return Wrap(deg); }

    bool PsyncExpected(uint64_t ent, uint64_t sid, float phase, float out[8]) noexcept
    {
        BoundFrame id{};
        engine::types::BfMakeUnbound(id, engine::math::kIdentityXf);
        return Expected(ent, sid, id, phase, out);
    }

    bool PsyncOffset(uint64_t ent, uint64_t sid, float out[8]) noexcept
    {
        return OffsetInner(ent, sid, out);
    }

    // `psync_pair_end`: where a pair's two halves END at phase `ph` for `ap7`,
    // read through the player. bit k = half k readable; 0 on failure.
    int PairEnd(const float ap7[7], StringId64 att, StringId64 vic, float ph,
                int gun, float out[2][8])
    {
        (void)gun;   // the ext ignores it too (reserved for the gun-execution timeline)
        if (!ap7)
            return 0;
        float a8[8];
        Ap8(ap7, a8);
        BoundFrame id{};
        engine::types::BfMakeUnbound(id, engine::math::kIdentityXf);
        const float phase = engine::math::Clamp(ph, 0.0f, 1.0f);
        int got = 0;
        for (int k = 0; k < 2; ++k) {
            const uint64_t sid = k ? vic : att;
            float c0[8], ic0[8];
            if (!OffsetInner(kSidPlayer, sid, c0))
                continue;
            Inverse(c0, ic0);
            float hy = 0.0f;
            float s8[8] = { 0 };
            const int steps = 1 + static_cast<int>(phase / 0.02f);
            int ok = 1;
            for (int i = 1; i <= steps && ok; ++i) {
                const float p = phase * static_cast<float>(i) / static_cast<float>(steps);
                float e[8], m[8];
                if (!Expected(kSidPlayer, sid, id, p, e)) {
                    ok = 0;
                    break;
                }
                engine::math::XfMul(ic0, e, m);
                const float th = Yaw(m);
                const float a = Wrap(th * 0.5f), b = Wrap(th * 0.5f + 180.0f);
                const float y = ::engine::math::Abs(Wrap(a - hy)) <= ::engine::math::Abs(Wrap(b - hy)) ? a : b;
                hy = y;
                // Yaw-only 2x2 solve for the horizontal position.
                if (!YawSolve(m, y, s8)) {
                    ok = 0;
                    break;
                }
            }
            if (!ok)
                continue;
            float pid[8];
            engine::math::XfMul(c0, s8, pid);
            engine::math::XfMul(a8, pid, out[k]);
            if (LocOk(out[k]))
                got |= (1 << k);
        }
        return got;
    }

} // namespace engine::anim
