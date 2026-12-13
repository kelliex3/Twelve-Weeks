#include "engine/input/pad/padinject.hpp"

#include "engine/script/script.hpp"
#include "engine/core/time/frame.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace engine::padinject {

    namespace {

        // A queued injected command: the engine command name and when it expires.
        struct Slot {
            uint64_t until = 0;
            bool     on = false;
            char     cmd[32] = {};
        };

        Slot g_slots[8];

        Slot* FreeSlot()
        {
            for (Slot& s : g_slots)
                if (!s.on)
                    return &s;
            return nullptr;
        }

    } // namespace

    bool Press(const char* command, uint64_t ms)
    {
        return PressHeld(command, ms);
    }

    bool PressHeld(const char* command, uint64_t ms)
    {
        if (!command)
            return false;
        Slot* s = FreeSlot();
        if (!s)
            return false;
        s->on = true;
        s->until = ::engine::frame::Ms() + ms;
        std::snprintf(s->cmd, sizeof s->cmd, "%s", command);
        return true;
    }

    bool Active(const char* command)
    {
        if (!command)
            return false;
        if (PADINPUT::JOYPAD_COMMAND_ACTIVE(SID(command)))
            return true;
        const uint64_t now = ::engine::frame::Ms();
        for (Slot& s : g_slots)
            if (s.on && !std::strcmp(s.cmd, command))
                return now < s.until;
        return false;
    }

    void Tick(uint64_t now)
    {
        for (Slot& s : g_slots)
            if (s.on && now >= s.until)
                s.on = false;
    }

    void Reset()
    {
        for (Slot& s : g_slots)
            s = Slot{};
    }

} // namespace engine::padinject
