// net-replication-events.cpp - the receive-event registry itself (the
// engine::feature analogue): a type -> handler table filled once at first use.

#include "net-replication-events.hpp"

namespace net::replication::events {

    namespace {

        struct Entry {
            uint8_t      type = 0;
            Handler      fn = nullptr;
            const char*  name = nullptr;
        };

        constexpr int kMaxEntries = 256;
        Entry g_entries[kMaxEntries];
        int   g_n = 0;

    } // namespace

    void Register(uint8_t type, Handler fn, const char* name)
    {
        if (!fn) return;
        for (int i = 0; i < g_n; i++)
            if (g_entries[i].type == type) return;   // one owner per type
        if (g_n >= kMaxEntries) return;
        g_entries[g_n++] = Entry{ type, fn, name };
    }

    bool Dispatch(Ctx& c)
    {
        static const bool once = [] { RegisterAll(); return true; }();
        (void)once;
        for (int i = 0; i < g_n; i++)
            if (g_entries[i].type == c.type) {
                g_entries[i].fn(c);
                return true;
            }
        return false;
    }

} // namespace net::replication::events
