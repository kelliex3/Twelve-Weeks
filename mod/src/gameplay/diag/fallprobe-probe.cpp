// fallprobe-probe.cpp - the logging half of the lethal-fall decision (port of
// fallprobe.c's non-fix half).
//
// Four mid hooks observe the fall decision: the die-probe entry, the fall
// controller's ground probe, the fall-to-ground-die probe and the control
// update timer. A vtable wrapper on the player's health apply-damage logs every
// engine damage >= 50 on our Player with the call stack.
//
// All engine RVAs are engine::engine::addresses::kFall* names, the object layouts are
// typed views with static_asserts, and the Win32 mechanics (near allocation,
// page protection, section walk, stack capture) live in engine/core. Log
// "fallprobe:". Not runtime-verified.

#include "gameplay/diag/fallprobe-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/diag/backtrace.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/vtable.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace gameplay::fallprobe::detail {

    namespace {

        // ---- the objects the hooks read (typed views; offsets are the engine's) ----

        // The die-probe's state object: +0x118 is the player.
        struct DieProbeState {
            std::uint8_t reserved[0x118];
            void*        player;    // +0x118
        };
        static_assert(offsetof(DieProbeState, player) == 0x118);

        // The player's health object pointer at +0x610.
        struct PlayerObjects {
            std::uint8_t reserved[0x610];
            void*        health;    // +0x610
        };
        static_assert(offsetof(PlayerObjects, health) == 0x610);

        // The ground probe: the fall controller keeps one at +0x350 and the
        // fall-to-ground-die Enter passes one as its float* argument.
        struct GroundProbe {
            float position[3];  // +0x00
            float w;            // +0x0c
            float normal[3];    // +0x10
            float normalW;      // +0x1c
            float distance;     // +0x20
        };
        static_assert(sizeof(GroundProbe) == 0x24);
        static_assert(offsetof(GroundProbe, normal) == 0x10);
        static_assert(offsetof(GroundProbe, distance) == 0x20);

        // The fall controller: +0x340 query vector, +0x350 ground probe, +0x380
        // ground-probe valid byte.
        struct FallController {
            std::uint8_t reserved340[0x340];
            float        query[4];      // +0x340
            GroundProbe  probe;         // +0x350
            std::uint8_t reserved374[0x380 - 0x374];
            std::uint8_t probeValid;    // +0x380
        };
        static_assert(offsetof(FallController, query) == 0x340);
        static_assert(offsetof(FallController, probe) == 0x350);
        static_assert(offsetof(FallController, probeValid) == 0x380);

        // The control update: +0x20 value, +0x24 fall timer (kill when > 5 s).
        struct ControlUpdate {
            std::uint8_t reserved20[0x20];
            float        value;       // +0x20
            float        fallTimer;   // +0x24
        };
        static_assert(offsetof(ControlUpdate, value) == 0x20);
        static_assert(offsetof(ControlUpdate, fallTimer) == 0x24);

        // How much of each object is validated before it is read.
        constexpr std::size_t kFallControllerBytes = 0x400;
        constexpr std::size_t kControlUpdateBytes  = 0x40;

        // ---- the probe's pacing ----------------------------------------------------
        constexpr double kFlagCacheMs     = 60.0;   // re-read t2r-fallprobe.txt at most this often
        constexpr double kDieProbeMinMs   = 150.0;
        constexpr int    kDieProbeMaxLines = 40;
        constexpr double kCtlMinMs        = 33.0;
        constexpr double kCtlTimerMinMs   = 250.0;

        // ---- the health vtable wrapper ---------------------------------------------
        using HpFn = std::uint64_t (*)(void*, float, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);

        constexpr std::size_t kHealthApplyDamageSlot   = 3;                              // vtable slot index
        constexpr std::size_t kHealthApplyDamageOffset = kHealthApplyDamageSlot * sizeof(void*); // 0x18
        constexpr int         kHealthVtableMax        = 6;                              // slots wrapped at startup
        constexpr float       kDamageLogMin           = 50.0f;                          // log >= this damage
        constexpr int         kBacktraceFrames         = 14;
        constexpr int         kBacktraceSkip           = 1;
        constexpr std::size_t kStackTextCap            = 400;

        HpFn  g_hpOrig = nullptr;
        void* g_hpObj = nullptr;

        bool ProbeOn()
        {
            static double at = 0.0;
            static int v = 0;
            const double now = engine::frame::NowMs();
            if (at == 0.0 || now - at > kFlagCacheMs) {
                at = now;
                v = engine::flag::Present("t2r-fallprobe.txt") ? 1 : 0;
            }
            return v != 0;
        }

        // The health apply-damage wrapper: logs heavy damage on our Player with
        // the call stack, then calls the original.
        std::uint64_t HpWrap(void* t, float d, std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t e)
        {
            if (d >= kDamageLogMin) {
                void* frames[kBacktraceFrames];
                const int n = engine::diag::CaptureStack(frames, kBacktraceFrames, kBacktraceSkip);
                const std::uintptr_t exe = engine::exe::GameModule();
                char text[kStackTextCap];
                std::size_t len = 0;
                text[0] = 0;
                for (int j = 0; j < n && len + 24 < sizeof text; ++j)
                    len += static_cast<std::size_t>(std::snprintf(text + len, sizeof text - len,
                        " exe+%llx", static_cast<unsigned long long>(
                            reinterpret_cast<std::uintptr_t>(frames[j]) - exe)));
                TO1_LOG("fallprobe: HEALTH DAMAGE %.1f on %s (%p) from%s", static_cast<double>(d),
                    t == g_hpObj ? "OUR Player" : "an object", t, text);
            }
            return g_hpOrig(t, d, a, b, c, e);
        }

        // Find every .rdata vtable whose slot 3 is the health apply-damage and
        // wrap it. Runs once at startup; HpHookInstall covers a late object.
        void HpScanInstall()
        {
            const engine::exe::Section rdata = engine::exe::FindSection(".rdata");
            if (!rdata.base)
                return;
            auto* q = reinterpret_cast<std::uint64_t*>(rdata.base);
            const std::size_t count = rdata.size / sizeof(std::uint64_t);
            const std::uintptr_t exe = engine::exe::GameModule();
            const auto want = reinterpret_cast<std::uint64_t>(
                engine::exe::Function<HpFn>(engine::addresses::kFallHealthApplyDamage));
            int wrapped = 0;
            for (std::size_t k = kHealthApplyDamageSlot; k < count && wrapped < kHealthVtableMax; ++k) {
                if (q[k] != want)
                    continue;
                if (q[k - 1] < exe || q[k - 1] > exe + engine::addresses::kFallHealthVtableCodeSpan)
                    continue;
                if (!g_hpOrig)
                    g_hpOrig = reinterpret_cast<HpFn>(want);
                if (!engine::patch::WritePointer(reinterpret_cast<void**>(&q[k]),
                                                reinterpret_cast<void*>(&HpWrap)))
                    continue;
                TO1_LOG("fallprobe: health vtable %p slot 3 wrapped at startup",
                    static_cast<void*>(&q[k - kHealthApplyDamageSlot]));
                ++wrapped;
            }
            if (!wrapped)
                TO1_LOG("fallprobe: health apply-damage (exe+%x) not found in any .rdata vtable - wrapper installs at the first die-probe call",
                    static_cast<unsigned>(engine::addresses::kFallHealthApplyDamage));
        }

        // Wrap the health vtable of the player seen by the die probe.
        void HpHookInstall(void* player)
        {
            static int done = 0;
            if (done || !player)
                return;
            const auto* objects = static_cast<const PlayerObjects*>(player);
            void* obj = engine::ptr::Load<void*>(&objects->health);
            if (!obj || !engine::ptr::Readable(obj, sizeof(void*)))
                return;
            void* const* vt = engine::vtable::Of(obj);
            if (!vt || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(vt),
                                             kHealthApplyDamageOffset + sizeof(void*)))
                return;
            done = 1;
            g_hpObj = obj;
            void* const current = engine::vtable::Slot(obj, kHealthApplyDamageOffset);
            if (current == reinterpret_cast<void*>(&HpWrap)) {
                TO1_LOG("fallprobe: our health object is %p (vtable already wrapped)", obj);
                return;
            }
            g_hpOrig = reinterpret_cast<HpFn>(current);
            if (engine::patch::WritePointer(const_cast<void**>(vt) + kHealthApplyDamageSlot,
                                            reinterpret_cast<void*>(&HpWrap)))
                TO1_LOG("fallprobe: health vtable slot 3 of %p wrapped", obj);
        }

        // exe+b56500 entry: the lethal-fall probe. Its float arg is in xmm1, which
        // a mid hook's GP context cannot read; the state pointer, player pose and
        // return site are logged.
        void DieProbeHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn())
                return;
            const auto* self = reinterpret_cast<const DieProbeState*>(ctx.rcx);
            HpHookInstall(self ? engine::ptr::Load<void*>(&self->player) : nullptr);
            static double last = 0.0;
            static int lines = 0;
            const double now = engine::frame::NowMs();
            if (now < last + kDieProbeMinMs && lines >= kDieProbeMaxLines)
                return;
            last = now;
            ++lines;
            const Transform pl = LOCATOR::GET_TRANSFORM(SID("player"));
            const std::uintptr_t ret =
                engine::ptr::Load<std::uintptr_t>(reinterpret_cast<const void*>(ctx.rsp));
            TO1_LOG("fallprobe: die-probe entered | player %.2f %.2f %.2f | state %p ret exe+%llx",
                static_cast<double>(pl.Position.x), static_cast<double>(pl.Position.y),
                static_cast<double>(pl.Position.z), static_cast<const void*>(self),
                static_cast<unsigned long long>(ret - engine::exe::GameModule()));
        }

        // exe+b8acb0 entry: the fall controller whose +0x350 ground probe the
        // kill compare reads. Logs the probe and the movement queries.
        void CtlHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn())
                return;
            const auto* c = reinterpret_cast<const FallController*>(ctx.rcx);
            if (!c || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(c), kFallControllerBytes))
                return;
            static double last = 0.0;
            const double now = engine::frame::NowMs();
            if (now < last + kCtlMinMs)
                return;
            last = now;
            const GroundProbe& g = c->probe;
            TO1_LOG("fallprobe: ctl %p | probe pos %.2f %.2f %.2f | normal %.2f %.2f %.2f | dist(+370) %.3f valid(+380) %u | +340 %.2f %.2f %.2f %.2f",
                static_cast<const void*>(c),
                static_cast<double>(g.position[0]), static_cast<double>(g.position[1]),
                static_cast<double>(g.position[2]),
                static_cast<double>(g.normal[0]), static_cast<double>(g.normal[1]),
                static_cast<double>(g.normal[2]),
                static_cast<double>(g.distance), static_cast<unsigned>(c->probeValid),
                static_cast<double>(c->query[0]), static_cast<double>(c->query[1]),
                static_cast<double>(c->query[2]), static_cast<double>(c->query[3]));
        }

        // exe+b55d40 = fall-to-ground-die Enter(state, ?, GroundProbe*).
        void FallDownHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn())
                return;
            const auto* probe = reinterpret_cast<const GroundProbe*>(ctx.r8);
            if (!probe || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(probe), sizeof(GroundProbe)))
                return;
            const Transform pl = LOCATOR::GET_TRANSFORM(SID("player"));
            const LethalFallTuning* cave = FallTuning();
            TO1_LOG("fallprobe: FALL-TO-GROUND-DIE entered | player %.2f %.2f %.2f | probe ground %.2f %.2f %.2f normal.y %.2f distance %.2f m (kill band %.1f..16.0)",
                static_cast<double>(pl.Position.x), static_cast<double>(pl.Position.y),
                static_cast<double>(pl.Position.z),
                static_cast<double>(probe->position[0]), static_cast<double>(probe->position[1]),
                static_cast<double>(probe->position[2]), static_cast<double>(probe->normal[1]),
                static_cast<double>(probe->distance),
                static_cast<double>(cave ? cave->dieMin : kFallDieMin));
        }

        // exe+b89360 = the control update: its +0x24 timer kills the fall when > 5.0 s.
        void CtlTimerHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn())
                return;
            const auto* o = reinterpret_cast<const ControlUpdate*>(ctx.rcx);
            if (!o || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(o), kControlUpdateBytes))
                return;
            static double last = 0.0;
            const double now = engine::frame::NowMs();
            if (now < last + kCtlTimerMinMs)
                return;
            last = now;
            TO1_LOG("fallprobe: ctl-update %p timer +0x24 %.3f s (kill when > 5.0 s) +0x20 %.3f",
                static_cast<const void*>(o), static_cast<double>(o->fallTimer),
                static_cast<double>(o->value));
        }

    } // namespace

    void InstallProbeHooks()
    {
        HpScanInstall();
        const auto hp = Utility::MakeMidHook(engine::exe::At(engine::addresses::kFallDieProbe),
            DieProbeHook, L"fallprobe", L"DieProbe");
        const auto ctl = Utility::MakeMidHook(engine::exe::At(engine::addresses::kFallController),
            CtlHook, L"fallprobe", L"FallCtl");
        const auto fd = Utility::MakeMidHook(engine::exe::At(engine::addresses::kFallToGroundDie),
            FallDownHook, L"fallprobe", L"FallDown");
        const auto tm = Utility::MakeMidHook(engine::exe::At(engine::addresses::kFallControlUpdate),
            CtlTimerHook, L"fallprobe", L"CtlTimer");
        TO1_LOG("fallprobe: die-probe hook %s, fall controller hook %s, fall-to-ground-die hook %s, control-update timer hook %s (log while t2r-fallprobe.txt exists)",
            hp ? "OK" : "FAIL", ctl ? "OK" : "FAIL", fd ? "OK" : "FAIL", tm ? "OK" : "FAIL");
        TO1_LOG("fallprobe: landing record chooser (exe+%x) not hooked - all its inputs are xmm floats, unreadable in a mid hook",
            static_cast<unsigned>(engine::addresses::kFallLandingChooser));
    }

} // namespace gameplay::fallprobe::detail
