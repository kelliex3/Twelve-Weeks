#pragma once

#include "engine/core/math.hpp"

#include <cstddef>
#include <cstdint>
#include <cmath>

#define _rgba(r,g,b,a) (((uint32_t)(a) << 24) | ((uint32_t)(b) << 16) | ((uint32_t)(g) << 8) | (uint32_t)(r))
#define _rgb(r,g,b) _rgba(r,g,b,255)

typedef uint64_t StringId64;

// FNV-1a 64 parameters: the engine's string-id hash (and several local hashes).
inline constexpr uint64_t kFnvOffset64 = 0xCBF29CE484222325ull;
inline constexpr uint64_t kFnvPrime64 = 0x100000001B3ull;

// One FNV-1a 64 step: fold `v` (a byte, or any packed value) into `h`.
// `v` is uint64_t so a char argument converts exactly as `h ^ c` did.
constexpr uint64_t Fnv1aStep(uint64_t h, uint64_t v)
{
    return kFnvPrime64 * (h ^ v);
}

// FNV-1a 64 of a C string, bytes taken as unsigned (the form the mod's local
// hashes used; ToStringId64 keeps the engine's own char conversion instead).
constexpr uint64_t Fnv64(const char* s)
{
    uint64_t h = kFnvOffset64;
    for (; s && *s; ++s)
        h = Fnv1aStep(h, static_cast<unsigned char>(*s));
    return h;
}

constexpr StringId64 ToStringId64(const char* str)
{
    uint64_t base = kFnvOffset64;
    if (*str)
    {
        while (*str)
        {
            base = Fnv1aStep(base, *str++);
        }
    }
    return base;
}

// The same FNV-1a over a byte range (a substring, a non-terminated buffer).
// Byte-for-byte the same expression as the terminated overload, so
// ToStringId64(s, strlen(s)) == ToStringId64(s).
constexpr StringId64 ToStringId64(const char* str, size_t len)
{
    uint64_t base = kFnvOffset64;
    for (size_t i = 0; i < len; ++i)
        base = Fnv1aStep(base, str[i]);
    return base;
}

static_assert(ToStringId64("abc", 3) == ToStringId64("abc"), "the length overload matches the terminated one");

#define SID(str) ToStringId64(str)

typedef struct Vector2
{
    float x;
    float y;
} Vector2;

struct Vector3 {
    float x, y, z;

    Vector3() : x(0), y(0), z(0) {}

    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    Vector3 operator/(float scalar) const {
        return Vector3(x / scalar, y / scalar, z / scalar);
    }

    inline float hdistance(const Vector3& other) const {
        const float _x = x - other.x;
        const float _z = z - other.z;
        return ::engine::math::Len2(_x, _z);
    }

    inline float lengthSquared() const {
        return ::engine::math::SqLength(&x);
    }

    inline float length() const {
        return ::engine::math::Length(&x);
    }

    inline float distance(const Vector3& other) const {
        const float _x = x - other.x;
        const float _y = y - other.y;
        const float _z = z - other.z;
        return ::engine::math::Length3(_x, _y, _z);
    }
};

struct Quaternion {
    float x, y, z, w;

    Quaternion() : x(0), y(0), z(0), w(1) {}
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    // The formulae live in engine/core/math.hpp; these are the members.
    Quaternion operator*(const Quaternion& other) const {
        Quaternion r;
        ::engine::math::QMul(&x, &other.x, &r.x);
        return r;
    }

    Vector3 rotate(const Vector3& v) const {
        Vector3 r;
        ::engine::math::QRotate(&x, &v.x, &r.x);
        return r;
    }

    static Quaternion Identity() {
        return Quaternion(0, 0, 0, 1);
    }

    static Quaternion Slerp(const Quaternion& a, const Quaternion& b, float t) {
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;

        Quaternion end = b;
        if (dot < 0.0f) {
            dot = -dot;
            end = Quaternion(-b.x, -b.y, -b.z, -b.w);
        }

        const float THRESHOLD = 0.9995f;
        if (dot > THRESHOLD) {
            Quaternion result = Quaternion(
                a.x + t * (end.x - a.x),
                a.y + t * (end.y - a.y),
                a.z + t * (end.z - a.z),
                a.w + t * (end.w - a.w)
            );
            float length = std::sqrt(result.x * result.x + result.y * result.y + result.z * result.z + result.w * result.w);
            return Quaternion(result.x / length, result.y / length, result.z / length, result.w / length);
        }

        float theta = std::acos(dot);
        float sinTheta = std::sqrt(1.0f - dot * dot);

        float weightA = std::sin((1.0f - t) * theta) / sinTheta;
        float weightB = std::sin(t * theta) / sinTheta;

        return Quaternion(
            weightA * a.x + weightB * end.x,
            weightA * a.y + weightB * end.y,
            weightA * a.z + weightB * end.z,
            weightA * a.w + weightB * end.w
        );
    }
};

struct Transform {
    Vector3 Position;
    Quaternion Rotation;

    Transform() : Position(), Rotation() {}
    Transform(const Vector3& pos, const Quaternion& rot) : Position(pos), Rotation(rot) {}

    inline float hdistance(const Transform& other) const {
        return Position.hdistance(other.Position);
    }

    inline float distance(const Transform& other) const {
        return Position.distance(other.Position);
    }
};

struct Gui2PrimitiveDrawRec
{
    uint32_t rgba;
    float x1;
    float y1;
    float x2;
    float y2;
};

template<typename T>
T customMin(T a, T b) {
    return (a < b) ? a : b;
}

template<typename T>
T customMax(T a, T b) {
    return (a > b) ? a : b;
}
