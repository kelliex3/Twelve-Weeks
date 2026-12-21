// edge-probe.cpp - NearbyEdgeMgr::GatherEdgesSphereUnsorted exit probe
// (port of tools/ext/edgeprobe.c). Reads the FEATURE_DB edge arrays the engine
// really sees and logs whether our appended records (index >= kAppendedFrom)
// are gathered.
//
// The site may live in the game exe or - when the mod replaced that function -
// in this mod's own module: whichever carries the expected bytes is hooked. The
// RVA is in engine/core/exec/addresses.hpp, the expected bytes in
// engine/core/exec/patterns.hpp.
//
// Dev only (`T2R_RELEASE` installs nothing), gated on `t2r-edgeprobe.txt`.

#include "engine/core/diag/edge-probe.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/math.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#ifndef T2R_RELEASE

#include <windows.h>

#include <cstddef>
#include <cstring>

namespace engine::edge_probe {

    namespace {

        // ---- the edge record the engine gathers (stride 0x40) ----------------------
        struct EdgeRecord {
            float    start[3];      // +0x00
            float    end[3];        // +0x0c
            float    reserved18[3]; // +0x18
            float    normal[3];     // +0x24
            uint8_t  flags[4];      // +0x30
            uint8_t  reserved34[0x3e - 0x34];
            uint16_t index;        // +0x3e
        };
        static_assert(sizeof(EdgeRecord) == 0x40);
        static_assert(offsetof(EdgeRecord, end) == 0x0c);
        static_assert(offsetof(EdgeRecord, normal) == 0x24);
        static_assert(offsetof(EdgeRecord, flags) == 0x30);
        static_assert(offsetof(EdgeRecord, index) == 0x3e);

        // A 32-byte element of the returned array: the edge pointer first.
        struct EdgeListEntry {
            const EdgeRecord* edge;   // +0x00
            uint8_t reserved08[0x18];
        };
        static_assert(sizeof(EdgeListEntry) == 32);

        // A 64-byte element of the set array: the edge pointer first.
        struct EdgeSetEntry {
            const EdgeRecord* edge;   // +0x00
            uint8_t reserved08[0x38];
        };
        static_assert(sizeof(EdgeSetEntry) == 64);

        struct EdgeList {
            uint32_t count;                // +0x00
            uint32_t reserved04;
            const EdgeListEntry* entries;  // +0x08
        };
        static_assert(offsetof(EdgeList, entries) == 0x08);

        struct EdgeSet {
            uint32_t count;                // +0x00
            uint32_t reserved04;
            const EdgeSetEntry* items;     // +0x08
            uint8_t reserved10[0x40 - 0x10];
            float sphere[4];               // +0x40
        };
        static_assert(offsetof(EdgeSet, items) == 0x08);
        static_assert(offsetof(EdgeSet, sphere) == 0x40);

        // ---- tuning ----------------------------------------------------------------
        constexpr int      kBaseCap = 8;            // known edge arrays
        constexpr int      kMaxRecords = 65535;     // a contiguous array is bounded
        constexpr uint32_t kMaxListed = 4096;       // list / set walk caps
        constexpr int      kMaxLineEdges = 24;      // "ret" lines per gather
        constexpr int      kMaxMissingLines = 8;    // "miss" lines per base
        constexpr uint64_t kReportMs = 500;         // one report per this
        constexpr int      kAppendedFrom = 1188;    // our appended records start here

        // The probe flag, re-read at most every 60 ms.
        bool EpOn()
        {
            static uint64_t at = 0;
            static int v = 0;
            const uint64_t now = engine::frame::Ms();
            if (!at || now - at > 60) {
                at = now;
                v = engine::flag::Present("t2r-edgeprobe.txt") ? 1 : 0;
            }
            return v != 0;
        }

        struct Base { const uint8_t* base; int n; };
        Base g_base[kBaseCap];
        int g_nb = 0;

        // The array base of a raw record pointer: a known base by range / alignment,
        // else reconstructed from the record's index field.
        const uint8_t* EpRawBase(const uint8_t* raw)
        {
            for (int i = 0; i < g_nb; ++i) {
                const uint8_t* b = g_base[i].base;
                if (raw >= b && raw < b + static_cast<size_t>(g_base[i].n) * sizeof(EdgeRecord)
                    && (static_cast<size_t>(raw - b) % sizeof(EdgeRecord)) == 0) return b;
            }
            if (!engine::ptr::Readable(raw))
                return nullptr;
            const auto* rec = reinterpret_cast<const EdgeRecord*>(raw);
            return raw - static_cast<size_t>(rec->index) * sizeof(EdgeRecord);
        }

