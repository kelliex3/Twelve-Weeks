// ported from tools/ext/t2r-ext.c (XbxLoc / GvisDc / ObjLook / LookName / SetObjLoc)

#include "engine/core/math.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/types/process.hpp"
#include "engine/core/vtable.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/transform.hpp"
#include "engine/script/entity/local-player.hpp"

#include "log.hpp"

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstring>

namespace engine::object {

    namespace {

        // handle -> process, the ext's kFnEntityFromHandle: the mod's route is the same
        // lookup the rest of the net layer uses (DcManager::LookupObject).
        uintptr_t ProcOf(StringId64 handle)
        {
            if (!handle)
                return 0;
            return static_cast<uintptr_t>(DcManager::LookupObject(handle));
        }

    }

    uintptr_t ProcessOf(StringId64 handle)
    {
        return ProcOf(handle);
    }

    bool EntityWorld(StringId64 handle, float out[8])
    {
        return engine::transform::ProcessWorld(ProcOf(handle), out);
    }

    bool LocalPlayerWorld(float out[8])
    {
        return engine::transform::ProcessWorld(engine::local_player::Ptr(), out);
    }

    bool JointLocator(StringId64 entity, const char* joint, float p[3], float q[4])
    {
        if (!entity || !joint || !p)
            return false;
        const uintptr_t jl = LOCATOR::GET_JOINT_LOCATOR(entity, SID(joint));
        if (!jl || jl == ~static_cast<uintptr_t>(0))
            return false;
        const uintptr_t jp = LOCATOR::GET_LOCATOR_POSITION_PTR(jl);
        if (!jp || jp == ~static_cast<uintptr_t>(0) || !engine::ptr::Readable(jp, 12))
            return false;
        std::memcpy(p, reinterpret_cast<const void*>(jp), 12);
        if (!::engine::math::IsFinite(p[0] + p[1] + p[2]) || ::engine::math::Abs(p[0]) > 1e5f || ::engine::math::Abs(p[2]) > 1e5f)
            return false;
        if (q) {
            uintptr_t jr = LOCATOR::GET_LOCATOR_POSITION_PTR(jl) ? 0 : 0;   // (unused; kept for parity)
            (void)jr;
            const Quaternion r = LOCATOR::GET_LOCATOR_ROTATION(jl);
            q[0] = r.x; q[1] = r.y; q[2] = r.z; q[3] = r.w;
            const float n = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
            if (!(n > 0.25f && n < 4.0f))
                return false;
        }
        return true;
    }

    bool JointFinite(StringId64 chr, StringId64 jsid)
    {
        const uintptr_t loc = LOCATOR::GET_JOINT_LOCATOR(chr, jsid);
        if (!loc || loc == ~static_cast<uintptr_t>(0) || !engine::ptr::Readable(loc, 16))
            return true;        // no such joint: the spawn natives deal with that as before
        const uintptr_t p = LOCATOR::GET_LOCATOR_POSITION_PTR(loc);
        if (!p || p == ~static_cast<uintptr_t>(0) || !engine::ptr::Readable(p, 12))
            return true;
        float t[3];
        std::memcpy(t, reinterpret_cast<const void*>(p), sizeof t);
        for (int i = 0; i < 3; i++)
            if (!::engine::math::IsFinite(t[i]) || ::engine::math::Abs(t[i]) > 1e6f)
                return false;
        return true;
    }

    uint8_t* DrawControl(StringId64 handle)
    {
        const uintptr_t p = handle == SID("player") ? engine::local_player::Ptr() : ProcOf(handle);
        return DrawControlOfProc(p);
    }

    uint8_t* DrawControlOfProc(uintptr_t p)
    {
        // The ext's dead-puppet guard: a released block's vtable is not a
        // plausible user-space pointer.
        constexpr std::uintptr_t kMinVtableAddress = 0x100000000ULL;
        const auto* proc = reinterpret_cast<const types::Process*>(p);
        if (!proc || !engine::ptr::Readable(proc))
            return nullptr;
        const auto vt = reinterpret_cast<std::uintptr_t>(engine::vtable::Of(proc));
        if (vt < kMinVtableAddress)
            return nullptr;
        auto* dc = reinterpret_cast<types::DrawControl*>(proc->drawControl);
        return engine::ptr::Readable(dc) ? reinterpret_cast<uint8_t*>(dc) : nullptr;
    }

    // ---- draw-control mesh visibility (ext BpDcFind / BpDcHidden / BpDcHide / BpDcShow) --

    namespace {


    }

