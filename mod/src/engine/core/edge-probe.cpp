// edge-probe.cpp - NearbyEdgeMgr::GatherEdgesSphereUnsorted exit probe
// (port of tools/ext/edgeprobe.c). Reads the FEATURE_DB edge arrays the engine
// really sees and logs whether our appended records (index >= 1188) are gathered.
//
// The ext is written for this same game build. Its site is resolved in the game
// exe first - and, because a later ext patch may hook a function the mod itself
// replaced, the same RVA is also tried in this mod's own module: whichever module
// carries the expected instruction bytes is hooked.
//
// Dev only (`T2R_RELEASE` installs nothing), gated on `t2r-edgeprobe.txt`.

#include "engine/core/edge-probe.hpp"

#include "engine/core/flag.hpp"
#include "engine/core/memory.hpp"
#include "engine/core/ptr.hpp"
#include "log.hpp"

#ifndef T2R_RELEASE

#include <windows.h>

#include <cstring>

namespace engine::edge_probe {

    namespace {

        // exe+0xa8682d: the exit `mov eax, r15d; vzeroupper` + the next insns
        constexpr uintptr_t kSiteRva = 0xa8682d;
        const uint8_t kExpect[14] = { 0x41, 0x8b, 0xc7, 0xc5, 0xf8, 0x77,
                                     0x48, 0x8b, 0x8c, 0x24, 0xa0, 0x00, 0x00, 0x00 };

        bool EpOn()
        {
            static uint64_t at = 0;
            static int v = 0;
            const uint64_t now = GetTickCount64();
            if (!at || now - at > 60) {
                at = now;
                v = engine::flag::Present("t2r-edgeprobe.txt") ? 1 : 0;
            }
            return v != 0;
        }

        bool EpOk(const void* p, size_t n)
        {
            return p && n && engine::ptr::Readable(reinterpret_cast<uintptr_t>(p), n);
        }

        struct Base { const uint8_t* base; int n; };
        Base g_base[8];
        int g_nb = 0;

        const uint8_t* EpRawBase(const uint8_t* raw)
        {
            for (int i = 0; i < g_nb; ++i) {
                const uint8_t* b = g_base[i].base;
                if (raw >= b && raw < b + static_cast<size_t>(g_base[i].n) * 64
                    && (static_cast<size_t>(raw - b) & 63) == 0) return b;
            }
            if (!EpOk(raw, 64)) return nullptr;
            const uint16_t idx = *reinterpret_cast<const uint16_t*>(raw + 62);
            return raw - static_cast<size_t>(idx) * 64;
        }

        void EpNoteBase(const uint8_t* base)
        {
            if (!base) return;
            for (int i = 0; i < g_nb; ++i)
                if (g_base[i].base == base) return;
            if (g_nb >= 8) return;
            int n = 0;
            while (n < 65535 && EpOk(base + static_cast<size_t>(n) * 64, 64)
                   && *reinterpret_cast<const uint16_t*>(base + static_cast<size_t>(n) * 64 + 62)
                          == static_cast<uint16_t>(n)) n++;
            g_base[g_nb].base = base;
            g_base[g_nb].n = n;
            g_nb++;
            TO1_LOG("edgeprobe: base %p contiguous records %d (index field 0..%d)%s",
                static_cast<const void*>(base), n, n - 1,
                n > 1188 ? " - records 1188.. are in memory"
                        : n == 1188 ? " - EXACTLY 1188: the appended range is NOT reachable" : "");
            if (n > 0) {
                const uint8_t* r = base + static_cast<size_t>(n - 1) * 64;
                TO1_LOG("edgeprobe: base %p last record idx %d flags %02x %02x %02x %02x p0 %.2f %.2f %.2f p1 %.2f %.2f %.2f",
                    static_cast<const void*>(base), n - 1, r[48], r[49], r[50], r[51],
                    *reinterpret_cast<const float*>(r), *reinterpret_cast<const float*>(r + 4),
                    *reinterpret_cast<const float*>(r + 8), *reinterpret_cast<const float*>(r + 12),
                    *reinterpret_cast<const float*>(r + 16), *reinterpret_cast<const float*>(r + 20));
            }
        }

        void EpEdgeLine(const char* tag, const uint8_t* raw, const uint8_t* base, int inset)
        {
            const float* f = reinterpret_cast<const float*>(raw);
            TO1_LOG("edgeprobe: %s raw %p base %p idx %u flags %02x %02x %02x %02x p0 %.2f %.2f %.2f p1 %.2f %.2f %.2f nf %.2f %.2f %.2f%s",
                tag, static_cast<const void*>(raw), static_cast<const void*>(base),
                *reinterpret_cast<const uint16_t*>(raw + 62), raw[48], raw[49], raw[50], raw[51],
                f[0], f[1], f[2], f[3], f[4], f[5], f[9], f[10], f[11],
                inset < 0 ? "" : inset ? " inset" : " NOT-in-set");
        }

        volatile LONG g_busy = 0;
        uint64_t g_last = 0;

