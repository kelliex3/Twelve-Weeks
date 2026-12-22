// ported from tools/ext/t2r-ext.c (feature_backpack_prop: BpMe / BpCtrlOf / BpState /
// BpWornSnapshot / BpWornOff / BpWornOn / BpEnterHook / BpLeaveHook / BpLeaveRunPending /
// InstallBpEngineHooks)

#include "engine/character/backpack-prop.hpp"
#include "engine/character/backpack-attach.hpp"
#include "engine/character/backpack-internal.hpp"
#include "engine/character/backpack-worn.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/math.hpp"
#include "engine/core/vtable.hpp"
#include "engine/script/script.hpp"
#include "engine/types/process.hpp"
#include "engine/types/prop.hpp"
#include "engine/types/process.hpp"

#include "log.hpp"

#include <safetyhook.hpp>

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::backpack_prop {

    namespace {

        // The engine's PlayerBackpackAnimCtrl (addresses::kBackpackEnter / Leave),
        // reached through Player::backpackAnimCtrl. Its vtable has the two swap
        // moments at slots +0xb8 / +0xc0.
        constexpr uintptr_t kCtrlVtRva = addresses::kBackpackCtrlVt;
        constexpr uintptr_t kRvaEnter   = addresses::kBackpackEnter;
        constexpr uintptr_t kRvaLeave   = addresses::kBackpackLeave;

        // The engine's bag-off flag ([ctrl+0x190]).
        bool BagOff(uint8_t* ctrl) noexcept
        {
            return ctrl && reinterpret_cast<types::BackpackAnimCtrl*>(ctrl)->active != 0;
        }

        volatile int      g_inMatch = 0;      // the level is live (ext g_bp_inmatch)
        volatile int      g_inEnter = 0;      // inside our EnterBackpack hook

        uint64_t g_spawnedFrame = 0;          // our life id (ext g_spawnedFrame)

        volatile int      g_hooks = 0;        // bit 0: enter / leave vtable hooks live

        // held leave
        volatile int      g_leavePend = 0;
        uint64_t          g_leaveArg = 0;
        double            g_leaveDue = 0.0;
        uint64_t          g_leaveGen = 0;

        typedef void (*fn_enter)(void*, uint64_t, uint64_t);
        typedef void (*fn_leave)(void*, uint64_t);
        fn_enter g_enterOrig = nullptr;
        fn_leave g_leaveOrig = nullptr;


        int CtrlIsOwn(uint8_t* c, uint8_t** meOut)
        {
            uint8_t* me = Me();
            *meOut = me;
            return g_inMatch && c && me && CtrlOf(me) == c;
        }

        void EnterHook(void* ctrl, uint64_t a, uint64_t b)
        {
            uint8_t* c = static_cast<uint8_t*>(ctrl);
            uint8_t* me = nullptr;
            const int was = BagOff(c) ? 1 : 0;
            const int own = !was && CtrlIsOwn(c, &me);
            if (own)
                worn::SnapshotIfNeeded(me);
            g_inEnter = own;
            g_enterOrig(ctrl, a, b);
            g_inEnter = 0;
            if (own && BagOff(c))
                worn::Hide(me);
        }

        void LeaveHook(void* ctrl, uint64_t a)
        {
            uint8_t* c = static_cast<uint8_t*>(ctrl);
            uint8_t* me = nullptr;
            const int was = BagOff(c) ? 1 : 0;
            const int own = was && CtrlIsOwn(c, &me);
            const int hold = own ? LeaveHoldMs() : 0;
            if (hold > 0) {
                if (!g_leavePend) {
                    g_leaveArg = a;
                    g_leaveGen = g_spawnedFrame;
                    g_leaveDue = engine::frame::Ms() + hold;
                    g_leavePend = 1;
                    TO1_LOG("bp: own leave event held %d ms (prop bag finishes its outro, weapons ride it)\n", hold);
                }
                return;     // (a repeat event while held is swallowed)
            }
            g_leaveOrig(ctrl, a);
            if (own && !BagOff(c))
                worn::Show(me);
        }

        // ==================================================================================
        //  ps57 put-away refusal (ext g_bp57RefuseF / CurrentWeapon / IsCode)
        // ==================================================================================

        uint64_t g_refuseF = 0;     // ps57: last frame a duel keep / melee hold refused our put-away


    }

    // ---------------------------------------------------------------------------------------

    namespace detail {
        bool OwnCtrl(uint8_t* ctrl, uint8_t** meOut)
        {
            return CtrlIsOwn(ctrl, meOut) != 0;
        }
        bool InEnter()
        {
            return g_inEnter != 0;
        }
    }

    uint8_t* Me()
    {
        return reinterpret_cast<uint8_t*>(engine::local_player::Ptr());
    }

    uint8_t* CtrlOf(uint8_t* me)
    {
        using types::BackpackAnimCtrl;
        using types::Player;
        if (!me || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(me), sizeof(Player)))
            return nullptr;
        auto* ctrl = reinterpret_cast<BackpackAnimCtrl*>(
            reinterpret_cast<Player*>(me)->backpackAnimCtrl);
        if (!ctrl || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ctrl), sizeof(BackpackAnimCtrl)))
            return nullptr;
        if (engine::vtable::Of(ctrl) != reinterpret_cast<void* const*>(
                engine::exe::GameModule() + addresses::kBackpackCtrlVt)
            || ctrl->owner != me)
            return nullptr;
        return reinterpret_cast<uint8_t*>(ctrl);
    }

    namespace {
        SpawnCandidate g_cand[kSpawnCandidates];
        uint32_t        g_ctrlGen = 0;
        uint8_t*        g_lastCtrl = nullptr;
        uint8_t*        g_lastPlayer = nullptr;
    }

    void NoteCtrl(uint8_t* ctrl, uint8_t* player, uint64_t look)
    {
        ++g_ctrlGen;
        g_lastCtrl = ctrl;
        g_lastPlayer = player;
        int s = -1;
        for (int i = 0; i < kSpawnCandidates; ++i)
            if (g_cand[i].ctrl == ctrl)
                s = i;
        if (s < 0) {                       // the oldest slot goes
            s = 0;
            for (int i = 1; i < kSpawnCandidates; ++i)
                if (!g_cand[i].ctrl || g_cand[i].seq < g_cand[s].seq)
                    s = i;
        }
        g_cand[s] = SpawnCandidate{ ctrl, look, player, g_ctrlGen };
    }

    uint8_t* CtrlOwn()
    {
        if (uint8_t* direct = CtrlOf(Me()))
            return direct;
        // The heap moved the controller: use the newest candidate whose player
        // still owns it and whose look is still ours.
        const uint64_t own = engine::object::Look(SID("player"));
        int best = -1;
        for (int i = 0; i < kSpawnCandidates; ++i) {
            const SpawnCandidate& c = g_cand[i];
            if (!c.ctrl || !engine::ptr::Readable(c.ctrl, 0x1b0)) continue;
            const auto* ctrl = reinterpret_cast<const engine::types::BackpackAnimCtrl*>(c.ctrl);
            if (ctrl->owner != c.player) continue;
            if (!own || own != c.look) continue;
            if (best < 0 || c.seq > g_cand[best].seq) best = i;
        }
        if (best >= 0) return g_cand[best].ctrl;
        if (g_lastCtrl && engine::ptr::Readable(g_lastCtrl, 0x1b0)
            && reinterpret_cast<const engine::types::BackpackAnimCtrl*>(g_lastCtrl)->owner == g_lastPlayer)
            return g_lastCtrl;
        return nullptr;
    }

    State Query()
    {
        using types::BackpackAnimCtrl;
        using types::BackpackPropProcess;
        using types::HandleSlot;
        State s{ 0, 0, -1, nullptr };
        auto* ctrl = reinterpret_cast<BackpackAnimCtrl*>(CtrlOwn());
        if (!ctrl || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ctrl), sizeof(BackpackAnimCtrl)))
            return s;
        s.have = 1;
        s.ctrl = reinterpret_cast<uint8_t*>(ctrl);
        s.active = ctrl->active ? 1 : 0;
        auto* slot = reinterpret_cast<HandleSlot*>(ctrl->handleSlot);
        if (slot && ctrl->handleId
            && engine::ptr::Readable(reinterpret_cast<uintptr_t>(slot), sizeof(HandleSlot))) {
            auto* prop = reinterpret_cast<BackpackPropProcess*>(slot->process);
            if (prop && engine::ptr::Readable(reinterpret_cast<uintptr_t>(prop), 0x618)
                && prop->id == ctrl->handleId)
                s.vis = prop->visible != 0;
        }
        return s;
    }

    uint64_t LifeId()   { return g_spawnedFrame; }
    void     BumpLife() { ++g_spawnedFrame; if (!g_spawnedFrame) g_spawnedFrame = 1; }

    void SetInMatch(bool inMatch) { g_inMatch = inMatch ? 1 : 0; }

    // ---- the weapon reparent / attach (ext BpReparentHook / BpAttachHook) ------------------

    bool WpnBody() { return attach::WpnBody(); }
    int  WpnHooks() { return attach::WpnHooks() ? 2 : 0; }

    // ---- the ps57 put-away-refusal recovery (ext g_bp57RefuseF / CurrentWeapon) -------------

    void NoteRefuse(uint64_t frame) { g_refuseF = frame; }
    uint64_t RefuseFrame() { return g_refuseF; }

    uint64_t CurrentWeapon()
    {
        using FnWeapon = uint64_t (*)(void*);
        static const DcValue* rec = nullptr;
        static bool looked = false;
        if (!looked) {
            looked = true;
            rec = DcManager::Lookup(SID("get-player-desired-or-current-weapon-id"));
        }
        if (!rec)
            return ~0ULL;
        // The record may expose the interpreter descriptor, the direct implementation, or both.
        if (engine::ptr::Executable(DC::InterpreterEntry(rec)))
            return DC::Call<"get-player-desired-or-current-weapon-id">();
        const uintptr_t direct = DC::DirectEntry(rec);
        if (!engine::ptr::Executable(direct))
            return ~0ULL;
        uint8_t* me = reinterpret_cast<uint8_t*>(engine::local_player::Ptr());
        return me ? reinterpret_cast<FnWeapon>(direct)(me) : ~0ULL;
    }

    int LeaveHoldMs()
    {
        static int v = -1;
        static uint64_t next = 0;
        const uint64_t now = engine::frame::Ms();
        if (v < 0 || now >= next) {
            next = now + 3000;
            int nv = 150;
            FILE* f = engine::exe_side::Open("t2r-bp-leave-delay.txt", "r");
            if (f) {
                int x;
                if (fscanf(f, "%d", &x) == 1 && x >= 0 && x <= 1500)
                    nv = x;
                fclose(f);
            }
            if (nv != v) {
                v = nv;
                TO1_LOG("bp: leave hand-off held back %d ms after the engine's leave event (t2r-bp-leave-delay.txt)\n", v);
            }
        }
        return v;
    }

    bool LeavePending() { return g_leavePend != 0; }

    void RunPendingLeave(bool menu)
    {
        if (!g_leavePend)
            return;
        uint8_t* me = Me();
        uint8_t* c = g_inMatch ? CtrlOf(me) : nullptr;
        if (g_leaveGen != g_spawnedFrame || !c) {
            g_leavePend = 0;
            TO1_LOG("bp: held leave dropped (%s)\n",
                !g_inMatch ? "level gone" : !c ? "no own backpack controller" : "new life");
            return;
        }
        if (!menu && engine::frame::Ms() < g_leaveDue)
            return;
        g_leavePend = 0;
        const int was = BagOff(c) ? 1 : 0;
        g_leaveOrig(c, g_leaveArg);
        if (was && !BagOff(c))
            worn::Show(me);
        TO1_LOG("bp: held leave ran (%s)\n", menu ? "menu reopened" : "due");
    }

    void Install()
    {
        uint8_t* exe = reinterpret_cast<uint8_t*>(engine::exe::GameModule());
        // The controller vtable's enter / leave slots (idempotent, retried while it fails).
        if (!(g_hooks & 1)) {
            void** vt = reinterpret_cast<void**>(exe + kCtrlVtRva);
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(vt) + vtable_slots::backpack::kLeave, 8)) {
                TO1_LOG("bp: backpack controller vtable unreadable - hooks NOT installed, per-frame poll only\n");
            } else if (vt[vtable_slots::backpack::kEnter / 8] != exe + kRvaEnter
                || vt[vtable_slots::backpack::kLeave / 8] != exe + kRvaLeave) {
                TO1_LOG("bp: backpack controller vtable +0x%x / +0x%x = exe+%llx / exe+%llx, not enter / leave - hooks NOT installed, per-frame poll only\n",
                    static_cast<unsigned>(vtable_slots::backpack::kEnter), static_cast<unsigned>(vtable_slots::backpack::kLeave),
                    static_cast<unsigned long long>(reinterpret_cast<uint8_t*>(vt[vtable_slots::backpack::kEnter / 8]) - exe),
                    static_cast<unsigned long long>(reinterpret_cast<uint8_t*>(vt[vtable_slots::backpack::kLeave / 8]) - exe));
            } else {
                g_enterOrig = reinterpret_cast<fn_enter>(exe + kRvaEnter);
                g_leaveOrig = reinterpret_cast<fn_leave>(exe + kRvaLeave);
                DWORD old = 0;
                VirtualProtect(&vt[vtable_slots::backpack::kEnter / 8], 16, PAGE_READWRITE, &old);
                vt[vtable_slots::backpack::kEnter / 8] = reinterpret_cast<void*>(&EnterHook);
                vt[vtable_slots::backpack::kLeave / 8] = reinterpret_cast<void*>(&LeaveHook);
                VirtualProtect(&vt[vtable_slots::backpack::kEnter / 8], 16, old, &old);
                FlushInstructionCache(GetCurrentProcess(), &vt[vtable_slots::backpack::kEnter / 8], 16);
                g_hooks |= 1;
                TO1_LOG("bp: backpack controller vtable +0x%x / +0x%x hooked (enter / leave)\n",
                    static_cast<unsigned>(vtable_slots::backpack::kEnter), static_cast<unsigned>(vtable_slots::backpack::kLeave));
            }
        }
        attach::Install();   // the weapon reparent / attach body hooks
    }

    void Reset()
    {
        worn::Reset();
        g_inMatch = 0;
        g_inEnter = 0;
        g_leavePend = 0;
        g_leaveArg = 0;
        g_leaveDue = 0.0;
        g_leaveGen = 0;
        attach::Reset();
        g_refuseF = 0;
    }

}
