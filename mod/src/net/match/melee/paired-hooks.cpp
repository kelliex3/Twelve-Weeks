// Native owner of tools/ext/paired.c's vdf_* hooks and t2r-ext.c's
// set_hp_hook / peer_dead_hook. Pure gates live in paired-hold-core.hpp.

#include "engine/types/process.hpp"
#include "engine/core/vtable.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "net/match/melee/paired-hooks.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (TO1_LOG in templates)
#include "boot.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/memory/ptr.hpp"
#include "net/match/player/net-player.hpp"
#include "net/anim/paired.hpp"
#include "net/match/melee/paired-hold-core.hpp"



#include <safetyhook.hpp>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace net::anim::paired::hold {

    namespace {

        namespace core = net::anim::paired::hold::core;

        uint8_t* Base() noexcept
        {
            return reinterpret_cast<uint8_t*>(engine::exe::GameModule());
        }

        constexpr uint64_t kDeathState = 0xb05f8bdc266380cdULL;

        template <typename T>
        bool Load(uintptr_t at, T& out) noexcept
        {
            if (!engine::ptr::Readable(at, sizeof(T)))
                return false;
            out = *reinterpret_cast<const T*>(at);
            return true;
        }

        uint8_t* Local() noexcept
        {
            return reinterpret_cast<uint8_t*>(engine::local_player::Ptr());
        }

        // ext vdf_comp: the death-action controller at player+0x2fd0, pinned by
        // its class vtable and by its back-reference to the player.
        uint8_t* DeathComp(uint8_t* me) noexcept
        {
            auto* pl = reinterpret_cast<engine::types::Player*>(me);
            if (!pl || !engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(pl) + offsetof(engine::types::Player, deathActionCtrl), 8))
                return nullptr;
            auto* comp = pl->deathActionCtrl;
            if (!comp || !engine::ptr::Readable(comp, 0x240))
                return nullptr;
            const uint8_t* exe = Base();
            if (!exe)
                return nullptr;
            // the engine's own vtable accessor, like the other Process objects
            if (engine::vtable::Of(comp)
                    != reinterpret_cast<void* const*>(exe + engine::addresses::kPairedCompVt)
                || comp->owner != reinterpret_cast<uintptr_t>(me))
                return nullptr;
            return reinterpret_cast<uint8_t*>(comp);
        }

        uint8_t* AnimList(uint8_t* me) noexcept
        {
            auto* pl = reinterpret_cast<engine::types::Player*>(me);
            if (!pl || !engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(pl) + offsetof(engine::types::Player, animList), 8))
                return nullptr;
            return reinterpret_cast<uint8_t*>(pl->animList);
        }

        uint64_t DeathState(uint8_t* me) noexcept
        {
            using namespace engine::types;
            auto* proc = reinterpret_cast<Process*>(me);
            if (!proc || !engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(proc) + offsetof(Process, deathState), 8))
                return 0;
            const auto* h = reinterpret_cast<const DeathStateHolder*>(proc->deathState);
            if (!h || !h->state || !engine::ptr::Readable(h->state, sizeof(DeathStateRef)))
                return 0;
            const auto* st = reinterpret_cast<const DeathStateRef*>(h->state);
            if (!st->data || !engine::ptr::Readable(st->data, sizeof(DeathStateData)))
                return 0;
            return reinterpret_cast<const DeathStateData*>(st->data)->name;
        }

        int SlotOfEnginePtr(uintptr_t proc) noexcept
        {
            if (!proc || proc < 0x10000)
                return -1;
            for (int s = 0; s < kMaxNetPlayers; ++s) {
                const NetPlayer& p = NetPlayers::BySlot(s);
                if (p.IsActiveRemote() && p.Ptr() == proc)
                    return s;
            }
            return -1;
        }

        int SlotOfComp(engine::types::DeathActionComp* comp) noexcept
        {
            if (!comp || !engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(comp) + offsetof(engine::types::DeathActionComp, hp), 8))
                return -1;
            for (int s = 0; s < kMaxNetPlayers; ++s) {
                const NetPlayer& p = NetPlayers::BySlot(s);
                const uintptr_t proc = p.Ptr();
                if (!p.IsActiveRemote() || !proc
                    || !engine::ptr::Readable(
                        proc + offsetof(engine::types::Player, deathCompRef), 8))
                    continue;
                const auto* pl = reinterpret_cast<const engine::types::Player*>(proc);
                if (pl->deathCompRef == comp)
                    return s;
            }
            return -1;
        }

        core::Gate Gate() noexcept
        {
            const State& ps = net::anim::paired::Get();
            core::Gate g;
            g.role = ps.role;
            g.kind = ps.kind;
            g.flags = ps.flags;
            g.ownVictimBody = ps.entVic == SID("player");
            g.vic = ps.vic;
            g.nowMs = net::anim::paired::Ms();
            g.t0Ms = ps.t0Ms;
            g.attDur = ps.attDur;
            g.vicDur = ps.vicDur;
            g.killS = ps.killS;
            return g;
        }

        // "vdf_active()": our own lethal victim half, from its start until the
        // limp at its end. The limp latch makes every later hook pass through.
        std::atomic<bool> g_limpDone{ false };
        std::atomic<uint32_t> g_holdUid{ 0 };
        bool OwnHoldActive(const core::Gate& g) noexcept
        {
            return !g_limpDone.load(std::memory_order_acquire) && core::OwnDeathAnimHold(g);
        }

        SafetyHookInline g_startHook;
        SafetyHookInline g_ctrlClearHook;
        SafetyHookInline g_listClearHook;
        SafetyHookInline g_setHpHook;
        SafetyHookInline g_deadHook;

        std::atomic<bool> g_tried{ false };
        uint8_t* g_deferredList = nullptr;
        int      g_deferredLayer = -1;
        bool     g_sawHold = false;

        struct HeldHp {
            uintptr_t comp = 0;
            uintptr_t proc = 0;
            int32_t   hp = 0;
            int       slot = -1;
            uint32_t  uid = 0;
        } g_held;

        void __fastcall HkDeathStart(uint8_t* ctrl, uint64_t layer, engine::types::DeathAction* action)
        {
            const core::Gate g = Gate();
            uint8_t* me = Local();
            if (action && ctrl == DeathComp(me) && OwnHoldActive(g)
                && engine::ptr::Writable(reinterpret_cast<uintptr_t>(action) + offsetof(engine::types::DeathAction, a38), 24)) {
                // Only a real FadeToState action plays an animation. The inert
                // move-action the ragdoll itself starts has a38/a40/fts all
                // null; withholding that one re-queued the ragdoll forever.
                if (action->fts && engine::ptr::Readable(action->fts, 0x18)) {
                    action->fts = 0;
                    action->a40 = 0;
                    action->a38 = 0;
                }
            }
            g_startHook.fastcall<void>(ctrl, layer, action);
        }

        void __fastcall HkCtrlClear(uint8_t* ctrl, uint64_t layer, uint64_t all)
        {
            uint8_t* me = Local();
            if (OwnHoldActive(Gate()) && ctrl == DeathComp(me))
                return;
            g_ctrlClearHook.fastcall<void>(ctrl, layer, all);
        }

        void __fastcall HkListClear(uint8_t* list, uint64_t layer)
        {
            uint8_t* me = Local();
            if (OwnHoldActive(Gate()) && list && list == AnimList(me)) {
                g_deferredList = list;
                g_deferredLayer = static_cast<int>(layer);
                return;
            }
            g_listClearHook.fastcall<void>(list, layer);
        }

        void __fastcall HkSetHp(engine::types::DeathActionComp* comp, int32_t hp)
        {
            if (hp < 1 && g_setHpHook) {
                const core::Gate g = Gate();
                const int slot = SlotOfComp(comp);
                const bool readable = engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(comp) + offsetof(engine::types::DeathActionComp, hp),
                    sizeof(comp->hp));
                const int32_t current = readable ? comp->hp : 0;
                // ext: a body already dead at the kill passes through; no second
                // death, no 2-frame respawn from a stale held lethal set.
                if (readable && current >= 1 && core::PuppetLethalHold(g, slot)) {
                    g_held.comp = reinterpret_cast<uintptr_t>(comp);
                    g_held.proc = NetPlayers::BySlot(slot).Ptr();
                    g_held.hp = hp;
                    g_held.slot = slot;
                    g_held.uid = net::anim::paired::Get().uid;
                    hp = 1;
                }
            }
            g_setHpHook.fastcall<void>(comp, hp);
        }

        uint8_t __fastcall HkPeerDead(uint8_t* peer)
        {
            const uint8_t dead = g_deadHook.fastcall<uint8_t>(peer);
            if (!dead)
                return 0;
            const int slot = SlotOfEnginePtr(reinterpret_cast<uintptr_t>(peer));
            return core::PuppetDeadHold(Gate(), slot) ? 0 : dead;
        }

        bool PrologueOk(const Patterns::Pattern& pat, uintptr_t rva) noexcept
        {
            const uint8_t* exe = Base();
            return exe && engine::scan::Pinned(pat, reinterpret_cast<uintptr_t>(exe) + rva);
        }

        template <typename Hook>
        bool HookAt(Hook& hook, uintptr_t rva, void* fn) noexcept
        {
            try {
                hook = safetyhook::create_inline(Base() + rva, fn);
            }
            catch (...) {
                return false;
            }
            return static_cast<bool>(hook);
        }

        void ApplyHeldHp()
        {
            if (!g_held.comp || !g_setHpHook)
                return;
            const uintptr_t comp = g_held.comp;
            const uintptr_t proc = g_held.proc;
            const int slot = g_held.slot;
            const int32_t hp = g_held.hp;

            const core::Gate g = Gate();
            const bool sameBody = proc && slot >= 0 && NetPlayers::BySlot(slot).Ptr() == proc;
            const bool apply = core::ApplyHeldHp(sameBody, core::PuppetLethalHold(g, slot));
            g_held = HeldHp{};                       // one shot only
            if (!apply)
                return;
            if (!engine::ptr::Readable(
                    proc + offsetof(engine::types::Player, deathCompRef), 8)
                || reinterpret_cast<uintptr_t>(
                       reinterpret_cast<const engine::types::Player*>(proc)->deathCompRef) != comp)
                return;                              // respawn / disconnect replaced the puppet
            g_setHpHook.fastcall<void>(reinterpret_cast<uint8_t*>(comp), hp);
            TO1_LOG("[PAIREDHOLD] held lethal hp %d applied to slot%d at the end of the pair\n",
                    static_cast<int>(hp), slot);
        }

        void ReleaseDeferredAndLimp()
        {
            if (g_deferredList && g_listClearHook) {
                uint8_t* list = g_deferredList;
                const uint64_t layer = static_cast<uint64_t>(g_deferredLayer);
                g_deferredList = nullptr;
                g_deferredLayer = -1;
                g_listClearHook.fastcall<void>(list, layer);
            }

            // paired::End() keeps the uid for consumer dedupe, so the uid cannot
            // tell us the half ended: the active -> inactive transition below
            // (g_sawHold set in Tick) is the only limp trigger.
            if (!g_sawHold || g_limpDone.load(std::memory_order_acquire))
                return;
            g_sawHold = false;

            uint8_t* me = Local();
            uint8_t* c = DeathComp(me);
            if (!c || DeathState(me) != kDeathState)
                return;
            const uintptr_t vptr = *reinterpret_cast<const uintptr_t*>(c);
            if (!engine::ptr::Readable(vptr, 0x40))
                return;
            using Ragdoll = void(__fastcall*)(uint8_t*, uint64_t, uint64_t);
            const Ragdoll rag = reinterpret_cast<Ragdoll>(
                *reinterpret_cast<const uintptr_t*>(vptr + 0x38));
            if (!rag)
                return;
            g_limpDone.store(true, std::memory_order_release); // the ragdoll's own Start action must pass
            rag(c, 1, 0);
        }

    } // namespace

    void Install()
    {
        if (g_tried.exchange(true, std::memory_order_acq_rel))
            return;
        uint8_t* exe = Base();
        if (!exe)
            return;

        // The controller Start hook must land on the real base function, not a
        // re-used vtable slot: the mod checks the slot instead of writing it.
        using StartFn = void(__fastcall*)(uint8_t*, uint64_t, uint8_t*);
        const StartFn slotFn = engine::vtable::FunctionOf<StartFn>(
            reinterpret_cast<void* const*>(exe + engine::addresses::kPairedCompVt),
            engine::vtable_slots::death_comp::kStart);
        const bool startOk = slotFn
            && reinterpret_cast<uintptr_t>(slotFn) == reinterpret_cast<uintptr_t>(exe + engine::addresses::kPairedStart);

        bool ok = true;
        if (startOk)
            ok &= HookAt(g_startHook, engine::addresses::kPairedStart, reinterpret_cast<void*>(&HkDeathStart));
        if (PrologueOk(Patterns::PairedHooks_CtrlClear, engine::addresses::kPairedCtrl))
            ok &= HookAt(g_ctrlClearHook, engine::addresses::kPairedCtrl, reinterpret_cast<void*>(&HkCtrlClear));
        if (PrologueOk(Patterns::PairedHooks_ListClear, engine::addresses::kPairedList))
            ok &= HookAt(g_listClearHook, engine::addresses::kPairedList, reinterpret_cast<void*>(&HkListClear));
        if (PrologueOk(Patterns::PairedHooks_SetHp, engine::addresses::kPairedSetHp))
            ok &= HookAt(g_setHpHook, engine::addresses::kPairedSetHp, reinterpret_cast<void*>(&HkSetHp));
        if (PrologueOk(Patterns::PairedHooks_PeerDead, engine::addresses::kPairedDead))
            ok &= HookAt(g_deadHook, engine::addresses::kPairedDead, reinterpret_cast<void*>(&HkPeerDead));

        if (!ok)
            TO1_LOG("[PAIREDHOLD] one or more engine prologues differed - the missing gates pass through\n");
        else
            TO1_LOG("[PAIREDHOLD] five inline gates installed (death anim / two clear-alls / "
                    "held hp / peer dead)\n");
    }

    void Tick()
    {
        ApplyHeldHp();

        const State& ps = net::anim::paired::Get();
        const core::Gate g = Gate();
        // Use the raw hold decision, not OwnHoldActive(): once g_limpDone is set
        // the wrapper is false even while the half's tail still plays, and we
        // must not lose the latch that arms the next pair.
        if (core::OwnDeathAnimHold(g)) {
            if (g_holdUid.load(std::memory_order_acquire) != ps.uid) {
                g_holdUid.store(ps.uid, std::memory_order_release);
                g_limpDone.store(false, std::memory_order_release);
            }
            g_sawHold = true;
            return;
        }
        ReleaseDeferredAndLimp();
    }

    void Reset()
    {
        g_deferredList = nullptr;
        g_deferredLayer = -1;
        g_sawHold = false;
        g_limpDone.store(false, std::memory_order_release);
        g_holdUid.store(0, std::memory_order_release);
        g_held = HeldHp{};
    }

} // namespace net::anim::paired::hold
