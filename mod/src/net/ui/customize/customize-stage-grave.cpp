#include "net/ui/customize/customize-stage-internal.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"

namespace net::ui::customize::stage {

    namespace {
        // The busy-byte test inside Process::CleanupDeadList:
        // `44 38 3d disp32` (cmp byte ptr [rip+d], r15b).
#pragma pack(push, 1)
        struct CleanupDeadBusy {
            uint8_t op[3];    // +0x00 44 38 3d
            int32_t disp;     // +0x03
        };
#pragma pack(pop)
        static_assert(offsetof(CleanupDeadBusy, disp) == 3);
        // The modelled prefix of the function: the busy test at +0x2e.
        struct CleanupDeadCode {
            uint8_t         reserved00[0x2e];
            CleanupDeadBusy busy;   // +0x2e
        };
        static_assert(offsetof(CleanupDeadCode, busy) == 0x2e);
    }

    bool ReapDeadList()
    {
        if (Sidecar("t2r-no-cz-reap.txt", gWatchReap)) return false;
        const uintptr_t fn = ModuleBase() + ::engine::addresses::kProcessCleanupDead;
        static int ok = -1;
        const auto* code = reinterpret_cast<const CleanupDeadCode*>(fn);
        if (ok < 0) {
            ok = ::engine::scan::Pinned(Patterns::CustomizeStage_CleanupDead, fn)
                && ::engine::scan::Pinned(Patterns::CustomizeStage_CleanupBusy,
                                          reinterpret_cast<uintptr_t>(&code->busy))
                ? 1 : 0;
            if (!ok)
                TO1_LOG("[customize-stage] Process::CleanupDeadList not recognised - removals are not reaped at once\n");
        }
        if (!ok) return false;
        const uintptr_t busy = reinterpret_cast<uintptr_t>(&code->busy)
            + sizeof code->busy
            + static_cast<uintptr_t>(static_cast<std::intptr_t>(code->busy.disp));
        if (!busy || !::engine::ptr::Readable(busy, 1)
            || ::engine::ptr::Load<uint8_t>(reinterpret_cast<const void*>(busy)))
            return false;
        reinterpret_cast<void (*)()>(fn)();
        return true;
    }


    void KillEntity(uint64_t id)
    {
        if (!id) return;
        ENTITY::KILL_ENTITY(id);
        g.killFrame = Frame();
        // dc_call() in the ext holds this compaction pass and the next two.
        g.skipUntil = g.killFrame + 2;
    }


    void KillDrainImpl()
    {
        for (int i = 0; i < kKillQ; ++i) {
            if (!g.killQ[i]) continue;
            const uint64_t id = g.killQ[i];
            g.killQ[i] = 0;
            KillEntity(id);
            ReapDeadList();
            return; // one queued removal per compaction pass
        }
    }


    void KillRequest(uint64_t id)
    {
        if (!id) return;
        if (gCompactionHook && gCompactionFrame + 5 >= Frame()) {
            for (int i = 0; i < kKillQ; ++i)
                if (!g.killQ[i]) {
                    g.killAsked[i] = Frame();
                    g.killQ[i] = id;
                    return;
                }
        }
        KillEntity(id); // no hook / queue full: remove at once, as the ext does
    }


    void __fastcall CompactionHook(void* pm)
    {
        gCompactionFrame = Frame();
        KillDrainImpl();
        if (g.skipUntil && gCompactionFrame <= g.skipUntil
            && !Sidecar("t2r-no-cm-skip.txt", gWatchSkip))
            return;
        gCompactionHook.fastcall<void>(pm);
    }


    void EnsureCompactionHook()
    {
        if (gHookAttempted || engine::frame::Ms() == 0) return;
        if (Frame() < 3) return;
        gHookAttempted = true;
        if (Sidecar("t2r-no-cm-watch.txt", gWatchCompact)) return;
        const uintptr_t target = ModuleBase() + ::engine::addresses::kProcessCompaction;
        if (!::engine::scan::Pinned(Patterns::CustomizeStage_Compaction, target)) {
            TO1_LOG("[customize-stage] compaction prologue not recognised - removals run at once\n");
            return;
        }
        gCompactionHook = safetyhook::create_inline(
            reinterpret_cast<void*>(target), reinterpret_cast<void*>(&CompactionHook));
        if (!gCompactionHook)
            TO1_LOG("[customize-stage] compaction hook failed - removals run at once\n");
    }


