#pragma once

#include <cmath>
#include <cstdint>

// The common formulae the mod keeps re-deriving inline. One home so a fix or a
// new helper is shared, not copy-pasted. Points are xyz arrays (the engine's
// own shape); nothing here allocates or touches engine state.
namespace engine::math {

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

    inline float Clamp(float v, float lo, float hi) noexcept
    {
        return v < lo ? lo : v > hi ? hi : v;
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

    // Horizontal (xz) length, the "ground distance" most gameplay checks want.
    inline float HLength(const float v[3]) noexcept
    {
        return std::sqrt(v[0] * v[0] + v[2] * v[2]);
    }

    // Horizontal (xz) distance, the "ground distance" most gameplay checks want.
    inline float HDistance(const float a[3], const float b[3]) noexcept
    {
        const float dx = a[0] - b[0], dz = a[2] - b[2];
        return std::sqrt(dx * dx + dz * dz);
    }

    inline float Dot(const float a[3], const float b[3]) noexcept
    {
        return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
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

} // namespace engine::math
