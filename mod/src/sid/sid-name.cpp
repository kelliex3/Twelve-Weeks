#include "sid-name.hpp"

#include "sid/sidbase.hpp"

#include <cstdio>

namespace engine::sid {

    const char* Name(StringId64 id)
    {
        if (!id || !NdGameSdk::Sidbase::g_bSidbaseAvailable)
            return nullptr;
        const char* n = NdGameSdk::Sidbase::StringIdToStringInternal(id);
        // The database answers '#<hex>' for an id it has no string for.
        if (!n || n[0] == '#')
            return nullptr;
        return n;
    }

    const char* NameOrUnknown(StringId64 id, char* buf, std::size_t cap)
    {
        if (const char* n = Name(id))
            return n;
        if (buf && cap)
            std::snprintf(buf, cap, "<unknown sid 0x%016llx>",
                static_cast<unsigned long long>(id));
        return buf ? buf : "";
    }

} // namespace engine::sid
