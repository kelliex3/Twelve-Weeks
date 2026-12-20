// throwtest-throw.cpp - the real throw / placed-bomb commit of the throwable
// harness (port of the Place() / Throw() half of tools/ext/throwtest.c).
//
// The projectile spools through the engine's own spawn / velocity wrappers and
// is mirrored to every peer with the throw message; a "placed" job goes through
// the placed-bomb owner instead.

#include "throwtest-internal.hpp"

#include "log.hpp"
#include "engine/core/math.hpp"
#include "engine/script/script.hpp"
#include "engine/script/world/spawn.hpp"
#include "net/match/weapons/placed-bomb.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid.hpp"

#include <cstring>

namespace gameplay::throwtest {

    bool Place(const Job& j, int idx, const float pos[3], int ang) noexcept
    {
        if (!pos)
            return false;
        // the ext gives the item when the pack is empty (dc_direct add), then
        // commits the bomb at the chosen point.
        uint64_t carried = PLAYER::ITEM_QTY(SID("pipe-bomb"));
        if (!carried) {
            PLAYER::GIVE_ITEM(SID("pipe-bomb"), 1);
            carried = PLAYER::ITEM_QTY(SID("pipe-bomb"));
        }
        const int self = net::session::MySlot();
        const int mine = net::match::placed_bomb::Count();
        if (mine >= net::match::placed_bomb::core::kCapOwner) {
            TO1_LOG("throwtest: #%d placed dist %.2f SKIPPED - %d of our own bombs are still down (cap %d)",
                idx + 1, static_cast<double>(j.dist), mine, net::match::placed_bomb::core::kCapOwner);
            return false;
        }
        const bool ok = net::match::placed_bomb::Place(pos, self);
        TO1_LOG("throwtest: #%d placed dist %.2f %s sent: bomb at %.2f %.2f %.2f (dir %d deg; carried x%llu) -> %s tms %llu",
            idx + 1, static_cast<double>(j.dist), j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(pos[0]), static_cast<double>(pos[1]), static_cast<double>(pos[2]), ang,
            static_cast<unsigned long long>(carried), ok ? "placed" : "REFUSED",
            static_cast<unsigned long long>(detail::Ms()));
        return ok;
    }

    bool Throw(const Job& j, int idx, const float T[3], float dx, float dz, int ang) noexcept
    {
        const uint64_t sid = KindSid(j.kind);
        const float start[3] = { T[0] + dx * j.from, T[1] + 1.6f, T[2] + dz * j.from };
        const float target[3] = { T[0], T[1], T[2] };
        float start4[4] = { start[0], start[1], start[2], 0.0f };
        float target4[4] = { target[0], target[1], target[2], 0.0f };
        float vel4[4] = {};
        const float flight = j.from / 6.0f + 0.5f;   // flight time of the ballistic arc
        ::engine::math::BallisticVelocity(start, target, flight, ::engine::math::kGravity, vel4);
        const engine::spawn::ThrowableHandle h = engine::spawn::Throw(sid, start4, target4, vel4);
        if (h.object) {
            // the throw message every peer uses to mirror the projectile
            ProjectileThrowEvent evt{};
            std::memcpy(evt.fromPos, start4, sizeof evt.fromPos);
            std::memcpy(evt.toPos, target4, sizeof evt.toPos);
            std::memcpy(evt.vel, vel4, sizeof evt.vel);
            evt.throwableSid = sid;
            net::session::SendEvent(NEVT_THROWPROJECTILE, evt);
        }
        TO1_LOG("throwtest: #%d %s dist %.2f %s sent: landing %.2f %.2f %.2f (dir %d deg, thrown from %.1f m behind it) proj %p%s tms %llu",
            idx + 1, KindName(j.kind), static_cast<double>(j.dist),
            j.mode == 1 ? "behind-cover" : j.mode == 2 ? "any" : "open",
            static_cast<double>(T[0]), static_cast<double>(T[1]), static_cast<double>(T[2]), ang,
            static_cast<double>(j.from), h.object, h.projectile ? "" : " SPAWN FAILED",
            static_cast<unsigned long long>(detail::Ms()));
        return h.object != nullptr;
    }

} // namespace gameplay::throwtest
