// Standalone C++17 test for the pure dodge-counter rules (gameplay/dcounter-core.hpp).

#include "gameplay/dcounter-core.hpp"

#include <cstdio>

namespace core = gameplay::dcounter::core;

namespace {

    int g_fails = 0;

    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++g_fails;
    }

}

int main()
{
    Check(core::kWindowMs == 600 && core::kCooldownMs == 2200 && core::kVicImmMs == 3000,
          "DC_WINDOW / DC_COOLDOWN / DC_VIC_IMM match the shipped tuning");
    Check(core::kMaxDist == 3.8f && core::kMinDist == 0.25f, "reach 0.25..3.8 m");
    Check(core::kAttMoveMax == 2.8f && core::kAttMoveMaxEnv == 2.2f && core::kVicStep == 0.6f,
          "attacker step / env step / victim step-in limits");
    Check(core::kCollapseS == 1.50f, "haymaker collapse 1.50 s");
    Check(core::kDmg == 40.0f && core::kPlainDmg == 17.0f, "counter 40, plain fist 17");
    Check(core::kPinEscDmg == 20.25f, "pin-escape counter 20.25");
    Check(core::kEscWinMs == 0 && core::kEscLateMs == 60, "escape window off, +60 late");
    Check(core::kContactLate == 0.14f, "trail-event +0.14 s contact lag");
    Check(core::kLeadMin == 0.30f && core::kVicRecoverMs == 650, "lead min / victim recover");
    Check(core::kPendFrames == 20 && core::kPsAbEscaped == 8, "pending frames / PS_AB_ESCAPED");

    // Counter Fighter (SK_RIPOSTE): window 850 ms, cooldown 1600 ms.
    Check(core::WindowMs(0) == 600 && core::WindowMs(1) == 850, "Counter Fighter window 850 ms");
    Check(core::CooldownMs(0) == 2200 && core::CooldownMs(1) == 1600, "Counter Fighter cooldown 1600 ms");

    // arming
    core::Arm a; a.on = true; a.slot = 3; a.untilMs = 1000;
    Check(core::ArmedAt(a, 1000) && !core::ArmedAt(a, 1001), "armed at <= until");
    Check(!core::ArmedAt(core::Consume(a), 500), "one try per dodge");

    // reach
    Check(core::InReach(0.25f) && core::InReach(3.8f) && !core::InReach(0.24f) && !core::InReach(3.81f),
          "reach inclusive 0.25..3.8");
    Check(!core::InReach(-1.0f) && !core::InReach(1.0f / 0.0f) && !core::InReach(0.0f / 0.0f),
          "non-finite / out of reach rejected");

    // damage
    Check(core::Dmg(false, 0, 0) == 40.0f, "counter damage 40");
    Check(core::Dmg(true, 100, 200) == 20.25f, "pin-escape 20.25 within 4 s");
    Check(core::Dmg(true, 100, 100 + 5000) == 40.0f, "pin-escape stamp expired");

    // row classification
    Check(core::IsCounterKind(3) && !core::IsCounterKind(4), "open-ground kind 3 is the dodge counter");
    Check(core::Seg0Hold(3, 2) && !core::Seg0Hold(3, 1) && !core::Seg0Hold(4, 2),
          "chain kind-3 victim holds segment 0");
    Check(core::IsHaymakerName("dc-fist-haymaker") && !core::IsHaymakerName("dc-fist-back"),
          "haymaker identity by name hash");

    // victim contact lag
    Check(core::LagRow("x", 4, 1, 0.5f) == 0.0f, "kind!=3 no lag");
    Check(core::LagRow("x", 3, 2, 0.5f) == 0.0f, "chain no lag");
    Check(core::LagRow("dc-fist-back", 3, 1, 0.5f) == 0.47f, "dc-fist-back 0.47 s");
    Check(core::LagRow("x", 3, 1, 0.5f) == 0.5f + 0.14f, "dmax + DC_CONTACT_LATE");
    Check(core::HitRow(0.0f, 0.3f) == 0.3f && core::HitRow(0.47f, 0.3f) == 0.47f, "hit at contact or trail");

    // FNV-1a-64 helper matches ctxdown naming
    Check(core::Fnv64("") == 14695981039346656037ull, "FNV offset basis");
    Check(core::Fnv64("dc-fist-haymaker") == 0xdc18a96c25dc1536ull, "FNV of haymaker name");

    if (g_fails == 0)
        std::printf("dcounter: all pass\n");
    return g_fails ? 1 : 0;
}
