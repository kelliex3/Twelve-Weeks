// The TAB prop per-look table and the composed-CUSTOMIZE bag registry of the
// backpack hand-off (ext BP_PROP_LOOKS / BpTables / BpLookProp / cz_bag_look_sid).
//
// These are read-only look data + a small registry with its own lock; the
// controller / hook / worn-part state stays in backpack-prop.cpp.

#include "backpack-look.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/vtables.hpp"
#include "engine/script/entity/object.hpp"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>

namespace engine::backpack_prop {

    namespace {

        std::mutex g_lookLock;

        constexpr std::size_t kLookVfunc = vtable_slots::character::kLook;

        // ==================================================================================
        //  The per-look TAB prop table (ext BP_PROP_LOOKS / BpTables)
        // ==================================================================================

        constexpr int kPropN = 16;
        const char* const kPropLooks[kPropN][2] = {   // look -> prop look (dc_data_patches.BACKPACK_PROPS)
            { "scar-male-13", "scar-t2r-tab-bprop" },
            { "scar-male-01", "scar-t2r-tab-bprop" },
            { "scar-male-12", "scar-t2r-tab-bprop" },
            { "scar-male-06", "scar-t2r-tab-bprop" },
            { "scar-male-09", "scar-t2r-tab-bprop" },
            { "scar-male-02", "scar-t2r-tab-bprop" },
            { "militia-male-11-backpack", "militia-t2r-tab-bprop-11" },
            { "militia-male-08-backpack", "militia-t2r-tab-bprop-08" },
            { "militia-male-12-backpack", "militia-t2r-tab-bprop-12" },
            { "militia-male-05-backpack", "militia-t2r-tab-bprop-05" },
            { "militia-male-13-backpack", "militia-t2r-tab-bprop-13" },
            { "militia-male-14-backpack", "militia-t2r-tab-bprop-14" },
            { "scar-female-11", "scar-t2r-tab-bprop-f" },
            { "scar-female-09", "scar-t2r-tab-bprop-f" },
            { "militia-female-13-backpack", "militia-t2r-tab-bprop-f-13" },
            { "militia-female-12-backpack", "militia-t2r-tab-bprop-f-12" },
        };

        // [0] the look sid, [1] its armoured twin, [2] the winter twin of the look, [3] the winter
        // look's armoured twin.
        uint64_t g_lookSid[kPropN][4];
        uint64_t g_propSid[kPropN];
        uint8_t  g_always[kPropN];
        int      g_tablesDone = 0;

        void Tables()
        {
            if (g_tablesDone)
                return;
            for (int i = 0; i < kPropN; i++) {
                char twin[64];
                std::snprintf(twin, sizeof twin, "%s-t2r-arm", kPropLooks[i][0]);
                g_lookSid[i][0] = SID(kPropLooks[i][0]);
                g_lookSid[i][1] = SID(twin);
                g_propSid[i] = SID(kPropLooks[i][1]);
                g_lookSid[i][2] = 0;
                g_lookSid[i][3] = 0;
                for (int t = 0; t < 2; t++)
                    for (int k = 0; k < armor_rig::kFlN; k++)
                        if (armor_rig::FactionLook(t, k) && armor_rig::FactionWinter(t, k)
                            && std::strcmp(armor_rig::FactionLook(t, k), kPropLooks[i][0]) == 0) {
                            g_lookSid[i][2] = SID(armor_rig::FactionWinter(t, k));
                            std::snprintf(twin, sizeof twin, "%s-t2r-arm",
                                armor_rig::FactionWinter(t, k));
                            g_lookSid[i][3] = SID(twin);
                        }
                g_always[i] = std::strcmp(kPropLooks[i][1], "scar-t2r-tab-bprop") == 0
                    || std::strcmp(kPropLooks[i][1], "militia-t2r-tab-bprop-11") == 0;
            }
            g_tablesDone = 1;
        }

        // ext g_bpPerLook (default on)
        std::atomic<bool> g_perLook{ true };

        // ext cz_bag_look_sid registry
        struct ComposedBag {
            uint64_t look = 0;   // composed look sid; 0 = slot free (ext g_czb[b].on == 0)
            uint64_t base = 0;   // SID(armor_rig::Base(row_bag)) = ext fnv64(ARMOR_RIG_BASES[row])
        };
        ComposedBag g_composed[kComposedBodies];

    } // namespace

    int PropLookCount() { return kPropN; }

    const char* PropLookName(int i)
    {
        return (i >= 0 && i < kPropN) ? kPropLooks[i][1] : nullptr;
    }

    StringId64 PropArtSid(int i)
    {
        if (i < 0 || i >= kPropN)
            return 0;
        Tables();
        return g_propSid[i];
    }

    int LookProp(uint64_t look)
    {
        Tables();
        // build 191 (t2r-ext.c bp_look_prop): resolve a composed CUSTOMIZE bag to the base look
        // of its armour-pool row before the table scan. No registration -> z == 0 -> unchanged.
        {
            const uint64_t z = ComposedBagLook(look);
            if (z)
                look = z;
        }
        for (int i = 0; look && i < kPropN; i++)
            if ((look == g_lookSid[i][0] || look == g_lookSid[i][1]
                 || (g_lookSid[i][2] && look == g_lookSid[i][2])
                 || (g_lookSid[i][3] && look == g_lookSid[i][3]))
                && (g_always[i] || armor_rig::FactionLooksOn()))
                return i;
        return -1;
    }

    // ---- build 191: composed CUSTOMIZE bag look -> base look sid (ext cz_bag_look_sid) -------

    bool SetComposedBagLook(int body, uint64_t composedLook, int bagRow)
    {
        if (body < 0 || body >= kComposedBodies || !composedLook)
            return false;
        const char* baseName = armor_rig::Base(bagRow);   // null for an invalid pool row
        if (!baseName)
            return false;
        const uint64_t base = SID(baseName);
        std::lock_guard<std::mutex> lk(g_lookLock);
        g_composed[body].look = composedLook;
        g_composed[body].base = base;
        return true;
    }

    void ClearComposedBagLook(int body)
    {
        if (body < 0 || body >= kComposedBodies)
            return;
        std::lock_guard<std::mutex> lk(g_lookLock);
        g_composed[body] = ComposedBag{};
    }

    uint64_t ComposedBagLook(uint64_t look)
    {
        if (!look)
            return 0;
        std::lock_guard<std::mutex> lk(g_lookLock);
        for (int i = 0; i < kComposedBodies; i++)
            if (g_composed[i].look == look && g_composed[i].base)
                return g_composed[i].base;
        return 0;
    }

    uint64_t PlayerLook(uint8_t* player)
    {
        using FnLook = uint64_t* (*)(void*, void*);
        uint8_t buf[128];
        const auto f = engine::vtable::Function<FnLook>(player, kLookVfunc);
        if (!f)
            return 0;
        uint64_t* ls = f(player, buf);
        return ls ? *ls : 0;
    }

    bool PerLook() { return g_perLook.load(); }
    void SetPerLook(bool on) { g_perLook.store(on); }

} // namespace engine::backpack_prop
