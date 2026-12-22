// rslog.cpp - the render-settings / level "every-logger" (port of rslog.c).
//
// A native is dispatched through the function pointer stored in its DcValue
// record (rec->val[SCRIPT_FUNC_INDEX]); the wrapper swaps that data entry for a
// thunk that records the call and forwards the exact argument list to the
// original. There is no instruction site to patch. The write goes through
// engine::patch::WritePointer (the record page may be read-only).
//
// Log "rslog:" / "vislog:" / "vistrace:". Not runtime-verified.

#include "engine/core/diag/rslog.hpp"
#include "engine/core/exec/thread.hpp"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>

#include "engine/core/config/flag.hpp"
#include "engine/core/diag/backtrace.hpp"
#include "engine/core/diag/rsdiag.hpp"
#include "engine/core/diag/rsz.hpp"
#include "engine/core/exec/module.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/level-set.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/presentation/nametag.hpp"
#include "sid/sid-name.hpp"
#include "sid/sid.hpp"

namespace engine::rslog {

    namespace {

        using DcCallFn = DC::DcCallFunc;
        using engine::types::LevelSet;
        using engine::types::LevelSetEntry;
        using engine::types::LevelSetList;

        // RSL_NAMES: the natives whose calls change the render settings or the
        // level / streaming / visibility state. Entries from kVis0 on are the
        // level family ("vislog:").
        constexpr const char* kNames[] = {
            "override-render-settings", "set-render-settings", "change-render-setting-value-float",
            "change-render-setting-value-int32", "force-exposure-value", "render-settings-force-underwater/f",
            "set-max-character-wetness", "set-rain-state", "set-rain-ripples-state",
            "enable-fog-region", "disable-fog-region", "set-light-process-volumetric-intensity",
            "set-state-character-accumulates-snow-from-ground", "set-state-character-accumulates-snow-from-sky",
            "spawn-snow-disturb", "set-sun-direction", "set-time-of-day", "set-tonemap",
            "set-exposure", "force-exposure", "set-render-setting-value-float", "set-fog-settings",
            "set-sky-settings", "clear-render-settings", "load-level", "unload-level",
            "load-levels", "unload-levels", "show-level", "hide-level", "set-level-visible",
            "set-level-visibility", "set-level-hidden", "level-set-visible", "request-level",
            "request-level-load", "request-level-unload", "stream-in-level", "stream-out-level",
            "task-load-level",
        };
        constexpr int kN = static_cast<int>(sizeof kNames / sizeof *kNames);
        constexpr int kVis0 = 24;   // RSL_VIS0

        constexpr int kSlots = 48;
        constexpr std::uint64_t kWindowMs = 1000;
        constexpr std::uint64_t kRecentMs = 2000;
        constexpr int kArgsCap = 10;

        struct Entry {
            std::uint64_t key = 0;
            std::uint64_t t0 = 0;
            int n = 0;
            int slot = 0;
            int argc = 0;
            int who = 0;
            std::uint64_t last[kArgsCap] = {};
        };

        DcCallFn g_original[kN] = {};
        std::uint64_t g_sid[kN] = {};
        Entry g_table[kSlots];
        std::mutex g_lock;
        std::atomic<unsigned long> g_tickTid{ 0 };

        int g_rslOff = -1;
        int g_visOff = -1;

        // who a call came from. `ours` is the ext's own replay path
        // (imm_rs_call); this port has no replay producer yet, so it is only a
        // label, never returned by Record.
        constexpr int kWhoScript = 0;
        constexpr int kWhoOurs = 1;
        constexpr int kWhoTick = 2;

        const char* WhoName(int who)
        {
            return who == kWhoOurs ? "ours" : who == kWhoTick ? "tick-thread" : "script/engine";
        }

        const char* Sym(std::uint64_t sid)
        {
            if (!sid)
                return nullptr;
            if (const char* n = engine::sid::Name(sid))
                return n;
            if (const char* n = engine::rsdiag::SymbolName(sid))
                return n;
            if (const char* n = engine::rsz::KeyName(sid))
                return n;
            return nullptr;
        }

