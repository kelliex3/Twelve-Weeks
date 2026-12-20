// net-hooks-guards.cpp - puppet guards, engine validity guards and joint guards
// (split from net-hooks.cpp).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/process.hpp"

#include <bit>
#include <cstring>

namespace net::hooks {

    namespace {

        using ::engine::types::ApproxPathManager;
        using ::engine::types::CompositeBody;
        using ::engine::types::CompositeBodyRecord;
        using ::engine::types::FootPlantParams;
        using ::engine::types::JointCache;
        using ::engine::types::LegModifier;
        using ::engine::types::Process;
        using ::engine::types::PuppetRoot;

        SafetyHookInline g_hkCompositeMotionApply;
        char __fastcall hk_CompositeMotionApply(uintptr_t compositeBody, uintptr_t a2, uintptr_t a3)
        {
            if (!compositeBody ||
                reinterpret_cast<CompositeBody*>(compositeBody)->owner == 0)
                return 0;
            return g_hkCompositeMotionApply.unsafe_fastcall<char>(compositeBody, a2, a3);
        }

        SafetyHookInline g_hkAnimLayerCurInst;
        uintptr_t __fastcall hk_AnimLayerCurInst(uintptr_t animStateLayer)
        {
            if (!animStateLayer)
                return 0;
            return g_hkAnimLayerCurInst.unsafe_fastcall<uintptr_t>(animStateLayer);
        }

        SafetyHookInline g_hkJointLocator;
        SafetyHookInline g_hkJointEval;
        volatile long    g_dJointOob = 0;   // times a bad joint index was intercepted
        alignas(32) float g_identityLocator[8] = { 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f };

        bool JointIdxOk(uintptr_t jointCache, unsigned int idx)
        {
            if (!jointCache) return false;
            const uint64_t n = reinterpret_cast<JointCache*>(jointCache)->jointCount;
            return n != 0 && static_cast<uint64_t>(idx) < n;
        }

        void NoteJointOob(unsigned int idx, uintptr_t jointCache)
        {
            const long hits = _InterlockedIncrement(&g_dJointOob);
            if (hits == 1 || (hits % 600) == 0) {   // once, then ~once per 10s of a 60Hz offender
                const uint64_t n = jointCache ? reinterpret_cast<JointCache*>(jointCache)->jointCount : 0;
                TO1_LOG("[JOINTGUARD] blocked out-of-range joint %u (cache has %llu joints) (%ld total)\n",
                    idx, static_cast<unsigned long long>(n), hits);
            }
        }

        uintptr_t __fastcall hk_JointLocator(uintptr_t jointCache, unsigned int jointIdx, double blend)
        {
            if (JointIdxOk(jointCache, jointIdx))
                return g_hkJointLocator.unsafe_fastcall<uintptr_t>(jointCache, jointIdx, blend);
            NoteJointOob(jointIdx, jointCache);
            return reinterpret_cast<uintptr_t>(g_identityLocator);
        }

        uintptr_t __fastcall hk_JointEval(uintptr_t jointCache, unsigned int jointIdx, double blend)
        {
            if (JointIdxOk(jointCache, jointIdx))
                return g_hkJointEval.unsafe_fastcall<uintptr_t>(jointCache, jointIdx, blend);
            NoteJointOob(jointIdx, jointCache);
            return 0;
        }

        //  PUPPET GUARDS
        NetPlayer* LivePuppet(uintptr_t npc)
        {
            if (!npc || !net::session::IsConnected()) return nullptr;
            NetPlayer* p = detail::RemoteByPtr(npc);
            return (p && !p->dead && !p->EngineOwned()) ? p : nullptr;
        }

        enum GuardId {
            kGuardRoot, kGuardTeleport, kGuardLegIk, kGuardFootPlant,
            kGuardPathTap, kGuardHandle, kGuardComposite, kGuardCount
        };
        volatile long g_guardHits[kGuardCount] = {};

        bool GuardHit(GuardId id, long every = 0)
        {
            const long n = _InterlockedIncrement(&g_guardHits[id]);
            return n == 1 || (every > 0 && (n % every) == 0);
        }

        SafetyHookInline g_hkUpdateRootLocator;

