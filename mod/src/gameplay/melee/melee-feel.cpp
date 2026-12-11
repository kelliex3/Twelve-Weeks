// melee_feel.c - SP melee camera kick for attacker / victim / whiff (render camera only).
// The MFK32 measured camera shake curve (roll + pitch, one side, no yaw) is replayed on the
// render camera per landed blow / whiff; tinnitus overlay via melee_hitfx.c for the victim.
// Opt-out t2r-no-melee-shake.txt; scale t2r-melee-shake-scale.txt; t2r-melee-rumble-probe.txt;
// t2r-ps32-cam-shake-native.txt = engine's own camera-animation-enable.
// Log prefix "meleefeel:".
#include "gameplay/melee/melee-feel.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"
#include "gameplay/melee/melee-hitfx.hpp"
#include "gameplay/melee/melee-spcam.hpp"
#include "gameplay/melee/melee-duel.hpp"

namespace gameplay::melee_feel {

    inline constexpr int   kMaxPeers     = 8;
    inline constexpr float kMhsReach     = 4.5f;   // ext MHS_REACH: a blow from a body this close

    // forward declarations (the native seams are defined at the bottom of the file)
    bool MhsIsBlow(uint64_t w);
    int  MeleeClassOf(uint64_t w, int* twoH);
    int  MeleeHitfxClass(uint64_t w, int* twoH, const char** name);

    // ---- MFK32 measured camera shake curve (roll + pitch, deg per unit scale) ----
    static const float Mfk32[][2] = {
        {0.00f, 0.00f}, {0.02f, 0.38f}, {0.20f, 0.76f}, {0.23f, 0.93f}, {0.23f, 1.10f},
        {-0.06f, 0.65f}, {-0.39f, 0.20f}, {-0.77f, -0.50f}, {-1.13f, -1.21f}, {-1.22f, -1.47f},
        {-1.31f, -1.74f}, {-1.11f, -1.55f}, {-0.89f, -1.33f}, {-0.66f, -1.06f}, {-0.40f, -0.80f},
        {-0.28f, -0.64f}, {-0.17f, -0.48f}, {-0.11f, -0.36f}, {-0.05f, -0.24f}, {-0.03f, -0.14f},
        {-0.02f, -0.04f}, {0.00f, 0.02f}, {0.00f, 0.08f}, {0.00f, 0.08f}, {0.00f, 0.08f},
        {0.00f, 0.06f}, {0.00f, 0.04f}, {0.00f, 0.00f}
    };
    static int Mfk32N() { return (int)(sizeof Mfk32 / sizeof Mfk32[0]); }

    // ext XCAM_KICK: the old 3-column camera kick template (Maya axes: x right, y up, z back)
    static const float XcamKick[][3] = {
        {0.03f, 0.02f, -0.09f}, {0.12f, 0.05f, -0.33f}, {0.18f, 0.21f, -0.65f}, {0.16f, 0.30f, -0.76f}, {0.04f, 0.29f, -0.69f},
        {-0.23f, 0.30f, -0.31f}, {-0.58f, 0.27f, 0.55f}, {-0.92f, 0.18f, 1.09f}, {-1.26f, 0.17f, 1.32f}, {-1.36f, 0.11f, 1.43f}, {-1.26f, 0.14f, 1.15f},
        {-1.10f, 0.15f, 0.94f}, {-0.78f, 0.17f, 0.72f}, {-0.60f, 0.20f, 0.51f}, {-0.48f, 0.21f, 0.37f}, {-0.41f, 0.25f, 0.24f}, {-0.38f, 0.32f, 0.17f},
        {-0.33f, 0.36f, 0.08f}, {-0.29f, 0.37f, 0.03f}, {-0.21f, 0.30f, -0.01f}, {-0.13f, 0.20f, -0.02f}, {-0.05f, 0.09f, -0.01f}, {-0.01f, 0.01f, -0.00f}};
    static int XcamKickN() { return (int)(sizeof XcamKick / sizeof XcamKick[0]); }
    // t2r-ps32-cam-shake-old.txt = the old template (the SP curve is the default)
    bool OldShake() { return engine::flag::Present("t2r-ps32-cam-shake-old.txt"); }

    // ---- scale (t2r-melee-shake-scale.txt) ----
    static float g_mfk_scale = 1.0f;
    static uint64_t g_mfk_scale_at = 0;

