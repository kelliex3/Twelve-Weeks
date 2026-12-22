// handback.cpp - the puppet hand-back glide (ext paired.c psync_hb_arm /
// psync_hb_end / psync_locator_handback).
//
// The ext keeps one glide per peer slot: the offset (position + rotation) from
// the body's placement to the net locator at the release, eased to zero with a
// smoothstep over a window that grows with the offset. This TU is that owner;
// the caller (the duel timeline) arms it and hands it the net BoundFrame.

#include "handback.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/math.hpp"
#include "engine/script/anim/psync-locator.hpp"
#include "engine/script/script.hpp"
#include "engine/types/bound-frame.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/net-protocol.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace net::anim::handback {

    namespace {

        struct Glide {
            uint64_t h = 0;
            float    from[8] = {};
            float    offP[3] = {};
            float    offQ[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
            float    d0 = 0.0f, y0 = 0.0f, win = 0.0f;   // start offset m / deg, window s
            uint64_t armedMs = 0, firstMs = 0;
            int      n = 0;
            bool     hold = false;
            char     why[40] = {};
        };
        Glide g[kMaxNetPlayers];

        bool Off() { return engine::flag::Present("t2r-psync-no-smooth.txt"); }

    } // namespace

    void End(int slot, const char* how) noexcept
    {
        (void)how;   // logged only
        if (slot < 0 || slot >= kMaxNetPlayers || !g[slot].h)
            return;
        TO1_LOG("psync: slot %d hand-back to the net locator %s (%s): start offset %.2f m / %.0f deg, window %.2f s, %d frames, %.0f ms after the release",
            slot, how, g[slot].why, static_cast<double>(g[slot].d0), static_cast<double>(g[slot].y0),
            static_cast<double>(g[slot].win), g[slot].n,
            static_cast<double>(paired::Ms() - static_cast<double>(g[slot].armedMs)));
        g[slot] = Glide{};
    }

    void Arm(int slot, uint64_t h, const char* why, bool hold) noexcept
    {
        if (slot < 0 || slot >= kMaxNetPlayers || !h)
            return;
        g[slot].h = 0;
        if (Off())
            return;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(h));
        if (!::engine::math::IsFinite(t.Position.x)) {
            TO1_LOG("psync: slot %d hand-back not armed (%s): no locator", slot, why ? why : "?");
            return;
        }
        const float l8[8] = {
            t.Position.x, t.Position.y, t.Position.z, 1.0f,
            t.Rotation.x, t.Rotation.y, t.Rotation.z, t.Rotation.w,
        };
        if (!engine::anim::PsLocOk(l8)) {
            TO1_LOG("psync: slot %d hand-back not armed (%s): bad locator", slot, why ? why : "?");
            return;
        }
        Glide& e = g[slot];
        e = Glide{};
        std::memcpy(e.from, l8, sizeof e.from);
        e.armedMs = static_cast<uint64_t>(paired::Ms());
        std::snprintf(e.why, sizeof e.why, "%s", why ? why : "?");
        e.hold = hold;
        e.h = h;
    }

    bool Locator(uint64_t h, void* loc) noexcept
    {
        if (!h || !loc)
            return false;
        int s = -1;
        for (int i = 0; i < kMaxNetPlayers; ++i)
            if (g[i].h == h) { s = i; break; }
        if (s < 0)
            return false;
        if (Off()) { End(s, "off (t2r-psync-no-smooth.txt)"); return false; }
        const auto* nb = static_cast<const engine::types::BoundFrame*>(loc);
        if (!nb || nb->magic[0] != engine::types::kBoundFrameMagic || nb->binding) {
            End(s, "skipped - net locator not an unbound BoundFrame");
            return false;
        }
        float net[8];
        std::memcpy(net, nb->local, sizeof net);
        net[3] = 1.0f;
        if (!engine::anim::PsLocOk(net)) { End(s, "skipped - bad net locator"); return false; }
        if (!ENTITY::DOES_EXIST(static_cast<StringId64>(h))) {
            End(s, "ended - the body is dead (death / ragdoll own it)");
            return false;
        }
        const double now = paired::Ms();
        Glide& e = g[s];
        if (e.hold && !e.n) {
            // the victim half of a pull-out pair ends on its clip's facing while the
            // net locator still carries the older yaw: hold the clip's placement
            // until the net yaw is within 20 deg (cap 500 ms), then glide.
            float nc[4], dq[4];
            ::engine::math::QConj(net + 4, nc);
            ::engine::math::QMul(e.from + 4, nc, dq);
            ::engine::math::QNormalize(dq);
            const float ang = ::engine::math::QuatAngle(dq) * ::engine::math::kRadToDeg;
            if (now - static_cast<double>(e.armedMs) < 500.0 && ang > 20.0f) {
                LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(h),
                    MEMORY::ALLOC_BOUND_FRAME(
                        Vector3{ e.from[0], e.from[1], e.from[2] },
                        Quaternion{ e.from[4], e.from[5], e.from[6], e.from[7] }));
                return true;
            }
            e.hold = false;
        }
        if (!e.n) {
            const float dx = e.from[0] - net[0], dy = e.from[1] - net[1], dz = e.from[2] - net[2];
            const float dvec[3] = { dx, dy, dz };
            const float d = ::engine::math::Length(dvec);
            float nc[4];
            ::engine::math::QConj(net + 4, nc);
            ::engine::math::QMul(e.from + 4, nc, e.offQ);   // from.q = offQ * net.q
            ::engine::math::QNormalize(e.offQ);
            e.offP[0] = dx; e.offP[1] = dy; e.offP[2] = dz;
            e.d0 = d;
            e.y0 = ::engine::math::QuatAngle(e.offQ) * ::engine::math::kRadToDeg;
            e.firstMs = static_cast<uint64_t>(now);
            const float w = kMinS + kPerM * d;
            e.win = w > kMaxS ? kMaxS : w;
            if (d > kSnapM) { e.n = 1; End(s, "skipped - offset too large (respawn / teleport), net taken as is"); return false; }
            if (d < 0.01f && e.y0 < 0.5f) { e.n = 1; End(s, "not needed - already on the net locator"); return false; }
        }
        e.n++;
        const float u = static_cast<float>(
            (now - static_cast<double>(e.firstMs)) / (static_cast<double>(e.win) * 1000.0));
        if (u >= 1.0f) { End(s, "done"); return false; }
        const float uk = u < 0.0f ? 0.0f : u;
        const float k = 1.0f - ::engine::math::SmoothStep(uk);   // offset weight: 1 -> 0
        float o[8] = {};
        for (int i = 0; i < 3; ++i)
            o[i] = net[i] + e.offP[i] * k;
        o[3] = 1.0f;
        float rv[3], q[4];
        ::engine::math::QuatToRotVec(e.offQ, rv);
        for (int i = 0; i < 3; ++i)
            rv[i] *= k;
        ::engine::math::RotVecToQuat(rv, q);
        ::engine::math::QMul(q, net + 4, o + 4);
        ::engine::math::QNormalize(o + 4);
        if (!engine::anim::PsLocOk(o)) { End(s, "aborted - non-finite blend"); return false; }
        LOCATOR::SET_OBJECT_LOCATOR(static_cast<StringId64>(h),
            MEMORY::ALLOC_BOUND_FRAME(Vector3{ o[0], o[1], o[2] },
                                      Quaternion{ o[4], o[5], o[6], o[7] }));
        return true;
    }

    void Reset() noexcept
    {
        for (Glide& e : g)
            e = Glide{};
    }

} // namespace net::anim::handback
