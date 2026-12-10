#include "stockpickup.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/script/lobby.hpp"
#include "net/match/supplybox.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cstring>

namespace net::match::stockpickup {

    namespace {

        struct QueueEntry { uint64_t h = 0, due = 0; int via = 0; };

        struct State {
            QueueEntry q[core::kSpxQ];
            uint64_t probeMs = 0, live = 0;
        };

        State g;

        AmmoProcessFn g_ammo = nullptr;
        ItemIdFn g_id = nullptr;
        AmountFn g_amt = nullptr;
        KillFn g_kill = nullptr;
        SpawnFn g_spawn = nullptr;
        PosFn g_pos = nullptr;

        bool InMatch() { return engine::lobby::Substate() == engine::lobby::kSubstateInMatch; }

        bool IsAmmo(uint64_t id)
        {
            const char* name = net::match::supplybox::Name(id);
            return name && !std::strncmp(name, "ammo-", 5);
        }

        void Queue(uint64_t h, int via)
        {
            if (!h || h == ~0ULL) return;
            for (QueueEntry& x : g.q) if (x.h == h) return;
            for (QueueEntry& x : g.q)
                if (!x.h) { x.h = h; x.due = ::GetTickCount64() + core::kCheckMs; x.via = via; return; }
        }

    } // namespace

    void SetAmmoProcessFn(AmmoProcessFn fn) { g_ammo = fn; }
    void SetItemIdFn(ItemIdFn fn) { g_id = fn; }
    void SetAmountFn(AmountFn fn) { g_amt = fn; }
    void SetKillFn(KillFn fn) { g_kill = fn; }
    void SetSpawnFn(SpawnFn fn) { g_spawn = fn; }
    void SetPosFn(PosFn fn) { g_pos = fn; }

    bool Off() { return engine::flag::Present("t2r-stock-pickup-ps50-old.txt"); }
    void Reset() { g = State{}; }

    void OnSpawn(uint64_t h, int via) { if (!Off()) Queue(h, via); }                         // `spawn-item-pickup-*`
    void NoteContainerPickup(uint64_t h, const char* /*name*/) { if (!Off()) Queue(h, core::kSpxN); }

    void Tick()
    {
        if (!InMatch()) { if (g.live) Reset(); return; }
        if (Off()) return;
        if (!g.live) g.live = ::GetTickCount64();

        const uint64_t now = ::GetTickCount64();
        for (QueueEntry& x : g.q) {
            if (!x.h || now < x.due) continue;
            const uint64_t h = x.h;
            x.h = 0;   // clear slot; use local `h`

            // enemy-gun pickup? `get-ammo-process-from-weapon-pickup`.
            const uint64_t ap = g_ammo ? g_ammo(h) : 0;
            const bool weapon = ap && ap != ~0ULL;
            if (!weapon) continue;

            const uint64_t aiid = g_id ? g_id(ap) : 0;
            const uint64_t aamt = g_amt ? g_amt(ap) : 0;
            const uint64_t iid = g_id ? g_id(h) : 0;
            const uint64_t amt = g_amt ? g_amt(h) : 0;

            uint64_t item = IsAmmo(aiid) ? aiid : IsAmmo(iid) ? iid : 0;
            uint64_t count = IsAmmo(aiid) ? aamt : amt;
            if (!item) continue;
            if (count < 1 || count > core::kMaxCount) count = 1;

            float pos[3] = { 0, 0, 0 };
            if (!g_pos || !g_pos(h, pos)) continue;

            // kill the enemy-gun pickup + its ammo process; spawn supply-box pickup.
            if (g_kill) { g_kill(h); g_kill(ap); }
            if (g_spawn) g_spawn(item, pos, count);
        }
    }

} // namespace net::match::stockpickup
