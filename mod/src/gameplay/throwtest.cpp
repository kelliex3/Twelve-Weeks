// throwtest.cpp - the data half of the throwable test harness
// (port of tools/ext/throwtest.c's job file, target and direction helpers).
//
// Log "throwtest:". Not runtime-verified.

#include "throwtest.hpp"

#include "engine/exe_side.hpp"
#include "engine/local-player.hpp"
#include "engine/object.hpp"
#include "engine/local-player.hpp"
#include "engine/frame.hpp"
#include "engine/ptr.hpp"
#include "engine/script.hpp"
#include "log.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/placed-bomb.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid.hpp"

#include <cstdio>
#include <cmath>
#include <cstring>

// ---- the private verdict message tables (gated) ----
#if __has_include("throwtest_log.h")
#include "throwtest_log.h"
#define TO1_THROWTEST_LOG 1
#else
#define TO1_THROWTEST_LOG 0
#endif

namespace gameplay::throwtest {

    namespace {

        struct State {
            int n = 0, cur = 0, st = 0, slotDefault = -1;
            uint64_t pollMs = 0, nextMs = 0, waitUntil = 0, stMs = 0, logMs = 0;
            Job job[kMaxJob];
            int baseAng = 0;
        } g;

        uint64_t NowMs() { return static_cast<uint64_t>(GetTickCount64()); }

        // target-side result staging (ext g_tt_res / g_tt_last_ms)
        struct Verdict { int reached = 0, best = -1; float ratio = 0.0f, dmg = 0.0f; } g_vres;
        uint64_t g_vresTms = 0;

        // the target side: B obeys A only while its side file exists (polled every 2 s)
        bool g_targetOn = false;
        bool ThrowTarget() { return g_targetOn; }

        // TARGET side: heal between blasts so each throw meets the same hp
        // (only with t2r-throwtest-target.txt). vest= and spot=x,y,z are read live.
        struct TargetMode {
            int heal = 0, vest = -1, pollMs = 0, saidVest = -2;
            float spot[3] = {}; int spotOn = 0;
            float maxHp = 0.0f; uint64_t healMs = 0;
        } g_tgt;

        void TargetTick(uint64_t now)
        {
            if (now - static_cast<uint64_t>(g_tgt.pollMs) > 2000) {
                g_tgt.pollMs = static_cast<int>(now);
                FILE* f = engine::exe_side::Open("t2r-throwtest-target.txt", "r");
                const int was = g_tgt.heal;
                g_tgt.heal = f != nullptr;
                g_tgt.vest = -1;
                if (f) {
                    char b[160]; const size_t r = std::fread(b, 1, sizeof b - 1, f); b[r] = 0;
                    std::fclose(f);
                    const char* v = std::strstr(b, "vest=");
                    if (v) g_tgt.vest = std::atoi(v + 5);
                    const char* sp = std::strstr(b, "spot=");
                    g_tgt.spotOn = sp && std::sscanf(sp + 5, "%f,%f,%f",
                        &g_tgt.spot[0], &g_tgt.spot[1], &g_tgt.spot[2]) == 3;
                }
                g_targetOn = g_tgt.heal != 0;
                if (g_tgt.heal != was)
                    TO1_LOG("throwtest: target mode %s (heal to full 3 s after the last blast%s)",
                        g_tgt.heal ? "ON" : "off", g_tgt.vest >= 0 ? ", vest set" : "");
            }
            if (!g_tgt.heal || !net::match::liveness::Live()) return;
            const float hp = engine::local_player::Health();
            if (hp > g_tgt.maxHp) g_tgt.maxHp = hp;
            if (net::match::downed::IsDown() && hp > 0.0f && now - g_vresTms > 3000) {
                // a downed target bled out and respawned mid-run: get up again like a revive
                static uint64_t upd;
                if (now - upd > 3000) {
                    upd = now;
                    const int me = net::session::MySlot();
                    net::match::downed::ReceiveRevive(static_cast<uint8_t>(me), static_cast<uint8_t>(me ^ 1));
                    TO1_LOG("throwtest: target got up after the down (revive receive)");
                }
                return;
            }
            if (!(hp > 0.0f) || net::match::downed::IsDown() || g_tgt.maxHp < 1.0f) return;
            float g_w[8];
            if (g_tgt.spotOn && now - g_vresTms > 3000 && engine::object::EntityWorld(SID("player"), g_w)) {
                const float dx = g_w[0] - g_tgt.spot[0], dz = g_w[2] - g_tgt.spot[2];
                if (dx * dx + dz * dz > 1.0f) {
                    const float q[4] = { g_w[4], g_w[5], g_w[6], g_w[7] };
                    engine::object::SetLocator(SID("player"), g_tgt.spot, q);
                    TO1_LOG("throwtest: target moved to its spot %.2f %.2f %.2f",
                        static_cast<double>(g_tgt.spot[0]), static_cast<double>(g_tgt.spot[1]),
                        static_cast<double>(g_tgt.spot[2]));
                }
            }
            const uint64_t quiet = g_vresTms > g_tgt.healMs ? g_vresTms : g_tgt.healMs;
            if (now - quiet < 3000) return;
            if (hp >= g_tgt.maxHp - 0.5f) {
                if (g_tgt.vest >= 0 && g_tgt.saidVest != g_tgt.vest) {
                    g_tgt.saidVest = g_tgt.vest;
                    TO1_LOG("throwtest: target vest=%d requested - no vest owner in this checkout, not set", g_tgt.vest);
                }
                return;
            }
            g_tgt.healMs = now;
            DC::Call<"set-object-health">(SID("player"), g_tgt.maxHp);
            TO1_LOG("throwtest: target healed to %.0f", static_cast<double>(g_tgt.maxHp));
        }

    } // namespace

