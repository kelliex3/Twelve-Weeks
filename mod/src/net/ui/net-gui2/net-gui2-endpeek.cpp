#include "net/ui/net-gui2/net-gui2-internal.hpp"

using namespace net::gui2::detail;

namespace net::gui2 {
    bool EndPeekOff()
    {
        return !engine::flag::Absent("t2r-no-end-peek.txt");
    }


    void EndPeekSetScoreboard(bool show)
    {
        const StringId64 w = TO1_HUD("scoreboard.anim-group");
        GUI2::SET_WIDGET_VISIBLE(w, show);
        GUI2::SET_WIDGET_ALPHA(w, show ? 1.0f : 0.0f);
    }


    void EndPeekReset(bool showScoreboard)
    {
        g_endPeek = false;
        g_endPeekWas = false;
        if (showScoreboard)
            EndPeekSetScoreboard(true);
    }


    bool EndPeekEdge()
    {
        bool on = engine::window::KeyDown(engine::window::kEscape);

        if (!on) {
            // The engine's own sampler already reads the pad: no XInput load here.
            const auto pad = engine::menu_input::PadButtons();
            on = pad.start || pad.back;
        }

        const bool edge = on && !g_endPeekWas;
        g_endPeekWas = on;
        return edge;
    }


    void UpdateEndPeek()
    {
        if (TheMatch().endSeq != EndSeq::Scoreboard) {
            if (g_endPeek)
                EndPeekReset(true);
            return;
        }
        if (EndPeekOff()) {
            if (g_endPeek)
                EndPeekReset(true);
            return;
        }
        if (EndPeekEdge()) {
            g_endPeek = !g_endPeek;
            TO1_LOG("[endpeek] %s\n", g_endPeek ? "scoreboard hidden" : "scoreboard shown");
        }
        EndPeekSetScoreboard(!g_endPeek);
    }

} // namespace net::gui2
