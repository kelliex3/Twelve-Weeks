// look2 record resolution for the armour rig (ext cz_rec).
// Split out of armor-rig.cpp: it is a self-contained engine service.

#include "engine/character/armor-rig.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/memory/ptr.hpp"
#include "sid/sid.hpp"

#include <cstring>

namespace engine::armor_rig {

    // ext cz_rec(): the typed look2 record behind a name. The resolver is a
    // three-argument DC lookup (sid, "look2", default) with a type tag before
    // the record; the ext checked the same 15-byte prologue.
    namespace {

        // 1 = found (record in *out), 0 = the lookup answered nothing,
        // -1 = the resolver prologue moved (cannot tell).
        int ResolveLook2(const char* name, uint8_t** out)
        {
            if (out) *out = nullptr;
            if (!name || !name[0]) return 0;
            typedef uint64_t (*fn_lookup3)(uint64_t, uint64_t, uint64_t);
            // The prologue is verified at its pinned RVA through the shared pattern
            // table, so a game update fails closed instead of reading a moved RVA.
            static uint8_t* const fn = [] () -> uint8_t* {
                uint8_t* at = engine::exe::At(addresses::kLook2Lookup);
                Utility::memory::Pattern pat(Patterns::MsvcStdx64FuncPrologue);
                return pat.find(at, Patterns::MsvcStdx64FuncPrologue.size) == at ? at : nullptr;
            }();
            if (!fn)
                return -1;
            const uint64_t sid = SID(name), tLook2 = SID("look2");
            uint64_t* p = reinterpret_cast<uint64_t*>(
                reinterpret_cast<fn_lookup3>(fn)(sid, tLook2, 0));
            if (!p || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(p - 1), 24)
                || p[-1] != tLook2 || p[0] != sid)
                return 0;
            if (out) *out = reinterpret_cast<uint8_t*>(p);
            return 1;
        }

    }

    uint8_t* LookRecord(const char* name)
    {
        uint8_t* rec = nullptr;
        return ResolveLook2(name, &rec) == 1 ? rec : nullptr;
    }

    // 1 = a look2 record with that name is loaded, 0 = not, -1 = can't tell (lookup prologue moved).
    int LookExists(const char* name)
    {
        uint8_t* rec = nullptr;
        const int k = ResolveLook2(name, &rec);
        if (k <= 0) return k;
        const char* nm = reinterpret_cast<const char*>(reinterpret_cast<uint64_t*>(rec)[1]);
        return (nm && engine::ptr::Readable(reinterpret_cast<uintptr_t>(nm), 48)
            && std::strcmp(nm, name) == 0) ? 1 : 0;
    }


} // namespace engine::armor_rig
