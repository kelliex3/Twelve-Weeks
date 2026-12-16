#pragma once

// The daemon 0xD9 party / lobby reply parsing (pchat / achat / mute), with its
// bounded JSON reader.

#include "chat-common.hpp"
#include "chat-text.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace net::chat::core {

    // ---- daemon 0xD9 party / lobby reply parsing ------------------------------------
    struct PartyLine {
        int  id = 0, me = 0, age = 0;
        char name[40]{};
        char text[kLineBytes]{};
    };

    struct PartyReply {
        bool ok = false, has = false;
        int  last = 0, lk = 0, n = 0;
        char err[16]{};
        PartyLine lines[kMaxLines]{};
        // "achat": the admin lines of our match, same shape as pchat, separate id
        // counter (Twelve-Weeks-Main 5c1f540 social.py S_ACHAT); `adminHas` = the
        // reply had an "achat" key at all (an older server has none).
        bool adminHas = false;
        int  adminLast = 0, adminN = 0;
        PartyLine admin[kMaxLines]{};
        // server mute (5c1f540 social.py S_MUTE): `muteHas` = the reply had "mute";
        // `mute` 0 = not muted, -1 = for good, else seconds left; `why` = the admin
        // site's mute reason (120 chars). Voice bans reach net::voice::VbanSet; the server's
        // voice-banned name list (`vban`/`vbn`) is not yet parsed here.
        bool muteHas = false;
        int  mute = 0;
        char why[256]{};
    };

    namespace detail {

        // A bounded JSON reader, the same shape as friends-state.cpp's FjT port. Unknown
        // keys are skipped so a newer daemon cannot break an older client.
        struct Json {
            const char* p;
            const char* e;
            bool bad = false;

            void Ws()
            {
                while (p < e && (*p == ' ' || *p == '\n' || *p == '\t' || *p == '\r')) ++p;
            }
            bool Eat(char c)
            {
                Ws();
                if (p < e && *p == c) { ++p; return true; }
                return false;
            }
            static void Put(char* o, size_t n, size_t* k, unsigned cp)
            {
                if (!o || !k || *k >= n) return;
                unsigned char b[4];
                size_t l = 0;
                if (cp < 0x80) b[l++] = static_cast<unsigned char>(cp);
                else if (cp < 0x800) {
                    b[l++] = static_cast<unsigned char>(0xC0 | (cp >> 6));
                    b[l++] = static_cast<unsigned char>(0x80 | (cp & 63));
                } else {
                    b[l++] = static_cast<unsigned char>(0xE0 | (cp >> 12));
                    b[l++] = static_cast<unsigned char>(0x80 | ((cp >> 6) & 63));
                    b[l++] = static_cast<unsigned char>(0x80 | (cp & 63));
                }
                if (*k + l >= n) return;
                std::memcpy(o + *k, b, l);
                *k += l;
            }
            bool Str(char* out, size_t n)
            {
                size_t k = 0;
                if (out && n) out[0] = 0;
                Ws();
                if (p >= e || *p != '"') { bad = true; return false; }
                ++p;
                while (p < e && *p != '"') {
                    unsigned cp = static_cast<unsigned char>(*p++);
                    if (cp == '\\' && p < e) {
                        const char c = *p++;
                        if (c == 'n') cp = '\n';
                        else if (c == 't') cp = '\t';
                        else if (c == 'u' && e - p >= 4) {
                            char h[5] = { p[0], p[1], p[2], p[3], 0 };
                            cp = static_cast<unsigned>(std::strtoul(h, nullptr, 16));
                            p += 4;
                            if (cp >= 0xD800 && cp < 0xE000) cp = '?';
                        } else cp = static_cast<unsigned char>(c);
                        if (out) Put(out, n, &k, cp);
                        continue;
                    }
                    if (out && k + 1 < n) out[k++] = static_cast<char>(cp);
                }
                if (p < e) ++p;
                else bad = true;
                if (out && n) {
                    out[k] = 0;
                    size_t q = k;
                    while (q > 0 && (static_cast<unsigned char>(out[q - 1]) & 0xC0) == 0x80) --q;
                    if (q > 0) {
                        const unsigned char lead = static_cast<unsigned char>(out[q - 1]);
                        const size_t need = lead >= 0xF0 ? 4 : lead >= 0xE0 ? 3
                            : lead >= 0xC0 ? 2 : 1;
                        if (k - (q - 1) < need) out[q - 1] = 0;
                    }
                }
                return true;
            }
            int Int()
            {
                Ws();
                if (p >= e) { bad = true; return 0; }
                const size_t rem = static_cast<size_t>(e - p);
                if (rem >= 4 && !std::strncmp(p, "true", 4))  { p += 4; return 1; }
                if (rem >= 5 && !std::strncmp(p, "false", 5)) { p += 5; return 0; }
                if (rem >= 4 && !std::strncmp(p, "null", 4))  { p += 4; return 0; }
                const char* q = p;
                bool neg = false;
                if (q < e && (*q == '-' || *q == '+')) { neg = *q == '-'; ++q; }
                long v = 0;
                bool digit = false;
                while (q < e && *q >= '0' && *q <= '9') {
                    v = v * 10 + (*q - '0');
                    ++q;
                    digit = true;
                }
                if (!digit) { bad = true; return 0; }
                p = q;
                if (p < e && (*p == '.' || *p == 'e' || *p == 'E'))
                    while (p < e && std::strchr("0123456789.eE+-", *p)) ++p;
                return static_cast<int>(neg ? -v : v);
            }
            void Skip(int depth = 0)
            {
                if (depth > 32) { bad = true; return; }
                Ws();
                if (p >= e) { bad = true; return; }
                if (*p == '"') { Str(nullptr, 0); return; }
                if (*p == '{' || *p == '[') {
                    const char open = *p, close = open == '{' ? '}' : ']';
                    ++p;
                    for (;;) {
                        Ws();
                        if (p >= e) { bad = true; return; }
                        if (*p == close) { ++p; return; }
                        if (*p == ',') { ++p; continue; }
                        if (open == '{') {
                            Str(nullptr, 0);
                            if (!Eat(':')) { bad = true; return; }
                        }
                        Skip(depth + 1);
                        if (bad) return;
                    }
                }
                Int();
            }
            bool Key(char* key, size_t n)
            {
                Ws();
                if (p < e && *p == ',') { ++p; Ws(); }
                if (p >= e) { bad = true; return false; }
                if (*p == '}') { ++p; return false; }
                if (!Str(key, n) || !Eat(':')) { bad = true; return false; }
                return true;
            }
            bool More()
            {
                Ws();
                if (p < e && *p == ',') { ++p; Ws(); }
                if (p >= e) { bad = true; return false; }
                if (*p == ']') { ++p; return false; }
                return true;
            }
        };

    } // namespace detail

    inline bool ParsePartyReply(PartyReply& d, const char* text, size_t len)
    {
        d = PartyReply{};
        if (!text) return false;
        detail::Json j{ text, text + len, false };
        if (!j.Eat('{')) return false;
        char key[16];
        while (j.Key(key, sizeof key)) {
            if (!std::strcmp(key, "ok")) d.ok = j.Int() != 0;
            else if (!std::strcmp(key, "lk")) d.lk = j.Int();
            else if (!std::strcmp(key, "mute")) { d.mute = j.Int(); d.muteHas = true; }
            else if (!std::strcmp(key, "why")) {
                char w[400];
                j.Str(w, sizeof w);
                Clean(w, std::strlen(w), d.why, sizeof d.why, 120);   // (the admin site's mute reason, 120 chars)
            }
            else if (!std::strcmp(key, "err")) j.Str(d.err, sizeof d.err);
            else if (!std::strcmp(key, "pchat") || !std::strcmp(key, "achat")) {
                const bool ac = key[0] == 'a';   // same shape; the admin block fills admin / adminN / adminLast
                char k2[16];
                if (!j.Eat('{')) { j.bad = true; break; }
                if (ac) d.adminHas = true; else d.has = true;
                int& outN = ac ? d.adminN : d.n;
                PartyLine* out = ac ? d.admin : d.lines;
                int& outLast = ac ? d.adminLast : d.last;
                while (j.Key(k2, sizeof k2)) {
                    if (!std::strcmp(k2, "last")) outLast = j.Int();
                    else if (!std::strcmp(k2, "lines")) {
                        if (!j.Eat('[')) { j.bad = true; break; }
                        while (j.More()) {
                            PartyLine line;
                            char k3[16], raw[kLineBytes];
                            raw[0] = 0;
                            if (!j.Eat('{')) { j.bad = true; break; }
                            while (j.Key(k3, sizeof k3)) {
                                if (!std::strcmp(k3, "id")) line.id = j.Int();
                                else if (!std::strcmp(k3, "me")) line.me = j.Int();
                                else if (!std::strcmp(k3, "age")) line.age = j.Int();
                                else if (!std::strcmp(k3, "name")) {
                                    char name[64];
                                    j.Str(name, sizeof name);
                                    Clean(name, std::strlen(name), line.name,
                                        sizeof line.name, 24);
                                } else if (!std::strcmp(k3, "t")) j.Str(raw, sizeof raw);
                                else j.Skip();
                                if (j.bad) break;
                            }
                            Clean(raw, std::strlen(raw), line.text, sizeof line.text,
                                static_cast<int>(kMaxChars));
                            if (line.text[0] && static_cast<size_t>(outN) < kMaxLines)
                                out[outN++] = line;
                            if (j.bad) break;
                        }
                    } else j.Skip();
                    if (j.bad) break;
                }
            } else j.Skip();
            if (j.bad) return false;
        }
        return !j.bad;
    }


} // namespace net::chat::core
