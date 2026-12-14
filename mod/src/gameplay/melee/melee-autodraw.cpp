// melee_autodraw.c (v5-mdraw) transcribed to native engine conventions.
// A melee attack on us draws the melee weapon we carry (animated draw, instant fallback).
// Engine-only seams (hand check / draw, holster-debt, backpack stow, CannotSwitchWeapon,
// has-weapon?) route through native `DC::Call`, `net::anim::paired`,
// `engine::local_player`, `engine::backpack_prop`; no raw VA, no fabricated bytes.
// Opt-outs: t2r-no-melee-autodraw.txt, t2r-swing-wait-draw-old.txt, t2r-mad-no-wait.txt,
// t2r-mad-instant.txt, t2r-mad-wait-pair.txt, t2r-xr-hand-check-old.txt,
// t2r-no-pickup-stow.txt, t2r-pickup-to-bag.txt.
// Log prefix "melee autodraw:". Not runtime-verified here.

#include "gameplay/melee/melee-autodraw.hpp"

#include "engine/character/backpack-prop.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/types/draw-control.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/backpack.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "net/game/net-engine.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee.hpp"
#include "gameplay/melee/melee-drop.hpp"

#include <windows.h>

#include <algorithm>
#include <cstring>

namespace gameplay::melee_autodraw {

    // ---- opt-outs / constants ------------------------------------------------------
    inline constexpr const char* kNoAutodraw     = "t2r-no-melee-autodraw.txt";
    inline constexpr const char* kSwingWaitOld   = "t2r-swing-wait-draw-old.txt";
    inline constexpr const char* kMadNoWait      = "t2r-mad-no-wait.txt";
    inline constexpr const char* kMadInstant     = "t2r-mad-instant.txt";
    inline constexpr const char* kMadWaitPair    = "t2r-mad-wait-pair.txt";
    inline constexpr const char* kXrHandCheckOld = "t2r-xr-hand-check-old.txt";
    inline constexpr const char* kNoPickupStow   = "t2r-no-pickup-stow.txt";
    inline constexpr const char* kPickupToBag    = "t2r-pickup-to-bag.txt";
    inline constexpr int kMaxPeers     = 8;   // ext T2R_MAX_PEERS

    namespace {
        // ---- persistent request state (ext g_mad) ----------------------------------
        struct State {
            bool pend = false, phase = false, done = false;
            int  slot = -1;
            uint64_t noteMs = 0, lastMs = 0, t60 = 0, w = 0;
            char why[48] = {};
            const char* block = nullptr;
            uint64_t pickHandled[32] = {};   // pickstow ledger (stands in for the never-drawn byte)
            int pickN = 0;
        };
        State g{};                                    // g_mad

        uint64_t G_t60() { return engine::frame::Count(); }
        uint64_t ClockMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }

        bool Off() { return engine::flag::Present(kNoAutodraw); }
        bool Live() { return net::match::liveness::Live(); }
        bool PsyncActive() { return net::anim::paired::Active() || net::anim::psync::Active(); }
        bool IsUnarmed(uint64_t w) { return w == SID("abby-unarmed") || w == SID("ellie-unarmed"); }
        bool HasWeapon(uint64_t id)
        {
            const uint64_t r = PLAYER::HAS_WEAPON(id);
            return r != ~0ULL && (r & 0xffu);
        }

        // ---- engine seams (xr_*) ---------------------------------------------------
        // The real script calls the ext uses (t2r-ext.c xr_*): get-player-weapon-id,
        // player-instant-draw-weapon-by-name, player-has-non-basic-melee-weapon?.
        uint64_t XrHeld() { return DC::Call<"get-player-weapon-id">(); }
        bool XrHandOk(uint64_t w) { return w && XrHeld() == w; }
        uint64_t XrDraw(uint64_t w) { return PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(w); }
        // ext xr_force_draw_off: t2r-no-xr-force-draw.txt
        bool XrForceDrawOff() { return engine::flag::Present("t2r-no-xr-force-draw.txt"); }

