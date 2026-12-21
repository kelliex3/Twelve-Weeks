#pragma once

#include "engine/core/data/utf16.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>

// The mod's one bounded JSON surface.
//
//   Reader    a pull parser over a byte range (daemon replies, chat / friends).
//   Document  an in-place tree parser with a fixed node budget (the launcher
//             loadout files).
//
// Neither allocates: Reader walks the caller's buffer, Document unescapes into
// the buffer it is given. Both are pure (no engine state), so standalone tests
// can link them on any platform. String escapes are decoded through
// engine::utf16, so a \uXXXX surrogate pair becomes one UTF-8 code point.
namespace engine::json {

    // ---- shared string helpers ----------------------------------------------

    // Append one code point as UTF-8 at out[at] when it fits completely.
    // Returns the new offset (unchanged when there was no room).
    inline size_t PutUtf8(char* out, size_t cap, size_t at, uint32_t cp) noexcept
    {
        if (!out || at >= cap) return at;
        char b[4];
        const size_t n = engine::utf16::Utf8Encode(cp, b);
        if (n == 0 || at + n >= cap) return at;
        std::memcpy(out + at, b, n);
        return at + n;
    }

    // Four hex digits at p (p advanced past them on success).
    inline bool Hex4(const char*& p, const char* e, uint32_t& cp) noexcept
    {
        if (!p || e - p < 4) return false;
        char h[5] = { p[0], p[1], p[2], p[3], 0 };
        char* end = nullptr;
        const unsigned long v = std::strtoul(h, &end, 16);
        if (end != h + 4) return false;
        cp = static_cast<uint32_t>(v);
        p += 4;
        return true;
    }

    // Decode a \u escape (p points just past the 'u') into one code point,
    // combining a UTF-16 surrogate pair. An unpaired surrogate is U+FFFD.
    inline bool UnicodeEscape(const char*& p, const char* e, uint32_t& cp) noexcept
    {
        if (!Hex4(p, e, cp)) return false;
        if (cp >= engine::utf16::kHighSurrogateFirst && cp <= engine::utf16::kHighSurrogateLast
            && e - p >= 6 && p[0] == '\\' && p[1] == 'u') {
            const char* q = p + 2;
            uint32_t lo = 0;
            if (Hex4(q, e, lo) && lo >= engine::utf16::kLowSurrogateFirst
                && lo <= engine::utf16::kLowSurrogateLast) {
                cp = engine::utf16::kSurrogateBase + ((cp - engine::utf16::kHighSurrogateFirst) << 10)
                    + (lo - engine::utf16::kLowSurrogateFirst);
                p = q;
                return true;
            }
        }
        if (engine::utf16::IsSurrogate(cp)) cp = engine::utf16::kReplacement;
        return true;
    }

    // ---- bounded pull reader -------------------------------------------------

    // Reads one value at a time from [text, text + len). `Bad()` latches on a
    // malformed / truncated reply; callers stop at the first bad read. Unknown
    // keys are skipped with Skip(), so a newer daemon cannot break an old client.
    class Reader {
    public:
        Reader(const char* text, size_t len) noexcept
            : p_(text), e_(text ? text + len : nullptr) {}
        explicit Reader(std::string_view text) noexcept
            : Reader(text.data(), text.size()) {}

        [[nodiscard]] bool Bad() const noexcept { return bad_; }
        void Fail() noexcept { bad_ = true; }
        [[nodiscard]] bool Done() const noexcept { return p_ >= e_; }
        [[nodiscard]] const char* Cursor() const noexcept { return p_; }

        void Ws() noexcept
        {
            while (p_ < e_ && (*p_ == ' ' || *p_ == '\n' || *p_ == '\t' || *p_ == '\r'))
                ++p_;
        }

        bool Peek(char c) noexcept
        {
            Ws();
            return p_ < e_ && *p_ == c;
        }

        bool Eat(char c) noexcept
        {
            Ws();
            if (p_ < e_ && *p_ == c) { ++p_; return true; }
            return false;
        }

