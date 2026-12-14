#pragma once

#include <windows.h>

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

#include "engine/core/time/perf.hpp"
#include "engine/core/time/frame.hpp"

// Ported from tools/ext/t2r-ext.c's IsBadReadPtr guards, which every feature used before
// touching an engine pointer it did not own. VirtualQuery answers the same question
// ("is [p, p+bytes) committed, readable memory?") without the deprecated API's
// exception-swallowing behaviour.
//
// The ext's bad-write CACHE sits in front of it: a queried span's answer is reused for
// BW_SERVE_MS (a hit inside BW_TTL_MS is "fresh", between TTL and serve is "stale"),
// a cached span asked for after that is "aged" (re-queried), an unseen one "cold".
// A worker thread proactively re-validates every region a caller used in the last
// BW_IDLE_MS once its answer is BW_REFRESH_MS old, so a used region never ages into
// a synchronous query. Its detail counters feed perf30b.
//
// This is a guard, not a lock: the region can be freed or re-protected between the
// answer and the dereference (TOCTOU). It fails closed for the common case; the
// reactive layer for the races it cannot catch is engine/core/diag/fault-guard.

namespace engine::ptr {

    // Is [p, p+bytes) inside [base, base+size)? Subtracts instead of adding,
    // so neither p + bytes nor base + size can wrap around.
    inline bool SpanWithin(uintptr_t p, size_t bytes, uintptr_t base, size_t size)
    {
        return p >= base && p - base <= size && bytes <= size - (p - base);
    }

    namespace bw {

        inline constexpr uint64_t kTtlMs     = 250;    // BW_TTL_MS
        inline constexpr uint64_t kServeMs   = 1000;   // BW_SERVE_MS
        inline constexpr uint64_t kIdleMs    = 12000;  // BW_IDLE_MS
        inline constexpr uint64_t kRefreshMs = 400;    // BW_REFRESH_MS

        struct Entry {
            std::atomic<uintptr_t> lo{0}, hi{0};
            std::atomic<bool>      ok{false};
            std::atomic<uint64_t>  at{0}, use{0};
            std::atomic<int>       busy{0};
        };
        inline Entry g_e[256];
        inline std::atomic<int> g_n{0}, g_next{0};
        inline std::atomic<int> g_worker{0};

        enum class Hit { kNone, kAged, kFresh, kStale };

