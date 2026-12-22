// melee-hit-react-native.cpp - the engine-facing half of the hit reaction's
// weapon hold (ext mhr_wp_pup_begin / mhr_wp_hold / mhr_wp_end in
// tools/ext/melee_hitreact.c).
//
// During a puppet's generic reaction its weapon-partial / melee-partial layers
// are faded to 1 %, so the reaction clip's own arms show instead of the
// weapon-hold pose. The fade is restored when the reaction ends.
//
// OPT-IN (t2r-hr-weapon-hold.txt): the ext marks the direct fade write on a
// simple layer as NOT proven in game, so it never runs by default.

#include "engine/core/math.hpp"
#include "net/protocol/features/melee-hit-react.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "net/audio/vox/vox-effort.hpp"
#include "sid/sid-name.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/types/anim-layer.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdint>

namespace gameplay::melee_hit_react {

    namespace {

        namespace et = engine::types;

        // the ext's layer names, checked against its raw constants at build time
        inline constexpr uint64_t kWpSids[2] = { SID("weapon-partial"), SID("melee-partial") };
        static_assert(kWpSids[0] == 0x076add18493720b5ULL, "weapon-partial layer name");
        static_assert(kWpSids[1] == 0x09da0551daebb873ULL, "melee-partial layer name");

        constexpr float kWpFadeS = 0.10f;   // MHR_WP_FADE_S
        constexpr float kWpBackS = 0.25f;   // MHR_WP_BACK_S
        constexpr float kWpHold  = 0.01f;   // the held weight

        struct WpHold {
            bool     on = false;
            uint64_t ent = 0, until = 0;
            uint8_t* ly[2] = {};
            float    w[2] = {};
        };
        WpHold g_wp[kMaxPeers];

        bool OptIn() { return engine::flag::Present("t2r-hr-weapon-hold.txt"); }

        uint8_t* ObjOf(uint64_t ent)
        {
            if (!ent || ent == ~uint64_t{ 0 })
                return nullptr;
            return reinterpret_cast<uint8_t*>(engine::object::ProcessOf(static_cast<StringId64>(ent)));
        }

        // ext mhr_wp_scan: a layer of any class by its name in the anim control's
        // layer table (simple / state layers only).
        uint8_t* LayerOf(uint8_t* obj, uint64_t sid)
        {
            if (!obj || !engine::ptr::Readable(obj + offsetof(et::ProcessAnim, anim), sizeof(void*) ))
                return nullptr;
            const auto* pa = reinterpret_cast<const et::ProcessAnim*>(obj);
            const et::AnimControl* anim = pa->anim;
            if (!anim || !engine::ptr::Readable(anim, sizeof *anim))
                return nullptr;
            const uint32_t cnt = anim->layerCount;
            const et::AnimLayerEntry* tbl = anim->layers;
            if (!cnt || cnt >= 256 || !tbl
                || !engine::ptr::Readable(tbl, sizeof(*tbl) * static_cast<std::size_t>(cnt)))
                return nullptr;
            for (uint32_t i = 0; i < cnt; ++i) {
                const et::AnimLayerEntry& e = tbl[i];
                if (!e.inUse || e.sid != sid)
                    continue;
                auto* ly = reinterpret_cast<et::AnimLayerBase*>(e.layer);
                if (!ly || !engine::ptr::Writable(reinterpret_cast<uintptr_t>(ly), sizeof *ly))
                    return nullptr;
                const int ty = ly->type;
                return ty == 1 || ty == 2 ? reinterpret_cast<uint8_t*>(ly) : nullptr;
            }
            return nullptr;
        }

        // ext mhr_wp_fade: start a weight fade to `to` over `secs`.
        void WpFade(uint8_t* ly, float to, float secs)
        {
            auto* b = reinterpret_cast<et::AnimLayerBase*>(ly);
            b->fadeCur = b->weightCur;
            b->fadeOutSec = secs;
            b->fadeInSec = secs;
            b->weightTarget = to;
        }

    } // namespace

