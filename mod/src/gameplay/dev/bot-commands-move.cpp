// bot-commands-move.cpp: DEV test bot - the movement commands (face / approach /
// retreat / box / towall / pullpos).
#include "engine/core/math.hpp"
#include "gameplay/dev/bot-commands-internal.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "log.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/flow/match.hpp"
#include "net/anim/paired.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot::cmd {

    int Move(const Ctx& c)
    {
        if (std::strcmp(c.cmd, "face") == 0) {
            char who[16] = "";
            int ms = 300;
            std::sscanf(c.args, "%15s %d", who, &ms);
            if (who[0] && std::strcmp(who, "nearest")) g.tslot = std::atoi(who);
            else if (std::strcmp(who, "nearest") == 0) g.tslot = -1;
            const int s = Opp(c.o);
            if (s < 0 || !c.haveMe) return c.el > kTimeoutDefault ? (std::snprintf(c.why, c.wn, "no live enemy to face"), -1) : 0;
            const float yaw = std::atan2(c.o[0] - c.me[0], c.o[2] - c.me[2]);
            SetPose(c.me, c.me[0], c.me[2], yaw);
            if (c.el < static_cast<uint64_t>(ms)) return 0;
            std::snprintf(c.why, c.wn, "faced slot %d (yaw %.0f deg, flat dist %.2f m)", s, static_cast<double>(yaw * 57.2958f),
                static_cast<double>(::engine::math::HDistance(c.o, c.me)));
            return 1;
        }
        if (std::strcmp(c.cmd, "pullpos") == 0) {
            // ps45 prone: next to the nearest prone enemy, on one side of its body
            // axis (0 past its head, +90 its left, 180 its feet), m away, facing it
            char side[16] = "feet";
            float m = 1.0f;
            std::sscanf(c.args, "%15s %f", side, &m);
            const int s = Opp(c.o);
            if (s < 0 || !c.haveMe) return c.el > kTimeoutDefault ? (std::snprintf(c.why, c.wn, "no live enemy for pullpos"), -1) : 0;
            const NetPlayer& vp = NetPlayers::BySlot(s);
            const Transform vt = LOCATOR::GET_TRANSFORM(vp.npcSid);
            if (!::engine::math::IsFinite(vt.Position.x)) return c.el > kTimeoutDefault ? (std::snprintf(c.why, c.wn, "no victim locator"), -1) : 0;
            const float fx = 2.0f * (vt.Rotation.x * vt.Rotation.z + vt.Rotation.w * vt.Rotation.y);
            const float fz = 1.0f - 2.0f * (vt.Rotation.x * vt.Rotation.x + vt.Rotation.y * vt.Rotation.y);
            const float bearing = std::strcmp(side, "left") == 0 ? 90.0f
                                : std::strcmp(side, "right") == 0 ? -90.0f
                                : std::strcmp(side, "head") == 0 ? 0.0f : 180.0f;
            const float a = bearing * ::engine::math::kDegToRad;
            // +x is the body's left when facing +z: left = (fz, -fx)
            const float dx = fx * std::cos(a) + fz * std::sin(a);
            const float dz = fz * std::cos(a) - fx * std::sin(a);
            const float px = vt.Position.x + dx * m, pz = vt.Position.z + dz * m;
            const float yaw = std::atan2(vt.Position.x - px, vt.Position.z - pz);
            float t[4] = { px, vt.Position.y, pz, yaw * ::engine::math::kRadToDeg };
            Teleport(t);
            std::snprintf(c.why, c.wn, "pullpos %s %.2f m at slot %d -> %.2f %.2f yaw %.0f", side, static_cast<double>(m), s,
                static_cast<double>(px), static_cast<double>(pz), static_cast<double>(yaw * 57.2958f));
            return 1;
        }
        if (std::strcmp(c.cmd, "box") == 0) {
            // "box [dist]" = stand dist m (default 1.0) from the nearest closed + ready
            // supply box facing it, then press interact.
            float dist = 1.0f;
            std::sscanf(c.args, "%f", &dist);
            if (!BotReady()) return c.el > kTimeoutWalk ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            if ((net::anim::paired::Active() || OurSwing()) && c.el < kTimeoutDefault) return 0;
            const float nowSec = net::match::Get().NowSec();
            NetPlayers::SupplyBox* best = nullptr;
            float bd = 1e9f;
            for (NetPlayers::SupplyBox& b : NetPlayers::supplyBoxes) {
                if (!b.CanOpenSupplyBox(nowSec)) continue;
                const float d = b.GetDistanceToPlayer();
                if (d < bd) {
                    bd = d;
                    best = &b;
                }
            }
            if (!best) {
                std::snprintf(c.why, c.wn, "no closed + ready supply box on this map");
                return -1;
            }
            const Transform t = LOCATOR::GET_TRANSFORM(best->boxSID);
            if (!::engine::math::IsFinite(t.Position.x)) {
                std::snprintf(c.why, c.wn, "supply box locator unreadable");
                return -1;
            }
            float dx = c.me[0] - t.Position.x, dz = c.me[2] - t.Position.z;
            float dl = ::engine::math::Len2(dx, dz);
            if (dl < 0.05f) {
                dx = 0.0f;
                dz = 1.0f;
                dl = 1.0f;
            }
            dx /= dl;
            dz /= dl;
            const float px = t.Position.x + dx * dist, pz = t.Position.z + dz * dist;
            const float yaw = std::atan2(t.Position.x - px, t.Position.z - pz) * 57.2958f;
            float tt[4] = { px, t.Position.y, pz, yaw };
            Teleport(tt);
            PadPress("interact", 120);
            std::snprintf(c.why, c.wn, "stood %.2f m from supply box %llx (was %.2f m), interact pressed",
                static_cast<double>(dist), static_cast<unsigned long long>(best->boxSID), static_cast<double>(bd));
            return 1;
        }
        if (std::strcmp(c.cmd, "approach") == 0 || std::strcmp(c.cmd, "retreat") == 0) {
            const int ap = c.cmd[0] == 'a';
            float m = 1.4f;
            char mode[8] = "run";
            std::sscanf(c.args, "%f %7s", &m, mode);
            const int s = Opp(c.o);
            if (s < 0 || !c.haveMe) return c.el > kTimeoutDefault ? (std::snprintf(c.why, c.wn, "no live enemy"), -1) : 0;
            float dx = c.o[0] - c.me[0], dz = c.o[2] - c.me[2];
            const float d = ::engine::math::Len2(dx, dz);
            if (c.el < 60) {
                g.pvT = 0;
                g.walkT0 = 0;
                g.walkCk = 0;
            }
            if (ap ? d <= m + 0.05f : d >= m - 0.05f) {
                StickOff();
                std::snprintf(c.why, c.wn, "reached flat distance %.2f m to slot %d in %llu ms", static_cast<double>(d), s,
                    static_cast<unsigned long long>(c.el));
                return 1;
            }
            if (c.el > kTimeoutWalk) {
                StickOff();
                std::snprintf(c.why, c.wn, "timeout, still %.2f m from slot %d (wanted %s %.2f)", static_cast<double>(d), s,
                    ap ? "<=" : ">=", static_cast<double>(m));
                return -1;
            }
            if (ap && d > m + 8.0f) {
                // far: teleport to 5 m short, then walk the rest
                const float k = (d - m - 5.0f) / d;
                float t[4] = { c.me[0] + dx * k, c.o[1], c.me[2] + dz * k, std::atan2(dx, dz) * 57.2958f };
                Teleport(t);
                TO1_LOG("bot: approach teleported %.1f m closer (far), walking the last 5 m tms %llu",
                    static_cast<double>(d - m - 5.0f), static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            {
                const float hd = ap ? std::atan2(dx, dz) : std::atan2(-dx, -dz);
                float mag = std::strcmp(mode, "walk") == 0 ? 0.5f : 1.0f;
                const float rem = ap ? d - m : m - d;
                if (rem < 0.9f) {
                    float k = rem / 0.9f;
                    if (k < 0.45f) k = 0.45f;
                    if (k < mag) mag = k;
                }
                if (g.walkCk == 0) {
                    g.walkCk = c.now;
                    g.walkD0 = d;
                }
                else if (c.now - g.walkCk >= 2500) {
                    const float prog = ap ? g.walkD0 - d : d - g.walkD0;
                    if (prog < 0.3f) {
                        StickOff();
                        TO1_LOG("bot: pad walk made no progress in 2.5 s (%.2f m -> %.2f m) - teleporting tms %llu",
                            static_cast<double>(g.walkD0), static_cast<double>(d), static_cast<unsigned long long>(PT_MS()));
                        float t[4] = { c.o[0] - (c.o[0] - c.me[0]) / d * m, c.o[1], c.o[2] - (c.o[2] - c.me[2]) / d * m, std::atan2(dx, dz) * 57.2958f };
                        Teleport(t);
                        return 1;
                    }
                    g.walkCk = c.now;
                    g.walkD0 = d;
                }
                PadWalk(c.me, hd, mag);
                return 0;
            }
        }
        if (std::strcmp(c.cmd, "towall") == 0) {
            // put us with our back to the nearest flat wall - the ext's 16 directions x 3 heights + knee rays
            struct Cast {
                uint64_t j[16][5];
                float org[3];
            };
            static Cast cast;
            float gap = 0.45f;
            std::sscanf(c.args, "%f", &gap);
            if (!c.haveMe) {
                std::snprintf(c.why, c.wn, "no locator");
                return -1;
            }
            if (g.ph == 0) {
                cast.org[0] = c.me[0];
                cast.org[1] = c.me[1];
                cast.org[2] = c.me[2];
                for (int i = 0; i < 16; i++) {
                    const float a = static_cast<float>(i) * 0.39269908f, sx = std::sin(a), sz = std::cos(a);
                    for (int k = 0; k < 5; k++) {
                        const float so = k == 3 ? 0.35f : k == 4 ? -0.35f : 0.0f;
                        const Vector3 f{ cast.org[0] + so * sz, cast.org[1] + (k == 2 ? 1.8f : k == 1 ? 1.2f : 0.45f), cast.org[2] - so * sx };
                        const Vector3 t{ f.x + 25.0f * sx, f.y, f.z + 25.0f * sz };
                        cast.j[i][k] = engine::raycast::KickWorldRay(f, t, engine::raycast::kMaskStaticWorld, SID("player"));
                    }
                }
                g.ph = 1;
                return 0;
            }
            int best = -1;
            float bd = 99.0f;
            for (int i = 0; i < 16 && best < 0; i++) {
                float t[5];
                bool ok = true;
                for (int k = 0; k < 5 && ok; k++) {
                    t[k] = engine::raycast::RayT(cast.j[i][k]);
                    ok = t[k] >= 0.0f && t[k] < 1.0f;
                }
                if (!ok) continue;
                if (::engine::math::Abs(t[0] - t[1]) * 25.0f >= 0.25f || ::engine::math::Abs(t[2] - t[1]) * 25.0f >= 0.25f) continue;
                if (::engine::math::Abs(t[3] - t[0]) * 25.0f >= 0.3f || ::engine::math::Abs(t[4] - t[0]) * 25.0f >= 0.3f) continue;
                const float d = 25.0f * (t[0] < t[1] ? t[0] : t[1]);
                if (d > gap + 0.05f && d < bd) {
                    bd = d;
                    best = i;
                }
            }
            // second pass now that every answer is in
            if (best < 0) {
                for (int i = 0; i < 16; i++) {
                    float t[5];
                    bool ok = true;
                    for (int k = 0; k < 5 && ok; k++) {
                        t[k] = engine::raycast::RayT(cast.j[i][k]);
                        ok = t[k] >= 0.0f && t[k] < 1.0f;
                    }
                    if (!ok) continue;
                    if (::engine::math::Abs(t[0] - t[1]) * 25.0f >= 0.25f || ::engine::math::Abs(t[2] - t[1]) * 25.0f >= 0.25f) continue;
                    if (::engine::math::Abs(t[3] - t[0]) * 25.0f >= 0.3f || ::engine::math::Abs(t[4] - t[0]) * 25.0f >= 0.3f) continue;
                    const float d = 25.0f * (t[0] < t[1] ? t[0] : t[1]);
                    if (d > gap + 0.05f && d < bd) {
                        bd = d;
                        best = i;
                    }
                }
            }
            if (best < 0) {
                std::snprintf(c.why, c.wn, "no flat wall within 25 m");
                return -1;
            }
            const float a = static_cast<float>(best) * ::engine::math::kDegToRad, sx = std::sin(a), sz = std::cos(a);
            float t[4] = { cast.org[0] + sx * (bd - gap), cast.org[1], cast.org[2] + sz * (bd - gap), std::atan2(-sx, -sz) * ::engine::math::kRadToDeg };
            Teleport(t);
            std::snprintf(c.why, c.wn, "wall %.2f m away at %d deg - placed %.2f m off it, facing away", static_cast<double>(bd), best * 225 / 10, static_cast<double>(gap));
            return 1;
        }
        return kUnhandled;
    }

} // namespace gameplay::bot::cmd