        inline DWORD WINAPI Worker(LPVOID)
        {
            for (;;) {
                Sleep(100);
                const uint64_t now = ::engine::frame::Ms();
                const int n = g_n.load(std::memory_order_relaxed);
                for (int i = 0; i < n; ++i) {
                    Entry& e = g_e[i];
                    const uint64_t at = e.at.load(std::memory_order_relaxed);
                    const uint64_t use = e.use.load(std::memory_order_relaxed);
                    if (!at || now - use > kIdleMs || now - at < kRefreshMs) continue;
                    if (e.busy.exchange(1, std::memory_order_acquire)) continue;
                    engine::perf::BwNote(engine::perf::kBwPro);   // a proactive refresh starts
                    const uintptr_t p = e.lo.load(std::memory_order_relaxed);
                    const uintptr_t q = e.hi.load(std::memory_order_relaxed);
                    MEMORY_BASIC_INFORMATION mbi{};
                    bool ok = false;
                    if (VirtualQuery(reinterpret_cast<const void*>(p), &mbi, sizeof(mbi)))
                        ok = mbi.State == MEM_COMMIT && !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))
                          && SpanWithin(q, 0, reinterpret_cast<uintptr_t>(mbi.BaseAddress), mbi.RegionSize);
                    e.ok.store(ok, std::memory_order_relaxed);
                    e.at.store(now, std::memory_order_relaxed);
                    e.busy.store(0, std::memory_order_release);
                    engine::perf::BwNote(engine::perf::kBwReval);   // one entry re-validated
                }
            }
            return 0;
        }

        inline void EnsureWorker()
        {
            if (g_worker.load(std::memory_order_relaxed)) return;
            if (g_worker.exchange(1)) return;
            HANDLE t = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
            if (t) CloseHandle(t);
            else g_worker.store(0);
        }

        inline Hit Serve(uintptr_t p, size_t n, bool* ok)
        {
            EnsureWorker();
            const uint64_t now = ::engine::frame::Ms();
            const int cnt = g_n.load(std::memory_order_relaxed);
            for (int i = 0; i < cnt; ++i) {
                Entry& e = g_e[i];
                const uintptr_t lo = e.lo.load(std::memory_order_relaxed);
                const uintptr_t hi = e.hi.load(std::memory_order_relaxed);
                if (p < lo || p > hi || n > hi - p) continue;
                const uint64_t at = e.at.load(std::memory_order_relaxed);
                if (!at || now - at > kIdleMs) continue;
                e.use.store(now, std::memory_order_relaxed);
                if (now - at > kServeMs) return Hit::kAged;
                *ok = e.ok.load(std::memory_order_relaxed);
                return now - at > kTtlMs ? Hit::kStale : Hit::kFresh;
            }
            return Hit::kNone;
        }

        inline void Store(uintptr_t p, size_t n, bool ok)
        {
            const uint64_t now = ::engine::frame::Ms();
            const int cnt = g_n.load(std::memory_order_relaxed);
            for (int i = 0; i < cnt; ++i) {
                Entry& e = g_e[i];
                const uintptr_t lo = e.lo.load(std::memory_order_relaxed);
                const uintptr_t hi = e.hi.load(std::memory_order_relaxed);
                if (p >= lo && p <= hi && n <= hi - p) {
                    e.ok.store(ok, std::memory_order_relaxed);
                    e.at.store(now, std::memory_order_relaxed);
                    e.use.store(now, std::memory_order_relaxed);
                    return;
                }
            }
            int idx;
            if (cnt < 256) idx = g_n.fetch_add(1);
            else idx = static_cast<int>(g_next.fetch_add(1)) & 255;
            Entry& e = g_e[idx];
            e.busy.store(1, std::memory_order_acquire);
            e.lo.store(p, std::memory_order_relaxed);
            e.hi.store(p + n, std::memory_order_relaxed);
            e.ok.store(ok, std::memory_order_relaxed);
            e.at.store(now, std::memory_order_relaxed);
            e.use.store(now, std::memory_order_relaxed);
            e.busy.store(0, std::memory_order_release);
        }

        // one synchronous VirtualQuery: timed and attributed to its caller RVA
        inline bool Query(uintptr_t p, size_t bytes, bool write)
        {
            LARGE_INTEGER a, b;
            QueryPerformanceCounter(&a);
            MEMORY_BASIC_INFORMATION mbi{};
            bool res = false;
            if (VirtualQuery(reinterpret_cast<const void*>(p), &mbi, sizeof(mbi))) {
                if (mbi.State == MEM_COMMIT && !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
                    res = SpanWithin(p, bytes, reinterpret_cast<uintptr_t>(mbi.BaseAddress), mbi.RegionSize);
                    if (res && write)
                        res = (mbi.Protect & (PAGE_READONLY | PAGE_EXECUTE_READ)) == 0;
                }
            }
            QueryPerformanceCounter(&b);
            engine::perf::BwQuery(b.QuadPart - a.QuadPart,
                reinterpret_cast<uintptr_t>(__builtin_return_address(0))
                    - reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)));
            return res;
        }

    } // namespace bw

    namespace detail {

        // The bad-write cache in front of one VirtualQuery, shared by the read
        // and write checks.
        inline bool Cached(uintptr_t p, size_t bytes, bool write)
        {
            // A span that wraps around the address space can never be valid;
            // rejecting it also keeps p + n safe when the end is stored.
            if (!p || bytes > UINTPTR_MAX - p) return false;
            bool ok = false;
            switch (bw::Serve(p, bytes, &ok)) {
            case bw::Hit::kFresh: engine::perf::BwNote(engine::perf::kBwFresh); return ok;
            case bw::Hit::kStale: engine::perf::BwNote(engine::perf::kBwStale); return ok;
            case bw::Hit::kAged:  engine::perf::BwNote(engine::perf::kBwAged); break;
            case bw::Hit::kNone:  engine::perf::BwNote(engine::perf::kBwCold); break;
            }
            const bool res = bw::Query(p, bytes, write);
            bw::Store(p, bytes, res);
            return res;
        }

        // One memory region and what it allows.
        struct Region {
            uintptr_t base = 0;
            size_t    size = 0;
            DWORD     protect = 0;
            DWORD     state = 0;
            DWORD     type = 0;
            bool      ok = false;
        };

        inline Region QueryRegion(uintptr_t p)
        {
            Region r;
            if (!p) return r;
            MEMORY_BASIC_INFORMATION mbi{};
            if (!VirtualQuery(reinterpret_cast<const void*>(p), &mbi, sizeof(mbi))) return r;
            r.base = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
            r.size = mbi.RegionSize;
            r.protect = mbi.Protect;
            r.state = mbi.State;
            r.type = mbi.Type;
            r.ok = true;
            return r;
        }

        inline bool IsExecutable(const Region& r)
        {
            if (!r.ok || r.state != MEM_COMMIT || (r.protect & (PAGE_NOACCESS | PAGE_GUARD)))
                return false;
            const DWORD prot = r.protect & 0xff;
            return prot == PAGE_EXECUTE || prot == PAGE_EXECUTE_READ
                || prot == PAGE_EXECUTE_READWRITE || prot == PAGE_EXECUTE_WRITECOPY;
        }

        inline bool Covers(const Region& r, uintptr_t p, size_t bytes)
        {
            return r.ok && SpanWithin(p, bytes, r.base, r.size);
        }

    } // namespace detail

    inline bool Readable(uintptr_t p, size_t bytes)
    {
        return detail::Cached(p, bytes, false);
    }

    // A plausible user-mode pointer: above the null page, inside the 47-bit
    // user address space (the ext's San()).
    inline constexpr uintptr_t kMinUserPointer = 0x10000;
    inline constexpr uintptr_t kMaxUserPointer = 0x7fffffffffffull;
    inline bool Plausible(uintptr_t p) noexcept
    {
        return p >= kMinUserPointer && p <= kMaxUserPointer;
    }

    // What the page table says about the region holding `p` (diagnostics only).
    struct RegionFacts {
        std::uintptr_t base = 0;
        std::size_t    size = 0;
        std::uintptr_t allocationBase = 0;
        DWORD          state = 0, protect = 0, type = 0;
    };
    inline RegionFacts RegionOf(std::uintptr_t p)
    {
        RegionFacts f;
        if (!p) return f;
        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery(reinterpret_cast<const void*>(p), &mbi, sizeof(mbi)))
            return f;
        f.base = reinterpret_cast<std::uintptr_t>(mbi.BaseAddress);
        f.size = mbi.RegionSize;
        f.allocationBase = reinterpret_cast<std::uintptr_t>(mbi.AllocationBase);
        f.state = mbi.State;
        f.protect = mbi.Protect;
        f.type = mbi.Type;
        return f;
    }

    // Typed convenience: is this object pointer readable for `bytes`?
    template <typename T>
    inline bool Readable(const T* p, size_t bytes = sizeof(T))
    {
        return p && Readable(reinterpret_cast<uintptr_t>(p), bytes);
    }

    // Typed array convenience: `count` elements of T at p. The count is checked
    // against the largest representable span first, so the product cannot
    // overflow (callers may still clamp the count for their own reasons).
    template <typename T>
    inline bool ReadableArray(const T* p, size_t count)
    {
        return p && count <= (std::numeric_limits<size_t>::max)() / sizeof(T)
            && Readable(reinterpret_cast<uintptr_t>(p), count * sizeof(T));
    }

    // Typed, validated load: T{} when [p, p+sizeof(T)) is not readable.
    // The one load used by every module (no per-file LoadU32/Load64 copies).
    template <typename T>
    inline T Load(const void* p)
    {
        T v{};
        if (p && Readable(reinterpret_cast<uintptr_t>(p), sizeof(T)))
            std::memcpy(&v, p, sizeof v);
        return v;
    }

    // Is [p, p+bytes) committed and writable? The ext's IsBadWritePtr: the engine's own
    // allocations (script arrays) are written through directly, and a read-only or guard
    // page must be refused before the write (the ext's AllocEntryBad).
    inline bool Writable(uintptr_t p, size_t bytes)
    {
        return detail::Cached(p, bytes, true);
    }


    // Typed, validated store: writes T only when [p, p+sizeof(T)) is writable.
    // The write-side twin of Load.
    template <typename T>
    inline bool Store(void* p, const T& value)
    {
        if (!p || !Writable(reinterpret_cast<uintptr_t>(p), sizeof(T)))
            return false;
        std::memcpy(p, &value, sizeof value);
        return true;
    }

    // Is [p, p+bytes) committed executable memory? The one "is this code?" answer
    // the mod uses before calling through a discovered pointer. Not cached: code
    // pages do not come and go the way heap blocks do.
    inline bool Executable(uintptr_t p, size_t bytes = 1)
    {
        const detail::Region r = detail::QueryRegion(p);
        return detail::IsExecutable(r) && detail::Covers(r, p, bytes);
    }

    // Executable AND part of a mapped image (a code page of a module, not a JIT or
    // heap stub). For stack addresses that must be attributed to a module.
    inline bool ExecutableImage(uintptr_t p, size_t bytes = 1)
    {
        const detail::Region r = detail::QueryRegion(p);
        return detail::IsExecutable(r) && r.type == MEM_IMAGE && detail::Covers(r, p, bytes);
    }

}
