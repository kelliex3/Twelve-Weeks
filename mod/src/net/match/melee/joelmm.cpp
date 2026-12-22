// ported from tools/ext/joelmm.c. The pure names / layout / selection rules are
// in joelmm-core.hpp; the process scan and the guarded writes are here.

#include "net/match/melee/joelmm.hpp"
#include "net/match/flow/match.hpp"

#if __has_include("joelmm_built.h")
#  include "joelmm_built.h"
#endif
#ifndef JOELMM_BUILT
#  define JOELMM_BUILT 0
#endif

#include "log.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/character/armor-rig.hpp"
#include "net/audio/vox/vox-effort-core.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/core/exec/thread.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace net::match::joelmm {

    namespace {
        core::State g;
        bool g_female = false;
    } // namespace (always present: the producer seam works in both builds)

#if JOELMM_BUILT

    namespace {

        uint64_t* volatile g_slots[core::kN][core::kSlots] = {};
        volatile int g_nslot[core::kN] = {};
        volatile int g_scanning = 0;
        volatile int g_scanDone = 0;
        int      g_tries = 0;
        int      g_state = -1;
        uint64_t g_nextCheck = 0;
        uint64_t g_offAt = 0;
        bool     g_off = false;
        static uint8_t g_buf[1u << 20];

        // ext jm_scan: walk committed, readable non-image regions on a
        // below-normal-priority thread. A copy-on-write / read-only match is
        // counted and logged but never written.
        unsigned long __stdcall Scan(void*)
        {
            const uint64_t t0 = engine::frame::Ms();
            engine::thread::PriorityBelowNormal(nullptr);   // the current thread
            uint64_t readMb = 0;
            int nAll = 0, roHits = 0;
            uintptr_t a = 0;
            while (a < 0x7fffffff0000ULL) {
                const engine::ptr::RegionFacts r = engine::ptr::RegionOf(a);
                if (!r.size)
                    break;
                const bool rw = (r.protect & PAGE_READWRITE) != 0;
                if (r.state == MEM_COMMIT
                    && !(r.protect & (PAGE_GUARD | PAGE_NOACCESS))
                    && (r.protect & (PAGE_READWRITE | PAGE_READONLY | PAGE_WRITECOPY))
                    && r.type != MEM_IMAGE) {
                    for (size_t off = 0; off < r.size; off += sizeof g_buf) {
                        const size_t want = r.size - off < sizeof g_buf
                                    ? r.size - off : sizeof g_buf;
                        const uintptr_t at = r.base + off;
                        if (!engine::ptr::Readable(at, want))
                            continue;
                        std::memcpy(g_buf, reinterpret_cast<const void*>(at), want);
                        const size_t got = want;
                        if (got < 16)
                            continue;
                        readMb += got;
                        for (size_t i = 0; i + 16 <= got; i += 8) {
                            if (*reinterpret_cast<const uint64_t*>(g_buf + i + 8)
                                != core::kType)
                                continue;
                            const uint64_t name = *reinterpret_cast<const uint64_t*>(g_buf + i);
                            const int row = core::Find(g, name);
                            if (row < 0)
                                continue;
                            if (!rw) {
                                if (++roHits <= 6)
                                    TO1_LOG("[JOELMM] %s at %p is in a NON-writable "
                                            "region (type %lx prot %lx): not patched\n",
                                            core::kPairs[row].stock,
                                            reinterpret_cast<void*>(at + i),
                                            static_cast<unsigned long>(mi.Type),
                                            static_cast<unsigned long>(mi.Protect));
                                break;
                            }
                            if (g_nslot[row] < core::kSlots)
                                g_slots[row][g_nslot[row]] =
                                    reinterpret_cast<uint64_t*>(at + i);
                            g_nslot[row] = g_nslot[row] + 1;
                            ++nAll;
                            break;
                        }
                        engine::thread::YieldCpu();
                    }
                }
                a = r.base + r.size;
            }
            TO1_LOG("[JOELMM] scan #%d done in %llu ms (read %llu MB): %d slot(s), "
                    "%d read-only copies%s\n", g_tries,
                    static_cast<unsigned long long>(engine::frame::Ms() - t0),
                    static_cast<unsigned long long>(readMb >> 20), nAll, roHits,
                    nAll ? "" : " - no pose-database sid resident, staying idle");
            for (int k = 0; k < core::kN; ++k)
                TO1_LOG("[JOELMM]   %-36s %d slot(s)\n", core::kPairs[k].stock,
                        g_nslot[k]);
            g_scanDone = 1;
            g_scanning = 0;
            return 0;
        }

        // ext jm_apply: rewrite only slots that still hold one of the two SIDs.
        void Apply(bool joel)
        {
            int changed = 0, bad = 0;
            for (int k = 0; k < core::kN; ++k) {
                const int n = g_nslot[k] < core::kSlots ? g_nslot[k] : core::kSlots;
                for (int s = 0; s < n; ++s) {
                    uint64_t* p = g_slots[k][s];
                    if (!p || !engine::ptr::Writable(reinterpret_cast<uintptr_t>(p), 16)) {
                        ++bad;
                        continue;
                    }
                    const uint64_t cur = p[0];
                    if (!core::SlotValid(g, k, cur, p[1])) {
                        ++bad;
                        continue;
                    }
                    const uint64_t want = core::Desired(g, k, joel);
                    if (cur != want) {
                        std::atomic_ref<uint64_t>(*p).exchange(want);
                        ++changed;
                    }
                }
            }
            if (bad) {
                g_scanDone = 0;
                for (int k = 0; k < core::kN; ++k)
                    g_nslot[k] = 0;
            }
            TO1_LOG("[JOELMM] apply %s: %d record(s) rewritten, %d stale slot(s)\n",
                    joel ? "JOEL (male life)" : "stock", changed, bad);
        }

    } // namespace

    void SetFemale(bool female) noexcept { g_female = female; }

    void Tick(uint64_t nowMs, uint64_t frame) noexcept
    {
        core::Init(g);
        if (frame < g_nextCheck)
            return;
        g_nextCheck = frame + 30;
        // native stand-in for engine substates 3..6: matchmaking, loading or live.
        const auto& mt = net::match::Get();
        if (!mt.InLiveMatch() && mt.lobbyPhase < 0) {
            g_state = -1;
            return;                         // the DC is rewritten per level anyway
        }
        if (nowMs - g_offAt > 2000) {
            g_offAt = nowMs;
            g_off = engine::flag::Present("t2r-no-joel-mm.txt", 120);
        }
        // ext joelmm: male unless the life in progress (or the coming one) is a
        // female faction look; faction looks off = winmm's looks = male.
        if (engine::armor_rig::FactionLooksOn()) {
            const NetPlayer* lp = NetPlayers::Local();
            const int row = net::audio::effort::core::LookIndex(
                lp ? lp->LookOrDefault() : nullptr);
            g_female = row >= 6;   // the authored female rows
        } else {
            g_female = false;
        }
        if (!g_scanDone) {
            if (!g_scanning && g_tries < 4) {
                ++g_tries;
                g_scanning = 1;
                for (int k = 0; k < core::kN; ++k)
                    g_nslot[k] = 0;
                engine::thread::Handle h = engine::thread::Start(&Scan);
                if (h)
                    engine::thread::Close(h);
                else
                    g_scanning = 0;
            }
            return;
        }
        const int want = core::Wanted(g_female, g_off) ? 1 : 0;
        if (want == g_state)
            return;
        Apply(want == 1);
        g_state = want;
    }

    void Reset() noexcept
    {
        g_scanDone = 0;
        g_scanning = 0;
        g_tries = 0;
        g_state = -1;
        g_nextCheck = 0;
        for (int k = 0; k < core::kN; ++k)
            g_nslot[k] = 0;
    }

#else // !JOELMM_BUILT

    void SetFemale(bool female) noexcept { g_female = female; }

    void Tick(uint64_t nowMs, uint64_t frame) noexcept
    {
        (void)nowMs;
        (void)frame;
        // The Joel paks are not in this tree; rewriting the sids would point the
        // matcher at pose databases that are not resident.
    }

    void Reset() noexcept {}

#endif // JOELMM_BUILT

} // namespace net::match::joelmm
