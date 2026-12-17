// dpadlog.c - weapon cross / d-pad / hover wheel logger (the package was never
// added to the d-pad UI, so a logger detects everything). Log prefix "dpad:".
//
// What the d-pad UI reads: ONE slot table the engine loads
// (*player-inventory-slots-v2*), 10 slots with up to 4 item ids each. This
// logger, on change only, logs: the cross / wheel engine commands (keyboard +
// mouse + pad), the script natives that answer, the item in the hand, every
// carried item of the inventory list + the gift + the shiv, and the cross
// widgets themselves (hover / state / visibility per slot).
//
// On by default in dev builds (t2r-no-dpad-log.txt = off); in release builds
// only with t2r-dpad-log.txt. Not runtime-verified.
//
// The inventory line lives in dpadlog-inventory.cpp and the widget walk in
// dpadlog-widget.cpp; this TU is the tick, the command / query tables and the
// entry point.

#include "gameplay/diag/dpadlog.hpp"
#include "gameplay/diag/dpadlog-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/window.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::dpadlog {

    namespace detail {

        uint64_t DcName(const char* name, int argc, uint64_t a0, uint64_t a1)
        {
            if (!name)
                return kNoAnswer;
            DcValue args{};
            args.val[0] = a0;
            args.val[1] = a1;
            return DC::CallRaw(SID(name), argc, args);
        }

    } // namespace detail

    namespace {

        bool DplOn()
        {
#ifdef TO1_RELEASE
            return engine::flag::Present("t2r-dpad-log.txt");
#else
            return !engine::flag::Present("t2r-no-dpad-log.txt");
#endif
        }

        const char* const kCommandNames[] = {
            "weapon-cross-open", "weapon-cross-open-press", "weapon-cross-open-toggle", "weapon-cross-mkb-open-toggle", "weapon-cross-close",
            "weapon-cross-nav-pos", "weapon-cross-nav-neg", "weapon-cross-up", "weapon-cross-down", "weapon-cross-left", "weapon-cross-right",
            "weapon-cross-up-alt", "weapon-cross-down-alt", "weapon-cross-select", "weapon-cross-select-hold", "weapon-cross-select-release",
            "weapon-cross-select-rmb", "weapon-cross-select-secondary", "weapon-cross-open-subcross", "weapon-cross-open-subcross-hold",
            "weapon-cross-close-subcross", "weapon-cross-submenu-exit", "swap-weapon-cycle", "weapon-quick-swap", "quick-swap-weapon",
            "weapon-cross-slot0", "weapon-cross-slot1", "weapon-cross-slot2", "weapon-cross-slot3", "weapon-cross-slot4", "weapon-cross-slot5",
            "weapon-cross-slot6", "weapon-cross-slot7", "weapon-cross-slot8", "inventory-slot0", "inventory-slot1", "inventory-slot2", "inventory-slot3",
            "inventory-slot4", "inventory-slot5", "inventory-slot6", "inventory-slot7", "weapon-cross-craft-press", "weapon-cross-ammo-swap",
        };
        constexpr int kCommandCount = static_cast<int>(sizeof kCommandNames / sizeof *kCommandNames);

        // script natives that may tell the UI state (0 args); ones that answer ~0 are not natives
        const char* const kQueryNames[] = {
            "hud2-weapon-cross-active?", "hud2-weapon-cross-submenu-active?", "hud2-get-highlighted-weapon-cross-index", "weapon-cross-get-curr-focused-item",
            "get-weapon-cross-submenu-focused-item-id", "get-weapon-cross-inventory-count", "weapon-cross-get-scroll-mode", "weapon-cross-get-swap-mode",
            "get-weapon-cross-scroll-mode", "weapon-cross-available?", "player-can-access-weapon-cross?", "disable-weapon-cross?", "is-weapon-cross-hud-enabled?",
            "weapon-cross-mkb-selection-mode", "weapon-cross-selection-mode",
        };
        constexpr int kQueryCount = static_cast<int>(sizeof kQueryNames / sizeof *kQueryNames);

        // Tick cadence and the probe line's room.
        constexpr int      kCarriedEveryFrames = 15;
        constexpr int      kFirstFrames = 16;
        constexpr int      kProbeBufCap = 1400;
        constexpr int      kProbeReserve = 64;
        constexpr int      kAnswerValueBits = 32;   // above this an answer is a name / SID, not a flag
        constexpr int      kMiddleMouseVk = 0x04;    // engine::window::kMButton
        constexpr char     kOpenCommandPrefix[] = "weapon-cross-open";

    } // namespace

    bool On() noexcept { return DplOn(); }

    void Tick(uint64_t nowMs)
    {
        static int probed = 0;
        static int qok[kQueryCount] = {}, cmdOk[kCommandCount] = {}, cmdOn[kCommandCount] = {}, mmb = 0;
        static uint64_t qv[kQueryCount] = {}, held = detail::kUnset, frame0 = 0;
        if (!DplOn() || !net::match::liveness::Live())
            return;
        const uint64_t now = nowMs;

        if (!probed) {
            probed = 1;
            char buf[kProbeBufCap];
            int o = 0;
            for (int i = 0; i < kQueryCount; ++i) {
                const uint64_t r = detail::DcName(kQueryNames[i]);
                qok[i] = r != detail::kNoAnswer ? 1 : 0;
                qv[i] = r;
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s%s",
                    kQueryNames[i], qok[i] ? "" : "(no)");
                if (o >= static_cast<int>(sizeof buf) - kProbeReserve)
                    break;
            }
            TO1_LOG("dpad: probe - script natives (no = not a native, skipped):%s", buf);
            for (int i = 0; i < kCommandCount; ++i) {
                const uint64_t r = CommandActive(SID(kCommandNames[i]));
                cmdOk[i] = r != detail::kNoAnswer ? 1 : 0;
                cmdOn[i] = cmdOk[i] && (r & detail::kAnswerBoolMask) ? 1 : 0;
            }
            TO1_LOG("dpad: logger on (t2r-no-dpad-log.txt = off) - the slot table the engine loads is *player-inventory-slots-v2* (exe); %d commands watched", kCommandCount);
            frame0 = engine::frame::Count();
            held = detail::kUnset;
        }

        // commands: rising / falling edges
        for (int i = 0; i < kCommandCount; ++i) {
            if (!cmdOk[i])
                continue;
            const uint64_t r = CommandActive(SID(kCommandNames[i]));
            const int on = r != detail::kNoAnswer && (r & detail::kAnswerBoolMask) ? 1 : 0;
            if (on != cmdOn[i]) {
                cmdOn[i] = on;
                TO1_LOG("dpad: command %s %s", kCommandNames[i], on ? "DOWN" : "up");
            }
        }
        const int m = engine::window::Focused() && engine::window::KeyDown(kMiddleMouseVk) ? 1 : 0;
        if (m != mmb) {
            mmb = m;
            TO1_LOG("dpad: middle mouse button %s", m ? "DOWN (hover wheel)" : "up");
        }

        // UI state natives
        for (int i = 0; i < kQueryCount; ++i) {
            if (!qok[i])
                continue;
            const uint64_t r = detail::DcName(kQueryNames[i]);
            if (r != qv[i]) {
                const char* n = (r >> kAnswerValueBits) ? detail::ItemName(r) : nullptr;
                TO1_LOG("dpad: %s %llx -> %llx%s%s", kQueryNames[i], static_cast<unsigned long long>(qv[i]),
                    static_cast<unsigned long long>(r), n ? " = " : "", n ? n : "");
                qv[i] = r;
            }
        }

        // the hand and the pack
        const uint64_t h = HeldItem();
        if (h != held) {
            const char* n = detail::ItemName(h);
            TO1_LOG("dpad: in the hand %llx (%s)", static_cast<unsigned long long>(h), n ? n : "?");
            held = h;
        }
        if (!(engine::frame::Count() % kCarriedEveryFrames))
            detail::LogCarried(engine::frame::Count() - frame0 < kFirstFrames);

        // The widget walk wants the cross shown: middle mouse, or an open command.
        bool want = m != 0;
        for (int i = 0; i < kCommandCount && !want; ++i)
            if (!std::strncmp(kCommandNames[i], kOpenCommandPrefix, sizeof kOpenCommandPrefix - 1))
                want = CommandActive(SID(kCommandNames[i])) != 0;
        detail::TickWidgets(now, want);
    }

    void Reset()
    {
        detail::ResetWidgets();
    }

    // ---- native seams --------------------------------------------------
    uint64_t InvQty(uint64_t item) noexcept
    {
        // The interpreter entry DC::Call uses (not PLAYER::ITEM_QTY, whose typed
        // binding goes through the direct entry): the probe asks whether the
        // name is a native at all.
        const uint64_t q = DC::Call<"player-inventory-get-item-quantity">(item);
        return q == detail::kNoAnswer ? 0 : static_cast<uint32_t>(q);
    }
    uint64_t HeldItem() noexcept
    {
        return PLAYER::GET_WEAPON_ID();
    }
    uint64_t CommandActive(uint64_t command) noexcept
    {
        // Raw answer (PADINPUT::JOYPAD_COMMAND_ACTIVE collapses it to bool, and
        // the probe needs the "not a native" sentinel).
        return DC::Call<"joypad-command-active?">(command);
    }

} // namespace gameplay::dpadlog