    float MfkScale()
    {
        const uint64_t now = NowMs();
        if (!g_mfk_scale_at || now - g_mfk_scale_at >= 2000) {
            g_mfk_scale_at = now ? now : 1;
            FILE* f = fopen("t2r-melee-shake-scale.txt", "r");
            float v = 1.0f;
            if (f) { if (std::fscanf(f, "%f", &v) == 1 && v >= 0.1f && v <= 3.0f && v != g_mfk_scale) g_mfk_scale = v; std::fclose(f); }
            else if (g_mfk_scale != 1.0f) { g_mfk_scale = 1.0f; TO1_LOG("meleefeel: scale back to 1.00"); }
        }
        return g_mfk_scale;
    }

    // ---- opt-out / probe toggles --------------------------------------------------
    int MfkFlag(int which)
    {
        static int v[2] = { -1, -1 }; static uint64_t at = 0;
        const uint64_t now = NowMs();
        if (v[0] < 0 || now - at >= 2000) {
            at = now ? now : 1;
            const char* fn[2] = { "t2r-no-melee-shake.txt", "t2r-melee-rumble-probe.txt" };
            for (int i = 0; i < 2; ++i) {
                FILE* f = fopen(fn[i], "r");
                int o = f != NULL;
                if (f) std::fclose(f);
                if (o != v[i]) {
                    TO1_LOG("meleefeel: %s %s", i ? "rumble probe" : "melee camera shake",
                            i ? (o ? "ON" : "off") : (o ? "OFF (t2r-no-melee-shake.txt)" : "on (attacker kick, victim jolt, light whiff follow-through)"));
                    v[i] = o;
                }
            }
        }
        return v[which];
    }

    bool ShakeNative()
    {
        return engine::flag::Present("t2r-ps32-cam-shake-native.txt");
    }

    // ps32 opt-in probe: engine's own camera-animation-enable.
    int Mfk32Native(float scale)
    {
        static int on = -1, nl = 0; static uint64_t at = 0;
        const uint64_t now = NowMs();
        if (on < 0 || now - at >= 2000) { at = now; int o = ShakeNative() ? 1 : 0;
            if (o != on) TO1_LOG("meleefeel: ps32 native shake probe %s", o ? "ON (t2r-ps32-cam-shake-native.txt): camera-animation-enable(melee-camera-shake, camera-shake-melee-hit-b, 0, scale, 0.1, 1, 1.0)" : "off (the measured curve is replayed)");
            on = o; }
        if (!on) return 0;
        float z = 0.0f, bo = 0.1f, one = 1.0f;
        uint64_t a[7] = { SID("melee-camera-shake"), SID("camera-shake-melee-hit-b"), 0, 0, 0, 1, 0 };
        std::memcpy(&a[2], &z, 4); std::memcpy(&a[3], &scale, 4); std::memcpy(&a[4], &bo, 4); std::memcpy(&a[6], &one, 4);
        uint64_t r = DC::Call<"camera-animation-enable">(7, a);
        static int nl2 = 0; if (LOGCAP(nl2, 40)) TO1_LOG("meleefeel: ps32 native shake camera-animation-enable(scale %.2f) -> %llx%s", (double)scale,
            (unsigned long long)r, r == ~0ULL ? " (not callable here - the measured curve plays)" : "");
        return r != ~0ULL;
    }

    // ---- live kick state ----------------------------------------------------------
    static uint64_t g_mfk_t0[4] = { 0, 0, 0, 0 };
    static float  g_mfk_amp[4] = { 0, 0, 0, 0 };
    static float  g_mfk_roll[4] = { 0, 0, 0, 0 };
    static float  g_mfk_pitch[4] = { 0, 0, 0, 0 };
    static float  g_mfk_yaw[4] = { 0, 0, 0, 0 };
    static bool   g_mfk_on[4] = { false, false, false, false };
    static int    g_mfk_next = 0;

    void MfkAdd(float amp, float roll, float pitch, float yaw)
    {
        float sc = MfkScale();
        amp *= sc;
        if (!(amp > 0.0f)) return;
        // the SP melee framing takes the same contact as a positional hit shake
        gameplay::melee_spcam::NoteHit(amp);
        if (ShakeNative() && Mfk32Native(amp)) return;   // ps32 opt-in probe: the engine's own shake clip played this blow
        int i = g_mfk_next++ & (4 - 1);
        g_mfk_on[i] = false;
        g_mfk_t0[i] = NowMs();
        g_mfk_amp[i] = amp; g_mfk_roll[i] = roll; g_mfk_pitch[i] = pitch; g_mfk_yaw[i] = yaw * sc;
        g_mfk_on[i] = true;
    }

