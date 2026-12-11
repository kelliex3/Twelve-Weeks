// holster-trace.cpp - the gated data half of holster_trace.c: the private
// holster_sids.h name table, the event ring, symbol resolution and the
// paired-move window dump.
//
// The engine-site stubs / native wrappers of the ext install through the engine
// hook layer and call Note() with their args and return address; this module
// records and prints them. Log "htr:" / "htr~". Not runtime-verified.

#include "gameplay/diag/holster-trace.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

// ---- the private SID table (gated) ----
#if __has_include("holster_sids.h")
#include "holster_sids.h"
#else
#define HTR_HSID_N 1
static const uint64_t HTR_HSID[1] = { 0 };
#endif

namespace gameplay::holster_trace {

    namespace {

        constexpr int kHK_N = 25;
        const char* const kHKName[kHK_N] = { "?", "PutInHolster", "PutWeaponInHolster", "ReparentWeapons", "npc-grip-holster/unholster",
            "npc-grip-set", "npc-holster-gesture", "npc-unholster-gesture", "npc-quick/slow-holster-gesture", "player-begin-holster",
            "HolsterFromAnimActionPhase1", "HolsterFromAnimActionPhase2", "Holster-state-request", "item-state-request(other)", "HolsterAnimAction-body",
            "HolsterAnimAction-begin", "anim-event", "weapon-attach", "native", "winmm-give", "overlay-lookup", "peer-weapon", "own-held", "puppet-weapon", "MOVE" };

        struct Rec {
            volatile LONG64 seq;    // written last; 0 = empty / being written
            uint64_t frame;
            uint64_t ms;
            uint16_t kind;
            int8_t body;
            uint8_t fl;
            uint64_t a[4];
            uint64_t stk[10];
        };
        Rec g_ring[kRing];
        volatile LONG64 g_seq = 0;
        uint64_t g_lo[2] = {}, g_hi[2] = {};   // code ranges: exe, our module
        struct ExtSym { uint64_t a; const char* name; } g_ext[64];
        int g_extN = 0;
        int g_lines = 0;
        uint64_t g_lastPrint = 0;
        struct Move { uint32_t uid = 0; uint64_t start = 0, dumpAt = 0; int pending = 0; } g_mv;

        uint64_t NowMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        void Ranges()
        {
            if (g_lo[0]) return;
            HMODULE exe = GetModuleHandleW(nullptr), self = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(reinterpret_cast<uintptr_t>(&Ranges)), &self);
            g_lo[0] = reinterpret_cast<uint64_t>(exe); g_hi[0] = g_lo[0] + 0x8000000ull;
            g_lo[1] = reinterpret_cast<uint64_t>(self); g_hi[1] = g_lo[1] + 0x8000000ull;
        }

        void Sym(uint64_t a, char* out, size_t n)
        {
            Ranges();
            for (int k = 0; k < 2; ++k) {
                if (a < g_lo[k] || a >= g_hi[k]) continue;
                if (k == 1) {
                    const char* best = nullptr;
                    uint64_t bo = 0;
                    for (int i = 0; i < g_extN; ++i)
                        if (g_ext[i].a <= a && a - g_ext[i].a < 0x6000 && g_ext[i].a > bo) { bo = g_ext[i].a; best = g_ext[i].name; }
                    if (best) std::snprintf(out, n, "mod+%llx(~%s+%llx)", static_cast<unsigned long long>(a - g_lo[1]), best,
                        static_cast<unsigned long long>(a - bo));
                    else std::snprintf(out, n, "mod+%llx", static_cast<unsigned long long>(a - g_lo[1]));
                } else {
                    std::snprintf(out, n, "exe+%llx", static_cast<unsigned long long>(a - g_lo[0]));
                }
                return;
            }
            std::snprintf(out, n, "%llx", static_cast<unsigned long long>(a));
        }

