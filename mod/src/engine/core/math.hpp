#pragma once

#include <cmath>
#include <cstdint>

// The common formulae the mod keeps re-deriving inline. One home so a fix or a
// new helper is shared, not copy-pasted. Points are xyz arrays (the engine's
// own shape); nothing here allocates or touches engine state.
namespace engine::math {

    // pi, the same value the engine's script TUs define locally as M_PI.
    inline constexpr float kPi = 3.14159265358979323846f;
    inline constexpr float kTwoPi = 2.0f * kPi;

    inline constexpr float kDegToRad = 0.017453292519943295f;
    inline constexpr float kRadToDeg = 57.29577951308232f;

    constexpr float DegToRad(float deg) noexcept { return deg * kDegToRad; }
    constexpr float RadToDeg(float rad) noexcept { return rad * kRadToDeg; }

    // The splitmix64 step constant.
    inline constexpr std::uint64_t kGolden64 = 0x9E3779B97F4A7C15ull;

    // The splitmix64 finalizer: a cheap, well-distributed 64-bit mixer used for
    // hashing and seeded RNG (patterns masking, psarc keystream, core RNGs).
    constexpr std::uint64_t Mix64(std::uint64_t x) noexcept
    {
        x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
        x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
        return x ^ (x >> 31);
    }

    // The 32-bit halves of a 64-bit word, and their inverse. The engine hands
    // many answers as a packed pair of u32s (two floats, a count + a value, a
    // handle pair), so name the split instead of shifting at each site.
    constexpr std::uint32_t Lo32(std::uint64_t v) noexcept { return static_cast<std::uint32_t>(v); }
    constexpr std::uint32_t Hi32(std::uint64_t v) noexcept { return static_cast<std::uint32_t>(v >> 32); }
    constexpr std::uint64_t Pack32(std::uint32_t hi, std::uint32_t lo) noexcept
    {
        return (static_cast<std::uint64_t>(hi) << 32) | lo;
    }