        void EpNoteBase(const uint8_t* base)
        {
            if (!base) return;
            for (int i = 0; i < g_nb; ++i)
                if (g_base[i].base == base) return;
            if (g_nb >= kBaseCap) return;
            int n = 0;
            while (n < kMaxRecords
                   && engine::ptr::Readable(base + static_cast<size_t>(n) * sizeof(EdgeRecord))
                   && reinterpret_cast<const EdgeRecord*>(base + static_cast<size_t>(n) * sizeof(EdgeRecord))->index
                          == static_cast<uint16_t>(n)) n++;
            g_base[g_nb].base = base;
            g_base[g_nb].n = n;
            g_nb++;
            TO1_LOG("edgeprobe: base %p contiguous records %d (index field 0..%d)%s",
                static_cast<const void*>(base), n, n - 1,
                n > kAppendedFrom ? " - records 1188.. are in memory"
                : n == kAppendedFrom ? " - EXACTLY 1188: the appended range is NOT reachable" : "");
            if (n > 0) {
                const auto* r = reinterpret_cast<const EdgeRecord*>(base)
                    + (n - 1);
                TO1_LOG("edgeprobe: base %p last record idx %d flags %02x %02x %02x %02x p0 %.2f %.2f %.2f p1 %.2f %.2f %.2f",
                    static_cast<const void*>(base), n - 1, r->flags[0], r->flags[1], r->flags[2], r->flags[3],
                    r->start[0], r->start[1], r->start[2], r->end[0], r->end[1], r->end[2]);
            }
        }

        void EpEdgeLine(const char* tag, const EdgeRecord* raw, const uint8_t* base, int inset)
        {
            TO1_LOG("edgeprobe: %s raw %p base %p idx %u flags %02x %02x %02x %02x p0 %.2f %.2f %.2f p1 %.2f %.2f %.2f nf %.2f %.2f %.2f%s",
                tag, static_cast<const void*>(raw), static_cast<const void*>(base), raw->index,
                raw->flags[0], raw->flags[1], raw->flags[2], raw->flags[3],
                raw->start[0], raw->start[1], raw->start[2],
                raw->end[0], raw->end[1], raw->end[2],
                raw->normal[0], raw->normal[1], raw->normal[2],
                inset < 0 ? "" : inset ? " inset" : " NOT-in-set");
        }

        // The stack part of the hooked call at its exit: the query sphere and
        // the edge-set pointer, by name instead of ctx.rsp + raw offsets.
        struct GatherStack {
            uint8_t        reserved00[0x30];
            float          sphere[4];   // +0x30
            const uint8_t* set;         // +0x40
        };
        static_assert(offsetof(GatherStack, sphere) == 0x30);
        static_assert(offsetof(GatherStack, set) == 0x40);

        volatile LONG g_busy = 0;
        uint64_t g_last = 0;

        void HookBody(SafetyHookContext& ctx)
        {
            if (!EpOn()) return;
            const uint64_t now = engine::frame::Ms();
            if (now < g_last + kReportMs || InterlockedCompareExchange(&g_busy, 1, 0) != 0) return;

            GatherCall call;
            call.list = reinterpret_cast<const uint8_t*>(ctx.rsi);
            call.count = static_cast<uint32_t>(ctx.r15);
            call.mask = static_cast<uint32_t>(ctx.r13);
            if (const auto* stack = reinterpret_cast<const GatherStack*>(ctx.rsp);
                engine::ptr::Readable(stack, sizeof *stack)) {
                call.sphere = stack->sphere;
                call.set = stack->set;
            }
            Gather(call);

            g_last = engine::frame::Ms();
            if (g_last - now > 50) TO1_LOG("edgeprobe: report took %u ms", static_cast<unsigned>(g_last - now));
            InterlockedExchange(&g_busy, 0);
        }

    } // namespace

