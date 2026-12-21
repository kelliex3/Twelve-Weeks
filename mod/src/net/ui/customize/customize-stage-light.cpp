#include "net/ui/customize/customize-stage-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"

namespace net::ui::customize::stage {


    void LightLoad()
    {
        FILE* f = engine::exe_side::Open("t2r-cz-light.txt", "r");
        if (!f) return;
        char line[128];
        while (std::fgets(line, sizeof line, f))
            ParseLightLine(line, g.lights);
        std::fclose(f);
    }


    void LightSave()
    {
        char text[192];
        FormatLightFile(g.lights, text, sizeof text);
        FILE* f = engine::exe_side::Open("t2r-cz-light.txt", "w");
        if (!f) return;
        std::fputs(text, f);
        std::fclose(f);
    }


    void LightStep(int dir)
    {
        const int stage = g.front & 1;
        const int setup = g.lights.setup[stage];
        if (setup > 0 && setup <= kCineCount)
            g.lights.setupK[stage][setup] = StepStrength(g.lights.setupK[stage][setup], dir);
        else
            g.lights.strength[stage] = StepStrength(g.lights.strength[stage], dir);
        LightSave();
    }


    float LightPercent() { return ActiveStrength(g.lights, g.front & 1); }


    const char* CineStep()
    {
        const int stage = g.front & 1;
        g.lights.setup[stage] = NextSetup(g.lights.setup[stage]);
        LightSave();
        return SetupName(g.lights.setup[stage]);
    }


    uintptr_t ModuleBase()
    {
        return gModule ? gModule : engine::exe::GameModule();
    }


    engine::types::PhotoLightSlot* LightSlots()
    {
        const uintptr_t mgr = engine::ptr::Load<uintptr_t>(
            ::engine::exe::At(::engine::addresses::kPhotoLightManager));
        auto* pm = reinterpret_cast<engine::types::PhotoManager*>(mgr);
        if (!pm || !engine::ptr::Writable(reinterpret_cast<uintptr_t>(pm->lights), sizeof pm->lights))
            return nullptr;
        return pm->lights;
    }


    bool LightGate(bool open)
    {
        static bool bad = false;
        uint8_t* p = reinterpret_cast<uint8_t*>(ModuleBase() + ::engine::addresses::kPhotoLightGate);
        const uintptr_t site = reinterpret_cast<uintptr_t>(p) - 2;   // the `test al,al` pair
        const uint8_t want[2] = {
            static_cast<uint8_t>(open ? 0x90 : 0x74),
            static_cast<uint8_t>(open ? 0x90 : 0x0e)};
        const Patterns::Pattern& have = open ? Patterns::CustomizeStage_LightGateOpen
                                             : Patterns::CustomizeStage_LightGate;
        const Patterns::Pattern& from = open ? Patterns::CustomizeStage_LightGate
                                             : Patterns::CustomizeStage_LightGateOpen;
        if (::engine::scan::Pinned(have, site)) return true;
        if (!::engine::scan::Pinned(from, site)) {
            if (!bad) {
                bad = true;
                TO1_LOG("[customize-stage] photo-mode light gate: pattern mismatch - no stage lights\n");
            }
            return false;
        }
        return engine::patch::WriteCode(p, want, sizeof want);
    }


    void WriteSlot(engine::types::PhotoLightSlot& q, const LightSlot& s)
    {
        q = engine::types::PhotoLightSlot{};
        q.position     = s.pos;
        q.positionW    = s.posW;
        q.target       = s.target;
        q.targetW      = s.targetW;
        q.color        = s.color;
        q.intensity    = s.intensity;
        q.intensityScale = 1.0f;
        q.cone         = s.cone;
        q.coneInner    = s.cone * 0.7f;
        q.soft         = s.soft;
        q.shadows      = s.shadows ? 1u : 0u;
        q.bias         = 0.1f;
        q.enabled      = s.enabled ? 1u : 0u;
    }


    void LightsOff()
    {
        if (!g.lit) return;
        if (auto* s = LightSlots())
            for (int i = 0; i < 3; ++i) s[i].enabled = 0;
        LightGate(false);
        g.lit = false;
    }


    void Lights(int sc, const Vector3& cam, const Vector3& front, const Vector3& back)
    {
        if (!g.tuning.lights) {
            LightsOff();
            return;
        }
        auto* s = LightSlots();
        if (!s) return;
        if (!g.lit) {
            if (!LightGate(true)) {
                g.tuning.lights = false;
                return;
            }
            g.lit = true;
        }
        const int stage = g.front & 1;
        const int setup = g.lights.setup[stage];
        const float strength = ActiveStrength(g.lights, stage);
        LightSlot slot[3];
        if (setup > 0 && setup <= kCineCount)
            CineSlots(setup, front, cam, strength, slot);
        else
            LayoutSlots(g.ab[sc], sc, cam, front, back, g.tuning.light, strength, slot);
        for (int i = 0; i < 3; ++i) WriteSlot(s[i], slot[i]);
    }

} // namespace net::ui::customize::stage
