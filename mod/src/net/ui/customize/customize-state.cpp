// Native owner for build-191 CUSTOMIZE (tools/ext/customize.c). Profile/file/wire
// rules live in customize-core.hpp; this owner drives page state, the shared
// in-memory profile, the atomic save and NEVT_CUSTOM_LOOK.

#include "customize.hpp"
#include "challenges-core.hpp"
#include "customize-compose.hpp"
#include "customize-stage.hpp"

#include "boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "log.hpp"       // TO1_LOG must precede engine/script.hpp
#include "engine/script/script.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "menu/loadseq.hpp"
#include "net/match/flow/match.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "net/ui/customize/customize.hpp"

namespace net::ui::customize {
#include "net/ui/customize/customize-widgets.hpp"
    namespace detail {

        bool Disabled() { return engine::flag::Present("t2r-no-customize.txt"); }

        bool MenuIdle(uint64_t now)
        {
            if (net::match::Get().lobbyPhase == 2) return false;
            if (menu::loadseq::HoldActive()) return false;
            if (net::match::Get().GetPhase() == net::match::Phase::FrontEndLoading) return false;
            const uint64_t ready = LEVEL::WANT_FULLY_SPAWNED();
            if (ready != ~uint64_t{ 0 } && ready == 0) return false;
            if (HUD::GET_BLACK_FADE() > 0.02f) return false;
            (void)now;
            return true;
        }

        void ResetHeld()
        {
            g.held.up = g.held.down = g.held.left = g.held.right = true;
            g.held.sel = g.held.back = g.held.esc = g.held.prev = g.held.next = true;
            g.held.act = g.held.q = g.held.e = g.held.f = g.held.c = g.held.ins = true;
            g.held.z = g.held.r3 = g.held.u = g.held.l3 = true;
            g.tUp = g.tDown = g.tLeft = g.tRight = ~uint64_t{ 0 };
            g.key = 0;
        }

        void LoadOnce()
        {
            if (g.bits.loaded) return;
            g.bits.loaded = true;
            if (FILE* f = engine::exe_side::Open("t2r-customize.txt", "r")) {
                char buf[16384];
                const size_t n = std::fread(buf, 1, sizeof(buf) - 1, f);
                buf[n] = 0;
                std::fclose(f);
                if (!Parse(g.p, buf))
                    Defaults(g.p);
            } else {
                Defaults(g.p);
            }
            if (!StoryMasksShown()) (void)StoryMaskFallback(g.p);
            TO1_LOG("customize: profile loaded (table %04x)\n", TableId());
        }

        void SaveImpl()
        {
            LoadOnce();
            char body[16384];
            const int n = Format(g.p, body, static_cast<int>(sizeof body) - 80);
            if (n <= 0) return;
            std::snprintf(body + n, 80, "\n");
            char tmp[MAX_PATH], final[MAX_PATH];
            if (!engine::exe_side::FullPath("t2r-customize.txt.tmp", tmp, MAX_PATH)
                || !engine::exe_side::FullPath("t2r-customize.txt", final, MAX_PATH))
                return;
            FILE* f = engine::exe_side::Open("t2r-customize.txt.tmp", "wb");
            if (!f) {
                TO1_LOG("customize: cannot write t2r-customize.txt\n");
                return;
            }
            const size_t len = std::strlen(body);
            const bool wrote = std::fwrite(body, 1, len, f) == len && std::fflush(f) == 0;
            std::fclose(f);
            if (!wrote || !MoveFileExA(tmp, final, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
                TO1_LOG("customize: atomic save failed (%lu)\n", GetLastError());
                DeleteFileA(tmp);
            }
        }

        void ApplyChange()
        {
            ++g.counter;
            g.bits.netDirty = true;
            SaveImpl();
        }

        void SendIfDirty(uint64_t now)
        {
            (void)now;
            if (!g.bits.netDirty) return;
            if (compose::WearOff()) return;  // read-only opt-out suppresses sends, not the save
            uint8_t body[kMsgLen];
            const int n = Msg(g.p, g.counter, body);
            if (n == kMsgLen)
                net::session::SendEventRaw(static_cast<uint8_t>(NEVT_CUSTOM_LOOK),
                                            body, static_cast<uint8_t>(n));
            g.bits.netDirty = false;
        }

        void Note(const char* text, uint64_t now)
        {
            std::snprintf(g.msg, sizeof g.msg, "%s", engine::locale::Tr(text));
            g.msgUntil = now + kNoteMs;
            g.key = 0;
        }

        void Deny(uint64_t now) { g.denyUntil = now + kDenyMs; g.key = 0; }

        int CurrentFaction()
        {
            const uint8_t team = net::match::Get().MyTeam();
            return team == 0xFF ? -1 : (team != 0 ? 1 : 0);
        }

    } // namespace detail
} // namespace net::ui::customize
