#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

// The common formulae the mod keeps re-deriving inline. One home so a fix or a
// new helper is shared, not copy-pasted. Points are xyz arrays (the engine's
// own shape); nothing here allocates or touches engine state.
namespace engine::math {

    // pi, the same value the engine's script TUs define locally as M_PI.
    inline constexpr float kPi = 3.14159265358979323846f;
    inline constexpr float kTwoPi = 2.0f * kPi;
    inline constexpr float kHalfPi = 0.5f * kPi;

    inline constexpr float kDegToRad = 0.017453292519943295f;
    inline constexpr float kRadToDeg = 57.29577951308232f;

    constexpr float DegToRad(float deg) noexcept { return deg * kDegToRad; }
    constexpr float RadToDeg(float rad) noexcept { return rad * kRadToDeg; }

    // The splitmix64 step constant.
    inline constexpr std::uint64_t kGolden64 = 0x9E3779B97F4A7C15ull;

    // The 32-bit golden-ratio multipliers used by multiplicative hash mixes.
    inline constexpr std::uint32_t kGolden32 = 0x9E3779B9u;   // floor(phi * 2^32)
    inline constexpr std::uint32_t kKnuth32  = 0x9E3779B1u;   // Knuth's multiplicative hash

    // FNV-1a 32 (the local 32-bit string hashes; the 64-bit one is in sid.hpp).
    inline constexpr std::uint32_t kFnv32Offset = 2166136261u;
    inline constexpr std::uint32_t kFnv32Prime  = 16777619u;

    // The murmur3 32-bit finalizer's multipliers and a small xorshift seed.
    inline constexpr std::uint32_t kMurmur32C1 = 0x85ebca6bu;
    inline constexpr std::uint32_t kMurmur32C2 = 0xc2b2ae35u;
    inline constexpr std::uint32_t kMix32Seed  = 0x2545f491u;

    // A seeded 3-word 32-bit mix (the local pick hashes).
    constexpr std::uint32_t Mix32Seeded(std::uint32_t seed, std::uint32_t a, std::uint32_t b) noexcept
    {
        return (seed ^ (a * kKnuth32) ^ (b * kMurmur32C1)) * kKnuth32;
    }

    // The xor-fold of three scaled words (the local identity hashes).
    constexpr std::uint32_t Fold32(std::uint32_t a, std::uint32_t b, std::uint32_t c,
        std::uint32_t sa = kMix32Seed, std::uint32_t sb = kKnuth32,
        std::uint32_t sc = kMurmur32C1) noexcept
    {
        return a * sa ^ b * sb ^ c * sc;
    }

    // The xor-fold of four scaled words (the local identity hashes).
    constexpr std::uint32_t Fold4(std::uint32_t a, std::uint32_t b, std::uint32_t c,
        std::uint32_t d, std::uint32_t sa = kMix32Seed, std::uint32_t sb = kKnuth32,
        std::uint32_t sc = kMurmur32C1, std::uint32_t sd = kMurmur32C2) noexcept
    {
        return a * sa ^ b * sb ^ c * sc ^ d * sd;
    }

    // murmur3's fmix32: the avalanche every local 32-bit hash re-derives.
    constexpr std::uint32_t Mix32(std::uint32_t h) noexcept
    {
        h ^= h >> 16;
        h *= kMurmur32C1;
        h ^= h >> 13;
        h *= kMurmur32C2;
        h ^= h >> 16;
        return h;
    }

    // ---- xxHash64 ----
    // The primes xxHash64 mixes with (the engine's hash mixes borrow them).
    inline constexpr std::uint64_t kXxPrime64_1 = 0x9E3779B185EBCA87ull;
    inline constexpr std::uint64_t kXxPrime64_2 = 0xC2B2AE3D27D4EB4Full;
    inline constexpr std::uint64_t kXxPrime64_3 = 0x165667B19E3779F9ull;
    inline constexpr std::uint64_t kXxPrime64_4 = 0x85EBCA77C2B2AE63ull;
    inline constexpr std::uint64_t kXxPrime64_5 = 0x27D4EB2F165667C5ull;
    inline constexpr std::uint32_t kXxPrime32_1 = 0x9E3779B1u;   // == kKnuth32
    inline constexpr std::uint32_t kXxPrime32_2 = 0x85EBCA77u;
    inline constexpr std::uint32_t kXxPrime32_3 = 0xC2B2AE3Du;

