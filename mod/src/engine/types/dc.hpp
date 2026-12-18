#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <initializer_list>

// The DC script interpreter's ABI types (the value the native call returns and
// the C-function record). Pure layouts, no engine state.

// A compile-time string usable as a non-type template parameter.
template <std::size_t N>
struct fixed_string {
    char data[N]{};
    constexpr fixed_string(const char (&str)[N]) {
        for (std::size_t i = 0; i < N; ++i) data[i] = str[i];
    }
    constexpr operator const char*() const { return data; }
};

// The boxed script value: 64 eight-byte slots. The constructors keep the
// brace-initialization the call sites rely on (`DcValue{ x }` fills val[0],
// `DcValue{ { a, b } }` fills val[0..1], `DcValue{}` zeroes).
struct DcValue
{
    std::uint64_t val[64];

    constexpr DcValue() : val{} {}

    constexpr DcValue(std::initializer_list<std::uint64_t> v) : val{}
    {
        std::size_t i = 0;
        for (const std::uint64_t* x = v.begin(); x != v.end() && i < 64; ++x)
            val[i++] = *x;
    }
};

// A registered C function: the caller trampoline and the script function.
struct ScriptCFunc
{
    void** c_func_caller;
    void*  c_script_func;
};

// The engine's answer word, with the accessors the call sites use.
namespace DC {
struct DcAnswer {
    std::uint64_t raw;

    constexpr DcAnswer() : raw(~std::uint64_t{ 0 }) {}
    constexpr DcAnswer(std::uint64_t r) : raw(r) {}
    constexpr bool     Valid() const noexcept { return raw != ~std::uint64_t{ 0 }; }
    constexpr bool     Bool()  const noexcept { return (raw & 0xff) != 0; }
    constexpr bool     True()  const noexcept { return Valid() && Bool(); }
    constexpr std::uint32_t U32() const noexcept { return static_cast<std::uint32_t>(raw); }
    constexpr std::int32_t  I32() const noexcept { return static_cast<std::int32_t>(raw); }
    constexpr std::int64_t  I64() const noexcept { return std::bit_cast<std::int64_t>(raw); }
    constexpr float         F32() const noexcept { return std::bit_cast<float>(U32()); }
};
} // namespace DC
