#pragma once

// The daemon 0xD9 party / lobby reply parsing (pchat / achat / mute), with its
// bounded JSON reader.

#include "chat-common.hpp"
#include "chat-text.hpp"
#include "engine/core/data/json.hpp"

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



    inline bool ParsePartyReply(PartyReply& d, const char* text, size_t len)
    {
        d = PartyReply{};
        if (!text) return false;
        engine::json::Reader j{ text, len };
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
                if (!j.Eat('{')) { j.Fail(); break; }
                if (ac) d.adminHas = true; else d.has = true;
                int& outN = ac ? d.adminN : d.n;
                PartyLine* out = ac ? d.admin : d.lines;
                int& outLast = ac ? d.adminLast : d.last;
                while (j.Key(k2, sizeof k2)) {
                    if (!std::strcmp(k2, "last")) outLast = j.Int();
                    else if (!std::strcmp(k2, "lines")) {
                        if (!j.Eat('[')) { j.Fail(); break; }
                        while (j.More()) {
                            PartyLine line;
                            char k3[16], raw[kLineBytes];
                            raw[0] = 0;
                            if (!j.Eat('{')) { j.Fail(); break; }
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
                                if (j.Bad()) break;
                            }
                            Clean(raw, std::strlen(raw), line.text, sizeof line.text,
                                static_cast<int>(kMaxChars));
                            if (line.text[0] && static_cast<size_t>(outN) < kMaxLines)
                                out[outN++] = line;
                            if (j.Bad()) break;
                        }
                    } else j.Skip();
                    if (j.Bad()) break;
                }
            } else j.Skip();
            if (j.Bad()) return false;
        }
        return !j.Bad();
    }


} // namespace net::chat::core
