#include "engine/input/keybind.hpp"

#include "log.hpp"

#include "engine/script/lobby.hpp"
#include "engine/input/pad/padinject.hpp"
#include "engine/script/script.hpp"
#include "engine/input/text-input.hpp"
#include "engine/core/config/window.hpp"
#include "sid/sid.hpp"

namespace engine::keybind {

    namespace {

        int      g_ptt = 0;
        int      g_mark = 0;
        uint64_t g_gateUntil = 0;
        uint8_t  g_mdown = 0;
        bool     g_was = false;

    } // namespace

    int PttVk() { return g_ptt ? g_ptt : VK_SPACE; }
    int MarkVk() { return g_mark; }

    void SetPttVk(int vk) { g_ptt = vk; }
    void SetMarkVk(int vk) { g_mark = vk; }

    bool GateActive(uint64_t now) { return now < g_gateUntil || g_mdown != 0; }
    uint64_t GateUntil() { return g_gateUntil; }

    void NoteGate(uint64_t until)
    {
        if (until > g_gateUntil) g_gateUntil = until;
    }

    bool NoteKeybindMouse(bool gate, uint16_t& flags, uint8_t& mdown, int b)
    {
        const uint16_t down = static_cast<uint16_t>(1u << (2 * b));
        const uint16_t up   = static_cast<uint16_t>(2u << (2 * b));
        bool eat = false;

        if (gate && (flags & down)) {
            flags &= static_cast<uint16_t>(~down);
            mdown |= static_cast<uint8_t>(1u << b);
            eat = true;
        }

        if ((flags & up) && (mdown & static_cast<uint8_t>(1u << b))) {
            flags &= static_cast<uint16_t>(~up);
            mdown &= static_cast<uint8_t>(~(1u << b));
            eat = true;
        }

        return eat;
    }

    void Tick(uint64_t now)
    {
        (void)now;

        // MARK key -> flashlight-toggle ~120 ms, focused, not typing in chat.
        // `engine::padinject` injects the engine command.
        const int vk = MarkVk();
        const bool down = vk
            && engine::window::Focused()
            && engine::text_input::Holder() != engine::text_input::Owner::Chat
            && engine::lobby::Substate() == engine::lobby::kSubstateInMatch
            && (::GetAsyncKeyState(vk) & engine::window::kAsyncDownBit);

        if (down && !g_was) {
            engine::padinject::Press("flashlight-toggle", 120);
        }
        g_was = down;
    }

    void Reset()
    {
        g_ptt = 0;
        g_mark = 0;
        g_gateUntil = 0;
        g_mdown = 0;
        g_was = false;
    }

} // namespace engine::keybind
