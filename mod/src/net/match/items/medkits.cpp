#include "engine/core/math.hpp"
#include "net/match/items/medkits.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/flow/match.hpp"

#include "net/match/items/medkits-table.hpp"

#include "engine/script/script.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"

#include <winsock2.h>
#include <windows.h>

#include <cmath>
#include <cstring>

namespace net::match::medkits {

    namespace {

        constexpr uint64_t kQtyPollMs  = 80;      // health-kit count poll
        constexpr uint64_t kSeenMs     = 12000;   // a spawner kit never seen alive: watch the count only
        constexpr uint64_t kHoldGoneMs = 800;     // our pickup may die after this
        constexpr int      kTxSlots    = 8;

        struct Kit {
            int st = core::kWait;
            int cycle = 0, taken = -2;
            int src = 0;                 // 0 = table, 1 = the engine's spawner kit
            float p[3]{};
            uint64_t sid = 0;            // engine spawner entity (src 1)
            int seen = 0;                // the engine kit was seen alive
            uint64_t kh = 0; int kill = 0;   // handle to kill next tick
            uint64_t handle = 0, due = 0, spawnedMs = 0;
            int fails = 0;
            // the surface ray (ext MkHeight)
            int hyState = 0, hyTries = 0, haveHy = 0;
            uint64_t hyJob = 0, hyFrame = 0;
            float hyStart = 0, hy = 0;
        };

        struct Tx { uint8_t ki = 0, n = 0, left = 0; uint64_t at = 0; };

        struct State {
            bool active = false;
            int map = -1, n = 0;
            uint64_t liveMs = 0, qtyMs = 0;
            Kit k[core::kMkMax];
            int qty = 0; bool qtyOk = false;
            Tx tx[kTxSlots];
        };

        State g;
        SpawnFn g_spawn = nullptr;
        RemoveFn g_remove = nullptr;
        bool g_shared = false;

        bool Off() { return engine::flag::Present("t2r-no-medkit-respawn.txt"); }
        bool InMatch() { return net::match::Get().InLiveMatch(); }
        int Me() { return net::session::MySlot(); }
        uint64_t Now() { return ::engine::frame::Ms(); }

        // The engine entity of a handle is alive? (ext DropsAlive)
        bool DropsAlive(uint64_t h)
        {
            return h && h != ~0ULL && ENTITY::DOES_EXIST(h);
        }

        // The local player's world position (ext PlayerLocator).
        bool PlayerPos(float out[3])
        {
            if (!out) return false;
            const uintptr_t loc = LOCATOR::GET_LOCATOR(SID("player"));
            if (!loc) return false;
            const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
            if (!(p.x == p.x) || !(p.y == p.y) || !(p.z == p.z)) return false;
            out[0] = p.x; out[1] = p.y; out[2] = p.z;
            return true;
        }

        void Send(const uint8_t* b, uint8_t len, uint8_t target)
        {
            net::session::SendEventRaw(static_cast<uint8_t>(core::kMsgMedkit), b, len, target);
        }

        void QueueSend(int ki, int n, uint64_t now)
        {
            for (Tx& t : g.tx)
                if (!t.left) {
                    t.ki = static_cast<uint8_t>(ki);
                    t.n = static_cast<uint8_t>(n);
                    t.left = 3;
                    t.at = now;
                    return;
                }
        }

        // The surface under the kit (ext MkHeight): a world ray down from 25 cm
        // above the stored y, one async kick then its read.
        bool MkHeight(int ki)
        {
            Kit& c = g.k[ki];
            if (c.hyTries >= 2 || c.haveHy) return true;
            if (!c.hyState) {
                const float top = c.p[1] + 0.25f;
                c.hyJob = engine::raycast::KickWorldRay(
                    { c.p[0], top, c.p[2] }, { c.p[0], top - 0.85f, c.p[2] });
                c.hyStart = top;
                c.hyFrame = engine::frame::Count();
                c.hyState = c.hyJob ? 1 : 0;
                if (!c.hyJob) ++c.hyTries;
                return c.hyTries >= 2;
            }
            if (engine::frame::Count() == c.hyFrame) return false;   // answered on the next frame
            const float t = engine::raycast::RayT(c.hyJob);
            c.hyJob = 0;
            c.hyState = 0;
            ++c.hyTries;
            if (t > 0.005f && t < 0.999f) {
                c.hy = c.hyStart - 0.85f * t;
                c.haveHy = 1;
                TO1_LOG("medkit: kit %d surface y %.3f (stored %.3f, %+.3f)\n",
                    ki + 1, c.hy, c.p[1], c.hy - c.p[1]);
                return true;
            }
            TO1_LOG("medkit: kit %d no surface under the spot (t %.3f) - stored y %.3f%s\n",
                ki + 1, t, c.p[1], c.hyTries >= 2 ? "" : ", once more");
            return c.hyTries >= 2;
        }