        // ext xr_cannot_switch: 1 = the engine would refuse an unforced draw, 0 = it
        // would not, -1 = the code differs from the pinned prologue.
        using XrCannotSwitchFn = uint8_t (*)(void*);
        int XrCannotSwitch(uint8_t* ctrl)
        {
            if (!ctrl || !engine::scan::Pinned(Patterns::PlayerCannotSwitch,
                    engine::exe::GameModule() + engine::addresses::kPlayerCannotSwitch))
                return -1;
            const XrCannotSwitchFn fn =
                engine::exe::Function<XrCannotSwitchFn>(engine::addresses::kPlayerCannotSwitch);
            return fn(ctrl) & 1;
        }

        // PlayerItemController::DrawWeapon(ctrl, weapon, time, force, force2,
        // arg3): the script native player-instant-draw-weapon-by-name calls it
        // with force = 0; the forced draw passes 1 so CannotSwitchWeapon is
        // bypassed. ext xr_draw_forced.
        using XrDrawWeaponFn = void (*)(void*, uint64_t, float, int, int, int);
        constexpr uintptr_t kControllerBytes = 0x130;   // the controller prefix the call reads
        constexpr float     kNoBlendTime     = 0.0f;     // time: 0 = start the clip now
        constexpr int       kForceGate      = 1;         // force: pass the busy gate

