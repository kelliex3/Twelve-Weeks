// The coat props of the armour rig (ext ARMOR_COAT / coat_set_disp / coat_find /
// coat_mesh_state / coat_diag). Split out of armor-rig.cpp: the torso IS a
// separate coat process the body mesh table never sees.
//
// The prop-set layout and the one-instruction vtable getter are modelled here as
// named structs / constants instead of offset arithmetic.

#include "engine/character/armor-rig.hpp"

#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/vtable.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/entity/transform.hpp"
#include "engine/types/process.hpp"
#include "engine/types/prop.hpp"
#include "engine/types/process.hpp"
#include "log.hpp"

#include <windows.h>

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <iterator>

namespace engine::armor_rig {

    namespace {

        int g_coatLog;
        #define COAT_LOG(...) do { if (g_coatLog < 200) { g_coatLog++; TO1_LOG(__VA_ARGS__); } } while (0)

        // ext ARMOR_COAT, per kBase: the look's cloth coat prop (nullptr = none).
        const char* const kCoat[kRigN] = {
            "scar-male-a-jacket-cloth", "scar-male-b-jacket-cloth", "scar-male-a-jacket-cloth", "scar-male-c-jacket-cloth",
            "scar-male-b-jacket-cloth", "scar-male-a-jacket-cloth", nullptr, nullptr, nullptr, "militia-male-05-jacket-cloth", nullptr, nullptr,
            "scar-female-a-jacket-cloth", "scar-female-a-jacket-cloth", nullptr, nullptr,
        };

        // ---- the character's prop-set table -------------------------------------------
        // A prop set hangs off a character through a vtable getter. The getter is a
        // one-instruction accessor, `mov rax, [rcx+disp]; ret`, and `disp` is where
        // the character keeps the prop-set pointer.

        constexpr std::size_t kPropSetGetterSlot = vtable_slots::character::kPropSet;
        constexpr int kMinPropSetOffset = 0x100;            // sanity bounds for the field
        constexpr int kMaxPropSetOffset = 0x10000;
        constexpr int kMaxCoatEntries = 64;
        constexpr std::size_t kMaxCoatLooks = kRigN;

        // `mov rax, [rcx+disp32]` = 48 8b 81 <disp32>, then `ret` = c3.
        constexpr std::uint8_t kMovRaxRcxDisp[] = { 0x48, 0x8b, 0x81 };
        constexpr std::uint8_t kRetOpcode = 0xc3;
        constexpr std::size_t kDispAt = 3;
        constexpr std::size_t kRetAt = 7;
        constexpr std::size_t kGetterLen = 8;

        // A getter parsed once per function pointer (-1 = not the known accessor).
        struct ParsedGetter { std::uintptr_t fn = 0; int offset = -1; };
        ParsedGetter g_getters[4];
        int g_nGetters = 0;