        // A JSON string into `out` as NUL-terminated UTF-8, cut at a character
        // boundary. `out` may be null to validate and discard.
        bool Str(char* out, size_t cap) noexcept
        {
            size_t k = 0;
            if (out && cap) out[0] = 0;
            Ws();
            if (p_ >= e_ || *p_ != '"') { bad_ = true; return false; }
            ++p_;
            while (p_ < e_ && *p_ != '"') {
                unsigned cp = static_cast<unsigned char>(*p_++);
                if (cp == '\\' && p_ < e_) {
                    const char c = *p_++;
                    if (c == 'n') cp = '\n';
                    else if (c == 't') cp = '\t';
                    else if (c == 'r') cp = '\r';
                    else if (c == 'b') cp = '\b';
                    else if (c == 'f') cp = '\f';
                    else if (c == 'u') {
                        uint32_t u = 0;
                        if (!UnicodeEscape(p_, e_, u)) { bad_ = true; cp = engine::utf16::kReplacement; }
                        else cp = u;
                    } else cp = static_cast<unsigned char>(c);
                    if (out) k = PutUtf8(out, cap, k, cp);
                    continue;
                }
                if (out && k + 1 < cap) out[k++] = static_cast<char>(cp);
            }
            if (p_ < e_) ++p_;
            else bad_ = true;
            if (out && cap) {
                out[k] = 0;
                size_t q = k;   // never leave half a UTF-8 sequence
                while (q > 0 && (static_cast<unsigned char>(out[q - 1]) & 0xC0) == 0x80)
                    --q;
                if (q > 0) {
                    const unsigned char lead = static_cast<unsigned char>(out[q - 1]);
                    const size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3
                        : lead >= 0xC0 ? 2 : 1;
                    if (k - (q - 1) < need) out[q - 1] = 0;
                }
            }
            return true;
        }

        // A number or one of true / false / null as an int.
        int Int() noexcept
        {
            Ws();
            if (p_ >= e_) { bad_ = true; return 0; }
            const size_t rem = static_cast<size_t>(e_ - p_);
            if (rem >= 4 && !std::strncmp(p_, "true", 4))  { p_ += 4; return 1; }
            if (rem >= 5 && !std::strncmp(p_, "false", 5)) { p_ += 5; return 0; }
            if (rem >= 4 && !std::strncmp(p_, "null", 4))  { p_ += 4; return 0; }
            const char* q = p_;
            bool neg = false;
            if (q < e_ && (*q == '-' || *q == '+')) { neg = *q == '-'; ++q; }
            long v = 0;
            bool digit = false;
            while (q < e_ && *q >= '0' && *q <= '9') {
                v = v * 10 + (*q - '0');
                ++q;
                digit = true;
            }
            if (!digit) { bad_ = true; return 0; }
            p_ = q;
            if (p_ < e_ && (*p_ == '.' || *p_ == 'e' || *p_ == 'E'))
                while (p_ < e_ && std::strchr("0123456789.eE+-", *p_)) ++p_;
            return static_cast<int>(neg ? -v : v);
        }

        // Skip one value (bounded nesting).
        void Skip(int depth = 0) noexcept
        {
            if (depth > 32) { bad_ = true; return; }
            Ws();
            if (p_ >= e_) { bad_ = true; return; }
            if (*p_ == '"') { Str(nullptr, 0); return; }
            if (*p_ == '{' || *p_ == '[') {
                const char open = *p_, close = open == '{' ? '}' : ']';
                ++p_;
                for (;;) {
                    Ws();
                    if (p_ >= e_) { bad_ = true; return; }
                    if (*p_ == close) { ++p_; return; }
                    if (*p_ == ',') { ++p_; continue; }
                    if (open == '{') {
                        Str(nullptr, 0);
                        if (!Eat(':')) { bad_ = true; return; }
                    }
                    Skip(depth + 1);
                    if (bad_) return;
                }
            }
            Int();
        }

