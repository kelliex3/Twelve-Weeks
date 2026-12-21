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
    namespace ui {
        uint64_t W(const char* rel) { return engine::widget::Page(rel); }

        void Vis(const char* rel, bool on)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::Visible(w, on);
        }

        void Alpha(const char* rel, float a)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::Alpha(w, a);
        }

        void Text(const char* rel, const char* text)
        {
            RawText(rel, engine::locale::Tr(text ? text : ""));
        }

        void RawText(const char* rel, const char* text)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::SetText(w, text ? text : "");
        }

        void Image(const char* rel, const char* path)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::SetImage(w, path ? path : "");
        }

        void Pivot(const char* rel, float x, float y)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::Pivot(w, x, y);
        }

        void Scale(const char* rel, float sx, float sy)
        {
            const uint64_t w = W(rel);
            if (w) engine::widget::Scale(w, sx, sy);
        }

        void Rule(const char* rel, float x0, float y, float x1, float baseWidth)
        {
            const uint64_t w = W(rel);
            if (!w) return;
            if (x0 > x1 - 40.0f) x0 = x1 - 40.0f;
            engine::widget::Pivot(w, x0, y);
            engine::widget::Scale(w, (x1 - x0) / baseWidth, 1.0f);
        }

        void Bar(const char* rel, float x0, float x1, float y, float frac)
        {
            const uint64_t w = W(rel);
            if (!w) return;
            frac = std::clamp(frac, 0.0f, 1.0f);
            engine::widget::Visible(w, frac > 0.004f);
            if (frac <= 0.004f) return;
            engine::widget::Pivot(w, x0, y);
            engine::widget::Scale(w, (x1 - x0) * frac / 1000.0f, 1.0f);
        }

        void Fit(const char* rel, const char* text, float box, float pt)
        {
            RawText(rel, text);
            const uint64_t w = W(rel);
            if (!w) return;
            const float e = TextWidth(text, pt);
            const float s = e > box && e > 0.0f ? std::max(0.6f, box / e) : 1.0f;
            engine::widget::Scale(w, s, s);
        }

        float TextWidth(const char* text, float pt)
        {
            return engine::widget::TextWidth(engine::locale::Tr(text ? text : ""),
                                             pt / 34.0f);
        }

        void Sfx(const char* name)
        {
            AUDIO::PLAY_SOUND(SID(name));
        }
    } // namespace ui
} // namespace net::ui::customize
