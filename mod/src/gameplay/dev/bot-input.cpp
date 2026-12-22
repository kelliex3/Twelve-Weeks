// bot-input.cpp: DEV test bot - locator / opponent / pad steering helpers and
// the native seams (pad press, sticks, aim target, distance).
#include "gameplay/dev/bot-internal.hpp"

#include <cmath>
#include <cstring>
//#include <windows.h>
#include "engine/core/time/frame.hpp"
#include "engine/core/math.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/entity/local-player.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot {

    namespace {

        bool SlotOk(int s)
        {
            if (s < 0 || s >= kMaxPeers || s == BotSelf()) return false;
            const NetPlayer& p = NetPlayers::BySlot(s);
            return p.IsActiveRemote() && p.spawned && p.npcSid && !p.dead;
        }

        bool SlotLoc(int s, float o8[8])
        {
            if (!SlotOk(s)) return false;
            const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(NetPlayers::BySlot(s).npcSid));
            if (!::engine::math::IsFinite(t.Position.x)) return false;
            o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
            o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
            return true;
        }

    } // namespace

    uint64_t Now() { const double m = engine::frame::Ms(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
    uint64_t PT_MS() { return Now(); }

    bool BotReady()
    {
        return net::match::liveness::Live() && !net::match::downed::IsDown() &&
               engine::local_player::Health() > 0.0f;
    }

    int BotSelf() { return net::session::MySlot(); }

    bool MyLoc(float o8[8])
    {
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        if (!::engine::math::IsFinite(t.Position.x)) return false;
        o8[0] = t.Position.x; o8[1] = t.Position.y; o8[2] = t.Position.z; o8[3] = 1.0f;
        o8[4] = t.Rotation.x; o8[5] = t.Rotation.y; o8[6] = t.Rotation.z; o8[7] = t.Rotation.w;
        return true;
    }

    int Opp(float loc8[8])
    {
        float me[8];
        const bool haveMe = MyLoc(me);
        if (g.tslot >= 0) return SlotLoc(g.tslot, loc8) ? g.tslot : -1;
        int best = -1;
        float bd = 1e30f;
        for (int s = 0; s < kMaxPeers; ++s) {
            if (s == BotSelf() || NetPlayers::SlotIsFriendly(s)) continue;
            float p[8];
            if (!SlotLoc(s, p)) continue;
            const float d = haveMe ? ::engine::math::SqHDistance(p, me) : 0.0f;
            if (d < bd) { bd = d; best = s; std::memcpy(loc8, p, sizeof p); }
        }
        return best;
    }

    void SetPose(const float l[8], float x, float z, float yaw)
    {
        const Vector3 p{ x, l[1], z };
        const Quaternion q{ 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
        engine::object::SetLocator(SID("player"), p, q);
    }

    void Teleport(const float t[4])
    {
        if (!BotReady()) return;
        const Vector3 p{ t[0], t[1], t[2] };
        const float yaw = t[3] * 0.0174533f;
        const Quaternion q{ 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
        engine::object::SetLocator(SID("player"), p, q);
    }

    // camera-relative pad walk: the stick is aimed at the wanted heading from
    // the live camera heading (the stick is camera relative).
    int PadWalk(const float l[8], float hd, float mag)
    {
        float cp[3], cd[3];
        if (!engine::render_camera::Get(cp, cd)) return 1;
        if (!(::engine::math::SqHLength(cd) > 0.01f)) return 1;
        const float c = std::atan2(cd[0], cd[2]);
        const float a = ::engine::math::WrapRadians(hd - c);
        PadStick(std::sin(a) * mag, std::cos(a) * mag, 0.0f, 0.0f);
        return 0;
    }

    // ---- native seams (engine / pad / input) ---------------------------
    void PadPress(const char* command, int ms) noexcept
    {
        engine::padinject::Press(command, static_cast<uint64_t>(ms));
    }
    void PadStick(float lx, float ly, float rx, float ry) noexcept
    {
        engine::pad::Stick(lx, ly, rx, ry, 100);
    }
    void StickOff() noexcept
    {
        engine::pad::StickOff();
    }
    uint64_t AimTarget(int slot) noexcept
    {
        if (slot < 0 || slot >= kMaxPeers) return 0;
        const NetPlayer& p = NetPlayers::BySlot(slot);
        if (!p.IsActiveRemote() || !p.spawned || !p.npcSid) return 0;
        return p.npcSid;
    }
    float DistTo(uint64_t ent) noexcept
    {
        if (!ent) return 0.0f;
        const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
        const Transform tt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!::engine::math::IsFinite(me.Position.x) || !::engine::math::IsFinite(tt.Position.x)) return 0.0f;
        const float a[3] = { me.Position.x, me.Position.y, me.Position.z };
        const float b[3] = { tt.Position.x, tt.Position.y, tt.Position.z };
        return ::engine::math::Distance(a, b);
    }

} // namespace gameplay::bot
