#include "net/match/items/stockpickup.hpp"
#include "net/match/flow/match.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/items/containers.hpp"
#include "net/match/items/supplybox.hpp"
#include "sid/sid.hpp"
#include "sid/sidbase.hpp"

#include <winsock2.h>
#include <windows.h>

#include <cstring>

namespace net::match::stockpickup {

    namespace {

        struct QueueEntry { uint64_t h = 0, due = 0; int via = 0; };

        constexpr int kContMax = 16;   // containers per map

        struct State {
            QueueEntry q[core::kSpxQ];
            uint64_t probeMs = 0, live = 0;
            uint64_t contH[kContMax] = {};
        };

        State g;

        AmmoProcessFn g_ammo = nullptr;
        ItemIdFn g_id = nullptr;
        AmountFn g_amt = nullptr;
        KillFn g_kill = nullptr;
        SpawnFn g_spawn = nullptr;
        PosFn g_pos = nullptr;

        // The generic native ABI (ext fn_native): the hidden return slot in rcx,
        // then the engine's arguments.
        using NativeFn = void(__fastcall*)(void* ret, uint64_t a0, uint64_t a1, uint64_t a2,
                                           uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                                           uint64_t a7);
        NativeFn g_orig[core::kSpxN] = {};
        bool g_hookTried = false;

        bool InMatch() { return net::match::Get().InLiveMatch(); }

        bool DropsAlive(uint64_t h) { return h && h != ~0ULL && ENTITY::DOES_EXIST(h); }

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
                if (!x.h) { x.h = h; x.due = engine::frame::Ms() + core::kCheckMs; x.via = via; return; }
        }

        template <int I>
        void __fastcall SpawnThunk(void* ret, uint64_t a0, uint64_t a1, uint64_t a2,
                                   uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                                   uint64_t a7)
        {
            if (g_orig[I])
                g_orig[I](ret, a0, a1, a2, a3, a4, a5, a6, a7);
            if (!Off())
                Queue(ret ? *reinterpret_cast<uint64_t*>(ret) : 0, I);   // the spawned handle
        }

        // Hook the other spawn-item-pickup natives at rec+SCRIPT_FUNC_INDEX (the
        // same native-record detour the render-settings logger uses).
        void InstallSpawnHooks()
        {
            if (g_hookTried) return;
            g_hookTried = true;
            NativeFn thunks[core::kSpxN] = {
                &SpawnThunk<0>, &SpawnThunk<1>, &SpawnThunk<2>, &SpawnThunk<3>
            };
            for (int i = 0; i < core::kSpxN; ++i) {
                DcValue* rec = const_cast<DcValue*>(DcManager::Lookup(SID(core::kNames[i])));
                auto fn = rec ? reinterpret_cast<NativeFn>(rec->val[SCRIPT_FUNC_INDEX]) : nullptr;
                if (!fn || !engine::ptr::Executable(reinterpret_cast<uintptr_t>(fn))) {
                    TO1_LOG("stock pickup: %s not found - not hooked\n", core::kNames[i]);
                    continue;
                }
                g_orig[i] = fn;
                if (!engine::patch::WritePointer(
                        reinterpret_cast<void**>(&rec->val[SCRIPT_FUNC_INDEX]),
                        reinterpret_cast<void*>(thunks[i])))
                    continue;
                TO1_LOG("stock pickup: %s hooked\n", core::kNames[i]);
            }
        }