        void __fastcall hk_UpdateRootLocator(uintptr_t npc)
        {
            if (LivePuppet(npc)) {
                // puppet root locator: the engine copy of +0x130 into +0x1E20 is ours alone
                auto* root = reinterpret_cast<PuppetRoot*>(npc);
                memcpy(root->dst, root->src, sizeof root->dst);
                if (GuardHit(kGuardRoot))
                    TO1_LOG("[GUARD] puppet root-locator is ours alone now\n");
                return;
            }
            g_hkUpdateRootLocator.fastcall<void>(npc);
        }

        SafetyHookInline g_hkTeleportToBoundFrame;
        thread_local int t_puppetTeleportAllowed = 0;

        void __fastcall hk_TeleportToBoundFrame(uintptr_t npc, uintptr_t bf,
            uint32_t a3, char a4, uint8_t a5)
        {
            if (!t_puppetTeleportAllowed) {
                if (const NetPlayer* p = LivePuppet(npc)) {
                    if (GuardHit(kGuardTeleport, 60))
                        TO1_LOG("[GUARD] blocked an engine teleport of slot %d\n", p->netSlot);
                    return;
                }
            }
            g_hkTeleportToBoundFrame.fastcall<void>(npc, bf, a3, a4, a5);
        }

        SafetyHookInline g_hkNpcLegIkMode;

        int __fastcall hk_NpcLegIkMode(uintptr_t legMod, float* outBlendTime)
        {
            uintptr_t npc = 0;
            if (legMod) {
                auto* lm = reinterpret_cast<LegModifier*>(legMod);
                auto* h = lm->handleSlot;
                const uint32_t id = lm->id;
                if (h && id) {
                    const uintptr_t owner = reinterpret_cast<uintptr_t>(h->process);
                    if (owner && reinterpret_cast<Process*>(owner)->id == id) npc = owner;
                }
            }

            if (LivePuppet(npc)) {
                if (outBlendTime) *outBlendTime = 0.2f;   // the engine's default, 0x1406A31C0
                if (GuardHit(kGuardLegIk))
                    TO1_LOG("[GUARD] puppet leg-IK mode forced to 0\n");
                return 0;
            }
            return g_hkNpcLegIkMode.fastcall<int>(legMod, outBlendTime);
        }

        SafetyHookInline g_hkNpcFootPlantParams;

        uintptr_t __fastcall hk_NpcFootPlantParams(uintptr_t out, uintptr_t npc)
        {
            if (out && LivePuppet(npc)) {
                auto* p = reinterpret_cast<FootPlantParams*>(out);
                p->weight = std::bit_cast<uint32_t>(0.0f);
                p->blend  = std::bit_cast<uint32_t>(0.2f);
                p->field08 = 0;
                p->field0C = 0;
                p->exit   = std::bit_cast<uint32_t>(0.05f);
                if (GuardHit(kGuardFootPlant))
                    TO1_LOG("[GUARD] puppet foot-plant IK weight forced to 0\n");
                return out;
            }
            return g_hkNpcFootPlantParams.fastcall<uintptr_t>(out, npc);
        }

        //  ENGINE VALIDITY GUARDS
        SafetyHookInline g_hkApproxPathUsesTap;

        __int64 __fastcall hk_ApproxPathUsesTap(uintptr_t mgr, int16_t* handle,
            uintptr_t navHandle, uint8_t* outUsesTap)
        {
            bool bad = (!mgr || !handle);
            if (!bad) {
                __try {
                    const uintptr_t mask = reinterpret_cast<ApproxPathManager*>(mgr)->mask;
                    if (mask < 0x10000ull || mask > 0x7FFFFFFFFFFFull) bad = true;
                    else if (*handle < 0 && static_cast<uint16_t>(*handle) != 0xFFFF) bad = true;
                }
                __except (EXCEPTION_EXECUTE_HANDLER) { bad = true; }
            }

            if (bad) {
                if (GuardHit(kGuardPathTap, 300))
                    TO1_LOG("[GUARD] blocked ApproxPathUsesTap on a bad manager/handle\n");
                return 0;
            }
            return g_hkApproxPathUsesTap.fastcall<__int64>(mgr, handle, navHandle, outUsesTap);
        }

        SafetyHookInline g_hkCompositeBindPhysFx;

