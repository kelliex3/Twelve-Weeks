#pragma once

// Launcher loadout JSON: parser, export rows and import picks.
// Part of gearup13-core.hpp; include that umbrella header, not this file directly.

namespace net::ui::gearup13::core {

    // ---- launcher rev supersession (ext loadjson.c lj_state_load / lj_user_edit) --
    // The launcher's rev and the applied rev are unix-ms integers. Only a root
    // key counts: a `"launcher_rev"` value must never be read as `"rev"` (and
    // the ext's raw fallback reads the same literal from a truncated file).
    inline int64_t JsonNumberAfterKey(std::string_view s,
                                      std::string_view quotedKey) noexcept
    {
        if (quotedKey.empty()) return 0;
        std::size_t from = 0;
        for (;;) {
            const std::size_t at = s.find(quotedKey, from);
            if (at == std::string_view::npos) return 0;
            const bool boundary = at == 0 || s[at - 1] == '{' || s[at - 1] == ','
                || s[at - 1] == ' ' || s[at - 1] == '\t'
                || s[at - 1] == '\r' || s[at - 1] == '\n';
            if (boundary) {
                std::size_t p = at + quotedKey.size();
                while (p < s.size() && (s[p] == ' ' || s[p] == '\t'
                    || s[p] == '\r' || s[p] == '\n')) ++p;
                if (p < s.size() && s[p] == ':') {
                    ++p;
                    while (p < s.size() && (s[p] == ' ' || s[p] == '\t'
                        || s[p] == '\r' || s[p] == '\n')) ++p;
                    bool neg = false;
                    if (p < s.size() && (s[p] == '-' || s[p] == '+')) {
                        neg = s[p] == '-';
                        ++p;
                    }
                    const std::size_t first = p;
                    uint64_t v = 0;
                    uint64_t over = 0;
                    const uint64_t max = static_cast<uint64_t>(
                        std::numeric_limits<int64_t>::max());
                    while (p < s.size() && s[p] >= '0' && s[p] <= '9') {
                        const uint64_t d = static_cast<uint64_t>(s[p] - '0');
                        if (v > (max - d) / 10) over = 1;
                        else v = v * 10 + d;
                        ++p;
                    }
                    // A negative rev never supersedes the default applied 0,
                    // so it is folded into "no rev" exactly like ext strtoll.
                    if (p > first && !over && !neg)
                        return v > max ? 0 : static_cast<int64_t>(v);
                }
            }
            from = at + 1;
        }
    }
    inline int64_t LauncherFileRev(std::string_view s) noexcept
    {
        return JsonNumberAfterKey(s, "\"rev\"");
    }
    inline int64_t AppliedLauncherRev(std::string_view s) noexcept
    {
        return JsonNumberAfterKey(s, "\"launcher_rev\"");
    }
    // A player edit makes a still-unapplied launcher file older than the game:
    // its rev counts as applied, so it cannot overwrite the newer in-game edit.
    inline bool SupersedeLauncher(int64_t applied, int64_t fileRev) noexcept
    {
        return fileRev > applied;
    }

    // ---- loadjson.c file format (ext loadjson.c) -------------------------------
    // The game-owned t2r-loadout.json and the launcher-owned
    // t2r-loadout-launcher.json share this shape. The reader is the ext's tiny
    // in-place JSON reader: 16 KB whole file, 640 nodes, depth 8, root object.
    inline constexpr size_t kLauncherFileMax   = 16384;
    inline constexpr size_t kLauncherBodyMax   = 8192;
    inline constexpr size_t kLauncherFileCap   = kLauncherBodyMax + 108;
    inline constexpr int    kJsonNodeMax       = 640;
    inline constexpr int    kJsonDepthMax      = 8;
    inline constexpr size_t kLauncherIdMax     = 70;
    inline constexpr char   kLauncherId[]     = "t2r-launcher";

    enum class JsonType : uint8_t { Null, Bool, Number, String, Array, Object };

    struct JsonNode {
        JsonType       type = JsonType::Null;
        double         num = 0;
        std::string_view text, key;
        int            first = -1;
        int            next = -1;
    };

    class JsonDoc {
    public:
        static constexpr int kNoNode = -1;

