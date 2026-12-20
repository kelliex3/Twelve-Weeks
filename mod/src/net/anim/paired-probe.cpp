// paired-probe.c side of the pair port: the placement audit (the victim-root
// log and its puppet probe) and the victim's power ragdoll.
//
// Part of the paired port (tools/ext/paired.c). Split from paired.cpp; the
// shared state is in paired.hpp / anim-internal.hpp.

#include "paired.hpp"
#include "net/anim/paired-internal.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/process.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/config/flag.hpp"
#include "net/match/player/net-player.hpp"
#include "net/protocol/features/psync.hpp"
#include <cstring>
#include <windows.h>

    namespace net::anim::paired {

float HalfPhase(int half) noexcept
    {
        const uint64_t ent = half ? g_ps.entVic : g_ps.entAtt;
        const uint64_t sid = half ? g_ps.vicSid : g_ps.attSid;
        if (!ent || !sid)
            return -1.0f;
        const DC::DcAnswer ans{ ANIMATION::GET_PHASE(ent, 2, sid) };
        if (!ans.Valid())
            return -1.0f;
        const float f = ans.F32();
        return std::isfinite(f) && f >= 0.0f && f <= 1.01f ? f : -1.0f;
    }

    void PowerRagdollTick() noexcept
    {
        if (g_ps.prOn) { ++g_ps.prN; return; }
        if (g_ps.prTried || !(g_ps.killS > 0.0f) || !g_ps.t0Ms)
            return;
        const double t = Ms() - g_ps.t0Ms;
        if (t < static_cast<double>(g_ps.killS) * 1000.0)
            return;
        // our own body: only from the moment it is kept dead
        if (g_ps.entVic == SID("player") && !net::anim::psync::KeepVictim())
            return;
        g_ps.prTried = 1;
        const uintptr_t chr = engine::object::ProcessOf(static_cast<StringId64>(g_ps.entVic));
        const uintptr_t gsetAt = engine::exe::GameModule() + engine::addresses::kRagdollSettings;
        if (!chr || !engine::ptr::Readable(gsetAt, sizeof(uint64_t)))
            return;
        uint64_t settings = engine::ptr::Load<uint64_t>(reinterpret_cast<const void*>(gsetAt));
        if (!settings) settings = SID("*follow-anim-ragdoll-control-settings*");
        using EnableFn = uint8_t(__fastcall*)(uint8_t*, uint8_t, uint64_t, float, uint8_t);
        const EnableFn fn = engine::exe::Function<EnableFn>(engine::addresses::kEnablePowerRagdoll);
        if (!fn)
            return;
        const uint8_t r = fn(reinterpret_cast<uint8_t*>(chr), 0, settings, 0.2f, 1);
        g_ps.prOn = r ? 1 : 0;
        g_ps.prN = 0;
    }

    void PupProbe(const char* tag) noexcept
    {
        const uint64_t ent = g_ps.entVic;
        if (!ent) return;
        const uintptr_t proc = engine::object::ProcessOf(static_cast<StringId64>(ent));
        const auto* pa = reinterpret_cast<const engine::types::ProcessAnim*>(proc);
        if (!pa || !engine::ptr::Readable(pa, sizeof *pa)) return;
        const engine::types::AnimControl* ac = pa->anim;
        if (!ac || !engine::ptr::Readable(ac, sizeof *ac)) return;
        const uint32_t cnt = ac->layerCount;
        if (!ac->layers || cnt > 64
            || !engine::ptr::Readable(ac->layers, sizeof(engine::types::AnimLayerEntry) * cnt))
            return;
        int k = 0;
        for (uint32_t i = 0; i < cnt && k < 48; ++i) {
            const engine::types::AnimLayerEntry& e = ac->layers[i];
            if (!e.layer || !engine::ptr::Readable(e.layer, sizeof(engine::types::AnimLayerBase)))
                continue;
            const auto* L = reinterpret_cast<const engine::types::AnimLayerBase*>(e.layer);
            ++k;
            float ph = -1.0f;
            uint64_t animSid = 0, state = 0;
            int n = 0;
            if (L->type == 1) {
                n = L->nSimple;
                if (L->inst && engine::ptr::Readable(L->inst, 0x80)) {
                    const uintptr_t ient = *reinterpret_cast<const uintptr_t*>(L->inst);
                    if (ient && engine::ptr::Readable(ient, 0x30)) {
                        animSid = *reinterpret_cast<const uint64_t*>(
                            reinterpret_cast<const uint8_t*>(L->inst) + 0x78);
                        using PhaseFn = float(__fastcall*)(void*);
                        if (const auto phf = engine::vtable::Function<PhaseFn>(
                                reinterpret_cast<const void*>(ient),
                                engine::vtable_slots::anim_instance::kPhase))
                            ph = phf(reinterpret_cast<void*>(L->inst));
                    }
                }
            } else if (L->type == 2) {
                n = L->nState;
                using StateFn = uint64_t*(__fastcall*)(void*, uint64_t*);
                if (const auto sf = engine::exe::Function<StateFn>(engine::addresses::kAnimStateOf))
                    sf(reinterpret_cast<void*>(const_cast<engine::types::AnimLayerBase*>(L)), &state);
            }
            TO1_LOG("psync probe %s:   L%-2d %016llx type %d w %.2f/%.2f/%.2f fade %.2f n %d clip %s ph %.3f state %016llx | raw +34 %.3f +40 %.3f +44 %.3f flags +3c %02x +3d %02x%s\n",
                tag, k - 1, static_cast<unsigned long long>(e.sid), L->type,
                static_cast<double>(L->fadeInSec), static_cast<double>(L->fadeOutSec),
                static_cast<double>(L->fadeCur), static_cast<double>(L->weightTarget), n,
                engine::sid::Name(animSid) ? engine::sid::Name(animSid) : "-",
                static_cast<double>(ph), static_cast<unsigned long long>(state),
                static_cast<double>(L->fadeCur), static_cast<double>(L->raw40),
                static_cast<double>(L->weightCur), L->f3c, L->flag3d,
                animSid && animSid == g_ps.vicSid ? "  <== the half" : "");
        }
        TO1_LOG("psync probe %s: %d layers on the puppet's anim control\n", tag, k);
    }

    void VicRootLog(double t, float ph) noexcept
    {
        const int b = static_cast<int>(t / 250.0);
        if (b == g_ps.rootBucket || t < 0.0
            || t > static_cast<double>(g_ps.vicDur) * 1000.0 + 300.0)
            return;
        g_ps.rootBucket = b;
        if (b == 1 || b == 6)
            PupProbe(b == 1 ? "250 ms" : "1500 ms");
        if (!g_ps.apOk || !g_ps.vicSid || !g_ps.entVic)
            return;
        float a8[8], c[8], w[8], bb[8];
        engine::anim::ApToLoc8(g_ps.ap, a8);
        if (!engine::anim::PsyncExpected(g_ps.entVic, g_ps.vicSid, ph, c))
            return;
        engine::anim::PsCompose(a8, c, w);
        if (!engine::object::EntityWorld(static_cast<StringId64>(g_ps.entVic), bb))
            return;
        TO1_LOG("victim root: u%08x t=%.0f ms ph=%.3f authored %.2f %.2f body %.2f %.2f off %.2f m\n",
            g_ps.uid, t, static_cast<double>(ph),
            static_cast<double>(w[0]), static_cast<double>(w[2]),
            static_cast<double>(bb[0]), static_cast<double>(bb[2]),
            static_cast<double>(::engine::math::HDistance(w, bb)));
    }

} // namespace net::anim::paired