        void TakenLocal(int ki, uint64_t now, const char* by)
        {
            Kit& c = g.k[ki];
            const int n = c.cycle - 1;
            c.taken = n;
            c.kh = c.handle;
            c.kill = c.handle ? 1 : 0;
            c.handle = 0;
            c.st = core::kCool;
            c.due = now + core::DelayMs(ki, n);
            QueueSend(ki, n, now);
            TO1_LOG("medkit: kit %d (%.1f %.1f %.1f) taken (%s, cycle %d) - back in %.0f s\n",
                ki + 1, c.p[0], c.p[1], c.p[2], by, n,
                static_cast<double>(core::DelayMs(ki, n)) / 1000.0);
        }

        void TakenEngine(int ki, uint64_t now, const char* by)
        {
            Kit& c = g.k[ki];
            c.cycle = 0;
            c.taken = -1;
            c.handle = 0;
            c.kh = c.sid;
            c.kill = 1;
            c.st = core::kCool;
            c.due = now + core::DelayMs(ki, -1);
            QueueSend(ki, 0xff, now);
            TO1_LOG("medkit: kit %d (engine kit) taken (%s) - back in %.0f s\n",
                ki + 1, by, static_cast<double>(core::DelayMs(ki, -1)) / 1000.0);
        }

        void SpawnKit(int ki)
        {
            Kit& c = g.k[ki];
            const int n = c.cycle;
            if (c.taken >= n) {
                ++c.cycle;
                c.st = core::kCool;
                c.due = Now() + core::DelayMs(ki, n);
                return;
            }
            SpawnArgs a;
            a.item = "health-kit";
            a.pos[0] = c.p[0];
            a.pos[1] = (c.haveHy ? c.hy : c.p[1]) + core::kMkUp;
            a.pos[2] = c.p[2];
            a.count = 1; a.kit = ki; a.cycle = n;

            uint64_t h = 0;
            if (g_spawn) {
                h = g_spawn(a);
            } else {
                const Quaternion rot{ 0.0f, 0.0f, 0.0f, 1.0f };
                h = ITEM::SPAWN_PICKUP(SID(a.item),
                    MEMORY::ALLOC_BOUND_FRAME(Vector3{ a.pos[0], a.pos[1], a.pos[2] }, rot),
                    a.count, 1, 0);
            }
            if (!h || h == ~0ULL) {
                ++c.fails;
                c.st = core::kCool;
                c.due = Now() + 10000;
                TO1_LOG("medkit: kit %d cycle %d: the spawn failed, try %d/3\n", ki + 1, n, c.fails);
                return;
            }
            c.handle = h;
            c.st = core::kHold;
            c.spawnedMs = Now();
            c.cycle = n + 1;
        }

        // Apply the host's cycle table (ext MkApplySnapshot).
        void ApplyResync(const uint8_t* data, int size)
        {
            core::ResyncRow rows[core::kMkMax];
            const int n = core::ParseResyncFrame(data, size, g.n, rows, core::kMkMax);
            if (n < 0) return;
            const uint64_t now = Now();
            int moved = 0;
            for (int i = 0; i < n; ++i) {
                Kit& c = g.k[i];
                const core::ResyncRow& r = rows[i];
                if (r.taken > c.taken) c.taken = r.taken;
                if (r.st == 3) continue;    // the host's kit is still the engine's untouched one
                const bool engineKit = c.st == core::kEngine;
                const int want = r.st == 1 ? r.cycle - 1 : r.cycle;
                if (!engineKit
                    && (c.cycle >= want || (c.st != core::kWait && c.st != core::kCool && c.st != core::kHold)))
                    continue;
                if (engineKit) {
                    c.kill = 1; c.kh = c.sid;
                } else if (c.st == core::kHold) {
                    c.kill = 1; c.kh = c.handle; c.handle = 0;
                }
                c.cycle = want < 0 ? 0 : want;
                if (r.st == 1) {
                    c.st = core::kWait;
                    c.due = now;
                } else {
                    c.st = r.st == 2 ? core::kCool : core::kWait;
                    c.due = now + 1000ULL * static_cast<uint64_t>(r.leftSec);
                }
                ++moved;
            }
            if (moved)
                TO1_LOG("medkit: host's cycle table taken over - %d of %d kit(s) were behind\n", moved, n);
        }

    } // namespace

