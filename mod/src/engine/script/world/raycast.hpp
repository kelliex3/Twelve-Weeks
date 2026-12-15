#pragma once

#include "sid/sid.hpp"

#include <cstdint>
#include <bit>

// Ported from tools/ext/t2r-ext.c's world-ray helpers (WorldRayKick / RayT / SglCam and the
// LocAt offset-locator builder). A world-geometry ray the way the game's own scripts build one:
// both ends are locators offset from the camera-through-reticle locator, never bare points
// (rays from points hit at t 0.06 everywhere - see the ext's notes). The result is async: kick
// on one frame, read the hit fraction on a later one.
//
// The engine asserts (a hard crash) on a non-finite / huge cast start, so every entry point
// here refuses a bad point before it reaches the engine.

namespace engine::raycast {

    // Collision masks: the layer filter bits the cast tests against.
    //   0x207  static world  bits 0-2 and 9
    //   0x107  sphere cast   bits 0-2 and 8   (hawk-eyed aim, flashlight beam)
    //   0x1b07 shot          bits 0-2, 8, 9, 11, 12
    // Modelled as a bitfield; the names say only what those three masks prove
    // (the engine owns the real layer names).
    struct CollisionBits {
        std::uint32_t world0 : 1;       // bit0  in every mask here
        std::uint32_t world1 : 1;       // bit1  in every mask here
        std::uint32_t world2 : 1;       // bit2  in every mask here
        std::uint32_t reserved3 : 5;
        std::uint32_t hit : 1;          // bit8  the cast tests bodies
        std::uint32_t staticWorld : 1;  // bit9  in the static-world and shot masks
        std::uint32_t reserved10 : 1;
        std::uint32_t shotA : 1;        // bit11 the shot mask only
        std::uint32_t shotB : 1;        // bit12 the shot mask only
        std::uint32_t rest : 19;
    };
    static_assert(sizeof(CollisionBits) == 4);

    // The masks as the fields above spell them (bit_cast of a bit-field is not
    // a constant expression on every compiler, so the fields are named here).
    constexpr std::uint32_t BitsToMask(bool world0, bool world1, bool world2,
                                       bool hit, bool staticWorld,
                                       bool shotA, bool shotB) noexcept
    {
        return (world0 ? 1u << 0 : 0u) | (world1 ? 1u << 1 : 0u) | (world2 ? 1u << 2 : 0u)
             | (hit ? 1u << 8 : 0u) | (staticWorld ? 1u << 9 : 0u)
             | (shotA ? 1u << 11 : 0u) | (shotB ? 1u << 12 : 0u);
    }
    inline constexpr std::uint32_t kMaskStaticWorld = BitsToMask(true, true, true, false, true, false, false);
    inline constexpr std::uint32_t kMaskSphere      = BitsToMask(true, true, true, true, false, false, false);
    inline constexpr std::uint32_t kMaskShot        = BitsToMask(true, true, true, true, true, true, true);
    static_assert(kMaskStaticWorld == 0x207);
    static_assert(kMaskSphere == 0x107);
    static_assert(kMaskShot == 0x1b07);

    // camera-through-reticle-locator: the ray origin the game's own scripts use. 0 = none.
    uint64_t CameraLocator();

    // World position / rotation of the camera locator. false when unavailable or non-finite.
    bool CameraPosition(Vector3& out);
    bool CameraRotation(Quaternion& out);

    // World ray from `from` to `to`, both world points. Returns the async job id; 0 = refused
    // (non-finite input, no camera, engine refused). Read it with RayT() on a later frame.
    // `ignore` is the object the cast passes through (kick-raycast's 3rd arg); `mask` its 4th.
    uint64_t KickWorldRay(const Vector3& from, const Vector3& to,
                          uint32_t mask = kMaskStaticWorld,
                          uint64_t ignore = SID("player"));

    // wait-raycast-t of a job: the hit fraction along the ray (0..1). -1.0f = no result,
    // -2.0f = no job was given.
    float RayT(uint64_t job);

    // kick-raycast(from locator, to locator, ignore, mask): the locator form of the
    // cast (the barrel check casts hand -> camera hit). 0 = refused.
    uint64_t KickRaycast(uint64_t fromLocator, uint64_t toLocator,
                         uint64_t ignore = SID("player"),
                         uint32_t mask = 0x1b07);

    // wait-raycast(job): the hit locator (0 = none / still pending).
    uint64_t HitLocator(uint64_t job);

}
