#include "net/ui/net-gui2/net-gui2-internal.hpp"

using namespace net::gui2::detail;

namespace net::gui2 {
    ReticleMode GetReticleMode()
    {
        const int v = g_reticleValue;
        return ReticleMode((v >= 0 && v < kReticleModeCount) ? v : 0);
    }


    RadarMode GetRadarMode()
    {
        const int val = g_radarValue;
        return RadarMode((val >= 0 && val < kRadarModeCount) ? val : 0);
    }

    StringId64 PrimaryWeaponSid() {
        const auto w = gameplay::loadout::Selected(gameplay::weapons::Slot::Primary);
        return w.sid[0] ? SID(w.sid) : 0;
    }

    StringId64 SecondaryWeaponSid() {
        const auto w = gameplay::loadout::Selected(gameplay::weapons::Slot::Secondary);
        return w.sid[0] ? SID(w.sid) : 0; 
    }

    int PrimaryWeaponStartingAmmo() {
        const auto w = gameplay::loadout::Selected(gameplay::weapons::Slot::Primary);
        return w.startingAmmoAmount ? w.startingAmmoAmount : 0;
    }

    int SecondaryWeaponStartingAmmo() {
        const auto w = gameplay::loadout::Selected(gameplay::weapons::Slot::Secondary);
        return w.startingAmmoAmount ? w.startingAmmoAmount : 0;
    }

    int PurchasableWeaponStartingAmmo() {
        const auto w = gameplay::loadout::Selected(gameplay::weapons::Slot::Purchasable);
        return w.startingAmmoAmount ? w.startingAmmoAmount : 0;
    }

} // namespace net::gui2
