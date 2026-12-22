// One body's engine-level identity / pose snapshot.

#include "engine/core/math.hpp"
#include "engine/types/body.hpp"

#include "engine/types/draw-control.hpp"
#include "engine/script/entity/joints.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/entity/transform.hpp"

#include <cmath>

namespace engine::body {

    Snapshot Read(StringId64 handle) noexcept
    {
        Snapshot s;
        s.handle = handle;
        if (!handle)
            return s;
        s.process = reinterpret_cast<engine::types::Process*>(engine::object::ProcessOf(handle));
        if (!s.process)
            return s;

        if (engine::transform::ProcessWorld(reinterpret_cast<uintptr_t>(s.process), s.world))
            s.valid = ::engine::math::IsFinite(s.world[0] + s.world[1] + s.world[2]);

        // a collapsed / exploded pose reads as a vanished body
        Vector3 pelvis;
        if (engine::joints::Position(handle, "pelvis", pelvis))
            s.pelvisOverRoot = pelvis.y - s.world[1];

        const auto view = engine::draw_control::Open(s.process);
        if (view) {
            s.drawControlByte = view.dc->visible0;
            const int matched = engine::draw_control::CountInstances(view.dc, &s.visibleMeshes);
            s.meshCount = matched < 0 ? 0 : matched;
        }
        return s;
    }

} // namespace engine::body
