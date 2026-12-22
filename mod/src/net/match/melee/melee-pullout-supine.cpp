#include "engine/core/math.hpp"
#include "net/match/melee/melee-pullout-bridge-internal.hpp"

namespace net::match::melee_pullout_bridge::detail {


        // These run on an engine job thread: relaxed atomics and the trampoline
        // only, no logging or script calls from here.
        void hk_SetSupine(uint8_t* cp, uint8_t on)
        {
            if (cp) {
                const uint64_t now = ::engine::frame::Ms();
                const uint64_t until = g_supWatch.load(std::memory_order_relaxed);
                const uintptr_t mine = g_supCp.load(std::memory_order_relaxed);
                if (until && now < until && mine && (uintptr_t)cp == mine &&
                    now < g_supHold.load(std::memory_order_relaxed) && !on)
                    on = 1;   // the look rule's clear must not roll us onto the belly
            }
            g_hkSetSupine.call<void>(cp, on);
        }

        void hk_GoProne(uint8_t* ctrl, int mode, uint8_t a, uint8_t b,
                        float blend, uint8_t c)
        {
            if (ctrl &&
                (uintptr_t)ctrl == g_supCtrl.load(std::memory_order_relaxed)) {
                const uint64_t now = ::engine::frame::Ms();
                const uint64_t until = g_supWatch.load(std::memory_order_relaxed);
                if (until && now < until && mode == 1 &&
                    now < g_supHold.load(std::memory_order_relaxed))
                    mode = 3;  // mode 1 = s_prone (belly); 3 = s_prone-supine
            }
            g_hkGoProne.call<void>(ctrl, mode, a, b, blend, c);
        }

        // A pinned pattern at its registered address (engine::scan validates the bytes).
        bool Pinned(const Patterns::Pattern& pat, uintptr_t rva)
        {
            return engine::scan::Pinned(pat, g_base + rva);
        }

        void InstallSupHooks()
        {
            if (g_supHooksTried)
                return;
            g_supHooksTried = true;
            if (Pinned(Patterns::CharacterProne_SetSupine, engine::addresses::kSetSupine))
                g_hkSetSupine = safetyhook::create_inline(
                    reinterpret_cast<void*>(g_base + engine::addresses::kSetSupine),
                    reinterpret_cast<void*>(hk_SetSupine));
            else
                Log("exe signature mismatch at CharacterProne_SetSupine; supine flag hook unavailable");
            if (Pinned(Patterns::CharacterProne_GoProne, engine::addresses::kGoProne))
                g_hkGoProne = safetyhook::create_inline(
                    reinterpret_cast<void*>(g_base + engine::addresses::kGoProne),
                    reinterpret_cast<void*>(hk_GoProne));
            else
                Log("exe signature mismatch at CharacterProne_GoProne; GoProne hook unavailable");
        }

        void CallGoProne(uint8_t* ctrl, int mode, uint8_t a, uint8_t b,
                         float blend, uint8_t c)
        {
            using Fn = void (*)(uint8_t*, int, uint8_t, uint8_t, float, uint8_t);
            const Fn fn = engine::vtable::Function<Fn>(ctrl,
                engine::vtable_slots::stealth::kGoProne);
            if (fn)
                fn(ctrl, mode, a, b, blend, c);
        }

        // A point down along the body's feet, moved toward the attacker but
        // clamped to +-60 deg of the feet (the engine holds supine within
        // +-67 deg). This is what keeps the camera from looking over the head.
        void ComputeSupAim(int slot)
        {
            g_supAim[3] = 0.0f;
            float pelvis[3], neck[3];
            if (!engine::object::JointLocator(SID("player"), "pelvis", pelvis, nullptr) ||
                !engine::object::JointLocator(SID("player"), "neck", neck, nullptr))
                return;
            const float x = pelvis[0] - neck[0], z = pelvis[2] - neck[2];
            const float n = ::engine::math::Len2(x, z);
            if (!(n > 0.15f))
                return;         // sitting up / degenerate: no lying axis
            const float fx = x / n, fz = z / n;
            g_supAim[0] = pelvis[0] + fx * 4.0f;
            g_supAim[1] = pelvis[1] + 0.25f;
            g_supAim[2] = pelvis[2] + fz * 4.0f;
            g_supAim[3] = 1.0f;

            if (!PeerValid(slot))
                return;
            const NetPlayer& peer = NetPlayers::BySlot(slot);
            const float ax = peer.stateNew.posX - pelvis[0];
            const float az = peer.stateNew.posZ - pelvis[2];
            const float ad = ::engine::math::Len2(ax, az);
            if (!::engine::math::IsFinite(ad) || ad <= 0.5f || ad >= 15.0f)
                return;
            const float rel = std::atan2(fz * ax - fx * az, fx * ax + fz * az);
            constexpr float lim = 60.0f * 0.0174532925f;
            const float cl = ::engine::math::Clamp(rel, -lim, lim);
            const float th0 = std::atan2(fx, fz), th1 = th0 - cl, th2 = th0 + cl;
            const float d1 = std::sin(th1) * ax + std::cos(th1) * az;
            const float d2 = std::sin(th2) * ax + std::cos(th2) * az;
            const float th = d1 >= d2 ? th1 : th2;
            const float dd = ad < 2.0f ? 2.0f : ad;
            g_supAim[0] = pelvis[0] + std::sin(th) * dd;
            g_supAim[1] = peer.stateNew.posY + 1.1f;
            g_supAim[2] = pelvis[2] + std::cos(th) * dd;
        }

