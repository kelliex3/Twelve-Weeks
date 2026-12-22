#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>

// The engine-object hierarchy: every typed view in engine/types is a view of
// one engine object, and this file is the UObject-style class tree over them.
//
// The views do NOT inherit from a common base. Binary views of engine objects
// must stay standard-layout (see process.hpp: inheritance makes offsetof
// conditionally supported and lets a base-layout change silently shift every
// derived offset), so the parent relationship is recorded as DATA here and each
// view keeps its own static_assert-pinned layout.
//
// ObjectKind evidence: Twelve-Weeks-Main has no object-kind registry of its
// own, so the kinds here are the engine class names the ext itself uses
// (Process, Player, Character, Widget, Pad, Dc, the ragdoll / pathfind /
// stealth components). They are documentation of the view's parent, not a
// binary field.
//
// One object, many views: a class in the tree may be modelled by several
// structs at different offset ranges (alternatives, never composed) - e.g.
// Player and its stealth-controller chain.
namespace engine::types {

    // The parent: every engine-object view IS an EngineObjectView. There is no
    // runtime base class (binary views must not inherit - see process.hpp), so
    // the parent is expressed as a concept each view is checked against:
    // a standard-layout, trivially copyable, trivially destructible view of
    // engine bytes.
    template <typename T>
    concept EngineObjectView = std::is_standard_layout_v<T>
        && std::is_trivially_copyable_v<T>
        && std::is_trivially_destructible_v<T>;

    enum class ObjectKind : std::uint8_t {
        Unknown = 0,
        Process,     // the base process prefix every engine object starts with
        Player,      // the Player body
        Character,   // the character interface
        Widget,      // GUI2 widgets
        Pad,         // the input joypad
        Dc,          // the DC script interpreter
        Ragdoll,     // the ragdoll handoff components
        Pathfind,    // the nav request-handle manager
        Stealth,     // the prone / stealth controller chain
    };

    // One view in the tree: its name, the object class it models, and the class
    // it hangs under (nullptr = a root of its own).
    struct ViewInfo {
        const char* name;
        ObjectKind  kind;
        const char* parent;
    };

    // The registry. Every struct in engine/types that models an engine object
    // is listed here once; the tests check that names are unique.
    inline constexpr ViewInfo kViews[] = {
        { "Process",                  ObjectKind::Process,   nullptr },
        { "Player",                   ObjectKind::Player,    "Process" },
        { "PlayerStealthController",  ObjectKind::Stealth,   "Player" },
        { "StealthHandle",            ObjectKind::Stealth,   "PlayerStealthController" },
        { "StealthHandleSlot",        ObjectKind::Stealth,   "StealthHandle" },
        { "CproneSubsystem",          ObjectKind::Stealth,   "StealthHandleSlot" },
        { "BackpackAnimCtrl",         ObjectKind::Character, "Process" },
        { "BackpackPropProcess",      ObjectKind::Character, "Process" },
        { "AimController",            ObjectKind::Character, "Player" },
        { "IkController",             ObjectKind::Character, "Player" },
        { "HealthController",         ObjectKind::Character, "Player" },
        { "Pad",                      ObjectKind::Pad,       nullptr },
        { "IcamManager",              ObjectKind::Character, "Player" },
        { "IcamSlot",                 ObjectKind::Character, "IcamManager" },
        { "PadCommandEntry",          ObjectKind::Pad,       "Pad" },
        { "WidgetTransform",          ObjectKind::Widget,    nullptr },
        { "Character",                ObjectKind::Character, nullptr },
        { "EffectControl",            ObjectKind::Character, "Character" },
        { "WidgetBase",               ObjectKind::Widget,    nullptr },
        { "AnimCmdWriter",            ObjectKind::Character, "Process" },
        { "AnimLookupBuffer",         ObjectKind::Character, "Process" },
        { "EventTarget",              ObjectKind::Character, "Process" },
        { "ProcessRef",               ObjectKind::Process,   "Process" },
        { "VspInfo",                  ObjectKind::Character, "Process" },
        { "Subtitles",                ObjectKind::Widget,    nullptr },
        { "SubtitleQueue",            ObjectKind::Widget,    "Subtitles" },
        { "SubtitleSlot",             ObjectKind::Widget,    "SubtitleQueue" },
        { "SubtitleShowEntry",        ObjectKind::Widget,    "SubtitleQueue" },
        { "DcValue",                  ObjectKind::Dc,        nullptr },
        { "DcAnswer",                 ObjectKind::Dc,        nullptr },
        { "NpcRagdoll",               ObjectKind::Ragdoll,   "Process" },
        { "RagdollComposite",         ObjectKind::Ragdoll,   "NpcRagdoll" },
        { "RagdollCtrl",              ObjectKind::Ragdoll,   "RagdollComposite" },
        { "PathfindManager",          ObjectKind::Pathfind,  nullptr },
        { "PathfindRequest",          ObjectKind::Pathfind,  "PathfindManager" },
        { "NpcPathfind",              ObjectKind::Pathfind,  "Process" },
    };

    inline constexpr std::size_t kViewCount = sizeof kViews / sizeof *kViews;

    // The parent of `name` (nullptr when it is a root or unknown).
    inline constexpr const char* ParentOf(const char* name) noexcept
    {
        for (const ViewInfo& v : kViews)
            if (v.name == name)
                return v.parent;
        return nullptr;
    }

} // namespace engine::types
