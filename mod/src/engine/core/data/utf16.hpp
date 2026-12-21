#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

// UTF-16 / UTF-8 code-unit helpers shared by the mod's text paths.
//
// The pure part (surrogate pairs, UTF-8 encode / decode) works on code units,
// not on wchar_t: on Windows wchar_t is 16 bits, on the MinGW test builds it is
// 32, so a wchar_t-based API would silently change meaning. The Windows-only
// conversions at the bottom are implemented in utf16.cpp.
namespace engine::utf16 {

    inline constexpr uint16_t kHighSurrogateFirst = 0xD800;
    inline constexpr uint16_t kHighSurrogateLast  = 0xDBFF;
    inline constexpr uint16_t kLowSurrogateFirst  = 0xDC00;
    inline constexpr uint16_t kLowSurrogateLast   = 0xDFFF;
    inline constexpr uint32_t kSurrogateBase      = 0x10000;
    inline constexpr uint32_t kReplacement        = 0xFFFD;

    [[nodiscard]] inline bool IsSurrogate(uint32_t cp) noexcept
    {
        return cp >= kHighSurrogateFirst && cp <= kLowSurrogateLast;
    }

    // Decode one code point from `n` UTF-16 code units. Returns the units used
    // (1 or 2) and sets `cp`; an unpaired surrogate decodes to kReplacement
    // (still consuming one unit) so a hostile string cannot loop forever.
    inline size_t Decode(const uint16_t* units, size_t n, uint32_t& cp) noexcept
    {
        if (!units || n == 0) return 0;
        const uint16_t u = units[0];
        if (u >= kHighSurrogateFirst && u <= kHighSurrogateLast
            && n >= 2 && units[1] >= kLowSurrogateFirst && units[1] <= kLowSurrogateLast) {
            cp = kSurrogateBase
                + ((static_cast<uint32_t>(u) - kHighSurrogateFirst) << 10)
                + (static_cast<uint32_t>(units[1]) - kLowSurrogateFirst);
            return 2;
        }
        cp = IsSurrogate(u) ? kReplacement : u;
        return 1;
    }

    // Encode one code point as UTF-16. Returns the units written (1 or 2), or
    // 0 for a surrogate / out-of-range code point.
    inline size_t Encode(uint32_t cp, uint16_t out[2]) noexcept
    {
        if (!out || IsSurrogate(cp) || cp > 0x10FFFF) return 0;
        if (cp < kSurrogateBase) {
            out[0] = static_cast<uint16_t>(cp);
            return 1;
        }
        cp -= kSurrogateBase;
        out[0] = static_cast<uint16_t>(kHighSurrogateFirst + (cp >> 10));
        out[1] = static_cast<uint16_t>(kLowSurrogateFirst + (cp & 0x3FF));
        return 2;
    }

    // One code point -> UTF-8 (never more than 4 bytes). Returns the length, or
    // 0 for a surrogate / out-of-range code point.
    inline size_t Utf8Encode(uint32_t cp, char out[4]) noexcept
    {
        if (!out || IsSurrogate(cp) || cp > 0x10FFFF) return 0;
        if (cp < 0x80) {
            out[0] = static_cast<char>(cp);
            return 1;
        }
        if (cp < 0x800) {
            out[0] = static_cast<char>(0xC0 | (cp >> 6));
            out[1] = static_cast<char>(0x80 | (cp & 0x3F));
            return 2;
        }
        if (cp < 0x10000) {
            out[0] = static_cast<char>(0xE0 | (cp >> 12));
            out[1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out[2] = static_cast<char>(0x80 | (cp & 0x3F));
            return 3;
        }
        out[0] = static_cast<char>(0xF0 | (cp >> 18));
        out[1] = static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
        out[2] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out[3] = static_cast<char>(0x80 | (cp & 0x3F));
        return 4;
    }

    // Decode one UTF-8 sequence from `n` bytes. Returns the bytes used (1..4),
    // kReplacement for a malformed lead / continuation, or 0 at end of input.
    inline size_t Utf8Decode(const char* s, size_t n, uint32_t& cp) noexcept
    {
        if (!s || n == 0) return 0;
        const auto u = [](char c) { return static_cast<uint8_t>(c); };
        const uint8_t b0 = u(s[0]);
        if (b0 < 0x80) { cp = b0; return 1; }
        int need = 0;
        uint32_t v = 0;
        if ((b0 & 0xE0) == 0xC0) { need = 1; v = b0 & 0x1F; }
        else if ((b0 & 0xF0) == 0xE0) { need = 2; v = b0 & 0x0F; }
        else if ((b0 & 0xF8) == 0xF0) { need = 3; v = b0 & 0x07; }
        else { cp = kReplacement; return 1; }
        if (n < static_cast<size_t>(need) + 1) { cp = kReplacement; return 1; }
        for (int i = 1; i <= need; ++i) {
            const uint8_t b = u(s[i]);
            if ((b & 0xC0) != 0x80) { cp = kReplacement; return 1; }
            v = (v << 6) | (b & 0x3F);
        }
        cp = v;
        return static_cast<size_t>(need) + 1;
    }

#ifdef _WIN32
    // UTF-8 <-> the Windows wide (UTF-16) string, through the OS conversion.
    // Invalid input yields an empty string.
    std::wstring ToWide(std::string_view utf8);
    std::string  ToUtf8(std::wstring_view wide);

    // The wide string in the process ANSI code page (a path the legacy APIs take).
    std::string  WideToAcp(std::wstring_view wide);
#endif

} // namespace engine::utf16
