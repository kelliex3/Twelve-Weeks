// bot-commands-scenario.cpp: DEV test bot - program setup commands (wait /
// mark / target / god / hp / weapon / teleport) and the stance / anim / menu ones.
#include "gameplay/dev/bot-commands-internal.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "log.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "engine/character/backpack-prop.hpp"
#include "net/ui/net-gui2.hpp"
#include "net/anim/paired.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot::cmd {

    namespace {

        const char* WeaponId(const char* w)
        {
            if (std::strcmp(w, "pipe") == 0) return "lead-pipe";
            if (std::strcmp(w, "bat") == 0) return "baseball-bat";
            if (std::strcmp(w, "knife") == 0) return "knife-survival-mel-player";
            return w;
        }

    } // namespace

    // ---- setup: runs before the live-match gate (each command gates itself) ----
    int Setup(const Ctx& c)
    {
        if (std::strcmp(c.cmd, "wait") == 0) return c.el >= static_cast<uint64_t>(std::atoi(c.args)) ? 1 : 0;
        if (std::strcmp(c.cmd, "mark") == 0) {
            TO1_LOG("bot: MARK %s tms %llu", c.args, static_cast<unsigned long long>(PT_MS()));
            return 1;
        }
        if (std::strcmp(c.cmd, "target") == 0) {
            g.tslot = !std::strcmp(c.args, "nearest") || !*c.args ? -1 : std::atoi(c.args);
            return 1;
        }
        if (std::strcmp(c.cmd, "god") == 0) {
            g.god = std::atoi(c.args);
            return 1;
        }
        if (std::strcmp(c.cmd, "hp") == 0) {
            if (!BotReady()) return c.el > kTimeoutWalk ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            const float v = static_cast<float>(std::atof(c.args));
            PLAYER::SET_HEALTH(static_cast<int>(v));
            std::snprintf(c.why, c.wn, "hp set to %.0f", static_cast<double>(v));
            return 1;
        }
        if (std::strcmp(c.cmd, "weapon") == 0) {
            if (!BotReady()) return c.el > kTimeoutWalk ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            char w[64];
            if (std::sscanf(c.args, "%63s", w) != 1) {
                std::snprintf(c.why, c.wn, "no weapon");
                return -1;
            }
            const bool fists = std::strcmp(w, "fists") == 0;
            const char* id = fists ? "fists" : WeaponId(w);
            const uint64_t sid = SID(id);
            static const char* const MEL[] = { "crowbar", "pipe-wrench", "hammer", "hatchet", "tomahawk", "machete", "baseball-bat", "two-by-four", "lead-pipe", "knife-survival-mel-player", "golf-club", "sickle" };
            int took = 0;
            for (const char* m : MEL) {
                const uint64_t mid = SID(m);
                if (mid == sid) continue;
                const uint64_t has = PLAYER::HAS_WEAPON(mid);
                if (has != ~0ULL && (has & 0xff)) {
                    DC::Call<"remove-player-weapon">(mid);
                    took++;
                }
            }
            if (fists) {
                const uint64_t r = PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
                std::snprintf(c.why, c.wn, "fists (holster -> %llx), %d melee weapon(s) taken", static_cast<unsigned long long>(r), took);
                return 1;
            }
            // give: the mod's loadout grant path is not exposed here; draw what is carried.
            const uint64_t r = PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(SID(""), sid);
            std::snprintf(c.why, c.wn, "%s drawn (-> %llx), held now %llx, %d other melee weapon(s) taken", id,
                static_cast<unsigned long long>(r),
                static_cast<unsigned long long>(engine::backpack_prop::CurrentWeapon()), took);
            return 1;
        }
        if (std::strcmp(c.cmd, "teleport") == 0) {
            float t[4];
            if (std::sscanf(c.args, "%f %f %f %f", &t[0], &t[1], &t[2], &t[3]) != 4) {
                std::snprintf(c.why, c.wn, "need x y z yaw");
                return -1;
            }
            if (!BotReady()) return c.el > kTimeoutWalk ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            if ((net::anim::paired::Active() || OurSwing()) && c.el < kTimeoutDefault) return 0;
            Teleport(t);
            std::snprintf(c.why, c.wn, "teleported to %.2f %.2f %.2f yaw %.0f", static_cast<double>(t[0]), static_cast<double>(t[1]), static_cast<double>(t[2]), static_cast<double>(t[3]));
            return 1;
        }
        return kUnhandled;
    }

    // ---- stance / anim / menu commands (after the live-match gate) ----
    int Scenario(const Ctx& c)
    {
        if (std::strcmp(c.cmd, "hold") == 0) {
            char ch[48] = "";
            int ms = 150;
            std::sscanf(c.args, "%47s %d", ch, &ms);
            PadPress(ch, ms);
            std::snprintf(c.why, c.wn, "%s held %d ms", ch, ms);
            return 1;
        }
        if (std::strcmp(c.cmd, "stick") == 0) {
            float lx = 0, ly = 0, rx = 0, ry = 0;
            int ms = 300;
            std::sscanf(c.args, "%f %f %f %f %d", &lx, &ly, &rx, &ry, &ms);
            PadStick(lx, ly, rx, ry);
            if (c.el < static_cast<uint64_t>(ms)) return 0;
            StickOff();
            std::snprintf(c.why, c.wn, "sticks L %.2f %.2f R %.2f %.2f for %d ms", static_cast<double>(lx), static_cast<double>(ly), static_cast<double>(rx), static_cast<double>(ry), ms);
            return 1;
        }
        if (std::strcmp(c.cmd, "press") == 0) {
            char ch[48] = "";
            int ms = 150;
            std::sscanf(c.args, "%47s %d", ch, &ms);
            if (g.ph == 0) {
                PadPress(ch, ms);
                g.ph = 1;
                g.cmdMs = c.now;
                TO1_LOG("bot: press %s %d ms tms %llu", ch, ms, static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            if (c.el < 1500) return 0;
            std::snprintf(c.why, c.wn, "%s pressed", ch);
            return 1;
        }
        if (std::strcmp(c.cmd, "stand") == 0) {
            DC::Call<"player-force-stand">();
            std::snprintf(c.why, c.wn, "player-force-stand");
            return 1;
        }
        if (std::strcmp(c.cmd, "crouch") == 0) {
            const uint64_t cr = PLAYER::IS_CROUCHED();
            if (cr != ~0ULL && (cr & 0xff)) {
                std::snprintf(c.why, c.wn, "crouched");
                return 1;
            }
            DC::Call<"player-force-crouch">();
            return c.el > 2000 ? (std::snprintf(c.why, c.wn, "player-is-crouched? still no"), -1) : 0;
        }
        if (std::strcmp(c.cmd, "prone") == 0) {
            DC::Call<"player-force-prone">();
            const uint64_t pr = PLAYER::IS_PRONE();
            if (!(pr & 0xff) && c.el < 2000) return 0;
            std::snprintf(c.why, c.wn, "prone %s", (pr & 0xff) ? "yes" : "no");
            return (pr & 0xff) ? 1 : -1;
        }
        if (std::strcmp(c.cmd, "proneidle") == 0) {
            static uint64_t last = 0;
            const int ms = *c.args ? std::atoi(c.args) : 30000;
            if (c.el >= static_cast<uint64_t>(ms)) {
                std::snprintf(c.why, c.wn, "prone idle over");
                return 1;
            }
            if (BotReady() && !net::anim::paired::Active() && c.now - last >= 1000) {
                last = c.now;
                const uint64_t pr = PLAYER::IS_PRONE();
                if (!(pr != ~0ULL && (pr & 0xff))) {
                    DC::Call<"player-force-prone">();
                    TO1_LOG("bot: proneidle - prone again");
                }
            }
            return 0;
        }
        if (std::strcmp(c.cmd, "pullvar") == 0) {
            // the pull-out variant lives in the pullout bridge sidecar; the bot only reports it
            char w[16] = "";
            std::sscanf(c.args, "%15s", w);
            std::snprintf(c.why, c.wn, "pull-out variant %s (the bridge reads t2r-prone-variant.txt)", w);
            return 1;
        }
        if (std::strcmp(c.cmd, "animlen") == 0) {
            char clip[128];
            if (std::sscanf(c.args, "%127s", clip) != 1) {
                std::snprintf(c.why, c.wn, "need a clip name");
                return -1;
            }
            std::snprintf(c.why, c.wn, "animlen %s = %.3f s", clip, static_cast<double>(engine::anim::Len(SID("player"), clip)));
            return 1;
        }
        if (std::strcmp(c.cmd, "anim") == 0) {
            char clip[128];
            if (std::sscanf(c.args, "%127s", clip) != 1) {
                std::snprintf(c.why, c.wn, "need a clip name");
                return -1;
            }
            const uint64_t r = engine::anim::AnimateFrom(SID("player"), clip, 0.15f, 0.0f);
            std::snprintf(c.why, c.wn, "anim %s (%.3f s) -> %llx", clip, static_cast<double>(engine::anim::Len(SID("player"), clip)),
                static_cast<unsigned long long>(r));
            return 1;
        }
        if (std::strcmp(c.cmd, "bpmenu") == 0) {
            // "bpmenu open|close" = engine-level pad press of "inventory-open"
            if (!BotReady()) return c.el > 15000 ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            const int want = std::strcmp(c.args, "open") == 0;
            if (g.ph == 0) {
                const int before = net::gui2::PlayerMenuActive();
                const bool act = before > 0;
                if (act == want) {
                    std::snprintf(c.why, c.wn, "backpack menu already %s", want ? "open" : "closed");
                    return 1;
                }
                engine::padinject::Press("inventory-open", 160);
                g.ph = 1;
                TO1_LOG("bot: bpmenu %s requested (menu active before %d) tms %llu", want ? "open" : "close", before,
                    static_cast<unsigned long long>(PT_MS()));
                return 0;
            }
            const uint64_t now2 = Now();
            const bool act = net::gui2::PlayerMenuActive() > 0;
            if (act == want) {
                std::snprintf(c.why, c.wn, "backpack menu %s", want ? "open" : "closed");
                return 1;
            }
            return now2 - c.now > 3000 ? (std::snprintf(c.why, c.wn, "menu2-player-menu-active? still %d", act ? 1 : 0), -1) : 0;
        }
        return kUnhandled;
    }

} // namespace gameplay::bot::cmd