        int Args(char* out, std::size_t cap, int argc, const std::uint64_t* a)
        {
            int q = 0;
            for (int i = 0; i < argc && i < kArgsCap && q < static_cast<int>(cap) - 60; ++i) {
                const char* name = Sym(a[i]);
                const std::uint32_t lo = static_cast<std::uint32_t>(a[i]);
                float f = 0.0f;
                std::memcpy(&f, &lo, sizeof f);
                if (name)
                    q += std::snprintf(out + q, cap - static_cast<std::size_t>(q), "%s%s",
                        i ? ", " : "", name);
                else if (engine::math::Hi32(a[i]) == 0 && lo > 0x00800000u
                    && ::engine::math::Abs(f) > 1e-6f && ::engine::math::Abs(f) < 1e6f)
                    q += std::snprintf(out + q, cap - static_cast<std::size_t>(q), "%s%g",
                        i ? ", " : "", static_cast<double>(f));
                else if (a[i] < 100000)
                    q += std::snprintf(out + q, cap - static_cast<std::size_t>(q), "%s%llu",
                        i ? ", " : "", static_cast<unsigned long long>(a[i]));
                else
                    q += std::snprintf(out + q, cap - static_cast<std::size_t>(q), "%s%llx",
                        i ? ", " : "", static_cast<unsigned long long>(a[i]));
            }
            return q;
        }

        void Where(char* out, std::size_t cap, std::uintptr_t address)
        {
            engine::module::Describe(address, out, cap);
        }

        const char* Category(int slot)
        {
            return slot >= kVis0 ? "vislog" : "rslog";
        }

        void LogRepeat(const Entry& e)
        {
            if (e.n <= 1 || !e.key || e.slot >= kN)
                return;
            char ab[300];
            Args(ab, sizeof ab, e.argc, e.last);
            TO1_LOG("%s: repeat %s (%s) x%d %s\n", Category(e.slot), kNames[e.slot], ab,
                e.n, WhoName(e.who));
        }

        void Record(int idx, int argc, DcValue* argv, std::uintptr_t ra)
        {
            const std::uint64_t a0 = argc > 0 && argv ? argv->val[0] : 0;
            const int who = (g_tickTid.load() == engine::thread::CurrentId()) ? kWhoTick : kWhoScript;
            // The repeat-table key: native, first arg, caller and who, hashed
            // together (bit 0 forced on: 0 means "no key").
            struct Key { std::uint64_t sid, a0, ra, who; };   // no padding: every byte is hashed
            const Key keyIn{ g_sid[idx], a0, static_cast<std::uint64_t>(ra),
                static_cast<std::uint64_t>(who) };
            const std::uint64_t key = engine::math::XxHash64(&keyIn, sizeof keyIn) | 1;

            const std::uint64_t now = engine::frame::Ms();
            bool fresh = false;
            Entry flushed;
            {
                std::lock_guard<std::mutex> lock(g_lock);
                int slot = -1;
                for (int i = 0; i < kSlots; ++i)
                    if (g_table[i].key == key && now - g_table[i].t0 < kWindowMs) {
                        slot = i;
                        break;
                    }
                if (slot < 0) {
                    int oldest = 0;
                    for (int i = 0; i < kSlots; ++i) {
                        if (now - g_table[i].t0 >= kWindowMs) {
                            oldest = i;
                            break;
                        }
                        if (g_table[i].t0 < g_table[oldest].t0)
                            oldest = i;
                    }
                    Entry& e = g_table[oldest];
                    if (e.n > 1)
                        flushed = e;   // its repeats are logged below
                    e = Entry{};
                    e.key = key;
                    e.t0 = now;
                    e.n = 1;
                    e.slot = idx;
                    e.argc = argc > kArgsCap ? kArgsCap : argc;
                    e.who = who;
                    for (int i = 0; i < e.argc && argv; ++i)
                        e.last[i] = argv->val[i];
                    fresh = true;
                } else {
                    Entry& e = g_table[slot];
                    ++e.n;
                    for (int i = 0; i < e.argc && argv; ++i)
                        e.last[i] = argv->val[i];
                }
            }

            if (flushed.n > 1)
                LogRepeat(flushed);
            if (!fresh)
                return;

            char ab[300], where[96], bt[500];
            int q = 0;
            Args(ab, sizeof ab, argc, argv ? argv->val : nullptr);
            Where(where, sizeof where, ra);
            void* st[8];
            const int nf = engine::diag::CaptureStack(st, 7, 2);
            for (int i = 0; i < nf && q < static_cast<int>(sizeof bt) - 100; ++i) {
                char t[96];
                Where(t, sizeof t, reinterpret_cast<std::uintptr_t>(st[i]));
                q += std::snprintf(bt + q, sizeof bt - static_cast<std::size_t>(q), "%s%s",
                    i ? " " : "", t);
            }
            bt[q] = 0;
            Vector3 cam{};
            engine::rsz::Camera(cam);
            TO1_LOG("%s: %s (%s) from %s tid=%lu cam=%.1f,%.1f,%.1f ra=%s bt=%s\n",
                Category(idx), kNames[idx], ab, WhoName(who),
                static_cast<unsigned long>(engine::thread::CurrentId()),
                static_cast<double>(cam.x), static_cast<double>(cam.y), static_cast<double>(cam.z),
                where, bt);
        }

