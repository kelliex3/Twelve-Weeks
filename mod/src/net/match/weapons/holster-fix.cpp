// The Holster state-request gate: the part of the ext's sreq_hook that holds the
// engine's animated stow while a paired half / down / duel / TAB menu owns the
// weapon. Every other request (draws, switches, the first request of a new
// controller) passes untouched.

#include "holster-fix.hpp"

#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/module.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/vtable.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "engine/types/weapon.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/ui/net-gui2/net-gui2.hpp"

#include <safetyhook.hpp>
#include <windows.h>

#include <cstdint>

namespace net::match::weapons::holster_fix {

    namespace {

        // StateMachine::Request(sm, desc, params, ...) - the Holster descriptor
        // is addresses::kHolsterStateDesc.
        using SreqFn = std::uint64_t(__fastcall*)(
            std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
            std::uint64_t, std::uint64_t, std::uint64_t);

        SafetyHookInline g_sreq{};
        SafetyHookInline g_phase1{};
        SafetyHookInline g_bfix{};
        bool g_tried = false;

        bool GateOn()
        {
            return !engine::flag::Present("t2r-no-holster-fix.txt", 120);
        }

        bool DebtOff()
        {
            return engine::flag::Present("t2r-no-hand-stow.txt", 120);
        }

        // The held weapon process when it is a melee item / knife, and its
        // inventory item id (ext HdebtHeld + HstowMeleeItem).
        engine::types::Process* HeldMelee(std::uint64_t& item)
        {
            item = 0;
            const std::uint64_t held = engine::backpack_prop::CurrentWeapon();
            if (!held || held == ~std::uint64_t{0}) return nullptr;
            auto* pl = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* inv = pl ? pl->inventory : nullptr;
            if (!inv || !engine::ptr::Readable(inv, sizeof *inv) || !inv->vtable) return nullptr;
            using ListFn = const engine::types::InventoryList*(__fastcall*)(void*);
            const auto listFn = engine::vtable::FunctionOf<ListFn>(inv->vtable, 0x1d0);
            if (!listFn) return nullptr;
            const auto* list = listFn(inv);
            if (!list || !engine::ptr::Readable(list, sizeof *list) || list->count > 64
                || (list->count && !engine::ptr::ReadableArray(list->entries, list->count)))
                return nullptr;
            for (std::uint32_t i = 0; i < list->count; ++i) {
                const auto& e = list->entries[i];
                auto* hp = e.handle;
                if (!hp || !e.id || !engine::ptr::Readable(hp, sizeof *hp)) continue;
                auto* w = hp->process;
                if (!w || !engine::ptr::Readable(&w->id, sizeof w->id) || w->id != e.id) continue;
                const auto* wv = reinterpret_cast<const engine::types::WeaponView*>(w);
                if (!engine::ptr::Readable(wv, sizeof *wv) || wv->artDefSid != held) continue;
                namespace bb = ::net::match::bloodbuild::core;
                if (bb::MeleeClassOf(e.item) < 0 && bb::MeleeClassOf(bb::BaseWeapon(e.item)) < 0)
                    return nullptr;
                item = e.item;
                return w;
            }
            return nullptr;
        }

        // The states that make a Holster request the engine's to defer.
        struct Holds { bool paired = false, downed = false, duel = false, bag = false; };
        Holds CurrentHolds()
        {
            return { net::anim::paired::Active(), net::match::downed::IsDown(),
                     gameplay::melee_duel::Active(), net::gui2::BackpackOpen() };
        }

        // The owed Phase1 of a refused Holster request (ext g_hdebtItem).
        struct Debt { std::uint64_t item = 0, frame = 0; engine::types::ItemController* ctrl = nullptr; };
        Debt g_debt;

        // The inventory process of one item id (ext HdebtProc).
        engine::types::Process* ItemProcess(std::uint64_t item)
        {
            auto* pl = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* inv = pl ? pl->inventory : nullptr;
            if (!inv || !engine::ptr::Readable(inv, sizeof *inv) || !inv->vtable) return nullptr;
            using ListFn = const engine::types::InventoryList*(__fastcall*)(void*);
            const auto listFn = engine::vtable::FunctionOf<ListFn>(inv->vtable, 0x1d0);
            const auto* list = listFn ? listFn(inv) : nullptr;
            if (!list || !engine::ptr::Readable(list, sizeof *list) || list->count > 64
                || (list->count && !engine::ptr::ReadableArray(list->entries, list->count)))
                return nullptr;
            for (std::uint32_t i = 0; i < list->count; ++i) {
                const auto& e = list->entries[i];
                auto* hp = e.handle;
                if (e.item != item || !hp || !e.id || !engine::ptr::Readable(hp, sizeof *hp))
                    continue;
                auto* w = hp->process;
                if (w && engine::ptr::Readable(&w->id, sizeof w->id) && w->id == e.id)
                    return w;
            }
            return nullptr;
        }

