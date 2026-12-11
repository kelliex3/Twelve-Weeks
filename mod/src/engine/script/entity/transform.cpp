// ported from tools/ext/t2r-ext.c (ProcWorld)

#include "engine/script/entity/transform.hpp"
#include "engine/core/exec/exe.hpp"

#include "log.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/memory/ptr.hpp"

#include <windows.h>

#include <cstring>

namespace engine::transform {

    namespace {

        constexpr int kLocatorFloats = 16;   // the engine locator read's buffer
        constexpr int kOutFloats     = 8;    // position xyz + quaternion xyzw

        using FnLoc = const float* (__fastcall*)(void*, float*);

    }

    bool ProcessWorld(const types::Process* process, float out[8])
    {
        if (!process || !out || !engine::ptr::Readable(&process->world))
            return false;

        float locator[kLocatorFloats] = {};
        const float* l = engine::exe::Function<FnLoc>(addresses::kProcessWorld)(
            const_cast<types::WorldTransform*>(&process->world), locator);
        if (!l)
            return false;
        std::memcpy(out, l, kOutFloats * sizeof(float));
        return true;
    }

    bool ProcessWorld(uintptr_t process, float out[8])
    {
        return ProcessWorld(reinterpret_cast<const types::Process*>(process), out);
    }

    bool ProcessPosition(uintptr_t process, Vector3& out)
    {
        float t[8];
        if (!ProcessWorld(process, t))
            return false;
        out = Vector3{ t[0], t[1], t[2] };
        return true;
    }

    bool ProcessRotation(uintptr_t process, Quaternion& out)
    {
        float t[8];
        if (!ProcessWorld(process, t))
            return false;
        out = Quaternion{ t[4], t[5], t[6], t[7] };
        return true;
    }

}
