// ported from tools/ext/t2r-ext.c (G2Ok / G2Find / G2Name) and death_ui.c's
// HUD-under-black child walk. READ/WRITE against engine-owned GUI2 widgets.
//
// The pinned function prologues are `Patterns::Gui2*` entries verified at their
// `addresses::kGui2*` RVAs; the widget layout is a typed view.

#include "engine/script/ui/gui2-low.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/types/widget.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/vtable.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>

namespace engine::gui2_low {

    using types::WidgetView;

    namespace {

        constexpr int kGui2SystemId = 23;   // the system the script wrapper resolves paths through


        // The vtable slot of the engine-side widget name function.
        constexpr std::size_t kVtName = 5 * sizeof(uintptr_t);

        // Each pinned entry point and the pattern its prologue must match.
        struct Pinned {
            const Patterns::Pattern* pat;
            uintptr_t rva;
        };
        constexpr Pinned kPinned[] = {
            { &Patterns::Gui2GetSystem, addresses::kGui2GetSystem },
            { &Patterns::Gui2Find,      addresses::kGui2Find },
            { &Patterns::Gui2Walk,      addresses::kGui2Child },
            { &Patterns::Gui2Walk,      addresses::kGui2Sibling },
            { &Patterns::Gui2SetAlpha,  addresses::kGui2SetAlpha },
        };

        int g_ok = -1;

    } // namespace

    bool Available()
    {
        if (g_ok < 0) {
            const uintptr_t base = engine::exe::GameModule();
            g_ok = 1;
            for (const Pinned& p : kPinned)
                if (!engine::scan::Pinned(*p.pat, base + p.rva)) {
                    g_ok = 0;
                    break;
                }
        }
        return g_ok != 0;
    }

    uintptr_t Widget(uint64_t path)
    {
        if (!Available() || !path)
            return 0;
        using SystemFn = uintptr_t(__fastcall*)(int);
        using FindFn = uintptr_t(__fastcall*)(uintptr_t, uint64_t);
        const uintptr_t sys = engine::exe::Function<SystemFn>(addresses::kGui2GetSystem)(kGui2SystemId);
        if (!sys)
            return 0;
        const uintptr_t w = engine::exe::Function<FindFn>(addresses::kGui2Find)(sys, path);
        return engine::ptr::Writable(w, sizeof(WidgetView)) ? w : 0;
    }

    const char* Name(uintptr_t widget)
    {
        using NameFn = const char*(__fastcall*)(uintptr_t);
        const NameFn fn = engine::vtable::Function<NameFn>(
            reinterpret_cast<void*>(widget), kVtName);
        if (!fn)
            return "?";
        const char* n = fn(widget);
        return n && engine::ptr::Readable(n, 1) ? n : "?";
    }

    namespace {
        // The GUI2 system prefix the composite grid fields live in (ext sys +
        // 0x1E1B4C). Only the dimension is modelled.
        constexpr std::size_t kCompositeGridDimOff = 0x1E1B4C;
        struct Gui2System {
            std::uint8_t reserved000[kCompositeGridDimOff];
            std::uint8_t compositeGridDim;   // +0x1E1B4C
        };
        static_assert(offsetof(Gui2System, compositeGridDim) == kCompositeGridDimOff);
    } // namespace

    int CompositeGridDim()
    {
        if (!Available())
            return 0;
        using SystemFn = uintptr_t(__fastcall*)(int);
        const uintptr_t sys =
            engine::exe::Function<SystemFn>(addresses::kGui2GetSystem)(kGui2SystemId);
        const auto* s = reinterpret_cast<const Gui2System*>(sys);
        if (!s || !engine::ptr::Readable(&s->compositeGridDim, sizeof s->compositeGridDim))
            return 0;
        return s->compositeGridDim;
    }

    float Alpha(uintptr_t widget)
    {
        const auto* w = reinterpret_cast<const WidgetView*>(widget);
        return engine::ptr::Readable(&w->ownAlpha) ? w->ownAlpha : 0.0f;
    }

    void SetAlpha(uintptr_t widget, float alpha)
    {
        if (!Available() || !widget)
            return;
        using SetAlphaFn = void(__fastcall*)(uintptr_t, float);
        engine::exe::Function<SetAlphaFn>(addresses::kGui2SetAlpha)(widget, alpha);
    }

    void FirstChild(uint64_t parentPath, uint64_t* out)
    {
        if (!out)
            return;
        *out = 0;
        if (!Available())
            return;
        using WalkFn = void(__fastcall*)(uint64_t*, uint64_t);
        engine::exe::Function<WalkFn>(addresses::kGui2Child)(out, parentPath);
    }

    void NextSibling(uint64_t path, uint64_t* out)
    {
        if (!out)
            return;
        *out = 0;
        if (!Available())
            return;
        using WalkFn = void(__fastcall*)(uint64_t*, uint64_t);
        engine::exe::Function<WalkFn>(addresses::kGui2Sibling)(out, path);
    }

    uint64_t LegacyHandle(uintptr_t imageVa)
    {
        const uintptr_t rva = imageVa >= engine::exe::kPreferredImageBase
            ? imageVa - engine::exe::kPreferredImageBase : imageVa;
        return engine::ptr::Load<uint64_t>(
            reinterpret_cast<const void*>(engine::exe::GameModule() + rva));
    }

    void Reset()
    {
        g_ok = -1;
    }

} // namespace engine::gui2_low
