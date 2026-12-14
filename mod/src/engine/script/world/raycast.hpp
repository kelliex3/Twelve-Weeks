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

    constexpr std::uint32_t ToMask(const CollisionBits& b) noexcept
    {
        return std::bit_cast<std::uint32_t>(b);
    }
    inline constexpr CollisionBits kBitsWorld{ .world0 = 1, .world1 = 1, .world2 = 1 };
    inline constexpr std::uint32_t kMaskStaticWorld = ToMask(CollisionBits{
        .world0 = 1, .world1 = 1, .world2 = 1, .staticWorld = 1 });
    inline constexpr std::uint32_t kMaskSphere = ToMask(CollisionBits{
        .world0 = 1, .world1 = 1, .world2 = 1, .hit = 1 });
    inline constexpr std::uint32_t kMaskShot = ToMask(CollisionBits{
        .world0 = 1, .world1 = 1, .world2 = 1, .hit = 1, .staticWorld = 1,
        .shotA = 1, .shotB = 1 });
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