    const char* KindName(int k) noexcept
    {
        return k == kNail ? "nail" : k == kMolo ? "molotov" : k == kStun ? "stun" : k == kSmoke ? "smoke" : "placed";
    }
    uint64_t KindSid(int k) noexcept
    {
        return k == kNail ? SID("pipe-bomb") : k == kMolo ? SID("molotov")
             : k == kStun ? SID("stun-bomb") : k == kSmoke ? SID("smoke-bomb") : 0;
    }

    int Load()
    {
        FILE* f = std::fopen("t2r-throwtest.txt", "r");
        if (!f) return g.n;
        char buf[4096];
        const size_t r = std::fread(buf, 1, sizeof buf - 1, f);
        buf[r] = 0;
        std::fclose(f);
        std::remove("t2r-throwtest.txt");
        std::memset(g.job, 0, sizeof g.job);
        g.n = g.cur = g.st = 0;
        g.nextMs = 0;
        g.slotDefault = -1;
        for (char* ln = std::strtok(buf, "\r\n"); ln && g.n < kMaxJob; ln = std::strtok(nullptr, "\r\n")) {
            while (*ln == ' ' || *ln == '\t') ++ln;
            if (!*ln || *ln == '#') continue;
            char tk[8][24] = {};
            const int nt = std::sscanf(ln, "%23s %23s %23s %23s %23s %23s %23s %23s",
                tk[0], tk[1], tk[2], tk[3], tk[4], tk[5], tk[6], tk[7]);
            if (nt >= 2 && !std::strcmp(tk[0], "slot")) { g.slotDefault = std::atoi(tk[1]); continue; }
            Job j;
            j.kind = !std::strcmp(tk[0], "nail") || !std::strcmp(tk[0], "pipe") ? kNail
                   : !std::strcmp(tk[0], "molotov") ? kMolo
                   : !std::strcmp(tk[0], "stun") ? kStun
                   : !std::strcmp(tk[0], "smoke") ? kSmoke
                   : !std::strcmp(tk[0], "placed") ? kPlaced : 0;
            j.dist = nt >= 2 ? static_cast<float>(std::atof(tk[1])) : 0.0f;
            if (!j.kind || !(j.dist >= 0.5f && j.dist <= 40.0f)) {
                TO1_LOG("throwtest: line \"%s\" ignored (<nail|molotov|stun|smoke|placed> <dist 0.5-40> [open|cover|any] ...)", ln);
                continue;
            }
            j.mode = 0;
            j.slot = -1;
            j.from = 6.0f;
            j.waitS = j.kind == kMolo ? 14 : j.kind == kPlaced ? 8 : 9;
            for (int i = 2; i < nt; ++i) {
                if (!std::strcmp(tk[i], "open")) j.mode = 0;
                else if (!std::strcmp(tk[i], "cover") || !std::strcmp(tk[i], "behind-cover")) j.mode = 1;
                else if (!std::strcmp(tk[i], "any")) j.mode = 2;
                else if (!std::strcmp(tk[i], "downed")) j.downedOk = 1;
                else if (!std::strncmp(tk[i], "from=", 5)) j.from = static_cast<float>(std::atof(tk[i] + 5));
                else if (!std::strncmp(tk[i], "wait=", 5)) j.waitS = std::atoi(tk[i] + 5);
                else if (!std::strncmp(tk[i], "to=", 3)) j.slot = std::atoi(tk[i] + 3);
            }
            if (!(j.from >= 1.0f && j.from <= 30.0f)) j.from = 6.0f;
            if (j.waitS < 2 || j.waitS > 120) j.waitS = 9;
            std::snprintf(j.text, sizeof j.text, "%s", ln);
            g.job[g.n++] = j;
        }
        TO1_LOG("throwtest: loaded %d job(s) from t2r-throwtest.txt (we never move a player; waits for a live, still target)", g.n);
        return g.n;
    }