        // 1 = drawn through the forced call (the caller checks the hand afterwards).
        uint64_t XrDrawForced(uint64_t w, int* busy)
        {
            if (!busy)
                return 0;
            uint8_t* c = reinterpret_cast<uint8_t*>(engine::local_player::Controller());
            *busy = -1;
            if (XrForceDrawOff() || !c
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(c), kControllerBytes)
                || !engine::scan::Pinned(Patterns::PlayerDrawWeapon,
                       engine::exe::GameModule() + engine::addresses::kPlayerDrawWeapon))
                return 0;
            *busy = XrCannotSwitch(c);
            if (*busy != 1) return 0;   // not the gate: nothing to force
            const XrDrawWeaponFn fn =
                engine::exe::Function<XrDrawWeaponFn>(engine::addresses::kPlayerDrawWeapon);
            fn(c, w, kNoBlendTime, kForceGate, kForceGate, kForceGate);
            return 1;
        }
        uint64_t XrMeleeWeapon(uint64_t cw)
        {
            // ext xr_melee_weapon: the melee weapon this life carries (0 = unknown / none).
            const uint64_t has = DC::Call<"player-has-non-basic-melee-weapon?">();
            if (has == ~0ULL || !(has & 0xffu)) return 0;
            namespace bb = net::match::bloodbuild::core;
            if (cw && cw != ~0ULL && !bb::IsGun(bb::BaseWeapon(cw)) && cw != SID("abby-unarmed"))
                return cw;   // the melee weapon IN the hand
            // ext falls back to g_last_melee / g_machete_owned; no native producer here:
            // scan the MELEE_TAB for one we own.
            const int n = gameplay::melee_drop::MeleeTabCount();
            for (int i = 0; i < n; ++i) {
                const char* nm = gameplay::melee_drop::MeleeTabName(i);
                if (!nm) continue;
                const uint64_t id = SID(nm);
                const uint64_t h2 = PLAYER::HAS_WEAPON(id);
                if (h2 != ~0ULL && (h2 & 0xffu)) return id;
            }
            return 0;
        }
        bool XrHandCheckOff() { return engine::flag::Present(kXrHandCheckOld); }

        // execution / holster / backpack seams
        bool GxrOn() { return gameplay::melee::CommittedToExecutor() || gameplay::melee::BeingExecuted(); } // execution weapon keeper (native melee execution state)
        bool GUnarmExec() { return gameplay::melee::BeingExecuted() && !gameplay::melee::CommittedToExecutor(); }  // execution un-arm (victim half of an execution)
        bool HdebtItem() { return false; }   // holster debt owed (native seam: no producer yet)
        bool BpOwnPhaseNow() { return net::match::backpack::OwnPhaseNow(); } // backpack stow phase (native backpack owner)

        bool Downed() { return net::match::downed::IsDown(); }      // g_downed / g_down_dying / g_down_at (native seam)
        bool ExecUntil() { return gameplay::melee::CommittedToExecutor() || gameplay::melee::BeingExecuted(); }   // g_exec_until (native melee execution state)
        bool InSpawn() { return false; }     // g_in_spawn (native seam: no producer yet)

        void Reset0()
        {
            g.pend = false;
            g.phase = false;
            g.w = 0;
        }

        void ArmVerify(uint64_t w)
        {
            if (XrHandCheckOff())
                return;
            // g_xr_vfy_w / g_xr_vfy_at / g_xr_vfy_try (hand-stuck guard): 30 frames after a
            // successful draw, check the weapon is still in the hand; retry the draw up to 3 times.
            static uint64_t g_xr_vfy_w = 0;
            static uint64_t g_xr_vfy_at = 0;
            static int g_xr_vfy_try = 0;
            const uint64_t t60 = engine::frame::Count();
            if (g_xr_vfy_w && g_xr_vfy_at && t60 >= g_xr_vfy_at) {
                if (XrHandOk(g_xr_vfy_w)) { g_xr_vfy_w = 0; g_xr_vfy_try = 0; }
                else if (g_xr_vfy_try < 3) { ++g_xr_vfy_try; XrDraw(g_xr_vfy_w); g_xr_vfy_at = t60 + 30; }
                else { g_xr_vfy_w = 0; g_xr_vfy_try = 0; }
                return;
            }
            if (!w) return;
            g_xr_vfy_w = w;
            g_xr_vfy_at = t60 + 30;
            g_xr_vfy_try = 0;
        }
    } // namespace

    void Note(int slot, const char* why)
    {
        if (Off() || !Live())
            return;
        const uint64_t now = ClockMs();
        if (g.lastMs && now - g.lastMs > kQuietMs)
            g.done = false;   // quiet long enough: a new engagement
        g.lastMs = now ? now : 1;
        if (g.done || g.pend || g.phase)
            return;
        g.pend = true;
        g.slot = slot;
        g.noteMs = now;
        g.block = nullptr;
        std::snprintf(g.why, sizeof g.why, "%s", why ? why : "?");
    }

    void NoteHit(uint32_t slot, uint64_t w, float dmg)
    {
        if (!(dmg > 0.0f) || dmg >= 150.0f || !w)
            return;
        // only melee blows (a melee-table weapon, a knife, fists) - not bullets / fire / explosions
        namespace bb = net::match::bloodbuild::core;
        const bool mel = bb::MeleeClassOf(w) != bb::kNotMelee ||
                         bb::MeleeClassOf(bb::BaseWeapon(w)) != bb::kNotMelee ||
                         bb::IsKnife(w) || w == SID("abby-unarmed") || w == SID("ellie-unarmed");
        if (!mel)
            return;
        Note(slot < static_cast<uint32_t>(kMaxPeers) ? static_cast<int>(slot) : -1, "a melee blow reached us");
    }

    bool Drawing()
    {
        if (!g.phase || !g.w || Off() || engine::flag::Present(kSwingWaitOld))
            return false;
        if (G_t60() - g.t60 > 150 || XrHandOk(g.w))
            return false;
        return true;   // a melee press waits for the draw
    }

    void Reset() { Reset0(); g.done = false; g.pickN = 0; }

    // v5-pickstow (ext melee_autodraw.c pickstow_tick): a melee item that joins the
    // inventory without a draw stays carried but never shown. For every carried, not
    // held melee item, past the spawn window, it is drawn into the hand (default) or
    // holstered (t2r-pickup-to-bag.txt). t2r-no-pickup-stow.txt = off.
    // The ext gates on the item's never-drawn draw-control byte (w+0x1b0 -> dc+0x48 == 0
    // and 0x49 / 0x4a == 0xff): DrawControl::NeverDrawn through the item process. A
    // per-life ledger stands in only when that process is not readable.
    void PickStow()
    {
        // A down / death is a new life: the carried items are re-checked on the next one.
        static bool s_lastDown = false;
        const bool down = Downed() || engine::local_player::Health() <= 0.0f;
        if (down) { if (!s_lastDown) { g.pickN = 0; s_lastDown = true; } return; }
        s_lastDown = false;
        if (!Live() || PsyncActive()) return;
        if (engine::frame::Count() % 15) return;
        if (engine::flag::Present(kNoPickupStow)) return;

        const uint64_t anym = DC::Call<"player-has-non-basic-melee-weapon?">();
        if (anym == ~0ULL || !(anym & 0xffu)) return;

        const uint64_t held = XrHeld();
        const int n = gameplay::melee_drop::MeleeTabCount();
        for (int i = 0; i < n; ++i) {
            const char* nm = gameplay::melee_drop::MeleeTabName(i);
            if (!nm) continue;
            const uint64_t id = SID(nm);
            if (id == held) continue;
            const uint64_t has = PLAYER::HAS_WEAPON(id);
            if (has == ~0ULL || !(has & 0xffu)) continue;
            // Never drawn? The item process's draw control is the real answer;
            // the per-life ledger stands in only when it is not readable.
            const auto dc = engine::draw_control::Open(
                engine::object::ProcessOf(static_cast<StringId64>(id)));
            bool never = false;
            if (dc) {
                never = dc.dc->NeverDrawn();
            } else {
                bool done = false;
                for (int k = 0; k < g.pickN; ++k) if (g.pickHandled[k] == id) { done = true; break; }
                never = !done;
            }
            if (!never) continue;
            if (!dc && g.pickN < static_cast<int>(sizeof g.pickHandled / sizeof g.pickHandled[0]))
                g.pickHandled[g.pickN++] = id;
            if (!engine::flag::Present(kPickupToBag)) {
                const uint64_t r = XrDraw(id);
                TO1_LOG("pickup stow: %s (%016llx) carried, never drawn, invisible - shown + instant draw -> %llx, held now %016llx",
                    nm, static_cast<unsigned long long>(id), static_cast<unsigned long long>(r),
                    static_cast<unsigned long long>(XrHeld()));
            } else {
                PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
                TO1_LOG("pickup stow: %s (%016llx) carried, never drawn, invisible - PutWeaponInHolster (t2r-pickup-to-bag.txt)",
                    nm, static_cast<unsigned long long>(id));
            }
            return;
        }
    }

    void Tick()
    {
        PickStow();
        if (!g.pend && !g.phase)
            return;
        const uint64_t now = ClockMs();
        if (Off() || !Live()) {
            Reset0();
            return;
        }

        // hard: never over a down / death / respawn
        if (Downed() || ExecUntil() || !engine::local_player::Health() ||
            engine::local_player::Health() <= 0.0f || InSpawn()) {
            TO1_LOG("melee autodraw: dropped (%s) - down / dead / respawning", g.why);
            g.done = true;
            Reset0();
            return;
        }

        uint64_t cw = engine::backpack_prop::CurrentWeapon();
        if (cw == ~0ULL)
            cw = 0;

        if (g.phase) {   // animated draw called: wait for hand, then instant fallback
            const uint64_t w = g.w;
            if (XrHandOk(w)) {
                TO1_LOG("melee autodraw: %llx is in the hand %llu frames after the animated draw (held %llx) - done",
                    static_cast<unsigned long long>(w),
                    static_cast<unsigned long long>(G_t60() - g.t60),
                    static_cast<unsigned long long>(XrHeld()));
                ArmVerify(w);
                g.done = true;
                Reset0();
                return;
            }
            if (G_t60() - g.t60 < static_cast<uint64_t>(kVerifyT60))
                return;
            // v5-madwait: wait up to 3 s for a -hit pair, then instant fallback.
            // t2r-mad-no-wait.txt = old.
            if (PsyncActive() && !GxrOn() && !GUnarmExec() && G_t60() - g.t60 < 180 &&
                !engine::flag::Present(kMadNoWait))
                return;
            if (PsyncActive() || GxrOn() || GUnarmExec()) {
                g.done = true;
                Reset0();
                return;
            }
            const uint64_t held0 = XrHeld();
            uint64_t r = XrDraw(w);
            int busy = -1;
            bool forced = false;
            if (!XrHandOk(w)) {
                const uint64_t fr2 = XrDrawForced(w, &busy);
                forced = fr2 != 0;
                if (forced) r = fr2;
            }
            const bool ok = XrHandOk(w);
            TO1_LOG("melee autodraw: animated draw of %llx did not reach the hand (held %llx) - FALLBACK "
                    "instant draw %llx%s -> %s (held now %llx)%s",
                static_cast<unsigned long long>(w),
                static_cast<unsigned long long>(held0),
                static_cast<unsigned long long>(r),
                forced ? " + forced draw" : "",
                ok ? "in the hand" : "STILL NOT IN THE HAND",
                static_cast<unsigned long long>(XrHeld()),
                busy == -1 ? " (the CannotSwitchWeapon gate is not readable)" : busy == 1 ? " (past the CannotSwitchWeapon gate)" : "");
            if (ok)
                ArmVerify(w);
            g.done = true;
            Reset0();
            return;
        }

        // ---- a request is waiting for open gates ----
        if (cw && !IsUnarmed(cw)) {   // a melee weapon / knife is out already
            TO1_LOG("melee autodraw: skipped (%s) - %llx is in the hand already",
                g.why, static_cast<unsigned long long>(cw));
            g.done = true;
            Reset0();
            return;
        }
        uint64_t mw = XrMeleeWeapon(cw);
        if (mw && !HasWeapon(mw))
            mw = 0;   // stale id: not in the inventory
        if (!mw) {   // no carried melee to draw
            g.done = true;
            Reset0();
            return;
        }

        const char* blk = nullptr;
        const bool ar = engine::local_player::IsAiming();
        const uint64_t fr = DC::Call<"player-is-firing?">();
        const bool firing = fr != ~0ULL && (fr & 0xffu);
        const uint64_t gw = XrHeld();
        uint8_t* ctrl = reinterpret_cast<uint8_t*>(engine::local_player::Controller());
        if (ar || firing)
            blk = "aiming / firing";
        else if (cw && gw && gw != ~0ULL && cw != gw)
            blk = "a weapon switch is under way";
        else if (XrCannotSwitch(ctrl) == 1)
            blk = "the engine's CannotSwitchWeapon gate";
        else if (PsyncActive())
            blk = "a paired move";
        else if (GxrOn() || GUnarmExec())
            blk = "an execution weapon keeper";
        else if (HdebtItem())
            blk = "a holster debt is owed";
        else if (BpOwnPhaseNow())
            blk = "the backpack stow phase";

        // v5-mad2: as VICTIM of a paired move, instant draw at once.
        // t2r-mad-wait-pair.txt = wait.
        if (blk && net::anim::paired::Get().role == 2 &&
            std::strcmp(blk, "a paired move") == 0 &&
            !engine::flag::Present(kMadWaitPair)) {
            const uint64_t r = XrDraw(mw);
            TO1_LOG("melee autodraw: %s (slot %d) - victim of a paired move: INSTANT draw of "
                    "%llx under it -> %llx, held now %llx, %d ms",
                g.why, g.slot,
                static_cast<unsigned long long>(mw),
                static_cast<unsigned long long>(r),
                static_cast<unsigned long long>(XrHeld()),
                static_cast<int>(now - g.noteMs));
            g.done = true;
            Reset0();
            return;
        }
        if (blk) {
            g.block = blk;
            if (now - g.noteMs > kWaitMs) {
                TO1_LOG("melee autodraw: gave up (%s) - held back for %d ms by: %s",
                    g.why, static_cast<int>(now - g.noteMs), blk);
                g.done = true;
                Reset0();
            }
            return;
        }

        // v5-mad4: animated draw default; t2r-mad-instant.txt = instant.
        if (engine::flag::Present(kMadInstant)) {
            const uint64_t r = XrDraw(mw);
            TO1_LOG("melee autodraw: %s (slot %d) - we carry %llx (held %llx) - INSTANT draw -> "
                    "%llx, held now %llx, %d ms",
                g.why, g.slot,
                static_cast<unsigned long long>(mw),
                static_cast<unsigned long long>(cw),
                static_cast<unsigned long long>(r),
                static_cast<unsigned long long>(XrHeld()),
                static_cast<int>(now - g.noteMs));
            ArmVerify(mw);
            g.done = true;
            Reset0();
            return;
        }
        // ANIMATED draw `player-draw-weapon-by-name`. `mw`, 0.0 s.
        const uint64_t r = DC::Call<"player-draw-weapon-by-name">(mw, 0.0f);
        g.phase = true;
        g.pend = false;
        g.t60 = G_t60();
        g.w = mw;
        TO1_LOG("melee autodraw: %s (slot %d) - we carry %llx (held %llx) - ANIMATED draw "
                "player-draw-weapon-by-name -> %llx, held %llx, %d ms",
            g.why, g.slot,
            static_cast<unsigned long long>(mw),
            static_cast<unsigned long long>(cw),
            static_cast<unsigned long long>(r),
            static_cast<unsigned long long>(XrHeld()),
            static_cast<int>(now - g.noteMs));
    }

} // namespace gameplay::melee_autodraw
