// mv3-anim.cpp - melee v3 presentation of the bodies: the sim's clip + phase on
// our body and the puppets, engine melee suppressed.
//
// The public surface is mv3-anim.hpp. This TU owns the small live layer the
// glue and the FX layer call:
//   - ApplySim: animate_ the sim's clip at the sim's phase, then apply root motion;
//   - SuppressEngineMelee: suppress-melee-anim on a body (lease, released by Tick);
//   - Tick / Reset: expire the per-body leases.
//
// The full per-body presentation (puppet hold through psync's channel
// suspension, phase re-seek, root spring, engine swing cancel) is the reference
// mv3_anim.c. The puppet-suspension primitive now exists
// (net::anim::psync::PuppetSuspend); the rest of that presentation is not
// ported. Nothing here is runtime-verified.
//
// Log "mv3a:".

#include "engine/core/math.hpp"
#include "gameplay/melee/mv3/mv3-anim.hpp"

#include <cmath>
#include <cstdint>

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/script/script.hpp"
#include "sid/sid.hpp"

namespace gameplay::mv3_anim {

    namespace {

        constexpr float    kBlendIn = 0.10f;   // native ApplySim blend-in
        constexpr uint64_t kLeaseMs = 2000;    // a body stays leased this long after its last ApplySim

        // One body's live presentation lease.
        struct Sim {
            bool     active = false;
            uint64_t ent = 0;
            uint64_t untilMs = 0;
        };
        Sim g_sims[kMaxPeers];

    } // namespace

    bool On() noexcept { return !engine::flag::Present("t2r-mv3-animtest.txt"); }

    void ApplySim(uint64_t ent, uint64_t clipSid, float phase, const float root[3])
    {
        if (!On() || !ent) return;
        int slot = -1;
        for (int i = 0; i < kMaxPeers; ++i) {
            if (!g_sims[i].active) { slot = i; break; }
            if (g_sims[i].ent == ent) { slot = i; break; }
        }
        if (slot < 0) return;
        auto& s = g_sims[slot];
        s.active = true; s.ent = ent;
        s.untilMs = engine::frame::Ms() + kLeaseMs;
        engine::anim::AnimateFromSid(ent, clipSid, kBlendIn, phase);
        SetRootMotion(ent, root);
        TO1_LOG("mv3a: ent=%llu clip=%llu phase=%.2f",
            static_cast<unsigned long long>(ent), static_cast<unsigned long long>(clipSid),
            static_cast<double>(phase));
    }

    void SuppressEngineMelee(uint64_t ent, bool on)
    {
        if (!On() || !ent) return;
        EngineMeleeSuppress(ent, on);
    }

    void Tick()
    {
        if (!On()) return;
        const uint64_t now = engine::frame::Ms();
        for (Sim& s : g_sims) {
            if (!s.active) continue;
            if (now >= s.untilMs) { s.active = false; EngineMeleeSuppress(s.ent, false); }
        }
    }

    void Reset()
    {
        for (Sim& s : g_sims) s = Sim{};
    }

    bool SimActive(uint64_t ent) noexcept
    {
        for (const Sim& s : g_sims)
            if (s.active && s.ent == ent) return true;
        return false;
    }

    // ---- native seams (engine / anim) ------------------------------------------
    uint64_t GetClipSid(const char* name) noexcept
    {
        return name ? SID(name) : 0;
    }

    void AnimateEx(uint64_t ent, uint64_t clipSid, float phase, float blend) noexcept
    {
        if (ent && clipSid)
            engine::anim::AnimateFromSid(ent, clipSid, blend, phase);
    }

    void SetRootMotion(uint64_t ent, const float root[3]) noexcept
    {
        if (!ent) return;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!::engine::math::IsFinite(t.Position.x) || !::engine::math::IsFinite(t.Position.y) || !::engine::math::IsFinite(t.Position.z)) return;
        Vector3 newPos = t.Position;
        newPos.x += root[0]; newPos.y += root[1]; newPos.z += root[2];
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(ent), MEMORY::ALLOC_BOUND_FRAME(newPos, t.Rotation));
    }

    void EngineMeleeSuppress(uint64_t ent, bool on) noexcept
    {
        if (!ent) return;
        DC::Call<"suppress-melee-anim">(ent, on ? 1ull : 0ull, 0ull, 0ull, 0ull, 0ull);
    }

} // namespace gameplay::mv3_anim