    // render-thread consumer: add live kick rotation to rot; returns 1 = any live
    int MfkRot(uint64_t now, float* rot)
    {
        int live = 0;
        for (int i = 0; i < 4; ++i) {
            if (!g_mfk_on[i]) continue;
            float t = (float)(now - g_mfk_t0[i]), x = t * 60.0f + 1.0f;
            if (t < 0.0f) continue;
            if (!OldShake()) {
                float x2 = t * 60.0f;
                if (x2 > (float)(Mfk32N() - 1)) { g_mfk_on[i] = false; continue; }
                live = 1;
                int k2 = (int)x2; if (k2 < 0) k2 = 0; if (k2 >= Mfk32N() - 1) k2 = Mfk32N() - 2;
                float u2 = x2 - (float)k2;
                float pi2 = Mfk32[k2][0] + (Mfk32[k2 + 1][0] - Mfk32[k2][0]) * u2;
                float ro2 = Mfk32[k2][1] + (Mfk32[k2 + 1][1] - Mfk32[k2][1]) * u2;
                rot[0] += -pi2 * g_mfk_amp[i];
                if (g_mfk_roll[i] != 0.0f) rot[2] += ro2 * g_mfk_amp[i];
                continue;
            }
            if (x > (float)(XcamKickN() - 1)) { g_mfk_on[i] = false; continue; }
            live = 1;
            int k = (int)x; if (k < 0) k = 0; if (k >= XcamKickN() - 1) k = XcamKickN() - 2;
            float u = x - (float)k;
            float m[3];
            for (int j = 0; j < 3; ++j) m[j] = XcamKick[k][j] + (XcamKick[k + 1][j] - XcamKick[k][j]) * u;
            float prof = -m[0] / 1.36f; if (prof < 0.0f) prof = 0.0f;
            rot[0] += -m[0] * g_mfk_amp[i] * (g_mfk_pitch[i] > 0 ? 1.0f : 0.7f);
            rot[1] += m[1] * g_mfk_amp[i] + g_mfk_yaw[i] * prof;
            rot[2] += -m[2] * g_mfk_amp[i] * g_mfk_roll[i];
        }
        return live;
    }

    void MfkRumble(const char* settings)
    {
        static int off = -1; static uint64_t at = 0;
        const uint64_t now = NowMs();
        if (off < 0 || now - at > 3000) { at = now; off = engine::flag::Present("t2r-no-rumble.txt"); }
        if (off) return;
        uint64_t a[2] = { SID(settings), 0 };
        uint64_t r = DC::Call<"start-rumble">(2, a);
        static int nl = 0; if (LOGCAP(nl, 30)) TO1_LOG("meleefeel: rumble %s -> %llx", settings, (unsigned long long)r);
    }

    void MfkRumbleProbe()
    {
        static int tried = 0;
        if (tried >= 3 || !MfkFlag(1)) return;
        tried++;
        uint64_t a[2] = { SID("melee-standing-finisher-medium-rumble-settings"), 0 };
        uint64_t r = DC::Call<"start-rumble">(2, a);
        TO1_LOG("meleefeel: rumble probe start-rumble(melee-standing-finisher-medium-rumble-settings) -> %llx%s",
            (unsigned long long)r, r == ~0ULL ? " (not a callable native here)" : "");
    }

    bool MfkBusy()
    {
        // the camera must be the unmodified game camera and we in a state where a kick is fine
        if (!net::match::liveness::Live()) return true;
        if (net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f) return true;
        // ext: the duel's own -hit pairs keep the SP framing + hit kicks on both screens
        // (counting them as busy was the "melee camera never enables" root cause)
        if (net::anim::paired::Active()) {
            if (!gameplay::melee_duel::IsMduMove(net::anim::paired::Get().move)) return true;
        } else if (net::anim::psync::Active()) return true;
        return false;
    }

    // ---- public API -------------------------------------------------------------
    uint64_t NowMs()
    {
        const double m = engine::frame::NowMs();
        return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
    }

    bool On() noexcept
    {
        return !engine::flag::Present("t2r-no-melee-shake.txt");
    }

    int MfkRotLive(uint64_t now, float* rot)
    {
        return MfkRot(now, rot);
    }

