// throwtest.cpp - automated throwable test harness
// (port of tools/ext/throwtest.c: the job state machine, the 8-direction probe
// and the public data API).
//
// The job-file parser is throwtest-file.cpp, the target-side verdict lines are
// throwtest-target.cpp and the real throw / placed-bomb commit is
// throwtest-throw.cpp.
//
// Nothing runs unless t2r-throwtest.txt exists next to the exe. We never move a
// player: the target must be live and standing still before a job runs.
// Log "throwtest:".

#include "gameplay/diag/throwtest.hpp"

#include "throwtest-internal.hpp"

#include "log.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cmath>
#include <cstring>

namespace gameplay::throwtest {

    namespace {

        constexpr int kMaxPeers = 8;

        int PeerDowned(int slot)
        {
            return slot >= 0 && slot < kMaxPeers
                && net::match::downed::PeerState(static_cast<uint8_t>(slot)) == net::match::downed::kStateDown;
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

    namespace detail {

        uint64_t Ms() { return engine::frame::Ms(); }

    } // namespace detail

    const char* KindName(int k) noexcept
    {
        return k == kNail ? "nail" : k == kMolo ? "molotov" : k == kStun ? "stun" : k == kSmoke ? "smoke" : "placed";
    }

    uint64_t KindSid(int k) noexcept
    {
        return k == kNail ? SID("pipe-bomb") : k == kMolo ? SID("molotov")
             : k == kStun ? SID("stun-bomb") : k == kSmoke ? SID("smoke-bomb") : 0;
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
        if (!::engine::math::IsFinite(t.Position.x + t.Position.y + t.Position.z)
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
        const float a = ::engine::math::DegToRad(static_cast<float>(g.baseAng + i * 45));
        if (dx) *dx = std::sin(a);
        if (dz) *dz = std::cos(a);
    }

    void Tick(uint64_t nowMs)
    {
        const uint64_t now = nowMs ? nowMs : detail::Ms();
        detail::TargetTick(now);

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
                if (::engine::math::Distance(target, g.stablePos) > 0.3f || !g.stableMs) {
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
            const float span[3] = { j.dist, 0.75f, 0.0f };   // reach + chest-to-landing drop
            const float len = ::engine::math::Length(span);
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
            || ::engine::math::Abs(cur[0] - g.basePos[0]) + ::engine::math::Abs(cur[2] - g.basePos[2]) > 0.8f) {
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
        g = detail::State{};
        detail::ResetTarget();
    }

} // namespace gameplay::throwtest
