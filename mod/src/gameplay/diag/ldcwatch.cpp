// ldcwatch.cpp - LevelDefCollection count watch (port of tools/ext/ldcwatch.c).
//
// The same game build as the ext, so the pinned offsets are used with validation:
// the table header is at +0x5dd8 of the collection, entries are 0x18 bytes
// (hash, key, def; empty = 0xfffffffffffffffe), the capacity / count at +0x28 /
// +0x2c. The rebuild uses the engine's own find / insert / init functions (their
// prologues are checked) so probing order and the occupancy bitmap stay exactly
// the engine's. The old arrays are left allocated (264 KB).
//
// Log "ldc:". Not runtime-verified.

#include "gameplay/diag/ldcwatch.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"
#include "net/match/match-liveness.hpp"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gameplay::ldcwatch {

    namespace {

        constexpr uintptr_t kCollectionPtr = 0x360e590;   // the global that holds the collection
        constexpr uintptr_t kTableOff      = 0x5dd8;
        constexpr uintptr_t kFindRva       = 0x1c31a70;
        constexpr uintptr_t kInsertRva     = 0x1c32970;
        constexpr uintptr_t kInitRva       = 0x1c31f00;

        bool NameOf(uint8_t* def, char* out, int cap)
        {
            if (!def || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(def), 0x80)) return false;
            for (int i = 0; i < 0x80; i += 8) {
                const char* s = *reinterpret_cast<const char**>(def + i);
                const uintptr_t su = reinterpret_cast<uintptr_t>(s);
                if (su < 0x10000 || !engine::ptr::Readable(su, 4)) continue;
                int n = 0;
                while (n < cap - 1 && engine::ptr::Readable(su + n, 1) && s[n] >= 0x20 && s[n] < 0x7f) ++n;
                if (n >= 3 && engine::ptr::Readable(su + n, 1) && s[n] == 0) {
                    std::memcpy(out, s, static_cast<size_t>(n));
                    out[n] = 0;
                    return true;
                }
            }
            return false;
        }

        void Dump(uint8_t* g, uint32_t cap, uint32_t cnt, const char* why)
        {
            uint8_t* tab = *reinterpret_cast<uint8_t**>(g + kTableOff);
            if (!tab || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(tab), static_cast<size_t>(cap) * 0x18)) {
                TO1_LOG("ldc: table %p not readable", static_cast<void*>(tab));
                return;
            }
            char fn[64];
            std::snprintf(fn, sizeof fn, "t2r-ldc-names-%u.txt", cnt);
            std::FILE* f = std::fopen(fn, "w");
            if (!f) return;
            uint32_t used = 0;
            for (uint32_t i = 0; i < cap; ++i) {
                uint64_t* e = reinterpret_cast<uint64_t*>(tab + static_cast<size_t>(i) * 0x18);
                if (e[0] == 0xfffffffffffffffeull) continue;
                ++used;
                char nm[96] = "?";
                NameOf(reinterpret_cast<uint8_t*>(e[2]), nm, sizeof nm);
                std::fprintf(f, "%016llx %016llx %s\n",
                    static_cast<unsigned long long>(e[1]),
                    static_cast<unsigned long long>(e[2]), nm);
            }
            std::fclose(f);
            TO1_LOG("ldc: %s - %u of %u entries used -> %s", why, used, cap, fn);
        }

        void Grow(uint8_t* exe, uint8_t* g)
        {
            uint8_t* t = g + kTableOff;
            uint32_t cap = *reinterpret_cast<uint32_t*>(t + 0x28);
            uint32_t cnt = *reinterpret_cast<uint32_t*>(t + 0x2c);
            uint8_t* ent = *reinterpret_cast<uint8_t**>(t);
            static const uint8_t findHead[8] = { 0x48, 0x89, 0x5c, 0x24, 0x08, 0x48, 0x89, 0x6c };
            static const uint8_t insHead[6]  = { 0x4c, 0x8b, 0xdc, 0x49, 0x89, 0x5b };
            static const uint8_t initHead[5] = { 0x48, 0x89, 0x5c, 0x24, 0x18 };
            if (std::memcmp(exe + kFindRva, findHead, 8) || std::memcmp(exe + kInsertRva, insHead, 6)
                || std::memcmp(exe + kInitRva, initHead, 5)) {
                TO1_LOG("ldc: exe bytes differ - def table left at %u", cap);
                return;
            }
            if (cap >= kNewCap || !ent || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ent), static_cast<size_t>(cap) * 0x18)) {
                TO1_LOG("ldc: table capacity %u (entries %p) - not grown", cap, static_cast<void*>(ent));
                return;
            }
            uint64_t* save = static_cast<uint64_t*>(std::malloc(static_cast<size_t>(cnt) * 16 + 16));
            if (!save) return;
            uint32_t n = 0;
            for (uint32_t i = 0; i < cap && n < cnt; ++i) {
                uint64_t* e = reinterpret_cast<uint64_t*>(ent + static_cast<size_t>(i) * 0x18);
                if (e[0] == 0xfffffffffffffffeull) continue;
                save[n * 2] = e[1];
                save[n * 2 + 1] = e[2];
                ++n;
            }
            if (n != cnt) {
                TO1_LOG("ldc: %u used slots for count %u - not grown", n, cnt);
                std::free(save);
                return;
            }
            using FnIns  = void* (*)(void* tab, void* out, uint64_t* key, uint64_t* val);
            using FnFind = void* (*)(void* tab, void* out, uint64_t* key);
            // New arrays from our own memory: the engine's table init allocates through the
            // current allocator scope, which only the collection's own Init pushes. The
            // header is filled exactly as that init does.
            const uint32_t words = (kNewCap + 63) / 64;
            uint8_t* ne = static_cast<uint8_t*>(VirtualAlloc(nullptr,
                static_cast<size_t>(kNewCap) * 0x18 + static_cast<size_t>(words) * 8,
                MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
            if (!ne) {
                TO1_LOG("ldc: no memory for a %u-entry table", kNewCap);
                std::free(save);
                return;
            }
            for (uint32_t i = 0; i < kNewCap; ++i)
                *reinterpret_cast<uint64_t*>(ne + static_cast<size_t>(i) * 0x18) = 0xfffffffffffffffeull;
            uint8_t old[0x30];
            std::memcpy(old, t, 0x30);
            *reinterpret_cast<uint8_t**>(t) = ne;
            *reinterpret_cast<uint8_t**>(t + 8) = ne + static_cast<size_t>(kNewCap) * 0x18;   // zeroed
            *reinterpret_cast<uint64_t*>(t + 0x10) = kNewCap;
            *reinterpret_cast<uint64_t*>(t + 0x18) = (static_cast<uint64_t>(kNewCap) + 63) & ~63ull;
            *reinterpret_cast<uint32_t*>(t + 0x20) = words;
            *reinterpret_cast<uint32_t*>(t + 0x28) = kNewCap;
            *reinterpret_cast<uint32_t*>(t + 0x2c) = 0;
            uint8_t it[0x80];
            for (uint32_t i = 0; i < n; ++i)
                reinterpret_cast<FnIns>(exe + kInsertRva)(t, it, &save[i * 2], &save[i * 2 + 1]);
            const uint32_t cnt2 = *reinterpret_cast<uint32_t*>(t + 0x2c);
            uint32_t miss = 0;
            uint8_t* ent2 = *reinterpret_cast<uint8_t**>(t);
            for (uint32_t i = 0; i < n; ++i) {   // every key must be found again, holding the same def
                uint8_t fi[0x80];
                reinterpret_cast<FnFind>(exe + kFindRva)(t, fi, &save[i * 2]);
                const uint32_t slot = *reinterpret_cast<uint32_t*>(fi + 0x2c);
                if (slot >= kNewCap || *reinterpret_cast<uint64_t*>(ent2 + static_cast<size_t>(slot) * 0x18 + 0x10) != save[i * 2 + 1])
                    ++miss;
            }
            if (cnt2 != cnt || miss) {
                std::memcpy(t, old, 0x30);   // something is off: back to the engine's own table
                TO1_LOG("ldc: rebuild check failed (count %u -> %u, %u defs not found again) - old table kept", cnt, cnt2, miss);
                std::free(save);
                VirtualFree(ne, 0, MEM_RELEASE);
                return;
            }
            std::free(save);
            TO1_LOG("ldc: LevelDefCollection table grown %u -> %u (%u defs re-inserted, all found again)", cap, kNewCap, cnt2);
        }

    } // namespace

    void Tick()
    {
        static uint32_t last = 0, frames = 0;
        static int namedFile = -1, lastLive = -1;
        static int grown = 0;
        const uint64_t fr = engine::frame::Count();
        if (fr < 30) return;
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        if (!exe || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(exe) + kCollectionPtr, 8)) return;
        uint8_t* g = *reinterpret_cast<uint8_t**>(exe + kCollectionPtr);
        if (!g || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(g) + kTableOff, 0x30)) return;
        uint32_t cap = *reinterpret_cast<uint32_t*>(g + kTableOff + 0x28);
        uint32_t cnt = *reinterpret_cast<uint32_t*>(g + kTableOff + 0x2c);
        if (!cap) return;

        if (namedFile < 0) {
            namedFile = engine::flag::Present("t2r-ldc-names.txt") ? 1 : 0;
            const bool noGrow = engine::flag::Present("t2r-no-ldc-grow.txt");
            TO1_LOG("ldc: LevelDefCollection %p capacity %u count %u at frame %llu%s",
                static_cast<void*>(g), cap, cnt, static_cast<unsigned long long>(fr),
                noGrow ? " (t2r-no-ldc-grow.txt: not grown)" : "");
            if (!noGrow && !grown) { grown = 1; Grow(exe, g); }
            cap = *reinterpret_cast<uint32_t*>(g + kTableOff + 0x28);
            last = cnt;
        }

        ++frames;
        if (cnt + 64 <= last || cnt >= last + 64 || (cnt != last && (frames & 255) == 0)) {
            static int nl = 0;
            if (nl++ < 40)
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

} // namespace gameplay::ldcwatch
