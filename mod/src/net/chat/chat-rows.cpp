#include "net/chat/chat-internal.hpp"

namespace net::chat::detail {

    float Width(const char* s, float pt) { return engine::widget::TextWidth(s, pt / 32.4f); }

    float WidthN(const char* s, size_t n, float pt)
    {
        char tmp[kRowBytes];
        const size_t k = std::min(n, sizeof(tmp) - 1);
        std::memcpy(tmp, s, k);
        tmp[k] = 0;
        return Width(tmp, pt);
    }


    const char* TabName(int c) { return Pl() ? kTabPl[c] : kTabEn[c]; }


    int LineRows(const Line& l, float maxw, float pt, Row* out)
    {
        // 5c1f540 ch_line_rows: `pre` is `name: ` or `name TAG: `; a MATCH copy of
        // a TEAM / PARTY line draws `name<c name> tag<c CH_COL[team]>:</font>`.
        char pre[96] = "";
        if (l.who[0]) {
            if (l.team) std::snprintf(pre, sizeof pre, "%s %s: ", l.who, TeamTag(l.team));
            else        std::snprintf(pre, sizeof pre, "%s: ", l.who);
        }
        const char* t = l.text;
        const int n = static_cast<int>(std::strlen(t));
        int at = 0, nr = 0;
        while (at < n && nr < kRows) {
            const float room = maxw - (nr ? 0.0f : Width(pre, pt));
            int end = at, brk = -1;
            while (end < n) {
                int nx = end + 1;
                while (nx < n && (static_cast<unsigned char>(t[nx]) & 0xC0) == 0x80) nx++;
                if (WidthN(t + at, static_cast<size_t>(nx - at), pt) > room) break;
                if (t[end] == ' ') brk = end;
                end = nx;
            }
            if (end < n) {
                if (brk > at) end = brk;
                else if (end == at) {
                    end++;
                    while (end < n && (static_cast<unsigned char>(t[end]) & 0xC0) == 0x80) end++;
                }
            }
            if (!nr && l.who[0] && l.team)
                std::snprintf(out[nr], kRowBytes,
                    "<font color=%c%s%c>%s</font> <font color=%c%s%c>%s:</font> %.*s",
                    34, l.col, 34, l.who, 34, kCol[l.team], 34, TeamTag(l.team),
                    end - at, t + at);
            else if (!nr && l.who[0])
                std::snprintf(out[nr], kRowBytes,
                    "<font color=%c%s%c>%s:</font> %.*s", 34, l.col, 34, l.who,
                    end - at, t + at);
            else
                std::snprintf(out[nr], kRowBytes, "%.*s", end - at, t + at);
            nr++;
            at = end;
            while (at < n && t[at] == ' ') at++;
        }
        if (!nr) {
            if (l.who[0] && l.team)
                std::snprintf(out[0], kRowBytes,
                    "<font color=%c%s%c>%s</font> <font color=%c%s%c>%s:</font>",
                    34, l.col, 34, l.who, 34, kCol[l.team], 34, TeamTag(l.team));
            else if (l.who[0]) std::snprintf(out[0], kRowBytes,
                "<font color=%c%s%c>%s:</font>", 34, l.col, 34, l.who);
            else out[0][0] = 0;
            nr = 1;
        }
        return nr;
    }

    int TabRowsOff(int tab, float maxw, float pt, Row* rows, int nrows, int off)
    {
        for (int k = 0; k < nrows; k++) rows[k][0] = 0;
        Row local[kRows];
        if (off > 0) {
            int total = 0;
            for (int idx = 0; idx < g_store.n[tab]; idx++)
                total += LineRows(g_store.lines[tab][idx], maxw, pt, local);
            if (off > total - nrows) off = total - nrows;
        }
        if (off < 0) off = 0;
        int k = nrows, skip = off;
        for (int idx = g_store.n[tab] - 1; idx >= 0 && k > 0; idx--) {
            const int m = LineRows(g_store.lines[tab][idx], maxw, pt, local);
            for (int r = m - 1; r >= 0 && k > 0; r--) {
                if (skip > 0) { skip--; continue; }
                std::memcpy(rows[--k], local[r], kRowBytes);
            }
        }
        return off;
    }


    void TabRows(int tab, float maxw, float pt, Row* rows, int nrows)
    {
        TabRowsOff(tab, maxw, pt, rows, nrows, 0);
    }


    void TabsText(char out[kTabCount][96])
    {
        for (int c = 0; c < kTabCount; c++) {
            const bool on = c == g_store.tab;
            std::snprintf(out[c], 96, "<font color=%c%s%c>%s%s</font>", 34,
                on ? kCol[c] : "#6E7074", 34, TabName(c),
                !on && g_store.dot[c] ? " *" : "");
        }
    }

    float TabsPack(char names[kTabCount][96], float right, float pt,
                   float* x, float* w)
    {
        for (int c = kTabCount - 1; c >= 0; c--) {
            x[c] = right;
            w[c] = Width(TabName(c), pt);
            right -= Width(names[c], pt) + (c ? kTabGap * pt : 0.0f);
        }
        return right;
    }

} // namespace net::chat::detail
