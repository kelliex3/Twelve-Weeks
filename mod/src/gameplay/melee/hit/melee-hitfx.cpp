// melee_hitfx.c transcribed to native engine conventions. Not runtime-verified.

#include "gameplay/melee/hit/melee-hitfx.hpp"

#include "gameplay/melee/hit/melee-feel.hpp"
#include "gameplay/melee/camera/melee-spcam.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_hitfx {

    namespace {
        struct Row { const char* n; int cls; int two_h; };
        const Row kTab[] = {
            {"crowbar", kBlunt, 0}, {"lead-pipe", kBlunt, 0}, {"short-pipe", kBlunt, 0}, {"pipe-wrench", kBlunt, 0},
            {"hammer-modern", kBlunt, 0}, {"hammer-scar", kBlunt, 0}, {"club-1h-police", kBlunt, 0}, {"club-1h-scar", kBlunt, 0},
            {"baseball-bat", kBlunt, 1}, {"two-by-four", kBlunt, 1}, {"club-2h-scar", kBlunt, 1}, {"sledgehammer", kBlunt, 1}, {"pickaxe", kBlunt, 1},
            {"machete", kBlade, 0}, {"machete-scar", kBlade, 0}, {"tomahawk", kBlade, 0}, {"hatchet-modern", kBlade, 0}, {"hatchet", kBlade, 0}, {"fireman-axe", kBlade, 1},
            {"knife", kBlade, 0}, {"switchblade", kBlade, 0}, {"shiv", kBlade, 0},
            {"knife-survival-mel-player", kBlade, 0}, {"dagger-scar-lev-player", kBlade, 0},
            {"abby-unarmed", kBlunt, 0},
        };
        constexpr int kTabN = sizeof kTab / sizeof kTab[0];

        struct State {
            int pending = 0, cls = 0;
            uint64_t t0 = 0, until = 0;
            float dur = 0.0f, k = 0.0f;
            uint64_t blade_t0 = 0;
            int two = 0, light = 0;
            uint64_t tn_end = 0; int tn_fading = 0;
            uint64_t dc_until = 0;
            int tn_a = -1, tn_b = -1;
            int hi_a = -1, hi_b = -1;
        } g;

        // synthetic high-whine ring buffers
        int16_t gHiL[kHiN] = {};
        int16_t gHiR[kHiN] = {};
        bool gHiBuilt = false;

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        bool Off() { return engine::flag::Present("t2r-no-melee-hitfx.txt"); }
        bool HiOff() { return engine::flag::Present("t2r-no-melee-hiring.txt"); }

        void HiBuild()
        {
            if (gHiBuilt) return;
            gHiBuilt = true;
            const float f[2] = {5900.0f, 5960.0f};
            int16_t* o[2] = {gHiL, gHiR};
            for (int c = 0; c < 2; ++c) {
                float ph = 0.0f;
                const float dp = 6.2831853f * f[c] / kHiRate;
                for (int i = 0; i < kHiN; ++i) {
                    const float t = static_cast<float>(i) / kHiRate;
                    float env = t < 0.12f ? t / 0.12f : std::exp(-(t - 0.12f) * 1.15f);
                    env *= 1.0f + 0.12f * std::sin(6.2831853f * 0.9f * t);
                    if (t > kHiS - 0.3f) env *= (kHiS - t) / 0.3f;
                    o[c][i] = static_cast<int16_t>(std::sin(ph) * env * 9000.0f);
                    ph += dp; if (ph > 6.2831853f) ph -= 6.2831853f;
                }
            }
        }
    }

    int ClassOf(uint64_t w, int* twoH, const char** name)
    {
        for (int i = 0; i < kTabN; ++i) {
            if (SID(kTab[i].n) == w) {
                if (twoH) *twoH = kTab[i].two_h;
                if (name) *name = kTab[i].n;
                return kTab[i].cls;
            }
        }
        return kNone;
    }

    // native seams
    int AlsPlay(const int16_t*, const int16_t*, int, int, float) { return 0; }
    void AlsFade(int, int) {}
    bool AlsLive(int) { return false; }
    // Tinnitus ring (ext: stun_ring.pcm sh_blob). Wave is game-derived (not shipped);
    // native layer provides the real source. Default: no-op (no ring) but seam is real.
    bool AlsPlayTinnitus(float, int& a, int& b) { a = -1; b = -1; return false; }
    bool StunTinnitusLive() { return false; } // g_stt.v live -> don't overlap stun ring
    float SfxUserVolume() { return 1.0f; }
    uint64_t ImmRsCall(uint64_t sid, int prio, float env)
    {
        // override-render-settings(layer, .., priority, .., strength): the immersive preset.
        if (!sid) return 0;
        return RENDER::OVERRIDE_SETTINGS(sid, 0.0f, 0.0f, 0, static_cast<uint64_t>(prio), 0, 1, 0, env);
    }
    void GshAdd(float amp, float dur, float hz)
    {
        // ext gsh_add: the generic positional camera shake (amp, duration s, frequency Hz).
        // The SP melee framing owner is the only positional-shake sink in this checkout.
        gameplay::melee_spcam::NoteShake(amp, dur, hz);
    }
    int BladeCuePlay(int, float, uint64_t, const char*) { return 0; }
    bool BladePcmOn() { return !engine::flag::Present("t2r-no-blade-pcm.txt"); }
    bool MwsNative() { return false; }
    void Muffle(float) {}

    void Note(uint32_t slot, uint64_t w, float dmg)
    {
        int two = 0; const char* nm = nullptr;
        const int cls = ClassOf(w, &two, &nm);
        if (cls == kNone || Off()) return;
        const uint64_t now = NowMs();
        if (g.dc_until && now < g.dc_until) return;   // counter's own heavy concussion runs
        const bool fist = nm && std::strcmp(nm, "abby-unarmed") == 0;
        if (fist && engine::flag::Present("t2r-no-fist-hitfx.txt")) return;

        if (fist) {   // light concussion for punches: 0.9 s, ~half strength, no tinnitus/whine
            if (g.until && now < g.until && !g.light) return;   // a heavier effect is running: keep it
            g.dur = 0.9f; g.k = 0.45f; g.two = 0; g.light = 1; g.t0 = now; g.until = now + 900;
            GshAdd(0.8f, 1.2f, 5.0f);
        } else if (cls == kBlunt) {
            g.light = 0;
            float f = (dmg - 20.0f) / 20.0f; f = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
            const float dur = 1.5f + f * 0.7f + (two ? 0.3f : 0.0f);   // 1.5 .. 2.5 s by damage, 2h a bit longer
            g.dur = dur; g.k = two ? 1.0f : 0.8f; g.two = two; g.t0 = now;
            g.until = now + static_cast<uint64_t>(dur * 1000.0f);
            GshAdd(1.4f * g.k, 1.6f, 5.0f);   // after-wobble under the jolt
        } else {
            g.blade_t0 = now;
        }
        g.cls = cls; g.pending = 1;
        TO1_LOG("hitfx: %s blow (%s%s) from slot %u, dmg %.1f -> %s",
            fist ? "FIST" : cls == kBlunt ? "BLUNT" : "BLADE", nm ? nm : "?",
            two ? ", 2h" : "", static_cast<unsigned>(slot), static_cast<double>(dmg),
            fist ? "light concussion: damage-punch + focus pull at 0.45, 0.9 s, no ring"
                 : cls == kBlunt ? "concussion: damage-punch + focus pull + tinnitus ring + mix duck"
                                 : "slash cue + red overlay");
    }

    void Counter(uint32_t slot, uint64_t w)
    {
        if (Off()) return;
        const uint64_t now = NowMs();
        // Always the heaviest concussion, whatever the weapon (sledge preset + high whine + tinnitus + duck + sway).
        // Plays on through the counter pair and into the down it causes; only death clears early.
        g.dur = 3.0f; g.k = 1.0f; g.two = 1; g.light = 0; g.t0 = now; g.until = now + 3000;
        g.dc_until = now + 3000;
        GshAdd(1.4f, 1.6f, 5.0f);
        g.cls = kBlunt; g.pending = 1;
        TO1_LOG("hitfx: COUNTER blow from slot %u (weapon %llx) -> heavy concussion: sledge + punch presets, high whine + tinnitus, 3.0 s",
            static_cast<unsigned>(slot), static_cast<unsigned long long>(w));
    }

    float PainLevel()
    {
        if (!g.blade_t0) return 0.0f;
        const float u = static_cast<float>(NowMs() - g.blade_t0) / 500.0f;
        if (u >= 1.0f || u < 0.0f) { g.blade_t0 = 0; return 0.0f; }
        return 0.9f * (1.0f - u) * (1.0f - u);   // quadratic fade over 0.5s
    }

    void Tick(bool live, bool stunned)
    {
        const uint64_t now = NowMs();
        const bool off = Off();
        if (!live || off) {   // down / death / stun / execution / match end / opt-out: a hard clear
            g.pending = 0; g.until = 0; g.blade_t0 = 0;
            if (g.hi_a >= 0) { AlsFade(g.hi_a, 150); g.hi_a = g.hi_b = -1; }
            if (g.tn_a >= 0) {
                AlsFade(g.tn_a, 150); g.tn_a = g.tn_b = -1; g.tn_fading = 0;
                TO1_LOG("hitfx: cleared (%s)", off ? "opt-out" : stunned ? "stunned" : "not live");
            }
            return;
        }
        if (g.pending) {
            g.pending = 0;
            if (g.cls == kBlunt && !g.light) {
                // Tinnitus ring (SP stun_ring.pcm) for 1.5..2.5s by damage, with fade out.
                // No second ring / no stacking: refreshes if already running.
                if (g.tn_a >= 0 && !AlsLive(g.tn_a)) g.tn_a = g.tn_b = -1;
                if (g.tn_a < 0 && !StunTinnitusLive()) {
                    const bool ok = AlsPlayTinnitus(0.28f * SfxUserVolume(), g.tn_a, g.tn_b);
                    TO1_LOG("hitfx: tinnitus ring started -> %s (%.1f s)", ok ? "ok" : "off/no-seam", static_cast<double>(g.dur));
                } else {
                    TO1_LOG("hitfx: tinnitus refreshed (ring already running, ends in %.1f s)", static_cast<double>(g.dur));
                }
                g.tn_end = g.until; g.tn_fading = 0;

                if (!HiOff()) {   // the high whine on top (restarts on each heavy blow)
                    HiBuild();
                    if (g.hi_a >= 0 && AlsLive(g.hi_a)) { AlsFade(g.hi_a, 40); g.hi_a = g.hi_b = -1; }
                    const int ha = AlsPlay(gHiL, gHiR, kHiN, kHiRate, 0.22f * g.k * SfxUserVolume());
                    if (ha >= 0) { g.hi_a = ha; g.hi_b = ha; }
                    TO1_LOG("hitfx: high tinnitus whine (~6 kHz, %.1f s) -> %d", static_cast<double>(kHiS), ha);
                }

                // world ducked under the ring (blast-muffle window)
                Muffle(g.dur * 1000.0f * 0.6f);
            } else if (g.cls == kBlade) {
                if (MwsNative()) {
                    // weapon's own SP hit event already played on our body (mws_native seam)
                    TO1_LOG("hitfx: blade slash cue skipped - the weapon's SP hit event played on our body");
                } else if (BladePcmOn()) {
                    const int ok = BladeCuePlay(0 /* M_SLASH */, 0.7f, SID("player"), "hitfx");
                    TO1_LOG("hitfx: blade slash cue (machete slash, 2D) -> %d", ok);
                } else {
                    TO1_LOG("hitfx: blade slash cue off (t2r-no-blade-pcm.txt)");
                }
            }
        }

        if (g.tn_a >= 0) {
            if (!AlsLive(g.tn_a)) { g.tn_a = g.tn_b = -1; g.tn_fading = 0; }
            else if (!g.tn_fading && now + 600 >= g.tn_end) { g.tn_fading = 1; AlsFade(g.tn_a, 600); }
        }
        if (g.hi_a >= 0 && !AlsLive(g.hi_a)) g.hi_a = g.hi_b = -1;

        // concussion render presets over `until` with envelope
        if (g.until && now < g.until) {
            const float el = static_cast<float>(now - g.t0) / 1000.0f;
            const float dur = g.dur;
            float env;
            if (el < 0.08f) env = el / 0.08f;
            else if (el < 0.35f) env = 1.0f;
            else { float u = (el - 0.35f) / (dur - 0.35f); env = 0.5f * (1.0f + std::cos(3.14159265f * (u > 1.0f ? 1.0f : u))); }
            const uint64_t sidDof = SID("*zgame-player-approach-mortal-state*");
            const uint64_t sidPunch = SID("*zgame-player-damage-punch*");
            const uint64_t sidVig = SID("*zgame-player-peek-mode*");
            ImmRsCall(sidDof, 32766, 0.55f * env * g.k);
            ImmRsCall(sidPunch, 32767, 1.0f * env * g.k);
            ImmRsCall(sidVig, 32765, 0.55f * env * g.k);
            if (g.two && !engine::flag::Present("t2r-no-melee-sledge-fx.txt"))
                ImmRsCall(SID("*zgame-player-damage-sledge*"), 32764, 1.0f * env);
        } else if (g.until) {
            g.until = 0;
            TO1_LOG("hitfx: concussion over");
        }
    }

    void Reset()
    {
        // Clear handles/state; keep hi buffers built (static) to avoid rebuild churn.
        g = State{};
        g.tn_a = g.tn_b = -1;
        g.hi_a = g.hi_b = -1;
    }

} // namespace gameplay::melee_hitfx