        template <int I>
        DcValue __fastcall Thunk(int argc, DcValue* argv, std::uint64_t sec)
        {
            Record(I, argc, argv, reinterpret_cast<std::uintptr_t>(__builtin_return_address(0)));
            return g_original[I](argc, argv, sec);
        }

#define TO1_RSLOG_THUNK(i) Thunk<i>
        const DcCallFn kThunks[kN] = {
            TO1_RSLOG_THUNK(0), TO1_RSLOG_THUNK(1), TO1_RSLOG_THUNK(2), TO1_RSLOG_THUNK(3),
            TO1_RSLOG_THUNK(4), TO1_RSLOG_THUNK(5), TO1_RSLOG_THUNK(6), TO1_RSLOG_THUNK(7),
            TO1_RSLOG_THUNK(8), TO1_RSLOG_THUNK(9), TO1_RSLOG_THUNK(10), TO1_RSLOG_THUNK(11),
            TO1_RSLOG_THUNK(12), TO1_RSLOG_THUNK(13), TO1_RSLOG_THUNK(14), TO1_RSLOG_THUNK(15),
            TO1_RSLOG_THUNK(16), TO1_RSLOG_THUNK(17), TO1_RSLOG_THUNK(18), TO1_RSLOG_THUNK(19),
            TO1_RSLOG_THUNK(20), TO1_RSLOG_THUNK(21), TO1_RSLOG_THUNK(22), TO1_RSLOG_THUNK(23),
            TO1_RSLOG_THUNK(24), TO1_RSLOG_THUNK(25), TO1_RSLOG_THUNK(26), TO1_RSLOG_THUNK(27),
            TO1_RSLOG_THUNK(28), TO1_RSLOG_THUNK(29), TO1_RSLOG_THUNK(30), TO1_RSLOG_THUNK(31),
            TO1_RSLOG_THUNK(32), TO1_RSLOG_THUNK(33), TO1_RSLOG_THUNK(34), TO1_RSLOG_THUNK(35),
            TO1_RSLOG_THUNK(36), TO1_RSLOG_THUNK(37), TO1_RSLOG_THUNK(38), TO1_RSLOG_THUNK(39),
        };
#undef TO1_RSLOG_THUNK

        void Install()
        {
            char list[1400];
            int q = 0, hooked = 0;
            list[0] = 0;
            for (int i = 0; i < kN; ++i) {
                g_sid[i] = ToStringId64(kNames[i]);
                if (i >= kVis0 ? g_visOff : g_rslOff)
                    continue;
                DcValue* rec = const_cast<DcValue*>(DcManager::Lookup(g_sid[i]));
                DcCallFn fn = rec ? reinterpret_cast<DcCallFn>(rec->val[SCRIPT_FUNC_INDEX]) : nullptr;
                if (!fn || !engine::ptr::Executable(reinterpret_cast<std::uintptr_t>(fn))) {
                    if (q < static_cast<int>(sizeof list) - 80)
                        q += std::snprintf(list + q, sizeof list - static_cast<std::size_t>(q), " -%s", kNames[i]);
                    continue;
                }
                g_original[i] = fn;
                if (!engine::patch::WritePointer(
                        reinterpret_cast<void**>(&rec->val[SCRIPT_FUNC_INDEX]),
                        reinterpret_cast<void*>(kThunks[i])))
                    continue;
                ++hooked;
                if (q < static_cast<int>(sizeof list) - 80)
                    q += std::snprintf(list + q, sizeof list - static_cast<std::size_t>(q), " +%s", kNames[i]);
            }
            TO1_LOG("rslog/vislog: hooked %d of %d render-settings + level/streaming natives at rec+8 (+ hooked, - not registered):%s\n",
                hooked, kN, list);
        }

        // ---- vislog: per-level loaded / spawned / visible state --------------

        std::uint64_t Call1(std::uint64_t fnSid, std::uint64_t arg)
        {
            DcValue args{};
            args.val[0] = arg;
            return DC::CallRaw(fnSid, 1, args);
        }