    int MeshIndex(uint8_t* dc, StringId64 sid)
    {
        if (!dc || !sid)
            return -1;
        using Fn = int(__fastcall*)(void*, uint64_t);
        return reinterpret_cast<Fn>(engine::exe::GameModule() + addresses::kDrawControlMeshIndex)(dc, sid);
    }

    bool MeshHidden(uint8_t* dc, int idx)
    {
        if (!dc || idx < 0)
            return false;
        using Fn = char(__fastcall*)(void*, int, int);
        return reinterpret_cast<Fn>(engine::exe::GameModule() + addresses::kDrawControlMeshHidden)(dc, idx, -1) != 0;
    }

    void HideMesh(uint8_t* dc, StringId64 sid)
    {
        if (!dc || !sid)
            return;
        using Fn = void(__fastcall*)(void*, uint64_t, int, uint64_t);
        reinterpret_cast<Fn>(engine::exe::GameModule() + addresses::kDrawControlHideMesh)(dc, sid, -1, 0);
    }

    void SetMeshVisible(uint8_t* dc, StringId64 sid, bool visible)
    {
        if (visible) ShowMesh(dc, sid);
        else         HideMesh(dc, sid);
    }

    void ShowMesh(uint8_t* dc, StringId64 sid)
    {
        if (!dc || !sid)
            return;
        using Fn = void(__fastcall*)(void*, uint64_t, int, uint64_t);
        reinterpret_cast<Fn>(engine::exe::GameModule() + addresses::kDrawControlShowMesh)(dc, sid, -1, 0);
    }

    int MeshTableState(uint8_t* dc, StringId64 sid, int* nvis)
    {
        return engine::draw_control::CountInstances(
            reinterpret_cast<types::DrawControl*>(dc), nvis, sid);
    }

    int MeshVisibleCount(uint8_t* dc, int* total)
    {
        int vis = 0;
        const int m = engine::draw_control::CountInstances(
            reinterpret_cast<types::DrawControl*>(dc), &vis, 0);
        if (total)
            *total = m < 0 ? 0 : m;
        return m < 0 ? -1 : vis;
    }

    uint64_t Look(StringId64 object)
    {
        if (!object)
            return 0;
        return DC::Call<"get-object-look">(object, 0);
    }

    void SetLocator(StringId64 handle, const float pos[3], const float quat[4])
    {
        if (!handle || !pos || !quat)
            return;
        const float qn = quat[0] * quat[0] + quat[1] * quat[1] + quat[2] * quat[2] + quat[3] * quat[3];
        if (!::engine::math::IsFinite(pos[0] + pos[1] + pos[2] + qn) || !(qn > 0.25f && qn < 4.0f))
            return;
        for (int i = 0; i < 3; i++)
            if (!(::engine::math::Abs(pos[i]) < 1e5f))
                return;
        LOCATOR::SET_OBJECT_LOCATOR(handle, MEMORY::ALLOC_BOUND_FRAME(
            Vector3{ pos[0], pos[1], pos[2] }, Quaternion{ quat[0], quat[1], quat[2], quat[3] }));
    }

    // ---- diagnostic look names (ext LooksLoad / LookName) --------------------------------

    namespace {

        constexpr int kMaxLooks = 1400;
        char     g_lookName[kMaxLooks][64];
        uint64_t g_lookHash[kMaxLooks];
        int      g_nLooks;

        void LooksLoad()
        {
            if (g_nLooks)
                return;
            char pth[MAX_PATH];
            GetModuleFileNameA(nullptr, pth, MAX_PATH);
            char* sl = strrchr(pth, '\\');
            if (!sl)
                return;
            strcpy(sl + 1, "tlou-ii-mp\\t2r-looks.txt");
            FILE* f = fopen(pth, "r");
            if (!f)
                return;
            char ln[128];
            while (g_nLooks < kMaxLooks && fgets(ln, sizeof ln, f)) {
                size_t n = strlen(ln);
                while (n && (ln[n - 1] == '\n' || ln[n - 1] == '\r' || ln[n - 1] == ' '))
                    ln[--n] = 0;
                if (!n || n >= 64)
                    continue;
                strcpy(g_lookName[g_nLooks], ln);
                g_lookHash[g_nLooks++] = SID(ln);
            }
            fclose(f);
        }

    }

    const char* LookName(uint64_t sid)
    {
        LooksLoad();
        for (int i = 0; i < g_nLooks; i++)
            if (g_lookHash[i] == sid)
                return g_lookName[i];
        return "?";
    }

}
