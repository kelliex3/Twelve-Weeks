#include "engine/core/math.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
#include "net/match/melee/melee-pullout-bridge-internal.hpp"

namespace net::match::melee_pullout_bridge {

    bool g_installed = false;

    using namespace detail;

    namespace detail {


        uint64_t ClockMs()
        {
            const double ms = engine::frame::Ms();
            return ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull;
        }

        bool NativeOwner()
        {
            return kEnabled && net::match::liveness::Live();
        }

        void Log(const char* text)
        {
            if (text)
                TO1_LOG("[pullout-bridge] %s", text);
        }

        void SendMex(uint8_t slot, uint8_t op, uint8_t id,
                     const uint8_t* payload, uint8_t len)
        {
            if (!NativeOwner() || slot >= kMaxNetPlayers)
                return;
            MexBody body{};
            body.family = core::kFamily;
            body.op = op;
            body.id = id;
            if (payload && len) {
                if (len > sizeof body.payload.raw) len = sizeof body.payload.raw;
                std::memcpy(body.payload.raw, payload, len);
            }
            else len = 0;
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX),
                reinterpret_cast<const uint8_t*>(&body),
                static_cast<uint8_t>(offsetof(MexBody, payload) + len), slot);
        }

        void SendResult(uint8_t slot, uint8_t id, bool ok, uint16_t relMs)
        {
            const uint8_t payload[3] = {
                static_cast<uint8_t>(ok ? 1 : 0),
                static_cast<uint8_t>(relMs & 0xFFu),
                static_cast<uint8_t>((relMs >> 8) & 0xFFu)
            };
            SendMex(slot, core::kResult, id, payload, sizeof payload);
        }

        void SendDamage(uint8_t slot, float damage, bool lethal)
        {
            if (!NativeOwner() || slot >= kMaxNetPlayers)
                return;
            PlayerDamageEvent evt{};
            evt.weaponSid = SID("abby-unarmed");
            evt.weaponAmmoSid = 0;
            evt.damage = damage;
            evt.lethalClaim = lethal ? 1 : 0;
            evt.headshot = 0;
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_TAKE_DAMAGE),
                                        &evt, static_cast<uint8_t>(sizeof evt), slot);
        }

        void PollLos(int slot, bool want)
        {
            if (slot < 0 || slot >= kMaxNetPlayers)
                return;
            if (!want) {
                gLosJob[slot] = 0;
                gLosBlocked[slot] = false;
                return;
            }
            if (gLosJob[slot]) {
                const float t = engine::raycast::RayT(gLosJob[slot]);
                if (t != -1.0f) {
                    gLosBlocked[slot] = t >= 0.0f && t < 0.98f;
                    gLosJob[slot] = 0;
                }
            }
            if (gLosJob[slot])
                return;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.npcSid)
                return;
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const Transform them = LOCATOR::GET_TRANSFORM(p.npcSid);
            gLosJob[slot] = engine::raycast::KickWorldRay(
                Vector3{ me.Position.x, me.Position.y + 1.0f, me.Position.z },
                Vector3{ them.Position.x, them.Position.y + 0.6f, them.Position.z },
                engine::raycast::kMaskStaticWorld, SID("player"));
        }

        bool LosClear(int slot) noexcept
        {
            return slot >= 0 && slot < kMaxNetPlayers && !gLosBlocked[slot];
        }

        // +Z-forward camera rotation (the engine camera's forward axis): the
        // yaw quat then the pitch quat with the ext's negated pitch, composed
        // by the engine's own quaternion multiply.
        Quaternion QuatYawPitch(float yaw, float pitch) noexcept
        {
            const float qy[4] = { 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
            const float qp[4] = { -std::sin(pitch * 0.5f), 0.0f, 0.0f, std::cos(pitch * 0.5f) };
            float q[4];
            ::engine::math::QMul(qy, qp, q);
            return { q[0], q[1], q[2], q[3] };
        }

        // Forward (+Z) direction of the quat, then the engine's yaw of it.
        float YawFromQuat(const Quaternion& q) noexcept
        {
            const float qf[4] = { q.x, q.y, q.z, q.w };
            float f[2];
            ::engine::math::QForwardXZ(qf, f);
            const float yaw = ::engine::math::YawFromQuat(qf);
            return ::engine::math::IsFinite(yaw) ? yaw : 0.0f;
        }

        uint16_t QuantYaw(float yaw) noexcept
        {
            float a = ::engine::math::WrapRadians(yaw);   // [-pi, pi]
            if (a < 0.0f) a += ::engine::math::kTwoPi;     // [0, 2pi)
            return static_cast<uint16_t>(a / ::engine::math::kTwoPi * 65535.0f);
        }

        float DequantYaw(uint16_t q) noexcept
        {
            return static_cast<float>(q) / 65535.0f * ::engine::math::kTwoPi - ::engine::math::kPi;
        }

        // Player +0x31f8 = PlayerStealthController; its +0x118 handle
        // {object, offset, id} walks to the subsystem whose id must match +0x78
        // (the same walk GoProne does). 0 = not prone.
        uintptr_t MyCprone()
        {
            const auto* ps = reinterpret_cast<const engine::types::Player*>(
                engine::local_player::Ptr());
            if (!ps || !engine::ptr::Readable(ps, sizeof(engine::types::Player)))
                return 0;
            const auto* ctrl = ps->stealthCtrl;
            if (!ctrl || !engine::ptr::Readable(ctrl, sizeof(engine::types::PlayerStealthController)))
                return 0;
            const engine::types::StealthHandle& hnd = ctrl->handle;
            if (!hnd.object || !hnd.id
                || !engine::ptr::Readable(hnd.object, sizeof(engine::types::StealthHandleSlot)))
                return 0;
            const auto* slot = reinterpret_cast<const engine::types::StealthHandleSlot*>(hnd.object);
            if (!slot->subsystem)
                return 0;
            const auto* cp = reinterpret_cast<const engine::types::CproneSubsystem*>(
                slot->subsystem + hnd.offset);
            if (!engine::ptr::Readable(cp, 0x1f0) || cp->id != hnd.id)
                return 0;
            return reinterpret_cast<uintptr_t>(cp);
        }

        float YawFromState(const PlayerNetState& s)
        {
            const float den = 1.0f - 2.0f * (s.rotY * s.rotY + s.rotZ * s.rotZ);
            if (!::engine::math::IsFinite(den))
                return 0.0f;
            return std::atan2(2.0f * (s.rotW * s.rotY + s.rotX * s.rotZ), den);
        }

    } // namespace detail

    void Install()
    {
        if constexpr (!kEnabled)
            return;
        if (g_installed)
            return;
        g_installed = true;
        net::audio::pullout_sting::Reset();
        Log("native pull-out bridge installed");
    }

    void Tick()
    {
        // The shared F / melee latch is kept current even while the ext owns the
        // feature, so unloading it mid-session cannot synthesize a stale press.
        const bool raw = engine::window::KeyDown('F') || engine::pad::MeleeHeld();
        const bool trigger = raw && !gMeleeLatch;
        gMeleeLatch = raw;

        if (!g_installed || !NativeOwner())
            return;
        const uint64_t now = ClockMs();
        TickVictim(now, net::ui::prompt_anim::PressEdge());
        TickSupine();
        TickAttacker(now, trigger);
        net::audio::pullout_sting::OnTick(
            now, gVic.on || gVic.decided,
            downed::IsDown() || engine::local_player::Health() <= 0.0f,
            net::match::liveness::Live());
        FeedPrompt();
    }

    void PostNetTick()
    {
        // Camera and pair placement are written after NetTick so replication /
        // spectate cannot overwrite the same frame's cinematic writes.
        if (!g_installed || !NativeOwner())
            return;
        const uint64_t now = ClockMs();
        TickSpCam(now);
        TickPairPlacement();
    }

    void OnEvent(uint8_t sender, const uint8_t* body, uint8_t size)
    {
        if (!g_installed || !NativeOwner() || !body || size < 4)
            return;
        const auto* m = reinterpret_cast<const MexBody*>(body);
        if (m->family != core::kFamily)
            return;
        switch (m->op) {
        case core::kIntro:
            OnIntro(sender, body, size);
            break;
        case core::kResult:
            OnResult(sender, body, size);
            break;
        case core::kCamera:
            if (size >= 5 && m->payload.introOrOk != 0 && gVic.on &&
                gVic.slot == static_cast<int>(sender))
                BeginSpCam(2, gVic.started);
            break;
        case core::kEnd:
            if (gAtt.slot == static_cast<int>(sender))
                EndAttack("the partner ended it", false);
            else if (gVic.on && gVic.slot == static_cast<int>(sender))
                ClearVictim(false);
            break;
        default:
            break;
        }
    }

    void Reset()
    {
        if (!g_installed)
            return;
        gAtt = Attacker{};
        net::audio::pullout_sting::Reset();
        CancelSupine();
        gVic = Victim{};
        StopSpCam();
        StopPair(true);
        gNextId = 1;
        gMeleeLatch = false;
        gCool.fill(0);
        gLosJob.fill(0);
        gLosBlocked.fill(false);
        net::ui::prompt_producer::NotePullout(-1, false, 0, 0);
    }

    bool Installed() noexcept
    {
        return g_installed;
    }

    bool CameraActive() noexcept
    {
        // the SP pull-out camera lease is running (a real execution-camera source)
        return gSp.on;
    }

    float CameraWeight() noexcept
    {
        // its last written blend weight (0..1)
        return gSp.on ? gSp.w : 0.0f;
    }

} // namespace net::match::melee_pullout_bridge
