#pragma once

// Shared seam of the melee-pullout-bridge split TUs: the wire helpers, the
// state structs, the per-stage globals and every cross-TU function.
// Not part of the public melee-pullout-bridge.hpp.

// Native pull-out bridge: real clock, shared input, exact family-5 wire and
// authored hits.

#include "net/match/melee/melee-pullout-bridge.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/process.hpp"

#include "boot.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/joints.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-exchange.hpp"
#include "gameplay/melee/take/melee-pullout-core.hpp"
#include "gameplay/melee/melee.hpp"
#include "log.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/anim/paired.hpp"
#include "net/audio/exec/pullout-sting.hpp"
#include "net/game/hooks/net-hooks.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/ui/prompt/prompt-anim.hpp"
#include "net/ui/prompt/prompt-producer.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstring>


namespace net::match::melee_pullout_bridge {

    extern bool g_installed;

    namespace detail {

        namespace core = gameplay::melee_pullout::core;

        constexpr uint32_t kIntroMs = 400; // no native SP clip: a short tell before the drag

        enum class AttState : uint8_t { kIdle, kIntro, kDrag, kWaitRes, kOut };

        struct Attacker {
            AttState st = AttState::kIdle;
            int   slot = -1;
            uint8_t id = 0;
            uint64_t started = 0;
            uint64_t introEnd = 0;
            uint64_t dragEnd = 0;
            uint64_t resAt = 0;
            uint64_t outAt = 0;
            uint64_t outEnd = 0;
            uint64_t blowAt = 0;
            uint8_t verdict = 0;   // 0 none, 1 counter, 2 failed window
            float  vicYaw = 0.0f;  // victim yaw at the drag hand-off
            bool   camSent = false;
            bool   blowDone = false;
        };
        inline Attacker gAtt;

        struct Victim {
            bool   on = false;
            bool   decided = false;   // RES already sent; only the linger remains
            int   slot = -1;
            uint8_t id = 0;
            uint64_t started = 0;
            uint64_t end = 0;
            uint64_t shownAt = 0;
            uint64_t counterHitAt = 0;
            uint64_t outEnd = 0;
            bool   counter = false;
            bool   hitDone = false;
            float  vicYaw = 0.0f;
            core::Window w;
            core::PressState press;
        };
        inline Victim gVic;

        // The supine outlives the QTE linger, so its timers live here rather
        // than in Victim: ClearVictim() at 1.75 s must not cut the 4 s watch.
        struct Supine {
            uint64_t checkAt = 0;   // one "did it take?" retry at 400 ms
            uint64_t ovrUntil = 0;   // camera-aim-override-direction lease
            uint64_t aimUntil = 0;   // force-camera-aim-point lease
            uint8_t tries = 0;
            bool   ovr = false;
        };
        inline Supine gSup;

        // SP camera lease. The live camera is sampled once and blended in /
        // out with the ext's smoothstep; releasing the lease simply stops the
        // SET_CAMERA_POSITION writes, which hands the camera back to the engine.
        struct SpCam {
            bool    on = false;
            int    role = 0;    // 1 attacker, 2 victim
            uint64_t  start = 0;
            uint64_t  end = 0;
            uint64_t  outEnd = 0;
            float   w = 0.0f;    // the blend weight of the last written frame
            Vector3  basePos{};
            Quaternion baseRot{};
        };
        inline SpCam gSp;

        // Deterministic root pair. The private psync apReference data is not
        // in this build, so both screens agree on the victim's root + yaw and
        // the ctxdown clips pose the two halves; the write happens after the
        // replication tick so the smoother cannot undo it in the same frame.
        struct Pair {
            bool   on = false;
            int   role = 0;   // 1 we are the attacker, 2 we are the victim
            int   slot = -1;
            uint8_t id = 0;
            uint64_t uid = 0;
            bool   ellie = false;
            bool   outcome = false;
            float  vicYaw = 0.0f;
        };
        inline Pair gPair;

        inline uint8_t                  gNextId = 1;
        inline bool                    gMeleeLatch = false;
        inline std::array<uint64_t, kMaxNetPlayers>    gCool{};
        inline std::array<uint64_t, kMaxNetPlayers>    gLosJob{};
        inline std::array<bool,   kMaxNetPlayers>   gLosBlocked{};

        // ---- deterministic native pair placement -------------------------------------
        struct PairClips { const char* att; const char* vic; };
        constexpr PairClips kDragClips[2] = {
            { "abby-pullout-prone-bw--npc",  "abby-pullout-prone-bw--abby" },
            { "ellie-pullout-prone-bw--npc", "ellie-pullout-prone-bw--ellie" }
        };
        constexpr PairClips kOkClips[2] = {
            { "abby-pullout-success--npc", "abby-pullout-success--abby" },
            { "ellie-pullout-success--npc", "ellie-pullout-success--ellie" }
        };
        constexpr PairClips kFailClips[2] = {
            { "abby-pullout-fail--npc", "abby-pullout-fail--abby" },
            { "ellie-pullout-fail--npc", "ellie-pullout-fail--ellie" }
        };
        constexpr const char* kDragMove[2] = { "pu-drag-abby", "pu-drag-ellie" };
        constexpr const char* kOkMove[2] = { "pu-ok-abby", "pu-ok-ellie" };
        constexpr const char* kFailMove[2] = { "pu-fail-abby", "pu-fail-ellie" };

