// joints.cpp - get-joint-locator + the locator reader (ext gx_joint_pos).

#include "engine/script/entity/joints.hpp"

#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "sid/sid.hpp"

#include <cmath>

namespace engine::joints {

    bool Position(uint64_t body, const char* joint, float out[3]) noexcept
    {
        if (!body || !joint || !out)
            return false;
        const uint64_t loc = DC::Call<"get-joint-locator">(body, SID(joint));
        if (!loc || loc == ~0ULL)
            return false;
        // the locator is an engine object: validate before the reader touches it
        if (!ptr::Readable(static_cast<uintptr_t>(loc), 16))
            return false;
        const Vector3 p = LOCATOR::GET_LOCATOR_POSITION(static_cast<uintptr_t>(loc));
        if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
            return false;
        out[0] = p.x;
        out[1] = p.y;
        out[2] = p.z;
        return true;
    }

} // namespace engine::joints