    void SetSpawnFn(SpawnFn fn) { g_spawn = fn; }
    void SetRemoveFn(RemoveFn fn) { g_remove = fn; }
    bool Shared() { return g_shared; }

    void Reset()
    {
        g = State{};
        g_shared = engine::flag::Present("t2r-medkit-shared.txt");
    }

    int RegisterSpot(const float p[3])
    {
        if (!p || g.n >= core::kMkMax) return -1;
        Kit& c = g.k[g.n];
        c.p[0] = p[0]; c.p[1] = p[1]; c.p[2] = p[2];
        c.st = core::kWait; c.taken = -2;
        return g.n++;
    }

    void NoteHealthKitQty(int qty)
    {
        if (g.qtyOk && qty > g.qty && g.n > 0) {
            float pl[3];
            if (PlayerPos(pl)) {
                int best = -1;
                float bestD = core::kPickupRange;
                for (int i = 0; i < g.n; ++i) {
                    Kit& c = g.k[i];
                    if (c.st != core::kHold && c.st != core::kEngine) continue;
                    const float dx = pl[0] - c.p[0], dz = pl[2] - c.p[2];
                    const float dy = pl[1] - c.p[1];
                    const float d = std::sqrt(dx * dx + dz * dz)
                        + (::engine::math::Abs(dy) > core::kPickupY ? 99.0f : 0.0f);
                    if (d < bestD) { bestD = d; best = i; }
                }
                if (best >= 0) {
                    if (g.k[best].st == core::kEngine) TakenEngine(best, Now(), "health-kit count rose at the spot");
                    else TakenLocal(best, Now(), "health-kit count rose at the spot");
                }
            }
        }
        g.qty = qty;
        g.qtyOk = true;
    }

    void NotePickup(int kit) { if (kit >= 0 && kit < g.n) TakenLocal(kit, Now(), "local pickup"); }

    // HOST: send our cycle table to a newcomer (ext MkResync).
    void ResyncTo(uint32_t slot)
    {
        if (!g.active || net::session::Role() == NetRole::Client) return;
        if (slot >= static_cast<uint32_t>(kMaxNetPlayers)) return;
        core::ResyncRow rows[core::kMkMax];
        const int n = g.n > core::kMkMax ? core::kMkMax : g.n;
        const uint64_t now = Now();
        for (int i = 0; i < n; ++i) {
            const Kit& c = g.k[i];
            rows[i].cycle = static_cast<uint8_t>(c.cycle > 255 ? 255 : c.cycle);
            rows[i].taken = static_cast<int8_t>(c.taken > 127 ? 127 : c.taken < -128 ? -128 : c.taken);
            rows[i].st = c.st == core::kEngine ? 3 : c.st == core::kHold ? 1 : c.st == core::kCool ? 2 : 0;
            const uint64_t left = c.due > now ? c.due - now : 0;
            rows[i].leftSec = static_cast<uint8_t>(left / 1000 > 255 ? 255 : left / 1000);
        }
        uint8_t m[core::kResyncHdr + 4 * core::kMkMax];
        const int len = core::BuildResyncFrame(rows, n, m, static_cast<int>(sizeof m));
        if (len > 0) {
            Send(m, static_cast<uint8_t>(len), static_cast<uint8_t>(slot));
            TO1_LOG("medkit: cycle table (%d kits) sent to slot %u\n", n, slot);
        }
    }

    void OnEvent(uint8_t sender, const uint8_t* data, uint8_t size)
    {
        if (!data || size < 3 || !g.active || !InMatch()) return;
        if (sender == static_cast<uint8_t>(Me())) return;

        // op 4: the host's cycle table (host only).
        if (data[0] == 4) {
            if (net::session::Role() != NetRole::Client) return;
            if (net::peertrust::Deny(net::peertrust::core::kHostOnly, sender, ::engine::frame::Ms()))
                return;
            ApplyResync(data, size);
            return;
        }
        if (!g_shared) return;                                  // per-player kits
        if (data[0] != 2) return;                               // MSG_MEDKIT op2 taken
        const int ki = data[1], n = static_cast<int>(static_cast<int8_t>(data[2]));
        if (ki < 0 || ki >= g.n) {
            net::peertrust::Deny(net::peertrust::core::kWire, sender, ::engine::frame::Ms());
            return;
        }
        Kit& c = g.k[ki];
        if (n > c.taken) c.taken = n;
        if (c.st == core::kHold && c.cycle - 1 == n) {
            c.kh = c.handle;
            c.kill = c.handle ? 1 : 0;
            c.handle = 0;
            c.st = core::kCool;
            c.due = Now() + core::DelayMs(ki, n);
        }
    }

