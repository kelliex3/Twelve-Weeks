// throwtest-target.cpp - the target side of the throwable harness (port of the
// target / verdict half of tools/ext/throwtest.c).
//
// B obeys A only while its side file exists: t2r-throwtest-target.txt turns the
// heal loop on (optionally "vest=N" and "spot=x,y,z"), and the explosives
// owner calls the verdict functions here on B. All lines keep the ext's shapes.

#include "throwtest-internal.hpp"

#include "log.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/math.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/script.hpp"
#include "gameplay/armor.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/online/net-session.hpp"
#include "sid/sid.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gameplay::throwtest {

    namespace {

        // target-side result staging (ext g_tt_res / g_tt_last_ms)
        struct Verdict { int reached = 0, best = -1; float ratio = 0.0f, dmg = 0.0f; } g_vres;
        uint64_t g_vresTms = 0;

        // the target side: B obeys A only while its side file exists (polled every 2 s)
        bool g_targetOn = false;
        bool ThrowTarget() { return g_targetOn; }

        // TARGET side: heal between blasts so each throw meets the same hp
        // (only with t2r-throwtest-target.txt). vest= and spot=x,y,z are read live.
        struct TargetMode {
            int heal = 0, vest = -1;
            uint64_t pollMs = 0, healMs = 0;
            float spot[3] = {};
            int spotOn = 0;
            float maxHp = 0.0f;
        } g_tgt;

    } // namespace

    namespace detail {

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
                if (::engine::math::SqHDistance(world, g_tgt.spot) > 1.0f) {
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
                ENTITY::SET_HEALTH(SID("player"), g_tgt.maxHp);
            if (needVest)
                gameplay::armor::SetLocal(gameplay::armor::LocalHelm(), static_cast<float>(g_tgt.vest));
            TO1_LOG("throwtest: target healed to %.0f%s", static_cast<double>(g_tgt.maxHp),
                needVest ? " + vest set" : "");
        }

        void ResetTarget()
        {
            g_tgt = TargetMode{};
            g_targetOn = false;
            g_vres = Verdict{};
            g_vresTms = 0;
        }

    } // namespace detail

    void VerdictBurst(int kind, int slot, const float pos[3], const float feet[3],
                      float dist, float reach, float scale) noexcept
    {
        if (!ThrowTarget() || !pos || !feet) return;
        g_vresTms = detail::NowMs();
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
        g_vresTms = detail::NowMs();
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
        g_vresTms = detail::NowMs();
        const float body[3] = { feet[0], feet[1] + 0.9f, feet[2] };
        TO1_LOG("throwtest: result kind=%s slot=%d dist=%.2f probes=%d/6 best=%d ratio=%.2f dmg_calc=%.0f hp_before=%.1f hp_after=%.1f vest_before=%.0f vest_after=%.0f downed=%d killed=%d tms=%llu",
            KindName(kind), slot, static_cast<double>(::engine::math::Distance(pos, body)),
            g_vres.reached, g_vres.best, static_cast<double>(g_vres.ratio), static_cast<double>(g_vres.dmg),
            static_cast<double>(hpBefore), static_cast<double>(hpAfter),
            static_cast<double>(vestBefore), static_cast<double>(vestAfter),
            net::match::downed::IsDown() ? 1 : 0, hpAfter <= 0.0f ? 1 : 0,
            static_cast<unsigned long long>(g_vresTms));
    }

    void VerdictCopy(const float pos[3], const float burst[3]) noexcept
    {
        if (!ThrowTarget() || !pos || !burst) return;
        TO1_LOG("throwtest: copy nearest %.2f %.2f %.2f vs burst %.2f %.2f %.2f (%.2f m)",
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]),
            static_cast<double>(burst[0]), static_cast<double>(burst[1]), static_cast<double>(burst[2]),
            static_cast<double>(::engine::math::Distance(pos, burst)));
    }

    void VerdictStunned() noexcept { if (ThrowTarget()) TO1_LOG("throwtest: stunned"); }

    void VerdictFire(int ticks, float total, float secs) noexcept
    {
        if (!ThrowTarget()) return;
        g_vresTms = detail::NowMs();
        TO1_LOG("throwtest: fire ticks=%d dmg=%.1f secs=%.2f hp=%.1f tms=%llu", ticks,
            static_cast<double>(total), static_cast<double>(secs),
            static_cast<double>(engine::local_player::Health()),
            static_cast<unsigned long long>(g_vresTms));
    }

} // namespace gameplay::throwtest