        // ---- exact supine presentation (ext melee_pullout.c pulfix) -------------------
        // At the hand-off: send-event go-supine, then the engine's own
        // GoProne(mode 3, 1, 0, -1, 0) on our PlayerStealthController (the MP
        // go-supine handler never runs). Two guarded VA detours keep OUR
        // CharacterProne's supine flag while the camera turns, and the script
        // route holds the camera toward the feet / attacker for the same
        // 650 / 900 / 4000 ms windows as the ext. If this exe build does not
        // match the signatures the script route still runs on its own.
        constexpr uint64_t kSupAimMs = 650;
        constexpr uint64_t kSupOvrMs = 900;
        constexpr uint64_t kSupHoldMs = 1500;
        constexpr uint64_t kSupWatchMs = 4000;
        constexpr uint64_t kSupCheckMs = 400;


        inline SafetyHookInline    g_hkSetSupine;
        inline SafetyHookInline    g_hkGoProne;
        inline bool          g_supHooksTried = false;
        inline std::atomic<uintptr_t> g_supCp{ 0 };    // our CharacterProne, refreshed every tick
        inline std::atomic<uintptr_t> g_supCtrl{ 0 };   // our controller, fixed at the hand-off
        inline std::atomic<uint64_t> g_supWatch{ 0 };   // engine::frame::Ms deadlines for the detours
        inline std::atomic<uint64_t> g_supHold{ 0 };
        inline float         g_supAim[4]{};   // force-camera-aim-point arg: xyz + valid

        // The MEX wire body (ext [u8 family][u8 op][u8 id][u8 pad][payload 12]).
        struct MexBody {
            uint8_t family;
            uint8_t op;
            uint8_t id;
            uint8_t pad;
            union {
                uint8_t raw[12];
                struct {
                    uint8_t introOrOk;   // intro: the bitfield byte, result: ok flag
                    uint16_t u16;        // intro: yaw quant, result: relative ms
                };
            } payload;

            core::Bits IntroBits() const { return core::DecodeIntro(payload.introOrOk); }
            bool      ResultOk() const { return payload.introOrOk != 0; }
            uint16_t  U16() const { return payload.u16; }
        };
        static_assert(sizeof(MexBody) == 16);

        // ---- cross-TU functions --------------------------------------------
        uint64_t ClockMs();
        bool NativeOwner();
        bool PeerValid(int slot); // defined with the target-selection helpers below;
        void Log(const char* text);
        void SendMex(uint8_t slot, uint8_t op, uint8_t id, const uint8_t* payload, uint8_t len);
        void SendResult(uint8_t slot, uint8_t id, bool ok, uint16_t relMs);
        void SendDamage(uint8_t slot, float damage, bool lethal);
        void PollLos(int slot, bool want);
        inline bool LosClear(int slot) noexcept;
        inline Quaternion QuatYawPitch(float yaw, float pitch) noexcept;
        void StopSpCam();
        void BeginSpCam(int role, uint64_t started);
        void TickSpCam(const uint64_t now);
        inline float YawFromQuat(const Quaternion& q) noexcept;
        inline uint16_t QuantYaw(float yaw) noexcept;
        inline float DequantYaw(uint16_t q) noexcept;
        inline bool PickDragClips(uint64_t attEnt, uint64_t vicEnt, bool& ellie) noexcept;
        void PlayPair(const PairClips& clips, float blend);
        void StartPair(int role, int slot, uint8_t id, uint64_t uid, float vicYaw);
        void SwapPair(bool counter);
        void StopPair(bool aborted);
        void TickPairPlacement();
        void hk_SetSupine(uint8_t* cp, uint8_t on);
        void hk_GoProne(uint8_t* ctrl, int mode, uint8_t a, uint8_t b, float blend, uint8_t c);
        bool ExeBytesAt(uint32_t rva, const uint8_t* expect, size_t n);
        void InstallSupHooks();
        uintptr_t MyCprone();
        void CallGoProne(uint8_t* ctrl, int mode, uint8_t a, uint8_t b, float blend, uint8_t c);
        void ComputeSupAim(int slot);
        void CancelSupine();
        void BeginSupine(int slot);
        void TickSupine();
        bool LocalFree();
        bool PeerValid(int slot);
        uint64_t VerifiedPuppetHandle(int slot);
        float YawFromState(const PlayerNetState& s);
        int FindTarget();
        void ClearVictim(bool notify);
        void EndAttack(const char* why, bool notify);
        void BeginAttack(const uint64_t now, int slot);
        void StartOutcome(const uint64_t now);
        void TickAttacker(const uint64_t now, bool trigger);
        void FeedPrompt();
        void OnIntro(uint8_t sender, const uint8_t* body, uint8_t size);
        void OnResult(uint8_t sender, const uint8_t* body, uint8_t size);
        void TickVictim(const uint64_t now, bool press);

    } // namespace detail

} // namespace net::match::melee_pullout_bridge