        void Print(const Rec& e, const char* tag)
        {
            if (!e.seq) return;
            char st[400];
            size_t l = 0;
            st[0] = 0;
            for (int i = 0; i < 10 && e.stk[i] && l + 40 < sizeof st; ++i) {
                char sy[96];
                Sym(e.stk[i], sy, sizeof sy);
                l += static_cast<size_t>(std::snprintf(st + l, sizeof st - l, " %s", sy));
            }
            TO1_LOG("%s #%lld f%llu %llu ms %s body %d fl %u a %llx %llx %llx %llx |%s",
                tag, static_cast<long long>(e.seq), static_cast<unsigned long long>(e.frame),
                static_cast<unsigned long long>(e.ms), KindName(e.kind), e.body, e.fl,
                static_cast<unsigned long long>(e.a[0]), static_cast<unsigned long long>(e.a[1]),
                static_cast<unsigned long long>(e.a[2]), static_cast<unsigned long long>(e.a[3]), st);
        }

        // ---- trace-only hooks on the engine entries (ext HTR_SITES) ----
        struct Site { uintptr_t rva; uint8_t len, kind; uint8_t b[24]; };
        const Site kSites[] = {
            { 0x1168060, 14, 1, { 0x4d, 0x85, 0xc0, 0x0f, 0x84, 0, 0, 0, 0, 0x4c, 0x8b, 0xdc, 0x56, 0x57 } },
            { 0xbdd9d0, 20, 2, { 0x48, 0x85, 0xd2, 0x0f, 0x84, 0, 0, 0, 0, 0x55, 0x56, 0x57, 0x48, 0x8d, 0xac, 0x24, 0x60, 0xff, 0xff, 0xff } },
            { 0xafc740, 17, 3, { 0x40, 0x53, 0x56, 0x57, 0x41, 0x54, 0x41, 0x56, 0x41, 0x57, 0x48, 0x81, 0xec, 0xf8, 0x03, 0x00, 0x00 } },
            { 0x680f90, 15, 4, { 0x48, 0x89, 0x5c, 0x24, 0x10, 0x48, 0x89, 0x6c, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20 } },
            { 0x67e230, 15, 5, { 0x48, 0x89, 0x5c, 0x24, 0x18, 0x48, 0x89, 0x74, 0x24, 0x20, 0x57, 0x41, 0x56, 0x41, 0x57 } },
            { 0x67f230, 15, 6, { 0x40, 0x53, 0x56, 0x57, 0x41, 0x54, 0x41, 0x56, 0x48, 0x81, 0xec, 0x00, 0x01, 0x00, 0x00 } },
            { 0x67f890, 15, 7, { 0x40, 0x53, 0x56, 0x57, 0x41, 0x54, 0x41, 0x56, 0x48, 0x81, 0xec, 0x00, 0x01, 0x00, 0x00 } },
            { 0x6800a0, 14, 8, { 0x48, 0x89, 0x5c, 0x24, 0x10, 0x48, 0x89, 0x6c, 0x24, 0x18, 0x56, 0x57, 0x41, 0x56 } },
        };
        constexpr int kSiteN = static_cast<int>(sizeof kSites / sizeof *kSites);
        bool g_sitesDone = false;

        void SiteHook(SafetyHookContext& ctx)
        {
            if (!On()) return;
            const uint8_t* exe = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
            int site = -1;
            for (int i = 0; i < kSiteN; ++i)
                if (ctx.rip == reinterpret_cast<uint64_t>(exe) + kSites[i].rva) { site = i; break; }
            if (site < 0) return;
            // rcx / rdx / r8 / r9 = the entry's args (this + 3, or the specific ones)
            Note(kSites[site].kind, -2, ctx.rcx, ctx.rdx, ctx.r8, ctx.r9, ctx.rip);
        }

        // ---- the traced DC natives (ext HTR_NAT_NAME) ----
        using DcCallFn = DcValue(__fastcall*)(int argc, DcValue* argv, uint64_t sec);
        constexpr int kNatN = 16;
        const char* const kNatName[kNatN] = {
            "holster-player-weapon", "holster-player-weapon-instantly", "holster-player-weapon-physically",
            "player-instant-draw-weapon-by-name", "player-instant-draw-weapon", "player-draw-weapon-by-name",
            "npc-holster-weapon", "holster-npc-weapon-physically", "player-disable-unholstering",
            "player-disable-melee-unholster", "player-disable-auto-unholster", "give-player-weapon",
            "cancel-melee-action", "npc-give-weapon", "npc-destroy-weapon", "holster-pistol-for-crafting",
        };
        DcCallFn g_natOrig[kNatN] = {};
        int g_natWrapped = 0;
        bool g_natLogged = false;

