// One body's engine-level identity / pose snapshot.

#include "body.hpp"

#include "draw-control.hpp"
#include "joints.hpp"
#include "object.hpp"
#include "ptr.hpp"
#include "transform.hpp"

#include <cmath>

namespace engine::body {

    Snapshot Read(StringId64 handle) noexcept
    {
        Snapshot s;
        s.handle = handle;
        if (!handle)
            return s;
        s.process = engine::object::ProcessOf(handle);
        if (!s.process)
            return s;

        if (engine::transform::ProcessWorld(s.process, s.world))
            s.valid = std::isfinite(s.world[0] + s.world[1] + s.world[2]);

        // a collapsed / exploded pose reads as a vanished body
        float pelvis[3];
        if (engine::joints::Position(handle, "pelvis", pelvis))
            s.pelvisOverRoot = pelvis[1] - s.world[1];

        const auto view = engine::draw_control::Open(s.process);
        if (view) {
            s.drawControlByte = view.dc->visible0;
            const int matched = engine::draw_control::CountInstances(view.dc, &s.visibleMeshes);
            s.meshCount = matched < 0 ? 0 : matched;
        }
        return s;
    }

} // namespace engine::body
