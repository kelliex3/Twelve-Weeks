#include "net/match/items/supplybox.hpp"
#include "net/match/flow/match.hpp"
#include "engine/script/script.hpp"
#include "engine/core/math.hpp"
#include "log.hpp"
#include "net-gui2.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/process.hpp"

#include "engine/core/config/flag.hpp"
#include "net/match/flow/lms.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cstring>

namespace net::match::supplybox {

    namespace {

        struct State {
            int n = 0, next = 0;
            int opened = 0, visitsCb = 0, lastMeleeBox = 0;
            int n2x4 = 0, initial2x4 = 0, nextPool = 36;
            int livesStart = 0, cbItemLife = 0, cbWpnLife = 0;
            int dirty = 1;
            bool uber = false;
            core::Entry e[core::kMax];
            uint32_t boxTid = 0;
        };

        State g;
        net::match::supplybox::core::BoxMods g_mods;

        bool InMatch() { return net::match::Get().InLiveMatch(); }

    } // namespace

    void Reset()
    {
        g = State{};
        g.dirty = 1;
        g.nextPool = 36;          // 2013 first 2x4 once both teams used 4 of 40 lives
    }

    void Tick()
    {
        if (!InMatch()) { g.dirty = 1; return; }
        if (!g.dirty) return;
        g.dirty = 0;
        g.opened = g.visitsCb = g.n2x4 = g.initial2x4 = g.lastMeleeBox = 0;
    }

    // ---- `b13_fill_begin` / `b13_after_open` --------------------------------

    void FillBegin(uint64_t /*box*/)
    {
        g.n = 0;
        g.next = 0;
        g.uber = net::match::lms::TakeUberBox();   // Last Man Standing uber box
    }

    void FillEnd(uint64_t /*box*/) {}

    void AfterOpen(uint64_t /*box*/, int /*wasOpen*/) {}

    // ---- plan / drops --------------------------------------------------------

    namespace {

        core::Rng g_rng;
        uint32_t Rnd() { return g_rng.Next(::engine::frame::Ms()); }

        void Add(uint64_t item, uint32_t count, int kind)
        {
            core::AddEntry(g.e, g.n, core::kMax, item, count, kind);
        }

        constexpr const char* kIngs[] = { "alcohol", "rag", "canister", "explosive", "binding", "blade" };
        uint64_t RandomIng() { return SID(kIngs[Rnd() % (sizeof kIngs / sizeof *kIngs)]); }

        // 1. crafting (ext B13Crafting): starter groups, else the recipe-gap rule,
        // topped up to 3, then capped by the KDR tier and Lucky Break.
        void Crafting(int fgc, int firstLifeBox)
        {
            const int lb = g_mods.lucky - 1;
            if (firstLifeBox >= 1 && firstLifeBox <= 3) {
                for (int i = 0; i < 4; ++i)
                    if (core::kStarter[firstLifeBox - 1][i])
                        Add(core::kStarter[firstLifeBox - 1][i], static_cast<uint32_t>(core::kIngUnits), core::kIng);
                TO1_LOG("supply box 2013: starter group %d (%d item(s))\n", firstLifeBox, g.n);
                return;
            }
            const int start = g.n;
            for (const core::GapRecipe& gap : core::kGaps) {
                if (PLAYER::ITEM_QTY(SID(gap.item))) continue;
                if (!std::strcmp(gap.item, core::kHurtKitName)
                    && PLAYER::GET_HEALTH() >= PLAYER::GET_MAX_HEALTH()) continue;
                uint64_t miss[3];
                int nm = 0;
                for (int i = 0; i < 3 && gap.ing[i]; ++i)
                    if (PLAYER::ITEM_QTY(gap.ing[i]) < core::kIngUnits) miss[nm++] = gap.ing[i];
                if (!nm) continue;
                if (static_cast<int>(Rnd() % 100) < static_cast<int>(gap.allPct)) {
                    for (int i = 0; i < 3 && gap.ing[i]; ++i)
                        Add(gap.ing[i], static_cast<uint32_t>(core::kIngUnits), core::kIng);
                } else {
                    const uint64_t ing = miss[Rnd() % nm];
                    Add(ing, static_cast<uint32_t>(core::kIngUnits), core::kIng);
                }
            }
            while (g.n - start < 3)
                Add(RandomIng(), static_cast<uint32_t>(core::kIngUnits), core::kIng);

            int lo = 3, hi = 4, extra = 0;
            if (fgc <= -2) {
                extra = 2;
            } else if (fgc == -1 || fgc == 1) {
                lo = hi = 3;
            } else if (fgc >= 2) {
                if (static_cast<int>(Rnd() % 100) < 44) lo = hi = lb == 2 ? 3 : 2;
                else lo = hi = lb == 1 ? 2 : lb == 2 ? 3 : 1;
            }
            lo += g_mods.craftBonus;
            hi += g_mods.craftBonus;
            const int cap = lo + (hi > lo ? static_cast<int>(Rnd() % (hi - lo + 1)) : 0);
            while (g.n - start > cap) {
                const int k = start + static_cast<int>(Rnd() % (g.n - start));
                g.e[k] = g.e[--g.n];
            }
            for (int i = 0; i < extra; ++i)
                Add(RandomIng(), static_cast<uint32_t>(core::kIngUnits), core::kIng);
            TO1_LOG("supply box 2013: crafting %d item(s) (fgc %d, cap %d-%d)\n",
                g.n - start, fgc, lo, hi);
        }

