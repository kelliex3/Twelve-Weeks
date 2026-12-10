// ported from tools/ext/t2r-ext.c (feature_backpack_prop: BpMe / BpCtrlOf / BpState /
// BpWornSnapshot / BpWornOff / BpWornOn / BpEnterHook / BpLeaveHook / BpLeaveRunPending /
// InstallBpEngineHooks)

#include "engine/character/backpack-prop.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/local-player.hpp"
#include "engine/script/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/math.hpp"
#include "engine/core/vtable.hpp"
#include "engine/script/script.hpp"
#include "engine/types/process.hpp"
#include "engine/types/prop.hpp"
#include "engine/types/vtables.hpp"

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

        // Every worn bag part of every pool look (originals, player-style rigged copies,
        // armour twins' pulled copies). The engine's enter / leave hide / show only the look's
        // ORIGINAL bag sid; the copies are ours to switch on the same call.
        const char* const kParts[] = {
            "scar-male-backpack", "scar-t2r-bp-rigged", "scar-t2r-bp-armour",
            "militia-male-backpack-05", "militia-male-backpack-08",
            "militia-male-backpack-11", "militia-male-backpack-12",
            "militia-male-backpack-13", "militia-male-backpack-14",
            "militia-t2r-bp-rigged-11", "militia-t2r-bp-rigged-12",
            "militia-t2r-bp-armour-11", "militia-t2r-bp-armour-12",
            "militia-arm1-backpack-05", "militia-arm1-backpack-08",
            "militia-arm1-backpack-13", "militia-arm1-backpack-14",
            "scar-female-backpack", "scar-farm01-backpack",
            "militia-female-backpack-12", "militia-female-backpack-13",
            "militia-farm01-backpack-12", "militia-farm01-backpack-13",
        };
        constexpr int kNparts = static_cast<int>(sizeof kParts / sizeof *kParts);

        uint64_t g_partSid[kNparts];
        uint8_t  g_present[kNparts];
        uint8_t  g_wasVis[kNparts];
        volatile int g_snapOk = 0;

        volatile int      g_hid = 0;          // our worn bag parts are held off (prop is out)
        volatile uint64_t g_hidGen = 0;       // our life at the hide: a new own life voids it
        volatile int      g_wornHidden = 0;   // the armour rig keeps the bag pair off
        volatile int      g_inMatch = 0;      // the level is live (ext g_bp_inmatch)
        volatile int      g_inEnter = 0;      // inside our EnterBackpack hook

        volatile LONG     g_lock = 0;

        volatile uint32_t g_nEnter = 0, g_nLeave = 0;
        volatile double   g_tEnter = 0.0, g_tLeave = 0.0;
        volatile int      g_srcEnter = 0, g_srcLeave = 0;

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


        void Lock()
        {
            while (InterlockedCompareExchange(&g_lock, 1, 0))
                YieldProcessor();
        }

        void Unlock()
        {
            InterlockedExchange(&g_lock, 0);
        }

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
            if (own) {
                Lock();
                if (!g_hid)
                    WornSnapshot(me);
                Unlock();
            }
            g_inEnter = own;
            g_enterOrig(ctrl, a, b);
            g_inEnter = 0;
            if (own && BagOff(c)) {
                Lock();
                WornOff(me, 1);
                Unlock();
            }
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
                    g_leaveDue = engine::frame::NowMs() + hold;
                    g_leavePend = 1;
                    TO1_LOG("bp: own leave event held %d ms (prop bag finishes its outro, weapons ride it)\n", hold);
                }
                return;     // (a repeat event while held is swallowed)
            }
            g_leaveOrig(ctrl, a);
            if (own && !BagOff(c)) {
                Lock();
                WornOn(me, 1);
                Unlock();
            }
        }

        // ==================================================================================
        //  Weapon reparent / attach (ext BpReparentHook / BpAttachHook / InstallBpEngineHooks)
        // ==================================================================================
        //
        // ReparentWeapons (exe+0xafc740, toBag 1 = the bag coming off) moves the stowed weapons
        // onto the TAB prop's points. The prop points carry the WORN stow itself (BP_PROP_C, the
        // model-space target the ext's backpack_slot2.py solved), so each gun is exactly where the
        // hand-off back will put it. The engine's own instant attach (exe+0x1cd2140) is turned into
        // the blended one (exe+0x1cd2210, 0.2 s) on our own bag-off, so the gun leaves the sling on
        // the very call the bag swaps. The ext hooked the 12 CALL SITES (4 ReparentWeapons + the 8
        // instant attaches inside it); the mod hooks the two FUNCTION BODIES instead -- every
        // caller is caught, and the attach hook is reached through the original reparent call. The
        // `ours` gate keeps every other call a pass-through. t2r-bp-weapons-body.txt = opt-in old
        // behaviour (the weapons stay on the body).

        constexpr uintptr_t kRvaReparent    = addresses::kWeaponReparent;
        constexpr uintptr_t kRvaAttach      = addresses::kWeaponAttach;
        constexpr uintptr_t kRvaAttachBlend = addresses::kWeaponAttachBlend;
        constexpr float     kBlend          = 0.2f;

        // [0] melee (one_hand_attach), [1] targRifle, [2] targRifle2: the worn stow's spot on the
        // prop point (offset' = L^-1 * C_k * the engine's offset; L identity on the shipped props).
        enum StowRow { kStowMelee = 0, kStowRifle = 1, kStowRifle2 = 2 };
        const float kPropC[3][8] = {
            { -0.00218f, +0.01072f, -0.00196f, 1.0f, +0.00308f, +0.00065f, +0.00020f, +1.00000f },
            { +0.00668f, +0.01261f, +0.00756f, 1.0f, +0.02310f, +0.00635f, -0.02769f, +0.99933f },
            { +0.01664f, +0.12143f, +0.07954f, 1.0f, +0.31141f, -0.00968f, -0.03306f, +0.94965f },
        };




        int IsMeleeAp(uint64_t ap)
        {
            return !(ap == SID("targRifle") || ap == SID("targRifle2")
                || ap == SID("targBow") || ap == SID("targFlashlight")
                || ap == SID("targSpinePropAnim"));
        }

        const char* ApName(uint64_t ap)
        {
            static const char* const N[] = {
                "targRifle", "targRifle2", "targBow", "targMelee1h",
                "targOneHandAttach", "targFlashlight", "targSpinePropAnim",
                "leftHand", "rightHand", "targLHand", "targRHand",
                "targLongGunSlotOne", "targLongGunSlotTwo", "targSpineProp",
                "targSpinePropAnimTwo", "thigh_pistol_holster", "gun_holster",
                "machete_holster", "t2r_fc_m", "t2r_fc_g1", "t2r_fc_g2",
                "t2r_fcf_m", "t2r_fcf_g1", "t2r_fcf_g2", "t2r_pt_f",
                "targPistolSlotTwo", "t2r_pistol_second", "t2r_pb_m",
                "t2r_pb_f", "t2r_pt_m", "switch_blade",
            };
            for (unsigned i = 0; i < sizeof N / sizeof *N; i++)
                if (SID(N[i]) == ap)
                    return N[i];
            // (ext fell back to PistGunName / PistSecondNameX -- the unported sidearm feature)
            return "?";
        }

        // {table, id} reference -> process (ext TacHandleProc).
        uint8_t* TacHandleProc(uint8_t* hp)
        {
            const auto* ref = reinterpret_cast<const types::ProcessRef*>(hp);
            if (!ref || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ref), sizeof(types::ProcessRef)))
                return nullptr;
            if (!ref->table || !ref->id
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ref->table), sizeof(types::HandleSlot)))
                return nullptr;
            auto* proc = reinterpret_cast<types::HandleSlot*>(ref->table)->process;
            if (!proc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), sizeof(types::Process))
                || proc->id != ref->id)
                return nullptr;
            return reinterpret_cast<uint8_t*>(proc);
        }

        // One attach point of the prop, validated.
        struct ApPoint {
            const types::AttachEntry* entry = nullptr;
            uint32_t count = 0;
            uint32_t index = 0;
            bool tableOk = false;   // the entry array itself was readable
            explicit operator bool() const { return entry != nullptr; }
        };

        ApPoint FindAp(void* owner, uint64_t ap)
        {
            ApPoint r;
            uint8_t* raw = owner ? TacHandleProc(static_cast<uint8_t*>(owner)) : nullptr;
            auto* prop = reinterpret_cast<types::PropProcess*>(raw);
            if (!prop || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(prop), sizeof(types::PropProcess)))
                return r;
            const auto* sys = prop->attach;
            if (!sys || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(sys), sizeof(types::AttachSystem)))
                return r;
            r.count = sys->count;
            const auto* entries = sys->entries;
            if (!entries || r.count > 512
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(entries),
                    static_cast<size_t>(r.count) * sizeof(types::AttachEntry)))
                return r;
            r.tableOk = true;
            for (uint32_t i = 0; i < r.count; ++i)
                if (entries[i].sid == ap) {
                    r.entry = &entries[i];
                    r.index = i;
                    break;
                }
            return r;
        }

        const types::AttachEntry* ApEntry(void* owner, uint64_t ap)
        {
            return FindAp(owner, ap).entry;
        }

        // Once per attach point: where the gun sits on the bag (log only).
        void LogApDef(void* owner, uint64_t ap)
        {
            static uint64_t seen[8];
            for (int i = 0; i < 8; i++) {
                if (seen[i] == ap)
                    return;
                if (!seen[i]) {
                    seen[i] = ap;
                    break;
                }
            }
            const ApPoint r = FindAp(owner, ap);
            if (!r.tableOk)
                return;
            if (r) {
                const float* l = r.entry->local;
                TO1_LOG("bp: prop attach point %llx (#%u of %u): local pos %.3f %.3f %.3f quat %.3f %.3f %.3f %.3f, +0x28 %08x %08x %08x %08x\n",
                    static_cast<unsigned long long>(ap), r.index, r.count,
                    l[0], l[1], l[2], l[4], l[5], l[6], l[7],
                    r.entry->tail[0], r.entry->tail[1], r.entry->tail[2], r.entry->tail[3]);
                return;
            }
            TO1_LOG("bp: prop attach point %llx is not among the prop's %u attach points - the engine's attach fails there\n",
                static_cast<unsigned long long>(ap), r.count);
        }

        // The prop point carries its own locator on the joint; undo it so the weapon
        // sits exactly on the worn stow's spot (identity on the shipped props).
        bool WornStowOffset(void* owner, uint64_t ap, const float base[8], float out[8])
        {
            const ApPoint r = FindAp(owner, ap);
            if (!r)
                return false;
            const float* l = r.entry->local;
            if (!engine::math::UnitQuat(l + 4))
                return false;
            if (!(std::fabs(l[0]) + std::fabs(l[1]) + std::fabs(l[2]) > 1e-5f
                    || std::fabs(l[7]) < 0.99999f))
                return false;
            const float conj[4] = { -l[4], -l[5], -l[6], l[7] };
            float ip[3], inv[8];
            engine::math::QRotate(conj, l, ip);
            inv[0] = -ip[0]; inv[1] = -ip[1]; inv[2] = -ip[2]; inv[3] = 1.0f;
            inv[4] = conj[0]; inv[5] = conj[1]; inv[6] = conj[2]; inv[7] = conj[3];
            engine::math::XfMul(inv, base, out);
            return true;
        }

        typedef void     (*fn_reparent)(void*, void*, uint64_t, void*, uint64_t, uint64_t);
        typedef uint64_t (*fn_attach)(void*, const char*, int, const char*, void*, uint64_t, void*);
        typedef uint64_t (*fn_attach_bl)(void*, const char*, int, const char*, void*, uint64_t, void*, float, uint64_t);

        volatile int  g_wpnBody = 0;        // t2r-bp-weapons-body.txt: the weapons stay on the body
        volatile int  g_attachBlend = 0;    // inside our own toBag 1 reparent: instant attaches -> blended
        volatile int  g_inAttach = 0;       // re-entry guard: the blend path may reach the instant attach
        volatile int  g_wpnSkip = 0;        // body mode: this bag-off kept the weapons on the body
        volatile LONG g_wlog = 0;
        volatile LONG g_wblend = 0;
        volatile int  g_wblendLast = 0;

        SafetyHookInline g_reparentHook;
        SafetyHookInline g_attachHook;

        uint64_t __fastcall AttachHook(void* w, const char* file, int line, const char* func,
                                       void* owner, uint64_t ap, void* offset)
        {
            if (!g_attachBlend) {
                const uint64_t r = g_attachHook.fastcall<uint64_t>(w, file, line, func, owner, ap, offset);
                if (InterlockedIncrement(&g_wlog) <= 300)
                    TO1_LOG("bp: wpn attach (pass-through, not in our bag-off) weapon %p -> ap %llx %s line %d -> %llu\n",
                        w, static_cast<unsigned long long>(ap), ApName(ap), line,
                        static_cast<unsigned long long>(r & 0xff));
                return r;
            }
            if (g_inAttach)     // re-entry: the blend path reached the instant attach
                return g_attachHook.fastcall<uint64_t>(w, file, line, func, owner, ap, offset);
            float off[8];
            void* useOffset = offset;
            const int k = ap == SID("targRifle") ? kStowRifle : ap == SID("targRifle2") ? kStowRifle2
                : (ap != SID("targBow") && IsMeleeAp(ap)) ? kStowMelee : -1;
            if (k >= 0 && offset
                && engine::ptr::Readable(reinterpret_cast<uintptr_t>(offset), 32)) {
                engine::math::XfMul(kPropC[k], static_cast<const float*>(offset), off);
                float worn[8];
                if (WornStowOffset(owner, ap, off, worn))
                    std::memcpy(off, worn, sizeof worn);
                static volatile LONG nl;
                if (InterlockedIncrement(&nl) <= 30)
                    TO1_LOG("bp: prop %s ap %s: weapon on the worn stow's spot (offset %.3f %.3f %.3f -> %.3f %.3f %.3f)\n",
                        k ? (k == 1 ? "long gun one" : "long gun two") : "melee", ApName(ap),
                        static_cast<const float*>(offset)[0], static_cast<const float*>(offset)[1],
                        static_cast<const float*>(offset)[2], off[0], off[1], off[2]);
                useOffset = off;
            }
            auto blend = reinterpret_cast<fn_attach_bl>(engine::exe::GameModule() + kRvaAttachBlend);
            g_inAttach = 1;
            const uint64_t r = blend(w, file, line, func, owner, ap, useOffset, kBlend, 0);
            g_inAttach = 0;
            TO1_LOG("bp: wpn attach (ours: blended %.2f s) weapon %p -> prop ap %llx %s line %d -> %llu\n",
                kBlend, w, static_cast<unsigned long long>(ap), ApName(ap), line,
                static_cast<unsigned long long>(r & 0xff));
            g_wblendLast = g_wblendLast + 1;
            g_wblend = g_wblend + 1;
            LogApDef(owner, ap);
            return r;
        }

        void __fastcall ReparentHook(void* ctrl, void* prop, uint64_t toBag, void* wpn,
                                     uint64_t f5, uint64_t f6)
        {
            uint8_t* me = nullptr;
            const int own = CtrlIsOwn(static_cast<uint8_t*>(ctrl), &me);
            // ours = OUR look has a per-look prop (read from our player; the ext read the last
            // spawn's player, which could be a puppet's)
            int ours = own && PerLook() && LookProp(PlayerLook(me)) >= 0;
            // ours only while the bag is really coming off: inside our EnterBackpack call (the
            // single-weapon path: the engine's IsInBackpack gate + [c+0x190]); anything else is
            // the engine's own and passes through untouched
            if (ours && static_cast<uint8_t>(toBag) && !g_inEnter
                && !BagOff(static_cast<uint8_t*>(ctrl)))
                ours = 0;
            if (InterlockedIncrement(&g_wlog) <= 300
                || (static_cast<uint8_t>(toBag) && ours))
                TO1_LOG("bp: wpn reparent from exe+%llx toBag %d weapon %p flags %d %d own %d ours %d in-enter %d bag-off %d%s\n",
                    static_cast<unsigned long long>(
                        reinterpret_cast<uintptr_t>(__builtin_return_address(0)) - engine::exe::GameModule()),
                    static_cast<int>(static_cast<uint8_t>(toBag)), wpn,
                    static_cast<int>(static_cast<uint8_t>(f5)),
                    static_cast<int>(static_cast<uint8_t>(f6)), own, ours, g_inEnter,
                    BagOff(static_cast<uint8_t*>(ctrl)) ? 1 : 0,
                    static_cast<uint8_t>(toBag) && ours && !g_wpnBody
                        ? " -> blended attaches onto the bag" : " -> engine as is");
            if (g_wpnBody) {
                if (static_cast<uint8_t>(toBag)) {
                    if (ours) {
                        g_wpnSkip = 1;
                        return;
                    }
                    g_wpnSkip = 0;
                } else if (g_wpnSkip && own) {
                    g_wpnSkip = 0;
                    return;
                }
                g_reparentHook.fastcall<void>(ctrl, prop, toBag, wpn, f5, f6);
                return;
            }
            if (static_cast<uint8_t>(toBag) && ours) {
                if (!wpn)
                    g_wblendLast = 0;
                g_attachBlend = 1;
                g_reparentHook.fastcall<void>(ctrl, prop, toBag, wpn, f5, f6);
                g_attachBlend = 0;
                return;
            }
            g_reparentHook.fastcall<void>(ctrl, prop, toBag, wpn, f5, f6);
        }

        // ==================================================================================
        //  ps57 put-away refusal (ext g_bp57RefuseF / CurrentWeapon / IsCode)
        // ==================================================================================

        uint64_t g_refuseF = 0;     // ps57: last frame a duel keep / melee hold refused our put-away


    }

    // ---------------------------------------------------------------------------------------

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

    uint8_t* CtrlOwn()
    {
        return CtrlOf(Me());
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
                && prop->process.id == ctrl->handleId)
                s.vis = prop->visible != 0;
        }
        return s;
    }

    bool Hid()          { return g_hid != 0; }
    bool WornHidden()   { return g_wornHidden != 0; }

    uint64_t LifeId()   { return g_spawnedFrame; }
    void     BumpLife() { ++g_spawnedFrame; if (!g_spawnedFrame) g_spawnedFrame = 1; }

    uint32_t EnterCount() { return g_nEnter; }
    uint32_t LeaveCount() { return g_nLeave; }
    double   EnterMs()    { return g_tEnter; }
    double   LeaveMs()    { return g_tLeave; }
    int      EnterSrc()   { return g_srcEnter; }
    int      LeaveSrc()   { return g_srcLeave; }

    void SetInMatch(bool inMatch) { g_inMatch = inMatch ? 1 : 0; }

    int PartCount() { return kNparts; }

    StringId64 PartSid(int i)
    {
        if (i < 0 || i >= kNparts)
            return 0;
        if (!g_partSid[i])
            g_partSid[i] = SID(kParts[i]);
        return g_partSid[i];
    }

    bool HeldGenOk() { return g_hidGen == g_spawnedFrame; }

    void ClearHeld()
    {
        Lock();
        g_hid = 0;
        g_wornHidden = 0;
        Unlock();
    }

    void HideWornNow(uint8_t* me)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc)
            return;
        for (int i = 0; i < kNparts; i++)
            if (g_present[i])
                engine::object::HideMesh(dc, PartSid(i));
    }

    void WornSnapshot(uint8_t* me)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        g_snapOk = 0;
        if (!dc)
            return;
        for (int i = 0; i < kNparts; i++) {
            if (!g_partSid[i])
                g_partSid[i] = SID(kParts[i]);
            const int idx = engine::object::MeshIndex(dc, g_partSid[i]);
            g_present[i] = idx >= 0 ? 1 : 0;
            g_wasVis[i] = (idx >= 0 && !engine::object::MeshHidden(dc, idx)) ? 1 : 0;
        }
        g_snapOk = 1;
    }

    void WornOff(uint8_t* me, int src)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc || g_hid)
            return;
        if (src != 1) {
            WornSnapshot(me);
            g_snapOk = 0;   // the poll runs after the engine's enter: its own sid is hidden
        }
        int n = 0;
        for (int i = 0; i < kNparts; i++) {
            if (!g_present[i])
                continue;
            engine::object::HideMesh(dc, g_partSid[i]);
            n++;
        }
        g_hidGen = g_spawnedFrame;
        g_hid = 1;
        g_wornHidden = 1;
        g_tEnter = engine::frame::NowMs();
        g_srcEnter = src;
        g_nEnter = g_nEnter + 1;
    }

    void WornOn(uint8_t* me, int src)
    {
        if (!g_hid)
            return;
        g_hid = 0;
        g_wornHidden = 0;
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc)
            return;
        uint8_t want[kNparts];
        for (int i = 0; i < kNparts; i++)
            want[i] = (g_present[i] && g_wasVis[i]) ? 1 : 0;
        // The armour rig's pushed / original pair wins where it is live: a copy bought in the
        // menu shows after the leave, not the part that was on at the enter (ext BpWornOn).
        const int li = armor_rig::OwnLook();
        const int rig = li >= 0 && li < armor_rig::kRigN
            && armor_rig::OwnProbed() && armor_rig::OwnFail() < 3;
        if (rig)
            for (int k = 0; k < armor_rig::kBodyN; k++) {
                const armor_rig::BodyPair* b = armor_rig::BodyAt(armor_rig::kUs, li, k);
                if (!b || !b->orig || !armor_rig::OwnBodyOk(k))
                    continue;
                const int on = (armor_rig::OwnWant() & b->mask) != 0;
                for (int i = 0; i < kNparts; i++) {
                    if (!g_present[i])
                        continue;
                    if (std::strcmp(kParts[i], b->copy) == 0)
                        want[i] = static_cast<uint8_t>(on);
                    else if (std::strcmp(kParts[i], b->orig) == 0)
                        want[i] = static_cast<uint8_t>(!on);
                }
            }
        int n = 0;
        for (int i = 0; i < kNparts; i++) {
            if (!g_present[i])
                continue;
            if (want[i]) {
                engine::object::ShowMesh(dc, g_partSid[i]);
                n++;
            } else if (rig || g_snapOk) {
                engine::object::HideMesh(dc, g_partSid[i]);   // the engine's leave shows the original even when the twin's copy is worn
            }
            // (no snapshot and no rig: what was on is unknown for the engine's own sid -- its
            // leave already showed it, left as is)
        }
        g_tLeave = engine::frame::NowMs();
        g_srcLeave = src;
        g_nLeave = g_nLeave + 1;
    }

    void ReapplyRig()
    {
        // ext BpReapplyRig: re-apply the armour rig's pushed / original pair of every body part
        // of our own twin from its last mask. A no-op while the rig is unprobed (the armour-visual
        // driver is not ported, so this stays inert).
        const int li = armor_rig::OwnLook();
        if (li < 0 || li >= armor_rig::kRigN || !armor_rig::OwnProbed()
            || armor_rig::OwnFail() >= 3)
            return;
        armor_rig::BodyApply(armor_rig::kUs, SID("player"), li, armor_rig::OwnWant(),
            armor_rig::OwnBodyOkArr());
    }

    // ---- the weapon reparent / attach (ext BpReparentHook / BpAttachHook) ------------------

    bool WpnBody() { return g_wpnBody != 0; }
    int  WpnHooks() { return (g_hooks & 2) ? 2 : 0; }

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
        const uint64_t now = GetTickCount64();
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
        if (!menu && engine::frame::NowMs() < g_leaveDue)
            return;
        g_leavePend = 0;
        const int was = BagOff(c) ? 1 : 0;
        g_leaveOrig(c, g_leaveArg);
        if (was && !BagOff(c)) {
            Lock();
            WornOn(me, 1);
            Unlock();
        }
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
        // The weapon reparent / attach FUNCTION BODIES (ext InstallBpEngineHooks weapon sites).
        if (!(g_hooks & 2)) {
            g_wpnBody = engine::exe_side::Exists("t2r-bp-weapons-body.txt") ? 1 : 0;
            void* rp = reinterpret_cast<void*>(exe + kRvaReparent);
            void* at = reinterpret_cast<void*>(exe + kRvaAttach);
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(rp), 16)
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(at), 16)) {
                TO1_LOG("bp: weapon reparent / attach RVAs unreadable - not hooked, the engine's own instant attaches run\n");
            } else {
                g_reparentHook = safetyhook::create_inline(rp, reinterpret_cast<void*>(&ReparentHook));
                g_attachHook   = safetyhook::create_inline(at, reinterpret_cast<void*>(&AttachHook));
                if (static_cast<bool>(g_reparentHook) && static_cast<bool>(g_attachHook)) {
                    g_hooks |= 2;
                    TO1_LOG("bp: weapon reparent (exe+%llx) + attach (exe+%llx) hooked; slung weapons %s\n",
                        static_cast<unsigned long long>(kRvaReparent),
                        static_cast<unsigned long long>(kRvaAttach),
                        g_wpnBody
                            ? "stay on the body (t2r-bp-weapons-body.txt)"
                            : "go onto the bag as in SP, blended 0.2 s from the sling on the enter call");
                } else {
                    TO1_LOG("bp: weapon reparent / attach inline hook failed - the engine's own instant attaches run\n");
                }
            }
        }
    }

    void Reset()
    {
        Lock();
        g_hid = 0;
        g_hidGen = 0;
        g_wornHidden = 0;
        g_inMatch = 0;
        g_inEnter = 0;
        g_snapOk = 0;
        for (int i = 0; i < kNparts; i++) {
            g_present[i] = 0;
            g_wasVis[i] = 0;
        }
        g_nEnter = 0;
        g_nLeave = 0;
        g_tEnter = 0.0;
        g_tLeave = 0.0;
        g_srcEnter = 0;
        g_srcLeave = 0;
        g_leavePend = 0;
        g_leaveArg = 0;
        g_leaveDue = 0.0;
        g_leaveGen = 0;
        g_attachBlend = 0;
        g_inAttach = 0;
        g_wpnSkip = 0;
        g_refuseF = 0;
        Unlock();
    }

}
