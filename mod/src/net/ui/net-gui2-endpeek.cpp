#include "net/ui/net-gui2-internal.hpp"

using namespace net::gui2::detail;

namespace net::gui2 {


        bool EndPeekOff()
        {
            return !engine::flag::Absent("t2r-no-end-peek.txt");
        }


        void EndPeekSetScoreboard(bool show)
        {
            const StringId64 w = SID("canvas.hudRoot.hudMenuStack.to1/scoreboard.anim-group");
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


        bool EndPeekPadState(WORD* buttons, BYTE* lt, BYTE* rt, SHORT* lx, SHORT* ly)
        {
            using Fn = DWORD(WINAPI*)(DWORD, EndPeekXInputState*);
            static Fn xs = nullptr;
            static bool tried = false;
            if (!tried) {
                tried = true;
                HMODULE m = GetModuleHandleA("xinput1_4.dll");
                if (!m) m = LoadLibraryA("xinput1_4.dll");
                if (m) xs = (Fn)GetProcAddress(m, "XInputGetState");
            }
            if (!xs || !engine::window::Focused())
                return false;
            static EndPeekXInputState st{};
            static uint64_t frame_read = ~0ULL, next_probe = 0;
            static int have = 0, slot = -1;
            const uint64_t frame = engine::frame::Count();
            if (frame_read != frame) {
                frame_read = frame;
                const uint64_t now = GetTickCount64();
                have = 0;
                if (slot >= 0 && xs((DWORD)slot, &st) == 0)
                    have = 1;
                else if (now >= next_probe) {
                    slot = -1;
                    next_probe = now + 2000;
                    for (DWORD u = 0; u < 4 && !have; ++u)
                        if (xs(u, &st) == 0) { have = 1; slot = (int)u; }
                }
                if (!have) slot = slot >= 0 ? -1 : slot;
            }
            if (!have) return false;
            *buttons = st.wButtons; *lt = st.bLeftTrigger; *rt = st.bRightTrigger; *lx = st.sThumbLX; *ly = st.sThumbLY;
            return true;
        }


        bool EndPeekEdge()
        {
            bool on = engine::window::KeyDown(engine::window::kEscape);

            if (!on) {
                WORD pb = 0; BYTE lt = 0, rt = 0; SHORT lx = 0, ly = 0;
                if (EndPeekPadState(&pb, &lt, &rt, &lx, &ly) && (pb & (0x0010 | 0x0020)))
                    on = true; // XInput Start / Back
            }

            if (!on) {
                if (g_endPeekPadCmd) {
                    on = engine::pad::Held(g_endPeekPadCmd);
                } else {
                    static const char* const kNames[] = {
                        "pause", "start", "pause-menu", "menu-pause", "options"
                    };
                    const uint64_t now = GetTickCount64();
                    if (now >= g_endPeekProbeAt) {
                        g_endPeekProbeAt = now + 2000;
                        const char* nm = kNames[g_endPeekProbeIdx++ %
                            (int)(sizeof(kNames) / sizeof(kNames[0]))];
                        engine::pad::Watch(nm);
                        engine::pad::ProbeRead(nm);
                        if (engine::pad::Held(nm)) {
                            g_endPeekPadCmd = nm;
                            TO1_LOG("[endpeek] pad button learned from command '%s'\n", nm);
                            on = true;
                        }
                    }
                    for (const char* nm : kNames) {
                        if (g_endPeekPadCmd) break;
                        (void)engine::pad::Watch(nm);
                        if (engine::pad::Held(nm)) {
                            g_endPeekPadCmd = nm;
                            TO1_LOG("[endpeek] pad button learned from command '%s'\n", nm);
                            on = true;
                            break;
                        }
                    }
                }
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
