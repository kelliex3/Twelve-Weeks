#include "net/match/presentation/bloodbuild-internal.hpp"

namespace net::match::bloodbuild::detail {
    // ---- gun execution shots (exec_gore) --------------------------------------------
    // every shot stamps a wound mask at once; the last one leaves SP's blood pool under
    // the corpse (one pool per kill, a random group of blood-pool-01..08, at the body root).
    void GxbWound(int who, int zone)
    {
        if (who < 0 || who >= kBodies || zone < 0 || zone >= kMaxWounds || BbOff())
            return;
        BbBody* b = &g_bb[who];
        if (!g_bbW[zone].ok || b->wounds >= kWoundMax || (who != kUs && !b->h))
            return;
        b->wounds++;
        b->blood += core::kGxbWoundBlood;
        BbQueue(who, kBkWound, zone, core::kGxbWoundDelayMs);
        BbEscalate(who);
    }

    void GxbPool(uint64_t ent, int who, double delayMs)
    {
        if (!ent || who < 0 || who >= kBodies || BbOff())
            return;
        for (int i = 0; i < 4; i++)
            if (!g_gxbPool[i].ent) {
                g_gxbPool[i].ent = ent;
                g_gxbPool[i].who = who;
                g_gxbPool[i].due = core::DueTime(PsyncMs(), delayMs);
                return;
            }
    }

    void GxbTick()
    {
        static int nl;
        static unsigned pick;
        const double now = PsyncMs();
        for (int i = 0; i < 4; i++) {
            if (!g_gxbPool[i].ent || g_gxbPool[i].due > now)
                continue;
            const uint64_t ent = g_gxbPool[i].ent;
            const int who = g_gxbPool[i].who;
            g_gxbPool[i].ent = 0;
            if (who == kUs && engine::local_player::Health() > 0.0f) {
                TO1_LOG("[BLOOD] exec gore: pool under our body skipped - alive again\n");
                continue;
            }
            if (!engine::clipfx::ObjOf(ent)) {
                TO1_LOG("[BLOOD] exec gore: pool under %s skipped - body gone\n", BbName(who));
                continue;
            }
            char nm[24];
            std::snprintf(nm, sizeof nm, "blood-pool-%02u",
                core::PoolVariant(engine::frame::Count(), pick++));
            const uint64_t r = engine::vfx::ArmorFxSpawn(SID(nm), ent, "root");
            if (LogCap(nl, 40))
                TO1_LOG("[BLOOD] exec gore: blood pool %s under %s (1.4 s after the killing "
                    "shot) -> %llx\n", nm, BbName(who), static_cast<unsigned long long>(r));
        }
    }

    int MhfxClass(uint64_t weapon, int* twoHands, const char** name)
    {
        for (const MhfxRow& r : kMhfxTab)
            if (r.sid == weapon) {
                if (twoHands) *twoHands = r.twoHands;
                if (name) *name = r.name;
                return r.cls;
            }
        return kMhfxNone;
    }

    // ext FemUnarmedId: a female life's empty hands are a knife id. Its look / sound
    // stays the knife's, but every RULE is the fists' (no blade kill).
    bool FemUnarmedId(uint64_t weapon)
    {
        return weapon == SID("dagger-scar-lev-player")
            || weapon == SID("knife-survival-mel-player")
            || weapon == SID("switchblade")
            || weapon == SID("switchblade-dina-player");
    }

    // ext MeleeRuleBlade: a real blade for the kill rules (not fists / not a female's
    // unarmed knife id / not the invalid weapon id).
    bool MeleeRuleBlade(uint64_t weapon)
    {
        return weapon && weapon != ~0ULL && !FemUnarmedId(weapon)
            && MhfxClass(weapon, nullptr, nullptr) == kMhfxBlade;
    }

    // ext IntLive(): !g_noInt && g_int.ok && g_int.on && MatchSubstate() == 6. The
    // server's 0xDD mode answer is now ported: net::interrogation::Active() reads the
    // native 0xDC/0xDD owner (`g_int.ok && g_int.on`, not opted out, substate 6), with
    // its own old-server fallback to Supply Raid after 3 unanswered asks. Falls back to
    // the in-match gate when no native interrogation owner state exists.
    bool IntLive()
    {
        return net::interrogation::Active();   // ext: !g_noInt && g_int.ok && g_int.on && substate==6
    }

} // namespace net::match::bloodbuild::detail