    void MfkAttackerHit(uint32_t slot, uint64_t weapon, float dmg, int heavy)
    {
        static uint64_t last = 0; static int flip = 0, nl = 0;
        if (!(dmg > 0.0f) || !MhsIsBlow(weapon) || !On()) return;
        // ext: only a blow of a running swing / duel pair
        const bool swinging = gameplay::melee_duel::State().swOn ||
            DC::Call<"character-in-melee-attack?">(SID("player")) != 0;
        if (!swinging) return;
        uint64_t now = NowMs();
        if (now - last < 140) return;
        if (MfkBusy()) { if (LOGCAP(nl, 20)) TO1_LOG("meleefeel: attacker blow on slot %u - no kick: busy", slot); return; }
        if (slot < kMaxPeers && NetPlayers::SlotIsFriendly(slot)) return;
        last = now;
        int wpn = MeleeClassOf(weapon, nullptr) >= 0;
        float amp = heavy ? 1.6f : wpn ? 1.1f : 0.8f;
        flip ^= 1;
        if (ShakeNative()) { amp = 1.0f; flip = 1; }
        MfkAdd(amp, flip ? 1.0f : -1.0f, 1.0f, (flip ? 0.4f : -0.4f) * amp);
        MfkRumble(heavy ? "melee-standing-finisher-strong-rumble-settings" : "melee-standing-attack-rumble-settings");
        MfkRumbleProbe();
        if (LOGCAP(nl, 60)) {
            if (ShakeNative()) TO1_LOG("meleefeel: attacker kick - %s%s on slot %u: SP's camera-shake-melee-hit-b at scale %.2f (view down %.2f deg, roll +-%.2f deg)",
                wpn ? "weapon" : "fist", heavy ? " (downing / one-shot blow)" : "", slot,
                (double)amp * MfkScale(), (double)(1.31f * amp * MfkScale()), (double)(1.10f * amp * MfkScale()));
            else TO1_LOG("meleefeel: attacker kick - %s%s on slot %u, x%.1f of SP's 1.36 deg template, roll side %s",
                wpn ? "weapon" : "fist", heavy ? " (downing / one-shot blow)" : "", slot, (double)amp * MfkScale(), flip ? "+" : "-");
        }
    }

    void MfkWhiff()
    {
        static int nl = 0, flip = 0;
        if (!On() || MfkBusy()) return;
        flip ^= 1;
        MfkAdd(0.3f, flip ? 1.0f : -1.0f, 1.0f, 0.0f);
        if (LOGCAP(nl, 30)) TO1_LOG("meleefeel: whiff follow-through x%.2f", (double)(0.3f * MfkScale()));
    }

    void MfkVictimHit(uint32_t slot, uint64_t weapon, float dmg, float hpBefore, float hpAfter)
    {
        static uint64_t last = 0; static int nl = 0;
        if (!net::match::liveness::Live() || !(dmg > 0.0f) || dmg >= 150.0f || slot >= kMaxPeers || !MhsIsBlow(weapon)) return;
        if (!(hpAfter > 0.0f) || hpBefore - hpAfter < 0.5f || !On() || NetPlayers::SlotIsFriendly(slot)) return;
        if (MfkBusy()) return;   // the same camera gates as the attacker kick
        uint64_t now = NowMs();
        if (now - last < 140) return;
        last = now;
        int wpn = MeleeClassOf(weapon, nullptr) >= 0;
        int two = 0, hcls = MeleeHitfxClass(weapon, &two, nullptr);
        float amp = (wpn ? 1.1f : 0.8f) * 1.7f * (hcls == 1 ? (two ? 1.6f : 1.35f) : hcls == 2 ? 0.6f : 1.0f);
        melee_hitfx::Note(slot, weapon, dmg);
        float side = 0.0f, front = 0.0f;
        {
            Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            Transform at = LOCATOR::GET_TRANSFORM(NetPlayers::BySlot(slot).npcSid);
            if (std::isfinite(me.Position.x) && std::isfinite(at.Position.x)) {
                float dx = at.Position.x - me.Position.x, dz = at.Position.z - me.Position.z, dl = std::sqrt(dx * dx + dz * dz);
                if (dl > kMhsReach) return;   // a thrown brick, not a blow (ext MHS_REACH)
                if (dl > 0.05f) {
                    float fx = 2.0f * (me.Rotation.x * me.Rotation.z + me.Rotation.w * me.Rotation.y);
                    float fz = 1.0f - 2.0f * (me.Rotation.x * me.Rotation.x + me.Rotation.y * me.Rotation.y);
                    side = (fz * dx - fx * dz) / dl;
                    front = (fx * dx + fz * dz) / dl;
                }
            }
        }
        float sd = side > 0.0f ? 1.0f : -1.0f;
        float yaw = -sd * (0.5f + 0.5f * std::fabs(side)) * amp;
        if (ShakeNative()) {
            amp = 1.75f;
            MfkAdd(amp, 1.0f, 1.0f, 0.0f);
            MfkRumble(hcls == 1 || dmg >= 30.0f ? "melee-standing-finisher-strong-rumble-settings" : "melee-standing-attack-rumble-settings");
            if (LOGCAP(nl, 60)) TO1_LOG("meleefeel: victim jolt - %s blow from slot %u: SP's camera-shake-melee-hit-b at scale %.2f (view down %.2f deg, roll +-%.2f deg; ps32)",
                wpn ? "weapon" : "fist", slot, (double)amp * MfkScale(), (double)(1.31f * amp * MfkScale()), (double)(1.10f * amp * MfkScale()));
            return;
        }
        MfkAdd(amp, sd, front > 0.2f ? -1.0f : 1.0f, yaw);
        MfkRumble(hcls == 1 || dmg >= 30.0f ? "melee-standing-finisher-strong-rumble-settings" : "melee-standing-attack-rumble-settings");
        if (LOGCAP(nl, 60)) TO1_LOG("meleefeel: victim jolt - %s blow from slot %u (%s, attacker %s, side %.2f front %.2f), x%.1f of SP's template, yaw %.1f deg, view %s",
            wpn ? "weapon" : "fist", slot,
            front > 0.2f ? "front" : "behind / side", side > 0.0f ? "left" : "right", (double)side, (double)front,
            (double)amp * MfkScale(), (double)yaw * MfkScale(), front > 0.2f ? "snaps up" : "snaps down");
    }

