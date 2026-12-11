// Garment part visibility for the armour rig (ext GvisDc / GvisRead / GvisSet).

#include "armor-gvis.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/types/draw-control.hpp"
#include "log.hpp"

#include <cstdio>

namespace engine::armor_rig {

    namespace {

        // ---- garment part visibility (ext GvisDc / GvisRead / GvisSet) ---------------------

        struct GvisEnt { uint64_t chr, sid; int8_t last; uint8_t nth; };
        GvisEnt g_gvis[192];
        int g_gvisN, g_gvisNlog;

        // 1 = the draw control has an instance with that sid; *cur = the visible state the engine's
        // is-mesh-visible? would answer; *noop = set-mesh-visible(vis) would change nothing.
        int GvisRead(const uint8_t* dcRaw, uint64_t sid, int vis, int* cur, int* noop)
        {
            const auto view = engine::draw_control::Open(
                reinterpret_cast<engine::types::DrawControl*>(const_cast<uint8_t*>(dcRaw)));
            if (!view || view.count == 0)
                return 0;
            int found = 0, same = 1;
            for (uint32_t i = 0; i < view.count; i++) {
                const engine::types::MeshInstance& in = view.instances[i];
                if (in.sid != sid)
                    continue;
                if (!found)
                    *cur = in.scriptVisible0 != 0;   // first instance with the sid
                found = 1;
                if (in.scriptVisible0 != (vis ? 0xff : 0) || in.scriptVisible1 != in.scriptVisible0
                    || in.scriptVisible3 != in.scriptVisible2)
                    same = 0;
            }
            *noop = same;
            return found;
        }

    } // namespace

        // ext GvisSet: read the part's visibility, compare with what we set last time (a difference =
        // the engine or a re-instance changed it: logged), then show / hide it.
        void GvisSet(int idx, uint64_t chr, const char* name, int vis, const char* who)
        {
            const uint64_t sid = SID(name);
            int k = -1;
            for (int i = 0; i < g_gvisN; i++)
                if (g_gvis[i].chr == chr && g_gvis[i].sid == sid) {
                    k = i;
                    break;
                }
            if (k < 0) {
                if (g_gvisN >= static_cast<int>(sizeof g_gvis / sizeof *g_gvis))
                    g_gvisN = 0;        // (level change: forgotten wholesale)
                k = g_gvisN++;
                g_gvis[k].chr = chr;
                g_gvis[k].sid = sid;
                g_gvis[k].last = -1;
                g_gvis[k].nth = 0;
            }
            uint8_t* dc = engine::object::DrawControl(chr);
            int cur = -1, noop = 0, fast = 0;
            if (dc)
                fast = GvisRead(dc, sid, vis != 0, &cur, &noop);
            if (!fast && dc) {
                const int mi = engine::object::MeshIndex(dc, sid);
                // no instance: the native answers "visible"
                cur = mi >= 0 ? (engine::object::MeshHidden(dc, mi) ? 0 : 1) : 1;
            }
            if (cur >= 0 && g_gvis[k].last >= 0 && cur != g_gvis[k].last
                && g_gvisNlog++ < 600)
                TO1_LOG("garment: %s%d %s %s -> %s by something else (the engine / a re-instance; the ext had set it %s) (frame %llu)\n",
                    idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx, name,
                    g_gvis[k].last ? "shown" : "hidden", cur ? "shown" : "hidden",
                    g_gvis[k].last ? "shown" : "hidden",
                    static_cast<unsigned long long>(engine::frame::Count()));
            if (cur != vis && g_gvisNlog++ < 600)
                TO1_LOG("garment: %s%d %s %s -> %s, asked by %s (frame %llu)\n",
                    idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx, name,
                    cur < 0 ? "?" : cur ? "shown" : "hidden",
                    vis ? "shown" : "hidden", who,
                    static_cast<unsigned long long>(engine::frame::Count()));
            if (fast && noop && (++g_gvis[k].nth & 31)) {
                g_gvis[k].last = static_cast<int8_t>(vis != 0);
                return;     // nothing the native would change
            }
            if (dc) {
                if (vis)
                    engine::object::ShowMesh(dc, sid);
                else
                    engine::object::HideMesh(dc, sid);
            }
            g_gvis[k].last = static_cast<int8_t>(vis != 0);
        }

    void GvisReset()
    {
        g_gvisN = 0;
        g_gvisNlog = 0;
    }

} // namespace engine::armor_rig
