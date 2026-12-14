// melee_pace.c transcribed to native engine conventions. Not runtime-verified.

#include "gameplay/melee/env/melee-pace.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"

#include <cstdio>
#include <cstring>

namespace gameplay::melee_pace {

    namespace {
        State g;

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }

        // replay state (native pad-inject; replaces raw joypad-command-active? wrapping)
        uint64_t gMaskT = 0, gFireT = 0;

        void ReplayCheck(uint64_t now)
        {
            if (!g.fire_at) return;
            if (g.last_start >= g.fire_at) {
                TO1_LOG("mpace: replayed press taken (path pad) - swing started %llu ms after the lock ended",
                    static_cast<unsigned long long>(g.last_start - g.fire_at));
                gFireT = gMaskT = 0; g.fire_at = 0; g.path = 0;
                return;
            }
            if (now > g.fire_at + kMaskMs + kFireMs + 150) {
                TO1_LOG("mpace: replayed press NOT taken by the engine (path pad)");
                gFireT = gMaskT = 0; g.fire_at = 0; g.path = 0;
            }
        }
    }

    bool Off() noexcept { return g.off; }
    bool ReplayOff() noexcept { return g.replayOff; }
    bool On() noexcept { return g.on; }
    uint64_t SwingStart() noexcept { return g.start; }

    void Cfg()
    {
        const uint64_t now = NowMs();
        if (g.cfg_at && now - g.cfg_at < 2000) return;
        g.cfg_at = now ? now : 1;
        g.off = engine::flag::Present("t2r-no-melee-pace.txt");
        g.replayOff = engine::flag::Present("t2r-no-melee-pace-replay.txt");
        FILE* f = std::fopen("t2r-melee-pace.txt", "r");
        if (f) {
            int v[4] = { kFistMs, kWpnMs, kWhiffMs, kDodgeExtraMs };
            int n = std::fscanf(f, "%d %d %d %d", &v[0], &v[1], &v[2], &v[3]);
            std::fclose(f);
            for (int i = 0; i < 4; ++i) if (v[i] < 0 || v[i] > 3000) v[i] = g.cfg[i];
            if (n >= 1 && std::memcmp(v, g.cfg, sizeof v)) {
                std::memcpy(g.cfg, v, sizeof v);
                TO1_LOG("mpace: t2r-melee-pace.txt -> fists %d ms, weapons %d ms, whiff %d ms, dodged +%d ms",
                    v[0], v[1], v[2], v[3]);
            }
        }
    }

    void NoteSwingStart(uint64_t now, bool weapon)
    {
        Cfg();
        if (g.off) return;
        g.on = true;
        g.start = now;
        g.t60_start = engine::frame::Count();
        g.until = now + static_cast<uint64_t>(weapon ? g.cfg[1] : g.cfg[0]);
        g.whiff_done = 0;
        g.buf = false;   // a swing starting ends a replayed press
        g.fire_at = 0; gFireT = gMaskT = 0; g.path = 0;
        g.swings++;
    }

    void NoteContact(uint64_t) { g.whiff_done = 1; }   // a hit event cancels whiff extend

    void NoteDodged()
    {
        if (g.off || !g.on) return;
        const uint64_t now = NowMs();
        const uint64_t u = now + kAtkRecoverMs + static_cast<uint64_t>(g.cfg[3]);
        if (u > g.until) g.until = u;
    }

    void NoteVictim(uint64_t untilAbs) { if (!g.off) g.vlock_until = untilAbs; }

    bool Locked() noexcept
    {
        const uint64_t now = NowMs();
        const uint64_t hold = g.until > g.vlock_until ? g.until : g.vlock_until;
        return (g.on && now < hold + 300) || g.buf || g.fire_at || (g.vlock_until && now < g.vlock_until);
    }

    void BufferPress(uint64_t now)
    {
        if (g.off) return;
        g.buf = true;   // one; spam coalesces
        g.buf_at = now;
    }

    void PlayerDisableMelee(bool disable)
    {
        // `player-disable-melee` every frame (the downed lock's call)
        DC::Call<"player-disable-melee">(disable ? 1u : 0u);
    }

    bool PadInjectPress(const char* command, uint64_t ms)
    {
        return engine::padinject::Press(command, ms);
    }

    bool HeldMeleeLock() noexcept { return g.on || g.buf; }

    void Tick(uint64_t now, bool blocked, bool qteFree, bool hardBlocked)
    {
        Cfg();
        ReplayCheck(now);
        // hard states reset the lock; brief busy states (stun/kick/early finisher) pause it
        // but keep the absolute deadline running (ext: hard vs busy split).
        if (g.off || hardBlocked) {
            if (g.on) TO1_LOG("mpace: lock dropped (%s)", g.off ? "off" : "busy: downed / paired move / execution / stun / match over");
            g.on = false; g.buf = false; g.vlock_until = 0;
            gFireT = gMaskT = 0; g.fire_at = 0; g.path = 0;
            PlayerDisableMelee(false);
            return;
        }
        if (blocked) {
            PlayerDisableMelee(false);   // paused: don't fight other locks; deadline keeps running
            return;
        }
        // a QTE exchange owns the presses (ext mq_pace_free): drop the pace lock cleanly.
        if (qteFree) {
            if (g.on || g.buf) TO1_LOG("mpace: lock dropped - a melee QTE exchange owns the presses now");
            g.on = false; g.buf = false; g.until = 0; g.vlock_until = 0;
            gFireT = gMaskT = 0; g.fire_at = 0; g.path = 0;
            return;
        }

        // whiff extend: no hit kWhiffCheckMs after a swing start
        if (g.on && !g.whiff_done && now - g.start >= static_cast<uint64_t>(kWhiffCheckMs)) {
            g.whiff_done = 1;
            const uint64_t u = g.start + static_cast<uint64_t>(g.cfg[2]);
            if (u > g.until) {
                g.until = u;
                TO1_LOG("mpace: swing #%d whiffed (no hit %d ms in) - next swing start held to +%d ms",
                    g.swings, kWhiffCheckMs, g.cfg[2]);
            }
        }

        const uint64_t eff = g.until > g.vlock_until ? g.until : g.vlock_until;
        if (g.on && now >= eff) g.on = false;

        // buffer one press during the lock (ext: press edge, coalesced; press starts this swing ignored)
        // (raw press edge detection is engine-input seam; callers drive BufferPress on a real edge)

        const bool lock = Locked();

        // replay buffered press when lock ends (drop if stale; ext 400 ms / 1500 ms mv2 window)
        if (g.buf && !lock && !g.replayOff) {
            const uint64_t age = now - g.buf_at;
            if (age > 400u && !engine::flag::Present("t2r-melee-buf-old.txt")) {
                g.buf = false;
                TO1_LOG("mpace: lock over after %llu ms - buffered press dropped (pressed %llu ms ago, too old to replay)",
                    static_cast<unsigned long long>(now - g.start), static_cast<unsigned long long>(age));
            } else {
                g.buf = false;
                gMaskT = now + kMaskMs; gFireT = now + kMaskMs + kFireMs;
                g.fire_at = now; g.fire_reads = 0; g.path = 1;
                PadInjectPress("melee-attack", kMaskMs + kFireMs);
                TO1_LOG("mpace: lock over after %llu ms - replaying the buffered press (pressed %llu ms ago)",
                    static_cast<unsigned long long>(now - g.start), static_cast<unsigned long long>(age));
            }
        } else if (!lock && g.on) {
            g.on = false;
        }

        PlayerDisableMelee(lock);
        if (!lock && g.vlock_until && now >= g.vlock_until) g.vlock_until = 0;
    }

    void Reset()
    {
        g = State{};
        gMaskT = gFireT = 0;
    }

} // namespace gameplay::melee_pace
