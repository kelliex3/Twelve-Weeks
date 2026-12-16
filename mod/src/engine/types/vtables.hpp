#pragma once

#include <cstddef>

// Named vtable slots, as byte offsets (the engine's own code and the ext name
// them that way). Use them with engine::vtable::Slot / Function, so no call
// site does `vt[offset / 8]` itself. This header is the SDK's vtable map: add a
// slot here once, and every consumer shares the name.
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

} // namespace engine::vtable_slots
