// bot.c: DEV test bot - t2r-bot.txt command program.
//
// One command per line ('#' comments), re-read when the file's modification time
// changes (polled every 500 ms) - a new / changed file restarts the program at
// line 1. Every command and its result is logged ("bot:") so a scenario checker
// can assert outcomes. Input goes through the engine-level virtual pad
// (engine::padinject / engine::pad), so the engine sees real button edges and a
// real left stick. No SendInput / keyboard / mouse.
//
// Native limits (documented, not fabricated): the ext's private tables
// (humanfight.h, mduel_pins.h, pullout rows) and its raw-memory probes
// (posedump, box, bpmenu) are not in this checkout - those commands log the
// missing producer and fail instead of guessing.

#include "bot.hpp"

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <io.h>

#include "log.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/script/entity/joints.hpp"
#include "engine/script/entity/local-player.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/net-player.hpp"
#include "net/match/nametag.hpp"
#include "net/match/match.hpp"
#include "net/ui/net-gui2.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/online/net-session.hpp"
#include "gameplay/melee-dodge.hpp"
#include "gameplay/dcounter.hpp"
#include "gameplay/melee-duel-pin.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot {

    namespace {

        constexpr uint64_t kTimeoutWalk = 14000;
        constexpr uint64_t kTimeoutDefault = 10000;

        struct Line { char t[kMaxLine]; };

        struct State {
            Line     ln[kMaxLine];
            int      n = 0, cur = 0, started = 0, loopsLeft = 0, loopsTotal = 0, tslot = -1;
            int      god = 0, ph = 0, doneLogged = 0;
            uint64_t t0 = 0, cmdMs = 0, pollMs = 0, a0 = 0, a1 = 0;
            int      i0 = 0, i1 = 0;
            float    f0 = 0.0f, f1 = 0.0f;
            uint64_t mtimeLo = 0;
            unsigned mtimeHi = 0;
            float    maxhp = 0.0f;
            // pad steering
            float    pv[2] = {};
            uint64_t pvT = 0, walkT0 = 0, walkCk = 0;
            float    walkD0 = 0.0f;
        };
        State g;

        uint64_t Now() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        uint64_t PT_MS() { return Now(); }

        bool BotReady()
        {
            return net::match::liveness::Live() && !net::match::downed::IsDown() &&
                   engine::local_player::Health() > 0.0f;
        }

        int BotSelf() { return net::session::MySlot(); }

        bool SlotOk(int s)
        {
            if (s < 0 || s >= kMaxPeers || s == BotSelf()) return false;
            const NetPlayer& p = NetPlayers::BySlot(s);
            return p.IsActiveRemote() && p.spawned && p.npcSid && !p.dead;
        }

        bool SlotLoc(int s, float o8[8])
        {
            if (!SlotOk(s)) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(NetPlayers::BySlot(s).npcSid));
            if (!std::isfinite(t.Position.x)) return false;
            o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
            o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
            return true;
        }

        bool MyLoc(float o8[8])
        {
            const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
            if (!std::isfinite(t.Position.x)) return false;
            o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
            o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
            return true;
        }

        int Opp(float loc8[8])
        {
            float me[8];
            const bool haveMe = MyLoc(me);
            if (g.tslot >= 0) return SlotLoc(g.tslot, loc8) ? g.tslot : -1;
            int best = -1;
            float bd = 1e30f;
            for (int s = 0; s < kMaxPeers; ++s) {
                if (s == BotSelf() || NetPlayers::SlotIsFriendly(s)) continue;
                float p[8];
                if (!SlotLoc(s, p)) continue;
                const float d = haveMe ? (p[0] - me[0]) * (p[0] - me[0]) + (p[2] - me[2]) * (p[2] - me[2]) : 0.0f;
                if (d < bd) { bd = d; best = s; std::memcpy(loc8, p, sizeof p); }
            }
            return best;
        }

        void SetPose(const float l[8], float x, float z, float yaw)
        {
            const Vector3 p{ x, l[1], z };
            const Quaternion q{ 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
            engine::object::SetLocator(SID("player"), p, q);
        }

        void Teleport(const float t[4])
        {
            if (!BotReady()) return;
            const Vector3 p{ t[0], t[1], t[2] };
            const float yaw = t[3] * 0.0174533f;
            const Quaternion q{ 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
            engine::object::SetLocator(SID("player"), p, q);
        }

        float WrapPi(float a)
        {
            while (a > 3.14159265f) a -= 6.2831853f;
            while (a < -3.14159265f) a += 6.2831853f;
            return a;
        }

        // camera-relative pad walk: the stick is aimed at the wanted heading from
        // the live camera heading (the stick is camera relative).
        int PadWalk(const float l[8], float hd, float mag)
        {
            float cp[3], cd[3];
            if (!engine::render_camera::Get(cp, cd)) return 1;
            if (!(cd[0] * cd[0] + cd[2] * cd[2] > 0.01f)) return 1;
            const float c = std::atan2(cd[0], cd[2]);
            const float a = WrapPi(hd - c);
            PadStick(std::sin(a) * mag, std::cos(a) * mag, 0.0f, 0.0f);
            return 0;
        }

        const char* WeaponId(const char* w)
        {
            if (std::strcmp(w, "pipe") == 0) return "lead-pipe";
            if (std::strcmp(w, "bat") == 0) return "baseball-bat";
            if (std::strcmp(w, "knife") == 0) return "knife-survival-mel-player";
            return w;
        }

        // ---- named scenarios ----
        void Add(const char* fmt, ...)
        {
            if (g.n >= kMaxLine) return;
            va_list ap;
            va_start(ap, fmt);
            std::vsnprintf(g.ln[g.n++].t, kMaxLine, fmt, ap);
            va_end(ap);
        }

        void Script(const char* name, const char* role, const float* tp, int hasTp)
        {
            const int att = std::strcmp(role, "defender") != 0;
            if (!att && hasTp) Add("teleport %.3f %.3f %.3f %.1f", tp[0], tp[1], tp[2], tp[3]);
            Add("god 1");
            if (std::strcmp(name, "swing_vs_idle") == 0) {
                if (att) { Add("face nearest"); Add("approach 1.4"); Add("melee 2 900"); Add("wait 3000"); }
                else { Add("face nearest 1000"); Add("wait 7000"); }
            } else if (std::strcmp(name, "swing_vs_dodger") == 0 || std::strcmp(name, "wall_dodge") == 0) {
                if (att) { Add("face nearest"); Add("approach 1.4"); Add("wait 1000"); Add("melee 1"); Add("wait 3500"); }
                else { Add("face nearest"); Add("dodge any 150"); Add("wait 2500"); }
            } else if (std::strcmp(name, "dodge_counter") == 0) {
                if (att) { Add("face nearest"); Add("approach 1.4"); Add("wait 1000"); Add("melee 1"); Add("wait 6000"); }
                else { Add("face nearest"); Add("dodge any 340"); Add("counter"); Add("wait 4000"); }
            } else if (std::strcmp(name, "counter_escape") == 0) {
                if (att) { Add("face nearest"); Add("approach 1.4"); Add("wait 1000"); Add("melee 1"); Add("escape"); Add("wait 4000"); }
                else { Add("face nearest"); Add("dodge any 340"); Add("counter"); Add("wait 5000"); }
            } else if (std::strcmp(name, "counter_lowhp") == 0) {
                if (att) { Add("god 0"); Add("hp 15"); Add("face nearest"); Add("approach 1.4"); Add("wait 1000"); Add("melee 1"); Add("wait 6000"); }
                else { Add("face nearest"); Add("dodge any 340"); Add("counter"); Add("wait 4000"); }
            } else if (std::strcmp(name, "trade_dodge") == 0) {
                if (att) { Add("face nearest"); Add("approach 1.4"); Add("waitswing"); Add("wait 250"); Add("melee 1 50"); Add("wait 3500"); }
                else { Add("face nearest"); Add("wait 3000"); Add("melee 1 50"); Add("dodge any 150"); Add("wait 2500"); }
            } else if (std::strcmp(name, "prone_pull") == 0) {
                if (att) { for (int k = 0; k < 3; k++) { Add("pullpos %s 1.0", k == 0 ? "feet" : k == 1 ? "left" : "right"); Add("wait 500"); Add("melee 1"); Add("wait 10000"); } }
                else { Add("god 0"); Add("proneidle 40000"); }
            } else {
                TO1_LOG("bot: script '%s' unknown (swing_vs_idle swing_vs_dodger trade_dodge dodge_counter counter_escape counter_lowhp wall_dodge prone_pull)", name);
            }
            Add("mark %s_%s", name, att ? "attacker" : "defender");
        }

        // ---- program load ----
        void Load()
        {
            FILE* f = engine::exe_side::Open("t2r-bot.txt", "r");
            if (!f) {
                if (g.n || g.started) {
                    TO1_LOG("bot: t2r-bot.txt gone - bot idle");
                    g.n = 0; g.started = 0; g.god = 0;
                    StickOff();
                }
                g.mtimeLo = g.mtimeHi = 0;
                return;
            }
            HANDLE h = (HANDLE)_get_osfhandle(_fileno(f));
            FILETIME ft = {};
            if (h != INVALID_HANDLE_VALUE) GetFileTime(h, nullptr, nullptr, &ft);
            if (ft.dwLowDateTime == g.mtimeLo && ft.dwHighDateTime == g.mtimeHi && g.started) { std::fclose(f); return; }
            g.mtimeLo = ft.dwLowDateTime;
            g.mtimeHi = ft.dwHighDateTime;
            g.n = 0; g.cur = 0; g.ph = 0; g.loopsLeft = g.loopsTotal = 0; g.tslot = -1; g.doneLogged = 0; g.god = 0;
            char b[kMaxLine + 8];
            while (std::fgets(b, sizeof b, f) && g.n < kMaxLine) {
                char* p = b;
                while (*p == ' ' || *p == '\t') p++;
                size_t L = std::strlen(p);
                while (L && (p[L - 1] == '\r' || p[L - 1] == '\n' || p[L - 1] == ' ' || p[L - 1] == '\t')) p[--L] = 0;
                if (!*p || *p == '#') continue;
                if (std::strncmp(p, "script ", 7) == 0) {
                    char nm[40] = "", role[16] = "attacker";
                    float tp[4] = {};
                    const int k = std::sscanf(p + 7, "%39s %15s %f %f %f %f", nm, role, &tp[0], &tp[1], &tp[2], &tp[3]);
                    if (k >= 1) Script(nm, role, tp, k >= 6);
                    continue;
                }
                std::snprintf(g.ln[g.n++].t, kMaxLine, "%s", p);
            }
            std::fclose(f);
            if (g.n && std::strncmp(g.ln[g.n - 1].t, "loop ", 5) == 0) {
                g.loopsTotal = g.loopsLeft = std::atoi(g.ln[g.n - 1].t + 5);
                g.n--;
            }
            g.started = 1;
            TO1_LOG("bot: program loaded (%d lines%s, self slot %d) tms %llu", g.n,
                g.loopsTotal ? ", looped" : "", BotSelf(), static_cast<unsigned long long>(PT_MS()));
            for (int i = 0; i < g.n; i++) TO1_LOG("bot:   %02d %s", i + 1, g.ln[i].t);
        }

        void Next()
        {
            g.cur++;
            g.ph = 0;
            g.cmdMs = 0;
            StickOff();
        }

        // our melee attack state (ext g_ms_atk)
        bool OurSwing() { return DC::Call<"character-in-melee-attack?">(SID("player")) != 0; }

        // ---- one command step: 0 running, 1 OK, -1 FAIL ----
        int Step(const char* cmd, const char* args, char* why, size_t wn)
        {
            const uint64_t now = Now();
            const uint64_t el = now - g.cmdMs;
            float me[8];
            const bool haveMe = MyLoc(me);
            float o[8];

            if (std::strcmp(cmd, "wait") == 0) return el >= static_cast<uint64_t>(std::atoi(args)) ? 1 : 0;
            if (std::strcmp(cmd, "mark") == 0) { TO1_LOG("bot: MARK %s tms %llu", args, static_cast<unsigned long long>(PT_MS())); return 1; }
            if (std::strcmp(cmd, "target") == 0) { g.tslot = !std::strcmp(args, "nearest") || !*args ? -1 : std::atoi(args); return 1; }
            if (std::strcmp(cmd, "god") == 0) { g.god = std::atoi(args); return 1; }
            if (std::strcmp(cmd, "hp") == 0) {
                if (!BotReady()) return el > kTimeoutWalk ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                const float v = static_cast<float>(std::atof(args));
                PLAYER::SET_HEALTH(static_cast<int>(v));
                std::snprintf(why, wn, "hp set to %.0f", static_cast<double>(v));
                return 1;
            }
            if (std::strcmp(cmd, "weapon") == 0) {
                if (!BotReady()) return el > kTimeoutWalk ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                char w[64];
                if (std::sscanf(args, "%63s", w) != 1) { std::snprintf(why, wn, "no weapon"); return -1; }
                const bool fists = std::strcmp(w, "fists") == 0;
                const char* id = fists ? "fists" : WeaponId(w);
                const uint64_t sid = SID(id);
                static const char* const MEL[] = { "crowbar", "pipe-wrench", "hammer", "hatchet", "tomahawk", "machete", "baseball-bat", "two-by-four", "lead-pipe", "knife-survival-mel-player", "golf-club", "sickle" };
                int took = 0;
                for (const char* m : MEL) {
                    const uint64_t mid = SID(m);
                    if (mid == sid) continue;
                    const uint64_t has = DC::Call<"has-weapon?">(mid);
                    if (has != ~0ULL && (has & 0xff)) { DC::Call<"remove-player-weapon">(mid); took++; }
                }
                if (fists) {
                    const uint64_t r = DC::Call<"holster-player-weapon-instantly">(0, 0);
                    std::snprintf(why, wn, "fists (holster -> %llx), %d melee weapon(s) taken", static_cast<unsigned long long>(r), took);
                    return 1;
                }
                // give: the mod's loadout grant path is not exposed here; draw what is carried.
                const uint64_t r = DC::Call<"player-instant-draw-weapon-by-name">(SID(""), sid);
                std::snprintf(why, wn, "%s drawn (-> %llx), held now %llx, %d other melee weapon(s) taken", id,
                    static_cast<unsigned long long>(r),
                    static_cast<unsigned long long>(engine::backpack_prop::CurrentWeapon()), took);
                return 1;
            }
            if (std::strcmp(cmd, "teleport") == 0) {
                float t[4];
                if (std::sscanf(args, "%f %f %f %f", &t[0], &t[1], &t[2], &t[3]) != 4) { std::snprintf(why, wn, "need x y z yaw"); return -1; }
                if (!BotReady()) return el > kTimeoutWalk ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                if ((net::anim::paired::Active() || OurSwing()) && el < kTimeoutDefault) return 0;
                Teleport(t);
                std::snprintf(why, wn, "teleported to %.2f %.2f %.2f yaw %.0f", static_cast<double>(t[0]), static_cast<double>(t[1]), static_cast<double>(t[2]), static_cast<double>(t[3]));
                return 1;
            }
            if (!BotReady()) {
                if (el > 20000) { std::snprintf(why, wn, "not in a live match / downed for 20 s"); return -1; }
                return 0;
            }
            if (std::strcmp(cmd, "face") == 0) {
                char who[16] = "";
                int ms = 300;
                std::sscanf(args, "%15s %d", who, &ms);
                if (who[0] && std::strcmp(who, "nearest")) g.tslot = std::atoi(who);
                else if (std::strcmp(who, "nearest") == 0) g.tslot = -1;
                const int s = Opp(o);
                if (s < 0 || !haveMe) return el > kTimeoutDefault ? (std::snprintf(why, wn, "no live enemy to face"), -1) : 0;
                const float yaw = std::atan2(o[0] - me[0], o[2] - me[2]);
                SetPose(me, me[0], me[2], yaw);
                if (el < static_cast<uint64_t>(ms)) return 0;
                std::snprintf(why, wn, "faced slot %d (yaw %.0f deg, flat dist %.2f m)", s, static_cast<double>(yaw * 57.2958f),
                    static_cast<double>(std::sqrt((o[0] - me[0]) * (o[0] - me[0]) + (o[2] - me[2]) * (o[2] - me[2]))));
                return 1;
            }
            if (std::strcmp(cmd, "pullpos") == 0) {
                // ps45 prone: next to the nearest prone enemy, on one side of its body
                // axis (0 past its head, +90 its left, 180 its feet), m away, facing it
                char side[16] = "feet";
                float m = 1.0f;
                std::sscanf(args, "%15s %f", side, &m);
                const int s = Opp(o);
                if (s < 0 || !haveMe) return el > kTimeoutDefault ? (std::snprintf(why, wn, "no live enemy for pullpos"), -1) : 0;
                const NetPlayer& vp = NetPlayers::BySlot(s);
                const Transform vt = LOCATOR::GET_TRANSFORM(vp.npcSid);
                if (!std::isfinite(vt.Position.x)) return el > kTimeoutDefault ? (std::snprintf(why, wn, "no victim locator"), -1) : 0;
                const float fx = 2.0f * (vt.Rotation.x * vt.Rotation.z + vt.Rotation.w * vt.Rotation.y);
                const float fz = 1.0f - 2.0f * (vt.Rotation.x * vt.Rotation.x + vt.Rotation.y * vt.Rotation.y);
                const float bearing = std::strcmp(side, "left") == 0 ? 90.0f
                                    : std::strcmp(side, "right") == 0 ? -90.0f
                                    : std::strcmp(side, "head") == 0 ? 0.0f : 180.0f;
                const float a = bearing * 0.0174533f;
                // +x is the body's left when facing +z: left = (fz, -fx)
                const float dx = fx * std::cos(a) + fz * std::sin(a);
                const float dz = fz * std::cos(a) - fx * std::sin(a);
                const float px = vt.Position.x + dx * m, pz = vt.Position.z + dz * m;
                const float yaw = std::atan2(vt.Position.x - px, vt.Position.z - pz);
                float t[4] = { px, vt.Position.y, pz, yaw * 57.2958f };
                Teleport(t);
                std::snprintf(why, wn, "pullpos %s %.2f m at slot %d -> %.2f %.2f yaw %.0f", side, static_cast<double>(m), s,
                    static_cast<double>(px), static_cast<double>(pz), static_cast<double>(yaw * 57.2958f));
                return 1;
            }
            if (std::strcmp(cmd, "posedump") == 0) {
                // "posedump <tag>" = our body's joint world pos + quat (get-joint-locator) and the held weapon -> t2r-pose-<tag>.json
                char tag[64] = "";
                if (std::sscanf(args, "%63s", tag) != 1 || !tag[0]) { std::snprintf(why, wn, "need a tag"); return -1; }
                if (!BotReady()) return el > 15000 ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                char fn[96];
                std::snprintf(fn, sizeof fn, "t2r-pose-%s.json", tag);
                FILE* f = std::fopen(fn, "w");
                if (!f) { std::snprintf(why, wn, "cannot write %s", fn); return -1; }
                const uint64_t wid = engine::backpack_prop::CurrentWeapon();
                uint64_t none = 0;
                const uint64_t aimRaw = DC::Call<"player-is-aiming?">(0, &none);
                const bool aiming = aimRaw != ~0ULL && (aimRaw & 0xff);
                std::fprintf(f, "{"tag": "%s", "weapon_id": "%016llx", "aiming": %d, "joint_format": "x y z qx qy qz qw (world)",\n", tag,
                    static_cast<unsigned long long>(wid), aiming ? 1 : 0);
                float lb[16];
                const float* pl = LOCATOR::GET_TRANSFORM(SID("player")).Position.x ? nullptr : nullptr;
                (void)pl;
                const Transform lt = LOCATOR::GET_TRANSFORM(SID("player"));
                std::fprintf(f, " "locator": [%.5f, %.5f, %.5f, %.6f, %.6f, %.6f, %.6f],\n",
                    lt.Position.x, lt.Position.y, lt.Position.z, lt.Rotation.x, lt.Rotation.y, lt.Rotation.z, lt.Rotation.w);
                std::fprintf(f, " "joints": {");
                static const char* const PJ[] = {"root","pelvis","spinea","spineb","spinec","spined","neck","heada","headb","jaw","l_clavicle","r_clavicle",
                    "l_shoulder","r_shoulder","l_elbow","r_elbow","l_wrist","r_wrist","l_palm","r_palm","l_hand_prop","r_hand_prop","l_hand_prop_attachment",
                    "r_hand_prop_attachment","spine_prop","spine_prop_attachment","r_upper_leg","l_upper_leg","r_knee","l_knee","r_ankle","l_ankle","r_ball","l_ball",
                    "r_toe","l_toe","r_heel","l_heel","l_thumba","r_thumba","l_thumbb","r_thumbb","l_thumbc","r_thumbc","l_index_meta","r_index_meta","l_indexa",
                    "r_indexa","l_indexb","r_indexb","l_indexc","r_indexc","l_middle_meta","r_middle_meta","l_middlea","r_middlea","l_middleb","r_middleb","l_middlec",
                    "r_middlec","l_ring_meta","r_ring_meta","l_ringa","r_ringa","l_ringb","r_ringb","l_ringc","r_ringc","l_pinky_meta","r_pinky_meta","l_pinkya",
                    "r_pinkya","l_pinkyb","r_pinkyb","l_pinkyc","r_pinkyc","l_eyeball","r_eyeball"};
                int nj = 0;
                for (const char* jn : PJ) {
                    float jp[3] = {0,0,0};
                    const bool ok = engine::joints::Position(SID("player"), jn, jp);
                    if (!ok) continue;
                    if (nj++) std::fprintf(f, ",");
                    std::fprintf(f, "\n  "%s": {"pos": [%.5f, %.5f, %.5f], "pos_ok": %d}", jn, jp[0], jp[1], jp[2], ok ? 1 : 0);
                }
                std::fprintf(f, "\n },\n "weapon": {"process": "%016llx"}\n }}\n", static_cast<unsigned long long>(wid));
                std::fclose(f);
                std::snprintf(why, wn, "posedump %s: %d joints, weapon %016llx, aiming %d", tag, nj, static_cast<unsigned long long>(wid), aiming ? 1 : 0);
                return 1;
            }
            if (std::strcmp(cmd, "bpmenu") == 0) {
                // "bpmenu open|close" = engine-level pad press of "inventory-open"
                if (!BotReady()) return el > 15000 ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                const int want = std::strcmp(args, "open") == 0;
                if (g.ph == 0) {
                    const int before = net::gui2::PlayerMenuActive();
                    const bool act = before > 0;
                    if (act == want) { std::snprintf(why, wn, "backpack menu already %s", want ? "open" : "closed"); return 1; }
                    engine::padinject::Press("inventory-open", 160);
                    g.ph = 1;
                    TO1_LOG("bot: bpmenu %s requested (menu active before %d) tms %llu", want ? "open" : "close", before,
                        static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                const uint64_t now2 = Now();
                const bool act = net::gui2::PlayerMenuActive() > 0;
                if (act == want) { std::snprintf(why, wn, "backpack menu %s", want ? "open" : "closed"); return 1; }
                return now2 - now > 3000 ? (std::snprintf(why, wn, "menu2-player-menu-active? still %d", act ? 1 : 0), -1) : 0;
            }
            if (std::strcmp(cmd, "aimat") == 0) {
                // "aimat <ms> [height m]" = closed-loop camera aim onto the opponent's body via the right stick
                int ms = 1500; float h = 1.2f;
                std::sscanf(args, "%d %f", &ms, &h);
                const int s = Opp(o);
                float cp[3], cd[3];
                if (s < 0 || !net::match::nametag::CamPosDir(cp, cd)) return el > 10000 ? (std::snprintf(why, wn, "no live enemy / no camera"), -1) : 0;
                if (g.ph == 0) { engine::padinject::Press("aim", 0); engine::padinject::Press("aim", 0); g.ph = 1; g.a0 = 0; }
                const float tx = o[0] - cp[0], ty = o[1] + h - cp[1], tz = o[2] - cp[2];
                const float fl = std::sqrt(tx * tx + tz * tz);
                const float ey = std::atan2(tx, tz) - std::atan2(cd[0], cd[2]);
                const float ep = std::atan2(ty, fl) - std::atan2(cd[1], std::sqrt(cd[0] * cd[0] + cd[2] * cd[2]));
                static float sy = 1.0f, sp = 1.0f, pey = 0.0f, pep = 0.0f;
                if (!g.a0 || now - g.a0 >= 250) {
                    if (g.a0) {
                        if (std::fabs(pey) > 0.05f && std::fabs(ey) > std::fabs(pey) + 0.01f) sy = -sy;
                        if (std::fabs(pep) > 0.05f && std::fabs(ep) > std::fabs(pep) + 0.01f) sp = -sp;
                    }
                    pey = ey; pep = ep; g.a0 = now;
                }
                float rx = sy * ey * 4.0f, ry = sp * ep * 4.0f;
                if (std::fabs(rx) < 0.2f) rx = rx < 0 ? -0.2f : 0.2f;
                if (std::fabs(ry) < 0.2f) ry = ry < 0 ? -0.2f : 0.2f;
                if (rx > 1.0f) rx = 1.0f; if (rx < -1.0f) rx = -1.0f;
                if (ry > 1.0f) ry = 1.0f; if (ry < -1.0f) ry = -1.0f;
                if (std::fabs(ey) < 0.008f) rx = 0.0f;
                if (std::fabs(ep) < 0.008f) ry = 0.0f;
                engine::pad::Stick(0.0f, 0.0f, rx, ry, 60);
                if (el < static_cast<uint64_t>(ms)) return 0;
                engine::pad::StickOff();
                std::snprintf(why, wn, "camera on slot %d: yaw error %.1f deg, pitch error %.1f deg (stick signs %+.0f %+.0f), dist %.1f m", s,
                    static_cast<double>(ey * 57.2958f), static_cast<double>(ep * 57.2958f), sy, sp, static_cast<double>(fl));
                return 1;
            }
            if (std::strcmp(cmd, "box") == 0) {
                // "box [dist]" = stand dist m (default 1.0) from the nearest closed + ready
                // supply box facing it, then press interact.
                float dist = 1.0f; std::sscanf(args, "%f", &dist);
                if (!BotReady()) return el > kTimeoutWalk ? (std::snprintf(why, wn, "not in a live match"), -1) : 0;
                if ((net::anim::paired::Active() || OurSwing()) && el < kTimeoutDefault) return 0;
                const float nowSec = net::match::Get().NowSec();
                NetPlayers::SupplyBox* best = nullptr;
                float bd = 1e9f;
                for (NetPlayers::SupplyBox& b : NetPlayers::supplyBoxes) {
                    if (!b.CanOpenSupplyBox(nowSec)) continue;
                    const float d = b.GetDistanceToPlayer();
                    if (d < bd) { bd = d; best = &b; }
                }
                if (!best) { std::snprintf(why, wn, "no closed + ready supply box on this map"); return -1; }
                const Transform t = LOCATOR::GET_TRANSFORM(best->boxSID);
                if (!std::isfinite(t.Position.x)) { std::snprintf(why, wn, "supply box locator unreadable"); return -1; }
                float dx = me[0] - t.Position.x, dz = me[2] - t.Position.z;
                float dl = std::sqrt(dx * dx + dz * dz);
                if (dl < 0.05f) { dx = 0.0f; dz = 1.0f; dl = 1.0f; }
                dx /= dl; dz /= dl;
                const float px = t.Position.x + dx * dist, pz = t.Position.z + dz * dist;
                const float yaw = std::atan2(t.Position.x - px, t.Position.z - pz) * 57.2958f;
                float tt[4] = { px, t.Position.y, pz, yaw };
                Teleport(tt);
                PadPress("interact", 120);
                std::snprintf(why, wn, "stood %.2f m from supply box %llx (was %.2f m), interact pressed",
                    static_cast<double>(dist), static_cast<unsigned long long>(best->boxSID), static_cast<double>(bd));
                return 1;
            }
            if (std::strcmp(cmd, "duel-human") == 0) {
                // "duel-human <aggressor|dodger|average> [seed N] [ms N]" = a long-running
                // human fight model against the nearest enemy: reacts to its swing with a
                // dodge, swings back in the gaps, with a deterministic per-seed jitter.
                char mode[16] = "average";
                int seed = 0, ms = 120000;
                std::sscanf(args, "%15s", mode);
                if (const char* q = std::strstr(args, "seed")) seed = std::atoi(q + 4);
                if (const char* q = std::strstr(args, "ms")) ms = std::atoi(q + 2);
                if (ms < 1000) ms = 1000;
                if (g.ph == 0) {
                    g.ph = 1; g.a0 = now; g.a1 = 0; g.i0 = static_cast<uint32_t>(seed); g.i1 = 0; g.f0 = 0.0f;
                    TO1_LOG("bot: duel-human %s (seed %d, %d ms) - fighting the nearest enemy tms %llu",
                        mode, seed, ms, static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                if (el >= static_cast<uint64_t>(ms)) {
                    std::snprintf(why, wn, "duel-human %s over: %.0f action(s)", mode, static_cast<double>(g.f0));
                    return 1;
                }
                const int s = Opp(o);
                if (s < 0 || !haveMe) return el > kTimeoutWalk ? (std::snprintf(why, wn, "no live enemy"), -1) : 0;
                const bool busy = OurSwing() || net::anim::paired::Active() || net::match::downed::IsDown();
                const uint64_t sw = melee_dodge::SwingMs(s);
                const bool theirs = sw && now >= sw && now - sw < 1200;
                const int md = std::strcmp(mode, "dodger") == 0 ? 0 : std::strcmp(mode, "aggressor") == 0 ? 2 : 1;
                auto rnd = [&]() { g.i0 = g.i0 * 1664525u + 1013904223u; return g.i0; };
                if (theirs && !busy && md != 2) {          // dodge the announced swing
                    if (!g.i1) { g.a1 = now + 120 + rnd() % 220; g.i1 = 1; }
                    else if (now >= g.a1) { PadPress("evade", 120); g.i1 = 0; g.f0 += 1.0f; }
                } else if (!busy && (!theirs || md == 2)) {  // swing in the gap
                    if (now - g.a1 >= 350 + rnd() % 300) { PadPress("melee-attack", 110); g.a1 = now; g.f0 += 1.0f; }
                }
                return 0;
            }
            if (std::strcmp(cmd, "approach") == 0 || std::strcmp(cmd, "retreat") == 0) {
                const int ap = cmd[0] == 'a';
                float m = 1.4f;
                char mode[8] = "run";
                std::sscanf(args, "%f %7s", &m, mode);
                const int s = Opp(o);
                if (s < 0 || !haveMe) return el > kTimeoutDefault ? (std::snprintf(why, wn, "no live enemy"), -1) : 0;
                float dx = o[0] - me[0], dz = o[2] - me[2];
                const float d = std::sqrt(dx * dx + dz * dz);
                if (el < 60) { g.pvT = 0; g.walkT0 = 0; g.walkCk = 0; }
                if (ap ? d <= m + 0.05f : d >= m - 0.05f) {
                    StickOff();
                    std::snprintf(why, wn, "reached flat distance %.2f m to slot %d in %llu ms", static_cast<double>(d), s,
                        static_cast<unsigned long long>(el));
                    return 1;
                }
                if (el > kTimeoutWalk) {
                    StickOff();
                    std::snprintf(why, wn, "timeout, still %.2f m from slot %d (wanted %s %.2f)", static_cast<double>(d), s,
                        ap ? "<=" : ">=", static_cast<double>(m));
                    return -1;
                }
                if (ap && d > m + 8.0f) {
                    // far: teleport to 5 m short, then walk the rest
                    const float k = (d - m - 5.0f) / d;
                    float t[4] = { me[0] + dx * k, o[1], me[2] + dz * k, std::atan2(dx, dz) * 57.2958f };
                    Teleport(t);
                    TO1_LOG("bot: approach teleported %.1f m closer (far), walking the last 5 m tms %llu",
                        static_cast<double>(d - m - 5.0f), static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                {
                    const float hd = ap ? std::atan2(dx, dz) : std::atan2(-dx, -dz);
                    float mag = std::strcmp(mode, "walk") == 0 ? 0.5f : 1.0f;
                    const float rem = ap ? d - m : m - d;
                    if (rem < 0.9f) { float k = rem / 0.9f; if (k < 0.45f) k = 0.45f; if (k < mag) mag = k; }
                    if (g.walkCk == 0) { g.walkCk = now; g.walkD0 = d; }
                    else if (now - g.walkCk >= 2500) {
                        const float prog = ap ? g.walkD0 - d : d - g.walkD0;
                        if (prog < 0.3f) {
                            StickOff();
                            TO1_LOG("bot: pad walk made no progress in 2.5 s (%.2f m -> %.2f m) - teleporting tms %llu",
                                static_cast<double>(g.walkD0), static_cast<double>(d), static_cast<unsigned long long>(PT_MS()));
                            float t[4] = { o[0] - (o[0] - me[0]) / d * m, o[1], o[2] - (o[2] - me[2]) / d * m, std::atan2(dx, dz) * 57.2958f };
                            Teleport(t);
                            return 1;
                        }
                        g.walkCk = now; g.walkD0 = d;
                    }
                    PadWalk(me, hd, mag);
                    return 0;
                }
            }
            if (std::strcmp(cmd, "melee") == 0) {
                int n = 1, gap = 900;
                std::sscanf(args, "%d %d", &n, &gap);
                if (n < 1) n = 1;
                if (g.ph == 0) { g.i0 = 0; g.i1 = 0; g.ph = 1; g.a0 = 0; }
                if (g.ph == 1) {
                    if (g.i0 >= n) {
                        std::snprintf(why, wn, "%d press(es), %d started a swing", n, g.i1);
                        return g.i1 > 0 ? 1 : -1;
                    }
                    g.a0 = now; g.a1 = OurSwing() ? 0 : 1; g.f0 = 0.0f;
                    PadPress("melee-attack", 110);
                    g.ph = 2;
                    TO1_LOG("bot: melee press %d/%d injected tms %llu", g.i0 + 1, n, static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                const bool started = OurSwing() && g.f0 == 0.0f;
                if (started) {
                    g.f0 = static_cast<float>(now - g.a0);
                    g.i1++;
                    TO1_LOG("bot: melee press %d: swing started %.0f ms after the press tms %llu", g.i0 + 1, static_cast<double>(g.f0), static_cast<unsigned long long>(PT_MS()));
                }
                if (now - g.a0 >= static_cast<uint64_t>(gap)) {
                    if (g.f0 == 0.0f)
                        TO1_LOG("bot: melee press %d: NO swing within %d ms (pace lock, dodge lock or a busy state?) tms %llu",
                            g.i0 + 1, gap, static_cast<unsigned long long>(PT_MS()));
                    g.i0++;
                    g.ph = 1;
                }
                return 0;
            }
            if (std::strcmp(cmd, "waitswing") == 0) {
                int to = 10000;
                std::sscanf(args, "%d", &to);
                // wait until any enemy announces a swing (the dodge swing announce)
                for (int q = 0; q < kMaxPeers; ++q) {
                    const uint64_t sm = melee_dodge::SwingMs(q);
                    if (sm && now >= sm && now - sm < 1500 && q != BotSelf() && !NetPlayers::SlotIsFriendly(q)) {
                        std::snprintf(why, wn, "slot %d announced a swing (%llu ms ago)", q,
                            static_cast<unsigned long long>(now - sm));
                        return 1;
                    }
                }
                return el > static_cast<uint64_t>(to) ? (std::snprintf(why, wn, "no swing announced in %d ms", to), -1) : 0;
            }
            if (std::strcmp(cmd, "dodge") == 0) {
                char dir[12] = "any", at[12] = "120";
                std::sscanf(args, "%11s %11s", dir, at);
                if (g.ph == 0) {
                    g.a0 = now;
                    g.i0 = -1;
                    g.ph = std::strcmp(at, "now") ? 1 : 2;
                    if (g.ph == 1) TO1_LOG("bot: dodge dir %s waits for the next swing announce, press at +%s ms", dir, at);
                }
                if (g.ph == 1) {
                    for (int q = 0; q < kMaxPeers; ++q) {
                        const uint64_t sm = melee_dodge::SwingMs(q);
                        if (sm && now >= sm && now - sm < 1500 && q != BotSelf() && !NetPlayers::SlotIsFriendly(q)) {
                            g.i0 = q;
                            g.a1 = sm + static_cast<uint64_t>(std::atoi(at));
                            g.ph = 3;
                            TO1_LOG("bot: dodge: slot %d swing announced %llu ms ago - evade press due in %lld ms tms %llu",
                                q, static_cast<unsigned long long>(now - sm), static_cast<long long>(g.a1 - now),
                                static_cast<unsigned long long>(PT_MS()));
                            break;
                        }
                    }
                    return el > kTimeoutDefault ? (std::snprintf(why, wn, "no enemy swing announced in 10 s"), -1) : 0;
                }
                if (g.ph == 3 && now < g.a1) return 0;
                if (g.ph == 3 || g.ph == 2) {
                    g.a1 = now;
                    PadPress("evade", 120);
                    g.ph = 4;
                    TO1_LOG("bot: dodge: evade press injected (charges %d) tms %llu",
                        melee_dodge::Charges(), static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                if (g.ph == 4) {
                    if (melee_dodge::Charges() < 2 || melee_dodge::Iframes(now)) {
                        std::snprintf(why, wn, "the dodge engine took the press: i-frames %s, charges %d",
                            melee_dodge::Iframes(now) ? "on" : "off", melee_dodge::Charges());
                        return 1;
                    }
                    return now - g.a1 > 700 ? (std::snprintf(why, wn, "press NOT taken (no window open?)"), -1) : 0;
                }
                return -1;
            }
            if (std::strcmp(cmd, "counter") == 0) {
                if (g.ph == 0) { g.a0 = 0; g.ph = 1; }
                if (g.ph == 1) {
                    if (dcounter::ArmedAt(now) && now >= melee_dodge::CadenceState().atkLockUntil) {
                        PadPress("melee-attack", 110);
                        g.a0 = now;
                        g.ph = 2;
                        TO1_LOG("bot: counter: armed, melee press injected (%lld ms of window left) tms %llu",
                            static_cast<long long>(0), static_cast<unsigned long long>(PT_MS()));
                        return 0;
                    }
                    return el > 4000 ? (std::snprintf(why, wn, "the dodge counter was never armed in 4 s (no successful dodge?)"), -1) : 0;
                }
                return now - g.a0 > 1200 ? (std::snprintf(why, wn, "no counter started"), -1) : 0;
            }
            if (std::strcmp(cmd, "escape") == 0) {
                if (g.ph == 0) g.ph = 1;
                if (g.ph == 1) {
                    PadPress("evade", 120);
                    g.a0 = now;
                    g.ph = 2;
                    TO1_LOG("bot: escape: evade press injected tms %llu", static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                return now - g.a0 > 800 ? (std::snprintf(why, wn, "press taken but no escape registered"), -1) : 0;
            }
            if (std::strcmp(cmd, "hold") == 0) {
                char c[48] = "";
                int ms = 150;
                std::sscanf(args, "%47s %d", c, &ms);
                PadPress(c, ms);
                std::snprintf(why, wn, "%s held %d ms", c, ms);
                return 1;
            }
            if (std::strcmp(cmd, "stick") == 0) {
                float lx = 0, ly = 0, rx = 0, ry = 0;
                int ms = 300;
                std::sscanf(args, "%f %f %f %f %d", &lx, &ly, &rx, &ry, &ms);
                PadStick(lx, ly, rx, ry);
                if (el < static_cast<uint64_t>(ms)) return 0;
                StickOff();
                std::snprintf(why, wn, "sticks L %.2f %.2f R %.2f %.2f for %d ms", static_cast<double>(lx), static_cast<double>(ly), static_cast<double>(rx), static_cast<double>(ry), ms);
                return 1;
            }
            if (std::strcmp(cmd, "press") == 0) {
                char c[48] = "";
                int ms = 150;
                std::sscanf(args, "%47s %d", c, &ms);
                if (g.ph == 0) {
                    PadPress(c, ms);
                    g.ph = 1;
                    g.cmdMs = now;
                    TO1_LOG("bot: press %s %d ms tms %llu", c, ms, static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                if (el < 1500) return 0;
                std::snprintf(why, wn, "%s pressed", c);
                return 1;
            }
            if (std::strcmp(cmd, "stand") == 0) { DC::Call<"player-force-stand">(); std::snprintf(why, wn, "player-force-stand"); return 1; }
            if (std::strcmp(cmd, "crouch") == 0) {
                const uint64_t cr = DC::Call<"player-is-crouched?">();
                if (cr != ~0ULL && (cr & 0xff)) { std::snprintf(why, wn, "crouched"); return 1; }
                DC::Call<"player-force-crouch">();
                return el > 2000 ? (std::snprintf(why, wn, "player-is-crouched? still no"), -1) : 0;
            }
            if (std::strcmp(cmd, "prone") == 0) {
                DC::Call<"player-force-prone">();
                const uint64_t pr = DC::Call<"player-is-prone?">();
                if (!(pr & 0xff) && el < 2000) return 0;
                std::snprintf(why, wn, "prone %s", (pr & 0xff) ? "yes" : "no");
                return (pr & 0xff) ? 1 : -1;
            }
            if (std::strcmp(cmd, "proneidle") == 0) {
                static uint64_t last = 0;
                const int ms = *args ? std::atoi(args) : 30000;
                if (el >= static_cast<uint64_t>(ms)) { std::snprintf(why, wn, "prone idle over"); return 1; }
                if (BotReady() && !net::anim::paired::Active() && now - last >= 1000) {
                    last = now;
                    const uint64_t pr = DC::Call<"player-is-prone?">();
                    if (!(pr != ~0ULL && (pr & 0xff))) { DC::Call<"player-force-prone">(); TO1_LOG("bot: proneidle - prone again"); }
                }
                return 0;
            }
            if (std::strcmp(cmd, "pullvar") == 0) {
                // the pull-out variant lives in the pullout bridge sidecar; the bot only reports it
                char w[16] = "";
                std::sscanf(args, "%15s", w);
                std::snprintf(why, wn, "pull-out variant %s (the bridge reads t2r-prone-variant.txt)", w);
                return 1;
            }
            if (std::strcmp(cmd, "animlen") == 0) {
                char c[128];
                if (std::sscanf(args, "%127s", c) != 1) { std::snprintf(why, wn, "need a clip name"); return -1; }
                std::snprintf(why, wn, "animlen %s = %.3f s", c, static_cast<double>(engine::anim::Len(SID("player"), c)));
                return 1;
            }
            if (std::strcmp(cmd, "anim") == 0) {
                char c[128];
                if (std::sscanf(args, "%127s", c) != 1) { std::snprintf(why, wn, "need a clip name"); return -1; }
                const uint64_t r = engine::anim::AnimateFrom(SID("player"), c, 0.15f, 0.0f);
                std::snprintf(why, wn, "anim %s (%.3f s) -> %llx", c, static_cast<double>(engine::anim::Len(SID("player"), c)),
                    static_cast<unsigned long long>(r));
                return 1;
            }
            if (std::strcmp(cmd, "bpstance") == 0) {
                const uint64_t pr = DC::Call<"player-is-prone?">(), su = DC::Call<"player-is-supine?">(), cr = DC::Call<"player-is-crouched?">();
                std::snprintf(why, wn, "prone %d supine %d crouched %d",
                    pr != ~0ULL && (pr & 0xff), su != ~0ULL && (su & 0xff), cr != ~0ULL && (cr & 0xff));
                return 1;
            }
            if (std::strcmp(cmd, "cmdcount") == 0) {
                char nm[40] = "aim";
                int ms = 1000;
                std::sscanf(args, "%39s %d", nm, &ms);
                if (g.ph == 0) { g.ph = 1; g.i0 = 0; g.i1 = 0; }
                g.i1++;
                if (PADINPUT::JOYPAD_COMMAND_ACTIVE(SID(nm))) g.i0++;
                if (el < static_cast<uint64_t>(ms)) return 0;
                std::snprintf(why, wn, "%s active in %d of %d frames", nm, g.i0, g.i1);
                return 1;
            }
            if (std::strcmp(cmd, "qte") == 0) {
                // as a pinned victim: press E (escape) at_ms after the pin QTE opens
                int at = 150;
                std::sscanf(args, "%d", &at);
                if (g.ph == 0) { g.ph = 1; g.a0 = melee_duel_pin::QteOpen() ? now : 0; }
                if (g.ph == 1) {
                    if (melee_duel_pin::QteOpen() && !g.a0) { g.a0 = now; g.a1 = now + static_cast<uint64_t>(at); g.ph = 3; TO1_LOG("bot: qte: pin QTE open - E in %d ms tms %llu", at, static_cast<unsigned long long>(PT_MS())); }
                    return el > 30000 ? (std::snprintf(why, wn, "no pin QTE in 30 s"), -1) : 0;
                }
                if (g.ph == 3) {
                    if (now < g.a1) return 0;
                    PadPress("interact", 120);
                    g.ph = 4;
                    g.a1 = now;
                    TO1_LOG("bot: qte: E injected tms %llu", static_cast<unsigned long long>(PT_MS()));
                    return 0;
                }
                if (g.ph == 4) {
                    if (!melee_duel_pin::QteOpen()) { std::snprintf(why, wn, "QTE press taken"); return 1; }
                    return now - g.a1 > 700 ? (std::snprintf(why, wn, "QTE press not taken"), -1) : 0;
                }
                return -1;
            }
            if (std::strcmp(cmd, "pullout") == 0) {
                if (g.ph == 0) { PadPress("melee-attack", 110); g.ph = 1; g.a1 = now; TO1_LOG("bot: pullout: melee press injected tms %llu", static_cast<unsigned long long>(PT_MS())); return 0; }
                return now - g.a1 > 15000 ? (std::snprintf(why, wn, "no pull-out (see the pullout: lines)"), -1) : 0;
            }
            if (std::strcmp(cmd, "towall") == 0) {
                // put us with our back to the nearest flat wall - the ext's 16 directions x 3 heights + knee rays
                struct Cast { uint64_t j[16][5]; float org[3]; };
                static Cast c;
                float gap = 0.45f;
                std::sscanf(args, "%f", &gap);
                if (!haveMe) { std::snprintf(why, wn, "no locator"); return -1; }
                if (g.ph == 0) {
                    c.org[0] = me[0]; c.org[1] = me[1]; c.org[2] = me[2];
                    for (int i = 0; i < 16; i++) {
                        const float a = static_cast<float>(i) * 0.39269908f, sx = std::sin(a), sz = std::cos(a);
                        for (int k = 0; k < 5; k++) {
                            const float so = k == 3 ? 0.35f : k == 4 ? -0.35f : 0.0f;
                            const Vector3 f{ c.org[0] + so * sz, c.org[1] + (k == 2 ? 1.8f : k == 1 ? 1.2f : 0.45f), c.org[2] - so * sx };
                            const Vector3 t{ f.x + 25.0f * sx, f.y, f.z + 25.0f * sz };
                            c.j[i][k] = engine::raycast::KickWorldRay(f, t, engine::raycast::kMaskStaticWorld, SID("player"));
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
                    for (int k = 0; k < 5 && ok; k++) { t[k] = engine::raycast::RayT(c.j[i][k]); ok = t[k] >= 0.0f && t[k] < 1.0f; }
                    if (!ok) continue;
                    if (std::fabs(t[0] - t[1]) * 25.0f >= 0.25f || std::fabs(t[2] - t[1]) * 25.0f >= 0.25f) continue;
                    if (std::fabs(t[3] - t[0]) * 25.0f >= 0.3f || std::fabs(t[4] - t[0]) * 25.0f >= 0.3f) continue;
                    const float d = 25.0f * (t[0] < t[1] ? t[0] : t[1]);
                    if (d > gap + 0.05f && d < bd) { bd = d; best = i; }
                }
                // second pass now that every answer is in
                if (best < 0) for (int i = 0; i < 16; i++) {
                    float t[5];
                    bool ok = true;
                    for (int k = 0; k < 5 && ok; k++) { t[k] = engine::raycast::RayT(c.j[i][k]); ok = t[k] >= 0.0f && t[k] < 1.0f; }
                    if (!ok) continue;
                    if (std::fabs(t[0] - t[1]) * 25.0f >= 0.25f || std::fabs(t[2] - t[1]) * 25.0f >= 0.25f) continue;
                    if (std::fabs(t[3] - t[0]) * 25.0f >= 0.3f || std::fabs(t[4] - t[0]) * 25.0f >= 0.3f) continue;
                    const float d = 25.0f * (t[0] < t[1] ? t[0] : t[1]);
                    if (d > gap + 0.05f && d < bd) { bd = d; best = i; }
                }
                if (best < 0) { std::snprintf(why, wn, "no flat wall within 25 m"); return -1; }
                const float a = static_cast<float>(best) * 0.39269908f, sx = std::sin(a), sz = std::cos(a);
                float t[4] = { c.org[0] + sx * (bd - gap), c.org[1], c.org[2] + sz * (bd - gap), std::atan2(-sx, -sz) * 57.2958f };
                Teleport(t);
                std::snprintf(why, wn, "wall %.2f m away at %d deg - placed %.2f m off it, facing away", static_cast<double>(bd), best * 225 / 10, static_cast<double>(gap));
                return 1;
            }
            std::snprintf(why, wn, "unknown command"); return -1;
        }

    } // namespace

    bool On() noexcept { return engine::flag::Present("t2r-bot.txt"); }

    bool Active() noexcept { return g.started != 0; }
    int Cursor() noexcept { return g.started ? g.cur : -1; }

    void Tick(uint64_t nowMs)
    {
        const uint64_t now = nowMs ? nowMs : Now();
        if (now - g.pollMs >= kPollMs) { g.pollMs = now; Load(); }
        if (!g.started) return;

        if (g.god && BotReady()) {
            float hp = engine::local_player::Health();
            if (hp > g.maxhp) g.maxhp = hp;
            const int maxHp = PLAYER::GET_MAX_HEALTH();
            if (static_cast<float>(maxHp) > g.maxhp) g.maxhp = static_cast<float>(maxHp);
            if (hp > 0.0f && hp < g.maxhp - 0.5f && g.maxhp > 1.0f && !net::anim::paired::Active())
                PLAYER::SET_HEALTH(static_cast<int>(g.maxhp));
        }

        if (g.cur >= g.n) {
            if (g.loopsLeft > 0) {
                g.loopsLeft--;
                g.cur = 0; g.ph = 0; g.cmdMs = 0;
                TO1_LOG("bot: LOOP %d/%d tms %llu", g.loopsTotal - g.loopsLeft + 1, g.loopsTotal + 1, static_cast<unsigned long long>(PT_MS()));
            } else if (!g.doneLogged) {
                g.doneLogged = 1;
                TO1_LOG("bot: DONE tms %llu", static_cast<unsigned long long>(PT_MS()));
            }
            return;
        }
        if (!g.cmdMs) {
            g.cmdMs = now ? now : 1;
            g.ph = 0;
            TO1_LOG("bot: #%d %s BEGIN tms %llu", g.cur + 1, g.ln[g.cur].t, static_cast<unsigned long long>(PT_MS()));
        }
        char line[kMaxLine], cmd[24] = "", why[240] = "";
        std::snprintf(line, sizeof line, "%s", g.ln[g.cur].t);
        char* sp = std::strchr(line, ' ');
        if (sp) { *sp = 0; sp++; } else sp = line + std::strlen(line);
        std::snprintf(cmd, sizeof cmd, "%s", line);
        const int r = Step(cmd, sp, why, sizeof why);
        if (r == 0) return;
        TO1_LOG("bot: #%d %s %s%s%s tms %llu", g.cur + 1, g.ln[g.cur].t, r > 0 ? "OK" : "FAIL", why[0] ? " " : "", why, static_cast<unsigned long long>(PT_MS()));
        Next();
    }

    void Reset()
    {
        StickOff();
        g = State{};
    }

    // ---- native seams (engine / pad / input) ---------------------------
    void PadPress(const char* command, int ms) noexcept
    {
        engine::padinject::Press(command, static_cast<uint64_t>(ms));
    }
    void PadStick(float lx, float ly, float rx, float ry) noexcept
    {
        engine::pad::Stick(lx, ly, rx, ry, 100);
    }
    void StickOff() noexcept
    {
        engine::pad::StickOff();
    }
    uint64_t AimTarget(int slot) noexcept
    {
        if (slot < 0 || slot >= kMaxPeers) return 0;
        const NetPlayer& p = NetPlayers::BySlot(slot);
        if (!p.IsActiveRemote() || !p.spawned || !p.npcSid) return 0;
        return p.npcSid;
    }
    float DistTo(uint64_t ent) noexcept
    {
        if (!ent) return 0.0f;
        const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
        const Transform tt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!std::isfinite(me.Position.x) || !std::isfinite(tt.Position.x)) return 0.0f;
        const float dx = tt.Position.x - me.Position.x, dy = tt.Position.y - me.Position.y, dz = tt.Position.z - me.Position.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

} // namespace gameplay::bot
