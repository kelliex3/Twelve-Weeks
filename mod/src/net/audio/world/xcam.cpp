// ported from tools/ext/t2r-ext.c (the xcam_start role-2 audio routing)

#include "net/audio/world/xcam.hpp"


#include <cstdio>
#include <cstring>

namespace net::audio::xcam {

    namespace {
        Sink* g_sink = nullptr;
        const xcam_track::core::Track* g_tracks = nullptr;
        int g_tracksN = 0;

        template<typename... A>
        void Log(const char* fmt, A... args)
        {
            if (!g_sink)
                return;
            char buf[192];
            std::snprintf(buf, sizeof buf, fmt, args...);
            g_sink->Log(buf);
        }
    }

    bool Contains(const char* name, const char* needle) noexcept
    {
        if (!name || !needle || !*needle)
            return false;
        for (const char* p = name; *p; ++p) {
            const char* a = p;
            const char* b = needle;
            while (*b && *a == *b) {
                ++a;
                ++b;
            }
            if (!*b)
                return true;
        }
        return false;
    }

    Result Route(int role, const char* name, bool upgradedOneShot) noexcept
    {
        Result out;
        if (role != static_cast<int>(Role::kVictim))
            return out;
        const bool upg = (upgradedOneShot && role == static_cast<int>(Role::kVictim))
            || Contains(name, "pipe-mod");
        const bool shiv = Contains(name, "shiv") && !Contains(name, "ground-execution");
        const bool ctxdown = Contains(name, "ctxdown");
        if (!upg && !(shiv || ctxdown))
            out.execMusic = true;
        else if (shiv && !ctxdown)
            out.shiv = true;
        else if (upg)
            out.upgraded = true;
        Log("xcam: role %d %s -> %s%s%s", role, name ? name : "?",
            out.execMusic ? "exec music" : out.shiv ? "shiv sting" : out.upgraded ? "upgraded (none)" : "none",
            upg ? " [upg]" : "", ctxdown ? " [ctxdown]" : "");
        return out;
    }

    void SetSink(Sink* sink) noexcept { g_sink = sink; }
    Sink* SinkInstance() noexcept { return g_sink; }

    void Dispatch(int role, const char* name, float killS, bool upgradedOneShot)
    {
        const Result r = Route(role, name, upgradedOneShot);
        if (!g_sink)
            return;
        if (r.execMusic)
            g_sink->Exec(killS);
        else if (r.shiv)
            g_sink->Shiv(name);
        else if (r.upgraded)
            g_sink->Upgraded(name);
    }

    void SetTracks(const xcam_track::core::Track* tracks, int n) noexcept
    {
        g_tracks = tracks;
        g_tracksN = tracks && n > 0 ? n : 0;
    }

    int TrackCount() noexcept { return g_tracksN; }

    bool CameraAt(const char* move, int role, int cam, float moveSec, float durSec,
                  float outCam[3], float outLook[3], float& fov, float& roll,
                  float& blend) noexcept
    {
        const int i = xcam_track::core::FindTrack(g_tracks, g_tracksN, move, role, cam);
        if (i < 0) return false;
        const xcam_track::core::Track& t = g_tracks[i];
        if (!xcam_track::core::Sample(t, moveSec, outCam, outLook, fov, roll))
            return false;
        blend = xcam_track::core::BlendWeight(t, moveSec, durSec);
        return true;
    }

    void ApplyCamera(CameraInput& io, CameraState& st) noexcept
    {
        // The ext order: the lens guard first, the head floor after it.
        xcam_track::core::LensPull(io.loc, io.pivot, io.clearDist, io.fanValid,
                                   io.dt, st.lens);
        xcam_track::core::HeadFloor(io.loc, io.head, io.framingWeight, io.headFresh);
    }

    void Reset()
    {
        // The track registry is installed once; a match reset only drops the
        // routing state.
        g_tracks = nullptr;
        g_tracksN = 0;
    }

} // namespace net::audio::xcam