        void __fastcall hk_CompositeBindPhysFx(uintptr_t compositePtr)
        {
            if (!compositePtr) return;

            auto* composite = reinterpret_cast<CompositeBody*>(compositePtr);
            const uint32_t  count = composite->count;
            const uint32_t  cap = composite->cap;
            const uintptr_t records = composite->records;
            const uintptr_t bodies = composite->bodies;
            const uintptr_t joints = composite->joints;

            // joints == 0 already makes the whole loop body a no-op (0x141E0796C).
            if (count && joints) {
                const char* why = nullptr;
                uint32_t    badIndex = 0;

                if (!records)         why = "record array is null";
                else if (!bodies)     why = "body array is null";
                else if (count > cap) why = "numBodies exceeds maxBodies";
                else {
                    auto* bodyRecords = reinterpret_cast<CompositeBodyRecord*>(bodies);
                    for (uint32_t i = 0; i < count; ++i) {
                        const uint32_t r = bodyRecords[i].recordIndex;
                        if (r >= cap) { why = "recordIndex out of range"; badIndex = r; break; }
                    }
                }

                if (why) {
                    if (GuardHit(kGuardComposite, 100))
                        TO1_LOG("[PHYSFX] composite %p rejected: %s "
                            "(n=%u cap=%u records=%p bodies=%p owner=%p idx=%u)\n",
                            reinterpret_cast<void*>(composite), why, count, cap,
                            reinterpret_cast<void*>(records), reinterpret_cast<void*>(bodies),
                            reinterpret_cast<void*>(composite->owner), badIndex);
                    return;
                }
            }

            g_hkCompositeBindPhysFx.unsafe_fastcall<void>(composite);
        }

        SafetyHookInline g_hkHandleResolve;

        uintptr_t __fastcall hk_HandleResolve(const uint32_t* handle)
        {
            if (handle && *handle > 0x1FFFu) {
                if (GuardHit(kGuardHandle, 500))
                    TO1_LOG("[GUARD] rejected out-of-range rigid-body handle index %u\n", *handle);
                return 0;
            }
            return g_hkHandleResolve.fastcall<uintptr_t>(handle);
        }

    } // namespace

    PuppetTeleportScope::PuppetTeleportScope() { ++t_puppetTeleportAllowed; }
    PuppetTeleportScope::~PuppetTeleportScope() { --t_puppetTeleportAllowed; }

    void InstallGuardHooks()
    {
        g_hkCompositeMotionApply = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookCompositeMotionApply),
            reinterpret_cast<void*>(hk_CompositeMotionApply));
        g_hkAnimLayerCurInst = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookAnimLayerCurInst),
            reinterpret_cast<void*>(hk_AnimLayerCurInst));
        g_dJointOob = 0;
        g_hkJointLocator = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookJointLocator),
            reinterpret_cast<void*>(hk_JointLocator));
        g_hkJointEval = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookJointEval),
            reinterpret_cast<void*>(hk_JointEval));

        for (int i = 0; i < kGuardCount; ++i) g_guardHits[i] = 0;
        g_hkUpdateRootLocator = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookUpdateRootLocator),
            reinterpret_cast<void*>(hk_UpdateRootLocator));
        g_hkTeleportToBoundFrame = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookTeleportToBoundFrame),
            reinterpret_cast<void*>(hk_TeleportToBoundFrame));
        g_hkNpcLegIkMode = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookNpcLegIkMode),
            reinterpret_cast<void*>(hk_NpcLegIkMode));
        g_hkNpcFootPlantParams = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookNpcFootPlantParams),
            reinterpret_cast<void*>(hk_NpcFootPlantParams));
        g_hkApproxPathUsesTap = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookApproxPathUsesTap),
            reinterpret_cast<void*>(hk_ApproxPathUsesTap));
        g_hkCompositeBindPhysFx = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookCompositeBindPhysFx),
            reinterpret_cast<void*>(hk_CompositeBindPhysFx));
        g_hkHandleResolve = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookHandleResolve),
            reinterpret_cast<void*>(hk_HandleResolve));
    }

    void RemoveGuardHooks()
    {
        g_hkCompositeMotionApply.reset();
        g_hkAnimLayerCurInst.reset();
        g_hkJointLocator.reset();
        g_hkJointEval.reset();
        g_hkApproxPathUsesTap.reset();
        g_hkUpdateRootLocator.reset();
        g_hkTeleportToBoundFrame.reset();
        g_hkHandleResolve.reset();
        g_hkCompositeBindPhysFx.reset();
        g_hkNpcLegIkMode.reset();
        g_hkNpcFootPlantParams.reset();
    }

} // namespace net::hooks
