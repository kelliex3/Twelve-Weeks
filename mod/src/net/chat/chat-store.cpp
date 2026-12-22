#include "net/chat/chat-internal.hpp"

namespace net::chat::detail {

    uint64_t Now() { return ::engine::frame::Ms(); }

    bool Pl() { return engine::locale::IsPolish(); }

    const char* Tr(const char* en, const char* pl) { return engine::locale::Tr(en, pl); }

    void Sfx(const char* name) { AUDIO::PLAY_SOUND(SID(name)); (void)name; }


    void AddLineX(int channel, const char* who, const char* col, const char* text,
                  uint64_t now, int team)
    {
        if (channel < 0 || channel >= kChannels || !text || !text[0]) return;
        if (g_store.n[channel] >= kKeep) {
            std::memmove(&g_store.lines[channel][0], &g_store.lines[channel][1],
                sizeof(Line) * static_cast<size_t>(kKeep - 1));
            g_store.n[channel] = kKeep - 1;
        }
        Line& l = g_store.lines[channel][g_store.n[channel]++];
        std::snprintf(l.who, sizeof l.who, "%s", who ? who : "");
        std::snprintf(l.text, sizeof l.text, "%s", text);
        core::Censor(l.who);
        core::Censor(l.text);
        l.col = col ? col : "#E6E6E6";
        l.ms = g_store.lastMs[channel] = now;
        l.team = team;
        // no dot for a MATCH copy of a TEAM / PARTY line while its own tab is picked
        if (channel != g_store.tab && !(team && g_store.tab == team)) g_store.dot[channel] = 1;
        g_store.gen++;
    }


    void AddLine(int channel, const char* who, const char* col, const char* text, uint64_t now)
    {
        AddLineX(channel, who, col, text, now, 0);
    }

    void Note(int channel, const char* text)
    {
        const uint64_t now = Now();
        if (channel >= 0 && channel < kChannels && text && g_store.n[channel] > 0) {
            Line& l = g_store.lines[channel][g_store.n[channel] - 1];
            if (!l.who[0] && !std::strcmp(l.text, text)) {
                l.ms = g_store.lastMs[channel] = now;
                g_store.gen++;
                return;
            }
        }
        AddLine(channel, "", nullptr, text ? text : "", now);
    }

    const char* TeamTag(int src)
    {
        if (src == Channel::kParty) return Pl() ? "(GRUPA)" : "(PARTY)";
        return Pl() ? "(CZAT DRUŻYNY)" : "(TEAM CHAT)";
    }

    void AddTeam(const char* who, const char* col, const char* text, uint64_t now)
    {
        AddLine(Channel::kTeam, who, col, text, now);
        AddLineX(Channel::kMatch, who, col, text, now, Channel::kTeam);
    }

    void AddParty(const char* who, const char* col, const char* text, uint64_t now)
    {
        AddLine(Channel::kParty, who, col, text, now);
        if (who && who[0]) AddLineX(Channel::kMatch, who, col, text, now, Channel::kParty);
    }


    void ClearMatchLines()
    {
        g_store.n[Channel::kMatch] = g_store.n[Channel::kTeam] = 0;
        g_store.dot[Channel::kMatch] = g_store.dot[Channel::kTeam] = 0;
        g_store.lastMs[Channel::kMatch] = g_store.lastMs[Channel::kTeam] = 0;
        g_store.gen++;
        // the admin lines are per match: a new match asks from the start
        // (5c1f540 ch_clear_match resets g_ch_alast / g_ch_aoff / g_ch_anext)
        g_adminLast = 0;
        g_adminOff = false;
        g_adminNext = 0;
    }


    const char* NameColor(const char* who, bool own, const char* base)
    {
        // ext chat.c (build 201): our own role comes from the 0xE1 clan state,
        // everyone else's from the 0xBF rank table. Role 0 is the plain colour;
        // any other role tints every chat line, on both sides of the wire.
        const int role = own ? net::clan::OwnRole()
                             : (who && who[0]) ? net::rank_badge::RoleOf(who) : 0;
        const char* hex = net::social::RankRoleHex(role);
        return hex ? hex : base;
    }


    void OwnName(char* out, size_t cap)
    {
        const char* src = nullptr;
        if (const NetPlayer* me = NetPlayers::Local()) src = me->name;
        if (!src || !*src) src = net::account::Name();
        if (!src || !*src) src = Pl() ? "TY" : "YOU";
        core::Clean(src, std::strlen(src), out, cap, 24);
    }

} // namespace net::chat::detail
