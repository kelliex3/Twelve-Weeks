#pragma once

#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>

// Typed views of the engine objects the mod reads through a raw pointer.
//
// They are *views*: each struct models exactly the byte range the mod relies
// on and stops there (sizeof is the modelled prefix, not the engine's real
// object size). Every field carries its offset and a static_assert pins it, so
// a wrong layout fails the build instead of corrupting a read at runtime.
//
// Several views can describe the SAME engine object at different offsets
// (Process, Player, BackpackPropProcess, PropProcess, SfxParams, CharacterView).
// They are alternatives, never composed: the fields interleave (e.g. id at
// +0x94 is inside Process's modelled prefix), so pick the view that covers the
// range you read.
//
// And they must not INHERIT from each other either. Inheritance of binary views
// makes offsetof conditionally supported (the derived type is no longer
// standard-layout) and lets a base-layout change silently shift every derived
// offset. Player below composes Process as its first member instead: identical
// layout, standard-layout offsets, and every field is static_assert-pinned.
//
// Consumers must validate a pointer with engine::ptr::Readable() before
// dereferencing; these types do no validation themselves.
//
// Layout source: tools/ext/t2r-ext.c (draw control / mesh instance / render
// mesh walks in visdiag.c, armor_rig.c, backpack.c) against tlou-ii.exe
// 1.6.10721. Re-derive before trusting on another build.

// ---- named vtable slots --------------------------------------------------------------
// The SDK's vtable map lives with the object views it describes (Unreal-style: the
// object and its slots in one header). Add a slot here once; every consumer shares
// the name through engine::vtable::Slot / Function.
namespace engine::vtable_slots {

    // The Player / Character interface.
    namespace character {
        inline constexpr std::size_t kLook            = 0x390;  // look-sid getter
        inline constexpr std::size_t kEffectInfoBuilder = 0x508; // the character's effect-info builder
        inline constexpr std::size_t kGetJointModifiers = 0x540; // the joint-modifier container getter
        inline constexpr std::size_t kPropSet         = 0x620;  // prop-set table getter
        inline constexpr std::size_t kVoxController     = 0x648; // the body's VoxController getter
        inline constexpr std::size_t kUsesAmmo        = 0xBF8;  // uses-ammo? vfunc
        inline constexpr std::size_t kHeldWeapon      = 0xD38;  // held-weapon getter
        inline constexpr std::size_t kMeleeAction     = 0xE90;  // the melee-action getter
    }

    // A joint modifier (the grip gate re-seeds the weapon modifier's weight).
    namespace modifier {
        inline constexpr std::size_t kUpdate = 0x98;   // the modifier's Update slot
    }

    // The EffectControl (the object a character's effect events go through).
    namespace effect_control {
        inline constexpr std::size_t kFireEffect = 0x48;
    }

    // An animation instance (the layer's playing clip).
    namespace anim_instance {
        inline constexpr std::size_t kPhase = 0x28;   // phase getter
    }

    // The VoxController slots the lipsync owner swaps.
    namespace lipsync {
        inline constexpr std::size_t kArt  = 0xf0;   // the articulation blend
        inline constexpr std::size_t kTalk = 0x140;  // the talk blend
    }

    // The TAB backpack anim controller.
    namespace backpack {
        inline constexpr std::size_t kEnter = 0xb8;
        inline constexpr std::size_t kLeave = 0xc0;
    }

    // The player stealth controller (GoProne).
    namespace stealth {
        inline constexpr std::size_t kGoProne = 0x1f0;
    }

    // The death-action controller vtable (Install checks its Start slot).
    namespace death_comp {
        inline constexpr std::size_t kStart = 0x28;
        inline constexpr std::size_t kRagdollStart = 0x38;
    }

} // namespace engine::vtable_slots

// The views are split by domain; this header keeps every existing include
// ("engine/types/process.hpp") working and fixes the declaration order.
#include "engine/types/process/common.hpp"
#include "engine/types/process/draw.hpp"
#include "engine/types/process/objects.hpp"
#include "engine/types/process/core.hpp"
#include "engine/types/process/npc.hpp"
#include "engine/types/process/player.hpp"
#include "engine/types/process/input.hpp"
#include "engine/types/process/stealth.hpp"
#include "engine/types/process/combat.hpp"
#include "engine/types/process/guards.hpp"
