// pairtest.cpp - the MSG_PAIRTEST protocol and the TARGET side (B) of the
// paired-move test harness (port of tools/ext/pairtest.c's B half).
//
// B obeys A only while t2r-pairtest-target.txt exists next to the exe (a vest=
// token sets the armor at every heal). It can heal, set hp, be stunned, be
// teleported / turned, report its status, and down / get up itself. Without the
// file every message is ignored - nobody is moved or hurt without it.
//
// Log "pairtest:". Not runtime-verified. The attacker's job engine is a later pass.

#include "gameplay/diag/pairtest.hpp"
#include "gameplay/armor.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "gameplay/melee/env/melee-stagger.hpp"
#include "net/anim/paired.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::pairtest {

    namespace {

        struct __attribute__((packed)) Msg { uint8_t op, k, target, flags; float f[4]; };

        // The flag byte is op-specific; these are the bits the code judges.
        // The gate byte (status reply, heal / stun / down / up / tp):
        union GateFlags {
            uint8_t raw;
            struct {
                uint8_t act : 1;      // bit0 can act (alive, in a match, not downed)
                uint8_t down : 1;     // bit1 downed
                uint8_t r2 : 1;
                uint8_t blocked : 1;  // bit3 in a paired move
                uint8_t rest : 4;
            };
        };
        // The teleport byte: bit0 take our position.
        union TpFlags {
            uint8_t raw;
            struct { uint8_t ourPos : 1; uint8_t rest : 7; };
        };
        // The dodge-arm byte: bit0 do not press, bit1 one-shot.
        union DodgeArmFlags {
            uint8_t raw;
            struct { uint8_t noPress : 1; uint8_t oneshot : 1; uint8_t rest : 6; };
        };
        static_assert(sizeof(Msg) == 20, "pairtest message");

        struct BStatus { int valid = 0, k = 0, flags = 0; uint64_t ms = 0; float hp = 0.0f, maxHp = 0.0f, vest = 0.0f; };
        BStatus g_bst;               // B's last status as A sees it
        int g_targetAcc = 0;         // the target file exists
        int g_targetVest = -1;       // its vest=
        uint64_t g_bpoll = 0;
        float g_maxhp = 0.0f;

        uint64_t Ms() { return static_cast<uint64_t>(engine::frame::Ms()); }
        bool PuppetLoc(uint32_t slot, float out8[8]);   // defined with the attacker helpers

        // ---- the watch (ext W, shared by both instances) ----
        struct Watch {
            int role = 0, kind = 0, att = -1, vic = -1, killDone = 0, deaths = 0, vicDeadN = 0;
            int alivePrev = 0, tail = 0, camMs = -1, vicDeadPrev = 0;
            uint32_t uid = 0;
            uint64_t startMs = 0, endMs = 0;
        } g_watch;

        bool CamsOn()
        {
            // the pull-out / takedown camera owner we have here
            return net::match::melee_pullout_bridge::CameraActive();
        }

        void WatchSummary(const char* why)
        {
            if (!g_watch.tail) return;
            TO1_LOG("pairtest: ps SUMMARY u%08x role=%d kind=%d deaths=%d vic_dead_view=%d downed=%d hp=%.1f cam_ms=%d cams_now=%d why=%s tms %llu",
                g_watch.uid, g_watch.role, g_watch.kind, g_watch.deaths, g_watch.vicDeadN,
                net::match::downed::IsDown() ? 1 : 0, static_cast<double>(engine::local_player::Health()),
                g_watch.camMs, CamsOn() ? 1 : 0, why ? why : "?",
                static_cast<unsigned long long>(Ms()));
            g_watch.tail = 0;
        }

        // ---- the attacker's job list (ext g_pt) ----
        struct AState {
            int n = 0, cur = 0, st = 0, finalLogged = 0;
            int slotDefault = -1;
            Job job[kMaxJob];
        } g_a;

    } // namespace

    int Load()
    {
        FILE* f = std::fopen("t2r-pairtest.txt", "r");
        if (!f) return g_a.n;
        char buf[8192];
        const size_t r = std::fread(buf, 1, sizeof buf - 1, f);
        buf[r] = 0;
        std::fclose(f);
        std::remove("t2r-pairtest.txt");
        for (Job& j : g_a.job) j = Job{};
        g_a.n = g_a.cur = g_a.st = 0;
        g_a.slotDefault = -1;
        for (char* ln = std::strtok(buf, "\r\n"); ln && g_a.n < kMaxJob; ln = std::strtok(nullptr, "\r\n")) {
            while (*ln == ' ' || *ln == '\t') ++ln;
            if (!*ln || *ln == '#') continue;
            char tk[12][64] = {};
            const int nt = std::sscanf(ln, "%63s %63s %63s %63s %63s %63s %63s %63s %63s %63s %63s %63s",
                tk[0], tk[1], tk[2], tk[3], tk[4], tk[5], tk[6], tk[7], tk[8], tk[9], tk[10], tk[11]);
            if (nt >= 2 && !std::strcmp(tk[0], "slot")) { g_a.slotDefault = std::atoi(tk[1]); continue; }
            Job j;
            j.slot = -1; j.side = -1; j.waitS = 7; j.hp = 12.0f; j.dist = 0.0f;
            int firstOpt = 1;
            if (!std::strcmp(tk[0], "exec")) {
                j.kind = kExec;
                j.sub = nt >= 2 && !std::strcmp(tk[1], "gun") ? 0 : nt >= 2 && !std::strcmp(tk[1], "melee") ? 1
                      : nt >= 2 && !std::strcmp(tk[1], "fists") ? 2 : nt >= 2 && !std::strcmp(tk[1], "knife") ? 3 : -1;
                firstOpt = 2;
                if (j.sub == 3) j.female = 1;
            } else if (!std::strcmp(tk[0], "shiv")) {
                j.kind = kShiv;
                j.sub = nt >= 2 && !std::strcmp(tk[1], "stunned") ? 0 : nt >= 2 && !std::strcmp(tk[1], "back") ? 1 : -1;
                firstOpt = 2;
            } else if (!std::strcmp(tk[0], "takedown")) {
                j.kind = kTakedown;
                j.sub = nt >= 2 && !std::strcmp(tk[1], "wall") ? 1 : nt >= 2 && !std::strcmp(tk[1], "cover") ? 2 : 0;
                firstOpt = nt >= 2 && (!std::strcmp(tk[1], "wall") || !std::strcmp(tk[1], "cover") || !std::strcmp(tk[1], "any")) ? 2 : 1;
            } else if (!std::strcmp(tk[0], "revive")) {
                j.kind = kRevive;
            } else if (!std::strcmp(tk[0], "dodge")) {
                j.kind = kDodge;
                j.late = 120;
            }
            if (!j.kind || j.sub < 0) {
                TO1_LOG("pairtest: line \"%s\" ignored (exec gun|melee|fists|knife / shiv stunned|back / takedown [wall|cover|any] / revive / dodge [weapon=<id>] [late=<ms>] [none] [oneshot] [extkey] + options)", ln);
                continue;
            }
            for (int i = firstOpt; i < nt; ++i) {
                if (!std::strcmp(tk[i], "female")) j.female = 1;
                else if (!std::strncmp(tk[i], "weapon=", 7)) std::snprintf(j.weapon, sizeof j.weapon, "%s", tk[i] + 7);
                else if (!std::strncmp(tk[i], "wait=", 5)) j.waitS = std::atoi(tk[i] + 5);
                else if (!std::strncmp(tk[i], "to=", 3)) j.slot = std::atoi(tk[i] + 3);
                else if (!std::strncmp(tk[i], "side=", 5)) j.side = std::atoi(tk[i] + 5) & 3;
                else if (!std::strncmp(tk[i], "dist=", 5)) j.dist = static_cast<float>(std::atof(tk[i] + 5));
                else if (!std::strncmp(tk[i], "hp=", 3)) j.hp = static_cast<float>(std::atof(tk[i] + 3));
                else if (!std::strncmp(tk[i], "face=", 5)) { j.face = static_cast<float>(std::atof(tk[i] + 5)); j.hasFace = 1; }
                else if (!std::strncmp(tk[i], "spot=", 5)) j.hasSpot = std::sscanf(tk[i] + 5, "%f,%f,%f", &j.spot[0], &j.spot[1], &j.spot[2]) == 3;
                else if (!std::strncmp(tk[i], "late=", 5)) j.late = std::atoi(tk[i] + 5);
                else if (!std::strcmp(tk[i], "none")) j.none = 1;
                else if (!std::strcmp(tk[i], "oneshot")) j.oneshot = 1;
                else if (!std::strcmp(tk[i], "extkey")) j.extkey = 1;
                else if (!std::strcmp(tk[i], "down=hit")) j.down = 1;
                else if (!std::strcmp(tk[i], "down=self")) j.down = 2;
            }
            if (j.waitS < 2 || j.waitS > 120) j.waitS = 7;
            if (j.dist < 0.4f || j.dist > 4.0f) j.dist = j.kind == kShiv ? (j.sub ? 1.5f : 1.6f) : j.kind == kRevive ? 1.2f : j.kind == kTakedown ? 1.2f : 1.3f;
            std::snprintf(j.text, sizeof j.text, "%s", ln);
            g_a.job[g_a.n++] = j;
        }
        TO1_LOG("pairtest: loaded %d job(s) from t2r-pairtest.txt (A: moves and presses only through the game's own paths; B must have t2r-pairtest-target.txt) tms %llu",
            g_a.n, static_cast<unsigned long long>(Ms()));
        return g_a.n;
    }

    int JobCount() noexcept { return g_a.n; }
    const Job* JobAt(int i) noexcept { return i >= 0 && i < g_a.n ? &g_a.job[i] : nullptr; }
    int SlotDefault() noexcept { return g_a.slotDefault; }

    int PickSlot(const Job* j) noexcept
    {
        if (!j) return -1;
        if (j->slot >= 0) return j->slot;
        if (g_a.slotDefault >= 0) return g_a.slotDefault;
        const int self = net::session::MySlot();
        for (int s = 0; s < 8; ++s) {   // the ext's T2R_MAX_PEERS
            if (s == self) continue;
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (p.IsActiveRemote() && p.spawned && !p.dead) return s;
        }
        return -1;
    }

    uint64_t WeaponSid(const Job* j) noexcept
    {
        if (!j) return 0;
        if (j->weapon[0]) return SID(j->weapon);
        if (j->kind == kExec && j->sub == 0) return SID("rifle-vepr");
        if (j->kind == kExec && j->sub == 1) return SID("lead-pipe");
        return 0;
    }

    bool TargetMode() noexcept { return g_targetAcc != 0; }

    void Poll(uint64_t nowMs)
    {
        if (nowMs - g_bpoll < 2000) return;
        g_bpoll = nowMs;
        const int was = g_targetAcc;
        g_targetAcc = engine::flag::Present("t2r-pairtest-target.txt") ? 1 : 0;
        g_targetVest = -1;
        if (g_targetAcc) {
            // vest= is read from the side file; engine::flag only tells presence,
            // so the token is parsed from the exe-side file directly.
            FILE* f = std::fopen("t2r-pairtest-target.txt", "r");
            if (f) {
                char b[160];
                const size_t r = std::fread(b, 1, sizeof b - 1, f);
                b[r] = 0;
                std::fclose(f);
                const char* v = std::strstr(b, "vest=");
                if (v) g_targetVest = std::atoi(v + 5);
            }
        }
        if (g_targetAcc != was)
            TO1_LOG("pairtest: target mode %s (this instance obeys the attacker's pairtest messages%s) tms %llu",
                g_targetAcc ? "ON" : "off", g_targetVest >= 0 ? ", vest set at every heal" : "",
                static_cast<unsigned long long>(Ms()));
    }

    int FlagsNow() noexcept
    {
        int f = 0;
        const float hp = engine::local_player::Health();
        if (hp > 0.0f && net::match::liveness::Live() && !net::match::downed::IsDown()) f |= 1;
        if (net::match::downed::IsDown()) f |= 2;
        if (net::anim::paired::Active()) f |= 8;
        return f;
    }

    void TeleportPlayer(const float pos[3], float yawRad) noexcept
    {
        if (!pos) return;
        const float q[4] = { 0.0f, std::sin(yawRad * 0.5f), 0.0f, std::cos(yawRad * 0.5f) };
        engine::object::SetLocator(SID("player"), pos, q);
    }

    void SendMsg(uint8_t op, uint8_t k, uint8_t target, uint8_t flags, const float f[4]) noexcept
    {
        Msg m{};
        m.op = op; m.k = k; m.target = target; m.flags = flags;
        if (f) for (int i = 0; i < 4; ++i) m.f[i] = f[i];
        net::session::SendEventRaw(kMsgPairtest, &m, static_cast<uint8_t>(sizeof m), 0xff);
    }

    void Recv(uint8_t from, const uint8_t* buf, uint64_t len)
    {
        if (!buf || len < sizeof(Msg)) return;
        Msg m;
        std::memcpy(&m, buf, sizeof m);
        const int self = net::session::MySlot();
        if (m.op == kStatus) {   // A: B's answer
            g_bst.valid = 1; g_bst.k = m.k; g_bst.ms = Ms();
            g_bst.flags = m.flags; g_bst.hp = m.f[0]; g_bst.maxHp = m.f[1]; g_bst.vest = m.f[2];
            return;
        }
        if (static_cast<int>(m.target) != self) return;
        if (!g_targetAcc) {
            static int nw = 0;
            if (nw++ < 3)
                TO1_LOG("pairtest: v message op %u from slot %u IGNORED - no t2r-pairtest-target.txt here tms %llu",
                    m.op, from, static_cast<unsigned long long>(Ms()));
            return;
        }
        const int fl = FlagsNow();
        const GateFlags flb{ .raw = static_cast<uint8_t>(fl) };
        switch (m.op) {
        case kStatusReq: {
            const float f[4] = { engine::local_player::Health(), g_maxhp, 0.0f, 0.0f };
            SendMsg(kStatus, m.k, from, static_cast<uint8_t>(fl), f);
            break;
        }
        case kHeal: {
            if (!flb.act || flb.down) { TO1_LOG("pairtest: v #%u heal skipped (flags %d)", m.k, fl); break; }
            const float hp = engine::local_player::Health();
            const int mx = PLAYER::GET_MAX_HEALTH();
            if (hp < static_cast<float>(mx) - 0.5f && mx > 1) PLAYER::SET_HEALTH(mx);
            // the armor vest token: the armor owner's setter
            if (g_targetVest >= 0) {
                gameplay::armor::SetLocal(gameplay::armor::LocalHelm(),
                                          static_cast<float>(g_targetVest));
                TO1_LOG("pairtest: v #%u vest=%d set", m.k, g_targetVest);
            }
            TO1_LOG("pairtest: v #%u healed %.0f -> %d", m.k, static_cast<double>(hp), mx);
            break;
        }
        case kHp: {
            if (!flb.act || flb.down) break;
            PLAYER::SET_HEALTH(static_cast<int>(m.f[0]));
            TO1_LOG("pairtest: v #%u hp set to %.0f", m.k, static_cast<double>(m.f[0]));
            break;
        }
        case kStun: {
            if (flb.act && !flb.down) {
                melee_stagger::Stagger(static_cast<uint32_t>(self), 1000);
                TO1_LOG("pairtest: v #%u stunned on request", m.k);
            }
            break;
        }
        case kTp: {
            if (!flb.act || flb.down || flb.blocked) { TO1_LOG("pairtest: v #%u teleport refused (flags %d)", m.k, fl); break; }
            float pos[3] = { m.f[0], m.f[1], m.f[2] };
            if (TpFlags{ .raw = m.flags }.ourPos) {
                const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
                pos[0] = t.Position.x; pos[1] = t.Position.y; pos[2] = t.Position.z;
            }
            TeleportPlayer(pos, ::engine::math::DegToRad(m.f[3]));
            TO1_LOG("pairtest: v #%u moved to %.2f %.2f %.2f yaw %.0f", m.k,
                static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]),
                static_cast<double>(m.f[3]));
            break;
        }
        case kDodgeArm:
            TO1_LOG("pairtest: v #%u dodge arm requested (no press %d, delay %.0f) - the dodge arm owner is not exposed here",
                m.k, DodgeArmFlags{ .raw = m.flags }.noPress, static_cast<double>(m.f[0]));
            break;
        case kDownSelf:
            if (flb.act && !flb.down && !flb.blocked) {
                // the real downed bridge entry, as a teammate's test down
                net::match::downed::BeginDown(from, 0, false);
                TO1_LOG("pairtest: v #%u downed itself (BeginDown of slot %u, as a teammate's test down)", m.k, from);
            }
            break;
        case kUp:
            if (flb.down && !flb.blocked) {
                net::match::downed::EndDown(net::match::downed::End::kRevived, from);
                TO1_LOG("pairtest: v #%u getting up (EndDown kRevived from slot %u)", m.k, from);
            }
            break;
        default:
            break;
        }
    }

    void WatchTick(uint64_t nowMs)
    {
        if (!net::match::liveness::Live()) return;
        const auto& ps = net::anim::paired::Get();
        const int role = ps.role == 3 ? 0 : ps.role;
        const float lhp = engine::local_player::Health();
        if (g_watch.role && (!role || ps.uid != g_watch.uid)) {   // our move ended (or was replaced)
            TO1_LOG("pairtest: ps END u%08x role=%d kind=%d ms=%llu hp=%.1f downed=%d tms %llu",
                g_watch.uid, g_watch.role, g_watch.kind,
                static_cast<unsigned long long>(nowMs - g_watch.startMs),
                static_cast<double>(lhp), net::match::downed::IsDown() ? 1 : 0,
                static_cast<unsigned long long>(Ms()));
            g_watch.endMs = nowMs; g_watch.tail = 1; g_watch.camMs = -1; g_watch.role = 0;
        }
        if (role && !g_watch.role) {
            WatchSummary("next move");
            g_watch = Watch{};
            g_watch.role = role; g_watch.kind = ps.kind; g_watch.uid = ps.uid;
            g_watch.att = ps.att; g_watch.vic = ps.vic;
            g_watch.startMs = nowMs;
            g_watch.alivePrev = lhp > 0.0f ? 1 : 0;
            TO1_LOG("pairtest: ps START u%08x role=%d (%s) kind=%d att=%d vic=%d weapon=%llx kill_s=%.2f tms %llu",
                ps.uid, role, role == 1 ? "attacker" : "victim", ps.kind, ps.att, ps.vic,
                static_cast<unsigned long long>(ps.weapon), static_cast<double>(ps.killS),
                static_cast<unsigned long long>(Ms()));
        }
        if (g_watch.role && !g_watch.killDone && ps.killS > 0.0f) {
            // where each body is at the kill / hand-off frame: our view of the other
            const double t = net::anim::paired::Ms() - ps.t0Ms;
            if (t >= static_cast<double>(ps.killS) * 1000.0) {
                g_watch.killDone = 1;
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                const int other = g_watch.role == 1 ? g_watch.vic : g_watch.att;
                float ob[8] = {};
                const bool ok = other >= 0 && PuppetLoc(static_cast<uint32_t>(other), ob);
                TO1_LOG("pairtest: ps KILLPT u%08x role=%d t=%.0f own=%.3f,%.3f,%.3f other=%s%.3f,%.3f,%.3f hp=%.1f",
                    g_watch.uid, g_watch.role, t, static_cast<double>(me.Position.x),
                    static_cast<double>(me.Position.y), static_cast<double>(me.Position.z),
                    ok ? "" : "NA:", static_cast<double>(ok ? ob[0] : 0.0f),
                    static_cast<double>(ok ? ob[1] : 0.0f), static_cast<double>(ok ? ob[2] : 0.0f),
                    static_cast<double>(engine::local_player::Health()));
            }
        }
        if (g_watch.role == 2 || g_watch.tail) {   // the victim's own deaths
            const int alive = lhp > 0.0f ? 1 : 0;
            if (g_watch.alivePrev && !alive) {
                g_watch.deaths++;
                TO1_LOG("pairtest: v DIED u%08x n=%d (hp %.1f)", g_watch.uid, g_watch.deaths, static_cast<double>(lhp));
            }
            g_watch.alivePrev = alive;
        }
        if ((g_watch.role == 1 || g_watch.tail) && g_watch.vic >= 0 && g_watch.vic < 8) {   // the attacker's view of the victim's death
            const int d = NetPlayers::BySlot(g_watch.vic).dead ? 1 : 0;
            if (d && !g_watch.vicDeadPrev) {
                g_watch.vicDeadN++;
                TO1_LOG("pairtest: a VICDEAD u%08x slot=%d n=%d", g_watch.uid, g_watch.vic, g_watch.vicDeadN);
            }
            g_watch.vicDeadPrev = d;
        }
        if (g_watch.tail) {
            const uint64_t since = nowMs - g_watch.endMs;
            if (g_watch.camMs < 0 && !CamsOn()) {
                g_watch.camMs = static_cast<int>(since);
                TO1_LOG("pairtest: ps CAMERA back u%08x %d ms after the move end", g_watch.uid, g_watch.camMs);
            }
            if (since > 3500) WatchSummary("tail over");
        }
    }

    namespace {
        // the other player's puppet locator (pos xyzw, quat xyzw) on our screen
        bool PuppetLoc(uint32_t slot, float out8[8])
        {
            if (slot >= 8) return false;
            const uint64_t h = NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
            if (!h) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
            if (!::engine::math::IsFinite(t.Position.x) || !::engine::math::IsFinite(t.Position.y) || !::engine::math::IsFinite(t.Position.z)) return false;
            out8[0] = t.Position.x; out8[1] = t.Position.y; out8[2] = t.Position.z; out8[3] = 1.0f;
            out8[4] = t.Rotation.x; out8[5] = t.Rotation.y; out8[6] = t.Rotation.z; out8[7] = t.Rotation.w;
            return true;
        }
    } // namespace

    bool HandOk(const Job* j) noexcept
    {
        const uint64_t w = WeaponSid(j);
        const uint64_t c = engine::backpack_prop::CurrentWeapon();
        namespace bb = net::match::bloodbuild::core;
        if (w) {
            const uint64_t has = PLAYER::HAS_WEAPON(w);
            return DC::AnswerTrue(has) || c == w;
        }
        return c == 0 || c == ~0ULL || c == SID("abby-unarmed") || bb::IsKnife(c);
    }

    int PlaceSide(uint32_t slot, int side, float dist) noexcept
    {
        float t[8];
        if (!PuppetLoc(slot, t)) return 0;
        float fwd[2];
        ::engine::math::QForwardXZ(t + 4, fwd);
        float fx = fwd[0], fz = fwd[1];
        float l = ::engine::math::Len2(fx, fz);
        if (l < 1e-3f) { fx = 0.0f; fz = 1.0f; l = 1.0f; }
        fx /= l; fz /= l;
        // +x is the body's LEFT when facing +z
        const float vx = side == 0 ? fx : side == 1 ? -fx : side == 2 ? fz : -fz;
        const float vz = side == 0 ? fz : side == 1 ? -fz : side == 2 ? -fx : fx;
        const float pos[3] = { t[0] + vx * dist, t[1], t[2] + vz * dist };
        const float yaw = std::atan2(t[0] - pos[0], t[2] - pos[2]);
        TeleportPlayer(pos, yaw);
        TO1_LOG("pairtest: A moved to side %d of slot %u at %.2f m -> %.2f %.2f %.2f yaw %.0f (target at %.2f %.2f %.2f)",
            side, slot, static_cast<double>(dist), static_cast<double>(pos[0]), static_cast<double>(pos[1]),
            static_cast<double>(pos[2]), static_cast<double>(yaw * ::engine::math::kRadToDeg), static_cast<double>(t[0]),
            static_cast<double>(t[1]), static_cast<double>(t[2]));
        return 1;
    }

    namespace {
        // the ext's PST_* states
        enum { kPick = 0, kPrep, kSetup, kState, kTrig, kEnd, kTail, kFinal };
        uint64_t g_stMs = 0, g_trigMs = 0;
        int g_started = 0, g_sideTry = 0;

        const char* KindName(const Job& j)
        {
            static const char* const kExecN[] = { "exec gun", "exec melee", "exec fists", "exec knife" };
            static const char* const kShivN[] = { "shiv stunned", "shiv back" };
            static const char* const kTdN[] = { "takedown any", "takedown wall", "takedown cover" };
            if (j.kind == kDodge) return j.none ? "dodge none" : "dodge";
            return j.kind == kExec ? kExecN[j.sub & 3] : j.kind == kShiv ? kShivN[j.sub & 1]
                 : j.kind == kTakedown ? kTdN[j.sub % 3] : "revive";
        }
    } // namespace

    int RunAttacker(uint64_t nowMs)
    {
        if (g_a.n <= 0) return 0;
        if (g_a.cur >= g_a.n) {
            if (!g_a.finalLogged) {
                g_a.finalLogged = 1;
                TO1_LOG("pairtest: all %d job(s) done tms %llu", g_a.n,
                    static_cast<unsigned long long>(PT_MS));
            }
            return 1;
        }
        const Job& j = g_a.job[g_a.cur];
        const int slot = PickSlot(&j);
        switch (g_a.st) {
        case kPick:
            g_started = 0;
            g_sideTry = 0;
            g_stMs = nowMs;
            TO1_LOG("pairtest: #%d %s begin (slot %d) tms %llu", g_a.cur + 1, KindName(j), slot,
                static_cast<unsigned long long>(PT_MS));
            g_a.st = kPrep;
            break;
        case kPrep: {
            // the target must be live / standing; the status request is the real check
            if (slot < 0) {
                if (nowMs - g_stMs > 120000) { TO1_LOG("pairtest: #%d %s NOT STARTED - no target tms %llu", g_a.cur + 1, KindName(j), static_cast<unsigned long long>(PT_MS)); g_a.cur++; g_a.st = kPick; }
                break;
            }
            const float f[4] = { 0, 0, 0, 0 };
            SendMsg(kStatusReq, static_cast<uint8_t>(g_a.cur + 1), static_cast<uint8_t>(slot), 0, f);
            g_a.st = kSetup;
            g_stMs = nowMs;
            break;
        }
        case kSetup: {
            if (slot < 0) { g_a.st = kPick; break; }
            const int side = j.side >= 0 ? j.side : ((g_a.cur + g_sideTry) & 3);
            if (!PlaceSide(static_cast<uint32_t>(slot), side, j.dist)) {
                if (nowMs - g_stMs > 4000) { g_sideTry++; g_stMs = nowMs; if (g_sideTry > 3) { TO1_LOG("pairtest: #%d %s NOT STARTED - placement failed tms %llu", g_a.cur + 1, KindName(j), static_cast<unsigned long long>(PT_MS)); g_a.cur++; g_a.st = kPick; } }
                break;
            }
            g_a.st = kState;
            g_stMs = nowMs;
            break;
        }
        case kState: {
            const uint8_t k = static_cast<uint8_t>(g_a.cur + 1);
            // the weapon in hand (or empty hands) first
            if (!HandOk(&j)) {
                const uint64_t w = WeaponSid(&j);
                if (w && nowMs - g_trigMs > 500) {
                    g_trigMs = nowMs;
                    const uint64_t r = PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(SID(""), w);
                    TO1_LOG("pairtest: #%d %s: drawing %llx for the job (-> %llx)", g_a.cur + 1, KindName(j),
                        static_cast<unsigned long long>(w), static_cast<unsigned long long>(r));
                }
                if (nowMs - g_stMs > 4000) {
                    TO1_LOG("pairtest: #%d %s NOT STARTED - the wanted weapon is not in the hand tms %llu",
                        g_a.cur + 1, KindName(j), static_cast<unsigned long long>(PT_MS));
                    g_a.cur++; g_a.st = kPick;
                }
                break;
            }
            // exec / revive: put the target down first (the ext's down=hit|self).
            // A teammate (or down=self) is asked to down itself through the
            // downed bridge; an enemy takes the game's own hit payload.
            if ((j.kind == kExec || j.kind == kRevive)
                && !(g_bst.valid && GateFlags{ .raw = static_cast<uint8_t>(g_bst.flags) }.down)) {
                if (j.down == 2 || (j.down == 0 && NetPlayers::SlotIsFriendly(slot))) {
                    const float fd[4] = { 0, 0, 0, 0 };
                    SendMsg(kDownSelf, static_cast<uint8_t>(g_a.cur + 1), static_cast<uint8_t>(slot), 0, fd);
                    TO1_LOG("pairtest: #%d target asked to down itself (%s)", g_a.cur + 1,
                        j.down == 2 ? "down=self" : "teammate");
                } else {
                    // the type-3 hit payload (we are winmm now): the protocol's own struct
                    PlayerDamageEvent hit{};
                    hit.weaponSid = SID("abby-unarmed");
                    hit.damage = 150.0f;
                    net::session::SendEventRaw(static_cast<uint8_t>(NEVT_TAKE_DAMAGE),
                        reinterpret_cast<const uint8_t*>(&hit), sizeof hit,
                        static_cast<uint8_t>(slot));
                    TO1_LOG("pairtest: #%d down hit sent to slot %d (abby-unarmed 150)", g_a.cur + 1, slot);
                }
            }
            // prepare the target: hp / stun / back turned
            const float f[4] = { j.hp, 0, 0, j.hasFace ? j.face : 0 };
            if (j.kind == kShiv && j.sub == 0)
                SendMsg(kStun, k, static_cast<uint8_t>(slot), 0, f);
            if (j.kind == kShiv && j.sub == 1) {
                // turn it away so its back is toward us
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                float fwd[2];
                ::engine::math::QForwardXZ(&me.Rotation.x, fwd);
                const float ft[4] = { 0, 0, 0, std::atan2(fwd[0], fwd[1]) * ::engine::math::kRadToDeg };
                SendMsg(kTp, k, static_cast<uint8_t>(slot), 1, ft);
            }
            SendMsg(kHp, k, static_cast<uint8_t>(slot), 0, f);
            if (j.hasFace) SendMsg(kTp, k, static_cast<uint8_t>(slot), 1, f);
            if (j.kind == kDodge) {
                const float fd[4] = { static_cast<float>(j.late), 0, 0, 0 };
                SendMsg(kDodgeArm, k, static_cast<uint8_t>(slot),
                    DodgeArmFlags{ .raw = static_cast<uint8_t>((j.none ? 1u : 0u) | (j.oneshot ? 2u : 0u)) }.raw, fd);
            }
            g_a.st = kTrig;
            g_stMs = nowMs;
            break;
        }
        case kTrig: {
            if (!g_started) {
                g_started = 1;
                g_trigMs = nowMs;
                bool started = false;
                const uint64_t h = slot >= 0 ? NetPlayers::BySlot(slot).npcSid : 0;
                if (j.kind == kTakedown && h) {
                    // through the ctxdown owner: the wall / cover row placed on the bodies
                    float vl8[8], me8[8], ap[7], da = 0.0f;
                    const Transform mt = LOCATOR::GET_TRANSFORM(SID("player"));
                    me8[0] = mt.Position.x; me8[1] = mt.Position.y; me8[2] = mt.Position.z; me8[3] = 1.0f;
                    me8[4] = mt.Rotation.x; me8[5] = mt.Rotation.y; me8[6] = mt.Rotation.z; me8[7] = mt.Rotation.w;
                    if (PuppetLoc(static_cast<uint32_t>(slot), vl8)) {
                        for (int i = 0; i < gameplay::ctxdown::Count() && !started; ++i) {
                            const auto& r = gameplay::ctxdown::At(i);
                            if (j.sub == 1 ? r.kind != 1 : j.sub == 2 ? r.kind != 2 : (r.kind != 1 && r.kind != 2)) continue;
                            if (!melee_duel_parry::CdAnchorAt(i, h, vl8, me8, 0.0f, ap, &da, nullptr)) continue;
                            const int st = gameplay::ctxdown::Start(slot, r.name, ap, vl8, me8, 0);
                            if (st >= 0) {
                                started = true;
                                TO1_LOG("pairtest: #%d %s STARTED through ctxdown: %s (row %d, residual %.2f m) tms %llu",
                                    g_a.cur + 1, KindName(j), r.name, st, static_cast<double>(da),
                                    static_cast<unsigned long long>(PT_MS));
                            }
                        }
                    }
                }
                if (!started) {
                    // the game's own press path: interact for executions / revives,
                    // melee-attack for the shiv / takedown / dodge jobs
                    if (j.kind == kShiv) {
                        // The shiv kill is the engine's own execute tick (a shiv in the
                        // pack + a stunned or back-turned target). A full-tree search
                        // finds no separate start entry: melee2013 exposes only
                        // IsShivMove (used by death-ui), bloodbuild only shiv data -
                        // so the melee press below is the shiv owner's own input path.
                        const uint64_t q = DC::Call<"player-inventory-get-item-quantity">(SID("shiv"));
                        TO1_LOG("pairtest: shiv carried x%llu - the engine's execute tick owns the kill",
                            static_cast<unsigned long long>(q));
                    }
                    const char* cmd = (j.kind == kExec || j.kind == kRevive) ? "interact" : "melee-attack";
                    engine::padinject::Press(cmd, j.kind == kRevive ? 900 : 120);
                    TO1_LOG("pairtest: #%d %s STARTED - %s pressed on slot %d tms %llu", g_a.cur + 1,
                        KindName(j), cmd, slot, static_cast<unsigned long long>(PT_MS));
                }
            }
            g_a.st = kEnd;
            g_stMs = nowMs;
            break;
        }
        case kEnd: {
            // wait for the paired move the trigger started, then its end
            if (net::anim::paired::Active()) g_trigMs = nowMs;
            else if (nowMs - g_trigMs > 500) {
                TO1_LOG("pairtest: #%d %s RESULT - the pair ended tms %llu", g_a.cur + 1, KindName(j),
                    static_cast<unsigned long long>(PT_MS));
                g_a.st = kTail;
                g_stMs = nowMs;
            } else if (nowMs - g_stMs > 15000) {
                TO1_LOG("pairtest: #%d %s RESULT - no pair within 15 s tms %llu", g_a.cur + 1, KindName(j),
                    static_cast<unsigned long long>(PT_MS));
                g_a.st = kTail;
                g_stMs = nowMs;
            }
            break;
        }
        case kTail:
            if (nowMs - g_stMs >= static_cast<uint64_t>(j.waitS) * 1000) {
                TO1_LOG("pairtest: #%d %s done tms %llu", g_a.cur + 1, KindName(j),
                    static_cast<unsigned long long>(PT_MS));
                g_a.cur++;
                g_a.st = kPick;
            }
            break;
        default:
            g_a.st = kPick;
            break;
        }
        return 0;
    }

    void Tick(uint64_t nowMs)
    {
        WatchTick(nowMs);
        RunAttacker(nowMs);
        const float hp = engine::local_player::Health();
        if (hp > g_maxhp) g_maxhp = hp;
        const int mx = PLAYER::GET_MAX_HEALTH();
        if (static_cast<float>(mx) > g_maxhp) g_maxhp = static_cast<float>(mx);
        Poll(nowMs);
    }

    void Reset()
    {
        g_bst = BStatus{};
        g_targetAcc = 0;
        g_targetVest = -1;
        g_bpoll = 0;
        g_maxhp = 0.0f;
        g_a = AState{};
    }

} // namespace gameplay::pairtest