        // One object member name (consumes the leading comma). False at `}` or
        // on a malformed reply.
        bool Key(char* key, size_t cap) noexcept
        {
            Ws();
            if (p_ < e_ && *p_ == ',') { ++p_; Ws(); }
            if (p_ >= e_) { bad_ = true; return false; }
            if (*p_ == '}') { ++p_; return false; }
            if (!Str(key, cap) || !Eat(':')) { bad_ = true; return false; }
            return true;
        }

        // One array element (consumes the leading comma). False at `]`.
        bool More() noexcept
        {
            Ws();
            if (p_ < e_ && *p_ == ',') { ++p_; Ws(); }
            if (p_ >= e_) { bad_ = true; return false; }
            if (*p_ == ']') { ++p_; return false; }
            return true;
        }

    private:
        const char* p_ = nullptr;
        const char* e_ = nullptr;
        bool bad_ = false;
    };

    // ---- in-place document ---------------------------------------------------

    enum class Kind : uint8_t { Null, Bool, Number, String, Array, Object };

    // Fixed-budget tree parser: `NodeMax` values, `DepthMax` nesting levels,
    // root must be an object. Strings are unescaped in place inside the buffer
    // handed to Parse(), which must have room for one NUL past `len`.
    template <int NodeMax = 1024, int DepthMax = 16>
    class Document {
    public:
        static constexpr int kNoNode = -1;

        struct Node {
            Kind           type = Kind::Null;
            double         num = 0;
            std::string_view text, key;
            int            first = kNoNode;
            int            next = kNoNode;
        };

        bool Parse(char* buf, size_t len) noexcept
        {
            if (!buf) return false;
            buf[len] = 0;
            p_ = buf;
            end_ = buf + len;
            n_ = 0;
            err_ = false;
            dummy_ = Node{};
            const int root = Value(0);
            return !err_ && root != kNoNode && nodes_[root].type == Kind::Object;
        }

        int Root() const noexcept { return n_ > 0 ? 0 : kNoNode; }

        int Get(int node, const char* key) const noexcept
        {
            if (!key || node < 0 || node >= NodeMax || nodes_[node].type != Kind::Object)
                return kNoNode;
            const std::string_view want(key);
            for (int k = nodes_[node].first; k != kNoNode; k = nodes_[k].next)
                if (nodes_[k].key == want) return k;
            return kNoNode;
        }

        int At(int node, int idx) const noexcept
        {
            if (idx < 0 || node < 0 || node >= NodeMax || nodes_[node].type != Kind::Array)
                return kNoNode;
            int k = nodes_[node].first;
            while (k != kNoNode && idx-- > 0) k = nodes_[k].next;
            return k;
        }

        Kind Type(int node) const noexcept
        {
            return node >= 0 && node < NodeMax ? nodes_[node].type : Kind::Null;
        }

        std::string_view Text(int node) const noexcept
        {
            return Type(node) == Kind::String ? nodes_[node].text : std::string_view{};
        }

        double Number(int node) const noexcept
        {
            return Type(node) == Kind::Number || Type(node) == Kind::Bool
                ? nodes_[node].num : 0;
        }

        bool Truthy(int node) const noexcept
        {
            const Kind t = Type(node);
            return (t == Kind::Number || t == Kind::Bool) && nodes_[node].num != 0;
        }

    private:
        std::array<Node, NodeMax + 1> nodes_{};
        Node     dummy_{};
        char*    p_ = nullptr;
        char*    end_ = nullptr;
        int      n_ = 0;
        bool     err_ = false;

        int New(Kind type) noexcept
        {
            if (n_ >= NodeMax || err_) {
                err_ = true;
                dummy_ = Node{};
                dummy_.type = Kind::Null;
                return NodeMax;
            }
            Node& v = nodes_[n_];
            v = Node{};
            v.type = type;
            return n_++;
        }

