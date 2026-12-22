// bot-commands-combat.cpp: DEV test bot - the combat commands (aimat / duel-human /
// melee / waitswing / dodge / counter / escape / qte / pullout).
#include "engine/core/math.hpp"
#include "gameplay/dev/bot-commands-internal.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "log.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/padinject.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/presentation/nametag.hpp"
#include "net/anim/paired.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot::cmd {

    int Combat(const Ctx& c)
    {
        if (std::strcmp(c.cmd, "aimat") == 0) {
            // "aimat <ms> [height m]" = closed-loop camera aim onto the opponent's body via the right stick
            int ms = 1500;
            float h = 1.2f;
            std::sscanf(c.args, "%d %f", &ms, &h);
            const int s = Opp(c.o);
            float cp[3], cd[3];
            if (s < 0 || !net::match::nametag::CamPosDir(cp, cd)) return c.el > 10000 ? (std::snprintf(c.why, c.wn, "no live enemy / no camera"), -1) : 0;
            if (g.ph == 0) {
                engine::padinject::Press("aim", 0);
                engine::padinject::Press("aim", 0);
                g.ph = 1;
                g.a0 = 0;
            }
            const float tx = c.o[0] - cp[0], ty = c.o[1] + h - cp[1], tz = c.o[2] - cp[2];
            const float fl = ::engine::math::Len2(tx, tz);
            const float ey = std::atan2(tx, tz) - std::atan2(cd[0], cd[2]);
            const float ep = std::atan2(ty, fl) - std::atan2(cd[1], ::engine::math::Len2(cd[0], cd[2]));
            static float sy = 1.0f, sp = 1.0f, pey = 0.0f, pep = 0.0f;
            if (!g.a0 || c.now - g.a0 >= 250) {
                if (g.a0) {
                    if (::engine::math::Abs(pey) > 0.05f && ::engine::math::Abs(ey) > ::engine::math::Abs(pey) + 0.01f) sy = -sy;
                    if (::engine::math::Abs(pep) > 0.05f && ::engine::math::Abs(ep) > ::engine::math::Abs(pep) + 0.01f) sp = -sp;
                }
                pey = ey;
                pep = ep;
                g.a0 = c.now;
            }
            float rx = sy * ey * 4.0f, ry = sp * ep * 4.0f;
            if (::engine::math::Abs(rx) < 0.2f) rx = rx < 0 ? -0.2f : 0.2f;
            if (::engine::math::Abs(ry) < 0.2f) ry = ry < 0 ? -0.2f : 0.2f;
            if (rx > 1.0f) rx = 1.0f;
            if (rx < -1.0f) rx = -1.0f;
            if (ry > 1.0f) ry = 1.0f;
            if (ry < -1.0f) ry = -1.0f;
            if (::engine::math::Abs(ey) < 0.008f) rx = 0.0f;
            if (::engine::math::Abs(ep) < 0.008f) ry = 0.0f;
            engine::pad::Stick(0.0f, 0.0f, rx, ry, 60);
            if (c.el < static_cast<uint64_t>(ms)) return 0;
            engine::pad::StickOff();
            std::snprintf(c.why, c.wn, "camera on slot %d: yaw error %.1f deg, pitch error %.1f deg (stick signs %+.0f %+.0f), dist %.1f m", s,
                static_cast<double>(ey * 57.2958f), static_cast<double>(ep * 57.2958f), sy, sp, static_cast<double>(fl));
            return 1;
        }
        if (std::strcmp(c.cmd, "duel-human") == 0) {
            // "duel-human <aggressor|dodger|average> [seed N] [ms N]" = a long-running
            // human fight model against the nearest enemy: reacts to its swing with a
            // dodge, swings back in the gaps, with a deterministic per-seed jitter.
            char mode[16] = "average";
            int seed = 0, ms = 120000;
            std::sscanf(c.args, "%15s", mode);
            if (const char* q = std::strstr(c.args, "seed")) seed = std::atoi(q + 4);
            if (const char* q = std::strstr(c.args, "ms")) ms = std::atoi(q + 2);
            if (ms < 1000) ms = 1000;
            if (g.ph == 0) {
                g.ph = 1;
                g.a0 = c.now;
                g.a1 = 0;
                g.i0 = static_cast<uint32_t>(seed);
                g.i1 = 0;
                g.f0 = 0.0f;
                TO1_LOG("bot: duel-human %s (seed %d, %d ms) - fighting the nearest enemy tms %llu",
                    mode, seed, ms, static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            if (c.el >= static_cast<uint64_t>(ms)) {
                std::snprintf(c.why, c.wn, "duel-human %s over: %.0f action(s)", mode, static_cast<double>(g.f0));
                return 1;
            }
            const int s = Opp(c.o);
            if (s < 0 || !c.haveMe) return c.el > kTimeoutWalk ? (std::snprintf(c.why, c.wn, "no live enemy"), -1) : 0;
            const bool busy = OurSwing() || net::anim::paired::Active() || net::match::downed::IsDown();
            const uint64_t sw = melee_dodge::SwingMs(s);
            const bool theirs = sw && c.now >= sw && c.now - sw < 1200;
            const int md = std::strcmp(mode, "dodger") == 0 ? 0 : std::strcmp(mode, "aggressor") == 0 ? 2 : 1;
            auto rnd = [&]() {
                g.i0 = g.i0 * 1664525u + 1013904223u;
                return g.i0;
            };
            if (theirs && !busy && md != 2) {          // dodge the announced swing
                if (!g.i1) {
                    g.a1 = c.now + 120 + rnd() % 220;
                    g.i1 = 1;
                }
                else if (c.now >= g.a1) {
                    PadPress("evade", 120);
                    g.i1 = 0;
                    g.f0 += 1.0f;
                }
            } else if (!busy && (!theirs || md == 2)) {  // swing in the gap
                if (c.now - g.a1 >= 350 + rnd() % 300) {
                    PadPress("melee-attack", 110);
                    g.a1 = c.now;
                    g.f0 += 1.0f;
                }
            }
            return 0;
        }
        if (std::strcmp(c.cmd, "melee") == 0) {
            int n = 1, gap = 900;
            std::sscanf(c.args, "%d %d", &n, &gap);
            if (n < 1) n = 1;
            if (g.ph == 0) {
                g.i0 = 0;
                g.i1 = 0;
                g.ph = 1;
                g.a0 = 0;
            }
            if (g.ph == 1) {
                if (g.i0 >= n) {
                    std::snprintf(c.why, c.wn, "%d press(es), %d started a swing", n, g.i1);
                    return g.i1 > 0 ? 1 : -1;
                }
                g.a0 = c.now;
                g.a1 = OurSwing() ? 0 : 1;
                g.f0 = 0.0f;
                PadPress("melee-attack", 110);
                g.ph = 2;
                TO1_LOG("bot: melee press %d/%d injected tms %llu", g.i0 + 1, n, static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            const bool started = OurSwing() && g.f0 == 0.0f;
            if (started) {
                g.f0 = static_cast<float>(c.now - g.a0);
                g.i1++;
                TO1_LOG("bot: melee press %d: swing started %.0f ms after the press tms %llu", g.i0 + 1, static_cast<double>(g.f0), static_cast<unsigned long long>(PT_MS()));
            }
            if (c.now - g.a0 >= static_cast<uint64_t>(gap)) {
                if (g.f0 == 0.0f)
                    TO1_LOG("bot: melee press %d: NO swing within %d ms (pace lock, dodge lock or a busy state?) tms %llu",
                        g.i0 + 1, gap, static_cast<unsigned long long>(PT_MS()));
                g.i0++;
                g.ph = 1;
            }
            return 0;
        }
        if (std::strcmp(c.cmd, "waitswing") == 0) {
            int to = 10000;
            std::sscanf(c.args, "%d", &to);
            // wait until any enemy announces a swing (the dodge swing announce)
            for (int q = 0; q < kMaxPeers; ++q) {
                const uint64_t sm = melee_dodge::SwingMs(q);
                if (sm && c.now >= sm && c.now - sm < 1500 && q != BotSelf() && !NetPlayers::SlotIsFriendly(q)) {
                    std::snprintf(c.why, c.wn, "slot %d announced a swing (%llu ms ago)", q,
                        static_cast<unsigned long long>(c.now - sm));
                    return 1;
                }
            }
            return c.el > static_cast<uint64_t>(to) ? (std::snprintf(c.why, c.wn, "no swing announced in %d ms", to), -1) : 0;
        }
        if (std::strcmp(c.cmd, "dodge") == 0) {
            char dir[12] = "any", at[12] = "120";
            std::sscanf(c.args, "%11s %11s", dir, at);
            if (g.ph == 0) {
                g.a0 = c.now;
                g.i0 = -1;
                g.ph = std::strcmp(at, "now") ? 1 : 2;
                if (g.ph == 1) TO1_LOG("bot: dodge dir %s waits for the next swing announce, press at +%s ms", dir, at);
            }
            if (g.ph == 1) {
                for (int q = 0; q < kMaxPeers; ++q) {
                    const uint64_t sm = melee_dodge::SwingMs(q);
                    if (sm && c.now >= sm && c.now - sm < 1500 && q != BotSelf() && !NetPlayers::SlotIsFriendly(q)) {
                        g.i0 = q;
                        g.a1 = sm + static_cast<uint64_t>(std::atoi(at));
                        g.ph = 3;
                        TO1_LOG("bot: dodge: slot %d swing announced %llu ms ago - evade press due in %lld ms tms %llu",
                            q, static_cast<unsigned long long>(c.now - sm), static_cast<long long>(g.a1 - c.now),
                            static_cast<unsigned long long>(PT_MS()));
                        break;
                    }
                }
                return c.el > kTimeoutDefault ? (std::snprintf(c.why, c.wn, "no enemy swing announced in 10 s"), -1) : 0;
            }
            if (g.ph == 3 && c.now < g.a1) return 0;
            if (g.ph == 3 || g.ph == 2) {
                g.a1 = c.now;
                PadPress("evade", 120);
                g.ph = 4;
                TO1_LOG("bot: dodge: evade press injected (charges %d) tms %llu",
                    melee_dodge::Charges(), static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            if (g.ph == 4) {
                if (melee_dodge::Charges() < 2 || melee_dodge::Iframes(c.now)) {
                    std::snprintf(c.why, c.wn, "the dodge engine took the press: i-frames %s, charges %d",
                        melee_dodge::Iframes(c.now) ? "on" : "off", melee_dodge::Charges());
                    return 1;
                }
                return c.now - g.a1 > 700 ? (std::snprintf(c.why, c.wn, "press NOT taken (no window open?)"), -1) : 0;
            }
            return -1;
        }
        if (std::strcmp(c.cmd, "counter") == 0) {
            if (g.ph == 0) {
                g.a0 = 0;
                g.ph = 1;
            }
            if (g.ph == 1) {
                if (dcounter::ArmedAt(c.now) && c.now >= melee_dodge::CadenceState().atkLockUntil) {
                    PadPress("melee-attack", 110);
                    g.a0 = c.now;
                    g.ph = 2;
                    TO1_LOG("bot: counter: armed, melee press injected (%lld ms of window left) tms %llu",
                        static_cast<long long>(0), static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                return c.el > 4000 ? (std::snprintf(c.why, c.wn, "the dodge counter was never armed in 4 s (no successful dodge?)"), -1) : 0;
            }
            return c.now - g.a0 > 1200 ? (std::snprintf(c.why, c.wn, "no counter started"), -1) : 0;
        }
        if (std::strcmp(c.cmd, "escape") == 0) {
            if (g.ph == 0) g.ph = 1;
            if (g.ph == 1) {
                PadPress("evade", 120);
                g.a0 = c.now;
                g.ph = 2;
                TO1_LOG("bot: escape: evade press injected tms %llu", static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            return c.now - g.a0 > 800 ? (std::snprintf(c.why, c.wn, "press taken but no escape registered"), -1) : 0;
        }
        if (std::strcmp(c.cmd, "qte") == 0) {
            // as a pinned victim: press E (escape) at_ms after the pin QTE opens
            int at = 150;
            std::sscanf(c.args, "%d", &at);
            if (g.ph == 0) {
                g.ph = 1;
                g.a0 = melee_duel_pin::QteOpen() ? c.now : 0;
            }
            if (g.ph == 1) {
                if (melee_duel_pin::QteOpen() && !g.a0) {
                    g.a0 = c.now;
                    g.a1 = c.now + static_cast<uint64_t>(at);
                    g.ph = 3;
                    TO1_LOG("bot: qte: pin QTE open - E in %d ms tms %llu", at, static_cast<unsigned long long>(PT_MS()));
                }
                return c.el > 30000 ? (std::snprintf(c.why, c.wn, "no pin QTE in 30 s"), -1) : 0;
            }
            if (g.ph == 3) {
                if (c.now < g.a1) return 0;
                PadPress("interact", 120);
                g.ph = 4;
                g.a1 = c.now;
                TO1_LOG("bot: qte: E injected tms %llu", static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            if (g.ph == 4) {
                if (!melee_duel_pin::QteOpen()) {
                    std::snprintf(c.why, c.wn, "QTE press taken");
                    return 1;
                }
                return c.now - g.a1 > 700 ? (std::snprintf(c.why, c.wn, "QTE press not taken"), -1) : 0;
            }
            return -1;
        }
        if (std::strcmp(c.cmd, "pullout") == 0) {
            if (g.ph == 0) {
                PadPress("melee-attack", 110);
                g.ph = 1;
                g.a1 = c.now;
                TO1_LOG("bot: pullout: melee press injected tms %llu", static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            return c.now - g.a1 > 15000 ? (std::snprintf(c.why, c.wn, "no pull-out (see the pullout: lines)"), -1) : 0;
        }
        return kUnhandled;
    }

} // namespace gameplay::bot::cmd