        const char* const kSets[] = {
            "tsk-to1-jackson-market-1", "tsk-to1-train-station-1", "tsk-to1-downtown-1",
            "tsk-to1-jackson-suburbs-1", "tsk-to1-outpost-1", "tsk-to1-lodge-1",
            "tsk-to1-hardware-1", "tsk-to1-motel-1", "tsk-to1-hillcrest-stores-1",
            "tsk-to1-tv-station-1", "tsk-to1-p1-bookstore-1", "tsk-to1-wilds-houses-1",
            "tsk-to1-capitol-shops-1", "tsk-to1-into-the-city-1", "tsk-to1-overpass-1",
            "tsk-to1-chase-1",
        };
        constexpr int kSetsN = static_cast<int>(sizeof kSets / sizeof *kSets);
        const char* const kVisGetters[] = { "is-level-visible?", "level-visible?", "is-level-active?" };

        struct VisState {
            std::uint64_t at = 0;
            std::uint64_t pickAt = 0;
            int pick = -2;
            int np = 0;
            std::uint8_t prev[64] = {};
            std::uint64_t prevSid[64] = {};
            std::uint64_t getter = 0;
        };
        VisState g_vis;

        LevelSetList* SetList(const char* setName)
        {
            const DcValue* rec = DcManager::Lookup(ToStringId64(setName));
            if (!rec || !rec->val[SCRIPT_FUNC_INDEX])
                return nullptr;
            const auto* set = reinterpret_cast<const LevelSet*>(rec->val[SCRIPT_FUNC_INDEX]);
            if (!engine::ptr::Readable(set, sizeof *set))
                return nullptr;
            LevelSetList* list = set->levels;
            if (!list || !engine::ptr::Readable(list, sizeof *list))
                return nullptr;
            if (!list->entries || list->count > 64
                || !engine::ptr::ReadableArray(list->entries, list->count))
                return nullptr;
            return list;
        }

        void VisPick()
        {
            int pick = -1;
            for (int k = 0; k < kSetsN && pick < 0; ++k) {
                LevelSetList* list = SetList(kSets[k]);
                if (!list)
                    continue;
                for (std::uint32_t i = 0; i < list->count; ++i) {
                    const LevelSetEntry* e = list->entries[i];
                    if (!e || !engine::ptr::Readable(e, sizeof *e))
                        continue;
                    const std::uint64_t loaded = LEVEL::IS_LOADED(e->sid);
                    if (loaded && loaded != static_cast<std::uint64_t>(-1)) {
                        pick = k;
                        break;
                    }
                }
            }
            if (pick != g_vis.pick) {
                TO1_LOG("vislog: level set %s\n", pick >= 0 ? kSets[pick] : "none loaded");
                g_vis.np = 0;
            }
            g_vis.pick = pick;
            if (!g_vis.getter) {
                for (const char* name : kVisGetters) {
                    const DcValue* rec = DcManager::Lookup(ToStringId64(name));
                    if (rec && rec->val[SCRIPT_FUNC_INDEX]) {
                        g_vis.getter = ToStringId64(name);
                        TO1_LOG("vislog: visibility getter %s registered\n", name);
                        break;
                    }
                }
            }
        }

        void VisTick()
        {
            if (g_visOff)
                return;
            const std::uint64_t now = engine::frame::Ms();
            if (now - g_vis.at < 250)
                return;
            g_vis.at = now;
            if (g_vis.pick == -2 || now - g_vis.pickAt > 5000) {
                g_vis.pickAt = now;
                VisPick();
            }
            if (g_vis.pick < 0)
                return;
            LevelSetList* list = SetList(kSets[g_vis.pick]);
            if (!list)
                return;
            for (std::uint32_t i = 0; i < list->count; ++i) {
                const LevelSetEntry* e = list->entries[i];
                if (!e || !engine::ptr::Readable(e, sizeof *e))
                    continue;
                const std::uint64_t loaded = LEVEL::IS_LOADED(e->sid);
                const std::uint64_t spawned = Call1(ToStringId64("is-level-fully-spawned?"), e->sid);
                const std::uint64_t visible = g_vis.getter ? Call1(g_vis.getter, e->sid) : 0;
                const std::uint8_t st = static_cast<std::uint8_t>(
                    (loaded && loaded != static_cast<std::uint64_t>(-1))
                    | ((spawned && spawned != static_cast<std::uint64_t>(-1)) << 1)
                    | ((visible && visible != static_cast<std::uint64_t>(-1)) << 2));
                int k = 0;
                while (k < g_vis.np && g_vis.prevSid[k] != e->sid)
                    ++k;
                if (k == g_vis.np) {
                    if (g_vis.np >= 64)
                        continue;
                    ++g_vis.np;
                    g_vis.prevSid[k] = e->sid;
                    g_vis.prev[k] = 0xff;
                }
                if (g_vis.prev[k] == st)
                    continue;
                const std::uint8_t old = g_vis.prev[k];
                const char* nm = (e->name && engine::ptr::Readable(e->name, 8)) ? e->name : "?";
                (void)old; (void)nm;   // logged only
                Vector3 cam{};
                engine::rsz::Camera(cam);
                TO1_LOG("vislog: level %s %s%s%s -> %s%s%s (loaded/spawned/visible) cam=%.1f,%.1f,%.1f\n",
                    nm,
                    old == 0xff ? "?" : (old & 1) ? "L" : "-",
                    old == 0xff ? "" : (old & 2) ? "S" : "-",
                    old == 0xff || !g_vis.getter ? "" : (old & 4) ? "V" : "-",
                    (st & 1) ? "L" : "-", (st & 2) ? "S" : "-",
                    g_vis.getter ? ((st & 4) ? "V" : "-") : "",
                    static_cast<double>(cam.x), static_cast<double>(cam.y), static_cast<double>(cam.z));
                g_vis.prev[k] = st;
            }
        }