        std::uint64_t AttachPointOf(engine::types::Process* w)
        {
            const auto fn = engine::exe::Function<std::uint64_t*(__fastcall*)(void*, std::uint64_t*)>(
                engine::addresses::kAttachPointOf);
            if (!fn || !w) return 0;
            std::uint64_t out[8]{};
            auto* r = fn(w, out);
            return r ? *r : 0;
        }

        struct Redraw { std::uint64_t item = 0, frame = 0; };
        Redraw g_redraw;

        void NoteDebt()
        {
            if (DebtOff()) return;
            auto* pl = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* ctrl = pl ? pl->itemController : nullptr;
            std::uint64_t item = 0;
            if (!ctrl || !HeldMelee(item)) return;
            if (g_debt.item != item)
                TO1_LOG("[holster debt] %016llx owes its Phase1 (state request held)\n",
                    static_cast<unsigned long long>(item));
            g_debt = { item, engine::frame::Count(), ctrl };
        }

        // The owed item is still on a hand but the held item changed: either
        // queue an instant draw (nothing held) or put it in its holster.
        bool OffHand(engine::types::ItemController* ctrl)
        {
            if (!g_debt.item || !ctrl
                || engine::flag::Present("t2r-no-hdebt-switch.txt", 120))
                return false;
            auto* w = ItemProcess(g_debt.item);
            if (!w) return false;
            const std::uint64_t ap0 = AttachPointOf(w);
            static const std::uint64_t hands[4] = {
                SID("rightHand"), SID("leftHand"), SID("targRHand"), SID("targLHand") };
            bool hand = false;
            for (const std::uint64_t h : hands)
                if (ap0 && ap0 == h) hand = true;
            if (!hand) return false;

            std::uint64_t now = 0;
            HeldMelee(now);
            if ((!now || now == ~std::uint64_t{0} || now == SID("abby-unarmed"))
                && !net::match::downed::IsDown()
                && engine::local_player::Health() > 0.0f
                && !engine::flag::Present("t2r-hdebt-holster.txt", 120)) {
                g_redraw = { g_debt.item, engine::frame::Count() };
                TO1_LOG("[holster debt] PAID (back in the hand) - %016llx queued for the next tick\n",
                    static_cast<unsigned long long>(g_debt.item));
                g_debt = {};
                return true;
            }
            const auto put = engine::exe::Function<
                void(__fastcall*)(void*, void*, int, float)>(
                    engine::addresses::kHolsterPutWeapon);
            if (put) put(ctrl, w, -1, 0.0f);
            TO1_LOG("[holster debt] PAID (off-hand) - %016llx PutWeaponInHolster\n",
                static_cast<unsigned long long>(g_debt.item));
            g_debt = {};
            return true;
        }

        void ClearDebt(const char* why)
        {
            if (!g_debt.item) return;
            TO1_LOG("[holster debt] %016llx dropped (%s)\n",
                static_cast<unsigned long long>(g_debt.item), why);
            g_debt = {};
        }

        // The deferred request passed: run the owed PutWeaponInHolster.
        void PayDebt(engine::types::ItemController* ctrl)
        {
            if (!g_debt.item) return;
            if (g_debt.ctrl != ctrl) { g_debt = {}; return; }
            std::uint64_t item = 0;
            auto* w = HeldMelee(item);
            if (!w || item != g_debt.item) {
                if (!OffHand(ctrl))
                    ClearDebt("another item is held");
                return;
            }
            const auto put = engine::exe::Function<void(__fastcall*)(void*, void*, int, float)>(
                engine::addresses::kHolsterPutWeapon);
            if (put) put(ctrl, w, -1, 0.0f);
            TO1_LOG("[holster debt] %016llx PAID through PutWeaponInHolster\n",
                static_cast<unsigned long long>(g_debt.item));
            g_debt = {};
        }

