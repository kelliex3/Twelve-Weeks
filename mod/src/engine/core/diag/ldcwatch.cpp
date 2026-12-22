// ldcwatch.cpp - LevelDefCollection count watch.
//
// The table layout is engine/types/level-def.hpp (a view with every offset
// static_assert-pinned), the collection global and its find / insert / init are
// engine::addresses::kLevelDef* reached through engine::exe, and their
// prologues are Patterns:: entries checked with engine::scan::Pinned. The
// rebuild uses the engine's own find / insert functions so probing order and
// the occupancy bitmap stay exactly the engine's. The old arrays are left
// allocated.
//
// Log "ldc:". Not runtime-verified.

#include "engine/core/diag/ldcwatch.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/types/level-def.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace engine::ldcwatch {

    namespace {

        using engine::types::LevelDefCollection;
        using engine::types::LevelDefEntry;
        using engine::types::LevelDefTable;

        // ---- the table's fixed shapes ----------------------------------------------

        // The hash an unused slot holds (the engine's empty sentinel).
        constexpr std::uint64_t kEmptyHash = 0xfffffffffffffffeull;
        // Bits in one occupancy-bitmap word (the bitmap is an array of these).
        constexpr std::uint32_t kBitmapWordBits = 64;

        // The find / insert iterator output buffer: 0x80 bytes, the resulting
        // slot index at +0x2c.
        struct LevelDefLookup {
            std::uint8_t  reserved0[0x2c];
            std::uint32_t slot;                    ///< <c>0x2c</c>: found slot index
            std::uint8_t  reserved30[0x80 - 0x30];
        };
        static_assert(offsetof(LevelDefLookup, slot) == 0x2c);
        static_assert(sizeof(LevelDefLookup) == 0x80);

        // A definition object's first 0x80 bytes read as candidate name pointers:
        // one of them is the def's C string.
        struct LevelDefNameSlots {
            const char* slots[0x80 / sizeof(void*)];
        };
        static_assert(sizeof(LevelDefNameSlots) == 0x80);

        // One saved (key, def) pair while the table is rebuilt.
        struct SavedEntry {
            std::uint64_t key;
            std::uint64_t def;
        };
        static_assert(sizeof(SavedEntry) == 0x10);
        static_assert(offsetof(SavedEntry, def) == 0x08);

        // The engine entries, called with the table header and the iterator out.
        using LevelDefFindFn   = void* (*)(LevelDefTable*, LevelDefLookup*, std::uint64_t*);
        using LevelDefInsertFn = void* (*)(LevelDefTable*, LevelDefLookup*, std::uint64_t*, std::uint64_t*);

        // ---- name scanning ---------------------------------------------------------

        // Below this no user-mode pointer can point.
        constexpr std::uintptr_t kMinUserAddress = 0x10000;
        // A name buffer is probed for at least this many bytes first.
        constexpr std::size_t kMinStringRead = 4;
        // Shortest accepted def name, and the printable ASCII range (' ' .. '~').
        constexpr int  kMinNameLen = 3;
        // Name / file-name buffers in Dump.
        constexpr int kDumpNameCap = 96;
        constexpr int kDumpFileCap = 64;

        // ---- pacing / logging ------------------------------------------------------

        // Frames to skip before touching the collection (boot settle).
        constexpr std::uint64_t kBootSettleFrames = 30;
        // Log a count change this big immediately, or a smaller one every
        // kCountPollMask frames.
        constexpr std::uint32_t kCountLogStep = 64;
        constexpr std::uint32_t kCountPollMask = 255;
        // Cap on the count-change log lines.
        constexpr int kMaxLogLines = 40;

        // A printable, NUL-terminated name of at least kMinNameLen chars at `s`,
        // copied into out (cap includes the NUL). Reads one byte at a time so a
        // short string at the end of a page is not rejected for its neighbours.
        bool CopyName(const char* s, char* out, int cap)
        {
            const std::uintptr_t su = reinterpret_cast<std::uintptr_t>(s);
            if (su < kMinUserAddress || !engine::ptr::Readable(su, kMinStringRead))
                return false;
            int n = 0;
            const int lim = cap - 1;
            while (n < lim && engine::ptr::Readable(su + static_cast<std::uintptr_t>(n), 1)
                   && std::isprint(static_cast<unsigned char>(s[n])))
                ++n;
            if (n < kMinNameLen || !engine::ptr::Readable(su + static_cast<std::uintptr_t>(n), 1)
                || s[n] != 0)
                return false;
            std::memcpy(out, s, static_cast<std::size_t>(n));
            out[n] = 0;
            return true;
        }

        // The def object's name: the first of its 16 string slots that reads as
        // one (the engine does not tell us which slot is the display name).
        bool NameOf(std::uint64_t def, char* out, int cap)
        {
            if (!def || !engine::ptr::Readable(def, sizeof(LevelDefNameSlots)))
                return false;
            const auto* slots = reinterpret_cast<const LevelDefNameSlots*>(def);
            for (const char* const& raw : slots->slots)
                if (CopyName(raw, out, cap))
                    return true;
            return false;
        }

        void Dump(LevelDefCollection* g, std::uint32_t cap, std::uint32_t cnt, const char* why)
        {
            LevelDefEntry* tab = g->table.entries;
            if (!tab || !engine::ptr::ReadableArray(tab, cap)) {
                TO1_LOG("ldc: table %p not readable", static_cast<void*>(tab));
                return;
            }
            char fn[kDumpFileCap];
            std::snprintf(fn, sizeof fn, "t2r-ldc-names-%u.txt", cnt);
            std::FILE* f = std::fopen(fn, "w");
            if (!f) return;
            std::uint32_t used = 0;
            for (std::uint32_t i = 0; i < cap; ++i) {
                const LevelDefEntry& e = tab[i];
                if (e.hash == kEmptyHash) continue;
                ++used;
                char nm[kDumpNameCap] = "?";
                NameOf(e.def, nm, static_cast<int>(sizeof nm));
                std::fprintf(f, "%016llx %016llx %s\n",
                    static_cast<unsigned long long>(e.key),
                    static_cast<unsigned long long>(e.def), nm);
            }
            std::fclose(f);
            TO1_LOG("ldc: %s - %u of %u entries used -> %s", why, used, cap, fn);
        }

        void Grow(LevelDefCollection* g)
        {
            LevelDefTable& t = g->table;
            const std::uint32_t cap = t.capacity32;
            const std::uint32_t cnt = t.count;
            LevelDefEntry* ent = t.entries;

            const auto pinned = [](const Patterns::Pattern& pat, std::uintptr_t rva) {
                return engine::scan::Pinned(pat,
                    reinterpret_cast<std::uintptr_t>(engine::exe::At(rva)));
            };
            if (!pinned(Patterns::LevelDefFind, engine::addresses::kLevelDefFind)
                || !pinned(Patterns::LevelDefInsert, engine::addresses::kLevelDefInsert)
                || !pinned(Patterns::LevelDefInit, engine::addresses::kLevelDefInit)) {
                TO1_LOG("ldc: exe bytes differ - def table left at %u", cap);
                return;
            }
            if (cap >= kNewCap || !ent || !engine::ptr::ReadableArray(ent, cap)) {
                TO1_LOG("ldc: table capacity %u (entries %p) - not grown", cap, static_cast<void*>(ent));
                return;
            }
            SavedEntry* save = static_cast<SavedEntry*>(
                std::malloc(sizeof(SavedEntry) * (static_cast<std::size_t>(cnt) + 1)));
            if (!save) return;
            std::uint32_t n = 0;
            for (std::uint32_t i = 0; i < cap && n < cnt; ++i) {
                const LevelDefEntry& e = ent[i];
                if (e.hash == kEmptyHash) continue;
                save[n] = { e.key, e.def };
                ++n;
            }
            if (n != cnt) {
                TO1_LOG("ldc: %u used slots for count %u - not grown", n, cnt);
                std::free(save);
                return;
            }
            const LevelDefFindFn   find   = engine::exe::Function<LevelDefFindFn>(engine::addresses::kLevelDefFind);
            const LevelDefInsertFn insert = engine::exe::Function<LevelDefInsertFn>(engine::addresses::kLevelDefInsert);
            // New arrays from our own memory: the engine's table init allocates through the
            // current allocator scope, which only the collection's own Init pushes. The
            // header is filled exactly as that init does.
            const std::uint32_t words = engine::math::CeilDiv(kNewCap, kBitmapWordBits);
            auto* ne = static_cast<LevelDefEntry*>(engine::patch::Alloc(
                static_cast<std::size_t>(kNewCap) * sizeof(LevelDefEntry)
                    + static_cast<std::size_t>(words) * sizeof(std::uint64_t)));
            if (!ne) {
                TO1_LOG("ldc: no memory for a %u-entry table", kNewCap);
                std::free(save);
                return;
            }
            for (std::uint32_t i = 0; i < kNewCap; ++i)
                ne[i].hash = kEmptyHash;
            const LevelDefTable old = t;
            t.entries = ne;
            t.bitmap = ne + kNewCap;   // zeroed
            t.capacity = kNewCap;
            t.bucketCount = engine::math::RoundUp(static_cast<std::uint64_t>(kNewCap),
                static_cast<std::uint64_t>(kBitmapWordBits));
            t.bitmapWords = words;
            t.capacity32 = kNewCap;
            t.count = 0;
            LevelDefLookup it{};
            for (std::uint32_t i = 0; i < n; ++i)
                insert(&t, &it, &save[i].key, &save[i].def);
            const std::uint32_t cnt2 = t.count;
            LevelDefEntry* ent2 = t.entries;
            std::uint32_t miss = 0;
            for (std::uint32_t i = 0; i < n; ++i) {   // every key must be found again, holding the same def
                LevelDefLookup fi{};
                find(&t, &fi, &save[i].key);
                const std::uint32_t slot = fi.slot;
                if (slot >= kNewCap || ent2[slot].def != save[i].def)
                    ++miss;
            }
            if (cnt2 != cnt || miss) {
                t = old;   // something is off: back to the engine's own table
                TO1_LOG("ldc: rebuild check failed (count %u -> %u, %u defs not found again) - old table kept",
                    cnt, cnt2, miss);
                std::free(save);
                engine::patch::Free(ne);
                return;
            }
            std::free(save);
            TO1_LOG("ldc: LevelDefCollection table grown %u -> %u (%u defs re-inserted, all found again)",
                cap, kNewCap, cnt2);
        }

    } // namespace

    void Tick()
    {
        static std::uint32_t last = 0, frames = 0;
        static int namedFile = -1, lastLive = -1;
        static int grown = 0;
        const std::uint64_t fr = engine::frame::Count();
        if (fr < kBootSettleFrames) return;
        LevelDefCollection* g = engine::ptr::Load<LevelDefCollection*>(
            engine::exe::At(engine::addresses::kLevelDefCollection));
        if (!g
            || !engine::ptr::Readable(
                reinterpret_cast<std::uintptr_t>(g) + offsetof(LevelDefCollection, table),
                sizeof(LevelDefTable)))
            return;
        std::uint32_t cap = g->table.capacity32;
        std::uint32_t cnt = g->table.count;
        if (!cap) return;

        if (namedFile < 0) {
            namedFile = engine::flag::Present("t2r-ldc-names.txt") ? 1 : 0;
            const bool noGrow = engine::flag::Present("t2r-no-ldc-grow.txt");
            TO1_LOG("ldc: LevelDefCollection %p capacity %u count %u at frame %llu%s",
                static_cast<void*>(g), cap, cnt, static_cast<unsigned long long>(fr),
                noGrow ? " (t2r-no-ldc-grow.txt: not grown)" : "");
            if (!noGrow && !grown) { grown = 1; Grow(g); }
            cap = g->table.capacity32;
            last = cnt;
        }

        ++frames;
        if (cnt + kCountLogStep <= last || cnt >= last + kCountLogStep
            || (cnt != last && (frames & kCountPollMask) == 0)) {
            static int nl = 0;
            if (nl++ < kMaxLogLines)
                TO1_LOG("ldc: frame %llu def count %u of %u (%+d)", static_cast<unsigned long long>(fr),
                    cnt, cap, static_cast<int>(cnt) - static_cast<int>(last));
            last = cnt;
        }

        const int live = net::match::liveness::Live() ? 1 : 0;
        if (namedFile && live != lastLive && live) Dump(g, cap, cnt, "match load");
        lastLive = live;
    }

    void Reset()
    {
        // the grown table is process-wide; a session reset changes nothing
    }

} // namespace engine::ldcwatch