    // The xxHash32-style 2-round finalizer the audio pickers and the QTE open
    // moment re-derive.
    constexpr std::uint32_t XxFinalize32(std::uint32_t h) noexcept
    {
        h ^= h >> 15;
        h *= kXxPrime32_2;
        h ^= h >> 13;
        return h;
    }

    // Rotate left (the hash rounds use it).
    constexpr std::uint64_t Rotl64(std::uint64_t x, int r) noexcept
    {
        return (x << r) | (x >> (64 - r));
    }

    // One xxHash64 accumulate round on `acc`.
    constexpr std::uint64_t XxRound(std::uint64_t acc, std::uint64_t input) noexcept
    {
        acc += input * kXxPrime64_2;
        return Rotl64(acc, 31) * kXxPrime64_1;
    }

    // The xxHash64 avalanche (final mix).
    constexpr std::uint64_t XxAvalanche(std::uint64_t h) noexcept
    {
        h ^= h >> 33;
        h *= kXxPrime64_2;
        h ^= h >> 29;
        h *= kXxPrime64_3;
        return h ^ (h >> 32);
    }

    namespace detail {
        // Little-endian loads (the engine runs on x64 Windows).
        inline std::uint64_t Read64(const std::uint8_t* p) noexcept
        {
            std::uint64_t v;
            std::memcpy(&v, p, sizeof v);
            return v;
        }
        inline std::uint32_t Read32(const std::uint8_t* p) noexcept
        {
            std::uint32_t v;
            std::memcpy(&v, p, sizeof v);
            return v;
        }
        constexpr std::uint64_t MergeRound(std::uint64_t acc, std::uint64_t v) noexcept
        {
            acc ^= XxRound(0, v);
            return acc * kXxPrime64_1 + kXxPrime64_4;
        }
    } // namespace detail

    // xxHash64 of a byte range: the published algorithm, so any xxHash64
    // implementation agrees on a given buffer and seed.
    inline std::uint64_t XxHash64(const void* data, std::size_t len,
                                  std::uint64_t seed = 0) noexcept
    {
        if (!data || !len)
            return XxAvalanche(seed + kXxPrime64_5);
        const auto* p = static_cast<const std::uint8_t*>(data);
        const std::uint8_t* const end = p + len;
        std::uint64_t h;
        if (len >= 32) {
            std::uint64_t v1 = seed + kXxPrime64_1 + kXxPrime64_2;
            std::uint64_t v2 = seed + kXxPrime64_2;
            std::uint64_t v3 = seed;
            std::uint64_t v4 = seed - kXxPrime64_1;
            const std::uint8_t* const limit = end - 32;
            do {
                v1 = XxRound(v1, detail::Read64(p)); p += 8;
                v2 = XxRound(v2, detail::Read64(p)); p += 8;
                v3 = XxRound(v3, detail::Read64(p)); p += 8;
                v4 = XxRound(v4, detail::Read64(p)); p += 8;
            } while (p <= limit);
            h = Rotl64(v1, 1) + Rotl64(v2, 7) + Rotl64(v3, 12) + Rotl64(v4, 18);
            h = detail::MergeRound(h, v1);
            h = detail::MergeRound(h, v2);
            h = detail::MergeRound(h, v3);
            h = detail::MergeRound(h, v4);
        } else {
            h = seed + kXxPrime64_5;
        }
        h += static_cast<std::uint64_t>(len);
        while (p + 8 <= end) {
            h ^= XxRound(0, detail::Read64(p));
            h = Rotl64(h, 27) * kXxPrime64_1 + kXxPrime64_4;
            p += 8;
        }
        if (p + 4 <= end) {
            h ^= static_cast<std::uint64_t>(detail::Read32(p)) * kXxPrime64_1;
            h = Rotl64(h, 23) * kXxPrime64_2 + kXxPrime64_3;
            p += 4;
        }
        while (p < end) {
            h ^= static_cast<std::uint64_t>(*p) * kXxPrime64_5;
            h = Rotl64(h, 11) * kXxPrime64_1;
            ++p;
        }
        return XxAvalanche(h);
    }

