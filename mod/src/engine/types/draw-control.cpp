// Validated draw-control / mesh-table access (the typed layout is engine/process.hpp).

#include "engine/types/draw-control.hpp"

#include "engine/core/memory/ptr.hpp"

namespace engine::draw_control {

    View Open(std::uintptr_t process) noexcept
    {
        if (!process || !engine::ptr::Readable(process, sizeof(types::Process)))
            return {};
        return Open(reinterpret_cast<const types::Process*>(process));
    }

    View Open(const types::Process* process) noexcept
    {
        return process ? Open(process->drawControl) : View{};
    }

    View Open(DrawControl* dc) noexcept
    {
        View v;
        if (!dc || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(dc), sizeof(DrawControl)))
            return v;
        v.dc = dc;
        v.count = dc->instanceCount;
        if (v.count > kMaxMeshInstances)
            return {};
        v.instances = dc->instances;
        if (v.count && (!v.instances
                || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(v.instances),
                       static_cast<std::size_t>(v.count) * sizeof(MeshInstance))))
            return {};
        return v;
    }

    int CountInstances(DrawControl* dc, int* visible, StringId64 filter) noexcept
    {
        if (visible)
            *visible = 0;
        if (!dc)
            return -1;
        const std::uint32_t n = dc->instanceCount;
        if (n > kMaxMeshInstances)
            return -1;
        const MeshInstance* a = dc->instances;
        if (n && (!a || !engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(a),
                    static_cast<std::size_t>(n) * sizeof(MeshInstance))))
            return -1;
        int matched = 0, vis = 0;
        for (std::uint32_t i = 0; i < n; ++i) {
            if (filter && a[i].sid != filter)
                continue;
            ++matched;
            if (a[i].scriptVisible0)
                ++vis;
        }
        if (visible)
            *visible = vis;
        return matched;
    }

    int SubMeshSlots(const MeshInstance& instance, SubMesh* out[], int cap) noexcept
    {
        if (!out || cap <= 0)
            return 0;
        int nsub = instance.subMeshCount;
        if (nsub > kMaxSubMeshes)
            nsub = kMaxSubMeshes;
        if (nsub > cap)
            nsub = cap;
        for (int i = 0; i < nsub; ++i) {
            SubMesh* so = instance.subMeshes[i];
            out[i] = so && engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(so), sizeof(SubMesh))
                ? so : nullptr;
        }
        return nsub;
    }

} // namespace engine::draw_control
