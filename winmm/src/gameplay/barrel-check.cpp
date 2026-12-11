#include "barrel-check.hpp"
#include "engine/script.hpp"
#include "engine/draw.hpp"
#include "engine/debugdraw.hpp"
#include "engine/meshray.hpp"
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
#include "loader/exe-build.hpp"
#include "loader/t2r-hook.hpp"

namespace gameplay::barrelcheck {

    bool g_enabled  = true;
    bool g_drawDebug = false;

    float g_rHandVOffset = 0.07f;
    float g_rHandHOffset = 0.00f;
    // Corner peeking: the camera (and the right hand under it) sit to the right of the body, so a player whose body is hidden behind a corner
    // could still shoot past it. The barrel ray now starts this share of the way from the right hand towards the head (x/z only; the height
    // stays the hand + lift): the target has to be in sight of a point near the head, i.e. some of the body must show. 0 = the right hand as
    // before. t2r-no-peek-rule.txt next to the exe = 0.
    float g_bodyPull = 0.50f;   // 204 test: 0.70 clicked with the body in the open (aiming out of a window, head behind its jamb);
                                // 204.2: 0.25 let a player hugging a pole, body hidden, shoot past it with no X - 0.50
    // Second ray, from the head itself (x/z of the headb joint, not interpolated towards the hand), same height as the barrel ray. Both
    // rays must be clear for a shot to count: the gun end (barrel ray) AND the head have to see the camera hit point. g_headSlack moves
    // the head start this many metres towards the hand (a head right at the edge of a corner still counts as in sight). 0 head ray off.
    // t2r-no-peek-rule.txt switches both the pull and the head ray off.
    bool  g_headRay   = true;   // 12-11: ON again, from the real head (no slack, head height): a shot is stopped only when the side ray AND the head
                                // are blocked. A/B repro (user 12-11, a streamer clip: downed in a doorway, gun held): A in a doorway, its head, torso and
                                // gun in full view of B, BARREL BLOCKED by the door frame 1.18 m out. A target that can see your head can shoot it = fair.
                                // A corner hugger keeps the head behind the wall (it sits on the far side of the spine from the gun): still blocked.
                                // (old: 12-09: off, the collarbone ray (g_clavRay) decides alone   // 204 test clip: either ray blocked stopped every shot out of a window (head behind its jamb); 204.3: on again,
                                // a shot is stopped only when BOTH the gun end and the head are blocked
    float g_headSlack = 0.00f;  // 12-11: 0 - the head itself, not a point towards the hand (204 test: 0.08 -> 0.20 m)
    // 12-09 (user, after the collarbone try: "rig it to the gun barrel like it was in qntms system, but literally move that barrel point
    // offset to either the left or the right depending if youve switched shoulders or not, enough so you have to stick out your gun barrel,
    // and 30% of your body"): the ray starts at the barrel point (right hand + lift, as qntm's) moved sideways only, across the aim line,
    // towards the body: it sits g_sideKeep metres from the spine on the gun's side (which side = where the hand is, so a shoulder swap
    // flips it). About 0.45 m of shoulders: 0.09 m from the spine leaves ~30% of the body on the gun's side to stick out. g_clavRay false =
    // the old pull towards the head.
    bool  g_clavRay   = true;
    float g_sideKeep  = 0.09f;

    namespace {

        constexpr uint64_t kRaycastMask    = 6919;
        constexpr float    kCamRayLength   = 1000.0f;
        constexpr float    kAlignTolerance = 0.5f;
        constexpr float    kBarrelOwnLift  = 0.07f;
        constexpr float    kMinAimDist     = 1.6f;   // 12-10: an aimed point nearer than this to the ray start keeps the last decision  // 12-09: hand grip -> barrel height, for the sideways barrel point
        // Only cover close to the shooter stops a shot: a ray stopped further than this from its own start (a railing, a crate or a lip by the
        // target, a far corner the camera already sees past) no longer counts. Corner peeking is cover at the shooter's own corner, inside this.
        // 1 m (was 2 m: a door or door frame 1.5 to 2 m in front of the shooter blocked shots): only a corner the shooter hugs, where the
        // barrel itself would be inside the cover, still blocks.
        constexpr float    kNearBlock      = 2.0f;   // 204.3: back to 2 m (1 m let a player 1-2 m off a wall corner-shoot); the door that blocked at
                                                     // 2 m is handled by the head ray (the head sees past it)

        constexpr uint32_t kColBlocked = _rgb(255, 64, 64);
        constexpr uint32_t kColClear   = _rgb(96, 255, 128);
        constexpr uint32_t kColTarget  = _rgb(255, 224, 96);

        constexpr StringId64 kImpactSquib = SID("squib-metal-rifle");
        constexpr int        kMaxFxPerTick = 4;

        std::atomic<bool> s_blocked{ false };
        std::atomic<int>  s_pendingFx{ 0 };

        uint64_t s_camRayId    = 0;
        uint64_t s_barrelRayId = 0;
        bool     s_barrelPending = false;
        Vector3  s_barrelFrom;
        Vector3  s_barrelTarget;
        uint64_t s_targetObj = 0;

        uint64_t s_headRayId = 0;
        bool     s_headPending = false;
        Vector3  s_headFrom;
        // 12-11: third ray, from the gun-side shoulder (spineb moved kShoulderOut towards the hand, kShoulderBelowHead under the head joint).
        // The shot is stopped only when the barrel ray, the head ray AND this one are all blocked: a target that can see your head or your
        // gun-side shoulder can shoot you, so you can shoot it (user 12-11: a doorway with the body in view read blocked).
        uint64_t s_shRayId = 0;
        bool     s_shPending = false;
        Vector3  s_shFrom;
        constexpr float kShoulderOut = 0.22f;
        // 12-11 (user: "not being able to shoot when both enemies clearly see each other is bad design"): the TARGET's own camera (t2r-ext
        // camshare.c sends every player's camera offset; t2r_peer_cam finds the player at the aimed point). Rays from that camera to our head,
        // gun-side shoulder and barrel point: any one reaching us (a hit within kPcReach of the point counts: our own gun / bag) = they can see
        // us = the shot goes; none = blocked. No camera for the target (older client, no packet yet, aiming at no player) = the body rays below.
        using PeerCamFn = int (*)(const float*, float*);
        uint64_t s_pcRay[3] = {};
        Vector3  s_pcEnd[3];
        Vector3  s_pcFrom;
        bool     s_pcPending = false;
        int      s_pcSlot = 0;
        int      s_vizPc = 0;           // 0 no target camera, 1 it sees us (the shot goes), 2 it sees none of the points (BLOCKS)
        constexpr float kPcReach = 0.35f;
        int      s_pcDiag[4] = {};      // overlay: t2r_peer_cam found, its answer (slot + 1), camera locator made, rays kicked
        constexpr float kShoulderBelowHead = 0.28f;

        bool    s_lastBlockValid = false;
        Vector3 s_lastBlockPos;
        Vector3 s_lastBlockDir;

        constexpr float kXSmoothTau = 0.12f;
        constexpr float kXSnapDist  = 1.5f;
        constexpr float kXHoldTime  = 0.15f;