    // ---- per-frame render-camera kick consumer ----
    void Tick(float dt)
    {
        (void)dt;
        // evaluate the live MFK32 kicks and hand the summed rotation to the camera
        float rot[3] = { 0.0f, 0.0f, 0.0f };
        if (!MfkRotLive(NowMs(), rot)) return;
        AddCameraOffset(rot[0], rot[1], rot[2]);
    }

    void Reset()
    {
        for (int i = 0; i < 4; ++i) g_mfk_on[i] = false;
    }

    // ---- native seams (engine) --------------------------------------------------
    bool MhsIsBlow(uint64_t w)
    {
        return w != 0 && w != ~0ULL;
    }
    int MeleeClassOf(uint64_t w, int* twoH)
    {
        if (twoH) *twoH = 0;
        return w != 0 && w != SID("abby-unarmed") && w != SID("ellie-unarmed") ? 1 : -1;
    }
    int MeleeHitfxClass(uint64_t w, int* twoH, const char** name)
    {
        return gameplay::melee_hitfx::ClassOf(w, twoH, name);
    }
    void MhfxNote(uint32_t slot, uint64_t w, float dmg)
    {
        gameplay::melee_hitfx::Note(slot, w, dmg);
    }

    void AddCameraOffset(float pitch, float yaw, float roll) noexcept
    {
        // SP melee camera kick: offset the render camera's look direction by
        // composing a kick quaternion onto the current camera rotation.
        const uintptr_t cam = CAMERA::GET_CAMERA_LOCATOR();
        if (!cam) return;

        const float pr = pitch * 0.0174532925f;
        const float yr = yaw * 0.0174532925f;
        const float rr = roll * 0.0174532925f;

        const float cp = std::cos(pr * 0.5f), sp = std::sin(pr * 0.5f);
        const float cy = std::cos(yr * 0.5f), sy = std::sin(yr * 0.5f);
        const float cr = std::cos(rr * 0.5f), sr = std::sin(rr * 0.5f);

        Quaternion qk;
        qk.w = cp * cy * cr + sp * sy * sr;
        qk.x = sp * cy * cr - cp * sy * sr;
        qk.y = cp * sy * cr + sp * cy * sr;
        qk.z = cp * cy * sr - sp * sy * cr;

        const Transform ct = LOCATOR::GET_TRANSFORM(cam);

        Quaternion res;
        res.w = qk.w * ct.Rotation.w - qk.x * ct.Rotation.x - qk.y * ct.Rotation.y - qk.z * ct.Rotation.z;
        res.x = qk.w * ct.Rotation.x + qk.x * ct.Rotation.w + qk.y * ct.Rotation.z - qk.z * ct.Rotation.y;
        res.y = qk.w * ct.Rotation.y - qk.x * ct.Rotation.z + qk.y * ct.Rotation.w + qk.z * ct.Rotation.x;
        res.z = qk.w * ct.Rotation.z + qk.x * ct.Rotation.y - qk.y * ct.Rotation.x + qk.z * ct.Rotation.w;

        CAMERA::SET_CAMERA_POSITION(ct.Position, res);
    }

    void StartRumble(int strengthMs) noexcept
    {
        engine::padinject::PressHeld("rumble", static_cast<uint64_t>(strengthMs));
    }

    bool IsRenderCameraFree() noexcept
    {
        return true;
    }

} // namespace gameplay::melee_feel