        void HookBody(SafetyHookContext& ctx)
        {
            if (!EpOn()) return;
            const uint64_t now = GetTickCount64();
            if (now < g_last + 500 || InterlockedCompareExchange(&g_busy, 1, 0) != 0) return;

            const uint8_t* list = reinterpret_cast<const uint8_t*>(ctx.rsi);
            const uint8_t* set = EpOk(reinterpret_cast<void*>(ctx.rsp + 0x40), 8)
                ? *reinterpret_cast<const uint8_t* const*>(ctx.rsp + 0x40) : nullptr;
            const float* sph = EpOk(reinterpret_cast<void*>(ctx.rsp + 0x30), 16)
                ? reinterpret_cast<const float*>(ctx.rsp + 0x30) : nullptr;
            Gather(list, set, sph, static_cast<uint32_t>(ctx.r15), static_cast<uint32_t>(ctx.r13));

            g_last = GetTickCount64();
            if (g_last - now > 50) TO1_LOG("edgeprobe: report took %u ms", static_cast<unsigned>(g_last - now));
            InterlockedExchange(&g_busy, 0);
        }

    } // namespace

    void Gather(const uint8_t* list, const uint8_t* set, const float* sph, uint32_t count, uint32_t mask)
    {
        if (!EpOk(set, 0x50) || !EpOk(sph, 16) || !EpOk(list, 16)) return;
        const uint32_t scnt0 = *reinterpret_cast<const uint32_t*>(set);
        const uint8_t* items = *reinterpret_cast<const uint8_t* const*>(set + 8);
        const float* ss = reinterpret_cast<const float*>(set + 0x40);
        TO1_LOG("edgeprobe: gather n=%u setcount=%u mask=%08x sphere %.2f %.2f %.2f r%.2f setsphere %.2f %.2f %.2f r%.2f",
            count, scnt0, mask, sph[0], sph[1], sph[2], sph[3], ss[0], ss[1], ss[2], ss[3]);

        const uint8_t* ent = *reinterpret_cast<const uint8_t* const*>(list + 8);
        uint32_t ln = *reinterpret_cast<const uint32_t*>(list);
        if (ln > 4096) ln = 4096;
        uint32_t lnv = 0;
        for (uint32_t i = 0; i < ln && ent && EpOk(ent + static_cast<size_t>(i) * 32, 32); ++i) {
            lnv = i + 1;
            const uint8_t* raw = *reinterpret_cast<const uint8_t* const*>(ent + static_cast<size_t>(i) * 32);
            const uint8_t* b = EpRawBase(raw);
            EpNoteBase(b);
            if (i < 24 && b) EpEdgeLine("ret", raw, b, -1);
        }

        uint32_t scnt = scnt0;
        if (scnt > 4096) scnt = 4096;
        uint32_t scv = 0;
        for (uint32_t i = 0; i < scnt && items && EpOk(items + static_cast<size_t>(i) * 64, 8); ++i) {
            scv = i + 1;
            EpNoteBase(EpRawBase(*reinterpret_cast<const uint8_t* const*>(items + static_cast<size_t>(i) * 64)));
        }
        ln = lnv;
        scnt = scv;

        for (int k = 0; k < g_nb; ++k) {
            const uint8_t* base = g_base[k].base;
            const int N = g_base[k].n;
            int within = 0, inret = 0, inset = 0, miss = 0;
            for (int j = 0; j < N; ++j) {
                const uint8_t* r = base + static_cast<size_t>(j) * 64;
                const float* f = reinterpret_cast<const float*>(r);
                const float mx = (f[0] + f[3]) * 0.5f, my = (f[1] + f[4]) * 0.5f, mz = (f[2] + f[5]) * 0.5f;
                const float dx = mx - sph[0], dy = my - sph[1], dz = mz - sph[2];
                if (dx * dx + dy * dy + dz * dz > sph[3] * sph[3]) continue;
                within++;
                int ir = 0, is = 0;
                for (uint32_t i = 0; i < ln && ent; ++i)
                    if (*reinterpret_cast<const uint8_t* const*>(ent + static_cast<size_t>(i) * 32) == r) { ir = 1; break; }
                for (uint32_t i = 0; i < scnt && items && !is; ++i)
                    if (*reinterpret_cast<const uint8_t* const*>(items + static_cast<size_t>(i) * 64) == r) is = 1;
                inret += ir;
                inset += is;
                if (!ir && miss < 8) { miss++; EpEdgeLine("miss", r, base, is); }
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
        HMODULE mods[2] = { GetModuleHandleW(nullptr), nullptr };
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(reinterpret_cast<uintptr_t>(&Install)), &mods[1]);
        void* site = nullptr;
        for (HMODULE m : mods) {
            if (!m) continue;
            uint8_t* s = reinterpret_cast<uint8_t*>(m) + kSiteRva;
            if (!EpOk(s, sizeof kExpect)) continue;
            if (std::memcmp(s, kExpect, sizeof kExpect) != 0) continue;
            site = s;
            break;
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
    void Gather(const uint8_t*, const uint8_t*, const float*, uint32_t, uint32_t) {}
}

#endif
