// melee_duel_pin.c: the PIN sequence of the MP melee DUEL.
// A duel blow that lands with a wall / low cover behind the victim pushes it INTO
// the surface and starts a PIN; the attacker's next melee presses play SP's wall combo.

#include "gameplay/melee/melee-duel-pin.hpp"
#include "gameplay/melee/melee-duel-pin-core.hpp"

#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/match/net-player.hpp"
#include "net/match/downed-state.hpp"
#include "net/game/net-engine.hpp"
#include "net/game/net-hooks.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/online/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "gameplay/melee/ctxdown.hpp"
#include "gameplay/melee/dcounter.hpp"
#include "gameplay/melee/melee-duel-tl.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/melee/melee-hit-react.hpp"
#include "net/ui/prompt-producer.hpp"
#include "gameplay/melee/motion.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_pin {

    namespace {

        inline bool OffFlag() { return engine::flag::Present("t2r-no-duel-pin.txt"); }

        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        struct PinState {
            bool   active = false;
            uint32_t slot = 0;
            uint64_t startMs = 0;
            uint64_t lastBlowMs = 0;
            int    blows = 0;
            int    set = core::kFist;
            int    surf = 0;
            int    wbroke = 0;
            uint64_t pairEndMs = 0;
            float  wallFrom[3] = {}, wallTo[3] = {};
            float  ap[7] = {};   // the pin's wall frame
            bool   qteOpen = false;
            uint64_t qteOpenMs = 0;
            uint64_t qteEndMs = 0;
            int    qteId = -1, qteShown = -1, qteSlot = -1;   // v5-pinfix3 5: prompt state shown (-1 none, 0 WAIT, 1 PRESS, 2 FAILED)
            bool   qteOk = false;
            uint64_t lastPressMs = 0, prevPressMs = 0;   // anti-mash: a press counts only 250 ms after the previous
            uint64_t dropUntil = 0;                     // the escaped blow's pair is refused for 900 ms
            uint64_t escCoolUntil = 0;
            uint64_t holdAttUntil = 0;
            uint64_t pinRecentUntil = 0;
            uint64_t swingGuardUntil = 0;
            bool   prevPress = false;
            // the wall probe behind the victim (async ray: kick one frame, read later)
            uint64_t wallJob = 0;
            uint32_t wallSlot = 0;
            uint64_t wallH = 0;
            int      wallSet = 0;
            uint64_t wallAt = 0;
        };
        PinState g;
        struct Fin { int ok = 0, pair = -1, slot = -1; uint64_t endMs = 0; float ap[7] = {}; };
        Fin g_fin;

        // ---- the pin row table (mduel_pins.h) -----------------------------------------
        #include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#include "gameplay/melee/ctxdown-rows/mduel_pins.h"
        int g_rowCd[MPN_ROWS_N];
        int g_rowInit = 0;

        int PairOfMove(uint64_t move)
        {
            for (int i = 0; i < ctxdown::Count(); ++i)
                if (SID(ctxdown::At(i).name) == move) return i;
            return -1;
        }
        bool CdPairLoaded(int i)
        {
            if (i < 0 || i >= ctxdown::Count()) return false;
            const auto& p = ctxdown::At(i);
            if (p.nseg <= 0) return false;
            for (int s = 0; s < p.nseg; ++s) {
                if (engine::anim::Len(SID("player"), p.seg[s].att) <= 0.0f) return false;
                if (engine::anim::Len(SID("player"), p.seg[s].vic) <= 0.0f) return false;
            }
            return true;
        }
        void Init()
        {
            if (g_rowInit) return;
            g_rowInit = 1;
            for (size_t i = 0; i < MPN_ROWS_N; ++i)
                g_rowCd[i] = PairOfMove(SID(MPN_ROWS[i].pair));
        }
        // ext mpn_borrow_off / mpn_row_borrowed
        bool BorrowOff() { return engine::flag::Present("t2r-no-pin-borrow.txt"); }
        bool RowBorrowed(int i)
        {
            return MPN_ROWS[i].set != core::kKnife && std::strncmp(MPN_ROWS[i].move, "switchblade-", 12) == 0;
        }
        // ext mpn_rows: the rows of one set / surface / kind (and step for a blow)
        int Rows(int set, int surf, int kind, int step, int* out, int max)
        {
            Init();
            int n = 0;
            for (size_t i = 0; i < MPN_ROWS_N && n < max; ++i)
                if (MPN_ROWS[i].set == set && MPN_ROWS[i].surf == surf && MPN_ROWS[i].kind == kind &&
                    (kind == MPN_ENTER || MPN_ROWS[i].step == step) &&
                    g_rowCd[i] >= 0 && CdPairLoaded(g_rowCd[i]) &&
                    !(RowBorrowed(static_cast<int>(i)) && BorrowOff()))
                    out[n++] = static_cast<int>(i);
            return n;
        }
        // ext mpn_max_step
        int MaxStep(int set, int surf)
        {
            int m = 0;
            for (int s = 1; s <= 4; ++s) {
                int r[1];
                if (Rows(set, surf, MPN_BLOW, s, r, 1)) m = s;
                else break;
            }
            return m;
        }
        // ext mpn_row_step: the blows cycle the set's combo steps
        int RowStep(int k)
        {
            int ms = MaxStep(g.set, g.surf);
            if (ms > core::kMaxBlows - 1) ms = core::kMaxBlows - 1;
            return ms < 1 ? 0 : (k - 1) % ms + 1;
        }

        // ext mpn_weapon: the pin's weapon (fists while ours is broken)
        uint64_t Weapon()
        {
            if (g.wbroke) return SID("abby-unarmed");
            const uint64_t w = engine::backpack_prop::CurrentWeapon();
            return (!w || w == ~0ULL) ? SID("abby-unarmed") : w;
        }
        // ext mpn_dmg: one blow of the pinner's class (the 2013 melee table)
        float Dmg(int k)
        {
            (void)k;
            return 20.0f;
        }

        // ext mpn_play: start the pair `row` of the pin on slot s (ap = the pin's wall frame)
        bool Play(int row, int s, uint64_t h, const float* ap, const char* tag)
        {
            const int cd = g_rowCd[row];
            if (cd < 0 || gameplay::ctxdown::At(cd).nseg <= 0) return false;
            const uint64_t w = Weapon(), mel = w == SID("abby-unarmed") ? 0 : w;
            const float vlDur = engine::anim::Len(static_cast<StringId64>(h), gameplay::ctxdown::At(cd).seg[0].vic);
            float endS = vlDur > 0.3f ? vlDur - 0.15f : 1.2f;
            if (endS > 1.5f) endS = 1.5f;
            if (endS < 0.7f) endS = 0.7f;
            if (net::anim::psync::Role() == 2) { TO1_LOG("mpn: %s refused: we are the victim half of a running pair", tag); return false; }
            DC::Call<"cancel-melee-action">(SID("player"));
            if (!net::anim::psync::Start(net::anim::psync::kCtxdown, static_cast<uint32_t>(s),
                    gameplay::ctxdown::At(cd).seg[0].att, gameplay::ctxdown::At(cd).seg[0].vic,
                    ap, endS, 0, 0xff, mel, SID(gameplay::ctxdown::At(cd).name))) {
                TO1_LOG("mpn: psync refused %s", tag);
                return false;
            }
            g.pairEndMs = ClockMs() + static_cast<uint64_t>(endS * 1000.0f);
            std::memcpy(g.ap, ap, sizeof g.ap);
            TO1_LOG("mpn: %s: pair %s = %s on us + %s on slot %d, hand-off %.2f s", tag,
                gameplay::ctxdown::At(cd).name, gameplay::ctxdown::At(cd).seg[0].att,
                gameplay::ctxdown::At(cd).seg[0].vic, s, static_cast<double>(endS));
            return true;
        }

        // ext mpn_deliver: blow k through the normal hit path
        void Deliver(int s, int k, const char* why)
        {
            if (s < 0 || s >= kMaxPeers) return;
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (!p.npcSid) return;
            const uintptr_t vic = static_cast<uintptr_t>(DcManager::LookupObject(p.npcSid));
            const uintptr_t att = NetPlayers::LocalPtr();
            if (!vic) return;
            const float dmg = Dmg(k);
            net::hooks::PuppetTeleportScope allow;
            net::engine::FireAttack(vic, att, Weapon(), 0, dmg, false);
            TO1_LOG("mpn: blow %d dealt %.0f to slot %d (%s)", k + 1, static_cast<double>(dmg), s, why);
        }

        // ---- the victim's swing replica on the pinner's puppet (ext mpn_vic_swing) -----
        // ps39: the last pair's attacker half is kept under the replica, then let go.
        struct Out39 { uint32_t uid = 0; int slot = -1; uint64_t at = 0; } g_out39;
        // mpn_byst_replica: the windup replica a bystander runs on the pinner's puppet
        struct BystRep { uint64_t t = 0; int win = 0, row = 0; } g_bystRep[kMaxPeers];
        bool g_bystCall = false;   // mpn_vic_swing: this call is a bystander's copy

        bool BystOff()
        {
            static int v = -1;
            static uint64_t at = 0;
            const uint64_t n = ClockMs();
            if (v < 0 || n - at > 2000) {
                at = n;
                const int o = engine::flag::Present("t2r-no-pin-byst-windup.txt") ? 1 : 0;
                if (o != v) TO1_LOG("pin: bystander windup %s", o
                    ? "OFF (t2r-no-pin-byst-windup.txt): bystanders get the pair STARTs only"
                    : "ON - the pin blow's windup also goes to the other peers (MDPO_BYST), longer entry blend on the pin pair half");
                v = o;
            }
            return v != 0;
        }

        void Out39Tick()
        {
            if (!g_out39.at || engine::frame::Count() < g_out39.at) return;
            g_out39.at = 0;
            const auto& ps = net::anim::paired::Get();
            if (ps.role == 2 && ps.uid == g_out39.uid && ps.att == g_out39.slot)
                net::anim::paired::AttOut((net::anim::paired::Ms() - ps.t0Ms) / 1000.0);
        }

        uint64_t SwingClip(const MpnRowT* r, uint64_t mv)
        {
            // the move record's clip when the engine has one, else the row's SP clip name
            (void)mv;
            return r && r->swing && r->swing[0] ? SID(r->swing) : 0;
        }

        void VicSwing(uint32_t slot, const MpnRowT* r, int win, uint64_t sentClip)
        {
            const uint64_t ent = melee_duel_parry::PuppetHandle(static_cast<int>(slot));
            const uint64_t clip = sentClip ? sentClip : SwingClip(r, r && r->move[0] ? SID(r->move) : 0);
            if (!ent || !clip || NetPlayers::BySlot(static_cast<int>(slot)).dead) {
                TO1_LOG("mpn: swing %s on slot %u's puppet: %s", r ? r->move : "?", slot,
                    !clip ? "no clip for the move here" : "no puppet");
                return;
            }
            const auto& ps = net::anim::paired::Get();
            int overHalf = 0;
            if (ps.role == 2 && ps.att == static_cast<int>(slot) && ps.entAtt == ent) {
                // the last pair's attacker half is kept under the replica for the longer
                // crossfade + 1 tick (ps45/ps39)
                overHalf = 1;
                const int defer = static_cast<int>(0.30f * 60.0f) + 1;
                g_out39.uid = ps.uid; g_out39.slot = static_cast<int>(slot);
                g_out39.at = engine::frame::Count() + static_cast<uint64_t>(defer);
                TO1_LOG("mpn: swing on slot %u's puppet: the last pair's attacker half is kept under it for %d ticks", slot, defer);
            }
            const char* clipName = r && r->swing && r->swing[0] ? r->swing : nullptr;
            const float dur = clipName ? engine::anim::Len(SID("player"), clipName) : 0.0f;
            if (!(dur > 0.2f)) {
                TO1_LOG("mpn: swing %s: clip %llx not loaded here", r ? r->move : "?",
                    static_cast<unsigned long long>(clip));
                return;
            }
            const int ping = NetPlayers::BySlot(static_cast<int>(slot)).PingMs();
            const float age = ping > 0 ? static_cast<float>(ping) * 0.5f : 40.0f;
            const float sp = r && r->tc_ms > 0 && win > 0 ? static_cast<float>(r->tc_ms) / static_cast<float>(win) : 1.0f;
            float ph = age * sp / 1000.0f / dur;
            if (ph > 0.5f) ph = 0.5f;
            const bool full = gameplay::melee_duel_tl::Partner(slot);
            if (full) ph = 0.0f;
            const float bl = (overHalf || g_bystCall) ? 0.30f : full ? 0.18f : 0.12f;   // PS45_PIN_SW_BLEND
            const uint64_t res = engine::anim::AnimateFromSid(static_cast<StringId64>(ent),
                static_cast<StringId64>(clip), bl, ph);
            for (int l = 0; l < 4; ++l)
                gameplay::motion::MoRateDc(ent, sp);   // per-layer rate of the replica
            TO1_LOG("mpn: swing %s on slot %u's puppet (clip %llx at phase %.2f, speed x%.2f) -> %llx",
                r ? r->move : "?", slot, static_cast<unsigned long long>(clip),
                static_cast<double>(ph), static_cast<double>(sp), static_cast<unsigned long long>(res));
        }

        // ext mpn_end
        void End(const char* why, int notify)
        {
            if (!g.active) return;
            TO1_LOG("mpn: pin END (%s) after %d blow(s) on slot %u", why, g.blows, g.slot);
            g.active = false;
            g.qteOpen = false;
            g.qteOpenMs = g.qteEndMs = 0;
            g.pinRecentUntil = ClockMs() + 6000;
            g_fin.endMs = ClockMs();
            g.slot = 0;
            (void)notify;
        }

        // ---- the weapon put away for the pin (ext mpn_stow_weapon / mpn_stow_tick) ----
        struct Stow { uint64_t w = 0, endMs = 0, at = 0; int pend = 0, tries = 0; } g_stow;

        void StowWeapon(int set, int uset)
        {
            if (uset == set) return;
            const uint64_t held = DC::Call<"get-player-weapon-id">();
            const uint64_t cw = engine::backpack_prop::CurrentWeapon();
            const uint64_t w = held && held != ~0ULL ? held : (cw && cw != ~0ULL ? cw : 0);
            PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
            if (w) { g_stow.w = w; g_stow.pend = 1; g_stow.tries = 0; g_stow.endMs = 0; g_stow.at = ClockMs(); }
            TO1_LOG("mpn: pin with a melee weapon (%llx, set %d): put away instantly - the pin runs on the %s set, drawn back after it",
                static_cast<unsigned long long>(w), set, uset == core::kKnife ? "knife" : "fist");
        }

        // every frame: the stowed weapon stays away while the pin runs, back after it
        void StowTick(uint64_t now)
        {
            if (!g_stow.pend || !g_stow.w) return;
            if (g.active) {
                const uint64_t held = DC::Call<"get-player-weapon-id">();
                if (held == g_stow.w && g_stow.tries < 3) {
                    PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
                    g_stow.tries++;
                }
                return;
            }
            if (!g_stow.endMs) g_stow.endMs = now;
            if (net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f) {
                g_stow.pend = 0;
                return;
            }
            if (net::anim::paired::Active() && now - g_stow.endMs < 8000) return;   // the takedown plays first
            const uint64_t w = g_stow.w;
            g_stow.pend = 0;
            PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(w);
            TO1_LOG("mpn: pin over: stowed weapon %llx drawn back", static_cast<unsigned long long>(w));
        }

        // ---- the finisher hand-off (ext mpn_fin_*) -------------------------------------
        // The pin's last blow is the surface's own takedown. The ext re-plays the ctxdown
        // plan the pin started from; natively the takedown is picked fresh over the same
        // surface frame and started through ctxdown::Start.
        bool MyLoc8(float o8[8]);

        int PickTakedown(int slot, uint64_t vh, uint64_t apIn, float ap[7], int surf)
        {
            // a loaded wall / low-cover takedown row of our style that fits the bodies
            const int kind = surf == MPN_WALL ? 1 : 2;
            const uint64_t h = vh;
            float vl[8], me[8];
            if (!h || !MyLoc8(me)) return -1;
            const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
            if (!std::isfinite(vt.Position.x)) return -1;
            vl[0] = vt.Position.x; vl[1] = vt.Position.y; vl[2] = vt.Position.z; vl[3] = 1.0f;
            vl[4] = vt.Rotation.x; vl[5] = vt.Rotation.y; vl[6] = vt.Rotation.z; vl[7] = vt.Rotation.w;
            const float V[3] = { vl[0], vl[1], vl[2] };
            (void)apIn;
            int best = -1; float bsc = 1e9f;
            for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
                const auto& r = gameplay::ctxdown::At(i);
                if (r.kind != kind) continue;
                if (r.nseg <= 0 || engine::anim::Len(SID("player"), r.seg[0].att) <= 0.0f) continue;
                const auto sp = gameplay::ctxdown::SpotsAt(i, h, g.ap, V, me, 0.0f);
                if (!sp.ok || sp.mv > 1.2f || sp.da > 1.4f) continue;
                const float sc = sp.mv + 0.5f * sp.da;
                if (sc < bsc) { bsc = sc; best = i; }
            }
            if (best >= 0) std::memcpy(ap, g.ap, sizeof g.ap);
            (void)slot;
            return best;
        }

        void FinSave()
        {
            g_fin.ok = g.active;
            g_fin.slot = static_cast<int>(g.slot);
            g_fin.endMs = 0;
            std::memcpy(g_fin.ap, g.ap, sizeof g_fin.ap);
        }

        void FinisherHook(int slot, uint64_t vh, const char* why)
        {
            int ok = 0;
            if (g.active) {
                if (net::anim::psync::Active()) net::anim::psync::Abort("pin finisher", true, net::anim::psync::kAbNone);
                float ap[7];
                const int row = PickTakedown(slot, vh, 0, ap, g.surf);
                if (row >= 0) {
                    float vl[8], me[8];
                    vl[0] = vl[1] = vl[2] = 0.0f;
                    const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(vh));
                    if (std::isfinite(vt.Position.x)) { vl[0] = vt.Position.x; vl[1] = vt.Position.y; vl[2] = vt.Position.z; }
                    MyLoc8(me);
                    const float pv[3] = { vl[0], vl[1], vl[2] }, ml[3] = { me[0], me[1], me[2] };
                    ok = gameplay::ctxdown::Start(slot, gameplay::ctxdown::At(row).name, ap, pv, ml, 0) >= 0;
                }
            }
            if (!ok) Deliver(slot, g.blows - 1, "pin finisher refused - plain down hit");
            TO1_LOG("mpn: pin final blow on slot %d (%s): %s", slot, why,
                ok ? "the surface takedown started (ctxdown)" : "takedown refused - plain down hit");
            if (ok) return;
            End("lethal blow", 1);
        }

        bool MyLoc8(float o8[8])
        {
            const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
            if (!std::isfinite(t.Position.x)) return false;
            o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
            o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
            return true;
        }

    } // namespace

    bool Off() noexcept { return OffFlag(); }

    bool Active() noexcept { return g.active && !Off(); }

    uint64_t RingAt() noexcept
    {
        // ext mpn_ring_at_f: the prompt's ring starts ring+grace before the contact
        const uint64_t span = static_cast<uint64_t>(core::RingMs(false)) + static_cast<uint64_t>(core::kGraceMs);
        const uint64_t r = g.qteEndMs > span ? g.qteEndMs - span : 0;
        return r < g.qteOpenMs ? g.qteOpenMs : r;
    }

    bool PressEdge()
    {
        // ext mpn_press_edge: a fresh E / interact press
        const bool e = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("interact")) || engine::window::KeyDown('E');
        const bool edge = e && !g.prevPress;
        g.prevPress = e;
        return edge;
    }

    void Tick()
    {
        const uint64_t now = ClockMs();
        const bool pe = PressEdge();   // this frame's press edge (tracked outside the window too)
        if (pe) { g.prevPressMs = g.lastPressMs; g.lastPressMs = now; }
        Out39Tick();   // ps39: let go of the last pair's attacker half under the replica
        // the wall probe behind the victim: read the answer of an earlier frame
        if (g.wallJob) {
            const float t = engine::raycast::RayT(g.wallJob);
            g.wallJob = 0;
            const bool wall = t >= 0.0f && t < 1.0f;
            if (wall && !g.active) {
                // a wall / low cover behind the victim: the pin starts
                g.active = true;
                g.slot = g.wallSlot;
                g.startMs = now;
                g.lastBlowMs = now;
                g.blows = 1;
                g.set = g.wallSet;
                g.surf = MPN_WALL;
                g.qteOpen = true;
                g.qteOpenMs = now;
                g.qteEndMs = now + static_cast<uint64_t>(core::WinMs(false));
                g.pinRecentUntil = now + 2000;
                TO1_LOG("mpn: pin started slot%u set=%d (wall behind: ray t %.2f, %llu ms after the blow)", g.slot, g.set, static_cast<double>(t),
                    static_cast<unsigned long long>(now - g.wallAt));
                // the push into the surface: the first loaded ENTER row of the set, on
                // the wall frame (the hit point, facing out toward the victim).
                int en[8];
                const int n = Rows(g.set, g.surf, MPN_ENTER, 0, en, 8);
                if (n > 0) {
                    const float hx = g.wallFrom[0] + (g.wallTo[0] - g.wallFrom[0]) * t;
                    const float hz = g.wallFrom[2] + (g.wallTo[2] - g.wallFrom[2]) * t;
                    const float dx = g.wallTo[0] - g.wallFrom[0], dz = g.wallTo[2] - g.wallFrom[2];
                    const float dl = engine::math::HDistance(dx, dz);
                    const float yaw = dl > 0.01f ? std::atan2(-dx / dl, -dz / dl) : 0.0f;
                    float ap[7] = { hx, g.wallFrom[1], hz, 0.0f,
                                    std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
                    const uint64_t h = NetPlayers::BySlot(static_cast<int>(g.slot)).npcSid;
                    // the ext's push row pick: every ENTER row is solved on the wall frame and
                    // the one whose authored spots fit both bodies best wins (the hint row first).
                    float vl8[8], me8[8];
                    if (!melee_duel_parry::PuppetLocator(h, vl8))
                        vl8[0] = g.wallFrom[0], vl8[1] = g.wallFrom[1], vl8[2] = g.wallFrom[2], vl8[3] = 1.0f,
                        vl8[4] = vl8[5] = vl8[6] = 0.0f, vl8[7] = 1.0f;
                    int best = en[0];
                    float bestScore = 1e9f;
                    if (MyLoc8(me8)) {
                        const float vd = std::sqrt((vl8[0] - me8[0]) * (vl8[0] - me8[0]) + (vl8[2] - me8[2]) * (vl8[2] - me8[2]));
                        for (int i = 0; i < n; ++i) {
                            float tryAp[7], da = 0.0f, sa[3];
                            if (!melee_duel_parry::CdAnchorAt(en[i], h, vl8, me8, 0.0f, tryAp, &da, sa)) continue;
                            if (da > core::kAttMax) continue;
                            const float auth = melee_duel_parry::MduAuthDist(en[i], h);
                            const float score = da + std::fabs(auth - vd);
                            if (score < bestScore) {
                                bestScore = score; best = en[i];
                                for (int k = 0; k < 7; ++k) ap[k] = tryAp[k];
                            }
                        }
                        TO1_LOG("mpn: push row %s (best of %d ENTER rows, score %.2f)", MPN_ROWS[best].name, n, static_cast<double>(bestScore));
                    }
                    if (!Play(best, static_cast<int>(g.slot), h, ap, "PUSH"))
                        End("the push pair was refused", 1);
                } else {
                    End("no push rows for this set", 1);
                }
            } else if (!wall) {
                TO1_LOG("mpn: no pin - no wall behind slot %u (ray t %.2f)", g.wallSlot, static_cast<double>(t));
            }
        }
        if (!g.active) return;
        // QTE window expires
        if (g.qteOpen && now >= g.qteEndMs) {
            g.qteOpen = false;
            g.qteOpenMs = 0;
            g.qteEndMs = 0;
        }
        // the prompt: WAIT from the blow's START, PRESS at the window start
        if (g.qteOpen) {
            const int want = now < RingAt() ? 0 : 1;
            if (want != g.qteShown) {
                g.qteShown = want;
                TO1_LOG("mpn: QTE %d %s (ring at %llu ms, window ends %llu ms)", g.qteId,
                    want ? "PRESS - Escape!" : "WAIT - the ring fills toward the press",
                    static_cast<unsigned long long>(RingAt()), static_cast<unsigned long long>(g.qteEndMs));
                // the prompt's own cues: select when PRESS appears, error on a failed press
                if (want == 1)
                    melee_duel_parry::EsfxPlay("sfx-select", SID("player"), nullptr);
            }
        }
        // a press during the QTE: inside the window = escape, before it = FAILED for this blow
        if (g.qteOpen && pe) {
            if (g.prevPressMs && now - g.prevPressMs < 250) {   // MPN_LOCK_MS: mash
                TO1_LOG("mpn: QTE press %llu ms after the previous one (< 250) ignored - mash, one more press escapes",
                    static_cast<unsigned long long>(now - g.prevPressMs));
            } else if (core::PressValid(now, g.qteOpenMs, g.qteEndMs)) { g.qteOk = true; QtePress(now); }
            else {
                g.qteShown = 2;   // Too early: the prompt stays failed for the rest of the blow
                melee_duel_parry::EsfxPlay("sfx-menu-error", SID("player"), nullptr);
                EarlyPress(now);
            }
        }
        // cooldowns expire
        if (now >= g.escCoolUntil) g.escCoolUntil = 0;
        if (now >= g.holdAttUntil) g.holdAttUntil = 0;
        if (now >= g.pinRecentUntil) g.pinRecentUntil = 0;
        if (now >= g.swingGuardUntil) g.swingGuardUntil = 0;
        // the prompt owner: the real pin QTE state (overrides the exchange-window feed)
        if (g.qteOpen || g.qteEndMs)
            net::ui::prompt_producer::NotePin(g.qteSlot, g.qteOpen, g.qteOpenMs, g.qteEndMs,
                                              RingAt(), pe, false);
        // pin ends after a bounded window
        if (now - g.startMs > 10000) {
            g.active = false;
            g.slot = 0;
        }
    }

    void Reset()
    {
        g = PinState{};
    }

    bool Contact(uint64_t now, int set, int slot, uint64_t h,
                 const float* vl, const float* me)
    {
        if (Off() || slot >= kMaxPeers || !h)
            return false;
        if (g.active)
            return g.slot == static_cast<uint32_t>(slot);
        if (!vl || !me)
            return false;
        if (now < g.escCoolUntil)
            return false;   // escaped a pin recently: no re-pin
        if (gameplay::melee_hit_react::ReactionActive())
            return false;   // our own hit reaction runs (a simultaneous trade): plain blow
        // The victim must be in front of us and within reach.
        const float dx = vl[0] - me[0], dz = vl[2] - me[2];
        const float d = std::sqrt(dx * dx + dz * dz);
        if (d > core::kAttMax + 1.4f || std::fabs(vl[1] - me[1]) > 1.3f)
            return false;
        // Kick the wall probe behind the victim (away from us) - read on a later frame.
        const float ux = d > 0.01f ? dx / d : 0.0f, uz = d > 0.01f ? dz / d : 1.0f;
        const Vector3 from{ vl[0], vl[1] + 0.9f, vl[2] };
        const Vector3 to  { vl[0] + ux * 1.1f, vl[1] + 0.9f, vl[2] + uz * 1.1f };
        g.wallFrom[0] = from.x; g.wallFrom[1] = from.y; g.wallFrom[2] = from.z;
        g.wallTo[0] = to.x; g.wallTo[1] = to.y; g.wallTo[2] = to.z;
        g.wallJob = engine::raycast::KickWorldRay(from, to, engine::raycast::kMaskStaticWorld, h);
        g.wallSlot = static_cast<uint32_t>(slot);
        g.wallH = h;
        g.wallSet = set;
        g.wallAt = now;
        if (!g.wallJob)
            TO1_LOG("mpn: pin wall probe not kicked for slot %d", slot);
        return false;   // the pin starts when the ray answers
    }

    int Predict(int set, int slot, uint64_t h, float swD)
    {
        // ext mpn_predict: hint row for this swing's contact - the ctxdown pin row of the
        // weapon set whose authored wall distance fits the victim's distance best.
        (void)slot; (void)h;
        int best = -1;
        float bd = 1e9f;
        for (int i = 0; i < ctxdown::Count(); ++i) {
            const auto& p = ctxdown::At(i);
            if (!core::PairIsPinName(p.name)) continue;
            const float err = std::fabs(p.dmax - swD) + (p.style == set - 1 ? 0.0f : 0.5f);
            if (err < bd) { bd = err; best = i; }
        }
        return best;
    }

    int HintCd(int row1)
    {
        // ext mpn_hint_cd: the -hit pair of the ENTER row the SWING hinted (row1 = MPN row + 1)
        Init();
        const int r = row1 - 1;
        return r >= 0 && r < static_cast<int>(MPN_ROWS_N) && MPN_ROWS[r].kind == MPN_ENTER ? g_rowCd[r] : -1;
    }

    void BlowContact(uint64_t now)
    {
        if (!g.active) return;
        g.lastBlowMs = now;
        g.blows++;
        Deliver(static_cast<int>(g.slot), g.blows - 1, "QTE missed");
        if (g.blows > core::kMaxBlows) {
            End("max blows", 1);
        }
    }

    int FinisherRestore(int slot)
    {
        // ext mpn_fin_restore: for 3 s after a pin on this slot ends, the pin's saved
        // frame stands in for the takedown scan (which drops its plans while a pair runs).
        if (!g_fin.ok || g_fin.slot != slot || !g_fin.endMs || ClockMs() - g_fin.endMs > 3000) return 0;
        const uint64_t vh = NetPlayers::BySlot(slot).npcSid;
        if (!vh) return 0;
        float ap[7];
        const int row = PickTakedown(slot, vh, 0, ap, g.surf);
        return row >= 0 ? 1 : 0;
    }

    int DownTakeover(int slot)
    {
        // ext mpn_down_takeover: a down hit on the pinned victim while our pin pair
        // still plays - the pin gives way to its surface takedown.
        if (!g.active || static_cast<int>(g.slot) != slot) return 0;
        const uint64_t vh = NetPlayers::BySlot(slot).npcSid;
        FinisherHook(slot, vh, "a down hit landed during the pin");
        End("lethal blow", 1);
        return 1;
    }

    bool ContactWindow(uint32_t slot)
    {
        return g.active && g.slot == slot;
    }

    void HoldAtt()
    {
        g.holdAttUntil = ClockMs() + 1000;
    }

    bool HoldAttOn() noexcept
    {
        return g.holdAttUntil != 0 && ClockMs() < g.holdAttUntil;
    }

    bool PinRecent() noexcept
    {
        return g.pinRecentUntil != 0 && ClockMs() < g.pinRecentUntil;
    }

    void Recv(uint32_t slot, const uint8_t* buf, uint64_t len)
    {
        if (!buf || len < 2 || slot >= kMaxPeers)
            return;
        // MSG_MEX family 5: MDPO_BLOW(8), MDPO_ESC(9), MDPO_END(10), MDPO_BYST(7)
        const uint8_t op = buf[1];
        switch (op) {
        case core::kOpBlow: {   // attacker -> victim: {id, win lo, win hi}
            const uint64_t now = ClockMs();
            if (g.active && g.slot == slot) { BlowContact(now); break; }   // we are the pinner
            if (len < 7) break;
            const int win = buf[5] | (buf[6] << 8);
            g.qteOpen = true;
            g.qteOpenMs = now;
            g.qteEndMs = now + static_cast<uint64_t>(win) + static_cast<uint64_t>(core::kGraceMs);
            g.qteId = buf[4];
            g.qteSlot = static_cast<int>(slot);
            g.qteOk = false;
            g.qteShown = -1;   // no QTE starts burnt (v5-pinfix3)
            TO1_LOG("mpn: pin blow %d on us by slot %u: QTE open, window %d ms (+grace)", g.qteId, slot, win);
            break;
        }
        case core::kOpEsc:    // victim -> attacker: escape press
            if (g.qteOpen) {
                g.qteOpen = false;
                g.escCoolUntil = ClockMs() + static_cast<uint64_t>(core::kEscCoolMs);
            }
            break;
        case core::kOpEnd:    // pin ended
            g.active = false;
            g.qteOpen = false;
            g.qteOpenMs = 0;
            g.qteEndMs = 0;
            g.qteOk = false;
            g.dropUntil = 0;
            break;
        case core::kOpByst: {   // MDPO_BYST: slot's pin blow windup as a bystander sees it
            // {5, 7, uid lo, uid hi} + [win lo, win hi, row, ?] + [u64 clip]
            if (len < 8 || Off() || BystOff() || slot == static_cast<uint32_t>(net::session::MySlot())) break;
            const uint64_t now = ClockMs();
            if ((g.active && g.slot == static_cast<int>(slot))
                || (net::anim::paired::Active() && net::anim::paired::Get().role == 2
                    && net::anim::paired::Get().att == static_cast<int>(slot))
                || (g.active && static_cast<int>(slot) == g.slot && g.qteEndMs && now <= g.qteEndMs + 400)) break;   // we are its pin's victim / pinner
            const int win = buf[5] | (buf[6] << 8);
            if (buf[7] >= static_cast<int>(MPN_ROWS_N) || win < 100 || win > 1500) break;
            uint64_t sc = 0;
            if (len >= 16) std::memcpy(&sc, buf + 8, 8);
            g_bystCall = true;
            VicSwing(slot, &MPN_ROWS[buf[7]], win, sc);
            g_bystCall = false;
            g_bystRep[slot] = { now, win, buf[7] };
            TO1_LOG("mpn: PIN windup of slot %u seen as a bystander: %s swing on its puppet, crossfade 0.30 s over the held pair half (MDPO_BYST)", slot, MPN_ROWS[buf[7]].move);
            break;
        }
        default:
            break;
        }
    }

    int VicGate(uint32_t slot, int pr)
    {
        // ext mpn_vic_gate: victim-side gate for accepting a pin blow.
        if (slot >= kMaxPeers) return 0;
        if (pr < 0 || pr >= ctxdown::Count()) return 0;
        if (!core::PairIsPinName(ctxdown::At(pr).name)) return 0;   // a pin row, not a parry
        if (Off()) return 0;
        return 1;
    }

    int NoteHit(uint32_t slot, uint64_t w, float dmg)
    {
        // ext mpn_note_hit: 1 = drop the blow (the pin takes it).
        const uint64_t now = ClockMs();
        // we escaped this blow: its pair is refused for 900 ms (ext vq_drop_until)
        if (g.qteOk && g.dropUntil && now < g.dropUntil && static_cast<int>(slot) == g.qteSlot)
            return 1;
        if (!g.active || g.slot != slot || !(dmg > 0.0f)) return 0;
        TO1_LOG("mpn: pin blow took the hit (weapon %llx, dmg %.0f)",
            static_cast<unsigned long long>(w), static_cast<double>(dmg));
        BlowContact(now);
        return 1;
    }

    int CamRole(int* slot)
    {
        if (!g.active) return 0;
        if (slot) *slot = g.slot;
        return 1; // pin camera role
    }

    bool VicHeld() { return g.active; }

    bool QteOpen() noexcept { return g.qteOpen; }

    bool PinnedAt(uint64_t& at) noexcept
    {
        if (!g.active) return false;
        at = g.startMs;
        return true;
    }

    bool BystPair(uint64_t move) noexcept
    {
        // ext mpn_byst_pair: a wall / low-cover pin blow pair (mp-*-wall-attack-* /
        // mp-*-cover-attack-*) that a bystander watches
        if (BystOff()) return false;
        const int cd = melee_duel_parry::CdPairOfMove(move);
        if (cd < 0) return false;
        const char* n = melee_duel_parry::CdName(cd);
        if (!n || std::strncmp(n, "mp-", 3) != 0) return false;
        return std::strstr(n, "wall-attack") != nullptr || std::strstr(n, "cover-attack") != nullptr;
    }

    bool BystReplica(int slot) noexcept
    {
        // ext mpn_byst_replica: the windup replica runs on that attacker's puppet
        // from the arrival to about the window's end + 0.5 s
        if (slot < 0 || slot >= kMaxPeers || BystOff() || !g_bystRep[slot].t) return false;
        const uint64_t now = ClockMs();
        return now >= g_bystRep[slot].t
            && now - g_bystRep[slot].t <= static_cast<uint64_t>(g_bystRep[slot].win) + 500;
    }

    void EarlyPress(uint64_t now)
    {
        // A press before the ring prompt opens burns that QTE (anti-mash, ext v5-pinfix3 5).
        if (g.qteOpen && core::PressBurns(now, RingAt())) {
            g.qteOpen = false;
            TO1_LOG("mpn: press too early - QTE burnt");
        }
    }

    void QtePress(uint64_t now)
    {
        // Victim's escape press during the QTE window.
        if (!g.qteOpen) return;
        if (!core::PressValid(now, g.qteOpenMs, g.qteEndMs)) return;
        // Valid escape: cut the pair, tell the attacker (kOpEsc), drop damage.
        const uint64_t rel = now > g.qteOpenMs ? now - g.qteOpenMs : 0;
        uint8_t body[8] = { 5, core::kOpEsc, 0, 0, 0, 0, 0, 0 };
        core::PackEsc(body + 4, 0, static_cast<uint16_t>(rel > 0xffff ? 0xffff : rel));
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX), body, 8,
                                   static_cast<uint8_t>(g.slot));
        g.qteOpen = false;
        g.qteOpenMs = 0;
        g.qteEndMs = 0;   // a valid escape: no "Too late" linger
        g.dropUntil = now + 900;   // the escaped blow's pair is refused (ext vq_drop_until)
        g.escCoolUntil = now + static_cast<uint64_t>(core::kEscCoolMs);
        // the counter that follows a pin escape is a pin escape (its own damage)
        gameplay::dcounter::NotePinEscape(static_cast<int>(g.slot), now);
        TO1_LOG("mpn: victim escape press slot%u (%llu ms into the window)", g.slot,
            static_cast<unsigned long long>(rel));
    }

    bool SwingGuardOn() noexcept
    {
        return g.swingGuardUntil != 0 && ClockMs() < g.swingGuardUntil;
    }

} // namespace gameplay::melee_duel_pin