    // Knuth's multiplicative hash: the top `bits` bits of x * the golden ratio
    // (bits >= the width returns the full product).
    constexpr std::uint64_t KnuthHash64(std::uint64_t x, int bits) noexcept
    {
        const std::uint64_t h = x * kGolden64;
        return bits <= 0 ? 0 : bits >= 64 ? h : h >> (64 - bits);
    }
    constexpr std::uint32_t KnuthHash32(std::uint32_t x, int bits) noexcept
    {
        const std::uint32_t h = x * kKnuth32;
        return bits <= 0 ? 0u : bits >= 32 ? h : h >> (32 - bits);
    }

    // The Numerical Recipes LCG, returning its high bits: the cheap generator
    // the mouth-shape and test paths use.
    constexpr std::uint32_t Lcg32(std::uint32_t& s) noexcept
    {
        s = s * 1664525u + 1013904223u;
        return s >> 8;
    }

    // xorshift64 (13/7/17): the audio cores' generator.
    inline std::uint64_t XorShift64(std::uint64_t& s) noexcept
    {
        s ^= s << 13;
        s ^= s >> 7;
        s ^= s << 17;
        return s;
    }

    // Byte order: the 32 / 64-bit byte swap.
    constexpr std::uint32_t ByteSwap32(std::uint32_t v) noexcept
    {
        return ((v & 0x000000ffu) << 24) | ((v & 0x0000ff00u) << 8)
             | ((v & 0x00ff0000u) >> 8) | ((v & 0xff000000u) >> 24);
    }

    constexpr std::uint64_t ByteSwap64(std::uint64_t v) noexcept
    {
        return (static_cast<std::uint64_t>(ByteSwap32(static_cast<std::uint32_t>(v))) << 32)
             | ByteSwap32(static_cast<std::uint32_t>(v >> 32));
    }


    // Heading of a horizontal delta (0 at +Z).
    inline float YawXZ(float x, float z) noexcept { return std::atan2(x, z); }

    // Horizontal forward of a yaw angle (radians), +Z at yaw 0.
    inline void YawForwardXZ(float yaw, float o[2]) noexcept
    {
        o[0] = std::sin(yaw);
        o[1] = std::cos(yaw);
    }

    // A direction from a horizontal unit vector and an elevation (radians):
    // the horizontal part scaled by cos(el), the vertical by sin(el).
    inline void ElevateXZ(float dx, float dz, float el, float o[3]) noexcept
    {
        const float c = std::cos(el);
        o[0] = dx * c;
        o[1] = std::sin(el);
        o[2] = dz * c;
    }

    // Rotate a horizontal vector (x, z) by `ang` radians about +Y.
    inline void RotateXZ(float x, float z, float ang, float o[2]) noexcept
    {
        const float c = std::cos(ang), s = std::sin(ang);
        o[0] = x * c - z * s;
        o[1] = z * c + x * s;
    }

    // xorshift32 (13/17/5): the small generator several ext ports replay
    // deterministically.
    inline std::uint32_t XorShift32(std::uint32_t& s) noexcept
    {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return s;
    }

    // The 32-bit lowbias32 mixer (the ext's bb_hash; the blood / zone pickers).
    constexpr std::uint32_t Hash32(std::uint32_t x) noexcept
    {
        x ^= x >> 16;
        x *= 0x7feb352dU;
        x ^= x >> 15;
        x *= 0x846ca68bU;
        x ^= x >> 16;
        return x;
    }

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

    // dB -> linear gain (10^(db / 20)): the audio owners' conversion.
    inline float DbToLinear(float db) noexcept { return std::pow(10.0f, db / 20.0f); }