        constexpr float kMinBlockDistanceDrawMarker = 5.0f;


        bool    s_xActive = false;
        Vector3 s_xSmoothed;
        float   s_xHold = 0.0f;
        float   s_xBlockDist = 0.0f;

        const uintptr_t kReticleScreenPosRva = T2R_RVA(0xC72670);

        constexpr float kReticleBlendInTime     = 0.12f;
        constexpr float kReticleBlendOutTime    = 0.10f;

        std::atomic<uint64_t> s_reticleOverride{ 0 };
        std::atomic<uint32_t> s_reticleStrength{ 0 };
        std::atomic<uint32_t> s_displaceAllowed{ 1 };
        SafetyHookInline s_hkReticlePos;

        float   s_reticleBlendT = 0.0f;
        Vector2 s_reticleTarget{};

        const uintptr_t kReticleUpdateBounds[][2] = {
            { T2R_RVA(0xF71B80), T2R_RVA(0xF71D34) },
            { T2R_RVA(0xF72E90), T2R_RVA(0xF73227) },
            { T2R_RVA(0xF744C0), T2R_RVA(0xF7460D) },
            { T2R_RVA(0xF75180), T2R_RVA(0xF75561) },
            { T2R_RVA(0xF75880), T2R_RVA(0xF7590D) },
            { T2R_RVA(0xF75CF0), T2R_RVA(0xF75DBD) },
            { T2R_RVA(0xF762C0), T2R_RVA(0xF76475) },
            { T2R_RVA(0xF7B310), T2R_RVA(0xF7B39D) },
        };

