// meleefov.cpp - the FOV option through melee + cinematic cameras
// (port of tools/ext/meleefov.c to the mod's engine seams).
//
// Engine facts (from the ext): the PC "Field of View" option is a global scale
// (0.75..1.25) on the 73.74 default; an fov handed to override-fov is FINAL, so
// every fixed fov ignores the option unless scaled here. We learn the user's
// normal gameplay fov (steady, not aiming, not in any melee/cinematic window),
// hold it through melee, scale cinematic fixed fovs by tan(base/2)/tan(default/2),
// and release back to the engine.
//
// Log "meleefov:". Opt-out t2r-no-melee-fov.txt. Not runtime-verified.

#include "gameplay/melee/meleefov.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/melee-pullout-bridge.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-spcam.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::meleefov {

    namespace {

        uint64_t NowMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        float g_base = 0.0f;          // the user's normal gameplay fov (0 = not sampled yet)
        float g_ratio = 1.0f;         // tan(base/2) / tan(default/2)
        bool  g_hold = false;         // we hold the fov (override every frame)
        float g_held = 0.0f, g_lastSet = 0.0f;
        uint64_t g_winMs = 0;         // last tick the melee state was true
        uint64_t g_meleeMs = 0;
        uint64_t g_busy37 = 0;        // ps37: last tick any melee camera state existed
        float g_prev = 0.0f;
        int   g_stab = 0;
        int   g_logged = 0, g_relLog = 0, g_winLogged = 0, g_scaleLogged = 0;

        // v5-spcam pin fov block (SP wall pin 75 -> 66 -> 64 -> 62)
        bool  g_pinActive = false, g_pinOut = false;
        int   g_pinLvl = -1;
        float g_pinHeld = 0.0f, g_pinMin = 999.0f;

        float g_cineFov = 0.0f;

        bool Off()
        {
            static int v = -1; static uint64_t at = 0;
            const uint64_t now = NowMs();
            if (v < 0 || now - at >= 2000) {
                at = now ? now : 1;
                v = engine::flag::Present("t2r-no-melee-fov.txt") ? 1 : 0;
            }
            return v != 0;
        }

        // SP's fov (against its 70.1 gameplay fov) on this user's base
        float PinTanFov(float spDeg)
        {
            const float r = std::tan(spDeg * 0.5f * 3.14159265f / 180.0f)
                          / std::tan(70.1f * 0.5f * 3.14159265f / 180.0f);
            return 2.0f * std::atan(std::tan(g_base * 0.5f * 3.14159265f / 180.0f) * r)
                 * 180.0f / 3.14159265f;
        }

        // ps38: a steady fov more than 2 deg off default x option scale is not the user's
        bool Plausible(float f)
        {
            const float gs = FovGlobalScale();
            if (!(gs > 0.5f && gs < 1.6f)) return true;   // the scale is unreadable: the old rule
            const bool ok = std::fabs(f - kDefaultFov * gs) <= 2.0f;
            if (!ok) {
                static int nl = 0;
                if (nl++ < 20)
                    TO1_LOG("meleefov: ps38 - a steady fov of %.2f is not the user's (option scale %.3f = %.2f): not learnt as the base",
                        static_cast<double>(f), static_cast<double>(gs), static_cast<double>(kDefaultFov * gs));
            }
            return ok;
        }

        void Step(bool meleeActive, bool cinematic, float dt)
        {
            const uint64_t now = NowMs();
            if (!Live()) {
                g_hold = false;
                g_logged = g_winLogged = g_relLog = g_scaleLogged = 0;
                g_stab = 0;
                return;
            }
            if (!(dt > 0.0f)) dt = 1.0f / 60.0f;
            if (dt > 0.1f) dt = 0.1f;

            // an authored cinematic camera owns the view: only scale its fixed fov
            if (cinematic) {
                if (g_cineFov > 20.0f) OverrideFov(Scale(g_cineFov));
                g_hold = false;
                return;
            }

            // v5-spcam: the wall pin's fov (75 -> 66 -> 64 -> 62), then back to the
            // normal flow. PinFovState is the pin camera owner's seam.
            int bl = 0;
            const bool pin = g_base > 0.0f && !XcamOn() && PinFovState(&bl);
            if (pin || g_pinOut) {
                float want = 0.0f, tau = 0.3f;
                if (pin) {
                    const int lvl = bl >= 3 ? 3 : bl;
                    static const float kSpf[4] = { 75.0f, 66.0f, 64.0f, 62.0f };
                    if (!g_pinActive) {
                        const float fe = CameraFov();
                        g_pinHeld = fe > 0.0f ? fe : g_base;
                        g_pinMin = 999.0f; g_pinLvl = -1;
                        TO1_LOG("pinfov: on, engine fov %.2f, user base %.2f",
                            static_cast<double>(g_pinHeld), static_cast<double>(g_base));
                    }
                    want = PinTanFov(kSpf[lvl]);
                    tau = (g_pinLvl >= 0 && lvl > g_pinLvl) ? 0.08f : 0.3f;
                    const float c44 = S44fWant();
                    if (c44 > 20.0f) { want = c44; tau = 0.35f; }
                    if (lvl != g_pinLvl) {
                        g_pinLvl = lvl;
                        TO1_LOG("pinfov: blow %d -> fov %.2f (SP %.0f)", bl,
                            static_cast<double>(want), static_cast<double>(kSpf[lvl]));
                    }
                    g_pinActive = true; g_pinOut = true;
                } else {
                    const float tb = std::tan(g_base * 0.5f * 3.14159265f / 180.0f)
                                   * (1.0f + (kSpmFov - 1.0f) * SpmWeight());
                    want = 2.0f * std::atan(tb) * 180.0f / 3.14159265f;
                    tau = 0.25f; g_pinActive = false;
                }
                g_pinHeld += (want - g_pinHeld) * (1.0f - std::exp(-dt / tau));
                if (g_pinHeld < g_pinMin) g_pinMin = g_pinHeld;
                g_hold = true;
                if (!pin && std::fabs(g_pinHeld - want) < 0.15f) {
                    g_pinOut = false;
                    TO1_LOG("pinfov: off, fov back to %.2f (lowest %.2f)",
                        static_cast<double>(g_pinHeld), static_cast<double>(g_pinMin));
                } else {
                    g_lastSet = g_pinHeld;
                    OverrideFov(g_pinHeld);
                    return;
                }
            } else if (g_pinActive || g_pinOut) {
                g_pinActive = g_pinOut = false;
            }

            // ps37: the user's fov is learnt only after 5 s without any melee camera
            // state of ours or the engine's.
            if (MduEngaged() || SpmWeight() > 0.001f || XcamOn() || PcamWeight() > 0.001f
                || Downed() || g_hold || g_pinActive || g_pinOut)
                g_busy37 = now;
            if (OtherOwner()) { g_hold = false; g_stab = 0; return; }

            float f = CameraFov();
            if (g_hold && f > 0.0f && std::fabs(f - g_lastSet) < 0.03f) f = 0.0f;   // our own value coming back

            const bool melee = meleeActive || CameraIsMelee() || InMeleeAttack() || FeelKickActive();
            if (melee) { g_winMs = now; g_meleeMs = now; }
            const bool win = melee
                || (g_winMs && now - g_winMs < static_cast<uint64_t>(kTailS * 1000.0f))
                || SpmWeight() > 0.02f;

            if (!g_hold && g_relLog && f > 0.0f) {   // first free frame after a release
                g_relLog = 0;
                TO1_LOG("meleefov: released, engine fov %.2f vs held %.2f (base %.2f)",
                    static_cast<double>(f), static_cast<double>(g_held), static_cast<double>(g_base));
            }

            if (!win && !g_hold) {   // normal play: learn the user's fov (steady, not aiming)
                if (f > 0.0f) {
                    const bool aim = Aiming();
                    if (!aim && std::fabs(f - g_prev) < 0.05f) g_stab++; else g_stab = 0;
                    g_prev = f;
                    // ps35: a value within 0.3 deg of what we set last is ours, not the user's.
                    if (g_stab >= 10 && !aim
                        && std::fabs(f - g_base) > 0.02f
                        && std::fabs(f - g_lastSet) > 0.3f
                        && (!g_busy37 || now - g_busy37 > 5000)
                        && (!g_winMs || now - g_winMs > 5000)
                        && Plausible(f)) {
                        g_base = f;
                        g_ratio = std::tan(f * 0.5f * 3.14159265f / 180.0f)
                                / std::tan(kDefaultFov * 0.5f * 3.14159265f / 180.0f);
                        if (!g_logged) {
                            g_logged = 1;
                            TO1_LOG("meleefov: user fov %.2f (default %.2f, ratio %.3f, FOV Global Scale %.3f)",
                                static_cast<double>(f), static_cast<double>(kDefaultFov),
                                static_cast<double>(g_ratio), static_cast<double>(FovGlobalScale()));
                        }
                    }
                }
                return;
            }

            if (Off() || !(g_base > 0.0f)) { g_hold = false; return; }

            if (!g_hold) {   // melee starts: hold the user's fov, eased from the engine's value
                g_hold = true;
                g_held = f > 0.0f ? f : g_base;
                if (!g_winLogged) {
                    g_winLogged = 1;
                    TO1_LOG("meleefov: melee start, engine fov %.2f, held at user fov %.2f (melee camera %d, attack %d)",
                        static_cast<double>(g_held), static_cast<double>(g_base),
                        CameraIsMelee() ? 1 : 0, InMeleeAttack() ? 1 : 0);
                }
            }
            if (!win) { g_hold = false; g_relLog = 1; return; }

            // SP's melee camera widens 70 -> 75 while the framing weight is up.
            float want = g_base;
            const float mul25 = 1.0f + (kSpmFov - 1.0f) * SpmWeight();
            if (SpmWeight() > 0.001f) {
                const float tb = std::tan(g_base * 0.5f * 3.14159265f / 180.0f) * mul25;
                want = 2.0f * std::atan(tb) * 180.0f / 3.14159265f;
                if (want > g_base + 9.0f) want = g_base + 9.0f;
            }
            const float tau = want > g_held ? 0.05f : 0.12f;   // ps23: faster on the way up
            g_held += (want - g_held) * (1.0f - std::exp(-dt / tau));
            g_lastSet = g_held;
            OverrideFov(g_held);
        }

    } // namespace

    bool On() noexcept { return !Off(); }

    void Tick(float dt) { Step(false, false, dt); }

    void Apply(bool meleeActive, bool cinematic, float dt) { Step(meleeActive, cinematic, dt); }

    float CurrentFov() noexcept { return g_lastSet; }
    float Base() noexcept { return g_base; }
    float Ratio() noexcept { return g_ratio; }
    bool  HoldActive() noexcept { return g_hold; }

    float Scale(float f) noexcept
    {
        if (!(g_base > 0.0f) || std::fabs(g_ratio - 1.0f) < 0.002f) return f;
        float r = 2.0f * std::atan(std::tan(f * 0.5f * 3.14159265f / 180.0f) * g_ratio)
                * 180.0f / 3.14159265f;
        if (r < 15.0f) r = 15.0f;
        if (r > 130.0f) r = 130.0f;
        if (!g_scaleLogged) {
            g_scaleLogged = 1;
            TO1_LOG("meleefov: cinematic fov %.1f -> %.1f for this user (base %.2f, ratio %.3f)",
                static_cast<double>(f), static_cast<double>(r),
                static_cast<double>(g_base), static_cast<double>(g_ratio));
        }
        return r;
    }

    float GameFov(float engineFov) noexcept
    {
        if (g_pinActive) return g_pinHeld;   // a takedown / escape camera starting out of a pin
        return (g_hold && g_base > 0.0f) ? g_base : engineFov;
    }

    void SetCinematicFov(float deg) noexcept { g_cineFov = deg; }

    void Reset()
    {
        g_base = 0.0f; g_ratio = 1.0f;
        g_hold = false; g_held = g_lastSet = 0.0f;
        g_winMs = g_meleeMs = g_busy37 = 0;
        g_prev = 0.0f; g_stab = 0;
        g_logged = g_relLog = g_winLogged = g_scaleLogged = 0;
        g_pinActive = g_pinOut = false; g_pinLvl = -1; g_pinHeld = 0.0f; g_pinMin = 999.0f;
        g_cineFov = 0.0f;
    }

    // ---- native seams (engine / other camera owners) -------------------
    float CameraFov() noexcept
    {
        const uint64_t raw = DC::Call<"camera-get-fov-degrees">();
        if (raw == ~0ULL) return 0.0f;
        float f = 0.0f;
        std::memcpy(&f, &raw, sizeof f);
        return (f > kMinReadFov && f < kMaxReadFov) ? f : 0.0f;
    }
    bool CameraIsMelee() noexcept
    {
        const uint64_t r = DC::Call<"is-current-camera-melee?">();
        return r != ~0ULL && (r & 0xff) != 0;
    }
    bool InMeleeAttack() noexcept
    {
        const uint64_t r = DC::Call<"is-in-melee-attack">(SID("player"));
        return r != ~0ULL && (r & 0xff) != 0;
    }
    bool Aiming() noexcept
    {
        const uint64_t r = PLAYER::IS_AIMING();
        return r != ~0ULL && (r & 0xff) != 0;
    }
    bool Live() noexcept { return net::match::liveness::Live(); }
    bool OtherOwner() noexcept
    {
        // an execution / ctxdown / downed camera owns the fov. A duel's own -hit
        // pairs keep the melee fov, so only a non-duel psync pair counts.
        if (net::match::downed::IsDown()) return true;
        if (net::anim::psync::Active() && net::anim::psync::Role() != 1) return true;
        if (XcamOn() && !SpmWeight()) return true;
        return false;
    }
    bool MduEngaged() noexcept { return net::anim::paired::Active() || net::anim::psync::Active(); }
    float SpmWeight() noexcept { return melee_spcam::Weight(); }
    bool XcamOn() noexcept
    {
        if (net::match::melee_pullout_bridge::CameraActive()) return true;
        return net::anim::paired::Active() && !net::anim::psync::Active();
    }
    float PcamWeight() noexcept { return melee_duel_pin::Active() ? 1.0f : 0.0f; }
    bool Downed() noexcept { return net::match::downed::IsDown(); }
    bool FeelKickActive() noexcept { return false; } // no kick-live accessor exported by melee-feel yet
    float FovGlobalScale() noexcept { return 0.0f; } // the PC option's global scale is not exposed natively
    void OverrideFov(float deg) noexcept { CAMERA::OVERRIDE_FOV(deg); }
    bool PinFovState(int* blows) noexcept
    {
        // the free-swing SP framing has no pin/takedown camera in this checkout
        if (blows) *blows = 0;
        return false;
    }
    float S44fWant() noexcept { return 0.0f; }

} // namespace gameplay::meleefov
