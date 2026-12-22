#pragma once

#include "engine/core/vtable.hpp"
#include "engine/types/process.hpp"

#include <cstddef>
#include <cstdint>
#include <utility>

// The next-generation typed vtable model -- NOT WIRED YET.
//
// Today engine/core/vtable.hpp resolves one slot at a time by byte offset:
//     vtable::Function<Fn>(object, 0xBF8)
// That is correct but anonymous: the offset and signature live at the call
// site, so the same slot is re-declared (and can disagree) everywhere.
//
// This model makes a SPARSE INTERFACE a type:
//   - Slot<Offset, Fn> names one verified entry: its byte offset + signature;
//   - an Interface lists only the slots we actually know (no 383-slot facade,
//     unknown gaps are simply not listed);
//   - Resolve() validates the slot exactly as vtable::Function does.
//
// Lives with the object views it describes; engine/core/vtable.hpp remains
// the one in use until each interface is verified against the shipped exe.

namespace engine::types::interfaces {

    // One vtable entry: byte offset + exact signature.
    template <std::size_t Offset, typename Fn>
    struct Slot {
        static constexpr std::size_t offset = Offset;
        using fn = Fn;
        static_assert(std::is_pointer_v<Fn>, "a vtable slot is a function pointer");
    };

    // Resolve a slot on an object (nullptr when unreadable / not executable).
    template <typename S>
    typename S::fn Resolve(const void* object) noexcept
    {
        return engine::vtable::Function<typename S::fn>(object, S::offset);
    }

    // A sparse interface description: the slots we have verified, nothing else.
    // Example:
    //     struct Character : Interface<Character>, EngineObject {
    //         using GetLook    = Slot<0x390, std::uint64_t (*)(void*)>;
    //         using GetPropSet = Slot<0x620, std::uint8_t* (*)(void*)>;
    //     };
    template <typename Derived>
    struct Interface {
        using type = Derived;
    };

    // The engine classes modelled so far (mirrors vtable_slots::character).
    // Every offset is cross-checked in Twelve-Weeks-Main: 0x390 / 0x508 / 0x620
    // / 0x648 / 0xBF8 / 0xD38 in t2r-ext.c + lipsync.c + clipfx.c, 0x540 in
    // anim-fx.cpp, and 0xE90 in t2r-ext.c (stop-melee-action's melee-action vfunc).
    struct Character : Interface<Character>, EngineObject {
        using GetLook      = Slot<0x390, std::uint64_t (*)(void*)>;
        using BuildInfo    = Slot<0x508, void (*)(void*, void*, void*)>;
        using GetJointMods = Slot<0x540, void* (*)(void*)>;
        using GetPropSet   = Slot<0x620, std::uint8_t* (*)(void*)>;
        using UsesAmmo     = Slot<0xBF8, int (*)(void*)>;
        using HeldWeapon   = Slot<0xD38, std::uint64_t (*)(void*)>;
        using MeleeAction  = Slot<0xE90, std::uintptr_t (*)(void*)>;
    };

    struct EffectControl : Interface<EffectControl>, EngineObject {
        using FireEffect = Slot<0x48, void* (*)(void*, void*, void*)>;
    };

    struct BackpackAnimCtrl : Interface<BackpackAnimCtrl>, EngineObject {
        using Enter = Slot<0xb8, void (*)(void*, std::uint64_t, std::uint64_t)>;
        using Leave = Slot<0xc0, void (*)(void*, std::uint64_t)>;
    };

} // namespace engine::types::interfaces