        template <int I>
        DcValue __fastcall NatThunk(int argc, DcValue* argv, uint64_t sec)
        {
            DcValue ret = g_natOrig[I](argc, argv, sec);
            static uint64_t lastMs[kNatN] = {};
            const uint64_t now = NowMs();
            // the unholster disables are re-asserted every frame: keep one
            if (I >= 8 && I <= 10 && now - lastMs[I] < 30) return ret;
            lastMs[I] = now;
            const uint64_t a0 = argc > 0 && argv ? argv->val[0] : 0;
            const uint64_t a1 = argc > 1 && argv ? argv->val[1] : 0;
            Note(18 /* native */, -1, static_cast<uint64_t>(I), a0, a1, ret.val[0], 0);
            return ret;
        }

        const DcCallFn kThunks[kNatN] = {
            &NatThunk<0>, &NatThunk<1>, &NatThunk<2>, &NatThunk<3>, &NatThunk<4>, &NatThunk<5>, &NatThunk<6>, &NatThunk<7>,
            &NatThunk<8>, &NatThunk<9>, &NatThunk<10>, &NatThunk<11>, &NatThunk<12>, &NatThunk<13>, &NatThunk<14>, &NatThunk<15>,
        };

    } // namespace

    bool On() noexcept
    {
#ifdef TO1_RELEASE
        return engine::flag::Present("t2r-trace-holster.txt");
#else
        return !engine::flag::Present("t2r-no-trace-holster.txt");
#endif
    }

    bool IsHolsterAnim(uint64_t sid) noexcept
    {
        if (!sid) return false;
        int lo = 0, hi = HTR_HSID_N - 1;
        while (lo <= hi) {
            const int m = (lo + hi) >> 1;
            if (HTR_HSID[m] == sid) return true;
            if (HTR_HSID[m] < sid) lo = m + 1; else hi = m - 1;
        }
        return false;
    }

    const char* KindName(int kind) noexcept
    {
        return kind >= 0 && kind < kHK_N ? kHKName[kind] : "?";
    }

    void RegisterSymbol(void* fn, const char* name) noexcept
    {
        if (g_extN < 64) { g_ext[g_extN].a = reinterpret_cast<uint64_t>(fn); g_ext[g_extN].name = name; ++g_extN; }
    }

    void InstallSites()
    {
#ifdef TO1_RELEASE
        return;   // dev only (ext: not installed in T2R_RELEASE)
#else
        if (g_sitesDone) return;
        g_sitesDone = true;
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        int ok = 0;
        for (const Site& st : kSites) {
            uint8_t* s = exe + st.rva;
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(s), st.len)
                || std::memcmp(s, st.b, st.len) != 0) {
                TO1_LOG("htr: site exe+%x differs, not hooked", static_cast<unsigned>(st.rva));
                continue;
            }
            if (Utility::MakeMidHook(s, SiteHook, L"holster_trace", L"HtrSite")) ++ok;
        }
        TO1_LOG("htr: %d of %d engine sites hooked (args recorded, the engine function runs unchanged)", ok, kSiteN);
