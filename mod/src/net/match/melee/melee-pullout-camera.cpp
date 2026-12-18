#include "net/match/melee/melee-pullout-bridge-internal.hpp"

namespace net::match::melee_pullout_bridge::detail {


        void StopSpCam()
        {
            gSp = SpCam{};  // no restore write: ceasing writes hands it back
        }

        void BeginSpCam(int role, uint64_t started)
        {
            if (!NativeOwner() || (role != 1 && role != 2) ||
                engine::local_player::Health() <= 0.0f || downed::IsDown())
                return;
            const uintptr_t loc = CAMERA::GET_CAMERA_LOCATOR();
            if (!loc)
                return;
            gSp = SpCam{};
            gSp.on = true;
            gSp.role = role;
            gSp.start = started + core::kCameraMs;
            gSp.end = started + core::kDragMs + core::kOutMs;
            gSp.outEnd = gSp.end + static_cast<uint64_t>(core::kSpHandBackMs);
            gSp.basePos = LOCATOR::GET_LOCATOR_POSITION(loc);
            gSp.baseRot = LOCATOR::GET_LOCATOR_ROTATION(loc);
        }

        void TickSpCam(const uint64_t now)
        {
            if (!gSp.on)
                return;
            if (!NativeOwner() || engine::local_player::Health() <= 0.0f ||
                downed::IsDown()) {
                StopSpCam();
                return;
            }
            if (now >= gSp.outEnd) {
                StopSpCam();
                return;
            }

            const int slot = gSp.role == 1 ? gAtt.slot : gVic.slot;
            if (!PeerValid(slot)) {
                StopSpCam();
                return;
            }
            const NetPlayer& p = NetPlayers::BySlot(slot);
            const Transform meT = LOCATOR::GET_TRANSFORM(SID("player"));
            const Transform themT = LOCATOR::GET_TRANSFORM(p.npcSid);
            const float me[3] = { meT.Position.x, meT.Position.y, meT.Position.z };
            const float them[3] = { themT.Position.x, themT.Position.y, themT.Position.z };
            core::SpCamIn ci;
            ci.role = gSp.role;
            ci.seconds = now > gSp.start ? static_cast<float>(now - gSp.start) * 0.001f : 0.0f;
            for (int i = 0; i < 3; ++i) { ci.me[i] = me[i]; ci.other[i] = them[i]; }
            {
                // uc4_yaw(me): the body heading, through the engine's yaw helper
                const float qf[4] = { meT.Rotation.x, meT.Rotation.y,
                                      meT.Rotation.z, meT.Rotation.w };
                ci.yawMeDeg = ::engine::math::RadToDeg(
                    ::engine::math::YawFromQuat(qf));
                float cp[3], cd[3];
                if (engine::render_camera::Get(cp, cd)) { ci.camDirX = cd[0]; ci.camDirZ = cd[2]; }
            }
            // the joint path: the real shoulder joints when the body exposes them
            // (the no-joints root-right fallback is the side audit's fix).
            Vector3 rs{}, ls{};
            ci.haveJoints = engine::joints::Position(SID("player"), "r_shoulder", rs)
                         && engine::joints::Position(SID("player"), "l_shoulder", ls);
            ci.rShoulder[0] = rs.x; ci.rShoulder[1] = rs.y; ci.rShoulder[2] = rs.z;
            ci.lShoulder[0] = ls.x; ci.lShoulder[1] = ls.y; ci.lShoulder[2] = ls.z;
            ci.sideOld = engine::flag::Present("t2r-pullout-cam-side-old.txt");
            ci.victimShotOld = engine::flag::Present("t2r-pullout-vcam-old.txt");
            const core::SpPose pose = core::SpCamera(ci);

            const float inW = core::Smooth01(
                static_cast<float>(now - gSp.start) / core::kSpSwingSecs);
            const float outW = core::Smooth01(
                static_cast<float>(gSp.outEnd - now) / core::kSpHandBackMs);
            const float w = ::engine::math::Clamp(outW, 0.0f, inW > 0.0f ? inW : 0.0f);
            gSp.w = w;

            // The pull-out sting is a native g_xcam_fov_mul producer now. On the
            // victim camera its 0.9498 -> 1 ramp owns the lens (70 -> 73.74 deg
            // over 2.7 s), exactly where the ext's ctxdown:pu- tracks consume
            // the global. With the swing sidecar off the procedural pose keeps
            // its own lens.
            const float mul = net::audio::pullout_sting::FovMultiplier();
            const float lens = gSp.role == 2 && mul > 0.0f
                ? net::audio::pullout_sting::core::kGameFov * mul : pose.fov;
            // PS32's measured camera-shake-hit-b curve is replayed alongside the
            // engine clip. Pull-out requests roll=0 / yaw=0, so only the pitch
            // column is added here (negative = view down in QuatYawPitch).
            const float pitch = pose.pitch + (gSp.role == 2
                ? net::audio::pullout_sting::MeasuredShake(now) : 0.0f);
            const Quaternion wantedRot = QuatYawPitch(pose.yaw, pitch);
            const Vector3 wantedPos{ pose.pos[0], pose.pos[1], pose.pos[2] };

            const bool handingBack = now >= gSp.end;
            const Vector3 from = handingBack ? wantedPos : gSp.basePos;
            const Vector3 to = handingBack ? gSp.basePos : wantedPos;
            const Quaternion fromRot = handingBack ? wantedRot : gSp.baseRot;
            const Quaternion toRot = handingBack ? gSp.baseRot : wantedRot;

            const Vector3 finalPos{ from.x + (to.x - from.x) * w,
                                    from.y + (to.y - from.y) * w,
                                    from.z + (to.z - from.z) * w };
            CAMERA::SET_CAMERA_POSITION(
                finalPos, Quaternion::Slerp(fromRot, toRot, w));
            CAMERA::OVERRIDE_FOV(70.0f + (lens - 70.0f) * w);
        }

} // namespace net::match::melee_pullout_bridge::detail