        void CancelSupine()
        {
            if (gSup.ovr) {
                CAMERA::CANCEL_AIM_OVERRIDE();
                gSup.ovr = false;
            }
            gSup = Supine{};
            g_supWatch.store(0, std::memory_order_relaxed);
            g_supHold.store(0, std::memory_order_relaxed);
            g_supCp.store(0, std::memory_order_relaxed);
            g_supCtrl.store(0, std::memory_order_relaxed);
            g_supAim[3] = 0.0f;
        }

        void BeginSupine(int slot)
        {
            if (!NativeOwner() || !PeerValid(slot))
                return;
            CancelSupine();
            InstallSupHooks();
            const uint64_t now = ::engine::frame::Ms();
            gSup.tries = 1;
            gSup.checkAt = now + kSupCheckMs;
            gSup.ovrUntil = now + kSupOvrMs;
            gSup.aimUntil = now + kSupAimMs;
            g_supWatch.store(now + kSupWatchMs, std::memory_order_relaxed);
            g_supHold.store(now + kSupHoldMs, std::memory_order_relaxed);
            ComputeSupAim(slot);

            auto* ps = reinterpret_cast<engine::types::Player*>(
                engine::local_player::Ptr());
            uint8_t* ctrl = nullptr;
            if (ps && engine::ptr::Readable(
                    reinterpret_cast<uintptr_t>(ps) + offsetof(engine::types::Player, stealthCtrl), 8))
                ctrl = reinterpret_cast<uint8_t*>(ps->stealthCtrl);
            g_supCtrl.store(reinterpret_cast<uintptr_t>(ctrl),
                            std::memory_order_relaxed);
            ENTITY::SEND_EVENT(SID("go-supine"), SID("player"));

            // MP never runs the go-supine handler, so call its GoProne ourselves
            // when there is no top CharacterProne yet (mode 3 = supine spawn).
            if (!MyCprone())
                CallGoProne(ctrl, 3, 1, 0, -1.0f, 0);
            g_supCp.store(MyCprone(), std::memory_order_relaxed);
            gSup.ovr = DcManager::Lookup(SID("camera-aim-override-direction")) != nullptr;
        }

        void TickSupine()
        {
            if (!g_supWatch.load(std::memory_order_relaxed))
                return;
            const uint64_t wall = ::engine::frame::Ms();
            if (wall >= g_supWatch.load(std::memory_order_relaxed)) {
                CancelSupine();
                return;
            }

            // A newly created CharacterProne starts from its spawn mode; track
            // it and restart the hold exactly like the ext's watch does.
            const uintptr_t cp = MyCprone();
            const uintptr_t prev = g_supCp.load(std::memory_order_relaxed);
            if (cp != prev) {
                if (cp && prev && wall < g_supHold.load(std::memory_order_relaxed))
                    g_supHold.store(wall + kSupHoldMs, std::memory_order_relaxed);
                g_supCp.store(cp, std::memory_order_relaxed);
            }
            // Drive the flag through the engine's own SetSupine: it writes the
            // +0x1e1 byte AND switches the overlay set to "supine".
            static uint64_t lastSetAt = 0;
            static uintptr_t lastSetCp = 0;
            if (cp && g_hkSetSupine && wall <
                g_supHold.load(std::memory_order_relaxed)) {
                auto* cps = reinterpret_cast<engine::types::CproneSubsystem*>(cp);
                if (!cps->supine || cp != lastSetCp || wall - lastSetAt >= 100) {
                    lastSetAt = wall;
                    lastSetCp = cp;
                    g_hkSetSupine.call<void>(reinterpret_cast<uint8_t*>(cp), 1);
                }
            }

            const uint64_t aimRaw = PLAYER::IS_AIMING();
            const bool aiming = aimRaw != ~0ULL && (aimRaw & 1u) != 0;
            if (gSup.ovr && (wall >= gSup.ovrUntil || aiming)) {
                CAMERA::CANCEL_AIM_OVERRIDE();
                gSup.ovr = false;
            }
            if (g_supAim[3] == 1.0f && wall >= gSup.aimUntil)
                g_supAim[3] = 0.0f;
            if (g_supAim[3] == 1.0f && aiming)
                g_supAim[3] = 0.0f;   // the player's own aim wins
            if (gSup.ovr && g_supAim[3] == 1.0f) {
                float head[3];
                if (engine::object::JointLocator(SID("player"), "headb", head, nullptr)) {
                    const float dx = g_supAim[0] - head[0];
                    const float dy = g_supAim[1] - head[1];
                    const float dz = g_supAim[2] - head[2];
                    const float flat = ::engine::math::Len2(dx, dz);
                    const float yaw = ::engine::math::RadToDeg(std::atan2(dx, dz));
                    const float pitch = ::engine::math::RadToDeg(
                        std::atan2(dy, flat > 1e-3f ? flat : 1e-3f));
                    // Variant 2 of the ext's calibrated override: (-yaw, pitch).
                    CAMERA::AIM_OVERRIDE_DIRECTION(-yaw, pitch);
                }
            }
            if (g_supAim[3] == 1.0f &&
                DcManager::Lookup(SID("force-camera-aim-point")))
                DC::Call<"force-camera-aim-point">(
                    reinterpret_cast<uintptr_t>(g_supAim));

            if (!gSup.checkAt || wall < gSup.checkAt)
                return;
            gSup.checkAt = 0;
            const uint64_t supine = PLAYER::IS_SUPINE();
            if ((supine == ~0ULL || !(supine & 1u)) && gSup.tries < 2) {
                ++gSup.tries;
                ENTITY::SEND_EVENT(SID("go-supine"), SID("player"));
            }
        }

} // namespace net::match::melee_pullout_bridge::detail