    // ext mhr_wp_pup_begin: hold the puppet's weapon layers while its reaction runs.
    void WpPupBegin(uint8_t slot, uint64_t ent, uint64_t keepMs) noexcept
    {
        if (slot >= kMaxPeers || !ent || !OptIn())
            return;
        WpHold& h = g_wp[slot];
        const uint64_t now = engine::frame::Ms();
        if (h.on && h.ent == ent) {   // the next blow's reaction: still released
            h.until = now + keepMs;
            return;
        }
        uint8_t* obj = ObjOf(ent);
        h = WpHold{};
        int n = 0;
        for (int i = 0; i < 2; ++i) {
            uint8_t* ly = LayerOf(obj, kWpSids[i]);
            if (!ly)
                continue;
            const auto* b = reinterpret_cast<const et::AnimLayerBase*>(ly);
            if (b->flag3d || !::engine::math::IsFinite(b->weightTarget) || !::engine::math::IsFinite(b->weightCur))
                continue;
            const float was = b->weightTarget;
            if (!(was > 0.02f))
                continue;
            h.ly[i] = ly;
            h.w[i] = was > 1.0f ? 1.0f : was;
            WpFade(ly, kWpHold, kWpFadeS);
            ++n;
        }
        h.on = n > 0;
        h.ent = ent;
        h.until = now + keepMs;
        TO1_LOG("hitreact: puppet slot %u weapon hold for its reaction - %d layer(s) fade to 1%% over %.2f s (targets before %.2f / %.2f)",
            slot, n, static_cast<double>(kWpFadeS), static_cast<double>(h.w[0]), static_cast<double>(h.w[1]));
    }

    uint64_t MhrAnimate(uint64_t ent, uint64_t sid, float phase, float blend) noexcept
    {
        if (!ent || ent == ~uint64_t{ 0 } || !sid || sid == ~uint64_t{ 0 })
            return ~uint64_t{ 0 };
        return engine::anim::AnimateFromSid(static_cast<StringId64>(ent),
            static_cast<StringId64>(sid), blend, phase);
    }

    uint64_t MhrExitMsOf(uint64_t sid, uint32_t cutMs) noexcept
    {
        const char* n = sid ? engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
        const uint64_t durMs = n
            ? static_cast<uint64_t>(engine::anim::Len(SID("player"), n) * 1000.0f) : 0;
        return ExitMsOf(durMs, static_cast<uint16_t>(cutMs > 0xffff ? 0xffff : cutMs));
    }

    void MhrPunchAt(uint64_t ent, int strength, const char* tag) noexcept
    {
        // The ext plays ripped PCM punch waves; without them, the effort line.
        if (!ent || ent == ~uint64_t{ 0 } || !tag)
            return;
        const char* vox = strength >= 2 ? "vox-eff-gen-fight-give-wpn-med"
                                        : "vox-eff-gen-fight-give-med";
        net::audio::effort::SayEffort(ent, vox, net::audio::effort::core::Kind::kGive);
    }

    bool MhrRunning() noexcept
    {
        return ReactionActive();
    }

    // ext mhr_wp_hold / mhr_wp_end: keep the layers down, then fade them back.
    void WpTick(uint64_t nowMs) noexcept
    {
        for (int s = 0; s < kMaxPeers; ++s) {
            WpHold& h = g_wp[s];
            if (!h.on)
                continue;
            uint8_t* obj = ObjOf(h.ent);
            if (nowMs < h.until) {
                // the engine raised the layer again (a weapon state change): faded again
                for (int i = 0; i < 2; ++i) {
                    if (!h.ly[i])
                        continue;
                    uint8_t* ly = LayerOf(obj, kWpSids[i]);
                    if (!ly || ly != h.ly[i] || reinterpret_cast<const et::AnimLayerBase*>(ly)->flag3d) {
                        h.ly[i] = nullptr;
                        continue;
                    }
                    if (reinterpret_cast<const et::AnimLayerBase*>(ly)->weightTarget > 0.02f)
                        WpFade(ly, kWpHold, kWpFadeS);
                }
                continue;
            }
            // reaction over: only the same, still live layer that still sits at our 1 %
            int n = 0;
            for (int i = 0; i < 2; ++i) {
                uint8_t* ly = h.ly[i] ? LayerOf(obj, kWpSids[i]) : nullptr;
                if (ly && ly == h.ly[i] && !reinterpret_cast<const et::AnimLayerBase*>(ly)->flag3d
                    && reinterpret_cast<const et::AnimLayerBase*>(ly)->weightTarget < 0.02f) {
                    WpFade(ly, h.w[i], kWpBackS);
                    ++n;
                }
                h.ly[i] = nullptr;
            }
            h.on = false;
            TO1_LOG("hitreact: puppet slot %d weapon hold back - %d layer(s) fade in over %.2f s",
                s, n, static_cast<double>(kWpBackS));
        }
    }

} // namespace gameplay::melee_hit_react