        // `buf` must have room for len + 1 bytes; the NUL is written here.
        bool Parse(char* buf, size_t len) noexcept
        {
            if (!buf || len > kLauncherFileMax) return false;
            buf[len] = 0;
            p_ = buf;
            end_ = buf + len;
            n_ = 0;
            err_ = false;
            dummy_ = JsonNode{};
            const int root = Value(0);
            return !err_ && root != kNoNode && nodes_[root].type == JsonType::Object;
        }
        int Root() const noexcept { return n_ > 0 ? 0 : kNoNode; }
        int Get(int node, const char* key) const noexcept
        {
            if (!key || node < 0 || node >= kJsonNodeMax
                || nodes_[node].type != JsonType::Object)
                return kNoNode;
            const std::string_view want(key);
            for (int k = nodes_[node].first; k != kNoNode; k = nodes_[k].next)
                if (nodes_[k].key == want) return k;
            return kNoNode;
        }
        int At(int node, int idx) const noexcept
        {
            if (idx < 0 || node < 0 || node >= kJsonNodeMax
                || nodes_[node].type != JsonType::Array)
                return kNoNode;
            int k = nodes_[node].first;
            while (k != kNoNode && idx-- > 0) k = nodes_[k].next;
            return k;
        }
        JsonType Type(int node) const noexcept
        {
            return node >= 0 && node < kJsonNodeMax ? nodes_[node].type : JsonType::Null;
        }
        std::string_view Text(int node) const noexcept
        {
            return Type(node) == JsonType::String ? nodes_[node].text : std::string_view{};
        }
        double Number(int node) const noexcept
        {
            return Type(node) == JsonType::Number || Type(node) == JsonType::Bool
                ? nodes_[node].num : 0;
        }
        bool Truthy(int node) const noexcept
        {
            const JsonType t = Type(node);
            return (t == JsonType::Number || t == JsonType::Bool) && nodes_[node].num != 0;
        }

    private:
        JsonNode nodes_[kJsonNodeMax + 1]{};
        JsonNode dummy_{};
        char*    p_ = nullptr;
        char*    end_ = nullptr;
        int      n_ = 0;
        bool     err_ = false;

        int New(JsonType type) noexcept
        {
            if (n_ >= kJsonNodeMax || err_) {
                err_ = true;
                dummy_ = JsonNode{};
                dummy_.type = JsonType::Null;
                return kJsonNodeMax;
            }
            JsonNode& v = nodes_[n_];
            v = JsonNode{};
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
            char* start = ++p_;
            char* w = start;
            while (p_ < end_ && *p_ != '"') {
                if (*p_ == '\\') {
                    if (++p_ >= end_) { err_ = true; break; }
                    switch (*p_) {
                    case 'n': *w++ = '\n'; break;
                    case 't': *w++ = '\t'; break;
                    case 'r': *w++ = '\r'; break;
                    case 'u':
                        *w++ = '?';
                        for (int i = 0; i < 4 && p_ + 1 < end_ && p_[1] != '"'; ++i) ++p_;
                        break;
                    default: *w++ = *p_; break;
                    }
                    ++p_;
                } else *w++ = *p_++;
            }
            if (p_ >= end_ || *p_ != '"') {
                err_ = true;
                *w = 0;
                return std::string_view(start, static_cast<size_t>(w - start));
            }
            *p_ = 0;
            ++p_;
            return std::string_view(start, static_cast<size_t>(w - start));
        }
        int Value(int depth) noexcept
        {
            Ws();
            if (depth > kJsonDepthMax || err_ || p_ >= end_) {
                err_ = true;
                return New(JsonType::Null);
            }
            if (*p_ == '{' || *p_ == '[') {
                const bool obj = *p_ == '{';
                const char close = obj ? '}' : ']';
                const int o = New(obj ? JsonType::Object : JsonType::Array);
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
                    if (v >= 0 && v < kJsonNodeMax) nodes_[v].key = key;
                    if (last == kNoNode) {
                        if (o < kJsonNodeMax) nodes_[o].first = v;
                    } else if (last < kJsonNodeMax) nodes_[last].next = v;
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
                const int v = New(JsonType::String);
                if (v < kJsonNodeMax) nodes_[v].text = Str();
                return v;
            }
            if (end_ - p_ >= 4 && !std::memcmp(p_, "true", 4)) {
                p_ += 4;
                const int v = New(JsonType::Bool);
                if (v < kJsonNodeMax) nodes_[v].num = 1;
                return v;
            }
            if (end_ - p_ >= 5 && !std::memcmp(p_, "false", 5)) {
                p_ += 5;
                return New(JsonType::Bool);
            }
            if (end_ - p_ >= 4 && !std::memcmp(p_, "null", 4)) {
                p_ += 4;
                return New(JsonType::Null);
            }
            if (*p_ == '-' || (*p_ >= '0' && *p_ <= '9')) {
                char* e = nullptr;
                const double d = std::strtod(p_, &e);
                if (e == p_ || e > end_) { err_ = true; return New(JsonType::Null); }
                p_ = e;
                const int v = New(JsonType::Number);
                if (v < kJsonNodeMax) nodes_[v].num = d;
                return v;
            }
            err_ = true;
            return New(JsonType::Null);
        }
    };

