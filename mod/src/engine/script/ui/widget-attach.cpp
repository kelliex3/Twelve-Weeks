// The attachable-widget helpers of engine::widget (HUD markers over a body
// joint). Split from widget.cpp; the declarations stay in widget.hpp.

#include "engine/script/ui/widget.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/script/script.hpp"

namespace engine::widget {

    namespace {

        // The fade the HUD markers use when they appear.
        constexpr float kAttachFade = 0.25f;
        // show-attachable's vector is {offset xyz, 1} in world units.
        constexpr float kAttachVecW = 1.0f;

    }

    uint64_t AttachWidget(uint64_t h, const char* name, uint64_t jointSid,
                          const float off[3], int n, float fade, uint64_t params, bool* dimmed)
    {
        if (!h || !name || !off || engine::flag::Present("t2r-no-buddy-ring.txt")) return 0;
        float vec[4] = { off[0], off[1], off[2], kAttachVecW };
        uint64_t out = 0;
        // show-attachable(canvas,name,obj,joint,vec,n,fade,params)->out
        DC::Call<"show-attachable">(reinterpret_cast<uintptr_t>(&out), SID("canvas.hudRoot"),
            MEMORY::ALLOC_STRING(name), h, jointSid, reinterpret_cast<uintptr_t>(vec),
            n, fade, params);
        if (dimmed) *dimmed = false;
        if (!out || out == ~0ULL) return 0;
        return out;
    }

    uint64_t AttachWidgetOnHead(uint64_t h, const char* name, float oy, int n, uint64_t params, bool* dimmed)
    {
        const float off[3] = { 0.0f, oy, 0.0f };
        return AttachWidget(h, name, SID("headb"), off, n, kAttachFade, params, dimmed);
    }

    uint64_t AttachWidgetOnRoot(uint64_t h, const char* name, const float off[3], int n, uint64_t params, bool* dimmed)
    {
        return AttachWidget(h, name, SID("root"), off, n, kAttachFade, params, dimmed);
    }

    uint64_t AttachChild(uint64_t instance, const char* rel)
    {
        if (!instance || !rel) return 0;
        uint64_t out = DC::Call<"gui2-build-widget-path">(instance, MEMORY::ALLOC_STRING(rel), 0,0,0,0,0,0,0);
        return out == ~0ULL ? 0 : out;
    }

    void SetAttachDimmed(uint64_t instance, bool dimmed)
    {
        if (!instance) return;
        DC::Call<"gui2-set-widget-alpha">(instance, dimmed ? 0.0f : 1.0f);   // death-ui fade seam
    }

} // namespace engine::widget