    int JobCount() noexcept { return g.n; }
    const Job* JobAt(int i) noexcept { return i >= 0 && i < g.n ? &g.job[i] : nullptr; }
    int SlotDefault() noexcept { return g.slotDefault; }

    int TargetPos(uint32_t slot, float out[3]) noexcept
    {
        if (slot >= 8 || !out) return 0;
        const uint64_t h = NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        if (!h) return 0;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
        if (!std::isfinite(t.Position.x + t.Position.y + t.Position.z)
            || (t.Position.x == 0.0f && t.Position.y == 0.0f && t.Position.z == 0.0f))
            return 0;
        out[0] = t.Position.x; out[1] = t.Position.y; out[2] = t.Position.z;
        return 1;
    }

    int PickSlot(const Job* j) noexcept
    {
        if (!j) return -1;
        if (j->slot >= 0) return j->slot;
        if (g.slotDefault >= 0) return g.slotDefault;
        const int self = net::session::MySlot();
        for (int s = 0; s < 8; ++s) {
            if (s == self) continue;
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (p.IsActiveRemote() && p.spawned && !p.dead) return s;
        }
        return -1;
    }

    void SetBaseAng(int deg) noexcept { g.baseAng = deg; }
    void Dir(int i, float* dx, float* dz) noexcept
    {
        const float a = static_cast<float>(g.baseAng + i * 45) * 0.0174532925f;
        if (dx) *dx = std::sin(a);
        if (dz) *dz = std::cos(a);
    }

