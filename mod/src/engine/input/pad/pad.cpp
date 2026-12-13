// ported from tools/ext/padinject.c (the whole virtual-pad path, not just its activity stamp)

#include <winsock2.h>       // keep before windows.h (pulled in by engine/memory.hpp et al.)

#include "engine/input/pad/pad.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/input/pad/pad-act.hpp"
#include "engine/input/pad/pad-activity.hpp"
#include "engine/input/pad/pad-commands.hpp"
#include "engine/input/pad/pad-apply.hpp"
#include "engine/input/pad/pad-hooks.hpp"
#include "engine/input/pad/pad-internal.hpp"
#include "engine/input/pad/pad-nofocus.hpp"
#include "engine/input/pad/pad-raw.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "sid/sid.hpp"

#include <windows.h>
#include <safetyhook.hpp>

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace engine::pad {

    std::atomic<void*>    g_primaryJoypad{ nullptr };
    std::atomic<uint64_t> g_primaryJoypadMs{ 0 };
    SafetyHookInline      g_steamHook;        // optional Steam Input command reader
    std::atomic<bool>     g_steamHooked{ false };

    namespace {


        std::atomic<int>      g_state{ 0 };       // 0 untried, 1 installed, -1 failed
        uint8_t*              g_exe = nullptr;
        uint8_t*              g_updateFn = nullptr;
        uint8_t*              g_readerFn = nullptr;

        std::vector<safetyhook::MidHook> g_updateHooks;
        std::vector<safetyhook::MidHook> g_readerHooks;
        std::vector<safetyhook::MidHook> g_readerReturnHooks;


        std::atomic<uint64_t> g_lastTickFrame{ 0 };
        std::atomic<uint64_t> g_lastHeartbeatMs{ 0 };
        std::atomic<uint32_t> g_lastHeartbeatCount{ 0 };



        bool IsExecutablePtr(const void* p)
        {
            return engine::ptr::Executable(reinterpret_cast<uintptr_t>(p));
        }

    }

    bool Install()
    {
        if (g_state.load(std::memory_order_relaxed))
            return g_state.load(std::memory_order_relaxed) == 1;
        g_state.store(-1, std::memory_order_relaxed);

        if (!engine::flag::Absent("t2r-no-pad-inject.txt")) {
            TO1_LOG("[padinj] off (t2r-no-pad-inject.txt) - no virtual pad\n");
            return false;
        }

        g_exe = engine::exe::Bytes();
        if (!g_exe)
            return false;

        // Prefer the pinned RVA when its prologue still matches (exactly the ext's
        // version check), then fall back to a whole-image prologue scan.
        auto resolve = [](uint32_t rva, const Patterns::Pattern& pat) -> uint8_t* {
            uint8_t* pinned = g_exe + rva;
            Utility::memory::Pattern p(pat);
            if (IsExecutablePtr(pinned) && engine::ptr::Readable(pinned, pat.size)
                && p.find(pinned, pat.size) == pinned)
                return pinned;
            return p.find(reinterpret_cast<HMODULE>(g_exe));
        };
        g_updateFn = resolve(addresses::kPadUpdate, Patterns::Joypad_Update);
        g_readerFn = resolve(addresses::kPadReader, Patterns::Joypad_CommandReader);
        if (!g_updateFn || !g_readerFn || !IsExecutablePtr(g_updateFn) ||
            !IsExecutablePtr(g_readerFn)) {
            TO1_LOG("[padinj] Joypad::Update / command reader prologue not found - virtual pad off\n");
            return false;
        }

        commands::WatchDefaults();

        // Optional Steam Input command path. The ext patch had its own near thunk plus
        // a single pinned call site; the mod already has a generic inline detour, so
        // hooking the verified function entry is enough and needs no fixed-VA patch.
        uint8_t* steam = g_exe + addresses::kPadSteam;
        Utility::memory::Pattern steamPat(Patterns::SteamInputCommandReader);
        if (IsExecutablePtr(steam)
            && engine::ptr::Readable(steam, Patterns::SteamInputCommandReader.size)
            && steamPat.find(steam, Patterns::SteamInputCommandReader.size) == steam) {
            g_steamHook = safetyhook::create_inline(steam,
                reinterpret_cast<void*>(&hooks::SteamCommand));
            g_steamHooked.store(static_cast<bool>(g_steamHook), std::memory_order_relaxed);
            TO1_LOG("[padinj] Steam Input command reader (exe+0x%X) %s\n",
                addresses::kPadSteam, g_steamHooked.load(std::memory_order_relaxed)
                    ? "hooked" : "inline hook failed - answer flips unavailable");
        } else {
            TO1_LOG("[padinj] Steam Input command reader prologue differs - answer flips unavailable\n");
        }

        const auto updateSites = engine::scan::CallSites(g_updateFn);
        const auto readerSites = engine::scan::CallSites(g_readerFn);
        TO1_LOG("[padinj] %s at %p, %zu call sites; reader at %p, %zu call sites\n",
            "Joypad::Update", static_cast<void*>(g_updateFn), updateSites.size(),
            static_cast<void*>(g_readerFn), readerSites.size());

        if (updateSites.size() < 5 || readerSites.empty()) {
            TO1_LOG("[padinj] not enough call sites (need 5 update + 1 reader) - virtual pad off\n");
            return false;
        }

        int readerHooks = 0;
        for (uint8_t* site : readerSites) {
            auto hook = safetyhook::create_mid(site, hooks::ReaderCall);
            if (!hook) {
                TO1_LOG("[padinj] reader call-site hook failed at %p\n", static_cast<void*>(site));
                continue;
            }
            g_readerHooks.push_back(std::move(hook));
            ++readerHooks;

            auto ret = safetyhook::create_mid(site + 5, hooks::ReaderReturn);
            if (ret)
                g_readerReturnHooks.push_back(std::move(ret));
        }

        int updateHooks = 0;
        for (uint8_t* site : updateSites) {
            auto hook = safetyhook::create_mid(site, hooks::UpdateCall);
            if (!hook) {
                TO1_LOG("[padinj] Joypad::Update call-site hook failed at %p\n", static_cast<void*>(site));
                continue;
            }
            g_updateHooks.push_back(std::move(hook));
            ++updateHooks;
        }

        if (updateHooks < 5 || readerHooks < 1) {
            TO1_LOG("[padinj] incomplete install (%d/%zu update, %d/%zu reader) - virtual pad off\n",
                updateHooks, updateSites.size(), readerHooks, readerSites.size());
            g_updateHooks.clear();
            g_readerHooks.clear();
            g_readerReturnHooks.clear();
            return false;
        }

        g_state.store(1, std::memory_order_relaxed);
        TO1_LOG("[padinj] installed - %d Joypad::Update sites, %d reader sites (+%zu return probes), Steam Input %s\n",
            updateHooks, readerHooks, g_readerReturnHooks.size(),
            g_steamHooked.load(std::memory_order_relaxed) ? "on" : "off");
        return true;
    }

    bool Installed()
    {
        return g_state.load(std::memory_order_relaxed) == 1;
    }

    bool HavePrimaryJoypad()
    {
        return g_primaryJoypad.load(std::memory_order_relaxed) != nullptr;
    }

    bool Ready()
    {
        Install();
        return g_state.load(std::memory_order_relaxed) == 1;
    }

    void Tick()
    {
        Install();
        const uint64_t frame = engine::frame::Count();
        if (g_lastTickFrame.load(std::memory_order_relaxed) == frame)
            return;
        g_lastTickFrame.store(frame, std::memory_order_relaxed);

        commands::LogLearned();

        track::LogOnce(g_primaryJoypad.load(std::memory_order_relaxed), addresses::kPadSteam);

        const uint64_t now = ::engine::frame::Ms();
        if (apply::ActivityUntil() &&
            now - g_lastHeartbeatMs.load(std::memory_order_relaxed) >= 1500) {
            g_lastHeartbeatMs.store(now, std::memory_order_relaxed);
            const uint32_t primary = apply::UpdatePrimary();
            static int logged = 0;
            if (logged++ < 40) {
                TO1_LOG("[padinj] heartbeat - primary Joypad::Update %u (+%u / 1.5 s), other %u, buttons %u, sticks %u\n",
                    primary, primary - g_lastHeartbeatCount.load(std::memory_order_relaxed),
                    g_updateOther.load(std::memory_order_relaxed),
                    apply::Applied(),
                    apply::StickApplied());
            }
            g_lastHeartbeatCount.store(primary, std::memory_order_relaxed);
        }
    }

    namespace commands {
        void NotePrimaryJoypad(void* joypad, uint64_t learnedMs)
        {
            g_primaryJoypad.store(joypad, std::memory_order_relaxed);
            g_primaryJoypadMs.store(learnedMs, std::memory_order_relaxed);
        }
    }

    uint64_t ActivityMs()
    {
        return track::LastMs();
    }

    PadActivity Activity()
    {
        PadActivity out = track::Snapshot();
        out.steamHooked = g_steamHooked.load(std::memory_order_relaxed);
        return out;
    }

    bool NofocusOn()
    {
        return nofocus::On();
    }

    void SetNofocus(bool on)
    {
        nofocus::Set(on);
    }

    bool Held(const char* name) { return raw::Held(name); }

    bool Press(const char* name, int ms)
    {
        return apply::QueuePress(name, ms, false);
    }

    bool BotPress(const char* name, int ms)
    {
        return apply::QueuePress(name, ms, true);
    }

    bool LeftStick(float& x, float& y) { return raw::LeftStick(x, y); }

    bool BlockedRaw()
    {
        const uint64_t until = apply::BlockUntil();
        if (!until || ::engine::frame::Ms() >= until)
            return false;
        if (CommandWatch* mw = commands::Melee(); mw && apply::BlockMask() ==
                            mw->mask.load(std::memory_order_relaxed))
            return MeleeHeld();
        return apply::RawBlocked();
    }

    bool MeleeHeld() { return raw::MeleeHeld(); }
    uint32_t MeleePresses() { return raw::MeleePresses(); }
    bool DodgeHeld() { return raw::DodgeHeld(); }

    int MeleeEdge(MeleeEdgeState& state, uint64_t now, bool keyboardDown,
                  bool botDown, const char** src)
    {
        const uint32_t seq = MeleePresses();
        const bool pad = state.init && seq != state.seq;
        const bool keyEdge = keyboardDown && !state.keyboard;
        const bool botEdge = botDown && !state.bot;
        state.seq = seq;
        state.keyboard = keyboardDown;
        state.bot = botDown;
        state.init = true;
        if (!pad && !keyEdge && !botEdge)
            return 0;
        if (src)
            *src = pad ? (keyEdge ? "pad bit + keyboard F" : "pad / engine bit")
                       : keyEdge ? "keyboard F / engine melee command" : "bot";
        if (state.lastMs && now - state.lastMs < 90)
            return 2;
        state.lastMs = now;
        return 1;
    }


    // ---- build-202: padinj_bot_stick / padinj_fin_diag ----------------------

    bool BotStick(float* x, float* y)
    {
#ifdef TO1_RELEASE
        (void)x; (void)y; return false;
#else
        // ext t2r-bot-stick-read-off.txt = none; 2 s cached presence.
        static int offV = -1; static uint64_t offAt = 0;
        const uint64_t n = ::engine::frame::Ms();
        if (offV < 0 || n - offAt > 2000) {
            offAt = n; offV = engine::flag::Present("t2r-bot-stick-read-off.txt", 120) ? 1 : 0;
        }
        if (offV || !Installed() || !nofocus::On()) return false;
        float lx, ly, rx, ry; bool swap;
        if (!apply::StickFrame(lx, ly, rx, ry, swap, n)) return false;
        if (x) *x = swap ? rx : lx;
        if (y) *y = swap ? ry : ly;
        return true;
#endif
    }

    void FinDiag(int* blk, int* botMel)
    {
        const uint64_t now = ::engine::frame::Ms();
        CommandWatch* w = Watch("melee-attack");
        const uint64_t m = w ? w->mask.load(std::memory_order_relaxed) : 0;
        if (blk) *blk = apply::BlockArmed(now, m);
        if (botMel) *botMel = apply::BotMeleeInjected(m);
    }

}