    void Tick(uint64_t now)
    {
        if (Off()) return;
        if (!InMatch()) { if (g.active || g.liveMs) Reset(); return; }
        if (!g.liveMs) {
            g.liveMs = now;
            g.active = false;
            g.n = 0;
            const int map = net::match::Get().MapIndex();
            g.map = map;
            // the engine's own kits: to1-healthkit-N spawners of the loaded level
            int sp = 0;
            for (int i = 1; i <= 8 && g.n < core::kMkMax; ++i) {
                char nm[40];
                std::snprintf(nm, sizeof nm, "to1-healthkit-%d", i);
                const uintptr_t loc = LOCATOR::GET_SPAWNER_LOCATOR(SID(nm));
                if (!loc) continue;
                const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(loc);
                if (!(p.x == p.x) || (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f)) continue;
                Kit& c = g.k[g.n];
                c.p[0] = p.x; c.p[1] = p.y; c.p[2] = p.z;
                c.src = 1;
                c.sid = SID(nm);
                c.st = core::kEngine;
                c.taken = -2;
                ++g.n;
                ++sp;
            }
            int tb = 0;
            if (!sp) {
                for (size_t t = 0; t < sizeof(MK_TAB) / sizeof(*MK_TAB); ++t)
                    if (MK_TAB[t].map == map)
                        for (int i = 0; i < MK_TAB[t].n && g.n < core::kMkMax; ++i) {
                            Kit& c = g.k[g.n];
                            std::memcpy(c.p, MK_TAB[t].p[i].p, 12);
                            c.st = core::kWait;
                            c.due = now + core::kMkStartMs + core::kMkStaggerMs * static_cast<uint64_t>(g.n);
                            c.taken = -2;
                            ++g.n;
                            ++tb;
                        }
            }
            g.active = g.n > 0;
            TO1_LOG("medkit: match live, map %d: %d kit(s) (%d engine spawner kits, %d from the table)%s\n",
                map, g.n, sp, tb, g.n ? "" : " - none, untouched");
        }
        if (!g.active) return;

        // the taken message goes out three times (250 / 500 ms)
        for (Tx& t : g.tx) {
            if (!t.left || now < t.at) continue;
            uint8_t m[3] = { 2, t.ki, t.n };
            Send(m, 3, kBroadcastSlot);
            t.at = now + (t.left == 3 ? 250 : 500);
            --t.left;
        }

        // kill the consumed pickup (it may linger)
        for (int i = 0; i < g.n; ++i) {
            Kit& c = g.k[i];
            if (!c.kill) continue;
            c.kill = 0;
            const uint64_t h = c.kh;
            c.kh = 0;
            if (DropsAlive(h)) {
                if (g_remove) g_remove(h);
                else ENTITY::KILL_ENTITY(h);
            }
        }

        // the real pickup signal: our health-kit count rises while we stand at a kit
        if (now - g.qtyMs >= kQtyPollMs) {
            g.qtyMs = now;
            NoteHealthKitQty(static_cast<int>(PLAYER::ITEM_QTY(core::kHealthKitSid)));
        }

        for (int i = 0; i < g.n; ++i) {
            Kit& c = g.k[i];
            if (c.st == core::kEngine) {
                const bool alive = DropsAlive(c.sid);
                if (alive && !c.seen) c.seen = 1;
                if (c.seen && !alive) TakenEngine(i, now, "entity gone");
                else if (!c.seen && now - g.liveMs > kSeenMs) c.seen = 0; // watch the count near it
                continue;
            }
            if (c.st == core::kCool) {
                if (now >= c.due) c.st = core::kWait;
                else continue;
            }
            if (c.st == core::kHold) {
                if (now - c.spawnedMs > kHoldGoneMs && !DropsAlive(c.handle))
                    TakenLocal(i, now, "entity gone");
                continue;
            }
            if (now < c.due || c.fails >= 3) continue;
            if (!MkHeight(i)) continue;
            SpawnKit(i);
        }
    }

} // namespace net::match::medkits