        // The prop-set field of a character, or -1 when the vtable getter is not
        // the known `mov rax,[rcx+disp]; ret`. Cached per getter.
        int PropSetOffset(std::uintptr_t chr)
        {
            if (!chr || !engine::ptr::Readable(chr, sizeof(std::uintptr_t)))
                return -1;
            const void* const object = reinterpret_cast<const void*>(chr);
            const void* const* vt = engine::vtable::Of(object);
            if (!vt)
                return -1;
            const std::uintptr_t getter = reinterpret_cast<std::uintptr_t>(
                engine::vtable::Slot(object, kPropSetGetterSlot));
            for (int i = 0; i < g_nGetters; ++i)
                if (g_getters[i].fn == getter)
                    return g_getters[i].offset;

            int offset = -1;
            const auto* code = reinterpret_cast<const std::uint8_t*>(getter);
            if (getter && engine::ptr::Executable(getter) && engine::ptr::Readable(getter, kGetterLen)
                && std::memcmp(code, kMovRaxRcxDisp, sizeof kMovRaxRcxDisp) == 0
                && code[kRetAt] == kRetOpcode) {
                const int disp = *reinterpret_cast<const std::int32_t*>(code + kDispAt);
                if (disp >= kMinPropSetOffset && disp <= kMaxPropSetOffset)
                    offset = disp;
            }
            if (g_nGetters < static_cast<int>(std::size(g_getters))) {
                g_getters[g_nGetters].fn = getter;
                g_getters[g_nGetters].offset = offset;
                ++g_nGetters;
            }
            const std::uintptr_t exe = engine::exe::GameModule();
            COAT_LOG("armour coat: prop-set getter exe+%llx (vtable exe+%llx slot 0x%llx) -> %s+0x%x",
                static_cast<unsigned long long>(getter - exe),
                static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(vt) - exe),
                static_cast<unsigned long long>(kPropSetGetterSlot),
                offset < 0 ? "NOT 'mov rax,[rcx+d]; ret' - no switch for this class " : "field ",
                offset < 0 ? 0 : offset);
            return offset;
        }

    } // namespace

    const char* CoatName(int look_i)
    {
        return look_i >= 0 && look_i < kRigN ? kCoat[look_i] : nullptr;
    }

    bool CoatCopyName(const char* orig, char* out, size_t cap)
    {
        // '-male-' -> '-arm1-', '-female-' -> '-farm01-'
        if (!orig || !out || !cap)
            return false;
        const char* m = std::strstr(orig, "-female-");
        const char* tag = "-farm01-";
        size_t ol = 8;
        if (!m) { m = std::strstr(orig, "-male-"); tag = "-arm1-"; ol = 6; }
        if (!m)
            return false;
        std::snprintf(out, cap, "%.*s%s%s", static_cast<int>(m - orig), orig, tag, m + ol);
        return true;
    }

    int CoatSetDisp(uintptr_t chr)
    {
        return PropSetOffset(chr);
    }

    int CoatFind(uintptr_t chr, int disp, const char* name, CoatProp* out)
    {
        if (out)
            *out = CoatProp{};
        if (!chr || !name || disp < 0
            || !engine::ptr::Readable(chr + static_cast<uintptr_t>(disp), sizeof(std::uintptr_t)))
            return 0;
        const auto* set = *reinterpret_cast<types::PropSet* const*>(chr + static_cast<uintptr_t>(disp));
        if (!set || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(set), sizeof(types::PropSet)))
            return 0;
        const std::uint32_t n = set->count;
        const auto* entries = reinterpret_cast<const types::PropEntry*>(set->entries);
        if (!n || n > kMaxCoatEntries || !entries
            || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(entries),
                static_cast<std::size_t>(n) * sizeof(types::PropEntry)))
            return 0;
        const std::size_t nl = std::strlen(name) + 1;
        for (std::uint32_t i = 0; i < n; ++i) {
            const types::PropEntry& e = entries[i];
            const auto* rec = reinterpret_cast<const types::PropRecord*>(e.record);
            if (!rec || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(rec), sizeof(types::PropRecord)))
                continue;
            const char* nm = rec->name;
            if (!nm || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(nm), nl)
                || std::memcmp(nm, name, nl))
                continue;
            const auto* slot = reinterpret_cast<types::HandleSlot*>(e.slot);
            const std::uint32_t id = e.id;
            if (!slot || !id || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(slot), sizeof(types::HandleSlot)))
                return -1;
            auto* proc = slot->process;
            if (!proc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), sizeof(types::Process)))
                return -1;
            if (proc->id != id)
                return -1;
            std::uint8_t* dc = reinterpret_cast<std::uint8_t*>(proc->drawControl);
            if (!dc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(dc), 0x18))
                return -1;
            proc->handleResolved = 1;   // as the engine's own handle resolve does
            if (out) {
                const char* sk = rec->skeleton;
                out->proc = reinterpret_cast<std::uint8_t*>(proc);
                out->dc = dc;
                out->id = id;
                out->sid = sk && engine::ptr::Readable(reinterpret_cast<uintptr_t>(sk), 2) && *sk
                    ? SID(sk) : SID(nm);
            }
            return 1;
        }
        return 0;
    }

    int CoatMeshState(const uint8_t* dc, uint64_t sid, int* nvis)
    {
        return engine::object::MeshTableState(const_cast<uint8_t*>(dc), sid, nvis);
    }

    void CoatMeshSet(const CoatProp& p, bool visible)
    {
        if (!p.dc) return;
        auto* dc = const_cast<uint8_t*>(p.dc);
        int nv = 0;
        if (CoatMeshState(p.dc, p.sid, &nv) > 0) {
            if (visible) engine::object::ShowMesh(dc, p.sid);
            else         engine::object::HideMesh(dc, p.sid);
            return;
        }
        const auto* dv = reinterpret_cast<const engine::types::DrawControl*>(p.dc);
        if (!dv || !dv->instances || !dv->instanceCount
            || dv->instanceCount > engine::types::kMaxMeshInstances)
            return;
        for (std::uint32_t i = 0; i < dv->instanceCount; ++i) {
            const StringId64 sid = dv->instances[i].sid;
            if (!sid) continue;
            if (visible) engine::object::ShowMesh(dc, sid);
            else         engine::object::HideMesh(dc, sid);
        }
    }

    void CoatDiag(uint64_t handle, uintptr_t proc, const float body[3], int* vis, float* dist)
    {
        if (vis) *vis = -1;
        if (dist) *dist = -1.0f;
        if (!proc || !handle || !body || !On())
            return;
        const int look = TwinIdx(engine::object::Look(handle));
        if (look < 0 || look >= kRigN || !kCoat[look])
            return;
        const int disp = CoatSetDisp(proc);
        char cp[64];
        if (disp < 0 || !CoatCopyName(kCoat[look], cp, sizeof cp))
            return;
        const char* nm[2] = { kCoat[look], cp };
        if (vis) *vis = 0;
        for (int k = 0; k < 2; k++) {
            CoatProp p;
            if (CoatFind(proc, disp, nm[k], &p) != 1)
                continue;
            int v = 0;
            if (CoatMeshState(p.dc, p.sid, &v) <= 0)
                CoatMeshState(p.dc, 0, &v);
            if (vis) *vis += v;
            float q[8];
            if (v && dist && engine::transform::ProcessWorld(reinterpret_cast<uintptr_t>(p.proc), q)) {
                const float d = engine::math::Distance(q, body);
                if (*dist < 0.0f || d < *dist)
                    *dist = d;
            }
        }
    }

} // namespace engine::armor_rig
