// holster-trace.cpp - the gated data half of holster_trace.c: the private
// holster_sids.h name table, the event ring and the paired-move window dump.
//
// The engine-site stubs / native wrappers report through Note() with their args
// and return address; this module records and prints them. The two other halves
// live behind the seam in holster-trace-internal.hpp:
//
//   holster-trace-sites.cpp   symbol resolution + the engine-entry mid hooks
//   holster-trace-natives.cpp the DC native handler thunks
//
// Log "htr:" / "htr~". Not runtime-verified.

#include "gameplay/diag/holster-trace.hpp"

#include <atomic>
#include <cstdint>
#include "gameplay/diag/holster-trace-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/diag/backtrace.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <iterator>

// ---- the private SID table (gated) ----
#if __has_include("holster_sids.h")
#include "holster_sids.h"
#else
#define HTR_HSID_N 1
static const uint64_t HTR_HSID[1] = { 0 };
#endif

namespace gameplay::holster_trace {

    namespace {

        using detail::Kind;

        // HK_NAME: indexed by Kind.
        const char* const kKindName[detail::kKindCount] = { "?", "PutInHolster", "PutWeaponInHolster", "ReparentWeapons", "npc-grip-holster/unholster",
            "npc-grip-set", "npc-holster-gesture", "npc-unholster-gesture", "npc-quick/slow-holster-gesture", "player-begin-holster",
            "HolsterFromAnimActionPhase1", "HolsterFromAnimActionPhase2", "Holster-state-request", "item-state-request(other)", "HolsterAnimAction-body",
            "HolsterAnimAction-begin", "anim-event", "weapon-attach", "native", "winmm-give", "overlay-lookup", "peer-weapon", "own-held", "puppet-weapon", "MOVE" };
        static_assert(std::size(kKindName) == detail::kKindCount);

        // ---- the ring -----------------------------------------------------------
        constexpr int kStackDepth = 10;        // symbolized frames kept per record
        constexpr int kBacktraceMax = 11;      // frames captured (one is dropped)
        constexpr std::uint64_t kDumpHalfMs = 1500;  // paired-move window is +/- this
        constexpr std::uint64_t kPrintMinMs = 25;    // rate-limited print
        constexpr int kMaxLines = 400000;

        struct Rec {
            std::atomic<std::int64_t> seq{ 0 };   // written last (release); 0 = empty / being written
            uint64_t frame;
            uint64_t ms;
            Kind kind;
            int8_t body;
            detail::TraceFlags fl;
            uint64_t a[4];
            uint64_t stk[kStackDepth];
        };
        Rec g_ring[kRing];
        std::atomic<std::int64_t> g_seq{ 0 };   // monotonic ticket
        int g_lines = 0;
        uint64_t g_lastPrint = 0;

        // The paired-move window being watched.
        struct Move {
            uint32_t uid = 0;
            uint64_t start = 0;
            uint64_t dumpAt = 0;
            bool pending = false;
        } g_mv;

        void Print(const Rec& e, const char* tag)
        {
            if (!e.seq) return;
            char st[400];
            size_t l = 0;
            st[0] = 0;
            for (int i = 0; i < kStackDepth && e.stk[i] && l + 40 < sizeof st; ++i) {
                char sy[96];
                detail::Symbolize(e.stk[i], sy, sizeof sy);
                l += static_cast<size_t>(std::snprintf(st + l, sizeof st - l, " %s", sy));
            }
            TO1_LOG("%s #%lld f%llu %llu ms %s body %d fl %u a %llx %llx %llx %llx |%s",
                tag, static_cast<long long>(e.seq), static_cast<unsigned long long>(e.frame),
                static_cast<unsigned long long>(e.ms), KindName(static_cast<int>(e.kind)), e.body, e.fl,
                static_cast<unsigned long long>(e.a[0]), static_cast<unsigned long long>(e.a[1]),
                static_cast<unsigned long long>(e.a[2]), static_cast<unsigned long long>(e.a[3]), st);
        }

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
        return kind >= 0 && kind < detail::kKindCount ? kKindName[kind] : "?";
    }

    void Note(int kind, int body, uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t ra) noexcept
    {
        if (!On()) return;
        const std::int64_t ticket = g_seq.fetch_add(1, std::memory_order_relaxed) + 1;
        Rec& e = g_ring[static_cast<uint32_t>(ticket) % kRing];
        e.seq.store(0, std::memory_order_relaxed);
        e.frame = engine::frame::Count();
        e.ms = detail::NowMs();
        e.kind = kind >= 0 && kind < detail::kKindCount ? static_cast<Kind>(kind) : Kind::kUnknown;
        e.body = static_cast<int8_t>(body);
        e.fl = detail::kFlagNone;
        e.a[0] = a0; e.a[1] = a1; e.a[2] = a2; e.a[3] = a3;
        void* bt[kBacktraceMax];
        const int n = engine::diag::CaptureStack(bt, kBacktraceMax);
        for (int i = 0; i < kStackDepth; ++i) e.stk[i] = i + 1 < n ? reinterpret_cast<uint64_t>(bt[i + 1]) : 0;
        if (ra) e.stk[0] = ra;
        e.seq.store(ticket, std::memory_order_release);   // publish
    }

    void Tick(uint64_t nowMs)
    {
        if (!On()) return;
        const uint64_t now = nowMs ? nowMs : detail::NowMs();
        InstallSites();
        WrapNatives();

        // paired-move window: track the pair start and dump [-1.5 s, +1.5 s]
        if (net::anim::paired::Active()) {
            const auto& ps = net::anim::paired::Get();
            if (ps.uid && ps.uid != g_mv.uid) {
                g_mv.uid = ps.uid;
                g_mv.start = now;
                g_mv.pending = true;
                g_mv.dumpAt = now + kDumpHalfMs;
                TO1_LOG("htr: MOVE u%08x role %d att %d vic %d move %llx - dump begin (-1.5 s .. +1.5 s)",
                    ps.uid, ps.role, ps.att, ps.vic, static_cast<unsigned long long>(ps.move));
            }
        }
        if (g_mv.pending && now >= g_mv.dumpAt) {
            g_mv.pending = false;
            const std::int64_t top = g_seq.load(std::memory_order_acquire);
            const uint64_t from = g_mv.start > kDumpHalfMs ? g_mv.start - kDumpHalfMs : 0, to = g_mv.start + kDumpHalfMs;
            for (std::int64_t q = top - kRing + 1; q <= top; ++q) {
                if (q <= 0) continue;
                const Rec& e = g_ring[static_cast<uint32_t>(q) % kRing];
                if (e.seq.load(std::memory_order_acquire) != q) continue;
                if (e.ms < from || e.ms > to) continue;
                Print(e, "htr:");
            }
            TO1_LOG("htr: MOVE u%08x dump end", g_mv.uid);
        }

        // rate-limited print of the new records (at most ~40/s)
        const std::int64_t top = g_seq.load(std::memory_order_acquire);
        static std::int64_t last = 0;
        if (top == last || now < g_lastPrint + kPrintMinMs) return;
        g_lastPrint = now;
        for (std::int64_t q = last + 1; q <= top && g_lines < kMaxLines; ++q) {
            const Rec& e = g_ring[static_cast<uint32_t>(q) % kRing];
            if (e.seq.load(std::memory_order_acquire) != q) continue;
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
