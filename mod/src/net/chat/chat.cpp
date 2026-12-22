#include "net/chat/chat-internal.hpp"

namespace net::chat {
    using namespace detail;



    // ---- public API -----------------------------------------------------------------------
    void Tick(uint64_t now)
    {
        const bool inMatch = net::match::liveness::Live();
        static bool wasIn = false;
        if (inMatch != wasIn) {
            wasIn = inMatch;
            if (inMatch) {
                ClearMatchLines();        // (also resets the admin-line state per match)
                g_receiver.Reset();       // per-peer seq / fragment dedupe (ktdedupe-style; `g_ch_seen` memset)
                g_mutePollAt = 0;         // am I muted: at once on a new match (5c1f540)
            } else {
                if (g_where == 3) StopEditor("match over");
            }
        }

        g_resend.Tick(now, [](const core::WirePacket& p) {
            if (net::match::liveness::Live())
                net::session::SendEventRaw(static_cast<uint8_t>(NetEventType::NEVT_CHAT_C7),
                    p.data, p.size);
        });
        NetTick(now, inMatch);

        const bool enabled = engine::flag::Absent("t2r-no-chat.txt");
        if (!enabled || !inMatch) {
            if (g_where != 3) StopEditor("chat off / not in a match");
            HudTick(now, false);
            MenuTicks(now, inMatch);   // the menu panel also arms / drops Enter
            return;
        }
        if (g_where == 3) StopEditor("match started");
        g_menuUp = false;
        if (g_store.tab >= kTabCount) g_store.tab = 0;

        const uint64_t top = engine::widget::TopPage();
        const bool onPause = top == engine::widget::PageId("pause-menu");
        // The box stays above the death / end screens; it never hides or edits them.
        const bool hud = !net::gui2::MenuUp()
            || (net::match::liveness::MatchEndHold() && !onPause
                && !net::friends13::PanelOpen());
        const bool foc = engine::window::Focused();

        const bool enter = engine::text_input::TakeEdge(engine::window::kReturn);
        if (g_ed.on) {
            if (!foc) StopEditor("game lost focus");
            else if ((g_where == 1 && !hud) || (g_where == 2 && !onPause)) StopEditor("page changed");
            else HandleEditor(now);
        // (not under REPORT PLAYER - its keys are the box's; 5c1f540 !g_rp_up;
        // native seam net::report::Active)
        } else if (enter && (hud || onPause) && !net::report::Active()) {
            // muted: YOU ARE MUTED in the box, the typing line never opens (5c1f540)
            if (MuteLeft()) MuteNote(g_store.tab);
            else StartEditor(hud ? 1 : 2, now);
        }
        if (onPause && !g_ed.on && foc && !net::report::Active()) {   // (not under REPORT PLAYER; 5c1f540 !g_rp_up)
            const bool p = engine::text_input::TakeEdge('P');
            if (p && !engine::text_input::Down('E') && net::friends13::Enabled()) {
                Sfx("sfx-select");
                net::friends13::OpenFromPause();
            }
        }
        HudTick(now, hud);
        PauseTick(now, onPause);
    }

    void NotePeer(uint8_t slot, const uint8_t* data, uint8_t size)
    {
        if (!engine::flag::Absent("t2r-no-chat.txt")) return;
        core::Reassembled line;
        if (!g_receiver.Accept(slot, data, size, line)) return;
        const bool mate = NetPlayers::SlotIsFriendly(slot);
        if (line.channel == Channel::kTeam && !mate) {
            TO1_LOG("chat: TEAM line from enemy slot %u dropped\n", static_cast<unsigned>(slot));
            return;
        }
        const NetPlayer& p = NetPlayers::BySlot(slot);
        char name[40];
        core::Clean(p.name[0] ? p.name : "PLAYER", std::strlen(p.name[0] ? p.name : "PLAYER"),
            name, sizeof name, 24);
        // (a teammate's TEAM line: TEAM + MATCH; 5c1f540 ch_add_team)
        if (line.channel == Channel::kTeam)
            AddTeam(name, NameColor(name, false, "#48A8D8"), line.text, Now());
        else
            AddLine(line.channel, name, NameColor(name, false, mate ? "#48A8D8" : "#E04848"),
                line.text, Now());
        TO1_LOG("chat: %s line from slot %u (%s)\n", kTabEn[line.channel],
            static_cast<unsigned>(slot), name);
    }

    bool PauseOwns()
    {
        // Ext ch_pause_owns(): chat_on() && ui_w("anim-group.pzChat"). A missing
        // panel (older GUI pak) means the CLAN NEWS rows keep their slot.
        return engine::flag::Absent("t2r-no-chat.txt")
            && engine::widget::Page("anim-group.pzChat") != 0;
    }

    void Reset()
    {
        g_store = Store{};
        g_ed = Editor{};
        g_where = 0;
        engine::text_input::End(engine::text_input::Owner::Chat);
        g_receiver.Reset();
        g_resend.Reset();
        g_seq = 0;
        g_partyLast = -1;
        g_lobbyLast = -1;
        g_lobbyKey = 0;   // no lobby yet (5c1f540 g_ch_lobby_lk = 0)
        g_pollAt = g_lobbyPollAt = 0;
        g_busy.store(0);
        g_have.store(0);
        g_replyLen.store(0);
        g_job = Job{};
        g_reply[0] = 0;
        g_queue.fill(Queued{});
        g_queueN = 0;
        g_menuUp = false;
        g_menuTab = Channel::kParty;
        g_scroll = 0;
        g_adminLast = 0;
        g_adminOff = false;
        g_adminNext = 0;
        g_mute = 0;
        g_muteMs = g_mutePollAt = 0;
        g_muteWhy[0] = 0;
        g_muteShown = false;
        ClearCaches();
    }

    const char* NameColorOf(const char* who, bool own, const char* base)
    {
        return NameColor(who, own, base ? base : "");
    }



} // namespace net::chat
