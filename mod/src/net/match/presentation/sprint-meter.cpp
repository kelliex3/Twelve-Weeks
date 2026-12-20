#include "net-gui2.hpp"
#include "net/match/presentation/sprint-meter.hpp"

#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/anim/paired.hpp"
#include "net/social/clan/clanperk.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "gameplay/perks/skill-sync-core.hpp"

#include <cmath>

namespace net::match::sprint_meter {

    namespace {

        // ext SPRINT_2013_* (tools/ext/skills.c)
        constexpr float kSeconds  = 7.0f;    // net-sprint-settings f0
        constexpr float kDelay    = 2.5f;    // player-health-settings-online +0x40
        constexpr float kRegen    = 0.20f;   // +0x44 (a 100 pool)
        constexpr float kReenable = 0.05f;   // 5 % against per-frame anim flicker

        float    g_stam = 1.0f;
        bool     g_exhausted = false;
        uint64_t g_delayUntil = 0, g_asserted = 0;
        uint64_t g_tMs = 0, g_winMs = 0;
        float    g_px = 0.0f, g_pz = 0.0f, g_v = 0.0f;
        bool     g_have = false;

        void SprintType(int exhausted)
        {
            (void)PLAYER::SET_SPRINT_TYPE(SID(exhausted ? "run" : "sprint"));
        }

    } // namespace

    float Stamina() noexcept { return g_stam; }
    bool  Exhausted() noexcept { return g_exhausted; }

    void Reset()
    {
        g_stam = 1.0f;
        g_exhausted = false;
        g_have = false;
        g_tMs = g_winMs = g_delayUntil = g_asserted = 0;
    }

    void Tick()
    {
        const uint64_t now = ::engine::frame::Ms();
        const float dt = g_tMs ? static_cast<float>(now - g_tMs) / 1000.0f : 0.0f;
        g_tMs = now;
        const float step = dt > 0.25f ? 0.25f : dt;

        const bool live = net::match::Get().InLiveMatch()
            && !net::match::downed::IsDown() && !net::anim::paired::Active();
        if (!live) {
            if (g_exhausted || g_stam < 1.0f) {
                g_exhausted = false;
                g_stam = 1.0f;
                SprintType(0);
            }
            g_have = false;
            return;
        }

        // horizontal speed over >= 200 ms windows (a > 6 m jump = teleport)
        const uintptr_t loc = LOCATOR::GET_LOCATOR(SID("player"));
        if (loc) {
            const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!g_have) {
                g_px = p.x; g_pz = p.z; g_winMs = now; g_have = true; g_v = 0.0f;
            } else if (now - g_winMs >= 200) {
                const float dx = p.x - g_px, dz = p.z - g_pz, d2 = dx * dx + dz * dz;
                const float ws = static_cast<float>(now - g_winMs) / 1000.0f;
                g_v = d2 > 36.0f ? 0.0f : std::sqrt(d2) / ws;
                g_px = p.x; g_pz = p.z; g_winMs = now;
            }
        }

        const int mar = gameplay::perks::skill_sync::LocalEffectiveLevel(
            gameplay::perks::skill_sync::core::kMarathon);
        float dur = mar >= 2 ? 1.30f : mar >= 1 ? 1.15f : 1.0f;         // sprint longer
        // ext: the sprint stamina limit is halved when this life carries the
        // Tactical Shotgun.
        if (net::gui2::PrimaryWeaponSid() == SID("shotgun-tactical")
            || net::gui2::SecondaryWeaponSid() == SID("shotgun-tactical"))
            dur *= 0.5f;
        float reg = mar >= 2 ? 1.30f : mar >= 1 ? 1.15f : 1.0f;         // regenerates faster
        float dly = mar >= 2 ? 0.70f : mar >= 1 ? 0.85f : 1.0f;         // regen delay
        // ext: clan food surplus = Marathon Runner I's recovery when not owned.
        if (!mar && net::clan::perk::StaminaActive()) {
            reg = net::clan::perk::core::kSprintRegenMul;
            dly = net::clan::perk::core::kSprintDelayMul;
        }

        const bool sprinting = !g_exhausted && g_v > 3.6f;
        if (sprinting) {
            g_stam -= step / (kSeconds * dur);
            g_delayUntil = now + static_cast<uint64_t>(1000.0f * kDelay * dly);
            if (g_stam <= 0.0f) {
                g_stam = 0.0f;
                g_exhausted = true;
                g_asserted = now;
                net::clan::perk::NoteExhausted();   // the stamina perk's use
                SprintType(1);
                TO1_LOG("[SPRINT] meter empty -> run (mar %d)\n", mar);
            }
        } else if (now >= g_delayUntil) {
            g_stam += step * kRegen * reg;
            if (g_stam > 1.0f) g_stam = 1.0f;
            if (g_exhausted && g_stam >= kReenable) {
                g_exhausted = false;
                SprintType(0);
            }
        }
        // scripts reset the types on mode changes
        if (g_exhausted && now - g_asserted > 400) {
            g_asserted = now;
            SprintType(1);
        }
    }

} // namespace net::match::sprint_meter
