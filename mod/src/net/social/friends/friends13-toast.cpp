#include "net/social/friends/friends13-internal.hpp"

namespace net::friends13::detail {

        bool MenuEdge(bool now, bool& held) { bool e = now && !held; held = now; return e; }
        bool Repeat(bool down, bool& held, uint64_t& next, uint64_t now)
        {
            bool fire = false;
            if (down && !held) { fire = true; next = now + 400; }
            else if (down && held && now >= next) { fire = true; next = now + 110; }
            held = down;
            return fire;
        }
        static float itMs(float secs) { return secs * 1000.0f; }
        void PlainToast(const char* text, float secs)
        {
            if (!text || !text[0]) return;
            const float s = secs > 0.0f ? secs : 5.0f;
            if (!net::notify::Push(net::notify::NTF_SERVER, text, s))
                HUD::SHOW_NOTIFICATION(text, s, 1);
        }
        void FtPush(int kind, const char* id, const char* name, const char* text,
            float secs, uint64_t delayMs)
        {
            if (!ToastCardEnabled()) {
                if (kind == kToastGood || kind == kToastBad || kind == kToastInfo)
                    PlainToast(text, secs);
                return;
            }
            id = id ? id : "";
            name = name ? name : "";
            text = text ? text : "";
            for (int i = 0; i < g_queueN; i++)
                if (g_queue[i].kind == kind
                    && (id[0] ? !std::strcmp(g_queue[i].id, id)
                              : !std::strcmp(g_queue[i].text, text))) return;
            if (g_toast.st && g_toast.it.kind == kind
                && (id[0] ? !std::strcmp(g_toast.it.id, id)
                          : !std::strcmp(g_toast.it.text, text))) return;
            if (g_queueN >= kToastN) {
                int k = 0;
                for (int i = 0; i < g_queueN; i++)
                    if (g_queue[i].kind != kToastRequest && g_queue[i].kind != kToastInvite) {
                        k = i; break;
                    }
                std::memmove(g_queue + k, g_queue + k + 1,
                    static_cast<size_t>(g_queueN - k - 1) * sizeof(g_queue[0]));
                g_queueN--;
            }
            ToastItem& it = g_queue[g_queueN++];
            it = ToastItem{};
            it.kind = kind;
            std::snprintf(it.id, sizeof it.id, "%s", id);
            std::snprintf(it.name, sizeof it.name, "%s", name);
            std::snprintf(it.text, sizeof it.text, "%s", text);
            it.secs = secs;
            it.readyAt = Now() + delayMs;
        }
        bool FtActionable(int kind) { return kind == kToastRequest || kind == kToastInvite; }
        bool FtPending(const ToastItem& it)
        {
            if (!FtActionable(it.kind) || !g_net.have) return true;
            if (it.kind == kToastRequest) {
                for (int i = 0; i < g_state.ni; i++)
                    if (!std::strcmp(g_state.in[i].id, it.id)) return true;
            } else {
                for (int i = 0; i < g_state.npi; i++)
                    if (!std::strcmp(g_state.pinv[i].id, it.id)) return true;
            }
            return false;
        }
        const char* FtP(const char* leaf)
        {
            static char b[4][64];
            static int n = 0;
            char* o = b[n++ & 3];
            std::snprintf(o, 64, "anim-group.frToast.%s", leaf);
            return o;
        }
        float FtEase(float k)
        {
            if (k < 0.0f) k = 0.0f;
            if (k > 1.0f) k = 1.0f;
            return 1.0f - (1.0f - k) * (1.0f - k) * (1.0f - k);
        }
        bool FtCursor(float& rx, float& ry)
        {
            float cx = 0.0f, cy = 0.0f;
            if (g_toast.hud || !engine::window::CursorCanvas(&cx, &cy)) return false;   // no cursor on the HUD copy
            rx = cx - (g_toast.hud ? kFtX : kFtMx);
            ry = cy - (g_toast.hud ? kFtHudY : kFtMy);
            return true;
        }
        void FtPlace(uint64_t gw, float d)
        {
            if (!gw) return;
            if (g_toast.hud) engine::widget::Pivot(gw, kFtX + d, kFtHudY);
            else engine::widget::Pivot(gw, kFtMx, kFtMy + d * 0.5f);
        }
        void FtCardFill()
        {
            if (!g_toast.st) return;
            const ToastItem& it = g_toast.it;
            const bool act = FtActionable(it.kind);
            for (int k = 0; k < 5; k++) {
                char l[8];
                std::snprintf(l, sizeof l, "tAc%d", k);
                UiVisible(FtP(l), k == it.kind);
            }
            const char* icon = it.kind == kToastRequest
                ? "streaming/t2r/icons/notify-revive.png"
                : it.kind == kToastBad ? "streaming/t2r/icons/notify-warn.png"
                : "streaming/t2r/icons/notify-info.png";
            engine::widget::SetImage(engine::widget::Page(FtP("tIc")), icon);
            UiText(FtP("tKick"), it.kind == kToastRequest
                ? Tr("FRIEND REQUEST", "ZAPROSZENIE DO ZNAJOMYCH")
                : it.kind == kToastInvite ? Tr("PARTY INVITE", "ZAPROSZENIE DO GRUPY")
                : Tr("FRIENDS", "ZNAJOMI"));
            UiVisible(FtP("tName"), act);
            UiVisible(FtP("tSub"), act);
            UiVisible(FtP("tInfo"), !act);
            if (act) {
                Fit(FtP("tName"), it.name, 640.0f, 54.0f);
                Fit(FtP("tSub"), it.kind == kToastRequest
                    ? Tr("WANTS TO BE YOUR FRIEND", "CHCE ZOSTAĆ TWOIM ZNAJOMYM")
                    : Tr("INVITES YOU TO A PARTY", "ZAPRASZA CIĘ DO GRUPY"), 650.0f, 33.0f);
                UiText(FtP("tInfo"), "");
            } else {
                UiText(FtP("tName"), "");
                UiText(FtP("tSub"), "");
                UiText(FtP("tInfo"), it.text);
            }
            for (int c = 0; c < 2; c++) {
                const char key = c ? 'N' : 'Y';
                char l[8];
                std::snprintf(l, sizeof l, "tKe%c", key); UiVisible(FtP(l), act);
                std::snprintf(l, sizeof l, "tKt%c", key); UiVisible(FtP(l), act);
                std::snprintf(l, sizeof l, "tLb%c", key); UiVisible(FtP(l), act);
                const char* lab = !act ? "" : c == 0
                    ? (it.kind == kToastRequest ? Tr("ACCEPT", "PRZYJMIJ") : Tr("JOIN", "DOŁĄCZ"))
                    : Tr("DECLINE", "ODRZUĆ");
                Fit(FtP(l), lab, 232.0f, 38.0f);
            }
            char m[16];
            std::snprintf(m, sizeof m, "+%d", g_queueN);
            UiText(FtP("tMore"), g_queueN > 0 ? m : "");
            engine::widget::Scale(engine::widget::Page(FtP("tBar")), 1.0f, 1.0f);
            g_toast.qa = g_toast.qx = g_toast.qb = -1;
            g_toast.qfy = g_toast.qfn = -1;
            g_toast.gfMs = 0;
        }
        void FtTick(uint64_t now, bool panelUp, bool menuVisible, bool hud)
        {
            float dt = g_toast.last ? static_cast<float>(now - g_toast.last) : 16.0f;
            g_toast.last = now;
            if (dt > 100.0f) dt = 100.0f;

            // ext FtTick's FRIENDS-page branch: the page shows everything, so the
            // pending actionable cards are dropped and a showing one is ended.
            if (panelUp) {
                int k = 0;
                for (int i = 0; i < g_queueN; i++)
                    if (!FtActionable(g_queue[i].kind))
                        g_queue[k++] = g_queue[i];
                g_queueN = k;
                if (g_toast.st && FtActionable(g_toast.it.kind)) {
                    g_toast.st = 3;
                    g_toast.tOut = now;
                }
            }
            g_toast.hud = hud;
            const bool ok = !panelUp && (menuVisible || hud);
            if (g_toast.st && !ok) {
                // the menu stopped showing: the card leaves at once (its remaining
                // time stays with the queued item), as in the ext.
                g_toast.st = 0;
                g_toast.cool = now + 350;
                UiVisible("anim-group.frToast", false);
                return;
            }
            const uint64_t gw = engine::widget::Page("anim-group.frToast");
            if (!g_toast.st) {
                if (!ok || now < g_toast.cool || !gw) return;
                int pick = -1;
                for (int i = 0; i < g_queueN && pick < 0; i++)
                    if (now >= g_queue[i].readyAt && FtPending(g_queue[i])) pick = i;
                if (pick < 0) return;
                g_toast.it = g_queue[pick];
                std::memmove(g_queue + pick, g_queue + pick + 1,
                    static_cast<size_t>(g_queueN - pick - 1) * sizeof(g_queue[0]));
                g_queueN--;
                g_toast.st = 1;
                g_toast.gw = gw;
                g_toast.t0 = now;
                g_toast.tOut = 0;
                g_toast.leftMs = g_toast.totalMs = itMs(g_toast.it.secs);
                g_toast.fy = g_toast.fn = 0.0f;
                FtCardFill();
                UiAlpha("anim-group.frToast", 0.0f);
                FtPlace(gw, 85.0f);              // build-202 ft_place slide-in first place
                UiVisible("anim-group.frToast", true);
                return;
            }
            if (!gw) { g_toast.st = 0; return; }
            if (gw != g_toast.gw) {          // the page was rebuilt under us
                g_toast.gw = gw;
                FtCardFill();
                UiVisible("anim-group.frToast", true);
            }

            const bool act = FtActionable(g_toast.it.kind);
            float cx = 0.0f, cy = 0.0f;
            const bool cur = FtCursor(cx, cy);
            const bool hov = cur && cx >= 0.0f && cx <= kFtW && cy >= 0.0f && cy <= kFtH;
            const bool hy = act && hov && cx >= 852.0f && cx <= 852.0f + 340.0f
                && cy >= 26.0f && cy <= 88.0f;
            const bool hn = act && hov && cx >= 852.0f && cx <= 852.0f + 340.0f
                && cy >= 98.0f && cy <= 160.0f;
            // ext GuFade: exponential smoothing (tau 45 ms, dt capped 50), target
            // 0/1, quantised to 1/24, topped out at the widget's baked Fill alpha
            // (14/255, GuFadeMax): a hover only brightens the chip slightly.
            const float gfdt = g_toast.gfMs ? static_cast<float>(now - g_toast.gfMs) : 16.0f;
            g_toast.gfMs = now;
            const float gfk = 1.0f - std::exp(-(gfdt > 50.0f ? 50.0f : gfdt) / 45.0f);
            g_toast.fy += ((hy ? 1.0f : 0.0f) - g_toast.fy) * gfk;
            g_toast.fn += ((hn ? 1.0f : 0.0f) - g_toast.fn) * gfk;
            constexpr float kFillMax = 14.0f / 255.0f;
            const int qfy = static_cast<int>(g_toast.fy * 24.0f + 0.5f);
            const int qfn = static_cast<int>(g_toast.fn * 24.0f + 0.5f);
            if (qfy != g_toast.qfy) {
                g_toast.qfy = qfy;
                UiAlpha(FtP("tFillY"), static_cast<float>(qfy) / 24.0f * kFillMax);
            }
            if (qfn != g_toast.qfn) {
                g_toast.qfn = qfn;
                UiAlpha(FtP("tFillN"), static_cast<float>(qfn) / 24.0f * kFillMax);
            }

            if (g_toast.st != 3) {
                if (!hov)
                    g_toast.leftMs -= dt;     // the cursor on the card stops the clock
                if (g_toast.st == 1 && static_cast<float>(now - g_toast.t0) >= kFtInMs) {
                    g_toast.st = 2;
                    g_toast.tOut = now;
                }
                bool ky = KeyEdge('Y'), kn = KeyEdge('N');
                if (g_click && act && (hy || hn)) { ky = hy; kn = hn; }
                if (act && (ky || kn)) {
                    Action a = ky
                        ? (g_toast.it.kind == kToastRequest ? Action::Accept : Action::Join)
                        : (g_toast.it.kind == kToastRequest ? Action::DeclineRequest
                            : Action::DeclineParty);
                    const int sub = ky ? (g_toast.it.kind == kToastRequest ? 4 : 7)
                        : (g_toast.it.kind == kToastRequest ? 5 : 8);
                    QueueAction(a, sub, g_toast.it.id);
                    g_toast.st = 3;
                    g_toast.tOut = now;
                } else if (g_toast.leftMs <= 0.0f || (act && !FtPending(g_toast.it))) {
                    g_toast.st = 3;
                    g_toast.tOut = now;
                }
            }

            // ext FtTick's keyframes: slide in from +170 (ease-out cubic) + fade
            // over 260 ms, hold, then slide +70 (ease-in, p*p) + fade over 220 ms.
            // Alpha is quantised to 1/32 and the slide to 0.5 canvas units, so a
            // rebuilt page's re-assert only writes when the value actually changed.
            float a = 1.0f, dx = 0.0f;
            if (g_toast.st == 1) {
                const float e = FtEase(static_cast<float>(now - g_toast.t0) / kFtInMs);
                a = e;
                dx = (1.0f - e) * 170.0f;
            } else if (g_toast.st == 3) {
                const float p = static_cast<float>(now - g_toast.tOut) / kFtOutMs;
                if (p >= 1.0f) {
                    g_toast.st = 0;
                    g_toast.cool = now + 350;
                    UiVisible("anim-group.frToast", false);
                    return;
                }
                a = 1.0f - p;
                dx = p * p * 70.0f;
            }
            const int qa = static_cast<int>(a * 32.0f + 0.5f);
            const int qx = static_cast<int>(dx * 2.0f + 0.5f);
            if (qa != g_toast.qa) {
                g_toast.qa = qa;
                UiAlpha("anim-group.frToast", static_cast<float>(qa) / 32.0f);
            }
            if (qx != g_toast.qx) {
                g_toast.qx = qx;
                FtPlace(gw, static_cast<float>(qx) * 0.5f);   // build-202 ft_place
            }
            const float frac = g_toast.totalMs > 0.0f ? g_toast.leftMs / g_toast.totalMs : 0.0f;
            const int qb = static_cast<int>((frac < 0.0f ? 0.0f : frac) * 200.0f + 0.5f);
            if (qb != g_toast.qb) {
                g_toast.qb = qb;
                const float f = static_cast<float>(qb) / 200.0f;
                engine::widget::Scale(engine::widget::Page(FtP("tBar")),
                    f > 0.002f ? f : 0.002f, 1.0f);
            }
            if (!(engine::frame::Count() % 90))
                g_toast.qa = g_toast.qx = -1;  // re-asserted twice a second (ext FtTick)
        }
        uint64_t Hash(const char* kind, const char* id)
        {
            uint64_t h = kFnvOffset64;
            for (const char* p = kind; *p; ++p) h = Fnv1aStep(h, static_cast<uint8_t>(*p));
            for (const char* p = id; *p; ++p) h = Fnv1aStep(h, static_cast<uint8_t>(*p));
            return h;
        }
        bool SeenBefore(uint64_t h)
        {
            for (int i = 0; i < 32 && i < g_net.ntseen; i++)
                if (g_net.tseen[i] == h) return true;
            return false;
        }
        bool Noted(const char* name)
        {
            const uint64_t now = Now();
            for (const RecentLine& l : g_recent)
                if (l.text[0] && now - l.at < 600000 && name[0] && std::strstr(l.text, name))
                    return true;
            return false;
        }
        void ToastNewRequests(const State* d, bool panelUp)
        {
            int shown = 0;
            for (int k = 0; k < 2; k++) {
                const int n = k ? d->npi : d->ni;
                for (int i = 0; i < n; i++) {
                    const social::Request* r = k ? &d->pinv[i] : &d->in[i];
                    const uint64_t h = Hash(k ? "i" : "r", r->id);
                    if (SeenBefore(h)) continue;
                    g_net.tseen[g_net.ntseen++ & 31] = h;
                    if (panelUp) continue;
                    if (ToastCardEnabled()) {
                        if (shown >= 3) continue;
                        FtPush(k ? kToastInvite : kToastRequest, r->id, r->name, "",
                            k ? 16.0f : 12.0f, 0);
                        shown++;
                        continue;
                    }
                    if (shown >= 2 || Noted(r->name)) continue;
                    char m[200];
                    if (k)
                        std::snprintf(m, sizeof m, Tr("PARTY: %s invited you to a party. Press P to open FRIENDS and join.",
                            "GRUPA: %s zaprasza cię do grupy. Wciśnij P, aby otworzyć ZNAJOMYCH i dołączyć."), r->name);
                    else
                        std::snprintf(m, sizeof m, Tr("%s sent you a friend request. Press P to open FRIENDS.",
                            "%s wysyła ci zaproszenie do znajomych. Wciśnij P, aby otworzyć ZNAJOMYCH."), r->name);
                    PlainToast(m, 9.0f);
                    shown++;
                }
            }
        }

} // namespace net::friends13::detail