    // Linear interpolation and the Catmull-Rom segment: the interpolation
    // primitives features keep re-deriving (camera tracks, shift profiles).
    inline float Lerp(float a, float b, float t) noexcept { return a + (b - a) * t; }

    // Catmull-Rom at f in [0,1] between p1 and p2 (p0/p3 are its neighbours).
    inline float CatmullRom(float p0, float p1, float p2, float p3, float f) noexcept
    {
        const float f2 = f * f, f3 = f2 * f;
        return 0.5f * (2.0f * p1 + (-p0 + p2) * f
            + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * f2
            + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * f3);
    }

    // Smoothstep 0..1 (clamped): 3u^2 - 2u^3.
    inline float SmoothStep(float u) noexcept
    {
        u = Clamp(u, 0.0f, 1.0f);
        return u * u * (3.0f - 2.0f * u);
    }

    // Cosine ease 0..1 (clamped): 0.5 - 0.5 cos(pi u).
    inline float CosEase(float u) noexcept
    {
        u = Clamp(u, 0.0f, 1.0f);
        return 0.5f - 0.5f * std::cos(kPi * u);
    }

    // Smootherstep 0..1 (clamped): 6u^5 - 15u^4 + 10u^3 (zero 1st and 2nd
    // derivative at both ends).
    inline float SmootherStep(float u) noexcept
    {
        u = Clamp(u, 0.0f, 1.0f);
        return u * u * u * (u * (u * 6.0f - 15.0f) + 10.0f);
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

    // The length of (x, y, z) given as scalars (the ext's inline sqrt form).
    inline float Length3(float x, float y, float z) noexcept
    {
        return std::sqrt(x * x + y * y + z * z);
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

    // 2D (xy) squared length / length, for stick and screen vectors.
    inline float SqLen2(float x, float y) noexcept { return x * x + y * y; }
    inline float Len2(float x, float y) noexcept { return std::sqrt(SqLen2(x, y)); }

    // Small scalar helpers the feature code kept re-deriving.
    inline float  Abs(float v) noexcept { return v < 0.0f ? -v : v; }
    inline double Abs(double v) noexcept { return v < 0.0 ? -v : v; }
    inline bool   IsFinite(float v) noexcept { return std::isfinite(v); }
    inline bool   IsFinite(double v) noexcept { return std::isfinite(v); }

    // Forward (+Z) direction of a yaw-bearing xyzw quaternion, horizontal plane.
    inline void QForwardXZ(const float q[4], float o[2]) noexcept
    {
        o[0] = 2.0f * (q[0] * q[2] + q[3] * q[1]);
        o[1] = 1.0f - 2.0f * (q[0] * q[0] + q[1] * q[1]);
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

    // Yaw (about +Y) as an xyzw quaternion.
    inline void QuatFromYaw(float yaw, float q[4]) noexcept
    {
        q[0] = 0.0f;
        q[1] = std::sin(yaw * 0.5f);
        q[2] = 0.0f;
        q[3] = std::cos(yaw * 0.5f);
    }

    // Camera quaternion: yaw (about +Y) then pitch (about +X), xyzw.
    inline void QuatFromYawPitch(float yaw, float pitch, float q[4]) noexcept
    {
        const float qy[4] = { 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
        const float qp[4] = { std::sin(pitch * 0.5f), 0.0f, 0.0f, std::cos(pitch * 0.5f) };
        QMul(qy, qp, q);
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


    // Normalise only when the length is a plausible unit quaternion
    // (minLen, maxLen): the gate for engine-supplied rotations.
    inline bool QNormalize(float q[4], float minLen, float maxLen) noexcept
    {
        const float n = std::sqrt(Dot4(q, q));
        if (!(n > minLen) || !(n < maxLen))
            return false;
        for (int i = 0; i < 4; ++i)
            q[i] /= n;
        return true;
    }

    // The length of an xyzw quaternion.
    inline float QuatLength(const float q[4]) noexcept { return std::sqrt(Dot4(q, q)); }

    // The conjugate (inverse of a unit quaternion).
    inline void QConj(const float q[4], float o[4]) noexcept
    {
        o[0] = -q[0]; o[1] = -q[1]; o[2] = -q[2]; o[3] = q[3];
    }

    // The rotation angle (radians, 0..pi) a quaternion represents.
    inline float QuatAngle(const float q[4]) noexcept
    {
        const float v = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
        return 2.0f * std::atan2(v, std::fabs(q[3]));
    }

    // The angle (radians, 0..pi) between two rotations: 2 acos(|a . b|).
    inline float QuatAngleBetween(const float a[4], const float b[4]) noexcept
    {
        float d = std::fabs(Dot4(a, b));
        if (d > 1.0f)
            d = 1.0f;
        return 2.0f * std::acos(d);
    }

    // Quaternion <-> rotation vector (unit axis times angle, radians).
    inline void QuatToRotVec(const float q0[4], float rv[3]) noexcept
    {
        float q[4] = { q0[0], q0[1], q0[2], q0[3] };
        if (q[3] < 0.0f)
            for (int i = 0; i < 4; ++i) q[i] = -q[i];
        const float v = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
        if (v < 1e-7f) { rv[0] = rv[1] = rv[2] = 0.0f; return; }
        const float a = 2.0f * std::atan2(v, q[3]) / v;
        rv[0] = q[0] * a; rv[1] = q[1] * a; rv[2] = q[2] * a;
    }
    inline void RotVecToQuat(const float rv[3], float q[4]) noexcept
    {
        const float a = std::sqrt(rv[0] * rv[0] + rv[1] * rv[1] + rv[2] * rv[2]);
        if (a < 1e-7f) {
            q[0] = rv[0] * 0.5f; q[1] = rv[1] * 0.5f; q[2] = rv[2] * 0.5f; q[3] = 1.0f;
            QNormalize(q);
            return;
        }
        const float s = std::sin(a * 0.5f) / a;
        q[0] = rv[0] * s; q[1] = rv[1] * s; q[2] = rv[2] * s; q[3] = std::cos(a * 0.5f);
    }

    // Spherical interpolation a -> b (s 0..1) along the shortest arc.
    inline void QSlerp(const float a[4], const float b[4], float s, float o[4]) noexcept
    {
        float ac[4], d[4], rv[3];
        QConj(a, ac);
        QMul(b, ac, d);
        QNormalize(d);
        QuatToRotVec(d, rv);
        for (int i = 0; i < 3; ++i) rv[i] *= s;
        RotVecToQuat(rv, d);
        QMul(d, a, o);
        QNormalize(o);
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

    // Critically damped spring pulling a 3-vector to zero: `omega` (rad/s) is
    // the response, `vmax` the speed cap. x and v update in place.
    inline void SpringToZero(float x[3], float v[3], float dt, float omega, float vmax) noexcept
    {
        int n = static_cast<int>(dt * 120.0f) + 1;   // substeps: stable for the big frame times
        if (n > 32) n = 32;
        const float h = dt / static_cast<float>(n);
        for (int s = 0; s < n; ++s) {
            for (int i = 0; i < 3; ++i)
                v[i] += (-2.0f * omega * v[i] - omega * omega * x[i]) * h;
            const float vl = Length(v);
            if (vl > vmax)
                for (int i = 0; i < 3; ++i) v[i] *= vmax / vl;
            for (int i = 0; i < 3; ++i) x[i] += v[i] * h;
        }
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

    // Heading (yaw about +Y, radians) of an xyzw quaternion: the direction its
    // forward (+Z) axis points. 0 for a degenerate rotation.
    inline float YawFromQuat(const float q[4]) noexcept
    {
        const float x = q[0], y = q[1], z = q[2], w = q[3];
        const float fx = 2.0f * (x * z + w * y);
        const float fz = 1.0f - 2.0f * (x * x + y * y);
        return (fx * fx + fz * fz > 1e-6f) ? std::atan2(fx, fz) : 0.0f;
    }

} // namespace engine::math