        // ---- vistrace: the camera on movement --------------------------------

        void VisTrace(bool inMatch)
        {
            static std::uint64_t at = 0;
            static float prev[3] = { 1e9f, 0.0f, 0.0f };
            if (!inMatch) {
                prev[0] = 1e9f;
                return;
            }
            const std::uint64_t now = engine::frame::Ms();
            if (now - at < 100 || !engine::rsdiag::TrackingOn()
                || engine::flag::Present("t2r-no-vistrace.txt"))
                return;
            at = now;
            float cp[3], cd[3];
            if (!net::match::nametag::CamPosDir(cp, cd))
                return;
            if (::engine::math::Abs(cp[0] - prev[0]) + ::engine::math::Abs(cp[1] - prev[1])
                + ::engine::math::Abs(cp[2] - prev[2]) < 0.05f)
                return;
            std::memcpy(prev, cp, sizeof prev);
            TO1_LOG("vistrace: cam=%.2f,%.2f,%.2f dir=%.2f,%.2f,%.2f\n",
                static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]),
                static_cast<double>(cd[0]), static_cast<double>(cd[1]), static_cast<double>(cd[2]));
        }

    } // namespace

    void RecentSources(char* out, std::size_t cap) noexcept
    {
        if (!out || !cap)
            return;
        out[0] = 0;
        if (g_rslOff != 0)
            return;
        const std::uint64_t now = engine::frame::Ms();
        std::size_t q = 0;
        std::lock_guard<std::mutex> lock(g_lock);
        for (int i = 0; i < kSlots && q + 160 < cap; ++i) {
            const Entry& e = g_table[i];
            if (!e.key || now - e.t0 > kRecentMs)
                continue;
            const char* nm = Sym(e.last[0]);
            q += static_cast<std::size_t>(std::snprintf(out + q, cap - q, " %s(%s)[%s] x%d",
                kNames[e.slot], nm ? nm : "-",
                e.who == kWhoOurs ? "ours" : e.who == kWhoTick ? "tick" : "script", e.n));
        }
    }

    void Tick(bool inMatch)
    {
        static bool installed = false;
        static std::uint64_t lastSum = 0;

        if (g_rslOff < 0) {
            g_rslOff = engine::flag::Present("t2r-no-rslog.txt") || !engine::rsdiag::TrackingOn();
            TO1_LOG("rslog: %s\n", g_rslOff
                ? "off (t2r-no-rslog.txt)"
                : "on (every render-settings native with its caller; t2r-no-rslog.txt = off)");
        }
        if (g_visOff < 0) {
            g_visOff = engine::flag::Present("t2r-no-vislog.txt") || !engine::rsdiag::TrackingOn();
            TO1_LOG("vislog: %s\n", g_visOff
                ? "off (t2r-no-vislog.txt)"
                : "on (level load/unload/visibility natives + level-set state changes; t2r-no-vislog.txt = off)");
        }
        if (!inMatch)
            return;

        if (!g_tickTid.load())
            g_tickTid.store(engine::thread::CurrentId());
        if (!installed) {
            installed = true;
            Install();
        }

        VisTick();
        VisTrace(inMatch);

        const std::uint64_t now = engine::frame::Ms();
        if (now - lastSum < 1000)
            return;
        lastSum = now;

        Entry flush[8];
        int nf = 0;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            for (int i = 0; i < kSlots && nf < 8; ++i) {
                if (g_table[i].n > 1 && now - g_table[i].t0 >= kWindowMs) {
                    flush[nf++] = g_table[i];
                    g_table[i].n = 0;
                }
            }
        }
        for (int i = 0; i < nf; ++i)
            LogRepeat(flush[i]);
    }

    void Reset()
    {
        g_vis = VisState{};
    }

} // namespace engine::rslog
