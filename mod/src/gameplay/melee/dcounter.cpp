// Native dodge-counter owner (tools/ext/dcounter.c). One connected ctxdown row
// (kind 3/4/5 "dc-*") instead of an empty swing; one normal melee blow at the
// authored hit moment; any third party breaks it. Yields while t2r-ext is loaded.
//
// The dodger's client arms on a dodge that really dropped a blow; a melee press
// inside the window plans a pair (wall / low-cover rows when a surface stands
// behind the victim, else the open-ground row anchored on the victim), passes the
// path gate and starts PS_CTXDOWN. The countered attacker's client accepts or
// refuses through psync; a landed counter staggers it after the hand-off.

#include "gameplay/melee/dcounter.hpp"

#include "gameplay/melee/dcounter-core.hpp"

#include "boot.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/config/window.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/exe_side.hpp"
#include "gameplay/melee/ctxdown.hpp"
#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-drop.hpp"
#include "gameplay/melee/melee-stagger.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/world-prompt.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/audio/vox-effort.hpp"
#include "net/anim/pairshift.hpp"
#include "net/anim/psync.hpp"
#include "net/audio/xcam.hpp"
#include "net/game/net-engine.hpp"
#include "net/game/net-hooks.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/net-player.hpp"
#include "net/match/skill-sync-core.hpp"
#include "net/match/skills.hpp"
#include "net/online/net-session.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gameplay::dcounter {

    namespace {
        namespace core = gameplay::dcounter::core;
        namespace bb = net::match::bloodbuild::core;

        bool g_installed = false;

        uint64_t ClockMs()
        {
            const double ms = engine::frame::NowMs();
            return ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull;
        }

        bool NativeOwner()
        {
            return g_installed && !boot::ExtLoaded() && net::match::liveness::Live();
        }

        // ---- config (re-read every 2 s, ext dc_off) ------------------------------------
        bool Off()
        {
            static int v = -1;
            static uint64_t at = 0;
            const uint64_t now = ClockMs();
            if (v < 0 || now - at >= 2000) {
                at = now ? now : 1;
                const int o = engine::flag::Present("t2r-no-dodge-counter.txt") ? 1 : 0;
                if (o != v && v >= 0)
                    TO1_LOG("dcounter: %s", o ? "OFF (t2r-no-dodge-counter.txt)" : "on");
                v = o;
            }
            return v != 0;
        }

        int Riposte()
        {
            return net::match::skills::Skl(net::match::skill_sync::core::kRiposte);
        }

        // ---- state (ext g_dcm) ----------------------------------------------------------
        core::Arm g_arm;
        uint64_t  g_coolUntil = 0;
        uint64_t  g_vicImmUntil = 0;
        uint64_t  g_pinEscMs = 0;
        bool      g_meleePrev = false;

        bool      g_onAtt = false, g_onVic = false;
        int       g_row = -1, g_slot = -1;
        uint32_t  g_uid = 0;
        uint64_t  g_w = 0;
        uint64_t  g_t0 = 0;
        float     g_hitS = 0.0f, g_endS = 0.0f;
        bool      g_hitSent = false;
        uint64_t  g_hitExp = 0;
        bool      g_expSet = false;
        int       g_downExt = 0;
        int       g_escaped = 0;
        uint64_t  g_escMs = 0;
        int       g_escSlot = -1;
        unsigned  g_rr = 0;

        // a pending press while the plan / path gate answers
        struct Pend {
            int      on = 0, slot = -1, dir = 3, style = 0;
            uint64_t f = 0, w = 0;
        } g_pend;

        // The wall / low-cover variant of the plan needs the engine's surface
        // frame behind the victim (ext dc_probe -> cd_probes). No native surface
        // probe exists in this checkout, so only the open-ground rows are planned.
        uint64_t PuppetHandle(int slot) { return slot >= 0 && slot < kMaxNetPlayers ? NetPlayers::BySlot(slot).npcSid : 0; }

        bool PeerLoc(uint64_t h, float o8[8])
        {
            if (!h) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
            if (!std::isfinite(t.Position.x)) return false;
            o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
            o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
            return true;
        }
        bool MyLoc(float o8[8]) { return PeerLoc(SID("player"), o8); }

        // ---- the counter's weapon set (ext cd_weapon_mask / cd_cur_style) ---------------
        int WeaponMask(uint64_t w)
        {
            struct Row { const char* n; int mask; };
            static const Row T[] = {
                { "machete", 0x02 | 0x10 }, { "machete-scar", 0x02 | 0x10 }, { "tomahawk", 0x02 }, { "hatchet-modern", 0x02 }, { "hatchet", 0x02 },
                { "crowbar", 0x01 | 0x20 }, { "hammer-modern", 0x01 | 0x20 }, { "hammer-scar", 0x01 | 0x20 }, { "club-1h-police", 0x01 | 0x20 }, { "club-1h-scar", 0x01 | 0x20 }, { "pipe-wrench", 0x01 | 0x20 },
                { "short-pipe", 0x01 },
                { "lead-pipe", 0x04 }, { "two-by-four", 0x04 }, { "baseball-bat", 0x04 },
                { "fireman-axe", 0x04 },
            };
            for (const Row& r : T)
                if (SID(r.n) == w) return r.mask;
            return 0x01;   // an unlisted melee item
        }

        // ext cd_cur_style: -1 fists, 3 knife, >= kWsetBase a weapon set, -2 unknown.
        int CurStyle()
        {
            uint64_t held = engine::backpack_prop::CurrentWeapon();
            if (held == ~0ULL) held = 0;
            if (held && held != SID("abby-unarmed") && held != SID("ellie-unarmed") && !bb::IsGun(bb::BaseWeapon(held)))
                return ctxdown::kWsetBase + WeaponMask(held);
            // a stowed melee is still owned: the set comes from it
            const int n = melee_drop::MeleeTabCount();
            for (int i = 0; i < n; ++i) {
                const char* nm = melee_drop::MeleeTabName(i);
                if (!nm) continue;
                const uint64_t has = PLAYER::HAS_WEAPON(SID(nm));
                if (has != ~0ULL && (has & 0xff)) return ctxdown::kWsetBase + WeaponMask(SID(nm));
            }
            if (bb::IsKnife(held)) return 3;
            return -1;
        }

        // ---- rows (ext dc_rows) ---------------------------------------------------------
        bool RowLoaded(int i)
        {
            const ctxdown::Pair& p = ctxdown::At(i);
            if (p.nseg <= 0) return false;
            return engine::anim::Len(SID("player"), p.seg[0].att) > 0.0f &&
                   engine::anim::Len(SID("player"), p.seg[0].vic) > 0.0f;
        }

        int Rows(int style, int kind, int fw, int* out, int cap = 8)
        {
            for (int pass = 0; pass < 2; ++pass) {
                int n = 0;
                for (int i = 0; i < ctxdown::Count() && n < cap; ++i) {
                    const ctxdown::Pair& p = ctxdown::At(i);
                    if (p.kind != kind || !ctxdown::StyleOk(style, p.style)) continue;
                    if (!RowLoaded(i)) continue;
                    if (kind == 3 && (std::strstr(p.name, "-fw") != nullptr) != (pass == 0 ? fw != 0 : false)) continue;
                    out[n++] = i;
                }
                if (n || !fw) return n;
            }
            return 0;
        }

        // ext dc_heavy_row: a chain or the knife palm bash.
        bool HeavyRow(int r)
        {
            const ctxdown::Pair& p = ctxdown::At(r);
            return p.nseg > 1 || std::strstr(p.name, "-palm") != nullptr;
        }

        // ext dc_hit_row: the victim half's start when the pair has one, else the trail event.
        float HitS(int row)
        {
            const ctxdown::Pair& p = ctxdown::At(row);
            const float lag = core::LagRow(p.name, p.kind, p.nseg, p.dmax);
            return core::HitRow(lag, p.dmax);
        }

        // ---- planning (ext dc_plan) -----------------------------------------------------
        struct Cand { int row; float ap[7]; float p0; };

        int Plan(int slot, int dir, int style, Cand* out, int cap, char* why, size_t wn)
        {
            why[0] = 0;
            float vl[8], me[8];
            const uint64_t h = PuppetHandle(slot);
            if (!h || !PeerLoc(h, vl) || !MyLoc(me)) { std::snprintf(why, wn, "no locators"); return 0; }
            int n = 0;

            // open ground
            int rows[8], nr = 0, a[8], b[8];
            {
                const int na = dir == 0 ? 0 : Rows(style, 3, 0, a);
                const int nb = (dir != 0 && na) ? 0 : Rows(style, 3, 1, b);
                for (int i = 0; i < na + nb && nr < 8; ++i) {
                    const int r = i < na ? a[i] : b[i - na];
                    int dup = 0;
                    for (int j = 0; j < nr; ++j) dup |= rows[j] == r;
                    if (!dup) rows[nr++] = r;
                }
            }
            int heavy = -1;
            if (n < 2) {
                int all[8];
                const int na = Rows(style, 3, 0, all);
                for (int i = 0; i < na; ++i)
                    if (HeavyRow(all[i])) { heavy = all[i]; break; }
            }
            if ((nr || heavy >= 0) && n < cap) {
                const int row = heavy >= 0 ? heavy : rows[g_rr % static_cast<unsigned>(nr)];
                float best = 1e9f, bap[7] = {}, bp0 = 0.0f, bsa[3] = {};
                float pmax = ctxdown::At(row).dmax - core::kLeadMin;
                if (pmax < 0.0f || ctxdown::At(row).nseg > 1) pmax = 0.0f;
                for (float p0 = 0.0f; p0 <= pmax + 0.001f; p0 += 0.06f) {
                    float ap[7], da = 0.0f, sa[3] = {};
                    if (!melee_duel_parry::CdAnchorAt(row, h, vl, me, p0, ap, &da, sa)) continue;
                    if (da < best) { best = da; std::memcpy(bap, ap, sizeof bap); bp0 = p0; bsa[0] = sa[0]; bsa[1] = sa[1]; bsa[2] = sa[2]; }
                }
                if (best < 1e8f && best > 0.5f) {
                    const float gx = me[0] - bsa[0], gz = me[2] - bsa[2];
                    const float gl = std::sqrt(gx * gx + gz * gz);
                    const float st = std::fmin(0.9f, 0.5f * gl);
                    if (gl > 0.01f) {
                        bap[0] += gx / gl * st;
                        bap[2] += gz / gl * st;
                        best -= st;
                        TO1_LOG("dcounter: gap %.2f m to the authored attacker spot - the pair moves %.2f m toward us", static_cast<double>(best + st), static_cast<double>(st));
                    }
                }
                if (best <= 1.0f) { out[n].row = row; std::memcpy(out[n].ap, bap, sizeof bap); out[n].p0 = bp0; n++; }
                else std::snprintf(why + std::strlen(why), wn > std::strlen(why) ? wn - std::strlen(why) : 0,
                        " [%s: our body %.2f m from the authored attacker spot (max 1.0)]", ctxdown::At(row).name, static_cast<double>(best));
            } else if (!nr) {
                std::snprintf(why + std::strlen(why), wn > std::strlen(why) ? wn - std::strlen(why) : 0,
                        " [no open-ground counter loaded for style %d]", style);
            }
            return n;
        }

        // ---- launch (ext dc_launch) -----------------------------------------------------
        uint64_t HeldWeapon()
        {
            const uint64_t w = engine::backpack_prop::CurrentWeapon();
            if (w == ~0ULL || !w) return SID("abby-unarmed");
            if (bb::IsGun(bb::BaseWeapon(w))) return SID("abby-unarmed");
            return w;
        }

        // ext dc_plain_hit: the ordinary swing's hit when no counter fits.
        void PlainHit(int slot, const char* why)
        {
            if (slot < 0 || slot >= kMaxNetPlayers) return;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.spawned || !p.npcSid || p.dead || NetPlayers::SlotIsFriendly(slot)) return;
            const uintptr_t vic = static_cast<uintptr_t>(DcManager::LookupObject(p.npcSid));
            const uintptr_t att = NetPlayers::LocalPtr();
            if (!vic) return;
            net::hooks::PuppetTeleportScope allow;
            net::engine::FireAttack(vic, att, g_pend.w ? g_pend.w : HeldWeapon(), 0, core::kPlainDmg, false);
            TO1_LOG("dcounter: plain melee hit to slot %d instead (%s)", slot, why);
        }

        void Launch(int slot, const Cand& c, int dir)
        {
            const int row = c.row;
            const ctxdown::Pair& p = ctxdown::At(row);
            const float endS = p.end_s;
            const uint64_t w = g_pend.w ? g_pend.w : HeldWeapon();
            const uint64_t mel = w == SID("abby-unarmed") ? 0 : w;
            DC::Call<"cancel-melee-action">(SID("player"));

            if (!net::anim::psync::Start(net::anim::psync::kCtxdown, static_cast<uint32_t>(slot),
                                        p.seg[0].att, p.seg[0].vic, c.ap, endS, 0,
                                        net::anim::psync::kPairMelee, mel, SID(p.name))) {
                TO1_LOG("dcounter: psync refused %s - the plain hit", p.name);
                PlainHit(slot, "psync refused the pair");
                return;
            }

            g_onAtt = true; g_onVic = false;
            g_uid = net::anim::psync::Uid();
            g_row = row; g_slot = slot;
            g_hitS = HitS(row); g_endS = endS;
            g_hitSent = false; g_downExt = 0; g_expSet = false; g_hitExp = 0;
            g_t0 = ClockMs(); g_w = w;
            g_coolUntil = g_t0 + core::CooldownMs(Riposte());
            g_arm = core::Arm{};
            ++g_rr;
            net::audio::xcam::Dispatch(1, p.name, endS, false);
            TO1_LOG("dcounter: START %s on slot %d (%s, dodge dir %d): hit at %.2f s, hand-off at %.2f s, weapon %llx",
                p.name, slot, p.kind == 3 ? "open ground" : p.kind == 4 ? "high wall" : "low cover",
                dir, static_cast<double>(g_hitS), static_cast<double>(endS),
                static_cast<unsigned long long>(w));
        }

        // ---- resolve the pending press (ext dc_resolve) --------------------------------
        int Resolve()
        {
            const int slot = g_pend.slot, dir = g_pend.dir;
            if (slot < 0 || slot >= kMaxNetPlayers || NetPlayers::BySlot(slot).dead ||
                net::match::downed::IsDown() || net::anim::paired::Active() ||
                engine::local_player::Health() <= 0.0f) {
                TO1_LOG("dcounter: pending counter dropped (state changed)");
                return 1;
            }
            const int style = CurStyle();
            Cand cand[3];
            char why[400];
            const int n = Plan(slot, dir, style, cand, 3, why, sizeof why);
            float vl[8], me[8];
            const uint64_t h = PuppetHandle(slot);
            const bool haveLoc = h && PeerLoc(h, vl) && MyLoc(me);
            int wait = 0;
            for (int i = 0; i < n && haveLoc; ++i) {
                const int g = net::anim::pairshift::PgGate(static_cast<uint32_t>(slot),
                    ctxdown::At(cand[i].row).seg[0].att, ctxdown::At(cand[i].row).seg[0].vic,
                    cand[i].ap, vl, me, 0, "dodge counter");
                if (g == 2) { wait = 1; break; }
                if (g == 0) {
                    TO1_LOG("dcounter: %s - the path is blocked (path gate)%s", ctxdown::At(cand[i].row).name,
                        i + 1 < n ? ", next variant" : "");
                    continue;
                }
                Launch(slot, cand[i], dir);
                return 1;
            }
            if (wait && engine::frame::Count() - g_pend.f < static_cast<uint64_t>(core::kPendFrames)) return 0;
            TO1_LOG("dcounter: nothing fits (%d candidates%s)%s", n, wait ? ", path gate unanswered" : "", why);
            PlainHit(slot, "no counter fits");
            return 1;
        }

        // ---- the press (ext dc_swing_start) --------------------------------------------
        const char* PromptBlock(int slot)
        {
            if (engine::flag::Present("t2r-dc-prompt-old.txt")) return nullptr;
            const uint64_t now = ClockMs();
            float vl[8], me[8];
            const uint64_t h = PuppetHandle(slot);
            if (!h || !PeerLoc(h, vl) || !MyLoc(me)) return "no locators";
            if (!net::match::liveness::Live() || net::anim::paired::Active() ||
                net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f) return "we are busy / downed / in a paired move";
            if (now < g_coolUntil) return "cooldown";
            if (slot < 0 || slot >= kMaxNetPlayers || NetPlayers::SlotIsFriendly(slot) ||
                NetPlayers::BySlot(slot).dead) return "the attacker is gone / down";
            if (net::anim::psync::BusySlot(static_cast<uint32_t>(slot))) return "the attacker is in another paired move";
            const float dx = vl[0] - me[0], dz = vl[2] - me[2], d = std::sqrt(dx * dx + dz * dz);
            if (d > core::kMaxDist || d < core::kMinDist) return "out of reach";
            if (std::fabs(vl[1] - me[1]) > 1.3f) return "not on our level";
            return nullptr;
        }

        bool SwingStart()
        {
            if (Off() || !g_arm.on) return false;
            const uint64_t now = ClockMs();
            if (now > g_arm.untilMs) { g_arm = core::Arm{}; return false; }
            const int slot = static_cast<int>(g_arm.slot);
            const int dir = g_arm.dir;
            g_arm = core::Arm{};   // one try per dodge
            const char* no = PromptBlock(slot);
            if (no) {
                TO1_LOG("dcounter: no counter for the press after the dodge: %s - the swing plays as usual", no);
                return false;
            }
            // ps56: our counter cannot be dodged back (its i-frames end now)
            melee_dodge::NoteMd56Counter(slot, now);
            DC::Call<"cancel-melee-action">(SID("player"));
            g_pend.on = 1; g_pend.slot = slot; g_pend.dir = dir;
            g_pend.f = engine::frame::Count();
            g_pend.w = HeldWeapon();
            if (Resolve()) { g_pend = Pend{}; }
            return true;
        }

        // ---- the end (ext dc_finish) ---------------------------------------------------
        void Finish(const char* why)
        {
            if (!g_onAtt && !g_onVic) return;
            const uint64_t now = ClockMs();
            TO1_LOG("dcounter: %s over (%s) after %llu ms: role %s, blow %s",
                g_row >= 0 ? ctxdown::At(g_row).name : "?", why,
                static_cast<unsigned long long>(now - g_t0),
                g_onAtt ? "dodger" : "countered", g_hitSent ? "sent" : "NOT sent");
            if (g_onVic) {
                g_vicImmUntil = now + core::kVicImmMs;
                if (!engine::flag::Present("t2r-dc-no-recover.txt"))
                    melee_stagger::Stagger(static_cast<uint32_t>(g_slot), core::kVicRecoverMs);
            }
            g_onAtt = g_onVic = false;
            g_row = -1;
            g_slot = -1;
            g_hitSent = false;
        }

    } // namespace

    void Install()
    {
        if (g_installed || boot::ExtLoaded()) return;
        g_installed = true;
        TO1_LOG("[dcounter] native owner installed");
    }

    void Tick()
    {
        if (!NativeOwner()) return;

        const uint64_t now = ClockMs();

        // arming comes from melee_dodge::NoteDodged (ext mdg_hit_dodged -> dc_arm)

        // the Counter prompt over the armed attacker
        if (g_arm.on && !g_onAtt && !g_onVic && g_arm.slot < kMaxNetPlayers && now <= g_arm.untilMs) {
            const char* pb = PromptBlock(static_cast<int>(g_arm.slot));
            const uint64_t h = pb ? 0 : PuppetHandle(static_cast<int>(g_arm.slot));
            if (h)
                world_prompt::Prompt(h, "Counter", -1.0f);
        }

        // a melee press inside the armed window starts it
        const bool meleeDown = engine::window::KeyDown('F') || engine::pad::MeleeHeld();
        const bool meleeEdge = meleeDown && !g_meleePrev;
        g_meleePrev = meleeDown;
        if (meleeEdge && !g_onAtt && !g_onVic) SwingStart();

        // the pending press: plan / path gate again
        if (g_pend.on) {
            if (!net::match::liveness::Live()) g_pend = Pend{};
            else if (Resolve()) g_pend = Pend{};
        }

        // the victim side: psync mirrored a counter pair onto us
        if (!g_onAtt && !g_onVic && net::anim::psync::Active() && net::anim::psync::Role() == 2 &&
            net::anim::psync::Kind() == net::anim::psync::kCtxdown) {
            const auto& ps = net::anim::paired::Get();
            for (int i = 0; i < ctxdown::Count(); ++i) {
                if (SID(ctxdown::At(i).name) != ps.move) continue;
                const int pr = i;
                if (ctxdown::At(pr).kind < 3) break;
                if (now < g_vicImmUntil) { TO1_LOG("dcounter: on us by slot %d refused: countered less than 3 s ago", ps.att); break; }
                g_onVic = true; g_onAtt = false;
                g_uid = ps.uid; g_row = pr; g_slot = ps.att;
                g_hitS = HitS(pr); g_endS = ctxdown::At(pr).end_s;
                g_t0 = now; g_hitSent = false; g_expSet = false; g_hitExp = 0;
                TO1_LOG("dcounter: on us by slot %d: %s, hit at %.2f s, hand-off at %.2f s",
                    ps.att, ctxdown::At(pr).name, static_cast<double>(g_hitS), static_cast<double>(g_endS));
                break;
            }
        }

        if (!g_onAtt && !g_onVic) return;

        // the pair is over here
        const auto& ps = net::anim::paired::Get();
        if (!(ps.role && ps.kind == net::anim::psync::kCtxdown && ps.uid == g_uid)) {
            Finish("psync over");
            return;
        }
        const double t = ps.t0Ms > 0.0 ? (net::anim::paired::Ms() - ps.t0Ms) / 1000.0 : 0.0;

        if (g_onVic && !g_expSet) {
            g_expSet = true;
            const double lead = g_hitS > t ? g_hitS - t : 0.0;
            g_hitExp = now + static_cast<uint64_t>(lead * 1000.0);
            TO1_LOG("dcounter: clip time %.2f s at our first frame, the blow is due in %.0f ms", t, lead * 1000.0);
        }

        // the palm bash's effort grunt (once)
        {
            static uint32_t saidUid = 0;
            if (saidUid != g_uid && t >= 0.17 && g_row >= 0 && std::strstr(ctxdown::At(g_row).name, "-palm")) {
                saidUid = g_uid;
                const uint64_t ae = g_onAtt ? SID("player") : PuppetHandle(g_slot);
                if (ae && !engine::flag::Present("t2r-no-dodge-vox.txt"))
                    {
                        // ext dm_say: [body][vox][2][0] with a female speaker's own take
                        uint64_t sid = SID("vox-eff-gen-fight-give-med");
                        const uint64_t fem = net::audio::effort::EffortSid(ae, net::audio::effort::core::Kind::kGive);
                        if (fem) sid = fem;
                        DC::Call<"say">(ae, sid, 2, 0);
                    }
            }
        }

        // our attacker blow at the authored hit moment (one normal melee hit)
        if (g_onAtt && !g_hitSent && t >= g_hitS) {
            g_hitSent = true;
            const int slot = g_slot;
            if (slot >= 0 && slot < kMaxNetPlayers && !NetPlayers::BySlot(slot).dead) {
                const uintptr_t h = static_cast<uintptr_t>(PuppetHandle(slot));
                const uintptr_t vic = h ? static_cast<uintptr_t>(DcManager::LookupObject(h)) : 0;
                const uintptr_t att = NetPlayers::LocalPtr();
                const float dmg = core::Dmg(g_pinEscMs != 0, g_pinEscMs, now);
                if (vic) {
                    net::hooks::PuppetTeleportScope allow;
                    net::engine::FireAttack(vic, att, g_w, 0, dmg, false);
                }
                TO1_LOG("dcounter: the blow goes out at %.2f s (authored %.2f s): one normal melee hit (weapon %llx) to slot %d",
                    t, static_cast<double>(g_hitS), static_cast<unsigned long long>(g_w), slot);
            }
        }

        // escape window of the countered attacker (off by default: kEscWinMs 0)
        if (g_onVic) {
            int escWin = 0;
            {
                static int v = -1;
                static uint64_t at = 0;
                if (v < 0 || now - at >= 2000) {
                    at = now ? now : 1; v = static_cast<int>(core::kEscWinMs);
                    FILE* f = engine::exe_side::Open("t2r-dodge-counter-escape-ms.txt", "r");
                    if (f) { int x = 0; if (std::fscanf(f, "%d", &x) == 1 && x >= 0 && x <= 1500) v = x; std::fclose(f); }
                }
                escWin = v;
            }
            if (escWin > 0 && !g_hitSent && core::EscOpen(now, g_t0, g_hitS)) {
                // a dodge press inside the window escapes the counter
                if (engine::pad::DodgeHeld()) {
                    TO1_LOG("dcounter: ESCAPE - dodge pressed at %.2f s of the counter (hit due at %.2f s)", t, static_cast<double>(g_hitS));
                    g_escaped = 1; g_escMs = now; g_escSlot = g_slot;
                    net::anim::psync::Abort("escaped the dodge counter", true, net::anim::psync::kAbEscaped);
                    Finish("escaped");
                    return;
                }
            }
        }
    }

    void Arm(int slot, uint64_t nowMs)
    {
        if (boot::ExtLoaded() || Off() || slot < 0 || slot >= kMaxNetPlayers) return;
        if (nowMs < g_coolUntil) return;
        g_arm.on = true;
        g_arm.slot = static_cast<uint32_t>(slot);
        g_arm.dir = melee_dodge::CadenceState().lastDir;   // g_mdg.combat_dir
        g_arm.untilMs = nowMs + core::WindowMs(Riposte());
        TO1_LOG("dcounter: armed on slot %d: a melee press before +%llu ms counters", slot,
            static_cast<unsigned long long>(g_arm.untilMs - nowMs));
    }

    void NotePinEscape(int, uint64_t nowMs)
    {
        g_pinEscMs = nowMs;
    }

    bool ArmedAt(uint64_t nowMs) noexcept
    {
        return g_arm.on && g_arm.untilMs && nowMs < g_arm.untilMs;
    }

    int NoteHit(int attackerSlot, uint64_t w, float dmg)
    {
        // ext dc_note_hit: every damaging hit on us. 1 = drop it.
        const uint64_t now = ClockMs();
        if (g_escaped && g_escMs && now - g_escMs < 700 && dmg > 0.0f && dmg < 100000.0f)
            return 1;   // the counter blow arrived after our escape
        if (!(g_onAtt || g_onVic) || !(dmg > 0.0f) || dmg >= 100000.0f) return 0;
        if (g_onVic && !g_hitSent && g_hitExp && now + 300 >= g_hitExp && now <= g_hitExp + 500) {
            g_hitSent = true;   // the counter's own blow landing on us
            TO1_LOG("dcounter: the counter blow lands on us (weapon %llx, dmg %.0f)", static_cast<unsigned long long>(w), static_cast<double>(dmg));
            return 0;
        }
        if (g_onAtt && attackerSlot == g_slot && !engine::flag::Present("t2r-dc-partner-hits.txt"))
            return 1;   // the countered player's in-flight swing: the counter owns both bodies
        if (g_onAtt && attackerSlot != g_slot) {
            // any hit from a third party breaks the pair at once
            TO1_LOG("dcounter: BROKEN by slot %d (weapon %llx, dmg %.0f) during our counter", attackerSlot,
                static_cast<unsigned long long>(w), static_cast<double>(dmg));
            net::anim::psync::Abort("dodge counter broken by a hit", true, net::anim::psync::kAbThirdParty);
            Finish("broken");
        }
        return 0;
    }

    void Reset()
    {
        g_arm = core::Arm{};
        g_coolUntil = 0;
        g_vicImmUntil = 0;
        g_pinEscMs = 0;
        g_meleePrev = false;
        g_pend = Pend{};
        g_onAtt = g_onVic = false;
        g_row = -1;
        g_slot = -1;
        g_hitSent = false;
    }

    bool Installed() noexcept { return g_installed && !boot::ExtLoaded(); }

} // namespace gameplay::dcounter