#endif
    }

    void WrapNatives()
    {
        if (g_natWrapped == kNatN) return;
        int n = 0;
        char miss[400];
        int q = 0;
        miss[0] = 0;
        for (int i = 0; i < kNatN; ++i) {
            if (g_natOrig[i]) { ++n; continue; }
            DcValue* rec = const_cast<DcValue*>(DcManager::Lookup(SID(kNatName[i])));
            DcCallFn fn = rec ? reinterpret_cast<DcCallFn>(rec->val[SCRIPT_FUNC_INDEX]) : nullptr;
            if (!fn || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(fn), 1)) {
                q += std::snprintf(miss + q, sizeof miss - static_cast<size_t>(q), " %s", kNatName[i]);
                continue;
            }
            DWORD old = 0;
            if (!VirtualProtect(&rec->val[SCRIPT_FUNC_INDEX], 8, PAGE_READWRITE, &old)) continue;
            g_natOrig[i] = fn;
            rec->val[SCRIPT_FUNC_INDEX] = reinterpret_cast<uint64_t>(kThunks[i]);
            VirtualProtect(&rec->val[SCRIPT_FUNC_INDEX], 8, old, &old);
            ++n;
        }
        if (!g_natLogged && n == kNatN) {
            g_natLogged = true;
            TO1_LOG("htr: %d of %d natives wrapped", n, kNatN);
        }
        g_natWrapped = n;
    }

    void Note(int kind, int body, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t ra) noexcept
    {
        if (!On()) return;
        Rec& e = g_ring[static_cast<uint32_t>(InterlockedIncrement64(&g_seq)) % kRing];
        e.seq = 0;
        e.frame = engine::frame::Count();
        e.ms = NowMs();
        e.kind = static_cast<uint16_t>(kind);
        e.body = static_cast<int8_t>(body);
        e.fl = 0;
        e.a[0] = a0; e.a[1] = a1; e.a[2] = a2; e.a[3] = a3;
        void* bt[11];
        const USHORT n = RtlCaptureStackBackTrace(1, 11, bt, nullptr);
        for (int i = 0; i < 10; ++i) e.stk[i] = i + 1 < n ? reinterpret_cast<uint64_t>(bt[i + 1]) : 0;
        if (ra) e.stk[0] = ra;
        InterlockedExchange64(&e.seq, static_cast<LONG64>(g_seq));
    }

    void Tick(uint64_t nowMs)
    {
        if (!On()) return;
        const uint64_t now = nowMs ? nowMs : NowMs();
        InstallSites();
        WrapNatives();

        // paired-move window: track the pair start and dump [-1.5 s, +1.5 s]
        if (net::anim::paired::Active()) {
            const auto& ps = net::anim::paired::Get();
            if (ps.uid && ps.uid != g_mv.uid) {
                g_mv.uid = ps.uid;
                g_mv.start = now;
                g_mv.pending = 1;
                g_mv.dumpAt = now + 1500;
                TO1_LOG("htr: MOVE u%08x role %d att %d vic %d move %llx - dump begin (-1.5 s .. +1.5 s)",
                    ps.uid, ps.role, ps.att, ps.vic, static_cast<unsigned long long>(ps.move));
            }
        }
        if (g_mv.pending && now >= g_mv.dumpAt) {
            g_mv.pending = 0;
            const LONG64 top = g_seq;
            const uint64_t from = g_mv.start > 1500 ? g_mv.start - 1500 : 0, to = g_mv.start + 1500;
            for (LONG64 q = top - kRing + 1; q <= top; ++q) {
                if (q <= 0) continue;
                const Rec& e = g_ring[static_cast<uint32_t>(q) % kRing];
                if (e.seq != q) continue;
                if (e.ms < from || e.ms > to) continue;
                Print(e, "htr:");
            }
            TO1_LOG("htr: MOVE u%08x dump end", g_mv.uid);
        }

        // rate-limited print of the new records (at most ~40/s)
        const LONG64 top = g_seq;
        static LONG64 last = 0;
        if (top == last || now < g_lastPrint + 25) return;
        g_lastPrint = now;
        for (LONG64 q = last + 1; q <= top && g_lines < 400000; ++q) {
            const Rec& e = g_ring[static_cast<uint32_t>(q) % kRing];
            if (e.seq != q) continue;
            Print(e, "htr~");
        }
        last = top;
    }

    void Reset()
    {
        std::memset(g_ring, 0, sizeof g_ring);
        g_seq = 0;
        g_lines = 0;
        g_lastPrint = 0;
        g_mv = Move{};
    }

} // namespace gameplay::holster_trace
