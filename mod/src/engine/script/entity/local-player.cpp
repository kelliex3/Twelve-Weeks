// ported from tools/ext/t2r-ext.c (kFnLocalPlayer, SglScoped, LocalHp)

#include "engine/script/entity/local-player.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/process.hpp"

#include <bit>
#include <cmath>

namespace engine::local_player {

    uintptr_t Ptr()
    {
        return static_cast<uintptr_t>(DcManager::LookupObject(SID("player")));
    }

    bool ScopedIn()
    {
        const uintptr_t me = Ptr();
        if (!me || !engine::ptr::Readable(me, sizeof(types::Player)))
            return false;

        const auto* player = reinterpret_cast<const types::Player*>(me);
        const auto* aim = reinterpret_cast<const types::AimController*>(player->aimController);
        if (!aim || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(aim), sizeof(types::AimController)))
            return false;

        const uint8_t zoom = aim->scopeZoomedIn;
        return zoom <= 1 && zoom != 0;
    }

    bool IsAiming()
    {
        const uint64_t a = DC::Call<"player-is-aiming?">();
        return a != static_cast<uint64_t>(-1) && (a & 0xff);
    }

    float Health()
    {
        const uint64_t r = DC::Call<"get-player-health">();
        if (r == static_cast<uint64_t>(-1))
            return -1.0f;

        const uint32_t lo = static_cast<uint32_t>(r);
        const float f = std::bit_cast<float>(lo);
        if (lo > 0x10000 && f > 0.0001f && f < 100000.0f)
            return f;                       // a float
        return static_cast<float>(static_cast<int32_t>(lo));   // an int
    }

    uintptr_t Controller()
    {
        const uintptr_t me = Ptr();
        if (!me || !engine::ptr::Readable(me, sizeof(types::Player)))
            return 0;
        return reinterpret_cast<const types::Player*>(me)->itemController;
    }

}
