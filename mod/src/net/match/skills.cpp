#include "skills.hpp"

#include "log.hpp"
#include "net/match/skill-sync.hpp"
#include "net/online/clan-state.hpp"
#include "net/ui/notify.hpp"

#include <windows.h>

namespace net::match::skills {

    namespace core = net::match::skills::core;
    namespace sync = net::match::skill_sync;

    float FootworkMul() noexcept
    {
        const int l = Skl(net::match::skill_sync::core::kFootwork);
        return l >= 3 ? 0.80f : l == 2 ? 0.85f : l == 1 ? 0.90f : 1.0f;
    }

    void Reset() { ResetIronFree(); }
    void Tick() {}
    void OnSpawn() { ResetIronFree(); }

    namespace {
        bool g_ironUsed = false;
    }

    bool IronFree(const char* what)
    {
        if (g_ironUsed || Skl(net::match::skill_sync::core::kGrip) < 2)
            return false;
        g_ironUsed = true;
        TO1_LOG("[skills] Iron Grip II broke the %s for free (once per life)",
                what ? what : "grab");
        return true;
    }

    void ResetIronFree()
    {
        g_ironUsed = false;
    }

    void OnHit(int /*victimSlot*/, uint64_t /*weaponSid*/, bool /*headshot*/, bool /*lethal*/)
    {
        // perk consumers are native `gameplay::perks`; skill-sync feeds effects.
    }

    void OnDeath(int /*killerSlot*/, uint64_t /*weaponSid*/, bool /*headshot*/)
    {
    }

    void OnRecv(uint8_t /*slot*/, uint8_t /*type*/, const uint8_t* /*data*/, uint8_t /*size*/)
    {
    }

    int Skl(int id) { return sync::LocalEffectiveLevel(id); }            // `skl`
    int Peer(int slot, int id) { return sync::KnownSkillLevel(slot, id); } // `sk_peer`

    // ------------------------------------------------------------------
    // build-202 `sk_parts_hook` (Collector).
    // ------------------------------------------------------------------
    int PartsHook(int amount, int /*slot*/, bool /*own*/)
    {
        const int lv = Skl(sync::core::kCollector);
        if (lv <= 0 || amount <= 0) return 0;

        // rounded up to 5 (winmm also rounds to 5).
        const float pct = lv >= 2 ? 0.20f : 0.10f;
        const int bonus = static_cast<int>((amount * pct / 5.0f + 0.999f)) * 5;

        // 2013 xp-boost-in-game raises parts AND counts toward the day's supplies.
        net::clan::NoteAward("Collector", bonus);                          // `g_clan_parts`
        net::notify::Push(net::notify::NTF_CRAFT, "Collector", 1.0f);     // `pm_tally` + `popup_push` seams
        return bonus;
    }

    // ------------------------------------------------------------------
    // `sk_box_mods`: Lucky Break etc. for supplybox.c.
    // ------------------------------------------------------------------
    void BoxMods(core::BoxMods& out)
    {
        out = core::BoxMods{};
        const int lucky = Skl(sync::core::kLucky);
        out.lucky = lucky;
        if (lucky >= 1) { out.pistolAmmoMul = 1.5f; out.ammoRoundFix = 1; }
        if (lucky >= 2) { out.longAmmoMul = 1.25f; out.craftBonus = 1; }
        if (lucky >= 3) { out.craftBonus = 2; }
    }

    bool ScavPay(uint64_t /*item*/, uint64_t& /*count*/)
    {
        return Skl(sync::core::kScav) >= 2;   // `sk_scav_pay` seam
    }

    // ---- Sharp Ears / Reviver / Awareness --------------------------------

    float ListenDepleteMul()
    {
        const int l = Skl(sync::core::kEars);
        return l == 1 ? 1.15f : l == 2 ? 1.30f : l == 3 ? 1.35f : 1.0f;
    }

    float ListenRechargeMul()
    {
        const int l = Skl(sync::core::kEars);
        return l == 1 ? 1.15f : l == 2 ? 1.30f : l == 3 ? 1.35f : 1.0f;
    }

    float ReviveTimeMul()
    {
        const int l = Skl(sync::core::kReviver);
        return l == 1 ? 0.70f : l == 2 ? 0.55f : l == 3 ? 0.45f : 1.0f;
    }

    float MolotovMul()
    {
        const int l = Skl(sync::core::kExplo);
        return l == 1 ? 1.10f : l == 2 ? 1.20f : 1.0f;
    }

    uint64_t AwareUntil()
    {
        const int l = Skl(sync::core::kAware);
        if (!l) return 0;
        return ::GetTickCount64() + (l >= 2 ? 10000 : 5000);
    }

    float TagRange()
    {
        return Skl(sync::core::kAware) >= 2 ? 60.0f : 30.0f;
    }

} // namespace net::match::skills
