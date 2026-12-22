// rsdump.cpp - the full render-settings dump (port of rsdump.c).
//
// xlog cuts repeated lines, so RSZFULL / RSZLFULL lose most keys; this writes
// its own file (t2r-rsdump.txt next to the exe), never through the log.
//
// Log file lines "T <ms> cam x y z vram used/budget MB rs-level <n>", "C <key>
// <old> -> <new>" and "F <key> <value> p1def <Part I default>". Opt-out
// t2r-no-rsdump.txt.

#include "engine/core/math.hpp"
#include "net/audio/world/p1-regions.hpp"
#include "engine/core/diag/rsdump.hpp"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/diag/mem-probe.hpp"
#include "engine/core/diag/rsdiag.hpp"
#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/presentation/nametag.hpp"
#include "sid/sid.hpp"

#if __has_include("rsdump_keys.h")
#include "rsdump_keys.h"
#else
struct RsdumpKeyFallback {
    const char* name;
    float p1def;
    int is_int;
};
static const RsdumpKeyFallback g_rsdump_keys[1] = {};
#define RSDUMP_N 0
#endif

namespace engine::rsdump {

    namespace {

        constexpr std::uint64_t kSampleMs = 500;
        constexpr std::uint64_t kFullMs = 10000;
        constexpr std::uint64_t kBytesPerMb = 1ull << 20;

        struct State {
            bool have = false;
            std::uint64_t fullAt = 0;
            std::uint64_t sid[RSDUMP_N > 0 ? RSDUMP_N : 1] = {};
            float prev[RSDUMP_N > 0 ? RSDUMP_N : 1] = {};
        };
        State g;
        FILE* g_file = nullptr;

        bool Off()
        {
            return !engine::rsdiag::TrackingOn() || engine::flag::Present("t2r-no-rsdump.txt");
        }

        FILE* File()
        {
            if (g_file)
                return g_file;
            char path[512];
            if (!engine::exe_side::FullPath("t2r-rsdump.txt", path, static_cast<int>(sizeof path)))
                return nullptr;
            g_file = std::fopen(path, "ab");
            if (g_file)
                std::fprintf(g_file, "# rsdump start (tick %llu)\r\n",
                    static_cast<unsigned long long>(engine::frame::Ms()));
            return g_file;
        }

        void Sample(int i, float& out)
        {
            DcValue args{};
            args.val[0] = g.sid[i];
            const std::uint64_t r = DC::CallRaw(ToStringId64("get-render-setting-value-float"), 1, args);
            if (r == static_cast<std::uint64_t>(-1)) {
                out = NAN;
                return;
            }
            const std::uint32_t u = static_cast<std::uint32_t>(r);
            // int keys: the getter's raw low 32 bits read as an integer
            out = g_rsdump_keys[i].is_int
                ? static_cast<float>(static_cast<std::int32_t>(u))
                : floatFromUint64(r);
        }

    } // namespace

    void Tick(bool inMatch)
    {
        static std::uint64_t at = 0;
        if (!inMatch) {
            g.have = false;
            if (g_file)
                std::fflush(g_file);
            return;
        }
        const std::uint64_t now = engine::frame::Ms();
        if (now - at < kSampleMs || Off())
            return;
        at = now;

        float cp[3], cd[3];
        if (!net::match::nametag::CamPosDir(cp, cd))
            return;

        FILE* f = File();
        if (!f)
            return;
        if (!g.sid[0])
            for (int i = 0; i < RSDUMP_N; ++i)
                g.sid[i] = ToStringId64(g_rsdump_keys[i].name);

        static float v[RSDUMP_N > 0 ? RSDUMP_N : 1];
        for (int i = 0; i < RSDUMP_N; ++i)
            Sample(i, v[i]);

        const engine::mem_probe::VramNow vram = engine::mem_probe::VramState();
        char head[200];
        std::snprintf(head, sizeof head,
            "T %llu cam %.2f %.2f %.2f vram %llu/%llu MB rs-level %d",
            static_cast<unsigned long long>(now),
            static_cast<double>(cp[0]), static_cast<double>(cp[1]), static_cast<double>(cp[2]),
            vram.ok ? static_cast<unsigned long long>(vram.used / kBytesPerMb) : 0ull,
            vram.ok ? static_cast<unsigned long long>(vram.budget / kBytesPerMb) : 0ull,
            net::audio::p1_regions::Level());   // 0 while the Part I Bookstore level is loaded

        const bool full = !g.have || now - g.fullAt >= kFullMs;
        bool headed = false;
        if (full) {
            g.fullAt = now;
            std::fprintf(f, "%s full\r\n", head);
            headed = true;
            for (int i = 0; i < RSDUMP_N; ++i)
                std::fprintf(f, "F %s %g p1def %g\r\n", g_rsdump_keys[i].name,
                    static_cast<double>(v[i]), static_cast<double>(g_rsdump_keys[i].p1def));
        }

        if (g.have) {
            for (int i = 0; i < RSDUMP_N; ++i) {
                const float a = g.prev[i], b = v[i];
                if (std::isnan(a) && std::isnan(b))
                    continue;
                if (!std::isnan(a) && !std::isnan(b)
                    && ::engine::math::Abs(a - b) <= 0.0005f * ::engine::math::Abs(a) + 1e-6f)
                    continue;
                if (!headed) {
                    std::fprintf(f, "%s\r\n", head);
                    headed = true;
                }
                std::fprintf(f, "C %s %g -> %g\r\n", g_rsdump_keys[i].name,
                    static_cast<double>(a), static_cast<double>(b));
            }
        }

        if (headed)
            std::fflush(f);
        std::memcpy(g.prev, v, sizeof(float) * static_cast<std::size_t>(RSDUMP_N));
        g.have = true;
    }

    void Reset()
    {
        g = State{};
    }

} // namespace engine::rsdump
