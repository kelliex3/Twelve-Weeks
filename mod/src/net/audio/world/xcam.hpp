#pragma once

#include "net/audio/world/xcam-track-core.hpp"

// Ported from tools/ext/t2r-ext.c's xcam_start *routing* (the role-2 branch around
// ExecmusStart / ShivdrumStart / ShivstingStart). Pure core: the camera itself, its tracks and
// the final render-camera hook are NOT ported; this is only the decision of which victim-side
// audio feature a started pair feeds.
//
// The authored-camera *sampling* is ported in xcam-track-core.hpp (track
// selection, key interpolation, blend weight). SCOPE-OUT (camera body): the
// ext camera is the icam_filter / xcam_start code inside t2r-ext.c and the mod
// has no native xcam camera hook; the tracks themselves are the private
// xcam_tracks.h (tools/ext/GENERATED.md). Only the audio routing has a native
// equivalent today.
//
// Ext rules kept verbatim:
//   * role 2 (the victim's client) only;
//   * xc_upg  = (an upgraded one-shot on our client) || the name contains "pipe-mod" -- an
//               upgraded pipe-mod finisher is a down, not a special execution;
//   * xc_shiv = the name contains "shiv" but not "ground-execution" -- a ground shiv execution
//               gets the normal special-execution music;
//   * victim + !upg + !(xc_shiv || "ctxdown") -> exec music;
//   * victim + xc_shiv + !"ctxdown" -> shiv drums + shock sting;
//   * victim + upg -> neither.

namespace net::audio::xcam {

    enum class Role : int { kNone = 0, kAttacker = 1, kVictim = 2 };

    struct Result {
        bool execMusic = false;
        bool shiv      = false;
        bool upgraded  = false;
    };

    // strstr with a null-safe haystack (ext's `name && strstr(...)` guards).
    bool Contains(const char* name, const char* needle) noexcept;

    Result Route(int role, const char* name, bool upgradedOneShot) noexcept;

    struct Sink {
        virtual ~Sink() = default;
        virtual void Exec(float killS) = 0;
        virtual void Shiv(const char* name) = 0;
        virtual void Upgraded(const char* name) = 0;
        virtual void Log(const char* line) = 0;
    };
    void SetSink(Sink* sink) noexcept;
    Sink* SinkInstance() noexcept;

    // Route() then dispatch through the sink (inert until a bridge is installed).
    void Dispatch(int role, const char* name, float killS, bool upgradedOneShot);

    // ---- authored camera tracks ------------------------------------------------------
    // The registry an xcam_tracks.h adapter installs into (null / 0 = procedural
    // cameras). The track type is xcam-track-core's, not the private header's.
    void SetTracks(const xcam_track::core::Track* tracks, int n) noexcept;
    int  TrackCount() noexcept;

    // The authored camera for a move at `moveSec` of a `durSec` move: selected
    // track, sampled position / look / fov / roll and its blend weight. false =
    // no track (keep the procedural camera).
    bool CameraAt(const char* move, int role, int cam, float moveSec, float durSec,
                  float outCam[3], float outLook[3], float& fov, float& roll,
                  float& blend) noexcept;

    // One camera frame for a future camera-write owner: the ps44 head floor
    // then the lens-guard pull-in. `loc` is {pos3, quat4, ...}; the caller
    // supplies the body pivot / head and the collision fan answer.
    struct CameraInput {
        float loc[8]{};
        float head[3]{};
        float pivot[3]{};
        float framingWeight = 0.0f;
        bool  headFresh = false;
        float clearDist = 9.0f;
        bool  fanValid = false;
        float dt = 0.0f;
    };
    struct CameraState {
        xcam_track::core::LensState lens{};
    };
    // Runs LensPull then HeadFloor on `io.loc` in place (the ext's order).
    void ApplyCamera(CameraInput& io, CameraState& st) noexcept;

    // ---- camera-write owner ----------------------------------------------------------
    // CameraTick (game thread) publishes the correction inputs; InstallCameraFilter
    // registers the render-thread filter that runs ApplyCamera on the final camera
    // locator. Both are inert unless t2r-xcam-write.txt exists.
    void CameraTick(uint64_t nowMs);
    void InstallCameraFilter();

    void Reset();

} // namespace net::audio::xcam