        // 2. health (ext B13Health): a health kit at <= 50 % health (snack bars
        // need a spawnable snack object, which the MP level does not have).
        void Health()
        {
            const int hp = PLAYER::GET_HEALTH(), mx = PLAYER::GET_MAX_HEALTH();
            if (hp <= 0 || mx <= 0 || hp >= mx) return;
            const float pct = static_cast<float>(hp) / static_cast<float>(mx)
                + g_mods.healthPctBias;
            if (pct <= 0.5f) {
                Add(SID("health-kit"), 1, core::kKit);
                TO1_LOG("supply box 2013: health %d/%d -> health kit\n", hp, mx);
            } else {
                TO1_LOG("supply box 2013: health %d/%d -> food cans need a heal seam\n", hp, mx);
            }
        }

        // 5. ammo (ext B13Ammo): top each carried gun up to the KDR ideal in
        // big + small pickups; Lucky Break multiplies the delta.
        void Ammo(float kdr)
        {
            const int tier = core::AmmoTier(kdr);
            uint64_t done[2] = {};
            const uint64_t guns[2] = { net::gui2::PrimaryWeaponSid(),
                                      net::gui2::SecondaryWeaponSid() };
            for (int s = 0; s < 2; ++s) {
                const uint64_t gun = guns[s];
                if (!gun) continue;
                const core::AmmoRow* r = core::AmmoFor(gun);
                if (!r) continue;
                const uint64_t a = WEAPON::DEFAULT_AMMO_ID(gun);
                if (!a || a == done[0] || a == done[1]) continue;
                done[s] = a;
                const int have = static_cast<int>(PLAYER::ITEM_QTY(a));
                const int ideal = r->ideal[tier];
                int delta = ideal - have > 0 ? ideal - have : 0;
                const float mul = r->pistol ? g_mods.pistolAmmoMul : g_mods.longAmmoMul;
                if (delta > 0 && mul > 1.0f)
                    delta = static_cast<int>(std::ceil(mul * static_cast<float>(delta)));
                if (!delta) continue;
                const int nb = delta / r->big;
                const int ns = (delta - nb * r->big + r->small - 1) / r->small;
                for (int i = 0; i < nb; ++i) Add(a, r->big, core::kAmmo);
                for (int i = 0; i < ns; ++i) Add(a, r->small, core::kAmmo);
                TO1_LOG("supply box 2013: %s have %d ideal %d (kdr %.2f) -> %d x%d + %d x%d\n",
                    core::NameOf(a), have, ideal, kdr, nb, r->big, ns, r->small);
            }
        }

    } // namespace

    int BuildPlan(int fgc, int firstLifeBox, float kdr,
                  const net::match::supplybox::core::BoxMods& mods)
    {
        g_mods = mods;
        g.n = 0;
        g.next = 0;
        Crafting(fgc, firstLifeBox);
        Health();
        Ammo(kdr);
        return g.n;
    }

    namespace {

