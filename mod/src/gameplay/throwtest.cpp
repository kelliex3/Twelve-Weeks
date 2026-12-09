// throwtest.cpp - automated throwable test harness
// (port of tools/ext/throwtest.c: job file, 8-direction probe, real throw /
// placed-bomb commit and the target-side verdict lines).
//
// Nothing runs unless t2r-throwtest.txt exists next to the exe. We never move a
// player: the target must be live and standing still before a job runs.
// Log "throwtest:".

#include "throwtest.hpp"

#include "log.hpp"
#include "engine/exe_side.hpp"
#include "engine/frame.hpp"
#include "engine/local-player.hpp"
#include "engine/object.hpp"
#include "engine/raycast.hpp"
#include "engine/script.hpp"
#include "engine/spawn.hpp"
#include "gameplay/armor.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/placed-bomb.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gameplay::throwtest {

    namespace {

        constexpr int kMaxPeers = 8;

        struct State {
            int n = 0, cur = 0, st = 0, slotDefault = -1;
            uint64_t pollFrame = 0, nextMs = 0, waitUntil = 0, stMs = 0, logMs = 0;
            uint64_t kFrame = 0, stableMs = 0;
            float stablePos[3] = {};
            Job job[kMaxJob];
            uint64_t ray[8][3] = {};
            float basePos[3] = {};
            int baseAng = 0, targetSlot = -1;
        } g;

        uint64_t NowMs() { return static_cast<uint64_t>(GetTickCount64()); }

        // target-side result staging (ext g_tt_res / g_tt_last_ms)
        struct Verdict { int reached = 0, best = -1; float ratio = 0.0f, dmg = 0.0f; } g_vres;
        uint64_t g_vresTms = 0;

        // the target side: B obeys A only while its side file exists (polled every 2 s)
        bool g_targetOn = false;
        bool ThrowTarget() { return g_targetOn; }

        int PeerDowned(int slot)
        {
            return slot >= 0 && slot < kMaxPeers
                && net::match::downed::PeerState(static_cast<uint8_t>(slot)) == net::match::downed::kStateDown;
        }

        // TARGET side: heal between blasts so each throw meets the same hp
        // (only with t2r-throwtest-target.txt). vest= and spot=x,y,z are read live.
        struct TargetMode {
            int heal = 0, vest = -1;
            uint64_t pollMs = 0, healMs = 0;
            float spot[3] = {};
            int spotOn = 0;
            float maxHp = 0.0f;
        } g_tgt;

        void TargetTick(uint64_t now)
        {
            if (now - g_tgt.pollMs > 2000) {
                g_tgt.pollMs = now;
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
            if (!g_tgt.heal || !net::match::liveness::Live())
                return;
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
            if (!(hp > 0.0f) || net::match::downed::IsDown() || g_tgt.maxHp < 1.0f)
                return;
            float world[8];
            if (g_tgt.spotOn && now - g_vresTms > 3000
                && engine::object::EntityWorld(SID("player"), world)) {
                const float dx = world[0] - g_tgt.spot[0], dz = world[2] - g_tgt.spot[2];
                if (dx * dx + dz * dz > 1.0f) {
                    const float q[4] = { world[4], world[5], world[6], world[7] };
                    engine::object::SetLocator(SID("player"), g_tgt.spot, q);
                    TO1_LOG("throwtest: target moved to its spot %.2f %.2f %.2f",
                        static_cast<double>(g_tgt.spot[0]), static_cast<double>(g_tgt.spot[1]),
                        static_cast<double>(g_tgt.spot[2]));
                }
            }
            const uint64_t quiet = g_vresTms > g_tgt.healMs ? g_vresTms : g_tgt.healMs;
            if (now - quiet < 3000)
                return;
            const bool needVest = g_tgt.vest >= 0
                && static_cast<int>(gameplay::armor::LocalVest() + 0.5f) != g_tgt.vest;
            if (hp >= g_tgt.maxHp - 0.5f && !needVest)
                return;
            g_tgt.healMs = now;
            if (hp < g_tgt.maxHp - 0.5f)
                DC::Call<"set-object-health">(SID("player"), g_tgt.maxHp);
            if (needVest)
                gameplay::armor::SetLocal(gameplay::armor::LocalHelm(), static_cast<float>(g_tgt.vest));
            TO1_LOG("throwtest: target healed to %.0f%s", static_cast<double>(g_tgt.maxHp),
                needVest ? " + vest set" : "");
        }

        // the thrower's readiness: why this job cannot start yet (nullptr = ready)
        const char* NotReady(const Job& j, int* slotOut, float targetPos[3])
        {
            const int slot = PickSlot(&j);
            *slotOut = slot;
            if (slot < 0 || slot >= kMaxPeers)
                return "no target player in the match";
            if (engine::local_player::Health() <= 0.0f || net::match::downed::IsDown())
                return "we are dead / downed";
            if (!TargetPos(static_cast<uint32_t>(slot), targetPos))
                return "target dead / respawning / no puppet";
            if (PeerDowned(slot) && !j.downedOk)
                return "target is downed";
            return nullptr;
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
        FILE* f = engine::exe_side::Open("t2r-throwtest.txt", "r");
        if (!f)
            return g.n;
        char buf[4096];
        const size_t r = std::fread(buf, 1, sizeof buf - 1, f);
        buf[r] = 0;
        std::fclose(f);
        char path[MAX_PATH];
        if (engine::exe_side::FullPath("t2r-throwtest.txt", path, MAX_PATH))
            std::remove(path);
        engine::exe_side::Forget("t2r-throwtest.txt");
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
        if (slot >= kMaxPeers || !out)
            return 0;
        const NetPlayer& p = NetPlayers::BySlot(static_cast<int>(slot));
        if (!p.IsActiveRemote() || !p.spawned || p.dead || !p.npcSid)
            return 0;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(p.npcSid));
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
        for (int s = 0; s < kMaxPeers; ++s) {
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
        if (!pos)
            return false;
        // the ext gives the item when the pack is empty (dc_direct add), then
        // commits the bomb at the chosen point.
        uint64_t carried = DC::Call_V2<"player-inventory-get-item-quantity">(SID("pipe-bomb"));
        if (!carried) {
            DC::Call_V2<"player-inventory-add-item-quantity">(SID("pipe-bomb"), 1, 0);
            carried = DC::Call_V2<"player-inventory-get-item-quantity">(SID("pipe-bomb"));
        }
        const int self = net::session::MySlot();
        const int mine = net::match::placed_bomb::Count();
        if (mine >= net::match::placed_bomb::core::kCapOwner) {
            TO1_LOG("throwtest: #%d placed dist %.2f SKIPPED - %d of our own bombs are still down (cap %d)",
                idx + 1, static_cast<double>(j.dist), mine, net::match::placed_bomb::core::kCapOwner);
            return false;
        }
        const bool ok = net::match::placed_bomb::Place(pos, self);
        TO1_LOG("throwtest: #%d placed dist %.2f %s sent: bomb at %.2f %.2f %.2f (dir %d deg; carried x%llu) -> %s tms %llu",
            idx + 1, static_cast<double>(j.dist), j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]), ang,
            static_cast<unsigned long long>(carried), ok ? "placed" : "REFUSED",
            static_cast<unsigned long long>(NowMs()));
        return ok;
    }

    bool Throw(const Job& j, int idx, const float T[3], float dx, float dz, int ang) noexcept
    {
        const uint64_t sid = KindSid(j.kind);
        float start[4] = { T[0] + dx * j.from, T[1] + 1.6f, T[2] + dz * j.from, 0.0f };
        float target[4] = { T[0], T[1], T[2], 0.0f };
        float vel[4];
        const float flight = j.from / 6.0f + 0.5f;   // flight time of the ballistic arc
        vel[0] = (target[0] - start[0]) / flight;
        vel[2] = (target[2] - start[2]) / flight;
        vel[1] = (target[1] - start[1] + 0.5f * 9.8f * flight * flight) / flight;
        vel[3] = 0.0f;
        const engine::spawn::ThrowableHandle h = engine::spawn::Throw(sid, start, target, vel);
        if (h.object) {
            // the throw message every peer uses to mirror the projectile
            ProjectileThrowEvent evt{};
            std::memcpy(evt.fromPos, start, sizeof evt.fromPos);
            std::memcpy(evt.toPos, target, sizeof evt.toPos);
            std::memcpy(evt.vel, vel, sizeof evt.vel);
            evt.throwableSID = sid;
            net::session::SendEvent(NEVT_THROWPROJECTILE, evt);
        }
        TO1_LOG("throwtest: #%d %s dist %.2f %s sent: landing %.2f %.2f %.2f (dir %d deg, thrown from %.1f m behind it) proj %p%s tms %llu",
            idx + 1, KindName(j.kind), static_cast<double>(j.dist),
            j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(T[0]), static_cast<double>(T[1]), static_cast<double>(T[2]), ang,
            static_cast<double>(j.from), h.object, h.projectile ? "" : " SPAWN FAILED",
            static_cast<unsigned long long>(NowMs()));
        return h.object != nullptr;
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
        TO1_LOG("throwtest: copy nearest %.2f %.2f %.2f vs burst %.2f %.2f %.2f (%.2f m)",
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]),
            static_cast<double>(burst[0]), static_cast<double>(burst[1]), static_cast<double>(burst[2]),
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

        if (!g.n) {
            const uint64_t frame = engine::frame::Count();
            if (frame - g.pollFrame < 30)
                return;
            g.pollFrame = frame;
            Load();
            return;
        }
        if (!net::match::liveness::Live()) {
            if (now - g.logMs > 10000) {
                g.logMs = now;
                TO1_LOG("throwtest: waiting - not in a running match (job %d of %d)", g.cur + 1, g.n);
            }
            return;
        }
        if (g.cur >= g.n) {
            TO1_LOG("throwtest: all %d job(s) done", g.n);
            g.n = 0;
            return;
        }
        Job& j = g.job[g.cur];

        if (g.st == 2) {   // waiting after the throw
            if (now < g.waitUntil)
                return;
            TO1_LOG("throwtest: #%d %s done (waited %d s)", g.cur + 1, KindName(j.kind), j.waitS);
            g.cur++;
            g.st = 0;
            g.nextMs = now + 1500;
            return;
        }

        if (g.st == 0) {   // wait for a live, still target
            if (now < g.nextMs)
                return;
            if (!g.stMs)
                g.stMs = now;
            int slot = -1;
            float target[3] = {};
            const char* why = NotReady(j, &slot, target);
            if (!why) {
                const float dx = target[0] - g.stablePos[0], dy = target[1] - g.stablePos[1],
                            dz = target[2] - g.stablePos[2];
                if (std::sqrt(dx * dx + dy * dy + dz * dz) > 0.3f || !g.stableMs) {
                    std::memcpy(g.stablePos, target, sizeof g.stablePos);
                    g.stableMs = now;
                }
                if (now - g.stableMs < 600)
                    why = "target is moving";
            } else {
                g.stableMs = 0;
            }
            if (why) {
                if (now - g.logMs > 10000) {
                    g.logMs = now;
                    TO1_LOG("throwtest: #%d waiting - %s", g.cur + 1, why);
                }
                if (now - g.stMs > 120000) {
                    TO1_LOG("throwtest: #%d %s dist %.2f SKIPPED - waited 120 s (%s)",
                        g.cur + 1, KindName(j.kind), static_cast<double>(j.dist), why);
                    g.cur++;
                    g.stMs = 0;
                    g.nextMs = now + 500;
                }
                return;
            }
            g.targetSlot = slot;
            std::memcpy(g.basePos, target, sizeof g.basePos);
            g.baseAng = (g.cur * 67) % 360;   // a different first direction per job
            for (int i = 0; i < 8; ++i) {
                float dx, dz;
                Dir(i, &dx, &dz);
                const Vector3 at{ target[0] + dx * j.dist, target[1], target[2] + dz * j.dist };
                // chest -> landing point (a wall between = cover)
                g.ray[i][0] = engine::raycast::KickWorldRay(
                    Vector3{ target[0], target[1] + 1.25f, target[2] }, Vector3{ at.x, at.y + 0.5f, at.z });
                // flat ground under the landing point, no ceiling within 3 m
                g.ray[i][1] = engine::raycast::KickWorldRay(
                    Vector3{ at.x, at.y + 3.0f, at.z }, Vector3{ at.x, at.y - 1.0f, at.z });
                // open sky / high ceiling over it
                g.ray[i][2] = engine::raycast::KickWorldRay(
                    Vector3{ at.x, at.y + 0.6f, at.z }, Vector3{ at.x, at.y + 4.0f, at.z });
            }
            g.kFrame = engine::frame::Count();
            g.st = 1;
            return;
        }

        // g.st == 1: the rays answered on a later frame
        if (engine::frame::Count() == g.kFrame)
            return;
        int pick = -1, pickAny = -1;
        for (int i = 0; i < 8; ++i) {
            const float tc = engine::raycast::RayT(g.ray[i][0]);
            const float tg = engine::raycast::RayT(g.ray[i][1]);
            const float tr = engine::raycast::RayT(g.ray[i][2]);
            const float len = std::sqrt(j.dist * j.dist + 0.75f * 0.75f);
            const int blocked = tc >= 0.0f && tc < 0.999f;
            const int hitd = static_cast<int>(tc * len * 100.0f);
            const float gy = 3.0f - tg * 4.0f;
            const int ground = g.ray[i][1] && tg >= 0.0f && tg < 0.999f && gy > -0.6f && gy < 0.6f;
            const int sky = !(tr >= 0.0f && tr < 0.999f);
            if (!ground)
                continue;
            if (pickAny < 0)
                pickAny = i;
            if (pick >= 0)
                continue;
            if (j.mode == 1) {
                if (blocked && hitd >= 30 && hitd <= static_cast<int>(len * 100.0f) - 30)
                    pick = i;
            } else if (j.mode == 0) {
                if (!blocked && sky)
                    pick = i;
            } else {
                pick = i;
            }
        }
        if (pick < 0 && j.mode == 2)
            pick = pickAny;
        if (pick < 0) {
            TO1_LOG("throwtest: #%d %s dist %.2f %s SKIPPED - none of the 8 directions around the target has %s",
                g.cur + 1, KindName(j.kind), static_cast<double>(j.dist),
                j.mode == 1 ? "behind-cover" : "open",
                j.mode == 1 ? "a wall between it and the landing point (and flat ground)"
                            : "open flat ground with a clear line");
            g.cur++;
            g.st = 0;
            g.stMs = 0;
            g.nextMs = now + 500;
            return;
        }
        float dx, dz;
        Dir(pick, &dx, &dz);
        const float T[3] = { g.basePos[0] + dx * j.dist, g.basePos[1], g.basePos[2] + dz * j.dist };
        float cur[3];
        // the target must not have moved while the rays were in flight
        if (!TargetPos(static_cast<uint32_t>(g.targetSlot), cur)
            || std::fabs(cur[0] - g.basePos[0]) + std::fabs(cur[2] - g.basePos[2]) > 0.8f) {
            TO1_LOG("throwtest: #%d target moved during the probe - retrying", g.cur + 1);
            g.st = 0;
            g.nextMs = now + 400;
            return;
        }
        const int ang = (g.baseAng + pick * 45) % 360;
        if (j.kind == kPlaced)
            Place(j, g.cur, T, ang);
        else
            Throw(j, g.cur, T, dx, dz, ang);
        g.st = 2;
        g.stMs = 0;
        g.waitUntil = now + static_cast<uint64_t>(j.waitS) * 1000;
    }

    void Reset()
    {
        g = State{};
        g_tgt = TargetMode{};
        g_targetOn = false;
        g_vres = Verdict{};
        g_vresTms = 0;
    }

} // namespace gameplay::throwtest
