#pragma once

// The pure text rules of the chat: UTF-8, the key dedupe and the slur filter.
// No game headers, no Windows (part of chat-core.hpp's standalone core).

#include "chat-common.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace net::chat::core {

    // One UTF-8 character at s (n bytes left) -> code point. *len is its byte count;
    // a broken sequence is one byte rendered as U+FFFD.
    inline uint32_t Utf8Next(const unsigned char* s, size_t n, int* len)
    {
        if (!s || n == 0 || !len) {
            if (len) *len = 0;
            return 0xFFFD;
        }
        uint32_t c = s[0];
        int l = c < 0x80 ? 1 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 0;
        if (!l || static_cast<size_t>(l) > n) {
            *len = 1;
            return 0xFFFD;
        }
        if (l == 1) {
            *len = 1;
            return c;
        }
        c &= static_cast<uint32_t>(0x3F >> (l - 1));
        for (int i = 1; i < l; i++) {
            if ((s[i] & 0xC0) != 0x80) {
                *len = 1;
                return 0xFFFD;
            }
            c = (c << 6) | static_cast<uint32_t>(s[i] & 0x3F);
        }
        *len = l;
        return c;
    }

    inline bool PutUtf8(char* out, size_t cap, size_t* at, uint32_t cp)
    {
        if (!out || !at || *at >= cap) return false;
        unsigned char b[4];
        size_t n = 0;
        if (cp < 0x80) {
            b[n++] = static_cast<unsigned char>(cp);
        } else if (cp < 0x800) {
            b[n++] = static_cast<unsigned char>(0xC0 | (cp >> 6));
            b[n++] = static_cast<unsigned char>(0x80 | (cp & 63));
        } else {
            b[n++] = static_cast<unsigned char>(0xE0 | (cp >> 12));
            b[n++] = static_cast<unsigned char>(0x80 | ((cp >> 6) & 63));
            b[n++] = static_cast<unsigned char>(0x80 | (cp & 63));
        }
        if (*at + n >= cap) return false;   // leave room for the NUL
        std::memcpy(out + *at, b, n);
        *at += n;
        return true;
    }

    inline bool Drawable(uint32_t cp)
    {
        return cp >= 0x20 && cp < 0x250 && cp != 0x7F
            && !(cp >= 0x80 && cp < 0xA0)
            && cp != '<' && cp != '>' && cp != '|';
    }

    // Cyrillic / Greek letters that look like a Latin one -> that letter (slurs.py _LOOK,
    // upper case too); 0 = none. Twelve-Weeks-Main 5c1f540 chat.h ch_look.
    inline uint32_t Look(uint32_t cp)
    {
        static const uint16_t kTable[][2] = {
            {0x430, 'a'}, {0x435, 'e'}, {0x43E, 'o'}, {0x456, 'i'}, {0x441, 'c'}, {0x440, 'p'}, {0x445, 'x'}, {0x443, 'y'}, {0x43A, 'k'}, {0x43D, 'h'}, {0x433, 'r'},
            {0x438, 'u'}, {0x432, 'b'}, {0x442, 't'}, {0x43C, 'm'}, {0x3B1, 'a'}, {0x3B5, 'e'}, {0x3BF, 'o'}, {0x3B9, 'i'}, {0x3BA, 'k'}, {0x3BD, 'v'}, {0x3C1, 'p'},
            {0x3C4, 't'}, {0x3C5, 'u'}, {0x410, 'A'}, {0x415, 'E'}, {0x41E, 'O'}, {0x406, 'I'}, {0x421, 'C'}, {0x420, 'P'}, {0x425, 'X'}, {0x423, 'Y'}, {0x41A, 'K'},
            {0x41D, 'H'}, {0x412, 'B'}, {0x422, 'T'}, {0x41C, 'M'}, {0x391, 'A'}, {0x395, 'E'}, {0x39F, 'O'}, {0x399, 'I'}, {0x39A, 'K'}, {0x39D, 'N'}, {0x3A1, 'P'},
            {0x3A4, 'T'}, {0x3A5, 'Y'}, {0x392, 'B'}, {0x397, 'H'}, {0x3A7, 'X'}, {0x39C, 'M'}, {0x396, 'Z'}
        };
        for (const auto& e : kTable)
            if (e[0] == cp) return e[1];
        return 0;
    }

    inline bool Lat(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

    // The rest of a word (up to a space) has a Latin letter.
    inline bool HasLat(const unsigned char* p, size_t n)
    {
        for (size_t i = 0; i < n && p[i] && p[i] != ' ' && p[i] != '\t' && p[i] != '\n' && p[i] != '\r'; i++)
            if (Lat(p[i])) return true;
        return false;
    }

    // Copy only drawable characters into out: no controls or markup, collapsed spaces,
    // trimmed, at most maxc characters. Returns the number of characters kept.
    // A Cyrillic / Greek look-alike inside a word that also has Latin letters becomes
    // its Latin twin ("сhink" reads "chink" to the slur filter); a word in those
    // scripts alone is still dropped, as before (chat.h ch_clean, 5c1f540).
    inline int Clean(const char* in, size_t n, char* out, size_t cap, int maxc)
    {
        if (!out || cap == 0) return 0;
        out[0] = 0;
        if (!in || maxc <= 0) return 0;
        size_t k = 0;
        int kept = 0, space = 0, wlat = 0;
        const unsigned char* s = reinterpret_cast<const unsigned char*>(in);
        while (n && *s) {
            int l = 0;
            uint32_t cp = Utf8Next(s, n, &l);
            if (l <= 0) break;
            s += l;
            n -= static_cast<size_t>(l);
            if (cp == '\t' || cp == '\n' || cp == '\r') cp = ' ';
            if (cp == 0x2018 || cp == 0x2019) cp = '\'';
            else if (cp == 0x201C || cp == 0x201D) cp = '"';
            else if (cp == 0x2013 || cp == 0x2014) cp = '-';
            if (cp == ' ') wlat = 0;
            else if (cp < 0x80 && Lat(static_cast<int>(cp))) wlat = 1;
            else if (cp >= 0x370) {
                const uint32_t m = Look(cp);
                if (m && (wlat || HasLat(s, n))) { cp = m; wlat = 1; }
            }
            if (!Drawable(cp)) continue;
            if (cp == ' ') {
                space = kept > 0;
                continue;
            }
            if (kept >= maxc) break;
            if (space) {
                if (kept + 1 >= maxc || !PutUtf8(out, cap, &k, ' ')) {
                    out[k] = 0;
                    return kept;
                }
                kept++;
                space = 0;
            }
            if (!PutUtf8(out, cap, &k, cp)) break;
            kept++;
        }
        out[k] = 0;
        return kept;
    }

    // ---- ktdedupe.h key dedupe (Twelve-Weeks-Main 5c1f540, pure logic) ---------------
    // One physical key = one character in the chat line / rename box. Two producers
    // push keys (native engine::text_input: the WH_KEYBOARD_LL hook thread and the
    // raw-input gate; the ext's gearup13 kt_push). On Windows a key the hook ate
    // never reaches raw input; under Wine / Proton both see it ("HHeelloo cchhaatt").
    // Shared per-vk record: each producer counts its pushes and stamps the time; a
    // producer whose count is behind the other's, with the other's last push
    // < kKtWinMs old, is looking at the same key event: drop it. Stale unmatched
    // counts are cleared at the next push. Native note: engine::text_input already
    // eats a hooked key from raw input itself, so no producer in chat calls KtDrop;
    // the pure rule is ported for parity and tested standalone.
    constexpr uint64_t kKtWinMs = 250;   // the raw gate runs once a frame; held-key repeats pair by count, not by time
    struct KtDedupe {
        uint32_t n[2][256]{};
        uint64_t t[2][256]{};
        // 1 = a duplicate of what the other producer pushed: do not push; `src` 0 = hook, 1 = raw input
        bool Drop(int src, int vk, uint64_t now)
        {
            const int o = src ^ 1;
            vk &= 255;
            if (n[o][vk] > n[src][vk] && now - t[o][vk] < kKtWinMs) { n[src][vk]++; return true; }
            if (n[o][vk] > n[src][vk]) n[o][vk] = n[src][vk];   // the other's push was never seen here: forget it
            n[src][vk]++;
            t[src][vk] = now;
            return false;
        }
    };

    // ---- slur filter (Twelve-Weeks-Main 5c1f540 chat.h; same rules as slurs.py) -------
    // How a line is read:
    //   1. Every character is read as a letter or as nothing: upper case lowered, Latin
    //      accents dropped (NFKD base letter, kLat), look-alike digits / symbols read as
    //      letters (0 o, 1 i, 3 e, 4 a, 5 s, 7 t, 8 b, 9 g, @ a, $ s, ! i, | i, + t;
    //      a '!' at a word's edge is punctuation). A word is the run between spaces;
    //      inside it every non-letter is dropped ("n.i.g.g.e.r" is one word).
    //      Cyrillic / Greek look-alikes in a word with Latin letters are already Latin
    //      here (Clean).
    //   2. A run of single-letter words is joined, and glued to the word before / after;
    //      every pair of neighbouring words is also tried joined ("nig ger"), against
    //      the long anywhere-patterns at the start only.
    //   3. Each word is matched as typed (whole words) and with repeated letters made
    //      one ("niiigggaaa" -> "niga", "faggot" -> "fagot").
    //   A word on the allow list (Niger, snigger, niggle, ...) never matches; short
    //   patterns only match whole words, so "spice", "skiing" and "raccoon" stay.
    // The words that matched are drawn with one '*' per letter (punctuation stays:
    // "kike!" -> "****!"). Censor applies it to every shown line (ours, received,
    // party, admin) and friends13 to friend messages, so older lines are filtered too.
    // The lists below = slurs.py's _ANY / _EDGE / _WORD / _ALLOW, plus the on-screen
    // extras (CH_SL_START, dyke, the Polish words).
    constexpr size_t kMaxWords = 128;

    // U+00C0..U+024F -> the base letter ('.' = not a letter): unicodedata NFKD.
    inline const char* kLatTable()
    {
        return
            "aaaaaa.ceeeeiiii.nooooo..uuuuy..aaaaaa.ceeeeiiii.nooooo..uuuuy.y"
            "aaaaaaccccccccdd..eeeeeeeeeegggggggghh..iiiiiiiii.iijjkk.lllllll"
            "l..nnnnnn...oooooo..rrrrrrsssssssstttt..uuuuuuuuuuuuwwyyyzzzzzzs"
            "................................oo.............uu..............."
            "....dddlllnnnaaiioouuuuuuuuuu.aaaa....ggkkoooo..jdddgg..nnaa...."
            "aaaaeeeeiiiioooorrrruuuusstt..hh......aaeeooooooooyy............"
            "................";
    }

    namespace sltab {
        inline constexpr const char* kAny[] = {
            "niger", "nigah", "fagot", "wetback", "raghead", "towelhead", "sandniger", "porchmonkey", "junglebuny", "jigabo",
            "zipperhead", "spearchucker", "chinkie", "beaner", "czarnuch" };
        inline constexpr const char* kEdge[] = { "niga", "nigaz", "nigas" };
        inline constexpr const char* kWord[] = {
            "nig", "nigs", "chink", "chinks", "chinky", "spic", "spics", "kike", "kikes", "kyke", "gook", "gooks", "coon", "coons",
            "paki", "pakis", "fag", "fags", "faggy", "tranny", "trannies", "trannys", "darkie", "darky", "darkies", "golliwog", "wog", "wogs", "nignog", "dothead",
            "camelfucker", "dyke", "dykes", "ciota", "cioty", "ciote", "ciotami" };
        inline constexpr const char* kStart[] = { "retard", "trany", "tranie" };
        inline constexpr const char* kAllow[] = {
            "niger", "nigeria", "nigerian", "nigerians", "nigerien", "snigger", "sniggers", "sniggered", "sniggering", "sniggerer",
            "niggle", "niggles", "niggled", "niggling", "niggly", "fagot", "fagots", "beanery", "negroni", "negronis" };
    }
    constexpr size_t kSlAnyN = sizeof(sltab::kAny) / sizeof(sltab::kAny[0]);
    constexpr size_t kSlEdgeN = sizeof(sltab::kEdge) / sizeof(sltab::kEdge[0]);
    constexpr size_t kSlWordN = sizeof(sltab::kWord) / sizeof(sltab::kWord[0]);
    constexpr size_t kSlStartN = sizeof(sltab::kStart) / sizeof(sltab::kStart[0]);
    constexpr size_t kSlAllowN = sizeof(sltab::kAllow) / sizeof(sltab::kAllow[0]);

    // The letter a character is read as, 0 = none.
    inline char SlLetter(uint32_t cp)
    {
        if (cp >= 'A' && cp <= 'Z') return static_cast<char>(cp + 32);
        if (cp >= 'a' && cp <= 'z') return static_cast<char>(cp);
        switch (cp) {
        case '0': return 'o'; case '1': return 'i'; case '3': return 'e'; case '4': return 'a';
        case '5': return 's'; case '7': return 't'; case '8': return 'b'; case '9': return 'g';
        case '@': return 'a'; case '$': return 's'; case '!': return 'i'; case '|': return 'i';
        case '+': return 't';
        default: break;
        }
        if (cp >= 0xC0 && cp < 0x250) {
            const char* lat = kLatTable();
            if (lat[cp - 0xC0] != '.') return lat[cp - 0xC0];
        }
        return 0;
    }

    inline bool SlIn(const char* w, const char* const* l, size_t n)
    {
        for (size_t i = 0; i < n; i++) if (!std::strcmp(w, l[i])) return true;
        return false;
    }
    inline bool SlStarts(const char* w, const char* p) { return !std::strncmp(w, p, std::strlen(p)); }
    inline bool SlEnds(const char* w, const char* p)
    {
        const size_t a = std::strlen(w), b = std::strlen(p);
        return a >= b && !std::strcmp(w + a - b, p);
    }

    // slurs.py _hit: true = the word (letters only) matches.
    inline bool SlHit(const char* w, bool joined)
    {
        char c[kLineBytes + 1], cx[kLineBytes + 1];
        size_t k = 0;
        if (std::strlen(w) > kLineBytes || SlIn(w, sltab::kAllow, kSlAllowN)) return false;
        for (size_t i = 0; w[i]; i++) if (!k || c[k - 1] != w[i]) c[k++] = w[i];
        c[k] = 0;
        if (joined) {   // (joined words: the long patterns at the start only: "go ok" is not "gook")
            for (size_t i = 0; i < kSlAnyN; i++) if (SlStarts(c, sltab::kAny[i])) return true;
            return false;
        }
        if (SlIn(w, sltab::kWord, kSlWordN) || SlIn(c, sltab::kWord, kSlWordN)) return true;
        for (size_t i = 0; i < kSlAnyN; i++) if (std::strstr(c, sltab::kAny[i])) return true;
        for (size_t i = 0; i < kSlStartN; i++) if (SlStarts(c, sltab::kStart[i])) return true;
        size_t a = 0, b = k;                       // "xXniggaXx"
        while (a < b && c[a] == 'x') a++;
        while (b > a && c[b - 1] == 'x') b--;
        std::memcpy(cx, c + a, b - a); cx[b - a] = 0;
        for (size_t i = 0; i < kSlEdgeN; i++) {
            const char* p = sltab::kEdge[i];
            if (SlStarts(c, p) || SlEnds(c, p) || SlStarts(cx, p) || SlEnds(cx, p)) return true;
        }
        return false;
    }

    // In-place filter. Returns the number of starred words. (Scratch space is a plain
    // local here; the ext's "game thread only" static-buffer rule does not apply.)
    inline int Censor(char* s)
    {
        if (!s) return 0;
        const size_t n = std::strlen(s);
        if (!n || n > kLineBytes) return 0;

        struct Tok { size_t s, e; int w, len; };   // words with at least one letter: bytes s..e, letters in pool + w
        Tok  tk[kMaxWords];
        char pool[kLineBytes * 2 + kMaxWords];
        uint8_t mark[kMaxWords]{};
        char tmp[kLineBytes * 2 + 4];

        int nt = 0;
        size_t pk = 0;
        for (size_t i = 0; i < n && nt < static_cast<int>(kMaxWords);) {
            if (s[i] == ' ') { i++; continue; }
            size_t j = i, a = i;
            while (j < n && s[j] != ' ') j++;
            size_t b = j;
            while (a < b && s[a] == '!') a++;       // a '!' at the edge of a word is punctuation, inside it is an 'i'
            while (b > a && s[b - 1] == '!') b--;
            const int w = static_cast<int>(pk);
            const unsigned char* sp = reinterpret_cast<const unsigned char*>(s);
            for (size_t q = a; q < b;) {
                int l = 0;
                const uint32_t cp = Utf8Next(sp + q, b - q, &l);
                if (l <= 0) break;
                const char x = SlLetter(cp);
                if (x) pool[pk++] = x;
                q += static_cast<size_t>(l);
            }
            if (static_cast<int>(pk) > w) {
                pool[pk++] = 0;
                tk[nt].s = a; tk[nt].e = b; tk[nt].w = w; tk[nt].len = static_cast<int>(pk) - w - 1;
                nt++;
            }
            i = j;
        }
        if (!nt) return 0;

        for (int i = 0; i < nt; i++) if (SlHit(pool + tk[i].w, false)) mark[i] = 1;
        for (int i = 0, at = 0, run = 0; i <= nt; i++) {   // runs of single letters: "n i g g e r" (3+), glued to the word before / after (2+)
            if (i < nt && tk[i].len == 1) { if (!run) at = i; run++; continue; }
            if (run >= 2) {
                size_t k = 0;
                for (int q = at; q < at + run; q++) tmp[k++] = pool[tk[q].w];
                tmp[k] = 0;
                if (run >= 3 && SlHit(tmp, false)) for (int q = at; q < at + run; q++) mark[q] = 1;
                k = 0;
                if (at > 0) { const size_t l = static_cast<size_t>(tk[at - 1].len); std::memcpy(tmp, pool + tk[at - 1].w, l); k = l; }
                for (int q = at; q < at + run; q++) tmp[k++] = pool[tk[q].w];
                if (i < nt) { const size_t l = static_cast<size_t>(tk[i].len); std::memcpy(tmp + k, pool + tk[i].w, l); k += l; }
                tmp[k] = 0;
                if (SlHit(tmp, true)) { for (int q = at > 0 ? at - 1 : at; q < at + run; q++) mark[q] = 1; if (i < nt) mark[i] = 1; }
            }
            run = 0;
        }
        for (int i = 0; i + 1 < nt; i++) {             // neighbouring words joined: "porch monkey", "nig ger"
            const char* a = pool + tk[i].w;
            const char* b = pool + tk[i + 1].w;
            if (SlIn(a, sltab::kAllow, kSlAllowN) || SlIn(b, sltab::kAllow, kSlAllowN)) continue;
            std::snprintf(tmp, sizeof tmp, "%s%s", a, b);
            if (SlHit(tmp, true)) mark[i] = mark[i + 1] = 1;
        }

        int hits = 0;
        for (int i = 0; i < nt; i++) hits += mark[i];
        if (!hits) return 0;

        char out[kLineBytes + 4];
        size_t k = 0;
        int t = 0;
        const unsigned char* sp = reinterpret_cast<const unsigned char*>(s);
        for (size_t i = 0; i < n;) {
            while (t < nt && tk[t].e <= i) t++;
            const bool in = t < nt && mark[t] && i >= tk[t].s;
            int l = 0;
            const uint32_t cp = Utf8Next(sp + i, n - i, &l);
            if (l <= 0) break;
            if (in && SlLetter(cp)) out[k++] = '*';
            else { std::memcpy(out + k, s + i, static_cast<size_t>(l)); k += static_cast<size_t>(l); }
            i += static_cast<size_t>(l);
        }
        out[k] = 0;
        std::memcpy(s, out, k + 1);
        return hits;
    }


} // namespace net::chat::core