    void Gather(const GatherCall& call)
    {
        const uint8_t* listRaw = call.list;
        const uint8_t* setRaw = call.set;
        const float* sph = call.sphere;
        const uint32_t count = call.count, mask = call.mask;
        const auto* list = reinterpret_cast<const EdgeList*>(listRaw);
        const auto* set = reinterpret_cast<const EdgeSet*>(setRaw);
        if (!engine::ptr::Readable(set) || !engine::ptr::Readable(sph, 16)
            || !engine::ptr::Readable(list)) return;
        const uint32_t scnt0 = set->count;
        const EdgeSetEntry* items = set->items;
        const float* ss = set->sphere;
        TO1_LOG("edgeprobe: gather n=%u setcount=%u mask=%08x sphere %.2f %.2f %.2f r%.2f setsphere %.2f %.2f %.2f r%.2f",
            count, scnt0, mask, sph[0], sph[1], sph[2], sph[3], ss[0], ss[1], ss[2], ss[3]);

        const EdgeListEntry* ent = list->entries;
        uint32_t ln = list->count;
        if (ln > kMaxListed) ln = kMaxListed;
        uint32_t lnv = 0;
        for (uint32_t i = 0; i < ln && ent && engine::ptr::Readable(ent + i); ++i) {
            lnv = i + 1;
            const EdgeRecord* raw = ent[i].edge;
            const uint8_t* b = EpRawBase(reinterpret_cast<const uint8_t*>(raw));
            EpNoteBase(b);
            if (i < kMaxLineEdges && b) EpEdgeLine("ret", raw, b, -1);
        }

        uint32_t scnt = scnt0;
        if (scnt > kMaxListed) scnt = kMaxListed;
        uint32_t scv = 0;
        for (uint32_t i = 0; i < scnt && items && engine::ptr::Readable(items + i); ++i) {
            scv = i + 1;
            EpNoteBase(EpRawBase(reinterpret_cast<const uint8_t*>(items[i].edge)));
        }
        ln = lnv;
        scnt = scv;

        for (int k = 0; k < g_nb; ++k) {
            const uint8_t* base = g_base[k].base;
            const int N = g_base[k].n;
            int within = 0, inret = 0, inset = 0, miss = 0;
            for (int j = 0; j < N; ++j) {
                const auto* r = reinterpret_cast<const EdgeRecord*>(base) + j;
                const float mid[3] = {
                    (r->start[0] + r->end[0]) * 0.5f,
                    (r->start[1] + r->end[1]) * 0.5f,
                    (r->start[2] + r->end[2]) * 0.5f,
                };
                if (engine::math::SqDistance(mid, sph) > sph[3] * sph[3]) continue;
                within++;
                int ir = 0, is = 0;
                for (uint32_t i = 0; i < ln && ent; ++i)
                    if (ent[i].edge == r) { ir = 1; break; }
                for (uint32_t i = 0; i < scnt && items && !is; ++i)
                    if (items[i].edge == r) is = 1;
                inret += ir;
                inset += is;
                if (!ir && miss < kMaxMissingLines) { miss++; EpEdgeLine("miss", r, base, is); }
            }
            TO1_LOG("edgeprobe: near base %p records %d within sphere %d, returned %d, in set %d",
                static_cast<const void*>(base), N, within, inret, inset);
        }
    }

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;

        // The site may live in the game exe or - when the mod replaced that
        // function - in this mod's own module: hook whichever carries the bytes.
        void* site = nullptr;
        for (const uintptr_t module : { engine::exe::GameModule(), engine::exe::OwnModule() }) {
            if (!module) continue;
            uint8_t* s = reinterpret_cast<uint8_t*>(module + addresses::kEdgeProbeSite);
            Utility::memory::Pattern pat(Patterns::NearbyEdgeGatherExit);
            if (pat.find(s, Patterns::NearbyEdgeGatherExit.size) == s) {
                site = s;
                break;
            }
        }
        if (!site) {
            TO1_LOG("HOOK FAIL edgeprobe: GatherEdgesSphereUnsorted exit differs, not installed");
            return;
        }
        const auto hook = Utility::MakeMidHook(site, HookBody, L"edgeprobe", L"EdgeGather");
        if (!hook) { TO1_LOG("HOOK FAIL edgeprobe: mid-hook failed"); return; }
        TO1_LOG("edgeprobe: installed (log is written while t2r-edgeprobe.txt exists next to the exe)");
    }

} // namespace engine::edge_probe

#else

namespace engine::edge_probe {
    void Install() {}
    void Gather(const GatherCall&) {}
}

#endif