        std::uint64_t __fastcall SreqHook(std::uint64_t sm, std::uint64_t desc,
            std::uint64_t params, std::uint64_t a4, std::uint64_t a5,
            std::uint64_t a6, std::uint64_t a7)
        {
            const auto pass = [&] {
                return g_sreq.fastcall<std::uint64_t>(sm, desc, params, a4, a5, a6, a7);
            };
            if (!GateOn())
                return pass();

            auto* me = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* ctrl = me ? me->itemController : nullptr;
            if (!ctrl || sm != reinterpret_cast<std::uint64_t>(ctrl) + sizeof(void*))
                return pass();
            if (desc != engine::exe::GameModule() + engine::addresses::kHolsterStateDesc)
                return pass();

            // Our own instant holster calls pass: only the engine's animated
            // stow is gated. Same reading as the ext's HfixFromUs, but by
            // module ownership of the return frames.
            void* frames[8]{};
            const USHORT n = ::RtlCaptureStackBackTrace(1, 8, frames, nullptr);
            for (USHORT i = 0; i < n; ++i)
                if (engine::module::Which(reinterpret_cast<std::uintptr_t>(frames[i]))
                    == engine::module::Owner::kOwn)
                    return pass();

            // Is this the item controller's own auto-holster (not a switch the
            // player asked for)? Same code range as the ext.
            const std::uintptr_t base = engine::exe::GameModule();
            bool autoReq = false;
            for (USHORT i = 0; i < n && !autoReq; ++i) {
                const auto at = reinterpret_cast<std::uintptr_t>(frames[i]);
                autoReq = at >= base + engine::addresses::kAutoHolsterFirst
                    && at <= base + engine::addresses::kAutoHolsterLast;
            }

            const Holds h = CurrentHolds();
            const bool paired = h.paired, downed = h.downed, duel = h.duel, bag = h.bag;

            const std::uint64_t frame = engine::frame::Count();
            static std::uint64_t s_autoLast = 0;
            static std::uint64_t s_lastFight = 0;
            if (paired || downed || duel) s_lastFight = frame ? frame : 1;
            const bool recentFight = s_lastFight && frame >= s_lastFight
                && frame - s_lastFight <= 180;   // ~3 s at 60 fps
            // An unbroken run of refused auto-holster requests stays refused
            // while the fight is recent; it ends the first frame it is not.
            const bool chain = autoReq && s_autoLast && frame >= s_autoLast
                && frame - s_autoLast <= 2 && recentFight && !bag && !downed
                && engine::local_player::Health() > 0.0f
                && !engine::flag::Present("t2r-no-auto-holster-chain.txt", 120);
            const bool hold = paired || downed || duel || bag || chain;
            if (autoReq && hold) s_autoLast = frame;
            if (!hold) {
                if (g_debt.item) {
                    const auto rv = pass();
                    PayDebt(ctrl);
                    return rv;
                }
                return pass();
            }
            NoteDebt();

            const auto* machine = reinterpret_cast<const engine::types::ItemStateMachine*>(
                reinterpret_cast<const std::uint8_t*>(ctrl) + sizeof(void*));
            if (!machine || !engine::ptr::Readable(machine, sizeof *machine)
                || machine->state == 0)
                return pass();   // a new controller's first request is never gated

            // ps57: the backpack recovery reads this frame when the menu came up
            // and the engine's bag never did.
            engine::backpack_prop::NoteRefuse(engine::frame::Count());
            TO1_LOG("[holster fix] Holster request held (paired %d, downed %d, duel %d, bag %d)\n",
                paired ? 1 : 0, downed ? 1 : 0, duel ? 1 : 0, bag ? 1 : 0);
            return 0;
        }

        // The Finish action's Begin: when skipped, its Phase2 counts as done and
        // the owed Phase1 is recorded.
        struct HolsterFinishAction : engine::types::EngineObject {
            std::uint8_t reserved000[0x141];
            std::uint8_t phase2Done;   // +0x141
        };
        static_assert(offsetof(HolsterFinishAction, phase2Done) == 0x141);

        using BfixFn = void(__fastcall*)(std::uint64_t, std::uint64_t);
        void __fastcall BfixHook(std::uint64_t action, std::uint64_t anim)
        {
            auto* me = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* ours = me ? me->itemController : nullptr;
            const Holds h = CurrentHolds();
            const bool hold = h.paired || h.downed || h.duel || h.bag;
            int which = -1;
            if (action && engine::ptr::Readable(action, sizeof(void*))) {
                const auto* vt = *reinterpret_cast<void* const* const*>(action);
                void* body = vt ? engine::vtable::Entry(const_cast<void* const*>(vt), 0x1d8) : nullptr;
                const uintptr_t base = engine::exe::GameModule();
                if (body == reinterpret_cast<void*>(base + engine::addresses::kHolsterPhase1)) which = 0;
                else if (body == reinterpret_cast<void*>(base + engine::addresses::kHolsterActionArm)) which = 1;
            }
            const auto owner = engine::exe::Function<std::uintptr_t(*)(std::uintptr_t)>(
                engine::addresses::kActionOwner);
            const bool mine = owner && ours
                && owner(action) == reinterpret_cast<std::uintptr_t>(me);
            if (hold && which == 0 && mine) {
                if (auto* fa = reinterpret_cast<HolsterFinishAction*>(action);
                    engine::ptr::Readable(&fa->phase2Done, 1))
                    fa->phase2Done = 1;   // Phase2 counts as done
                NoteDebt();
                TO1_LOG("[holster fix] holster anim action not begun - its Phase2 marked done\n");
                return;
            }
            if (hold && which == 1 && mine) {
                TO1_LOG("[holster fix] put-away arm layer not begun\n");
                return;
            }
            if (which == 0 && g_debt.item && mine)
                ClearDebt("a Finish action began normally (its own Phase1)");
            g_bfix.fastcall<void>(action, anim);
        }

