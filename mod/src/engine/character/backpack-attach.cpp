// The weapon reparent / attach hooks of the TAB hand-off (ext BpReparentHook /
// BpAttachHook / InstallBpEngineHooks weapon sites).
//
// ReparentWeapons (toBag 1 = the bag coming off) moves the stowed weapons onto
// the TAB prop's points. The prop points carry the WORN stow itself, so each gun
// is exactly where the hand-off back will put it. The engine's instant attach is
// turned into the blended one on our own bag-off, so the gun leaves the sling on
// the very call the bag swaps. The ext hooked 12 call sites; the mod hooks the
// two function bodies instead -- every caller is caught. t2r-bp-weapons-body.txt
// is the opt-in old behaviour (the weapons stay on the body).

#include "backpack-attach.hpp"

#include "backpack-internal.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/process.hpp"
#include "engine/types/prop.hpp"
#include "log.hpp"
#include "net/match/weapons/sidearm-points.hpp"
#include "sid/sid-name.hpp"
#include "sid/sid.hpp"

#include <safetyhook.hpp>

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstring>

namespace engine::backpack_prop::attach {

    namespace {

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
            // ext PistGunName / PistSecondNameX: the sidearm point tables.
            if (const char* n = net::match::weapons::sidearm_points::PointName(ap))
                return n;
            return "?";
        }

        bool BagOff(uint8_t* ctrl)
        {
            return ctrl && reinterpret_cast<types::BackpackAnimCtrl*>(ctrl)->active != 0;
        }

        // {table, id} reference -> process (ext TacHandleProc).
        uint8_t* TacHandleProc(uint8_t* hp)
        {
            const auto* ref = reinterpret_cast<const types::ProcessRef*>(hp);
            if (!ref || !engine::ptr::Readable(ref))
                return nullptr;
            if (!ref->table || !ref->id
                || !engine::ptr::Readable(ref->table, sizeof(types::HandleSlot)))
                return nullptr;
            auto* proc = reinterpret_cast<types::HandleSlot*>(ref->table)->process;
            if (!proc || !engine::ptr::Readable(proc) || proc->id != ref->id)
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
            if (!prop || !engine::ptr::Readable(prop))
                return r;
            const auto* sys = prop->attach;
            if (!sys || !engine::ptr::Readable(sys))
                return r;
            r.count = sys->count;
            const auto* entries = sys->entries;
            if (!entries || r.count > 512
                || !engine::ptr::Readable(entries, static_cast<size_t>(r.count) * sizeof(types::AttachEntry)))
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

        // The known attach-point name, else the SID database's name or a clearly
        // prefixed unknown.
        const char* ApLabel(uint64_t ap, char* buf, size_t cap)
        {
            const char* n = ApName(ap);
            return n[0] == '?' ? engine::sid::NameOrUnknown(ap, buf, cap) : n;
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
                char label[64];
                TO1_LOG("bp: prop attach point %s (#%u of %u): local pos %.3f %.3f %.3f quat %.3f %.3f %.3f %.3f, +0x28 %08x %08x %08x %08x\n",
                    ApLabel(ap, label, sizeof label), r.index, r.count,
                    l[0], l[1], l[2], l[4], l[5], l[6], l[7],
                    r.entry->tail[0], r.entry->tail[1], r.entry->tail[2], r.entry->tail[3]);
                return;
            }
            char label[64];
            TO1_LOG("bp: prop attach point %s is not among the prop's %u attach points - the engine's attach fails there\n",
                ApLabel(ap, label, sizeof label), r.count);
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
            if (!(::engine::math::Abs(l[0]) + ::engine::math::Abs(l[1]) + ::engine::math::Abs(l[2]) > 1e-5f
                    || ::engine::math::Abs(l[7]) < 0.99999f))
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

        volatile int  g_wpnBody = 0;        // the weapons stay on the body
        volatile int  g_attachBlend = 0;    // inside our own toBag 1 reparent: instant attaches -> blended
        volatile int  g_inAttach = 0;       // re-entry guard: the blend path may reach the instant attach
        volatile int  g_wpnSkip = 0;        // body mode: this bag-off kept the weapons on the body
        volatile LONG g_wlog = 0;
        volatile LONG g_wblend = 0;
        volatile int  g_wblendLast = 0;
        volatile int  g_wpnHooks = 0;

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
            if (k >= 0 && offset && engine::ptr::Readable(offset, 32)) {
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
            const auto blend = engine::exe::Function<fn_attach_bl>(addresses::kWeaponAttachBlend);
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
            const int own = detail::OwnCtrl(static_cast<uint8_t*>(ctrl), &me);
            // ours = OUR look has a per-look prop (read from our player; the ext read the last
            // spawn's player, which could be a puppet's)
            int ours = own && PerLook() && LookProp(PlayerLook(me)) >= 0;
            // ours only while the bag is really coming off: inside our EnterBackpack call (the
            // single-weapon path: the engine's IsInBackpack gate + the controller's active byte)
            if (ours && static_cast<uint8_t>(toBag) && !detail::InEnter()
                && !BagOff(static_cast<uint8_t*>(ctrl)))
                ours = 0;
            if (InterlockedIncrement(&g_wlog) <= 300
                || (static_cast<uint8_t>(toBag) && ours))
                TO1_LOG("bp: wpn reparent from exe+%llx toBag %d weapon %p flags %d %d own %d ours %d in-enter %d bag-off %d%s\n",
                    static_cast<unsigned long long>(
                        reinterpret_cast<uintptr_t>(__builtin_return_address(0)) - engine::exe::GameModule()),
                    static_cast<int>(static_cast<uint8_t>(toBag)), wpn,
                    static_cast<int>(static_cast<uint8_t>(f5)),
                    static_cast<int>(static_cast<uint8_t>(f6)), own, ours, detail::InEnter(),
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

    } // namespace

    void Install()
    {
        if (g_wpnHooks)
            return;
        g_wpnBody = engine::exe_side::Exists("t2r-bp-weapons-body.txt") ? 1 : 0;
        uint8_t* rp = engine::exe::At(addresses::kWeaponReparent);
        uint8_t* at = engine::exe::At(addresses::kWeaponAttach);
        if (!engine::ptr::Readable(rp, 16) || !engine::ptr::Readable(at, 16)) {
            TO1_LOG("bp: weapon reparent / attach RVAs unreadable - not hooked, the engine's own instant attaches run\n");
            return;
        }
        g_reparentHook = safetyhook::create_inline(rp, reinterpret_cast<void*>(&ReparentHook));
        g_attachHook = safetyhook::create_inline(at, reinterpret_cast<void*>(&AttachHook));
        if (!static_cast<bool>(g_reparentHook) || !static_cast<bool>(g_attachHook)) {
            TO1_LOG("bp: weapon reparent / attach inline hook failed - the engine's own instant attaches run\n");
            return;
        }
        g_wpnHooks = 1;
        TO1_LOG("bp: weapon reparent (exe+%llx) + attach (exe+%llx) hooked; slung weapons %s\n",
            static_cast<unsigned long long>(addresses::kWeaponReparent),
            static_cast<unsigned long long>(addresses::kWeaponAttach),
            g_wpnBody
                ? "stay on the body (t2r-bp-weapons-body.txt)"
                : "go onto the bag as in SP, blended 0.2 s from the sling on the enter call");
    }

    bool WpnBody() { return g_wpnBody != 0; }
    int  WpnHooks() { return g_wpnHooks; }

    void Reset()
    {
        g_attachBlend = 0;
        g_inAttach = 0;
        g_wpnSkip = 0;
    }

} // namespace engine::backpack_prop::attach