        // ext BaseWeapon(): a "-supp" clone maps to its base gun.
        uint64_t BaseWeapon(uint64_t h)
        {
            if (!h) return 0;
            for (const core::AmmoRow& r : core::kAmmoTable) {
                char clone[64];
                std::snprintf(clone, sizeof clone, "%s-supp", r.gun);
                if (SID(clone) == h) return SID(r.gun);
            }
            return h;
        }

    } // namespace

    // `b13_drop_pick`: the small ammo pack of the gun in hand (pistol slot first,
    // then the long guns). 0 = nothing valid to drop.
    bool DropPick(int mode, uint64_t& item, uint64_t& count,
                  uint64_t handWeapon, uint64_t lastWeapon)
    {
        item = 0;
        count = 0;
        const uint64_t guns[3] = { net::gui2::SecondaryWeaponSid(),   // the pistol slot
                                  net::gui2::PrimaryWeaponSid(),      // then the long guns
                                  handWeapon ? handWeapon : lastWeapon };
        const core::AmmoRow* pr = nullptr;   // pistol row
        const core::AmmoRow* lr = nullptr;   // long-gun row
        uint64_t pa = 0, la = 0;
        for (int k = 0; k < 3; ++k) {
            const uint64_t gun = guns[k];
            if (!gun) continue;
            const core::AmmoRow* r = core::AmmoFor(gun);
            if (!r) r = core::AmmoFor(BaseWeapon(gun));
            if (!r) continue;
            const uint64_t ammo = WEAPON::DEFAULT_AMMO_ID(gun);
            if (!ammo) continue;
            if (r->pistol) {
                if (!pr) { pr = r; pa = ammo; }
            } else if (!lr) {
                lr = r; la = ammo;
            }
        }
        bool heldPistol = false;
        const uint64_t cur = handWeapon ? handWeapon : lastWeapon;
        if (pr) {
            const uint64_t pg = SID(pr->gun);
            const uint64_t hb = cur && cur != ~0ULL ? BaseWeapon(cur) : 0;
            heldPistol = cur && cur != ~0ULL && (cur == pg || hb == pg);
        }
        const bool usePistol = pr && (heldPistol || !lr);
        if (usePistol) {
            item = pa;
            count = pr->small;
        } else if (lr) {
            item = la;
            count = lr->small;
        } else {
            return false;
        }
        TO1_LOG("drops: 2013 %s ammo spawn: %s x%llu (pistol %d long %d, pistol in hand %d)\n",
            mode ? "executer" : "downer", core::NameOf(item),
            static_cast<unsigned long long>(count),
            pr ? 1 : 0, lr ? 1 : 0, heldPistol ? 1 : 0);
        return true;
    }

    bool Take(uint64_t& item, uint64_t& count, int& kind)   // `b13_take`
    {
        if (g.next >= g.n) return false;
        core::Entry& e = g.e[g.next++];
        item = e.item;
        count = e.count;
        kind = e.kind;
        return true;
    }

    // `b13_slot_count`: patch winmm's slot-count disp byte (lea ecx,[rdi+rax+3])
    // so every slot gets a spawn call; stock (or more than 16 slots) keeps 3.
    void NoteSlotCount(uint64_t box, int& slotCount, bool stock)
    {
        uint8_t* disp = reinterpret_cast<uint8_t*>(engine::exe::GameModule())
            + engine::addresses::kSupplyBoxSlotCount;
        if (!disp || disp[-3] != 0x8D || disp[-2] != 0x4C || disp[-1] != 0x07)
            return;   // the instruction is not the one we patch
        std::size_t nslots = 0;
        if (box && ::engine::ptr::Readable(
                box + offsetof(engine::types::SupplyBoxProcess, slotsBegin), 16)) {
            nslots = reinterpret_cast<const engine::types::SupplyBoxProcess*>(box)->SlotCount();
        }
        const uint8_t want = static_cast<uint8_t>(
            (stock || nslots > 16) ? core::kSlotCountStock : core::kSlotCountAll);
        slotCount = want;
        if (*disp == want) return;
        engine::patch::WriteCode(disp, &want, 1);
    }

    bool Uber() { return g.uber; }
    void NoteUber(bool on) { g.uber = on; }

    // `g_box_open_tid`: a player's open; native thread id, no raw.
    void NoteBoxOpenThread(uint32_t tid) { g.boxTid = tid; }

    const char* Name(uint64_t item) { return core::NameOf(item); }   // `b13_name`

} // namespace net::match::supplybox