        // The pickup's world position (its object locator).
        bool PickupPos(uint64_t h, float out[3])
        {
            const uintptr_t loc = LOCATOR::GET_LOCATOR(h);
            if (!loc) return false;
            const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!(p.x == p.x) || !(p.y == p.y) || !(p.z == p.z)) return false;
            if (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f) return false;
            out[0] = p.x; out[1] = p.y; out[2] = p.z;
            return true;
        }

        void Check(int qi)
        {
            QueueEntry& e = g.q[qi];
            const uint64_t h = e.h;
            const int via = e.via;
            e.h = 0;

            if (!DropsAlive(h)) {
                TO1_LOG("stock pickup: %llx (%s) gone before the check\n",
                    static_cast<unsigned long long>(h),
                    via < core::kSpxN ? core::kNames[via] : "container");
                return;
            }

            // enemy-gun pickup? `get-ammo-process-from-weapon-pickup`.
            const uint64_t ap = g_ammo ? g_ammo(h) : ITEM::AMMO_PROCESS_FROM_WEAPON_PICKUP(h);
            const uint64_t iid = g_id ? g_id(h) : ITEM::PICKUP_ITEM_ID(h);
            const uint64_t amt = g_amt ? g_amt(h) : ITEM::PICKUP_AMOUNT(h);
            const bool weapon = ap && ap != ~0ULL;

            uint64_t aiid = 0, aamt = 0;
            if (weapon) {
                aiid = g_id ? g_id(ap) : ITEM::PICKUP_ITEM_ID(ap);
                aamt = g_amt ? g_amt(ap) : ITEM::PICKUP_AMOUNT(ap);
            }

            float pos[3] = { 0, 0, 0 };
            const bool havePos = g_pos ? g_pos(h, pos) : PickupPos(h, pos);
            TO1_LOG("stock pickup: %llx via %s: item %s x%lld, ammo process %llx (%s x%lld) at %.2f %.2f %.2f\n",
                static_cast<unsigned long long>(h),
                via < core::kSpxN ? core::kNames[via] : "container probe",
                net::match::supplybox::Name(iid), static_cast<long long>(amt),
                static_cast<unsigned long long>(ap),
                weapon ? net::match::supplybox::Name(aiid) : "-",
                static_cast<long long>(aamt),
                pos[0], pos[1], pos[2]);

            if (!weapon) return;   // a plain pickup: it already looks like what it is

            uint64_t item = IsAmmo(aiid) ? aiid : IsAmmo(iid) ? iid : 0;
            uint64_t count = IsAmmo(aiid) ? aamt : amt;
            if (!item) {
                TO1_LOG("stock pickup: %llx is a weapon pickup without an ammo item - left as it is\n",
                    static_cast<unsigned long long>(h));
                return;
            }
            if (count < 1 || count > static_cast<uint64_t>(core::kMaxCount)) count = 1;
            if (!havePos) {
                TO1_LOG("stock pickup: %llx has no position - left as it is\n",
                    static_cast<unsigned long long>(h));
                return;
            }

            // kill the enemy-gun pickup + its ammo process, spawn the box ammo pickup
            if (g_kill) {
                g_kill(h);
                g_kill(ap);
            } else {
                ENTITY::KILL_ENTITY(h);
                if (DropsAlive(ap)) ENTITY::KILL_ENTITY(ap);
            }
            if (g_spawn) {
                g_spawn(item, pos, count);
            } else {
                const Quaternion rot{ 0.0f, 0.0f, 0.0f, 1.0f };
                ITEM::SPAWN_PICKUP(item,
                    MEMORY::ALLOC_BOUND_FRAME(Vector3{ pos[0], pos[1], pos[2] }, rot),
                    count, 1, 0);
            }
            TO1_LOG("stock pickup: ps50 enemy-gun pickup %llx (%s x%llu) -> the box ammo pickup at %.2f %.2f %.2f\n",
                static_cast<unsigned long long>(h),
                net::match::supplybox::Name(item),
                static_cast<unsigned long long>(count), pos[0], pos[1], pos[2]);
        }

        // The map's containers (our container layer is off: the engine's own
        // contents are what the player finds) asked once a second for their
        // spawned pickup (get-openable-spawned-pickup).
        void ProbeContainers(uint64_t now)
        {
            const int n = net::match::containers::RegisteredCount();
            if (n <= 0 || now - g.probeMs < 1000) return;
            g.probeMs = now;
            for (int i = 0; i < n && i < kContMax; ++i) {
                const char* nm = net::match::containers::RegisteredName(i);
                if (!nm) continue;
                const uint64_t h = ITEM::OPENABLE_SPAWNED_PICKUP(SID(nm));
                if (!h || h == ~0ULL || h == g.contH[i]) continue;
                g.contH[i] = h;
                TO1_LOG("stock pickup: container %s holds pickup %llx\n",
                    nm, static_cast<unsigned long long>(h));
                Queue(h, core::kSpxN);
            }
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
        InstallSpawnHooks();
        if (!g.live) g.live = ::engine::frame::Ms();

        const uint64_t now = ::engine::frame::Ms();
        for (int i = 0; i < core::kSpxQ; ++i)
            if (g.q[i].h && now >= g.q[i].due)
                Check(i);

        ProbeContainers(now);
    }

} // namespace net::match::stockpickup
