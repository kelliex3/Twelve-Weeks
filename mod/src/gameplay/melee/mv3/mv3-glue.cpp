// mv3-glue.cpp - melee v3 engine glue: the bridge between the engine / net layers
// and the rollback netcore (mv3/net-core.hpp, the header-only port of mv3_net.c).
//
// This TU owns the Mv3nCtx instance and supplies its Mv3nIo callbacks (send /
// input / events / rolled_back / frame / hp / team_of / rtt_ms / log). The sim
// itself is the pure core in mv3/sim.cpp; the animation dispatch goes through
// gameplay::mv3_anim.
//
// Everything the ext read as globals is a seam here: the body of a slot
// (LOCATOR), local / peer hp, the ping, enemy liveness (net player status), and
// the real damage receive path (net::replication::HandleNetEvent with the plain
// hit opcode - exactly the path the attacker's winmm hit takes).
//
// Log "mv3:". Not runtime-verified.

#include "engine/core/math.hpp"
#include "gameplay/melee/mv3/mv3-glue.hpp"

#include "gameplay/melee/mv3/net-core.hpp"
#include "gameplay/melee/mv3/mv3-anim.hpp"
#include "gameplay/melee/mv3/mv3-fx.hpp"

#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/env/melee-stagger.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/game/replication/net-replication.hpp"
#include "net/game/session/player-status.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::mv3_glue {

    namespace {

        using namespace melee::mv3;

        // ---- shared values -----------------------------------------------------
        constexpr uint64_t kNoHandle    = UINT64_MAX;
        constexpr uint8_t  kNoAttacker  = 99;      // no peer slot for the attacking fighter
        constexpr uint64_t kSwitchMs    = 2000;    // t2r-melee-v3.txt re-read
        constexpr uint64_t kProposeMs   = 250;     // per-enemy propose rate limit
        constexpr uint64_t kOutSyncMs   = 500;     // OUT in the sim but standing in the engine
        constexpr float    kFloorM      = 1.5f;    // another floor is no melee
        constexpr float    kStickMax    = 127.0f;
        constexpr float    kStickDead   = 0.3f;
        constexpr float    kMmPerM      = 1000.0f;
        constexpr float    kHpScale     = 10.0f;   // hp x10 on the sim/wire
        constexpr float    kHpMax       = 3000.0f;
        constexpr float    kDirEpsSq    = 1e-4f;
        constexpr int      kYawLimit    = 18000;   // 180 deg in 1/100 deg
        constexpr int      kStoodMax    = 48;
        constexpr int      kProposeLogMax = 120;
        constexpr int      kHitLogMax    = 40;
        constexpr std::size_t kHitBytes = 0x16;
        constexpr int          kMaxPacket = 255;   // one-byte wire length

        // winmm's type-3 hit payload (NEVT_TAKE_DAMAGE):
        // [u64 weapon][u64 ammo][f32 dmg][u8 lethal][u8 head].
#pragma pack(push, 1)
        struct Hit {
            uint64_t weapon;
            uint64_t ammo;
            float    dmg;
            uint8_t  lethal;
            uint8_t  head;
        };
#pragma pack(pop)
        static_assert(sizeof(Hit) == kHitBytes);

        // ---- switch ------------------------------------------------------------
        int g_on = -1;
        uint64_t g_onAt = 0;

        bool SwitchOn(uint64_t now)
        {
            if (g_on < 0 || now - g_onAt >= kSwitchMs) {
                g_onAt = now ? now : 1;
                const int o = engine::flag::Present("t2r-melee-v3.txt") ? 1 : 0;
                if (o != g_on)
                    TO1_LOG("melee v3: %s", o
                        ? "ON (t2r-melee-v3.txt: melee bubbles - one deterministic sim per fight, inputs on the wire, rollback; old melee layers stand down for bubble members)"
                        : "off (melee v2; t2r-melee-v3.txt = on)");
                g_on = o;
            }
            return g_on != 0;
        }

        // ---- owned state -------------------------------------------------------
        Mv3nCtx g_net;
        Mv3nIo  g_io;
        bool    g_init = false;

        Mv3In   g_in{};
        // What io.user carries: the netcore instance and the latest input.
        // The ext's C glue ignores `u` and reaches globals; the offline test
        // binds it to its endpoint. The callbacks here use it where the
        // callback's data lives in this context.
        struct IoContext {
            Mv3nCtx* net;
            Mv3In*   in;
        };
        IoContext g_ioCtx{ &g_net, &g_in };
        uint32_t g_inFrame = 0;
        uint8_t g_prevBtn = 0;

        struct Pend { uint32_t frame; uint8_t a; int16_t move, x; };
        Pend g_pend[kPendN];
        int  g_npend = 0;
        struct Done { uint32_t frame; uint8_t a; int16_t move; };
        Done g_done[kDoneN];
        int  g_ndone = 0;

        uint64_t g_propMs[kMaxPeers] = {};
        uint64_t g_farSince = 0, g_gunSince = 0, g_outSince = 0;
        bool     g_active = false;
        uint64_t g_startMs = 0;
        int      g_hitsIn = 0, g_dropped = 0;
        int16_t  g_hpSent = -1;
        uint64_t g_downWf = 0;
        bool     g_downLogged = false;
        float    g_prevPx[kMaxPeers] = {}, g_prevPy[kMaxPeers] = {}, g_prevPz[kMaxPeers] = {};
        bool     g_havePrevPos[kMaxPeers] = {};
        const char* g_stood[kStoodMax];
        int      g_nstood = 0;
        uint32_t g_mem[kMaxPeers];   // last frame's bubble members (anim / suppression release)
        int      g_nmem = 0;

        // The netcore runs on QPC microseconds (the reference's mv3n_qpc_us):
        // the engine::frame::Ms ms the presentation uses is too coarse for the
        // RTT / frame clock. Both clocks are only used in their own domain;
        // the one bridge is GtcOfFrame() below.
        uint64_t NowUs()
        {
            const double m = engine::frame::Ms();
            return m > 0.0 ? static_cast<uint64_t>(m * 1000.0) : 0ull;
        }
        // engine::frame::Ms ms * 1000 - QPC us. GetTickCount lags up to 15.6 ms, so
        // the largest offset seen is the best estimate (the reference's
        // g_mv3n_gtc_off); re-seeded after 10 s in case the clocks drift.
        int64_t  g_gtcOff = 0;
        uint64_t g_gtcAt = 0;
        void SyncGtc()
        {
            const uint64_t us = NowUs();
            const int64_t d = static_cast<int64_t>(engine::frame::Ms()) * 1000
                - static_cast<int64_t>(us);
            if (!g_gtcAt || d > g_gtcOff || us - g_gtcAt > 10000000)
            {
                g_gtcOff = d;
                g_gtcAt = us;
            }
        }
        // Our peer slot, kNoSlot when we are not a peer (spectator / menu).
        uint8_t SelfSlot()
        {
            const int s = net::session::MySlot();
            return (s < 0 || s >= kMaxPeers) ? static_cast<uint8_t>(MV3_NO_SLOT) : static_cast<uint8_t>(s);
        }

        // ext mv3_net_slot_of_idx: the peer slot of a fighter index (0xff = none)
        uint8_t SlotOfIdx(const Mv3World& w, uint8_t idx)
        {
            return idx < w.n ? w.f[idx].slot : static_cast<uint8_t>(MV3_NO_SLOT);
        }

        uint8_t WsetOf(uint64_t w);   // (defined with the input build below)

        // the attacker's weapon id for the hit we apply: what its puppet holds when
        // that matches the sim's set, else a stand-in of the set (ext mv3g_att_weapon)
        uint64_t AttWeapon(uint32_t att, uint8_t ws)
        {
            if (ws == MV3_WS_FIST) return SID("abby-unarmed");
            uint64_t w = 0;
            if (att < kMaxPeers) w = NetPlayers::BySlot(static_cast<int>(att)).puppetWeapon;
            if (w && w != kNoHandle && WsetOf(w) == ws) return w;
            switch (ws) {
            case MV3_WS_KNIFE:   return SID("knife-survival-mel-player");
            case MV3_WS_1HBLADE: return SID("machete");
            case MV3_WS_2H:      return SID("baseball-bat");
            default:             return SID("lead-pipe");
            }
        }

        bool DoneAlready(uint32_t frame, uint8_t a, int16_t move)
        {
            const int n = g_ndone < kDoneN ? g_ndone : kDoneN;
            for (int i = 0; i < n; ++i)
                if (g_done[i].frame == frame && g_done[i].a == a && g_done[i].move == move) return true;
            return false;
        }
        void DonePush(uint32_t frame, uint8_t a, int16_t move)
        {
            Done& d = g_done[g_ndone++ % kDoneN];
            d.frame = frame; d.a = a; d.move = move;
        }
        void PendHit(const Mv3Ev& e)
        {
            if (DoneAlready(e.frame, e.a, e.move)) return;
            for (int i = 0; i < g_npend; ++i)
                if (g_pend[i].frame == e.frame && g_pend[i].a == e.a && g_pend[i].move == e.move) { g_pend[i].x = e.x; return; }
            if (g_npend >= kPendN) {
                static int nf;
                if (nf++ < 20)
                    TO1_LOG("mv3: pending hit list full - hit of fighter %u at frame %u not queued", e.a, e.frame);
                return;
            }
            int k = g_npend++;
            while (k > 0 && g_pend[k - 1].frame > e.frame) { g_pend[k] = g_pend[k - 1]; --k; }
            g_pend[k] = { e.frame, e.a, e.move, e.x };
        }

        void ApplyHitEv(uint32_t frame, uint8_t a, int16_t move, int16_t x)
        {
            DonePush(frame, a, move);
            const int si = static_cast<int>(SlotOfIdx(g_net.w, a));
            const uint32_t att = si < 0 ? kNoAttacker : static_cast<uint32_t>(si);
            const uint32_t self = SelfSlot();
            const float dmg = static_cast<float>(x) / 10.0f;
            const char* skip = nullptr;
            if (att >= kMaxPeers || att == self) skip = "the attacker fighter has no peer slot";
            else if (!net::match::liveness::Live()) skip = "the match is not running";
            else if (net::match::downed::IsDown() || LocalHp() <= 0.0f) skip = "we are already down / dead";
            else if (!(dmg > 0.0f && dmg < 200.0f)) skip = "damage out of range";
            if (skip) {
                static int ns;
                if (ns++ < kHitLogMax)
                    TO1_LOG("mv3: hit by fighter %u (slot %d) at frame %u, move %d, dmg %.1f NOT applied - %s",
                        a, si, frame, move, static_cast<double>(dmg), skip);
                return;
            }
            const Mv3Fighter* f = a < g_net.w.n ? &g_net.w.f[a] : nullptr;
            const uint8_t ws = f ? f->wset : static_cast<uint8_t>(MV3_WS_FIST);
            const uint64_t wid = AttWeapon(att, ws);
            Hit hit{};
            hit.weapon = wid;
            hit.dmg = dmg;
            const float hp0 = LocalHp();
            (void)hp0;   // logged only
            ApplyHit(att, reinterpret_cast<const uint8_t*>(&hit));
            ++g_hitsIn;
            TO1_LOG("mv3: hit applied - slot %u -> us, move %d, weapon %llx, dmg %.1f, hp %.1f -> %.1f (frame %u, confirmed %u)",
                att, move, static_cast<unsigned long long>(wid), static_cast<double>(dmg),
                static_cast<double>(hp0), static_cast<double>(LocalHp()), frame, g_net.conf);
        }

        void ApplyConfirmed()
        {
            if (!g_npend) return;
            const uint32_t conf = g_net.conf;
            int k = 0;
            for (int i = 0; i < g_npend; ++i) {
                if (g_pend[i].frame <= conf) {
                    if (!DoneAlready(g_pend[i].frame, g_pend[i].a, g_pend[i].move))
                        ApplyHitEv(g_pend[i].frame, g_pend[i].a, g_pend[i].move, g_pend[i].x);
                } else {
                    g_pend[k++] = g_pend[i];
                }
            }
            g_npend = k;
        }

        // ---- input -------------------------------------------------------------
        uint8_t WsetOf(uint64_t w)
        {
            namespace bb = net::match::bloodbuild::core;
            if (!w || w == kNoHandle || w == SID("abby-unarmed")) return MV3_WS_FIST;
            if (bb::IsKnife(w)) return MV3_WS_KNIFE;
            if (bb::IsGun(bb::BaseWeapon(w))) return MV3_WS_FIST;   // a gun in hand: the bash is a fist-set swing
            const int c = bb::MeleeClassOf(bb::BaseWeapon(w));
            switch (c) {
            case bb::k2HBlunt: return MV3_WS_2H;
            case bb::k1HBlade: case bb::kMachete: return MV3_WS_1HBLADE;
            case bb::k1HBlunt: return MV3_WS_1HBLUNT;
            default: return bb::IsKnife(w) ? MV3_WS_KNIFE : MV3_WS_FIST;
            }
        }

        void ReadInput()
        {
            const uint32_t frame = static_cast<uint32_t>(engine::frame::Count());
            if (g_inFrame == frame) return;
            g_inFrame = frame;
            g_prevBtn = g_in.btn;

            Mv3In in{};
            int atk = engine::padinject::Active("melee-attack") || engine::window::KeyDown('F') ? 1 : 0;
            int dodge = engine::padinject::Active("evade") || engine::padinject::Active("dodge") ? 1 : 0;
            in.btn = static_cast<uint8_t>((atk ? MV3_B_ATK : 0) | (dodge ? MV3_B_DODGE : 0));

            // stick: screen frame x+ right / y+ away from the camera, rotated into the body frame
            float x = 0.0f, y = 0.0f;
            x = (engine::window::KeyDown('D') ? 1.0f : 0.0f) - (engine::window::KeyDown('A') ? 1.0f : 0.0f);
            y = (engine::window::KeyDown('W') ? 1.0f : 0.0f) - (engine::window::KeyDown('S') ? 1.0f : 0.0f);
            float ex = 0.0f, ey = 0.0f;
            if (x == 0.0f && y == 0.0f && engine::menu_input::LeftStick(ex, ey)) { x = ex; y = ey; }

            in.wset = WsetOf(engine::backpack_prop::CurrentWeapon());

            const Transform ml = LOCATOR::GET_TRANSFORM(SID("player"));
            if (::engine::math::IsFinite(ml.Position.x) && ::engine::math::IsFinite(ml.Position.y) && ::engine::math::IsFinite(ml.Position.z)) {
                in.px = static_cast<int32_t>(std::lround(ml.Position.x * kMmPerM));
                in.pz = static_cast<int32_t>(std::lround(ml.Position.z * kMmPerM));
                in.py = static_cast<int32_t>(std::lround(ml.Position.y * kMmPerM));
                const float yawRad = ::engine::math::YawFromQuat(&ml.Rotation.x);
                const float yawC = ::engine::math::Clamp(
                    yawRad * ::engine::math::kRadToDeg * 100.0f,           // 1/100 deg
                    -static_cast<float>(kYawLimit), static_cast<float>(kYawLimit));
                in.yaw = static_cast<int16_t>(std::lround(yawC));

                // screen stick -> body frame (ext mv3g_stick_body)
                const float m = ::engine::math::Len2(x, y);
                if (m < kStickDead) { in.sx = 0; in.sy = 0; }
                else {
                    const float mm = ::engine::math::Clamp(m, 0.0f, 1.0f);
                    const float by = static_cast<float>(in.yaw) * 0.01f;
                    float cy = by;
                    float cp[3], cd[3];
                    if (engine::render_camera::Get(cp, cd) && ::engine::math::SqHLength(cd) > kDirEpsSq)
                        cy = std::atan2(cd[0], cd[2]) * ::engine::math::kRadToDeg;
                    const float world = cy + std::atan2(-x, y) * ::engine::math::kRadToDeg;
                    const float r = (world - by) * ::engine::math::kDegToRad;   // relative to the body (+ = toward its left)
                    in.sx = static_cast<int8_t>(std::lround(-std::sin(r) * mm * kStickMax));   // sx+ = right
                    in.sy = static_cast<int8_t>(std::lround(std::cos(r) * mm * kStickMax));
                }
            } else {
                in.px = g_in.px; in.pz = g_in.pz; in.py = g_in.py; in.yaw = g_in.yaw;
                in.sx = g_in.sx; in.sy = g_in.sy;
            }

            const bool can = net::match::liveness::Live() && !net::match::downed::IsDown()
                && !net::anim::paired::Active() && !net::anim::psync::Active()
                && LocalHp() > 0.0f && !GunRaised();
            Mv3InFlags flags{};
            flags.bits.canMelee = can ? 1 : 0;
            const NetPlayer* lp = NetPlayers::Local();
            if (lp && lp->IsSprinting()) flags.bits.sprint = 1;
            in.flags = flags;
            g_in = in;
        }

        // ---- bubble decisions --------------------------------------------------
        bool EnemyInRange(uint32_t slot, float* dOut)
        {
            if (slot >= kMaxPeers || slot == SelfSlot() || !EnemyAlive(static_cast<uint8_t>(slot))) return false;
            const NetPlayer& p = NetPlayers::BySlot(static_cast<int>(slot));
            if (!p.npcSid) return false;
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const Transform t = LOCATOR::GET_TRANSFORM(p.npcSid);
            if (!::engine::math::IsFinite(me.Position.x) || !::engine::math::IsFinite(t.Position.x)) return false;
            if (::engine::math::Abs(t.Position.y - me.Position.y) > kFloorM) return false;   // another floor is no melee
            const float dx = t.Position.x - me.Position.x, dz = t.Position.z - me.Position.z;
            if (dOut) *dOut = ::engine::math::Len2(dx, dz);
            return true;
        }

        void Bubble(uint64_t now)
        {
            const uint32_t self = SelfSlot();
            if (Mv3nActive(&g_net)) {
                const char* why = nullptr;
                if (!net::match::liveness::Live()) why = "the match is not running";
                else if (net::match::downed::IsDown() || LocalHp() <= 0.0f) why = "we are down / dead";
                else if (net::anim::psync::Active() || net::anim::paired::Active()) why = "we are in a paired move / execution";
                if (GunRaised()) { if (!g_gunSince) g_gunSince = now; if (now - g_gunSince >= kGunMs) why = "our gun was raised for 0.5 s"; }
                else g_gunSince = 0;
                if (!why) {
                    bool up = false;
                    float nd = 1e9f;
                    for (uint32_t s = 0; s < kMaxPeers; ++s) {
                        float d = 0.0f;
                        if (!EnemyInRange(s, &d)) continue;
                        up = true;
                        if (d < nd) nd = d;
                    }
                    // the sim's OUT is final: a fighter OUT in the sim whose engine body
                    // still stands = the sim's hp ran apart from the engine's (hp is the
                    // owner's report). A fresh bubble re-reads hp after 0.5 s.
                    bool outUp = false;
                    for (int i = 0; i < g_net.w.n && i < MV3_MAX_F; ++i) {
                        const Mv3Fighter& f = g_net.w.f[i];
                        if (f.slot == MV3_NO_SLOT || f.state != MV3_S_OUT) continue;
                        if (f.slot == self) { if (!net::match::downed::IsDown() && LocalHp() > 0.0f) outUp = true; }
                        else if (EnemyAlive(f.slot)) outUp = true;
                    }
                    if (!outUp) g_outSince = 0;
                    else if (!g_outSince) g_outSince = now;
                    if (!up) why = "no standing enemy left in the bubble (downed / dead / gone)";
                    else if (g_outSince && now - g_outSince >= kOutSyncMs) why = "a fighter is OUT in the sim but stands in the engine for 0.5 s (sim hp out of sync) - a fresh bubble re-reads hp";
                    else if (nd > kKeepR) {
                        if (!g_farSince) g_farSince = now;
                        else if (now - g_farSince >= kFarMs) why = "more than 4 m from every enemy for 1 s";
                    } else g_farSince = 0;
                }
                if (why) {
                    TO1_LOG("mv3: bubble end requested - %s", why);
                    Mv3nEnd(&g_net, why, NowUs());
                    g_farSince = 0;
                    return;
                }
            } else {
                g_farSince = 0;
            }

            if (!g_in.flags.bits.canMelee) return;
            const int edge = (g_in.btn & MV3_B_ATK) && !(g_prevBtn & MV3_B_ATK);
            for (uint32_t s = 0; s < kMaxPeers; ++s) {
                if (s == self || !EnemyInRange(s, nullptr)) continue;
                if (net::anim::psync::BusySlot(static_cast<int>(s))) continue;
                if (Mv3nIdxOf(&g_net.w, s) >= 0) continue;   // already a member
                const uint64_t sw = gameplay::melee_dodge::SwingMs(static_cast<int>(s));
                const bool swing = sw && now - sw <= kSwingMs;
                if (!edge && !swing) continue;
                if (g_propMs[s] && now - g_propMs[s] < kProposeMs) continue;   // no per-frame spam
                g_propMs[s] = now;
                const int r = Mv3nPropose(&g_net, s, NowUs());
                (void)r;   // logged only
                static int np;
                if (np++ < kProposeLogMax)
                    TO1_LOG("mv3: propose bubble with slot %u (%s) -> %s", s,
                        edge ? "our melee press" : "it swings", r ? "started / joined" : "not (yet)");
            }
        }

        void HpReport()
        {
            if (!Mv3nActive(&g_net)) return;
            const float hp = LocalHp();
            if (!(hp >= 0.0f && hp < kHpMax)) return;
            const int16_t hp10 = static_cast<int16_t>(std::lround(hp * kHpScale));
            if (hp10 == g_hpSent) return;
            g_hpSent = hp10;
            Mv3nSetHp(&g_net, hp10);
        }

        void Track(uint64_t now, bool act)
        {
            // member changes: a slot that left gets its engine melee back now
            uint32_t cur[kMaxPeers];
            int nc = 0;
            if (act)
                for (int i = 0; i < g_net.w.n && i < MV3_MAX_F; ++i)
                    if (g_net.w.f[i].slot != MV3_NO_SLOT) cur[nc++] = g_net.w.f[i].slot;
            for (int i = 0; i < g_nmem; ++i) {
                bool still = false;
                for (int j = 0; j < nc; ++j) if (cur[j] == g_mem[i]) { still = true; break; }
                if (!still && act) {
                    SuppressEngineMelee(static_cast<uint8_t>(g_mem[i]), false);
                    TO1_LOG("mv3: slot %u left the bubble", g_mem[i]);
                }
            }
            if (nc) std::memcpy(g_mem, cur, static_cast<size_t>(nc) * sizeof cur[0]);
            g_nmem = nc;

            if (act && !g_active) {
                g_startMs = now; g_hitsIn = 0; g_dropped = 0; g_downLogged = false;
                TO1_LOG("mv3: bubble START at world frame %u - we are fighter %u, our hp %.0f, weapon set %u",
                    g_net.w.frame, g_net.me, static_cast<double>(LocalHp()), g_in.wset);
            }
            if (!act && g_active) {
                g_dropped += g_npend;
                TO1_LOG("mv3: bubble END after %.1f s - %d hit(s) on us applied, %d predicted hit(s) never confirmed (dropped), our hp %.0f%s",
                    (now - g_startMs) / 1000.0, g_hitsIn, g_dropped, static_cast<double>(LocalHp()),
                    net::match::downed::IsDown() ? ", downed" : "");
                g_npend = 0; g_farSince = 0; g_hpSent = -1;
                for (int i = 0; i < g_nmem; ++i)
                    SuppressEngineMelee(static_cast<uint8_t>(g_mem[i]), false);
                g_nmem = 0;
                std::memset(g_havePrevPos, 0, sizeof g_havePrevPos);
            }
            g_active = act;
        }

        // ---- Mv3nIo callbacks --------------------------------------------------
        void IoInput(void* user, Mv3In* out)
        {
            if (out) *out = *static_cast<IoContext*>(user)->in;
        }
        void EventsCtx(Mv3nCtx* c, const Mv3Evbuf* ev, int resim)
        {
            if (!ev) return;
            const int li = Mv3nIdxOf(&c->w, SelfSlot());
            for (int i = 0; i < ev->n && i < MV3_EV_MAX; ++i) {
                const Mv3Ev& e = ev->e[i];
                if (e.type == MV3_E_HIT && li >= 0 && e.b == static_cast<uint8_t>(li)) {
                    PendHit(e);
                } else if (e.type == MV3_E_DOWN && (!g_downLogged || e.frame > g_downWf)) {
                    g_downLogged = true; g_downWf = e.frame;
                    const int s = static_cast<int>(SlotOfIdx(c->w, e.a));
                    (void)s;   // logged only
                    TO1_LOG("mv3: sim DOWN of fighter %u (slot %d%s) at frame %u%s - the engine's downed flow takes it",
                        e.a, s, li >= 0 && e.a == static_cast<uint8_t>(li) ? ", us" : "", e.frame,
                        resim ? " (re-simulated)" : "");
                }
            }
            mv3_fx::Events(ev, resim);
        }
        void IoEvents(void* user, const Mv3Evbuf* ev, int resim)
        {
            EventsCtx(static_cast<IoContext*>(user)->net, ev, resim);
        }
        // The glue keeps its rollback bookkeeping in TU state, so these two only
        // need the instance for nothing beyond identity; they take `user` for the
        // signature and ignore it.
        void IoRolledBack(void* user, uint32_t toFrame) { (void)user; OnRolledBack(toFrame); }
        void IoFrame(void* user, const Mv3World* w) { (void)user; OnFrame(w); }
        int16_t IoHp(void* user)
        {
            (void)user;   // engine hp, not netcore data
            const float hp = LocalHp();
            return (hp >= 0.0f && hp < kHpMax) ? static_cast<int16_t>(std::lround(hp * kHpScale)) : -1;
        }
        int IoTeamOf(void* user, uint32_t slot)
        {
            (void)user;   // engine roster, not netcore data
            return slot < kMaxPeers && NetPlayers::SlotIsFriendly(static_cast<int>(slot)) ? 1 : 0;
        }
        float IoRttMs(void* user, uint32_t slot)
        {
            // Prefer the netcore's own measured RTT, then the engine ping.
            const Mv3nCtx* c = static_cast<IoContext*>(user)->net;
            if (slot < MV3N_SLOTS && c->p[slot].have_d && c->p[slot].rtt_us > 0)
                return static_cast<float>(c->p[slot].rtt_us) / 1000.0f;
            return slot < kMaxPeers ? static_cast<float>(PingMs(static_cast<uint8_t>(slot))) : 0.0f;
        }
        void IoLog(void* user, const char* msg)
        {
            (void)user;   // one log sink
            if (msg) TO1_LOG("%s", msg);
        }
        void IoSend(void* user, uint32_t to, const uint8_t* b, int len)
        {
            (void)user;   // the session owns the route
            NetSend(static_cast<uint8_t>(to), b, len);
        }

        void InitIo()
        {
            std::memset(&g_io, 0, sizeof g_io);
            g_io.user = &g_ioCtx;   // the callbacks' context
            g_io.send = IoSend;
            g_io.input = IoInput;
            g_io.events = IoEvents;
            g_io.rolled_back = IoRolledBack;
            g_io.frame = IoFrame;
            g_io.hp = IoHp;
            g_io.team_of = IoTeamOf;
            g_io.rtt_ms = IoRttMs;
            g_io.log = IoLog;
            Mv3nInit(&g_net, &g_io, SelfSlot());
            g_init = true;
        }

    } // namespace

    bool On() noexcept { return SwitchOn(engine::frame::Ms()); }

    void Tick(uint64_t nowMs)
    {
        if (!On()) {
            if (g_init && Mv3nActive(&g_net)) Mv3nEnd(&g_net, "melee v3 switched off", NowUs());
            if (g_active) Track(nowMs, false);
            return;
        }
        if (!g_init) InitIo();
        SyncGtc();
        ReadInput();
        Bubble(nowMs);
        Mv3nTick(&g_net, NowUs());
        ApplyConfirmed();
        mv3_fx::Tick(nowMs);
        const bool act = Mv3nActive(&g_net) != 0;
        if (act) {
            HpReport();
            // the engine's own melee is suppressed while the bubble runs (lease per member)
            for (int s = 0; s < kMaxPeers; ++s) {
                const uint64_t ent = BodyOf(static_cast<uint8_t>(s));
                if (!ent) continue;
                if (Mv3nIdxOf(&g_net.w, static_cast<uint32_t>(s)) >= 0) {
                    SuppressEngineMelee(static_cast<uint8_t>(s), true);
                    g_havePrevPos[s] = true;
                }
            }
        }
        Track(nowMs, act);
    }

    void Reset()
    {
        if (g_init) Mv3nSessionClear(&g_net);
        g_init = false;
        g_in = Mv3In{};
        g_inFrame = 0; g_prevBtn = 0;
        g_npend = 0; g_ndone = 0;
        std::memset(g_propMs, 0, sizeof g_propMs);
        g_farSince = g_gunSince = g_outSince = 0;
        g_active = false; g_startMs = 0; g_hitsIn = g_dropped = 0; g_hpSent = -1;
        g_downWf = 0; g_downLogged = false;
        std::memset(g_prevPx, 0, sizeof g_prevPx); std::memset(g_prevPy, 0, sizeof g_prevPy);
        std::memset(g_prevPz, 0, sizeof g_prevPz); std::memset(g_havePrevPos, 0, sizeof g_havePrevPos);
        g_nmem = 0;
        g_nstood = 0;
        g_on = -1; g_onAt = 0;
    }

    void Recv(uint8_t from, const uint8_t* buf, uint64_t len)
    {
        if (!On() || !buf || !len) return;
        if (!g_init) InitIo();
        Mv3nRecv(&g_net, from, buf, len, NowUs());
    }

    void Input(melee::mv3::Mv3In* out)
    {
        ReadInput();
        if (out) *out = g_in;
    }

    bool BubbleActive() noexcept { return g_active; }

    bool Owns(uint32_t slot) noexcept
    {
        if (!On() || !g_init || slot >= kMaxPeers) return false;
        return Mv3nIdxOf(&g_net.w, slot) >= 0;
    }

    bool Stand(const char* layer, uint32_t slot) noexcept
    {
        if (!Owns(slot)) return false;
        for (int i = 0; i < g_nstood; ++i)
            if (g_stood[i] == layer) return true;
        if (g_nstood < static_cast<int>(sizeof g_stood / sizeof *g_stood)) g_stood[g_nstood++] = layer;
        TO1_LOG("mv3: '%s' stands down for slot %u (melee bubble member; first time this session)", layer ? layer : "?", slot);
        return true;
    }
    bool StandMe(const char* layer) noexcept { return Stand(layer, SelfSlot()); }
    bool StandBlow(const char* layer, uint32_t att, uint64_t weapon) noexcept
    {
        // a melee blow (not a gun / explosion / thrown item) between bubble members:
        // melee_stagger::IsBlow is the ported mhs_is_blow (thrown items excluded).
        if (att >= kMaxPeers || !gameplay::melee_stagger::IsBlow(weapon)) return false;
        if (!Owns(SelfSlot())) return false;
        return Stand(layer, att);
    }

    // ---- netcore callbacks ---------------------------------------------------
    void OnEvents(const melee::mv3::Mv3Evbuf* ev, int resim)
    {
        EventsCtx(&g_net, ev, resim);
    }

    void OnRolledBack(uint32_t toFrame)
    {
        int k = 0;
        for (int i = 0; i < g_npend; ++i)
            if (g_pend[i].frame <= toFrame) g_pend[k++] = g_pend[i];
        if (k != g_npend) {
            static int nr;
            if (nr++ < 60)
                TO1_LOG("mv3: rollback to frame %u - %d predicted hit(s) on us withdrawn (re-simulated)",
                    toFrame, g_npend - k);
        }
        g_npend = k;
        if (g_downLogged && g_downWf > toFrame) g_downLogged = false;
        mv3_fx::RolledBack(toFrame);
    }

    void OnFrame(const melee::mv3::Mv3World* w)
    {
        if (!w) return;
        for (int i = 0; i < w->n && i < MV3_MAX_F; ++i) {
            const Mv3Fighter& f = w->f[i];
            if (f.slot == MV3_NO_SLOT) continue;
            const uint64_t ent = BodyOf(f.slot);
            if (!ent) continue;
            if (f.state == MV3_S_OUT) continue;
            const int mi = f.state == MV3_S_REACT ? f.react : f.move;
            if (mi >= 0 && mi < MV3_MOVES_N) {
                const Mv3Move& m = MV3_MOVES[mi];
                const float phase = m.dur_f ? static_cast<float>(f.mf) / static_cast<float>(m.dur_f) : 0.0f;
                const int s = static_cast<int>(f.slot);
                float root[3] = { 0, 0, 0 };
                if (s < kMaxPeers && g_havePrevPos[s]) {
                    const float dx = (f.px / kMmPerM) - g_prevPx[s];
                    const float dy = (f.py / kMmPerM) - g_prevPy[s];
                    const float dz = (f.pz / kMmPerM) - g_prevPz[s];
                    const float yaw = static_cast<float>(f.yaw) * 0.01f * ::engine::math::kDegToRad;
                    // world delta -> body frame (forward = +z rotated by yaw)
                    root[0] = dx * std::cos(yaw) - dz * std::sin(yaw);
                    root[1] = dy;
                    root[2] = dx * std::sin(yaw) + dz * std::cos(yaw);
                }
                if (s < kMaxPeers) {
                    g_prevPx[s] = f.px / kMmPerM; g_prevPy[s] = f.py / kMmPerM; g_prevPz[s] = f.pz / kMmPerM;
                    g_havePrevPos[s] = true;
                }
                mv3_anim::ApplySim(ent, m.sid, phase, root);
            }
        }
    }

    uint64_t NetSend(uint8_t dest, const uint8_t* b, int len)
    {
        if (!b || len <= 0) return kNoHandle;
        if (len > kMaxPacket) len = kMaxPacket;
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MV3), b, static_cast<uint8_t>(len), dest);
        return 0;
    }

    // ---- netcore state accessors --------------------------------------------
    bool NetActive() noexcept { return g_init && Mv3nActive(&g_net) != 0; }
    const melee::mv3::Mv3World* World() noexcept { return g_init ? &g_net.w : nullptr; }
    int LocalIdx() noexcept { return g_init ? Mv3nIdxOf(&g_net.w, SelfSlot()) : -1; }
    uint32_t Confirmed() noexcept { return g_init ? g_net.conf : 0u; }
    uint8_t SlotOfIdx(int idx) noexcept { return g_init ? SlotOfIdx(g_net.w, static_cast<uint8_t>(idx < 0 ? 0 : idx)) : static_cast<uint8_t>(MV3_NO_SLOT); }
    uint32_t FrameMs(uint32_t frame) noexcept
    {
        // The world frame on the engine::frame::Ms clock the FX layer compares
        // against (the reference's mv3_net_frame_ms).
        if (!g_init || !Mv3nActive(&g_net) || !g_gtcAt)
            return static_cast<uint32_t>(engine::frame::Ms());
        return static_cast<uint32_t>(
            (static_cast<int64_t>(Mv3nFrameLocalUs(&g_net, frame)) + g_gtcOff) / 1000);
    }

    // ---- native seams --------------------------------------------------------
    uint64_t BodyOf(uint8_t slot) noexcept
    {
        if (slot == MV3_NO_SLOT) return SID("player");
        if (slot >= kMaxPeers) return 0;
        return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
    }
    float LocalHp() noexcept { return engine::local_player::Health(); }
    float PeerHp(uint8_t slot) noexcept
    {
        if (slot >= kMaxPeers) return -1.0f;
        return NetPlayers::BySlot(static_cast<int>(slot)).ledger.lastReportedHp;
    }
    int PingMs(uint8_t slot) noexcept
    {
        if (slot >= kMaxPeers) return 0;
        const int p = NetPlayers::BySlot(static_cast<int>(slot)).PingMs();
        return p < 0 ? 0 : p;
    }
    bool EnemyAlive(uint8_t slot) noexcept
    {
        if (slot >= kMaxPeers) return false;
        if (!net::player_status::PuppetAlive(static_cast<int>(slot))) return false;
        if (net::player_status::PuppetDowned(static_cast<int>(slot))) return false;
        return !NetPlayers::SlotIsFriendly(static_cast<int>(slot));
    }
    bool GunRaised() noexcept { return engine::local_player::IsAiming(); }
    void ApplyHit(uint32_t attSlot, const uint8_t hit[0x16]) noexcept
    {
        // the same receive path the attacker's winmm hit takes
        net::replication::HandleNetEvent(static_cast<uint8_t>(attSlot),
            static_cast<uint8_t>(NEVT_TAKE_DAMAGE), hit, 0x16);
    }
    void SuppressEngineMelee(uint8_t slot, bool on) noexcept
    {
        const uint64_t ent = BodyOf(slot);
        if (ent) mv3_anim::SuppressEngineMelee(ent, on);
    }

} // namespace gameplay::mv3_glue