    // The identity transform locator {position xyz + pad, quaternion xyzw}.
    inline constexpr float kIdentityXf[8] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };

    // Wrap an angle to (-180, 180].
    inline float WrapDegrees(float deg) noexcept
    {
        if (deg > 180.0f || deg < -180.0f) {
            deg = std::fmod(deg, 360.0f);
            if (deg > 180.0f)
                deg -= 360.0f;
            else if (deg < -180.0f)
                deg += 360.0f;
        }
        return deg;
    }

    // Wrap an angle to [-pi, pi].
    inline float WrapRadians(float rad) noexcept
    {
        while (rad > kPi) rad -= kTwoPi;
        while (rad < -kPi) rad += kTwoPi;
        return rad;
    }

    // Integer ceiling division and round-up to a multiple (0 divisor = no-op).
    template <typename T>
    constexpr T CeilDiv(T a, T b) noexcept { return b ? static_cast<T>((a + b - 1) / b) : T{ 0 }; }
    template <typename T>
    constexpr T RoundUp(T v, T m) noexcept { return m ? static_cast<T>(CeilDiv(v, m) * m) : v; }

    inline float Clamp(float v, float lo, float hi) noexcept
    {
        return v < lo ? lo : v > hi ? hi : v;
    }

    // The game's gravity (the engine and the ext use 9.8, not the physical
    // 9.80665). Falls and ballistic arcs share it.
    inline constexpr float kGravity = 9.8f;

    // The launch velocity that carries a projectile from `start` to `target`
    // in `flightSec` seconds under constant downward acceleration `gravity`:
    //   v = (target - start) / t, with v.y += 0.5 * g * t
    // so the vertical drop over the flight is exactly 0.5 * g * t^2.
    inline void BallisticVelocity(const float start[3], const float target[3],
                                  float flightSec, float gravity, float vel[3]) noexcept
    {
        if (!(flightSec > 0.0f)) {
            vel[0] = vel[1] = vel[2] = 0.0f;
            return;
        }
        vel[0] = (target[0] - start[0]) / flightSec;
        vel[1] = (target[1] - start[1] + 0.5f * gravity * flightSec * flightSec) / flightSec;
        vel[2] = (target[2] - start[2]) / flightSec;
    }

    // ---- layered sine envelopes (flicker / pulse / shake) ----
    // Phase accumulators stay in double: a t in seconds times a 50 rad/s term
    // loses too much in float after a few minutes.
    struct SineLayer { double amp; double freq; double phase; };

    // base + sum(l.amp * sin(t * l.freq + l.phase * phaseScale)) for `count` layers.
    inline double SineSum(double t, double phaseScale, const SineLayer* layers,
                          int count, double base = 0.0) noexcept
    {
        double s = base;
        for (int i = 0; i < count; ++i)
            s += layers[i].amp * std::sin(t * layers[i].freq + layers[i].phase * phaseScale);
        return s;
    }

    // amp * sin(t * freqA + phaseA) * sin(t * freqB + phaseB): the modulated
    // term that makes an envelope irregular instead of periodic.
    inline double SineProduct(double t, double amp, double freqA, double phaseA,
                              double freqB, double phaseB) noexcept
    {
        return amp * std::sin(t * freqA + phaseA) * std::sin(t * freqB + phaseB);
    }

    inline float SqLength(const float v[3]) noexcept
    {
        return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    }

    inline float Length(const float v[3]) noexcept
    {
        return std::sqrt(SqLength(v));
    }

    inline float SqDistance(const float a[3], const float b[3]) noexcept
    {
        const float dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
        return dx * dx + dy * dy + dz * dz;
    }

    inline float Distance(const float a[3], const float b[3]) noexcept
    {
        return std::sqrt(SqDistance(a, b));
    }

    // Squared horizontal (xz) length.
    inline float SqHLength(const float v[3]) noexcept
    {
        return v[0] * v[0] + v[2] * v[2];
    }

    // Horizontal (xz) length, the "ground distance" most gameplay checks want.
    inline float HLength(const float v[3]) noexcept
    {
        return std::sqrt(SqHLength(v));
    }

    // Squared horizontal (xz) distance.
    inline float SqHDistance(const float a[3], const float b[3]) noexcept
    {
        const float dx = a[0] - b[0], dz = a[2] - b[2];
        return dx * dx + dz * dz;
    }

    // Horizontal (xz) distance, the "ground distance" most gameplay checks want.
    inline float HDistance(const float a[3], const float b[3]) noexcept
    {
        return std::sqrt(SqHDistance(a, b));
    }

    inline float Dot(const float a[3], const float b[3]) noexcept
    {
        return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    }

    inline float Dot4(const float a[4], const float b[4]) noexcept
    {
        return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    }

    // ---- rotations / transforms (xyzw quaternions, {pos4, quat4} transforms) ----

    // Rotate v by quaternion q: o = q * v * q^-1.
    inline void QRotate(const float q[4], const float v[3], float o[3]) noexcept
    {
        const float x = q[0], y = q[1], z = q[2], w = q[3];
        const float tx = 2 * (y * v[2] - z * v[1]);
        const float ty = 2 * (z * v[0] - x * v[2]);
        const float tz = 2 * (x * v[1] - y * v[0]);
        o[0] = v[0] + w * tx + (y * tz - z * ty);
        o[1] = v[1] + w * ty + (z * tx - x * tz);
        o[2] = v[2] + w * tz + (x * ty - y * tx);
    }

    // Hamilton product: o = a * b.
    inline void QMul(const float a[4], const float b[4], float o[4]) noexcept
    {
        o[0] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
        o[1] = a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0];
        o[2] = a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3];
        o[3] = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    }

    // Transform composition: o = a * b, each {position xyz + pad, quaternion xyzw}.
    inline void XfMul(const float a[8], const float b[8], float o[8]) noexcept
    {
        float t[3], q[4];
        QRotate(a + 4, b, t);
        QMul(a + 4, b + 4, q);
        o[0] = a[0] + t[0];
        o[1] = a[1] + t[1];
        o[2] = a[2] + t[2];
        o[3] = 1.0f;
        o[4] = q[0]; o[5] = q[1]; o[6] = q[2]; o[7] = q[3];
    }

    // Normalise a quaternion in place. Returns false (unchanged) when degenerate.
    inline bool QNormalize(float q[4]) noexcept
    {
        const float n = std::sqrt(Dot4(q, q));
        if (!(n > 1e-4f))
            return false;
        for (int i = 0; i < 4; ++i)
            q[i] /= n;
        return true;
    }

    // Is q a usable unit quaternion?
    inline bool UnitQuat(const float q[4], float tolerance = 0.02f) noexcept
    {
        const float n = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
        return n > 1.0f - tolerance && n < 1.0f + tolerance;
    }

    inline bool Finite3(const float v[3]) noexcept
    {
        return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
    }

    // Every component within +-limit (the engine's "plausible position" test).
    inline bool Bounded3(const float v[3], float limit = 1e6f) noexcept
    {
        return std::fabs(v[0]) < limit && std::fabs(v[1]) < limit && std::fabs(v[2]) < limit;
    }

    // Quaternion from an orthonormal basis given as columns X, Y, Z (xyzw out).
    inline void QuatFromBasis(const float X[3], const float Y[3], const float Z[3],
                              float q[4]) noexcept
    {
        const float m00 = X[0], m10 = X[1], m20 = X[2];
        const float m01 = Y[0], m11 = Y[1], m21 = Y[2];
        const float m02 = Z[0], m12 = Z[1], m22 = Z[2];
        const float tr = m00 + m11 + m22;
        float s = 0.0f;
        if (tr > 0.0f) {
            s = std::sqrt(tr + 1.0f) * 2.0f;
            q[3] = 0.25f * s;
            q[0] = (m21 - m12) / s; q[1] = (m02 - m20) / s; q[2] = (m10 - m01) / s;
        } else if (m00 > m11 && m00 > m22) {
            s = std::sqrt(1.0f + m00 - m11 - m22) * 2.0f;
            q[3] = (m21 - m12) / s; q[0] = 0.25f * s;
            q[1] = (m01 + m10) / s; q[2] = (m02 + m20) / s;
        } else if (m11 > m22) {
            s = std::sqrt(1.0f + m11 - m00 - m22) * 2.0f;
            q[3] = (m02 - m20) / s; q[0] = (m01 + m10) / s;
            q[1] = 0.25f * s; q[2] = (m12 + m21) / s;
        } else {
            s = std::sqrt(1.0f + m22 - m00 - m11) * 2.0f;
            q[3] = (m10 - m01) / s; q[0] = (m02 + m20) / s;
            q[1] = (m12 + m21) / s; q[2] = 0.25f * s;
        }
        const float n = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
        if (n > 1e-4f)
            for (int i = 0; i < 4; ++i)
                q[i] /= n;
    }

    // Orthonormal camera basis from a forward vector (up biased to world +Y).
    inline void BasisFromForward(const float f[3], float fwd[3], float up[3],
                                 float right[3]) noexcept
    {
        float n = Length(f);
        if (n < 1e-4f) { fwd[0] = 0; fwd[1] = 0; fwd[2] = 1; n = 1.0f; }
        else for (int i = 0; i < 3; ++i) fwd[i] = f[i] / n;
        up[0] = -fwd[1] * fwd[0];
        up[1] = 1.0f - fwd[1] * fwd[1];
        up[2] = -fwd[1] * fwd[2];
        n = Length(up);
        if (n < 1e-3f) { up[0] = 0; up[1] = 1; up[2] = 0; n = 1.0f; }
        else for (int i = 0; i < 3; ++i) up[i] /= n;
        right[0] = up[1] * fwd[2] - up[2] * fwd[1];
        right[1] = up[2] * fwd[0] - up[0] * fwd[2];
        right[2] = up[0] * fwd[1] - up[1] * fwd[0];
    }

    // Rodrigues rotation of v about a unit axis by `rad` radians, in place.
    inline void RotateAxisAngle(float v[3], const float axis[3], float rad) noexcept
    {
        const float c = std::cos(rad), s = std::sin(rad);
        const float k[3] = {
            axis[1] * v[2] - axis[2] * v[1],
            axis[2] * v[0] - axis[0] * v[2],
            axis[0] * v[1] - axis[1] * v[0]
        };
        const float d = Dot(axis, v);
        for (int i = 0; i < 3; ++i)
            v[i] = v[i] * c + k[i] * s + axis[i] * d * (1.0f - c);
    }

} // namespace engine::math
