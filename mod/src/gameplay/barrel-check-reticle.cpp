// barrel-check-reticle.cpp - the reticle presentation override of the barrel check
// (the screen-position hook, its blend, the grey mode and the composite origin).
// Part of the barrel check (tools/ext/barrel_check.c); the public surface is
// barrel-check.hpp.

#include "engine/core/math.hpp"
#include "barrel-check-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/script/script.hpp"
#include "engine/types/widget.hpp"
#include "engine/script/ui/gui2-low.hpp"
#include "engine/types/color.hpp"
#include "engine/render/draw.hpp"
#include "engine/render/debugdraw.hpp"
#include "engine/script/world/meshray.hpp"
#include "sid/sid.hpp"
#include "sid/sidbase.hpp"
#include "net-gui2.hpp"
#include "log.hpp"

#include <safetyhook.hpp>

#include <atomic>
#include <bit>
#include <cmath>
#include <intrin.h>
#include <iterator>
#include <mutex>

namespace gameplay::barrelcheck {
    namespace detail {

        constexpr float kReticleBlendInTime     = 0.12f;
        constexpr float kReticleBlendOutTime    = 0.10f;

        std::atomic<uint64_t> s_reticleOverride{ 0 };
        std::atomic<uint32_t> s_reticleStrength{ 0 };
        std::atomic<uint32_t> s_displaceAllowed{ 1 };
        SafetyHookInline s_hkReticlePos;

        float   s_reticleBlendT = 0.0f;
        Vector2 s_reticleTarget{};

        bool RetAddrIsReticleUpdate(uintptr_t ret)
        {
            const uintptr_t rva = ret - g_base;
            for (const auto& f : engine::addresses::kReticleUpdate) {
                if (rva >= f.begin && rva < f.end)
                    return true;
            }
            return false;
        }

        __declspec(noinline) float* __fastcall hk_ReticleScreenPos(float* ctrl, float* out)
        {
            const uintptr_t ret = reinterpret_cast<uintptr_t>(_ReturnAddress());
            float* r = s_hkReticlePos.fastcall<float*>(ctrl, out);
            if (!RetAddrIsReticleUpdate(ret))
                return r;
            const uint64_t packed = s_reticleOverride.load(std::memory_order_relaxed);
            const uint32_t sbits  = s_reticleStrength.load(std::memory_order_relaxed);
            if (packed && sbits && r &&
                s_displaceAllowed.load(std::memory_order_relaxed)) {
                const float st = std::bit_cast<float>(sbits);
                const float tx = std::bit_cast<float>(static_cast<uint32_t>(packed));
                const float ty = std::bit_cast<float>(static_cast<uint32_t>(packed >> 32));
                const float dx = (tx - r[0]) * st;
                const float dy = (ty - r[1]) * st;
                if (::engine::math::IsFinite(dx) && ::engine::math::IsFinite(dy)) {
                    r[0] += dx;
                    r[1] += dy;
                }
            }
            return r;
        }

        void EnsureReticleHook()
        {
            static bool attempted = false;
            if (attempted) return;
            attempted = true;
            void* target = engine::exe::At(engine::addresses::kReticleScreenPos);
            s_hkReticlePos = safetyhook::create_inline(
                target, reinterpret_cast<void*>(hk_ReticleScreenPos));
            TO1_LOG("[BARREL] reticle screen-pos hook (rva 0x%llx): %s\n",
                static_cast<unsigned long long>(engine::addresses::kReticleScreenPos),
                s_hkReticlePos ? "installed" : "FAILED");
        }

        void ClearReticleOverride()
        {
            s_reticleBlendT = 0.0f;
            s_reticleStrength.store(0, std::memory_order_relaxed);
            s_reticleOverride.store(0, std::memory_order_relaxed);
        }

        void UpdateReticleBlend(float dt, bool wantOverride, const Vector2& target)
        {
            if (wantOverride)
                s_reticleTarget = target;

            if (wantOverride)
                s_reticleBlendT += dt / kReticleBlendInTime;
            else
                s_reticleBlendT -= dt / kReticleBlendOutTime;
            if (s_reticleBlendT < 0.0f) s_reticleBlendT = 0.0f;
            if (s_reticleBlendT > 1.0f) s_reticleBlendT = 1.0f;

            if (s_reticleBlendT <= 0.0f) {
                s_reticleStrength.store(0, std::memory_order_relaxed);
                s_reticleOverride.store(0, std::memory_order_relaxed);
                return;
            }

            const float t = s_reticleBlendT;
            const float eased = t * t * (3.0f - 2.0f * t);
            const uint64_t packed =
                static_cast<uint64_t>(std::bit_cast<uint32_t>(s_reticleTarget.x)) |
                (static_cast<uint64_t>(std::bit_cast<uint32_t>(s_reticleTarget.y)) << 32);
            s_reticleOverride.store(packed, std::memory_order_relaxed);
            s_reticleStrength.store(std::bit_cast<uint32_t>(eased),
                std::memory_order_relaxed);
        }

        constexpr int kReticleStateHookCount =
            int(sizeof(engine::addresses::kReticleUpdate) / sizeof engine::addresses::kReticleUpdate[0]);