        // HolsterItemFromAnimActionPhase1: the put-away's own Phase1. Skipping it
        // while a hold state owns the weapon is the other half of the request
        // gate; the debt pays it when the deferred request passes.
        using Phase1Fn = void(__fastcall*)(std::uint64_t, std::uint64_t*, std::uint8_t);
        void __fastcall Phase1Hook(std::uint64_t ctrl, std::uint64_t* item, std::uint8_t flag)
        {
            auto* me = reinterpret_cast<engine::types::Player*>(engine::local_player::Ptr());
            auto* ours = me ? me->itemController : nullptr;
            const Holds h = CurrentHolds();
            if (ours && ctrl == reinterpret_cast<std::uint64_t>(ours)
                && (h.paired || h.downed || h.duel || h.bag)) {
                NoteDebt();
                TO1_LOG("[holster fix] anim-action Phase1 skipped (paired %d, downed %d, duel %d, bag %d)\n",
                    h.paired ? 1 : 0, h.downed ? 1 : 0, h.duel ? 1 : 0, h.bag ? 1 : 0);
                return;
            }
            if (ours && ctrl == reinterpret_cast<std::uint64_t>(ours))
                ClearDebt("the engine's own Phase1 ran");
            g_phase1.fastcall<void>(ctrl, item, flag);
        }

    } // namespace

    void Tick()
    {
        if (!g_redraw.item) return;
        const std::uint64_t frame = engine::frame::Count();
        // A paired move runs: the draw waits for its end (3 s at most).
        if (net::anim::paired::Active() && frame - g_redraw.frame < 180) return;
        const std::uint64_t item = g_redraw.item;
        g_redraw = {};
        if (net::match::downed::IsDown() || engine::local_player::Health() <= 0.0f
            || net::anim::paired::Active())
            return;
        const std::uint64_t r = PLAYER::INSTANT_DRAW_WEAPON_BY_NAME(item);
        TO1_LOG("[holster debt] %016llx back in the hand -> %llx\n",
            static_cast<unsigned long long>(item),
            static_cast<unsigned long long>(r));
    }

    bool Install()
    {
        if (g_tried)
            return static_cast<bool>(g_sreq);
        g_tried = true;
        if (!GateOn()) {
            TO1_LOG("[holster fix] off (t2r-no-holster-fix.txt)\n");
            return false;
        }
        const std::uintptr_t fn =
            engine::exe::GameModule() + engine::addresses::kItemStateRequest;
        if (!engine::scan::Pinned(Patterns::HolsterFix_StateRequest, fn)) {
            TO1_LOG("[holster fix] state request prologue differs - not hooked\n");
            return false;
        }
        g_sreq = safetyhook::create_inline(reinterpret_cast<void*>(fn),
            reinterpret_cast<void*>(&SreqHook));
        if (!g_sreq) {
            TO1_LOG("[holster fix] state request hook failed\n");
            return false;
        }

        const std::uintptr_t p1 = engine::exe::GameModule() + engine::addresses::kHolsterPhase1;
        if (!engine::scan::Pinned(Patterns::HolsterFix_Phase1, p1)) {
            TO1_LOG("[holster fix] Phase1 prologue differs - request gate only\n");
        } else {
            g_phase1 = safetyhook::create_inline(reinterpret_cast<void*>(p1),
                reinterpret_cast<void*>(&Phase1Hook));
            if (!g_phase1)
                TO1_LOG("[holster fix] Phase1 hook failed - request gate only\n");
        }
        const std::uintptr_t ba = engine::exe::GameModule() + engine::addresses::kHolsterActionBegin;
        if (!engine::scan::Pinned(Patterns::HolsterFix_ActionBegin, ba)) {
            TO1_LOG("[holster fix] action-begin prologue differs - not hooked\n");
        } else {
            g_bfix = safetyhook::create_inline(reinterpret_cast<void*>(ba),
                reinterpret_cast<void*>(&BfixHook));
            if (!g_bfix) TO1_LOG("[holster fix] action-begin hook failed\n");
        }
        TO1_LOG("[holster fix] Holster state request gate installed%s%s\n",
            g_phase1 ? " (+ Phase1)" : "", g_bfix ? " (+ Finish action)" : "");
        return true;
    }

} // namespace net::match::weapons::holster_fix
