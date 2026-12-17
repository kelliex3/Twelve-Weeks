// Native `highlight_hook`: hook character-highlight and apply the helpcall glow /
// teammate outline. The RVA and prologue live in the shared registries.

#include "engine/render/highlight.hpp"
#include "net/match/flow/match.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "net/match/downed/helpcall.hpp"
#include "net/match/player/net-player.hpp"
#include "log.hpp"

#include <safetyhook.hpp>

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::highlight {

    namespace {

        safetyhook::InlineHook g_hook;
        float g_cur[kMaxNetPlayers]{};   // outline smoothing (0.12/frame)
        bool  g_installed = false;

        bool IsTeammate(int slot)
        {
            const NetPlayer& p = NetPlayers::BySlot(slot);
            const NetPlayer* me = NetPlayers::Local();
            return p.active && !p.dead && p.team == (me ? me->team : -1);
        }

        bool TradeDead(int slot)
        {
            const NetPlayer& p = NetPlayers::BySlot(slot);
            return p.dead || p.dying;
        }

        void Hook(uint64_t h, float r, float g, float b, float a)
        {
            if (!AlwaysOutline() && h
                && net::match::Get().InLiveMatch()) {
                for (uint32_t slot = 0; slot < kMaxNetPlayers; ++slot) {
                    // NetPlayers stores no raw engine pointer; npcSid is the handle.
                    if (NetPlayers::BySlot(slot).npcSid != h)
                        continue;
                    if (TradeDead(slot)) {
                        a = 0.0f;
                        break;
                    }
                    if (IsTeammate(slot)) {
                        float want = 1.0f;   // hysteresis: outlined while downed
                        float& cur = g_cur[slot];
                        cur += (want - cur) * 0.12f;
                        if (cur < 0.02f)
                            cur = 0.0f;
                        a *= cur;
                        if (!NoMarkStyle())
                            a *= LevTintAlpha();   // the colour pass only tints
                        float hp = 0.0f;
                        bool hhelp = false;
                        if (net::helpcall::GlowOf(static_cast<uint8_t>(slot), hp, hhelp)) {
                            r = 1.0f;
                            g = hhelp ? 0.16f : 0.55f;
                            b = hhelp ? 0.08f : 0.10f;
                            a = 0.18f + 0.42f * hp;
                        }
                    }
                    break;
                }
            }
            g_hook.call_original<void>(h, r, g, b, a);
        }

    } // namespace

    void Install()
    {
        if (g_installed)
            return;
        uint8_t* const f = engine::exe::At(addresses::kCharacterHighlight);
        if (!engine::scan::Pinned(Patterns::CharacterHighlightPrologue,
                reinterpret_cast<uintptr_t>(f))) {
            TO1_LOG("highlight: prologue mismatch\n");
            return;
        }
        g_hook = safetyhook::create_inline(f, reinterpret_cast<void*>(&Hook));
        if (!g_hook) {
            TO1_LOG("highlight: inline hook failed\n");
            return;
        }
        g_installed = true;
        TO1_LOG("teammate outline: highlight hook installed\n");
    }

    void Reset() { std::memset(g_cur, 0, sizeof g_cur); }
    bool Installed() { return g_installed; }
    bool AlwaysOutline() { return engine::flag::Present("t2r-always-outline.txt"); }
    bool NoMarkStyle() { return engine::flag::Present("t2r-no-mark-style.txt"); }

    float LevTintAlpha()
    {
        static float v = kLevTintDefault;
        static uint64_t at = 0;
        const uint64_t now = ::engine::frame::Ms();
        if (at && now - at < 2000)
            return v;
        at = now;
        FILE* f = engine::exe_side::Open("t2r-lev-tint.txt", "r");
        if (!f) {
            v = kLevTintDefault;
            return v;
        }
        float x = kLevTintDefault;
        if (std::fscanf(f, "%f", &x) == 1 && x >= 0.0f && x <= 1.0f)
            v = x;
        std::fclose(f);
        return v;
    }

} // namespace engine::highlight