        constexpr float kReticleGrey[4]  = { 0.70f, 0.70f, 0.70f, 0.80f };
        constexpr float kReticleWhite[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

        SafetyHookInline s_hkReticleState[kReticleStateHookCount];
        std::atomic<uintptr_t> s_reticleNode{ 0 };
        std::atomic<uint64_t>  s_reticleNodeStamp{ 0 };
        std::atomic<uint64_t>  s_tickStamp{ 0 };
        uintptr_t s_greyedNode = 0;
        float     s_greyedOrig[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

        using SetColorFn = void(__fastcall*)(uintptr_t, const float*);

        void RecomputeReticleCompositeOrigin(uintptr_t node);

        template <int N>
        uint64_t __fastcall hk_ReticleStateUpdate(uintptr_t node, uint64_t a2, uint64_t a3, uint64_t a4)
        {
            s_reticleNode.store(node, std::memory_order_release);
            s_reticleNodeStamp.store(s_tickStamp.load(std::memory_order_relaxed),
                std::memory_order_release);
            if (node) {
                const auto* v = reinterpret_cast<const engine::types::WidgetView*>(node);
                const float aIn = v->ownAlpha;
                s_displaceAllowed.store(aIn > 0.01f ? 1u : 0u,
                    std::memory_order_relaxed);
            }
            const uint64_t r = s_hkReticleState[N].fastcall<uint64_t>(node, a2, a3, a4);
            s_displaceAllowed.store(1, std::memory_order_relaxed);
            if (node &&
                net::gui2::GetReticleMode() == net::gui2::ReticleMode::MovingReticle)
                RecomputeReticleCompositeOrigin(node);
            return r;
        }

        void EnsureReticleNodeHooks()
        {
            static bool attempted = false;
            if (attempted) return;
            attempted = true;
            using StateFn = uint64_t(__fastcall*)(uintptr_t, uint64_t, uint64_t, uint64_t);
            constexpr StateFn thunks[kReticleStateHookCount] = {
                hk_ReticleStateUpdate<0>, hk_ReticleStateUpdate<1>,
                hk_ReticleStateUpdate<2>, hk_ReticleStateUpdate<3>,
                hk_ReticleStateUpdate<4>, hk_ReticleStateUpdate<5>,
                hk_ReticleStateUpdate<6>, hk_ReticleStateUpdate<7> };
            int ok = 0;
            for (int i = 0; i < kReticleStateHookCount; ++i) {
                s_hkReticleState[i] = safetyhook::create_inline(
                    engine::exe::At(engine::addresses::kReticleUpdate[i].begin),
                    reinterpret_cast<void*>(thunks[i]));
                if (s_hkReticleState[i]) ++ok;
            }
            TO1_LOG("[BARREL] reticle state hooks: %d/%d installed\n",
                ok, kReticleStateHookCount);
        }

        void RecomputeReticleCompositeOrigin(uintptr_t node)
        {
            const auto* v = reinterpret_cast<const engine::types::WidgetView*>(node);
            if (!v->Composited())
                return;
            const int dim = engine::gui2_low::CompositeGridDim();
            if (dim <= 0)
                return;
            const uint8_t slot = v->compositeSlot;
            if (slot >= static_cast<uint8_t>(dim * dim))
                return;
            auto recompute = engine::exe::Function<void(__fastcall*)(uintptr_t, uint64_t, uint64_t)>(
                engine::addresses::kGui2CompositeOrigin);
            recompute(node, 0, 0);
        }


        void CaptureNodeColor(uintptr_t node, float out[4])
        {
            const auto* v = reinterpret_cast<const engine::types::WidgetView*>(node);
            const uint32_t packed = v->color;
            const engine::types::Color32 c{ .rgba = packed };
            out[0] = static_cast<float>(c.r) / 255.0f;
            out[1] = static_cast<float>(c.g) / 255.0f;
            out[2] = static_cast<float>(c.b) / 255.0f;
            out[3] = static_cast<float>(c.a) / 255.0f;

            const bool looksGrey =
                ::engine::math::Abs(out[0] - kReticleGrey[0]) < 0.02f &&
                ::engine::math::Abs(out[1] - kReticleGrey[1]) < 0.02f &&
                ::engine::math::Abs(out[2] - kReticleGrey[2]) < 0.02f;
            if (packed == 0 || looksGrey) {
                out[0] = kReticleWhite[0];
                out[1] = kReticleWhite[1];
                out[2] = kReticleWhite[2];
                out[3] = kReticleWhite[3];
            }
        }

        bool CurrentReticleNode(uint64_t now, uintptr_t& outNode)
        {
            for (int attempt = 0; attempt < 4; ++attempt) {
                const uint64_t  stamp = s_reticleNodeStamp.load(std::memory_order_acquire);
                const uintptr_t node  = s_reticleNode.load(std::memory_order_acquire);
                if (stamp != s_reticleNodeStamp.load(std::memory_order_acquire))
                    continue;
                outNode = node;
                return node != 0 && now - stamp <= 2;
            }
            outNode = 0;
            return false;
        }

        void RestoreGreyedNode(SetColorFn setColor, bool live)
        {
            if (!s_greyedNode) return;
            if (live)
                setColor(s_greyedNode, s_greyedOrig);
            s_greyedNode = 0;
        }

        void UpdateReticleGrey(bool wantGrey)
        {
            const uint64_t now = s_tickStamp.fetch_add(1, std::memory_order_relaxed) + 1;
            if (wantGrey)
                EnsureReticleNodeHooks();
            uintptr_t node = 0;
            const bool fresh = CurrentReticleNode(now, node);
            auto setColor = engine::exe::Function<SetColorFn>(engine::addresses::kGui2SetWidgetColor);

            if (s_greyedNode && (!wantGrey || s_greyedNode != node))
                RestoreGreyedNode(setColor, fresh && s_greyedNode == node);

            if (!wantGrey || !fresh)
                return;

            if (s_greyedNode != node) {
                CaptureNodeColor(node, s_greyedOrig);
                s_greyedNode = node;
            }
            setColor(node, kReticleGrey);
        }

    } // namespace detail
} // namespace gameplay::barrelcheck
