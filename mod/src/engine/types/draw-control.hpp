#pragma once

#include "engine/types/process.hpp"

#include <cstdint>

// Validated access to a process's draw control (the mesh visibility table).
// The binary layout lives in engine/process.hpp; this layer adds the
// readability checks every caller used to open-code.
namespace engine::draw_control {

    using types::DrawControl;
    using types::MeshInstance;
    using types::SubMesh;

    inline constexpr std::uint32_t kMaxMeshInstances = types::kMaxMeshInstances;
    inline constexpr int           kMaxSubMeshes     = types::kMaxSubMeshes;

    // The draw control of `process` and its mesh table, validated:
    // process readable to +0x1b8, the control to +0x58, the table to `count`
    // entries. An empty view (operator bool false) is the "no draw control"
    // answer; `count` may legitimately be 0 on a live control.
    struct View {
        DrawControl*  dc = nullptr;
        MeshInstance* instances = nullptr;
        std::uint32_t count = 0;

        explicit operator bool() const noexcept { return dc != nullptr; }
        MeshInstance* At(std::uint32_t i) const noexcept { return i < count ? instances + i : nullptr; }
    };
    // Raw-address entry (validates the process prefix before casting); prefer
    // the Process* overload when the caller already has the typed pointer.
    View Open(std::uintptr_t process) noexcept;
    View Open(const types::Process* process) noexcept;
    // A draw control in hand (already resolved by the engine).
    View Open(DrawControl* dc) noexcept;

    // ext coat_mesh_state: matching instances (return) and how many of them are
    // visible (*visible). `filter` 0 = every instance, else only that sid.
    // -1 = no control / unreadable table.
    int CountInstances(DrawControl* dc, int* visible, StringId64 filter = 0) noexcept;

    // The first `cap` sub-mesh (LOD) slots of an instance: out[j] is the j-th
    // LOD object, or null when it is unreadable. Returns how many slots were
    // examined (the LOD index is preserved).
    int SubMeshSlots(const MeshInstance& instance, SubMesh* out[], int cap) noexcept;

} // namespace engine::draw_control