        bool RetAddrIsReticleUpdate(uintptr_t ret)
        {
            const uintptr_t rva = ret - g_base;
            for (const auto& b : kReticleUpdateBounds) {
                if (rva >= b[0] && rva < b[1])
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
                if (std::isfinite(dx) && std::isfinite(dy)) {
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
            void* target = reinterpret_cast<void*>(
                reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr)) +
                kReticleScreenPosRva);
            s_hkReticlePos = safetyhook::create_inline(
                target, reinterpret_cast<void*>(hk_ReticleScreenPos));
            TO1_LOG("[BARREL] reticle screen-pos hook (rva 0x%llx): %s\n",
                static_cast<unsigned long long>(kReticleScreenPosRva),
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

        const uintptr_t kReticleStateUpdateRvas[] = {
            T2R_RVA(0xF71B80), T2R_RVA(0xF72E90), T2R_RVA(0xF744C0), T2R_RVA(0xF75180),
            T2R_RVA(0xF75880), T2R_RVA(0xF75CF0), T2R_RVA(0xF762C0), T2R_RVA(0xF7B310) };
        const uintptr_t kSetWidgetColorRva = T2R_RVA(0x1E5B7C0);
        constexpr int kReticleStateHookCount =
            int(sizeof(kReticleStateUpdateRvas) / sizeof(kReticleStateUpdateRvas[0]));

        constexpr float kReticleGrey[4]  = { 0.70f, 0.70f, 0.70f, 0.80f };
        constexpr float kReticleWhite[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

        SafetyHookInline s_hkReticleState[kReticleStateHookCount];
        std::atomic<uintptr_t> s_reticleNode{ 0 };
        std::atomic<uint64_t>  s_reticleNodeStamp{ 0 };
        std::atomic<uint64_t>  s_tickStamp{ 0 };
        uintptr_t s_greyedNode = 0;
        float     s_greyedOrig[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

        constexpr uintptr_t kGui2NodeColorOffset = 928;
        constexpr uintptr_t kGui2NodeAlphaOffset = 956;

        using SetColorFn = void(__fastcall*)(uintptr_t, const float*);

        void RecomputeReticleCompositeOrigin(uintptr_t node);

        template <int N>
        uint64_t __fastcall hk_ReticleStateUpdate(uintptr_t node, uint64_t a2, uint64_t a3, uint64_t a4)
        {
            s_reticleNode.store(node, std::memory_order_release);
            s_reticleNodeStamp.store(s_tickStamp.load(std::memory_order_relaxed),
                std::memory_order_release);
            if (node) {
                const float aIn =
                    *reinterpret_cast<const float*>(node + kGui2NodeAlphaOffset);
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
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
            int ok = 0;
            for (int i = 0; i < kReticleStateHookCount; ++i) {
                s_hkReticleState[i] = safetyhook::create_inline(
                    reinterpret_cast<void*>(base + kReticleStateUpdateRvas[i]),
                    reinterpret_cast<void*>(thunks[i]));
                if (s_hkReticleState[i]) ++ok;
            }
            TO1_LOG("[BARREL] reticle state hooks: %d/%d installed\n",
                ok, kReticleStateHookCount);
        }

        const uintptr_t kGetSystemRva      = T2R_RVA(0x1270A80);

        const uintptr_t kCompositeOriginRecomputeRva     = T2R_RVA(0x1E4EE00);
        constexpr uintptr_t kGui2NodeFlags557Offset          = 557;
        constexpr uint8_t   kGui2NodeCompositedBit           = 0x40;
        constexpr uintptr_t kGui2NodeCompositeSlotOffset     = 708;
        constexpr uintptr_t kGui2MgrCompositeGridDimOffset   = 1973324;
        constexpr int       kGui2SystemId                    = 23;

        void RecomputeReticleCompositeOrigin(uintptr_t node)
        {
            const uint8_t flags =
                *reinterpret_cast<const uint8_t*>(node + kGui2NodeFlags557Offset);
            if ((flags & kGui2NodeCompositedBit) == 0)
                return;
            auto getSystem =
                GameFn<uintptr_t(__fastcall*)(int)>(static_cast<uint32_t>(kGetSystemRva));
            const uintptr_t sys = getSystem(kGui2SystemId);
            if (!sys)
                return;
            const uint8_t dim =
                *reinterpret_cast<const uint8_t*>(sys + kGui2MgrCompositeGridDimOffset);
            const uint8_t slot =
                *reinterpret_cast<const uint8_t*>(node + kGui2NodeCompositeSlotOffset);
            if (slot >= static_cast<uint8_t>(dim * dim))
                return;
            auto recompute = GameFn<void(__fastcall*)(uintptr_t, uint64_t, uint64_t)>(
                static_cast<uint32_t>(kCompositeOriginRecomputeRva));
            recompute(node, 0, 0);
        }


        void CaptureNodeColor(uintptr_t node, float out[4])
        {
            const uint32_t packed =
                *reinterpret_cast<const uint32_t*>(node + kGui2NodeColorOffset);
            out[0] = static_cast<float>(packed & 0xFF) / 255.0f;
            out[1] = static_cast<float>((packed >> 8) & 0xFF) / 255.0f;
            out[2] = static_cast<float>((packed >> 16) & 0xFF) / 255.0f;
            out[3] = static_cast<float>((packed >> 24) & 0xFF) / 255.0f;

            const bool looksGrey =
                std::fabs(out[0] - kReticleGrey[0]) < 0.02f &&
                std::fabs(out[1] - kReticleGrey[1]) < 0.02f &&
                std::fabs(out[2] - kReticleGrey[2]) < 0.02f;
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
            auto setColor = GameFn<SetColorFn>(static_cast<uint32_t>(kSetWidgetColorRva));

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

        bool ReadLocatorPos(uint64_t locator, Vector3& out)
        {
            if (!locator) return false;
            const Vector3* p = DC::Call<"get-locator-position", const Vector3>(locator);
            if (!p) return false;
            out = *p;
            return std::isfinite(out.x) && std::isfinite(out.y) && std::isfinite(out.z);
        }

        float Dist(const Vector3& a, const Vector3& b)
        {
            const Vector3 d = a - b;
            return std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        }

        bool WorldToScreen(const Vector3& p, Vector2& out)
        {
            const Vector2* f = DC::Call<"world-space-to-screen-space", const Vector2>(0, MEMORY::ALLOC_VECTOR(p));
            if (!f) return false;
            out = *f;
            return std::isfinite(out.x) && std::isfinite(out.y) &&
                   out.x >= 0.0f && out.x <= 1280.0f &&
                   out.y >= 0.0f && out.y <= 720.0f;
        }

        void DrawMarker2D(const Vector2& c, float half, uint32_t color)
        {
            DebugDrawCommon::DrawRectangle(c.x - half, c.y - half,
                                           c.x + half, c.y + half, color);
        }

        Quaternion QuatFromZTo(const Vector3& d)
        {
            const float w = 1.0f + d.z;
            if (w < 1e-4f)
                return { 1.0f, 0.0f, 0.0f, 0.0f };
            Quaternion q(-d.y, d.x, 0.0f, w);
            const float len = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
            return { q.x / len, q.y / len, q.z / len, q.w / len };
        }

        void SpawnImpactFx(const Vector3& pos, const Vector3& dir, int count)
        {
            const Quaternion rot = QuatFromZTo(dir);
            for (int i = 0; i < count; i++) {
                const uint64_t frame = MEMORY::ALLOC_BOUND_FRAME(pos, rot);
                if (!frame) return;
                const uint64_t handle = DC::Call<"spawn-particles-at-bound-frame">(kImpactSquib, frame, 0);
                TO1_LOG("[BARREL] impact fx at (%.2f %.2f %.2f) handle=%llx\n",
                    pos.x, pos.y, pos.z, static_cast<unsigned long long>(handle));
            }
        }

        void ResetPending()
        {
            s_camRayId = 0;
            s_barrelRayId = 0;
            s_barrelPending = false;
            s_targetObj = 0;
            s_headRayId = 0;
            s_headPending = false;
            s_shRayId = 0;
            s_shPending = false;
            s_pcPending = false;
            s_pcRay[0] = s_pcRay[1] = s_pcRay[2] = 0;
        }

        bool RayHit(uint64_t rayId)
        {
            const uint64_t raw = DC::Call<"wait-raycast-t">(rayId);
            if (raw == static_cast<uint64_t>(-1)) return false;
            return std::bit_cast<float>(static_cast<uint32_t>(raw)) >= 0.0f;
        }

        bool PeekRuleOn()
        {
            static bool on = true;
            static ULONGLONG at = 0;
            if (const ULONGLONG now = GetTickCount64(); now - at > 2000) {
                at = now;
                on = GetFileAttributesA("t2r-no-peek-rule.txt") == INVALID_FILE_ATTRIBUTES;
            }
            return on;
        }

        PeerCamFn PeerCam()
        {
            static PeerCamFn fn = nullptr;
            static ULONGLONG at = 0;
            if (!fn) {
                if (const ULONGLONG now = GetTickCount64(); now - at > 2000) {
                    at = now;
                    if (HMODULE h = GetModuleHandleA("t2r-ext.dll")) fn = reinterpret_cast<PeerCamFn>(GetProcAddress(h, "t2r_peer_cam"));
                }
            }
            return fn;
        }

        // the target camera's ray to one of our points: blocked = it stopped more than kPcReach short of the point (hitting the target's own
        // body counts as seen: the camera sits behind their shoulder)
        bool PcBlocked(uint64_t rayId, const Vector3& end)
        {
            if (!RayHit(rayId)) return false;
            const uint64_t loc = DC::Call<"wait-raycast">(rayId);
            Vector3 q;
            if (!loc || !ReadLocatorPos(loc, q)) return false;
            const uint64_t obj = DC::Call<"wait-raycast-get-object">(rayId);
            if (obj && obj == s_targetObj) return false;
            return Dist(q, end) > kPcReach;
        }

        uint64_t RightHandLocator(Vector3& outPos, Vector3& rawHand, const Vector3* aim)
        {
            Vector3 rootPos{};
            const uint64_t rootLoc = DC::Call<"get-object-locator">(SID("player"));
            if (!ReadLocatorPos(rootLoc, rootPos)) return 0;

            const uint64_t loc = DC::Call<"get-joint-locator">(SID("player"),
                SID("r_hand_prop_attachment"));
            if (!ReadLocatorPos(loc, outPos)) return 0;
            rawHand = outPos;

            const float pull = PeekRuleOn() ? g_bodyPull : 0.0f;
            Vector3 pulled = outPos;
            bool clavDone = false;
            if (PeekRuleOn() && g_clavRay && aim) {
                Vector3 sp{};
                const uint64_t sl = DC::Call<"get-joint-locator">(SID("player"), SID("spineb"));
                float ax = aim->x - outPos.x, az = aim->z - outPos.z;
                const float al = __builtin_sqrtf(ax * ax + az * az);
                if (sl && ReadLocatorPos(sl, sp) && al > 0.05f) {
                    ax /= al; az /= al;
                    const float rx = az, rz = -ax;                     // across the aim line (sign does not matter: side comes from the hand)
                    const float lat = (outPos.x - sp.x) * rx + (outPos.z - sp.z) * rz;
                    const float hx = outPos.x - sp.x, hz = outPos.z - sp.z;
                    if (hx * hx + hz * hz < 1.0f) {                    // a sane joint pair (under 1 m apart)
                        const float want = (lat >= 0.0f ? 1.0f : -1.0f) * g_sideKeep;
                        pulled.x += rx * (want - lat);
                        pulled.z += rz * (want - lat);
                        clavDone = true;
                    }
                }
            }
            if (pull > 0.0f && !clavDone) {
                Vector3 head{};
                const uint64_t hl = DC::Call<"get-joint-locator">(SID("player"), SID("headb"));
                if (hl && ReadLocatorPos(hl, head)) {
                    const float dx = head.x - outPos.x, dz = head.z - outPos.z;
                    if (dx * dx + dz * dz < 1.0f) {                 // a sane joint (under 1 m away)
                        pulled.x += dx * pull;
                        pulled.z += dz * pull;
                    }
                }
            }

            // 12-09: with the sideways barrel point, the height is the barrel's own (hand + 0.07 m), not the ext's lift towards the camera
            // (barrel_lift_tick: up to 0.60 m, camera height - 0.12 m), which put the start at head height when aiming.
            const float vlift = clavDone ? kBarrelOwnLift : g_rHandVOffset;
            if (vlift > 0.0f || pulled.x != outPos.x || pulled.z != outPos.z) {
                Vector3 lifted = pulled;
                Vector3 side{};
                const uint64_t sv  = MEMORY::ALLOC_VECTOR({ g_rHandHOffset, 0.0f, 0.0f });
                const uint64_t off = sv ? DC::Call<"offset-locator">(rootLoc, sv) : 0;
                if (off && ReadLocatorPos(off, side)) {
                    lifted.x += side.x - rootPos.x;
                    lifted.z += side.z - rootPos.z;
                }
                lifted.y += vlift;
                lifted.x += g_rHandHOffset;
                const uint64_t pt = DC::Call<"alloc-point">(lifted.x, lifted.y,
                    lifted.z, 0);
                if (pt && pt != static_cast<uint64_t>(-1)) {
                    DC::Call<"set-locator-position">(loc, pt);
                    Vector3 check{};
                    if (ReadLocatorPos(loc, check))
                        outPos = check;
                }
            }

            return loc;
        }

        // The ray from `from` to `target` (read one tick after it was kicked) stopped more than kAlignTolerance short, on something that is not
        // the object the camera ray hit.
        // 12-09 test visualizer (test builds only, t2r-barrel-draw.txt next to the exe): what the barrel ray hit last tick and why it
        // did or did not count. 0 = reached the aimed point, 1 = hit the aimed object, 2 = stopped within kAlignTolerance of the aimed
        // point, 3 = stopped further than kNearBlock from its start, 4 = counts (blocks).
        Vector3 s_vizHit{};
        int     s_vizWhy = 0;
        Vector3 s_vizHeadHit{};      // 12-11: where the head ray stopped (s_vizHead == 2)
        float   s_vizHeadDist = 0.0f;
        Vector3 s_vizShHit{};
        float   s_vizShDist = 0.0f;
        int     s_vizSh = 0;            // 12-11: the shoulder ray this tick, as s_vizHead
        int     s_vizHead = 0;      // 12-11: the head ray this tick: 0 not asked (side ray clear / no head joint), 1 clear = the shot goes, 2 blocked too
        float   s_vizDist = 0.0f;

        bool EvalRay(uint64_t rayId, const Vector3& from, const Vector3& target, Vector3& hitPos, float& miss, bool fullLength = false)
        {
            const bool barrel = &from == &s_barrelFrom;
            if (barrel) s_vizWhy = 0;
            if (!RayHit(rayId)) return false;
            const uint64_t loc = DC::Call<"wait-raycast">(rayId);
            Vector3 q;
            if (!loc || !ReadLocatorPos(loc, q)) return false;
            const uint64_t hitObj = DC::Call<"wait-raycast-get-object">(rayId);
            miss = Dist(q, target);
            if (barrel) { s_vizHit = q; s_vizDist = Dist(from, q); }
            if (hitObj && hitObj == s_targetObj) { if (barrel) s_vizWhy = 1; return false; }
            if (miss <= kAlignTolerance) { if (barrel) s_vizWhy = 2; return false; }
            // 12-11 (user A/B: B 2.2 m off the jamb A hugs read CLEAR and shot A; A read BLOCKED on the same jamb): cover counts near EITHER end
            // of the line - within kNearBlock of the shooter or of the aimed point. The same jamb now stops both. Cover in the middle still passes.
            // 12-11 later (user A/B, a doorway two frames deep: B's line met the outer frame 2.1 m out and > 2 m from A, read 'mid-way' and
            // shot A; A's line met the inner frame 1.4 m out): the body rays (head, shoulder: fullLength) count cover ALONG THE WHOLE LINE - the
            // same segment both ways, so both players get the same answer. Two body rays OR'd: a thin post in one line does not block.
            if (!fullLength && Dist(from, q) > kNearBlock && miss > kNearBlock) { if (barrel) s_vizWhy = 3; return false; }
            if (barrel) s_vizWhy = 4;
            hitPos = q;
            return true;
        }

        bool VizOn()
        {
#if defined(T2R_MM_PORT) && T2R_MM_PORT != 7001
            static bool on = false;
            static ULONGLONG at = 0;
            if (const ULONGLONG now = GetTickCount64(); now - at > 1000) {
                at = now;
                on = GetFileAttributesA("t2r-barrel-draw.txt") != INVALID_FILE_ATTRIBUTES;
            }
            return on;
#else
            return false;
#endif
        }

        // 12-11 labelled samples (user: "i record with obs, and try a lot of variations of where the player should be able to shoot, and you use
        // that data to find the best balance"): '=' (or numpad +) = "I should be able to shoot here", '-' (or numpad -) = "this should block".
        // Each press appends every signal of this tick to t2r-barrel-samples.csv next to the exe; the rule is fitted offline from the rows.
        int  s_sampleN = 0, s_sampleLast = 0;
        ULONGLONG s_sampleAt = 0;
        void SampleKeys(bool blocked)
        {
            static bool upPrev = false, downPrev = false;
            const bool up = (GetAsyncKeyState(VK_OEM_PLUS) & 0x8000) || (GetAsyncKeyState(VK_ADD) & 0x8000);
            const bool down = (GetAsyncKeyState(VK_OEM_MINUS) & 0x8000) || (GetAsyncKeyState(VK_SUBTRACT) & 0x8000);
            const int label = (up && !upPrev) ? 1 : (down && !downPrev) ? 2 : 0;
            upPrev = up; downPrev = down;
            if (!label || GetForegroundWindow() == nullptr) return;
            FILE* f = nullptr;
            const bool fresh = GetFileAttributesA("t2r-barrel-samples.csv") == INVALID_FILE_ATTRIBUTES;
            if (fopen_s(&f, "t2r-barrel-samples.csv", "a") != 0 || !f) return;
            if (fresh)
                fprintf(f, "tick_ms,label,decision,barrel_why,barrel_stop_m,barrel_len_m,from_x,from_y,from_z,aim_x,aim_y,aim_z,head_x,head_y,head_z,"
                           "head_ray,head_stop_m,shoulder_ray,shoulder_stop_m,cam_rule,cam_slot,cam_x,cam_y,cam_z,cam_ext,cam_answer,cam_locator,cam_rays\n");
            const Vector3 a = s_barrelFrom, b = s_barrelTarget, h = s_headFrom, c = s_pcFrom;
            fprintf(f, "%llu,%s,%s,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%.3f,%d,%.3f,%d,%d,%.3f,%.3f,%.3f,%d,%d,%d,%d\n",
                static_cast<unsigned long long>(GetTickCount64()), label == 1 ? "shoot" : "block", blocked ? "blocked" : "clear",
                s_vizWhy, s_vizDist, Dist(a, b), a.x, a.y, a.z, b.x, b.y, b.z, h.x, h.y, h.z, s_vizHead, s_vizHeadDist, s_vizSh, s_vizShDist,
                s_vizPc, s_pcSlot, c.x, c.y, c.z, s_pcDiag[0], s_pcDiag[1], s_pcDiag[2], s_pcDiag[3]);
            fclose(f);
            s_sampleN++; s_sampleLast = label; s_sampleAt = GetTickCount64();
        }

        // Dotted ray on screen: green dots up to where the ray stopped, red after it; a white square at the start, yellow at the aimed point.
        void DrawViz(bool blocked)
        {
            const Vector3 a = s_barrelFrom, b = s_barrelTarget;
            const bool stopped = s_vizWhy != 0 && s_vizWhy != 5;
            const float total = Dist(a, b);
            SampleKeys(blocked);
            if (s_sampleAt && GetTickCount64() - s_sampleAt < 2000)
                DebugDrawCommon::DrawTextPrintV(600.0f, 390.0f, 0.8f, s_sampleLast == 1 ? kColClear : kColBlocked, "sample %d saved: %s (game said %s)", s_sampleN,
                    s_sampleLast == 1 ? "SHOULD SHOOT" : "SHOULD BLOCK", blocked ? "blocked" : "clear");
            if (total < 0.05f) return;
            constexpr int kDots = 48;
            for (int i = 0; i <= kDots; i++) {
                const float t = static_cast<float>(i) / kDots;
                const Vector3 p = a + (b - a) * t;
                Vector2 sp;
                if (!WorldToScreen(p, sp)) continue;
                const bool past = stopped && t * total > s_vizDist;
                DrawMarker2D(sp, i == 0 ? 3.0f : 1.5f, i == 0 ? _rgb(255, 255, 255) : past ? kColBlocked : kColClear);
            }
            Vector2 sp;
            if (stopped && WorldToScreen(s_vizHit, sp)) DrawMarker2D(sp, 3.0f, s_vizWhy == 4 ? kColBlocked : _rgb(255, 160, 0));
            if (WorldToScreen(b, sp)) DrawMarker2D(sp, 2.5f, kColTarget);
            static const char* const kWhy[] = { "reached the aimed point", "hit the aimed object (ok)", "stopped next to the aimed point (ok)",
                                                "stopped mid-way (cover far from both ends)", "stopped by cover near you or the target - BLOCKS", "aimed point too close - last decision kept" };
            DebugDrawCommon::DrawTextPrintV(600.0f, 420.0f, 0.8f, blocked ? kColBlocked : kColClear, "%s", blocked ? "BARREL BLOCKED" : "BARREL CLEAR");
            DebugDrawCommon::DrawTextPrintV(600.0f, 440.0f, 0.7f, kColTarget, "ray: %s, %.2f m from start (cover counts within %.1f m)",
                kWhy[s_vizWhy < 0 || s_vizWhy > 5 ? 0 : s_vizWhy], stopped ? s_vizDist : total, kNearBlock);
            DebugDrawCommon::DrawTextPrintV(600.0f, 460.0f, 0.7f, kColTarget, "origin %s (%.2f %.2f %.2f)", g_clavRay ? "barrel, moved in to the body" : "hand",
                a.x, a.y, a.z);
            if (s_vizHead == 1) DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColClear, "head ray: clear - the target sees your head, the shot goes");
            if (s_vizHead == 2) DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColBlocked, "head ray: blocked too, %.2f m from the head (%.2f %.2f %.2f) - BLOCKS",
                s_vizHeadDist, s_vizHeadHit.x, s_vizHeadHit.y, s_vizHeadHit.z);
            if (s_vizHead) {       // 12-11: the head ray as cyan dots, a cyan square where it stopped
                const Vector3 h = s_headFrom;
                for (int i = 0; i <= 32; i++) {
                    const float t = static_cast<float>(i) / 32;
                    Vector2 hp;
                    if (WorldToScreen(h + (b - h) * t, hp)) DrawMarker2D(hp, i == 0 ? 3.0f : 1.2f, _rgb(0, 220, 255));
                }
                Vector2 hp;
                if (s_vizHead == 2 && WorldToScreen(s_vizHeadHit, hp)) DrawMarker2D(hp, 4.0f, _rgb(0, 220, 255));
            }
            DebugDrawCommon::DrawTextPrintV(600.0f, 540.0f, 0.6f, kColTarget, "target camera lookup: ext %d, answer %d, locator %d, rays %d",
                s_pcDiag[0], s_pcDiag[1], s_pcDiag[2], s_pcDiag[3]);
            if (s_vizPc) {
                DebugDrawCommon::DrawTextPrintV(600.0f, 520.0f, 0.7f, s_vizPc == 1 ? kColClear : kColBlocked, "target camera (slot %d): %s", s_pcSlot,
                    s_vizPc == 1 ? "sees you - the shot goes (decides)" : "sees none of you - BLOCKS (decides)");
                for (int k = 0; k < 3; k++) {
                    if (!s_pcRay[k] && k) continue;
                    for (int i = 0; i <= 24; i++) {
                        const float t = static_cast<float>(i) / 24;
                        Vector2 hp;
                        if (WorldToScreen(s_pcFrom + (s_pcEnd[k] - s_pcFrom) * t, hp)) DrawMarker2D(hp, i == 0 ? 3.0f : 1.2f, _rgb(255, 220, 0));
                    }
                }
            }
            if (s_vizSh == 1) DebugDrawCommon::DrawTextPrintV(600.0f, 500.0f, 0.7f, kColClear, "shoulder ray: clear - the target sees your shoulder, the shot goes");
            if (s_vizSh == 2) DebugDrawCommon::DrawTextPrintV(600.0f, 500.0f, 0.7f, kColBlocked, "shoulder ray: blocked too, %.2f m from the shoulder - BLOCKS",
                s_vizShDist);
            if (s_vizSh) {       // the shoulder ray as magenta dots, a magenta square where it stopped
                const Vector3 h = s_shFrom;
                for (int i = 0; i <= 32; i++) {
                    const float t = static_cast<float>(i) / 32;
                    Vector2 hp;
                    if (WorldToScreen(h + (b - h) * t, hp)) DrawMarker2D(hp, i == 0 ? 3.0f : 1.2f, _rgb(255, 60, 220));
                }
                Vector2 hp;
                if (s_vizSh == 2 && WorldToScreen(s_vizShHit, hp)) DrawMarker2D(hp, 4.0f, _rgb(255, 60, 220));
            }
        }

        // Start of the head ray: the headb joint's x/z (moved g_headSlack towards the hand), height = the barrel ray's height (it already
        // follows the camera for counters and ledges, ext barrel_lift_tick) but never below the head joint. Uses the head joint's locator
        // the way the hand's is used: move it, then kick from it.
        uint64_t HeadLocator(const Vector3& handStart, const Vector3& handRaw, Vector3& outPos)
        {
            const uint64_t hl = DC::Call<"get-joint-locator">(SID("player"), SID("headb"));
            Vector3 head{};
            if (!hl || !ReadLocatorPos(hl, head)) return 0;
            const float dx = handRaw.x - head.x, dz = handRaw.z - head.z;
            const float d2 = dx * dx + dz * dz;
            if (d2 >= 1.0f) return 0;                                  // not a sane pair of joints (over 1 m apart)
            Vector3 p = head;
            if (d2 > 1e-6f && g_headSlack > 0.0f) {
                const float d = std::sqrt(d2);
                const float s = g_headSlack < d ? g_headSlack : d;
                p.x += dx / d * s;
                p.z += dz / d * s;
            }
            (void)handStart;
            p.y = head.y;                                              // 12-11: the head's own height (was: the barrel ray's, lifted towards the camera)
            const uint64_t pt = DC::Call<"alloc-point">(p.x, p.y, p.z, 0);
            if (!pt || pt == static_cast<uint64_t>(-1)) return 0;
            DC::Call<"set-locator-position">(hl, pt);
            Vector3 check{};
            if (!ReadLocatorPos(hl, check)) return 0;
            outPos = check;
            return hl;
        }

        // 12-11: the gun-side shoulder: spineb's x/z moved kShoulderOut towards the hand, height kShoulderBelowHead under headb.
        uint64_t ShoulderLocator(const Vector3& handRaw, Vector3& outPos)
        {
            const uint64_t hl = DC::Call<"get-joint-locator">(SID("player"), SID("headb"));
            Vector3 head{};
            if (!hl || !ReadLocatorPos(hl, head)) return 0;
            const uint64_t sl = DC::Call<"get-joint-locator">(SID("player"), SID("spineb"));
            Vector3 sp{};
            if (!sl || !ReadLocatorPos(sl, sp)) return 0;
            const float dx = handRaw.x - sp.x, dz = handRaw.z - sp.z;
            const float d2 = dx * dx + dz * dz;
            if (d2 >= 1.0f || d2 < 1e-6f) return 0;
            const float d = std::sqrt(d2);
            const float s = kShoulderOut < d ? kShoulderOut : d;
            Vector3 p = sp;
            p.x += dx / d * s;
            p.z += dz / d * s;
            p.y = head.y - kShoulderBelowHead;
            const uint64_t pt = DC::Call<"alloc-point">(p.x, p.y, p.z, 0);
            if (!pt || pt == static_cast<uint64_t>(-1)) return 0;
            DC::Call<"set-locator-position">(sl, pt);
            Vector3 check{};
            if (!ReadLocatorPos(sl, check)) return 0;
            outPos = check;
            return sl;
        }
    }

    bool ShotBlocked()
    {
        return g_enabled && s_blocked.load(std::memory_order_relaxed);
    }

    namespace {
        struct LatchedProjectile {
            uint32_t id = 0;
            bool     blocked = false;
        };
        constexpr uintptr_t kProjectileBulletArgs = 0x6C0;
        constexpr uintptr_t kProcessIdOffset = 148;
        std::mutex        s_latchLock;
        LatchedProjectile s_latched[8];
        unsigned          s_latchNext = 0;
    }

    void LatchProjectile(uintptr_t process)
    {
        if (!process) return;
        const uint32_t id = *reinterpret_cast<const uint32_t*>(process + kProcessIdOffset);
        if (!id) return;
        const bool blocked = ShotBlocked();
        std::lock_guard<std::mutex> g(s_latchLock);
        s_latched[s_latchNext] = { id, blocked };
        s_latchNext = (s_latchNext + 1) % std::size(s_latched);
    }

    // Bows and crossbows: the arrow lands after the release, so the blocked state that counts is the one at the release, not at the
    // impact (a player hidden behind a corner could release while blocked and step out, or the other way round). The latch by
    // projectile id above misses arrows on the live builds, and the impact then read the state of the moment it landed. Every local
    // shot (hk_Shot, the release itself) records its state here; an impact from the projectile process with no latch entry takes the
    // newest release within kReleaseKeepMs.
    namespace {
        constexpr uint64_t    kReleaseKeepMs = 8000;
        std::atomic<bool>     s_relBlocked{ false };
        std::atomic<uint64_t> s_relAtMs{ 0 };
    }

    void NoteLocalRelease()
    {
        s_relBlocked.store(ShotBlocked(), std::memory_order_relaxed);
        s_relAtMs.store(GetTickCount64(), std::memory_order_relaxed);
    }

    bool ImpactBlocked(uintptr_t bulletArgs, bool fromProjectile)
    {
        if (bulletArgs >= kProjectileBulletArgs) {
            const uint32_t id = *reinterpret_cast<const uint32_t*>(
                bulletArgs - kProjectileBulletArgs + kProcessIdOffset);
            std::lock_guard<std::mutex> g(s_latchLock);
            for (const LatchedProjectile& e : s_latched)
                if (id && e.id == id)
                    return e.blocked;
        }
        if (fromProjectile && g_enabled) {
            const uint64_t at = s_relAtMs.load(std::memory_order_relaxed);
            if (at && GetTickCount64() - at <= kReleaseKeepMs)
                return s_relBlocked.load(std::memory_order_relaxed);
        }
        return ShotBlocked();
    }

    void NotifyDeniedImpact()
    {
        s_pendingFx.fetch_add(1, std::memory_order_relaxed);
    }

    static void TickImpl()
    {
        if (!g_enabled || !ENTITY::DOES_EXIST(SID("player"))) {
            ResetPending();
            s_pendingFx.store(0, std::memory_order_relaxed);
            s_lastBlockValid = false;
            s_xActive = false;
            ClearReticleOverride();
            UpdateReticleGrey(false);
            s_blocked.store(false, std::memory_order_relaxed);
            return;
        }

        if (const int fx = s_pendingFx.exchange(0, std::memory_order_relaxed);
            fx > 0 && s_lastBlockValid)
            SpawnImpactFx(s_lastBlockPos, s_lastBlockDir,
                fx < kMaxFxPerTick ? fx : kMaxFxPerTick);

        if (!DC::Call<"player-is-aiming?">()) {
            ResetPending();
            s_xActive = false;
            ClearReticleOverride();
            UpdateReticleGrey(false);
            s_blocked.store(false, std::memory_order_relaxed);
            return;
        }

        uint64_t camHitLoc = 0;
        uint64_t camHitObj = 0;
        Vector3  camHit{};
        bool     camHitValid = false;
        if (s_camRayId) {
            const bool camMissed = !RayHit(s_camRayId);
            camHitLoc = DC::Call<"wait-raycast">(s_camRayId);
            if (!camMissed && camHitLoc) {
                camHitValid = ReadLocatorPos(camHitLoc, camHit);
                camHitObj = DC::Call<"wait-raycast-get-object">(s_camRayId);
            }
        }

        bool    blocked = false;
        bool    headBlocked = false;
        Vector3 blockPos{};
        float   blockMiss = 0.0f;
        float   blockDist = 0.0f;
        Vector3 blockFrom{};
        if (s_barrelRayId && s_barrelPending) {
            Vector3 q{};
            float miss = 0.0f;
            if (EvalRay(s_barrelRayId, s_barrelFrom, s_barrelTarget, q, miss)) {
                blocked = true;
                blockPos = q;
                blockMiss = miss;
                blockFrom = s_barrelFrom;
            }
        }
        // 12-11 (user: "go ahead"): EXPOSURE decides. The shot goes when the target is in line with our head OR our gun-side shoulder (cover
        // counts only within kNearBlock of the ray start, as for the barrel ray). The barrel ray no longer decides when either body ray exists:
        // it used to pass a corner hugger whose 0.09 m side point slipped past the edge with head and shoulder hidden. Doorway with the body in
        // view: clear. Only the gun round a corner: blocked. Open ground: clear (no cover near us). No body ray this tick = the barrel ray alone.
        s_vizHead = 0;
        s_vizSh = 0;
        bool haveBody = false, bodyBlocked = true;
        Vector3 bodyPos{}, bodyFrom{};
        float bodyMiss = 0.0f;
        if (s_headRayId && s_headPending) {
            Vector3 q{};
            float miss = 0.0f;
            headBlocked = EvalRay(s_headRayId, s_headFrom, s_barrelTarget, q, miss, true);
            s_vizHead = headBlocked ? 2 : 1;
            haveBody = true;
            if (headBlocked) { s_vizHeadHit = q; s_vizHeadDist = Dist(s_headFrom, q); bodyPos = q; bodyFrom = s_headFrom; bodyMiss = miss; }
            else bodyBlocked = false;
        }
        if (s_shRayId && s_shPending) {
            Vector3 q{};
            float miss = 0.0f;
            const bool shBlocked = EvalRay(s_shRayId, s_shFrom, s_barrelTarget, q, miss, true);
            s_vizSh = shBlocked ? 2 : 1;
            if (shBlocked) { s_vizShHit = q; s_vizShDist = Dist(s_shFrom, q); if (!haveBody || !headBlocked) { bodyPos = q; bodyFrom = s_shFrom; bodyMiss = miss; } }
            else bodyBlocked = false;
            haveBody = true;
        }
        if (haveBody) {
            if (!bodyBlocked) blocked = false;
            else if (!blocked) { blocked = true; blockPos = bodyPos; blockFrom = bodyFrom; blockMiss = bodyMiss; }   // (the X at the body ray's stop)
        }
        s_vizPc = 0;
        if (s_pcPending) {
            int n = 0;
            bool seen = false;
            for (int k = 0; k < 3; k++)
                if (s_pcRay[k]) { n++; if (!PcBlocked(s_pcRay[k], s_pcEnd[k])) seen = true; }
            if (n) {
                s_vizPc = seen ? 1 : 2;
                if (seen) blocked = false;
                else if (!blocked) {
                    blocked = true;
                    blockFrom = s_barrelFrom;
                    const Vector3 d = s_barrelTarget - s_barrelFrom;
                    const float l = Dist(s_barrelTarget, s_barrelFrom);
                    blockPos = l > 0.6f ? s_barrelFrom + d * (0.5f / l) : s_barrelFrom;
                }
            }
        }
        // 12-10 (user A test: "sometimes it bugs out", BARREL CLEAR with the aimed point 1.16 m from the start, at the corner): the camera
        // ray hit something right next to the shooter (the corner edge / the shooter's own side) for a frame, so the barrel ray "reached"
        // it and the check read clear. An aimed point closer than kMinAimDist to the start tells nothing: keep the last decision.
        {
            static bool s_keep = false;
            if (s_barrelPending && Dist(s_barrelFrom, s_barrelTarget) < kMinAimDist) {
                blocked = s_keep;
                if (blocked && !s_lastBlockValid) blocked = false;
                if (blocked) { blockFrom = s_barrelFrom; blockPos = s_lastBlockPos; }
                s_vizWhy = 5;
            }
            s_keep = blocked;
        }
        if (blocked) {
            const Vector3 back = blockFrom - blockPos;
            blockDist = Dist(blockFrom, blockPos);
            if (blockDist > 1e-3f) {
                s_lastBlockPos = blockPos;
                s_lastBlockDir = back / blockDist;
                s_lastBlockValid = true;
            }
        }

        // (s_blocked - what stops the shot and denies the hit - is set at the end of the tick: blocked AND its mark on screen)
        static bool s_rawBlocked = false;
        const bool wasBlocked = s_rawBlocked;
        s_rawBlocked = blocked;
        if (wasBlocked != blocked) {
            if (blocked) {
                TO1_LOG("[BARREL] BLOCKED  ray origin=%s (%.2f %.2f %.2f) stopped at "
                        "(%.2f %.2f %.2f), %.2fm short of camera hit (%.2f %.2f %.2f)\n",
                    headBlocked ? "head" : "r-hand",
                    blockFrom.x, blockFrom.y, blockFrom.z,
                    blockPos.x, blockPos.y, blockPos.z, blockMiss,
                    s_barrelTarget.x, s_barrelTarget.y, s_barrelTarget.z);
            }
            else {
                TO1_LOG("[BARREL] clear\n");
            }
        }

        const float dt = TIME::GET_DELTA_TIME();
        if (blocked) {
            if (!s_xActive || Dist(blockPos, s_xSmoothed) > kXSnapDist) {
                s_xSmoothed = blockPos;
            } else {
                const float a = 1.0f - std::exp(-dt / kXSmoothTau);
                s_xSmoothed = s_xSmoothed + (blockPos - s_xSmoothed) * a;
            }
            s_xActive = true;
            s_xHold = kXHoldTime;
            s_xBlockDist = blockDist;
        } else if (s_xActive) {
            s_xHold -= dt;
            if (s_xHold <= 0.0f)
                s_xActive = false;
        }

        bool    wantOverride = false;
        Vector2 overrideS{};
        // The shot is held back only while the player SEES the block (no mark on screen = the gun fires): the X drawn (MarkerWidget), the reticle moved onto it (MovingReticle,
        // its hook in) or greyed (GreyReticle) - each only for a block point on screen within kMinBlockDistanceDrawMarker. No mark = no block.
        bool    shown = false;
        bool    onScreen = false;
        const net::gui2::ReticleMode mode = net::gui2::GetReticleMode();
        if (s_xActive) {
            Vector2 s;
            if (WorldToScreen(s_xSmoothed, s) &&
                s_xBlockDist <= kMinBlockDistanceDrawMarker) {
                onScreen = true;
                if (mode == net::gui2::ReticleMode::MovingReticle) {
                    EnsureReticleHook();
                    EnsureReticleNodeHooks();
                    if (s_hkReticlePos) {
                        wantOverride = true;
                        overrideS = s;
                        shown = true;
                    }
                }
#ifdef TO1_DEBUG
                if (g_drawDebug) {
                    shown = true;
                    constexpr float kXScale = 1.2f;
                    const vec2 sz = DebugDrawCommon::GetTextWidthHeight("X", kXScale);
                    DebugDrawCommon::DrawTextPrintV(s.x - sz.x * 0.5f, s.y - sz.y * 0.5f,
                        kXScale, kColBlocked, "X - %.2f", s_xBlockDist);
                }
                else
#endif
                if (mode == net::gui2::ReticleMode::MarkerWidget) {
                    shown = true;
                    constexpr float kXScale = 1.2f;
                    const vec2 sz = DebugDrawCommon::GetTextWidthHeight("X", kXScale);
                    DebugDrawCommon::DrawTextPrintV(s.x - sz.x * 0.5f, s.y - sz.y * 0.5f,
                        kXScale, kColBlocked, "X");
                }
            }
        }
        UpdateReticleBlend(dt, wantOverride, overrideS);
        const bool grey = onScreen && mode == net::gui2::ReticleMode::GreyReticle;
        UpdateReticleGrey(grey);
        if (grey) shown = true;
        s_blocked.store(blocked && shown, std::memory_order_relaxed);
        if (VizOn()) DrawViz(blocked);

#ifdef TO1_DEBUG
        if (g_drawDebug) {
            Vector2 s;
            if (camHitValid && WorldToScreen(camHit, s))
                DrawMarker2D(s, 3.0f, kColTarget);
            if (camHitValid)
                engine::debugdraw::Line(s_barrelFrom, s_barrelTarget,
                    blocked ? kColBlocked : kColClear);
            const char* status = blocked ? "<color=red>BARREL BLOCKED</color>"
                                         : "<color=green>BARREL CLEAR</color>";
            DebugDrawCommon::DrawTextPrintV(600.0f, 420.0f, 0.8f,
                blocked ? kColBlocked : kColClear, "%s", status);
            if (blocked)
                DebugDrawCommon::DrawTextPrintV(600.0f, 440.0f, 0.7f, kColBlocked,
                    "miss %.2fm", blockMiss);
            DebugDrawCommon::DrawTextPrintV(600.0f, 460.0f, 0.7f, kColTarget,
                "origin r-hand (%.2f %.2f %.2f)",
                s_barrelFrom.x, s_barrelFrom.y, s_barrelFrom.z);
            if (const uint64_t surfSid = engine::meshray::LastSurfaceSid()) {
                const std::string surf =
                    NdGameSdk::Sidbase::StringIdToStringInternal(surfSid);
                DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColTarget,
                    "surface %s", surf.c_str());
            }
            else if (engine::meshray::LastHitValid()) {
                DebugDrawCommon::DrawTextPrintV(600.0f, 480.0f, 0.7f, kColTarget,
                    "surface <passthrough>");
            }
        }
#endif

        s_camRayId = 0;
        const uint64_t camFrom = DC::Call<"camera-through-reticle-locator">();
        if (camFrom) {
            const uint64_t fwd = MEMORY::ALLOC_VECTOR({ 0.0f, 0.0f, kCamRayLength });
            const uint64_t camTo = fwd ? DC::Call<"offset-locator">(camFrom, fwd) : 0;
            if (camTo)
                s_camRayId = DC::Call<"kick-raycast">(camFrom, camTo,
                    SID("player"), kRaycastMask);
#ifdef TO1_DEBUG
            if (g_drawDebug && camHitValid) {
                Vector3 camPos{};
                if (ReadLocatorPos(camFrom, camPos)) {
                    const Vector3 d = camHit - camPos;
                    const float len = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                    if (len > 0.1f)
                        engine::meshray::Kick(camPos, camHit + d / len * 0.5f);
                }
            }
#endif
        }

        s_barrelRayId = 0;
        s_barrelPending = false;
        s_targetObj = 0;
        s_headRayId = 0;
        s_headPending = false;
        s_shRayId = 0;
        s_shPending = false;
        s_pcPending = false;
        s_pcRay[0] = s_pcRay[1] = s_pcRay[2] = 0;
        if (camHitValid && camHitLoc) {
            Vector3 castFromPos{}, rawHand{};
            const uint64_t castFrom = RightHandLocator(castFromPos, rawHand, &camHit);
            if (castFrom) {
                s_barrelRayId = DC::Call<"kick-raycast">(castFrom, camHitLoc,
                    SID("player"), kRaycastMask);
                if (s_barrelRayId) {
                    s_barrelPending = true;
                    s_barrelFrom = castFromPos;
                    s_barrelTarget = camHit;
                    s_targetObj = camHitObj;
                }
                uint64_t pcHeadLoc = 0, pcShLoc = 0;
                Vector3 pcHeadPos{}, pcShPos{};
                if (g_headRay && PeekRuleOn()) {
                    Vector3 headFromPos{};
                    if (const uint64_t headLoc = HeadLocator(castFromPos, rawHand, headFromPos)) {
                        pcHeadLoc = headLoc; pcHeadPos = headFromPos;
                        s_headRayId = DC::Call<"kick-raycast">(headLoc, camHitLoc,
                            SID("player"), kRaycastMask);
                        if (s_headRayId) {
                            s_headPending = true;
                            s_headFrom = headFromPos;
                        }
                    }
                    Vector3 shFromPos{};
                    if (const uint64_t shLoc = ShoulderLocator(rawHand, shFromPos)) {
                        pcShLoc = shLoc; pcShPos = shFromPos;
                        s_shRayId = DC::Call<"kick-raycast">(shLoc, camHitLoc, SID("player"), kRaycastMask);
                        if (s_shRayId) {
                            s_shPending = true;
                            s_shFrom = shFromPos;
                        }
                    }
                }
                s_pcDiag[0] = s_pcDiag[1] = s_pcDiag[2] = s_pcDiag[3] = 0;
                if (PeekRuleOn()) {
                    if (const PeerCamFn pc = PeerCam()) {
                        s_pcDiag[0] = 1;
                        const float aim[3] = { camHit.x, camHit.y, camHit.z };
                        float c[3];
                        const int sl = pc(aim, c);
                        s_pcDiag[1] = sl;
                        if (sl) {
                            const uint64_t zero = MEMORY::ALLOC_VECTOR({ 0.0f, 0.0f, 0.0f });
                            const uint64_t camLoc = zero ? DC::Call<"offset-locator">(castFrom, zero) : 0;
                            const uint64_t pt = DC::Call<"alloc-point">(c[0], c[1], c[2], 0);
                            s_pcDiag[2] = (camLoc ? 1 : 0) + (pt && pt != static_cast<uint64_t>(-1) ? 2 : 0);
                            if (camLoc && pt && pt != static_cast<uint64_t>(-1)) {
                                DC::Call<"set-locator-position">(camLoc, pt);
                                const uint64_t ends[3] = { pcHeadLoc, pcShLoc, castFrom };
                                const Vector3 endPos[3] = { pcHeadPos, pcShPos, castFromPos };
                                for (int k = 0; k < 3; k++) {
                                    s_pcRay[k] = ends[k] ? DC::Call<"kick-raycast">(camLoc, ends[k], SID("player"), kRaycastMask) : 0;
                                    s_pcEnd[k] = endPos[k];
                                    if (s_pcRay[k]) { s_pcPending = true; s_pcDiag[3]++; }
                                }
                                s_pcFrom = Vector3{ c[0], c[1], c[2] };
                                s_pcSlot = sl - 1;
                            }
                        }
                    }
                }
            }
        }
    }

    // t2r-ext draws its HUD right after this (v1.08 FUN_180015a70, the per-frame marker draw): a hook slot, as loader/t2r-hook.hpp.
    T2R_HOOK_ENTRY void Tick() { T2R_HOOKABLE(&TickImpl)(); }
}

// t2r-ext address table: this file's entries (tools/winmm_abi/abi_map.txt, loader/t2r-abi.hpp)
#define T2R_ABI_TU 17
#include "loader/t2r-abi-tu.inc"