        void Ws() noexcept
        {
            while (p_ < end_ && (*p_ == ' ' || *p_ == '\t' || *p_ == '\r' || *p_ == '\n'))
                ++p_;
        }

        std::string_view Str() noexcept
        {
            if (p_ >= end_ || *p_ != '"') { err_ = true; return {}; }
            char* const start = ++p_;
            char* w = start;
            while (p_ < end_ && *p_ != '"') {
                if (*p_ != '\\') { *w++ = *p_++; continue; }
                if (++p_ >= end_) { err_ = true; break; }
                const char c = *p_++;
                uint32_t cp = static_cast<unsigned char>(c);
                switch (c) {
                case 'n': cp = '\n'; break;
                case 't': cp = '\t'; break;
                case 'r': cp = '\r'; break;
                case 'b': cp = '\b'; break;
                case 'f': cp = '\f'; break;
                case 'u': {
                    const char* q = p_;
                    if (!UnicodeEscape(q, end_, cp)) {
                        err_ = true;
                        cp = engine::utf16::kReplacement;
                    }
                    p_ = const_cast<char*>(q);
                    break;
                }
                default: break;
                }
                char b[4];
                const size_t l = engine::utf16::Utf8Encode(cp, b);
                for (size_t i = 0; i < l; ++i) *w++ = b[i];
            }
            if (p_ >= end_ || *p_ != '"') err_ = true;
            else ++p_;
            *w = 0;
            return std::string_view(start, static_cast<size_t>(w - start));
        }

        int Value(int depth) noexcept
        {
            Ws();
            if (depth > DepthMax || err_ || p_ >= end_) {
                err_ = true;
                return New(Kind::Null);
            }
            if (*p_ == '{' || *p_ == '[') {
                const bool obj = *p_ == '{';
                const char close = obj ? '}' : ']';
                const int o = New(obj ? Kind::Object : Kind::Array);
                int last = kNoNode;
                ++p_;
                Ws();
                if (p_ < end_ && *p_ == close) { ++p_; return o; }
                for (;;) {
                    std::string_view key;
                    Ws();
                    if (obj) {
                        key = Str();
                        Ws();
                        if (p_ >= end_ || *p_ != ':') { err_ = true; break; }
                        ++p_;
                    }
                    const int v = Value(depth + 1);
                    if (v >= 0 && v < NodeMax) nodes_[v].key = key;
                    if (last == kNoNode) {
                        if (o < NodeMax) nodes_[o].first = v;
                    } else if (last < NodeMax) {
                        nodes_[last].next = v;
                    }
                    last = v;
                    Ws();
                    if (err_) break;
                    if (p_ < end_ && *p_ == ',') { ++p_; continue; }
                    if (p_ < end_ && *p_ == close) { ++p_; break; }
                    err_ = true;
                    break;
                }
                return o;
            }
            if (*p_ == '"') {
                const int v = New(Kind::String);
                if (v < NodeMax) nodes_[v].text = Str();
                return v;
            }
            if (end_ - p_ >= 4 && !std::memcmp(p_, "true", 4)) {
                p_ += 4;
                const int v = New(Kind::Bool);
                if (v < NodeMax) nodes_[v].num = 1;
                return v;
            }
            if (end_ - p_ >= 5 && !std::memcmp(p_, "false", 5)) {
                p_ += 5;
                return New(Kind::Bool);
            }
            if (end_ - p_ >= 4 && !std::memcmp(p_, "null", 4)) {
                p_ += 4;
                return New(Kind::Null);
            }
            if (*p_ == '-' || (*p_ >= '0' && *p_ <= '9')) {
                char* e = nullptr;
                const double d = std::strtod(p_, &e);
                if (e == p_ || e > end_) { err_ = true; return New(Kind::Null); }
                p_ = e;
                const int v = New(Kind::Number);
                if (v < NodeMax) nodes_[v].num = d;
                return v;
            }
            err_ = true;
            return New(Kind::Null);
        }
    };

} // namespace engine::json
