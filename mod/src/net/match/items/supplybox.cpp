#include "net/match/items/supplybox.hpp"
#include "net/match/flow/match.hpp"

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

    int BuildPlan(int /*fgc*/, int /*firstLifeBox*/, float /*kdr*/,
                  const net::match::supplybox::core::BoxMods& mods)
    {
        g_mods = mods;
        return g.n;   // `b13_crafting/health/comeback/melee/ammo` fill `e[]`
    }

    // `b13_drop_pick`. **build-202 `pref_long`**: the long gun in hand, else
    // last gun held, decides between primary and purchasable. `lr_held`.
    bool DropPick(int /*mode*/, uint64_t& item, uint64_t& count,
                  uint64_t /*handWeapon*/, uint64_t /*lastWeapon*/)
    {
        item = 0;
        count = 0;
        return false;   // native loadout + inventory seam; no raw VA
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

    // `b13_slot_count` **no raw patch**: native slot-count seam.
    void NoteSlotCount(uint64_t /*box*/, int& slotCount, bool stock)
    {
        slotCount = (stock || slotCount > 16) ? 3 : 0x7f;
    }

    bool Uber() { return g.uber; }
    void NoteUber(bool on) { g.uber = on; }

    // `g_box_open_tid`: a player's open; native thread id, no raw.
    void NoteBoxOpenThread(uint32_t tid) { g.boxTid = tid; }

    const char* Name(uint64_t /*item*/) { return "?"; }   // `b13_name`; no generated table

} // namespace net::match::supplybox
