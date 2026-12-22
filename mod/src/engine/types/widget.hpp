#pragma once

#include <cstddef>
#include <cstdint>
#include "engine/types/process.hpp"

// The GUI2 widget object prefix the mod reads. The engine's widget is larger;
// these are the fields the mod touches, at the ext's offsets. Every reader
// validates the extent it needs before loading a field, so a game update that
// moves the layout fails closed instead of reading garbage.
//
// The icon scan range sits past this prefix: DpwTex probes the widget's pointer
// fields there for the first string that names an image (the item's icon).
namespace engine::types {

    // The icon scan: pointer fields starting at +0x3c0, one pointer apart,
    // running to +0x680 (the widget is at least this large).
    inline constexpr std::size_t kWidgetIconFirst = 0x3c0;
    inline constexpr std::size_t kWidgetIconSlots = 0x58;   // (0x680 - 0x3c0) / 8
    inline constexpr std::size_t kWidgetIconLast  = kWidgetIconFirst + kWidgetIconSlots * sizeof(std::uint64_t);
    // How many pointers one candidate field may hold.
    inline constexpr int         kWidgetIconArray = 4;

    // The widget's base prefix: the vtable pointer every widget starts with.
    struct WidgetBase : EngineObject {
        void* const* vtable;                            // +0x00
    };
    static_assert(sizeof(WidgetBase) == sizeof(std::uintptr_t));

    // gui2 widget vtable byte offset of the set-visible entry (net-gui2-hud).
    inline constexpr std::size_t kWidgetSetVisibleVtbl = 744;

    // +0x229 widget flags. Bit 4 is the only one the mod reads and it is the
    // HIDDEN bit (ext SetVisible at vt+0x2e8: `movzx eax, byte [rcx+0x229]`,
    // "already hidden" when bit 4 is set). The rest are engine-owned.
    union WidgetFlagBits {
        std::uint8_t raw;
        struct {
            std::uint8_t reserved0 : 4;
            std::uint8_t hidden    : 1;   // bit 4
            std::uint8_t reserved5 : 3;
        };
    };
    static_assert(sizeof(WidgetFlagBits) == 1);

    // +0x22d composite flags. Bit 6 (0x40) = the widget is in the composite grid.
    union WidgetCompositeBits {
        std::uint8_t raw;
        struct {
            std::uint8_t reserved0  : 6;
            std::uint8_t composited : 1;   // bit 6
            std::uint8_t reserved7  : 1;
        };
    };
    static_assert(sizeof(WidgetCompositeBits) == 1);

    struct WidgetView : WidgetBase {   // the vtable at +0 is the widget's
        std::uint8_t  reserved008[0x94 - sizeof(WidgetBase)];
        std::int32_t  generation;                       // +0x94: owner generation tag
        std::uint8_t  reserved098[0xc0 - 0x98];
        std::uint64_t path;                             // +0xc0: the widget's path handle
        std::uint8_t  reserved0C8[0x229 - 0xc8];
        WidgetFlagBits flags;                           // +0x229: bit 4 = visible
        std::uint8_t  reserved22a[0x22d - 0x22a];
        WidgetCompositeBits compositeFlags;             // +0x22d
        std::uint8_t  reserved22e[0x2c4 - 0x22e];
        std::uint8_t  compositeSlot;                    // +0x2c4
        std::uint8_t  reserved2c5[0x2d4 - 0x2c5];
        float         drawAlpha;                        // +0x2d4
        std::uint8_t  reserved2d8[0x3a0 - 0x2d8];
        std::uint32_t color;                            // +0x3a0: the RGBA colour word
        std::uint8_t  reserved3a4[0x3bc - 0x3a4];
        float         ownAlpha;                         // +0x3bc
        std::uint64_t icons[kWidgetIconSlots];          // +0x3c0 .. +0x680

        // The widget takes part in the GUI2 composite grid.
        bool Composited() const noexcept { return compositeFlags.composited != 0; }
    };
    static_assert(offsetof(WidgetView, generation) == 0x94);
    static_assert(offsetof(WidgetView, path) == 0xc0);
    static_assert(offsetof(WidgetView, flags) == 0x229);
    static_assert(offsetof(WidgetView, compositeFlags) == 0x22d);
    static_assert(offsetof(WidgetView, compositeSlot) == 0x2c4);
    static_assert(offsetof(WidgetView, drawAlpha) == 0x2d4);
    static_assert(offsetof(WidgetView, color) == 0x3a0);
    static_assert(offsetof(WidgetView, ownAlpha) == 0x3bc);
    static_assert(offsetof(WidgetView, icons) == kWidgetIconFirst);
    static_assert(sizeof(WidgetView) == kWidgetIconLast);

    // One Menu2 data-source selector item (net-gui2-menu's box): the option SID
    // and the two tag words the selector reads back.
    struct DsOptionBox : EngineObject {
        StringId64 option;   // +0x00
        std::uint32_t tag;   // +0x08
        std::uint32_t kind;  // +0x0c
    };
    static_assert(sizeof(DsOptionBox) == 0x10);

    // ---- the engine's loading screen (match-flow-loading.cpp) -------------------------
    // The singleton holds one widget slot and a generation tag; the slot points
    // at the widget, which carries the same generation and the root path the
    // loading page's children hang under.
    struct LoadingScreenSlot : EngineObject {
        std::uint8_t reserved00[8];
        WidgetView*  widget;          // +0x08
    };
    static_assert(offsetof(LoadingScreenSlot, widget) == 0x08);

    struct LoadingScreen : EngineObject {
        std::uint8_t        reserved00[0x28];
        LoadingScreenSlot* slot;       // +0x28
        std::int32_t        generation; // +0x30
    };
    static_assert(offsetof(LoadingScreen, slot) == 0x28);
    static_assert(offsetof(LoadingScreen, generation) == 0x30);

    // The hover byte sits INSIDE the icon scan range, so it is an overlay view.
    struct WidgetHover : EngineObject {
        std::uint8_t reserved000[0x410];
        std::uint8_t hovered;                           // +0x410: nonzero = under the cursor
    };
    static_assert(offsetof(WidgetHover, hovered) == 0x410);

    inline bool WidgetHovered(const WidgetView* w) noexcept
    {
        return w && reinterpret_cast<const WidgetHover*>(w)->hovered != 0;
    }


    // The transform of a GUI2 widget: the pivot at +0x20 and the scale at
    // +0x30 (the first two components are x / y).
    struct WidgetTransform : EngineObject {
        std::uint8_t reserved000[0x20];
        float        pivot[2];      // +0x20
        std::uint8_t reserved028[0x30 - 0x28];
        float        scale[4];      // +0x30
        std::uint8_t reserved040[0x60 - 0x40];
    };
    static_assert(offsetof(WidgetTransform, pivot) == 0x20);
    static_assert(offsetof(WidgetTransform, scale) == 0x30);

} // namespace engine::types