    inline int64_t JsonInt(const JsonDoc& doc, int node) noexcept
    {
        if (doc.Type(node) != JsonType::Number && doc.Type(node) != JsonType::Bool)
            return 0;
        const double d = doc.Number(node);
        if (!std::isfinite(d) || d < -9223372036854775808.0
            || d >= 9223372036854775808.0)
            return 0;
        return static_cast<int64_t>(d);
    }
    inline int64_t LauncherFileRev(const JsonDoc& doc) noexcept
    {
        return JsonInt(doc, doc.Get(doc.Root(), "rev"));
    }
    inline int64_t AppliedLauncherRev(const JsonDoc& doc) noexcept
    {
        return JsonInt(doc, doc.Get(doc.Root(), "launcher_rev"));
    }

    inline size_t JsonAppend(char* b, size_t cap, size_t o,
                             const char* s, size_t len) noexcept
    {
        if (!s || o >= cap) return o + len;
        const size_t room = cap - o;
        std::memcpy(b + o, s, len < room ? len : room);
        return o + len;
    }
    inline size_t JsonAppend(char* b, size_t cap, size_t o, const char* s) noexcept
    {
        if (!s) return o;
        return JsonAppend(b, cap, o, s, std::strlen(s));
    }
    inline size_t JsonAppendFmt(char* b, size_t cap, size_t o,
                                const char* fmt, ...) noexcept
    {
        if (!fmt || o >= cap) return o;
        va_list ap;
        va_start(ap, fmt);
        va_list copy;
        va_copy(copy, ap);
        const int need = std::vsnprintf(nullptr, 0, fmt, copy);
        va_end(copy);
        if (need > 0) std::vsnprintf(b + o, cap - o, fmt, ap);
        va_end(ap);
        return o + (need > 0 ? static_cast<size_t>(need) : 0);
    }
    inline bool JsonStringSafe(const char* s) noexcept
    {
        if (!s) return false;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(s); *p; ++p)
            if (*p == '"' || *p == '\\' || *p < 0x20) return false;
        return true;
    }
    inline size_t JsonAppendString(char* b, size_t cap, size_t o,
                                   const char* s) noexcept
    {
        if (!JsonStringSafe(s)) return JsonAppend(b, cap, o, "null");
        o = JsonAppend(b, cap, o, "\"");
        o = JsonAppend(b, cap, o, s);
        return JsonAppend(b, cap, o, "\"");
    }

    // ext LJ_SK: the launcher writes the enum token, not the UI slug.
    inline const char* LauncherSkillToken(int id) noexcept
    {
        static const char* const tokens[kSkillCount] = {
            nullptr, "SK_ZOOM", "SK_EXPLO", "SK_REVIVER", "SK_BRAWLER", "SK_COVERT",
            "SK_EARS", "SK_STRAT", "SK_HAWK", "SK_CRAFTER", "SK_FAT", "SK_SHARP",
            "SK_MARATHON", "SK_COLLECTOR", "SK_EXEC", "SK_DMGMARK", "SK_GUNSLINGER",
            "SK_BOMB", "SK_SCAV", "SK_AWARE", "SK_FORT", "SK_AGILITY", "SK_LONEWOLF",
            "SK_SECOND", "SK_JACK", "SK_LUCKY", "SK_LETHAL", "SK_RIPOSTE", "SK_GRIP",
            "SK_BLADE", "SK_HEAVY", "SK_STEADY", "SK_FOOTWORK", "SK_BODYSHIELD"
        };
        return id > 0 && id < kSkillCount ? tokens[id] : nullptr;
    }
    inline int LauncherSkillId(std::string_view token) noexcept
    {
        for (int id = 1; id < kSkillCount; ++id) {
            const char* t = LauncherSkillToken(id);
            if (t && token == t) return id;
        }
        return 0;
    }

    struct LauncherExportWeapon { const char* id = nullptr; };
    struct LauncherExportRow {
        LauncherExportWeapon small, large, purch;
        uint64_t             skill[4] = {};
        int                  lp = 0;
        const char*          name = "";
    };
    struct LauncherActiveRef { bool custom = false; int index = 0; };

    inline size_t AppendLauncherWeapon(char* b, size_t cap, size_t o,
                                       const char* id) noexcept
    {
        if (!JsonStringSafe(id) || !*id) return JsonAppend(b, cap, o, "null");
        const size_t len = std::strlen(id);
        const bool supp = len > 5 && !std::memcmp(id + len - 5, "-supp", 5);
        o = JsonAppend(b, cap, o, "{\"id\":\"");
        o = JsonAppend(b, cap, o, id, supp ? len - 5 : len);
        return JsonAppendFmt(b, cap, o, "\",\"supp\":%d}", supp ? 1 : 0);
    }
    inline size_t AppendLauncherWeapon(char* b, size_t cap, size_t o,
                                       const char* id, size_t len) noexcept
    {
        if (!b || cap <= o) return o;
        if (len > cap - o - 1) len = cap - o - 1;
        char tmp[kLauncherFileMax];
        if (len >= sizeof tmp) len = sizeof tmp - 1;
        std::memcpy(tmp, id, len);
        tmp[len] = 0;
        return AppendLauncherWeapon(b, cap, o, tmp);
    }

    // The part of t2r-loadout.json that depends on the loadouts; compared to
    // skip duplicate writes, exactly like the ext's lj_body().
    inline size_t BuildLauncherBody(char* b, size_t cap,
                                    const LauncherExportRow* rows, int count,
                                    const LauncherActiveRef& active,
                                    const SkillDef defs[] = nullptr) noexcept
    {
        if (!b || !cap) return 0;
        size_t o = JsonAppendFmt(b, cap, 0,
            "\"active\":{\"kind\":\"%s\",\"i\":%d},\"custom\":[",
            active.custom ? "custom" : "class", active.index);
        for (int i = 0; rows && i < count && i < kCustomMax && o < cap; ++i) {
            const LauncherExportRow& r = rows[i];
            o = JsonAppend(b, cap, o, i ? ",{\"small\":" : "{\"small\":");
            o = AppendLauncherWeapon(b, cap, o, r.small.id);
            o = JsonAppend(b, cap, o, ",\"large\":");
            o = AppendLauncherWeapon(b, cap, o, r.large.id);
            o = JsonAppend(b, cap, o, ",\"purch\":");
            o = AppendLauncherWeapon(b, cap, o, r.purch.id);
            o = JsonAppend(b, cap, o, ",\"skills\":[");
            for (int j = 0; j < 4; ++j) {
                if (j) o = JsonAppend(b, cap, o, ",");
                const uint64_t v = SkillNorm(r.skill[j]);
                const int id = SkillId(v), lv = SkillLevel(v);
                const char* token = LauncherSkillToken(id);
                if (token && lv > 0 && (!defs || lv <= defs[id].nlv))
                    o = JsonAppendFmt(b, cap, o, "{\"id\":\"%s\",\"lv\":%d}", token, lv);
                else
                    o = JsonAppend(b, cap, o, "null");
            }
            o = JsonAppendFmt(b, cap, o, "],\"lp\":%d,\"name\":", r.lp);
            o = JsonAppendString(b, cap, o, r.name);
            o = JsonAppend(b, cap, o, "}");
        }
        return JsonAppend(b, cap, o, "]");
    }
    inline size_t BuildLauncherFile(char* b, size_t cap, int64_t rev,
                                    int64_t applied, const char* body) noexcept
    {
        if (!b || !cap) return 0;
        return static_cast<size_t>(std::snprintf(b, cap,
            "{\"format\":1,\"rev\":%lld,\"launcher_rev\":%lld,%s}\n",
            static_cast<long long>(rev), static_cast<long long>(applied),
            body ? body : ""));
    }

    // ---- import decisions (lj_pick_w / lj_pick_sk / lj_import gates) ------------
    enum class LauncherWeaponChoice : uint8_t { Keep, None, Spec };
    struct LauncherWeaponPick {
        LauncherWeaponChoice choice = LauncherWeaponChoice::Keep;
        std::string_view     id;
        char                 spec[kLauncherIdMax + 8] = {};
    };
    inline LauncherWeaponPick LauncherWeaponPickFromJson(const JsonDoc& doc,
                                                         int node,
                                                         bool allowNone) noexcept
    {
        LauncherWeaponPick out;
        if (doc.Type(node) == JsonType::Null) {
            if (allowNone) out.choice = LauncherWeaponChoice::None;
            return out;
        }
        std::string_view id;
        bool supp = false;
        if (doc.Type(node) == JsonType::String) id = doc.Text(node);
        else if (doc.Type(node) == JsonType::Object) {
            id = doc.Text(doc.Get(node, "id"));
            supp = doc.Truthy(doc.Get(node, "supp"));
        }
        if (id.empty() || id.size() > kLauncherIdMax) return out;
        out.id = id;
        const size_t len = id.size() + (supp ? 5 : 0);
        if (len >= sizeof out.spec) return out;
        std::memcpy(out.spec, id.data(), id.size());
        if (supp) std::memcpy(out.spec + id.size(), "-supp", 5);
        out.spec[len] = 0;
        out.choice = LauncherWeaponChoice::Spec;
        return out;
    }
    inline bool LauncherIsNotForSale(const LauncherWeaponPick& pick) noexcept
    {
        return pick.choice == LauncherWeaponChoice::Spec && pick.id == kLauncherId;
    }

    enum class LauncherSkillChoice : uint8_t { Keep, Clear, Value };
    struct LauncherSkillPick {
        LauncherSkillChoice choice = LauncherSkillChoice::Keep;
        int                 id = 0;
        int                 lv = 0;
    };
    inline LauncherSkillPick LauncherSkillPickFromJson(const JsonDoc& doc,
        int node, uint32_t& used, const SkillDef defs[]) noexcept
    {
        LauncherSkillPick out;
        if (doc.Type(node) == JsonType::Null) { out.choice = LauncherSkillChoice::Clear; return out; }
        if (doc.Type(node) != JsonType::Object) return out;
        const int id = LauncherSkillId(doc.Text(doc.Get(node, "id")));
        const int lv = static_cast<int>(JsonInt(doc, doc.Get(node, "lv")));
        if (!id || !defs || lv < 1 || lv > defs[id].nlv) return out;
        if (used & (1u << id)) { out.choice = LauncherSkillChoice::Clear; return out; }
        used |= 1u << id;
        out.choice = LauncherSkillChoice::Value;
        out.id = id;
        out.lv = lv;
        return out;
    }

    struct LauncherActivePick {
        bool valid = false;
        bool custom = false;
        int  index = 0;
    };
    inline LauncherActivePick LauncherActiveFromJson(const JsonDoc& doc,
                                                     int customCount,
                                                     int classCount) noexcept
    {
        LauncherActivePick out;
        const int ac = doc.Get(doc.Root(), "active");
        const std::string_view kind = doc.Text(doc.Get(ac, "kind"));
        const int idx = static_cast<int>(JsonInt(doc, doc.Get(ac, "i")));
        if (kind == "custom" && idx >= 0 && idx < customCount) {
            out.valid = true; out.custom = true; out.index = idx;
        } else if (kind == "class" && idx >= 0 && idx < classCount) {
            out.valid = true; out.index = idx;
        }
        return out;
    }
    inline bool LauncherGateOpen(bool pageOpen, bool inMatch,
                                 bool pending, bool snapshot) noexcept
    {
        if (pageOpen) return false;
        return inMatch || (!pending && !snapshot);
    }
    struct LauncherStamp { uint64_t time = 0; uint32_t size = 0; bool seen = false; };
    inline bool LauncherStampChanged(const LauncherStamp& s, uint64_t time,
                                     uint32_t size) noexcept
    {
        return !s.seen || s.time != time || s.size != size;
    }
    inline void LauncherNoteStamp(LauncherStamp& s, uint64_t time,
                                  uint32_t size) noexcept
    {
        s.time = time; s.size = size; s.seen = true;
    }

} // namespace net::ui::gearup13::core