    bool GraveRoom()
    {
        int free = 0;
        for (int i = 0; i < kGraveN; ++i) free += g.grave[i].id == 0;
        return free >= kGraveRoom;
    }


    bool KillPending()
    {
        for (int i = 0; i < kKillQ; ++i)
            if (g.killQ[i]) return true;
        return false;
    }


    bool PoolTake(int fac, int sex, const uint8_t* it, Model& out)
    {
        for (int i = 0; i < kGraveN; ++i) {
            Grave& gv = g.grave[i];
            if (!gv.id) continue;
            const Model& w = gv.m;
            if (w.fac != fac || w.sex != sex || std::memcmp(w.it, it, CZ_NCAT) != 0
                || !Alive(w)) continue;
            out = w;
            out.pos = gv.hp;
            gv.id = 0;
            return true;
        }
        return false;
    }


    void Retire(Model& m, uint64_t now)
    {
        if (!m.id) {
            m.proc = m.id = 0;
            m.passive = false;
            return;
        }
        int k = 0;
        for (int i = 0; i < kGraveN; ++i) {
            if (!g.grave[i].id) {
                k = i;
                break;
            }
            if (g.grave[i].tSpawn < g.grave[k].tSpawn) k = i;
        }
        const auto* gp = reinterpret_cast<const engine::types::Process*>(g.grave[k].proc);
        if (g.grave[k].id && gp && engine::ptr::Readable(&gp->id, sizeof gp->id)) {
            KillRequest(g.grave[k].id);
            g.killMs = now;
        }
        const Vector3 hidden{m.pos.x, m.pos.y + kHideY + 5.0f * (k + 1), m.pos.z};
        Place(m, hidden, m.yaw, now);
        Grave& gv = g.grave[k];
        gv.id = m.id;
        gv.proc = m.proc;
        gv.tSpawn = m.tSpawn;
        gv.tPark = now;
        gv.m = m;
        gv.hp = hidden;
        m.proc = m.id = 0;
        m.passive = false;
    }


    void GraveTick(uint64_t now)
    {
        int parked = 0, old = -1;
        for (int i = 0; i < kGraveN; ++i) {
            if (!g.grave[i].id) continue;
            ++parked;
            if (now - g.grave[i].tSpawn >= kKillAgeMs
                && (old < 0 || g.grave[i].tPark < g.grave[old].tPark)) old = i;
        }
        const bool go = old >= 0
            && CanRetire(now, g.grave[old].tSpawn, g.spawnMs, g.killMs,
                         KillPending(), parked, g.active);
        for (int i = 0; i < kGraveN; ++i) {
            if (!g.grave[i].id || (go && i == old)) continue;
            Grave& gv = g.grave[i];
            if (!Alive(gv.m)) continue;
            if (!gv.m.clip[0] && !gv.m.clipTried && now - gv.m.tSpawn > kPoseDelayMs)
                PosePick(gv.m);
            if (gv.m.clip[0])
                Place(gv.m, gv.hp, gv.m.yaw, now);
            else if (Frame() % kHoldFrames == 0) {
                const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(
                    gv.hp,
                    Quaternion(0.0f, std::sin(gv.m.yaw * 0.5f), 0.0f,
                                std::cos(gv.m.yaw * 0.5f)));
                if (bf && bf != ~0ULL) DC::Call<"npc-teleport">(gv.m.id, bf);
            }
        }
        if (!go) return;
        Grave& gv = g.grave[old];
        if (engine::ptr::Readable(gv.proc + 0x94, 4)) KillRequest(gv.id);
        gv.id = 0;
        g.killMs = now;
    }

} // namespace net::ui::customize::stage