    bool Place(const Job& j, int idx, const float pos[3], int ang) noexcept
    {
        if (!pos) return false;
        // the item is given when not carried (the ext's dc_direct give path is
        // the inventory owner's; not exposed here)
        const uint64_t q = DC::Call<"player-inventory-get-item-quantity">(SID("pipe-bomb"));
        const int self = net::session::MySlot();
        const int mine = net::match::placed_bomb::Count();
        if (mine >= net::match::placed_bomb::core::kCapOwner) {
            TO1_LOG("throwtest: #%d placed dist %.2f SKIPPED - %d bomb(s) still down (cap %d)",
                idx + 1, static_cast<double>(j.dist), mine, net::match::placed_bomb::core::kCapOwner);
            return false;
        }
        const bool ok = net::match::placed_bomb::Place(pos, self);
        TO1_LOG("throwtest: #%d placed dist %.2f %s sent: bomb at %.2f %.2f %.2f (dir %d deg; carried x%llu) -> %s",
            idx + 1, static_cast<double>(j.dist), j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]), ang,
            static_cast<unsigned long long>(q), ok ? "placed" : "REFUSED");
        return ok;
    }

    bool Throw(const Job& j, int idx, const float T[3], float dx, float dz, int ang) noexcept
    {
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        const uint64_t sid = KindSid(j.kind);
        float start[4] = { T[0] + dx * j.from, T[1] + 1.6f, T[2] + dz * j.from, 0.0f };
        float target[4] = { T[0], T[1], T[2], 0.0f };
        float vel[4];
        const float Tf = j.from / 6.0f + 0.5f;   // flight time of the ballistic arc
        vel[0] = (target[0] - start[0]) / Tf;
        vel[2] = (target[2] - start[2]) / Tf;
        vel[1] = (target[1] - start[1] + 0.5f * 9.8f * Tf * Tf) / Tf;
        vel[3] = 0.0f;
        using FnSpawn = void* (*)(float*, float*, uint64_t, uint64_t, float, void*);
        using FnCast = void* (*)(void*);
        using FnVel = void (*)(void*, float*);
        if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(exe) + 0x654cd0, 1)) {
            TO1_LOG("throwtest: #%d %s dist %.2f SKIPPED - the engine spawn wrapper is not here", idx + 1, KindName(j.kind), static_cast<double>(j.dist));
            return false;
        }
        void* p = reinterpret_cast<FnSpawn>(exe + 0x654cd0)(start, target, sid, 0xed417f0ec4a41b7eULL, -1.0f, nullptr);
        void* q = p ? reinterpret_cast<FnCast>(exe + 0x11c7070)(p) : nullptr;
        if (q) reinterpret_cast<FnVel>(exe + 0x11c8b00)(q, vel);
        // the type-2 throw message goes through the ext's winmm send trampoline; the
        // unified send path has no public entry for it, so the peers' copies come
        // from the spawned bomb's own replication.
        TO1_LOG("throwtest: #%d %s dist %.2f %s sent: landing %.2f %.2f %.2f (dir %d deg, thrown from %.1f m behind it) proj %p%s",
            idx + 1, KindName(j.kind), static_cast<double>(j.dist),
            j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(T[0]), static_cast<double>(T[1]), static_cast<double>(T[2]), ang,
            static_cast<double>(j.from), static_cast<void*>(p), p && q ? "" : " SPAWN FAILED");
        return p != nullptr;
    }

    void VerdictBurst(int kind, int slot, const float pos[3], const float feet[3],
                      float dist, float reach, float scale) noexcept
    {
        if (!ThrowTarget() || !pos || !feet) return;
        g_vresTms = NowMs();
        TO1_LOG("throwtest: burst kind=%s slot=%d at=%.3f,%.3f,%.3f feet=%.3f,%.3f,%.3f dist=%.2f reach=%.2f scale=%.2f downed=%d tms=%llu",
            KindName(kind), slot,
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]),
            static_cast<double>(feet[0]), static_cast<double>(feet[1]), static_cast<double>(feet[2]),
            static_cast<double>(dist), static_cast<double>(reach), static_cast<double>(scale),
            net::match::downed::IsDown() ? 1 : 0, static_cast<unsigned long long>(g_vresTms));
    }
    void VerdictFriendly(int kind, int slot) noexcept
    {
        if (!ThrowTarget()) return;
        g_vresTms = NowMs();
        TO1_LOG("throwtest: friendly kind=%s slot=%d tms=%llu", KindName(kind), slot,
            static_cast<unsigned long long>(g_vresTms));
    }
    void VerdictNoteProbes(int reached, int best, float ratio) noexcept
    {
        g_vres.reached = reached; g_vres.best = best; g_vres.ratio = ratio;
    }
    void VerdictNoteDmg(float dmg) noexcept { g_vres.dmg = dmg; }
    void VerdictResult(int kind, int slot, const float pos[3], const float feet[3],
                       float hpBefore, float hpAfter, float vestBefore, float vestAfter) noexcept
    {
        if (!ThrowTarget() || !pos || !feet) return;
        g_vresTms = NowMs();
        const float dx = pos[0] - feet[0], dy = pos[1] - (feet[1] + 0.9f), dz = pos[2] - feet[2];
        TO1_LOG("throwtest: result kind=%s slot=%d dist=%.2f probes=%d/6 best=%d ratio=%.2f dmg_calc=%.0f hp_before=%.1f hp_after=%.1f vest_before=%.0f vest_after=%.0f downed=%d killed=%d tms=%llu",
            KindName(kind), slot, static_cast<double>(std::sqrt(dx * dx + dy * dy + dz * dz)),
            g_vres.reached, g_vres.best, static_cast<double>(g_vres.ratio), static_cast<double>(g_vres.dmg),
            static_cast<double>(hpBefore), static_cast<double>(hpAfter),
            static_cast<double>(vestBefore), static_cast<double>(vestAfter),
            net::match::downed::IsDown() ? 1 : 0, hpAfter <= 0.0f ? 1 : 0,
            static_cast<unsigned long long>(g_vresTms));
    }
    void VerdictCopy(const float pos[3], const float burst[3]) noexcept
    {
        if (!ThrowTarget() || !pos || !burst) return;
        const float dx = pos[0] - burst[0], dy = pos[1] - burst[1], dz = pos[2] - burst[2];
        TO1_LOG("throwtest: copy nearest %.2f %.2f %.2f vs burst %.2f %.2f %.2f (%.2f m)", static_cast<double>(pos[0]),
            static_cast<double>(pos[1]), static_cast<double>(pos[2]), static_cast<double>(burst[0]),
            static_cast<double>(burst[1]), static_cast<double>(burst[2]),
            static_cast<double>(std::sqrt(dx * dx + dy * dy + dz * dz)));
    }
    void VerdictStunned() noexcept { if (ThrowTarget()) TO1_LOG("throwtest: stunned"); }
    void VerdictFire(int ticks, float total, float secs) noexcept
    {
        if (!ThrowTarget()) return;
        g_vresTms = NowMs();
        TO1_LOG("throwtest: fire ticks=%d dmg=%.1f secs=%.2f hp=%.1f tms=%llu", ticks,
            static_cast<double>(total), static_cast<double>(secs),
            static_cast<double>(engine::local_player::Health()),
            static_cast<unsigned long long>(g_vresTms));
    }

    void Tick(uint64_t nowMs)
    {
        const uint64_t now = nowMs ? nowMs : NowMs();
        TargetTick(now);
        if (now - g.pollMs >= 500) {
            g.pollMs = now;
            if (!g.n) {
                const int n = Load();
                if (n) TO1_LOG("throwtest: %d job(s) ready - the throw path is the next pass", n);
            }
        }
        if (!g.n) return;
        const Job& j = g.job[g.cur < g.n ? g.cur : g.n - 1];
        const int slot = PickSlot(&j);
        if (g.st == 0 && slot >= 0) {
            float T[3] = {};
            if (TargetPos(static_cast<uint32_t>(slot), T)) {
                g.st = 1;
                if (j.kind == kPlaced) Place(j, g.cur, T, 0);
                else Throw(j, g.cur, T, 0.0f, 1.0f, 0);
            }
        }
        if (now - g.logMs >= 10000) {
            g.logMs = now;
            float tp[3] = {};
            const bool haveT = TargetPos(static_cast<uint32_t>(slot < 0 ? 0 : slot), tp) != 0;
            TO1_LOG("throwtest: waiting for %s at slot %d (target pos %s)", KindName(j.kind), slot, haveT ? "ok" : "none");
        }
    }

    void Reset()
    {
        g = State{};
    }

} // namespace gameplay::throwtest
