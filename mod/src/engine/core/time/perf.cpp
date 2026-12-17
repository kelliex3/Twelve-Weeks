// perf.cpp - the profiler core (port of t2r-ext.c's PF / g_pl_* accounting and
// stall_diag.c's frame gap, plus mem_probe.c's perf30 / 0xCA report shape).
//
// Everything is QPC. PF/PERF scopes time one call each; the 30 s window keeps
// per-feature sums / peaks / calls, our tick, the draw hook, the sound and
// breakable hooks, and the frame-time statistics (average, worst, >25/>40/>100 ms,
// a 0.25 ms histogram for the pacing percentiles). The network half takes the
// per-peer msg-7 stats, the tx-cap trailer and the one-way alarm inputs and
// builds the op 0xCA body.
//
// Log "perf30:". Not runtime-verified.

#include "engine/core/time/perf.hpp"
#include "engine/core/math.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/match/flow/match-liveness.hpp"

#include <windows.h>

#include <cmath>
#include <cstdio>
#include <cstring>

namespace engine::perf {

    namespace {

        int64_t g_freq = 0;
        int64_t g_lastQpc = 0;

        // ---- feature registry ----
        int g_pfN = 0;
        // the 30 s window

        int g_subN = 0;

        // ---- frame statistics ----
        double g_frSum = 0.0, g_frMax = 0.0;
        uint64_t g_frN = 0, g_fr25 = 0, g_fr40 = 0, g_fr100 = 0;
        // one feature's timing row (the ext's parallel g_pf* / g_w* arrays)
        struct PfRow {
            const char*    name = nullptr;
            std::int64_t   acc = 0, max = 0, calls = 0;
            std::int64_t   wAcc = 0, wMax = 0, wCalls = 0;
        };
        // one sub-step's row
        struct SubRow {
            const char*    name = nullptr;
            std::int64_t   acc = 0, max = 0;
            std::uint32_t  seq = 0;
            std::int64_t   last = 0;
        };
        // one DC cost row
        struct CostRow {
            volatile LONG64 n = 0, q = 0, qn = 0;
        };
        PfRow   g_pf[kPfMax];
        SubRow  g_sub[kSubMax];
        CostRow g_cost[kCostN];

        uint32_t g_hist[kHistBins] = {};
        double g_absD = 0.0, g_prevD = 0.0;
        uint64_t g_absN = 0, g_run = 0, g_runMax = 0, g_jit = 0;
        int64_t g_tkSum = 0, g_tkMax = 0, g_tickT0 = 0;
        int64_t g_profTickAcc = 0, g_profTickMax = 0;
        // the spike line: the slowest PF of this tick and the sub-steps inside it
        uint32_t g_spkSeq = 0, g_spkSlowSeq = 0;
        int64_t g_spkSlowQ = 0;
        int g_spkSlowId = -1;
        int64_t g_drSum = 0, g_drMax = 0;
        uint64_t g_drN = 0;
        volatile LONG64 g_sndN = 0, g_sndQ = 0, g_glN = 0, g_glQ = 0;
        bool g_counting = false;
        uint64_t g_matchAt = 0;
        bool g_wasIn = false;

        // stall ring (the last 5 minutes): frame time per frame
        struct Stall { uint64_t t; uint16_t ms; };
        constexpr int kStallRing = 4096;
        Stall g_stalls[kStallRing];
        uint32_t g_stallSeq = 0;
        uint64_t g_nextAt = 0;

        // perf30b cost buckets
        volatile LONG64 g_dcN = 0, g_dcQ = 0;
        struct DcTop { uint64_t sid; LONG64 q; } g_dcTop[6] = {};
        int g_dcTopN = 0;

        // network half
        struct Peer { uint32_t slot; char name[24]; uint16_t rx, lost; } g_peers[8];
        int g_peerN = 0;
        uint64_t g_txSumKb = 0;
        uint32_t g_txCn = 0, g_txPeakKb = 0;
        uint8_t g_loss10 = 0;
        bool g_owAlarm = false;
        int g_owStreakS = 0, g_owInS = 0;
        ReportSender g_sender = nullptr;
        bool g_vramOver = false;
        uint32_t g_owRx = 0;
        // one-way detector state (netsmooth ow_tick)
        uint64_t g_rxPkts = 0, g_txBytes = 0;
        int g_owIn = 0, g_owFired = 0;
        double g_owNow0 = 0.0, g_owLastRxT = 0.0;
        uint64_t g_owLastRx = 0, g_owRx0 = 0, g_owTxAtRx = 0;
        constexpr double kOwQuietS = 4.0;    // OW_QUIET_MS 4000
        constexpr uint64_t kOwTxBytes = 20000u;
        volatile LONG64 g_keyCalls = 0, g_keyReal = 0, g_fileCalls = 0, g_fileReal = 0;
        volatile LONG64 g_bwN[kBwN] = {};
        volatile LONG64 g_bwVq = 0, g_bwVqQ = 0, g_bwVqMax = 0;
        struct BwCaller { uintptr_t rva; LONG64 n, q; } g_bwC[8] = {};
        int g_bwCn = 0;
        uint64_t g_owTxKb = 0;

    } // namespace

    void Init()
    {
        if (g_freq) return;
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        g_freq = f.QuadPart ? f.QuadPart : 1;
    }
    int64_t Qpc() noexcept
    {
        LARGE_INTEGER c;
        QueryPerformanceCounter(&c);
        return c.QuadPart;
    }
    double MsPerTick() noexcept
    {
        Init();
        return 1000.0 / static_cast<double>(g_freq);
    }

    int PfReg(const char* name)
    {
        for (int i = 0; i < g_pfN; ++i)
            if (g_pf[i].name == name || (g_pf[i].name && name && !std::strcmp(g_pf[i].name, name))) return i;
        const int i = g_pfN < kPfMax - 1 ? g_pfN++ : kPfMax - 1;
        g_pf[i].name = name;
        return i;
    }
    int SubReg(const char* name)
    {
        for (int i = 0; i < g_subN; ++i)
            if (g_sub[i].name && name && !std::strcmp(g_sub[i].name, name)) return i;
        const int i = g_subN < kSubMax - 1 ? g_subN++ : kSubMax - 1;
        g_sub[i].name = name;
        return i;
    }

    void SubCost(int id, int64_t qpc)
    {
        if (id < 0 || id >= kSubMax || qpc <= 0) return;
        g_sub[id].acc += qpc;
        if (qpc > g_sub[id].max) g_sub[id].max = qpc;
        if (g_sub[id].seq == g_spkSeq) g_sub[id].last += qpc;
        else { g_sub[id].seq = g_spkSeq; g_sub[id].last = qpc; }
    }

    Scope::Scope(int id) noexcept : id_(id), t0_(Qpc()), seq_(++g_spkSeq) {}
    Scope::~Scope()
    {
        Init();
        const int64_t d = Qpc() - t0_;
        g_pf[id_].acc += d;
        g_pf[id_].calls++;
        if (d > g_pf[id_].max) g_pf[id_].max = d;
        if (g_counting) {
            g_pf[id_].wAcc += d;
            g_pf[id_].wCalls++;
            if (d > g_pf[id_].wMax) g_pf[id_].wMax = d;
        }
        // the slowest PF of this tick (stall_diag's spike line)
        if (d > g_spkSlowQ) { g_spkSlowQ = d; g_spkSlowId = id_; g_spkSlowSeq = seq_; }
    }

    bool Counting() { return g_counting; }

    void FrameBegin()
    {
        Init();
        OneWayTick(::engine::frame::Ms());
        const int64_t now = Qpc();
        if (g_lastQpc) {
            const double ms = static_cast<double>(now - g_lastQpc) * MsPerTick();
            const bool in = net::match::liveness::Live();
            if (in && !g_wasIn) g_matchAt = ::engine::frame::Ms();
            g_wasIn = in;
            g_counting = in && g_matchAt && ::engine::frame::Ms() - g_matchAt >= 15000;
            if (g_counting) {
                g_frSum += ms;
                g_frN++;
                if (ms > g_frMax) g_frMax = ms;
                if (ms > 25.0) g_fr25++;
                if (ms > 40.0) g_fr40++;
                if (ms > 100.0) g_fr100++;
                int bin = static_cast<int>(ms / 0.25);
                if (bin > kHistBins - 1) bin = kHistBins - 1;
                g_hist[bin]++;
                // pacing
                if (g_prevD > 0.0) {
                    const double dd = std::fabs(ms - g_prevD);
                    g_absD += dd;
                    g_absN++;
                    const double jump = dd / (g_prevD > 0.5 ? g_prevD : 0.5);
                    if (jump > 0.30 && dd > 2.0) {
                        g_jit++;
                        if (++g_run > g_runMax) g_runMax = g_run;
                    } else {
                        g_run = 0;
                    }
                }
                g_prevD = ms;
                // the stall ring (5 min)
                Stall& st = g_stalls[g_stallSeq++ % kStallRing];
                st.t = ::engine::frame::Ms();
                st.ms = static_cast<uint16_t>(ms > 65535.0 ? 65535 : ms);
            }
        }
        g_lastQpc = now;
    }

    void TickBegin()
    {
        Init();
        g_tickT0 = Qpc();
    }
    void TickEnd()
    {
        if (!g_tickT0) return;
        const int64_t d = Qpc() - g_tickT0;
        g_tickT0 = 0;
        g_tkSum += d;
        if (d > g_tkMax) g_tkMax = d;
        g_profTickAcc += d;
        if (d > g_profTickMax) g_profTickMax = d;
        // spike line: the slowest feature of the tick and the sub-steps inside it
        if (g_spkSlowId >= 0 && g_spkSlowQ > 0
            && static_cast<double>(g_spkSlowQ) * MsPerTick() >= 6.0) {
            char b[700];
            int o = std::snprintf(b, sizeof b, "spike: %s %.2f ms | subs:", g_pf[g_spkSlowId].name,
                static_cast<double>(g_spkSlowQ) * MsPerTick());
            for (int i = 0; i < g_subN; ++i)
                if (g_sub[i].seq == g_spkSlowSeq && g_sub[i].last > 0)
                    o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " %s %.2f ms;",
                        g_sub[i].name, static_cast<double>(g_sub[i].last) * MsPerTick());
            TO1_LOG("%s", b);
        }
        g_spkSlowQ = 0; g_spkSlowId = -1; g_spkSlowSeq = 0;
    }

    void DrawHook(int64_t qpc)
    {
        Init();
        const int64_t d = qpc;
        g_drSum += d;
        g_drN++;
        if (d > g_drMax) g_drMax = d;
        if (g_counting) { /* already accumulated in the window via g_drSum */ }
    }
    void SoundHook(int64_t qpc) { InterlockedExchangeAdd64(&g_sndQ, qpc); InterlockedIncrement64(&g_sndN); }
    void BreakHook(int64_t qpc) { InterlockedExchangeAdd64(&g_glQ, qpc); InterlockedIncrement64(&g_glN); }

    void PeerLoss(uint32_t slot, const char* name, uint16_t rx, uint16_t lost)
    {
        if (slot >= 8) return;
        for (int i = 0; i < g_peerN; ++i)
            if (g_peers[i].slot == slot) { g_peers[i].rx = rx; g_peers[i].lost = lost; return; }
        if (g_peerN < 8) {
            Peer& p = g_peers[g_peerN++];
            p.slot = slot; p.rx = rx; p.lost = lost;
            std::snprintf(p.name, sizeof p.name, "%s", name ? name : "?");
        }
    }
    void TxCap(uint64_t sumKb, uint32_t count, uint32_t peakKb, uint8_t loss10)
    {
        g_txSumKb = sumKb;
        g_txCn = count;
        g_txPeakKb = peakKb;
        g_loss10 = loss10;
    }
    void OneWay(bool alarm, int streakS, uint32_t rxPkts, uint64_t txKb, int inS)
    {
        g_owAlarm = alarm;
        g_owStreakS = streakS;
        g_owRx = rxPkts;
        g_owTxKb = txKb;
        g_owInS = inS;
    }

    void ResetWindow()
    {
        for (PfRow& r : g_pf) { r.wAcc = 0; r.wMax = 0; r.wCalls = 0; }
        g_frSum = g_frMax = 0.0;
        g_frN = g_fr25 = g_fr40 = g_fr100 = 0;
        std::memset(g_hist, 0, sizeof g_hist);
        g_absD = 0.0;
        g_absN = g_run = g_runMax = g_jit = 0;
        g_tkSum = g_tkMax = 0;
        g_drSum = g_drMax = 0;
        g_drN = 0;
        InterlockedExchange64(&g_sndN, 0);
        InterlockedExchange64(&g_sndQ, 0);
        InterlockedExchange64(&g_glN, 0);
        InterlockedExchange64(&g_glQ, 0);
        g_peerN = 0;
        g_txSumKb = 0;
        g_txCn = 0;
        g_txPeakKb = 0;
        g_loss10 = 0;
        g_owAlarm = false;
        g_keyCalls = g_keyReal = g_fileCalls = g_fileReal = 0;
        for (int i = 0; i < kBwN; ++i) g_bwN[i] = 0;
        g_bwVq = g_bwVqQ = g_bwVqMax = 0;
        std::memset(g_bwC, 0, sizeof g_bwC);
        g_bwCn = 0;
    }

    // perf_cost.c has no runtime of its own: it is the "perf30b:" line emitted with
    // each 30 s window. Field mapping (ext -> here):
    //   bad-write cache calls/fresh/stale/revalidated  -> engine::ptr's bw counters
    //     (BwNote) reported in the "bw:" block, sync VirtualQuery count/avg/worst/
    //     ms-per-frame from BwQuery, misses by caller RVA from the caller table
    //   dc_call per frame + the 6 costliest sids           -> DcCost (script.hpp Invoke)
    //   keys calls / real syscalls                        -> NoteKeyCall (window.cpp)
    //   paths recv / send gate / msg 5 apply / low send /
    //     sq tick / xlog                                 -> CostAdd at their owners
    //   file-poll calls / real checks / background        -> NoteFilePoll (flag.cpp;
    //     background re-checks are 0: this cache re-polls synchronously)
    // The sq-tick bucket stays 0: the unified send path drains its ring inside the
    // send gate, which is counted there.
    void ReportTick()
    {
        Init();
        const uint64_t now = ::engine::frame::Ms();
        if (!g_nextAt) { g_nextAt = now + 30000; return; }
        if (now < g_nextAt) return;
        g_nextAt = now + 30000;
        if (!g_counting || g_frN < 120) { ResetWindow(); return; }

        const double n = static_cast<double>(g_frN);
        const double fa = g_frSum / n;
        const double k = MsPerTick();
        const double ta = static_cast<double>(g_drSum) * k / n;
        char line[2400];
        int o = std::snprintf(line, sizeof line,
            "perf30: %llu frames, frame avg %.2f ms (%.0f fps) worst %.1f ms, >25 ms %llu / >40 ms %llu / >100 ms %llu | our tick avg %.3f ms max %.2f ms (%.1f%% of the frame)",
            static_cast<unsigned long long>(g_frN), fa, fa > 0.0 ? 1000.0 / fa : 0.0, g_frMax,
            static_cast<unsigned long long>(g_fr25), static_cast<unsigned long long>(g_fr40),
            static_cast<unsigned long long>(g_fr100),
            static_cast<double>(g_tkSum) * k / n, static_cast<double>(g_tkMax) * k,
            fa > 0.0 ? 100.0 * (static_cast<double>(g_tkSum) * k / n) / fa : 0.0);
        if (g_drN)
            o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                " | draw hook avg %.3f ms max %.2f ms", ta, static_cast<double>(g_drMax) * k);

        // per-feature top 6
        double ms[kPfMax];
        char used[kPfMax];
        for (int i = 0; i < g_pfN; ++i) { ms[i] = static_cast<double>(g_pf[i].wAcc) * k / n; used[i] = 0; }
        int64_t pfsum = 0;
        for (int i = 0; i < g_pfN; ++i) pfsum += g_pf[i].wAcc;
        o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
            " | PF features sum %.3f ms/frame (rest of the tick: %.3f)",
            static_cast<double>(pfsum) * k / n, ta - static_cast<double>(pfsum) * k / n);
        o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o), " | top:");
        for (int r = 0; r < 6; ++r) {
            int best = -1;
            for (int i = 0; i < g_pfN; ++i)
                if (!used[i] && g_pf[i].wAcc > 0 && (best < 0 || g_pf[i].wAcc > g_pf[best].wAcc)) best = i;
            if (best < 0) break;
            used[best] = 1;
            o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                " %.36s %.3f ms (peak %.2f, %lld calls);", g_pf[best].name, ms[best],
                static_cast<double>(g_pf[best].wMax) * k, static_cast<long long>(g_pf[best].wCalls));
        }
        // pacing (the histogram): p50 / p95 / p99, >1.5x / >2x median, uneven frames
        {
            uint64_t tot = 0;
            for (int b = 0; b < kHistBins; ++b) tot += g_hist[b];
            if (tot) {
                double pc[3] = { 0, 0, 0 };
                const double qs[3] = { 0.5, 0.95, 0.99 };
                uint64_t cum = 0;
                int qi = 0;
                for (int b = 0; b < kHistBins && qi < 3; ++b) {
                    cum += g_hist[b];
                    while (qi < 3 && static_cast<double>(cum) >= qs[qi] * static_cast<double>(tot))
                        pc[qi++] = (b + 1) * 0.25;
                }
                uint64_t o15 = 0, o20 = 0;
                for (int b = 0; b < kHistBins; ++b) {
                    const double lo = b * 0.25;
                    if (lo >= 1.5 * pc[0]) o15 += g_hist[b];
                    if (lo >= 2.0 * pc[0]) o20 += g_hist[b];
                }
                o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                    " | pacing: p50 %.2f p95 %.2f p99 %.2f ms, mean |frame delta| %.2f ms, >1.5x median %llu, >2x median %llu, uneven (jump > 30%% and > 2 ms) %llu frames, longest uneven run %llu",
                    pc[0], pc[1], pc[2], g_absN ? g_absD / static_cast<double>(g_absN) : 0.0,
                    static_cast<unsigned long long>(o15), static_cast<unsigned long long>(o20),
                    static_cast<unsigned long long>(g_jit), static_cast<unsigned long long>(g_runMax));
            }
        }
        // sub-steps of the big features: the 6 worst peaks
        {
            int ub[kSubMax] = {};
            int o2 = 0;
            char sb[600];
            o2 += std::snprintf(sb + o2, sizeof sb - static_cast<size_t>(o2), " | subs:");
            for (int r = 0; r < 6; ++r) {
                int best = -1;
                for (int i = 0; i < g_subN; ++i)
                    if (!ub[i] && g_sub[i].max > 0 && (best < 0 || g_sub[i].max > g_sub[best].max)) best = i;
                if (best < 0) break;
                ub[best] = 1;
                o2 += std::snprintf(sb + o2, sizeof sb - static_cast<size_t>(o2), " %.44s avg %.3f ms (peak %.2f);",
                    g_sub[best].name, static_cast<double>(g_sub[best].acc) * k / n,
                    static_cast<double>(g_sub[best].max) * k);
            }
            if (o2 > 7) TO1_LOG("perf30:%s", sb);
            for (SubRow& r : g_sub) { r.acc = 0; r.max = 0; }
        }

        TO1_LOG("%s", line);

        // perf30b: the non-PF cost buckets of the same window
        {
            const double fn = static_cast<double>(g_frN);
            LONG64 n[kCostN], q[kCostN], qn[kCostN];
            for (int i = 0; i < kCostN; ++i) { n[i] = g_cost[i].n; q[i] = g_cost[i].q; qn[i] = g_cost[i].qn; }
            char b[900];
            int o = std::snprintf(b, sizeof b, "perf30b: %.0f frames | dc_call %.1f/frame (%.3f ms/frame)",
                fn, static_cast<double>(g_dcN) / fn, static_cast<double>(g_dcQ) * k / fn);
            for (int i = 0; i < g_dcTopN; ++i)
                o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " %016llx %.3f ms;",
                    static_cast<unsigned long long>(g_dcTop[i].sid), static_cast<double>(g_dcTop[i].q) * k);
            o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o),
                " | paths (calls, avg us): recv %lld (%.0f), send gate %lld (%.0f), msg 5 apply %lld (%.0f), low send %lld (%.0f), sq tick %lld (%.0f), xlog %lld (%.0f), keys %lld (%.0f), file poll %lld (%.0f), bad-write %lld (%.0f)",
                static_cast<long long>(n[kCostRecv]), qn[kCostRecv] ? static_cast<double>(q[kCostRecv]) * k * 1000.0 / static_cast<double>(qn[kCostRecv]) : 0.0,
                static_cast<long long>(n[kCostSendGate]), qn[kCostSendGate] ? static_cast<double>(q[kCostSendGate]) * k * 1000.0 / static_cast<double>(qn[kCostSendGate]) : 0.0,
                static_cast<long long>(n[kCostApply5]), qn[kCostApply5] ? static_cast<double>(q[kCostApply5]) * k * 1000.0 / static_cast<double>(qn[kCostApply5]) : 0.0,
                static_cast<long long>(n[kCostLowSend]), qn[kCostLowSend] ? static_cast<double>(q[kCostLowSend]) * k * 1000.0 / static_cast<double>(qn[kCostLowSend]) : 0.0,
                static_cast<long long>(n[kCostSqTick]), qn[kCostSqTick] ? static_cast<double>(q[kCostSqTick]) * k * 1000.0 / static_cast<double>(qn[kCostSqTick]) : 0.0,
                static_cast<long long>(n[kCostXlog]), qn[kCostXlog] ? static_cast<double>(q[kCostXlog]) * k * 1000.0 / static_cast<double>(qn[kCostXlog]) : 0.0,
                static_cast<long long>(n[kCostKeys]), qn[kCostKeys] ? static_cast<double>(q[kCostKeys]) * k * 1000.0 / static_cast<double>(qn[kCostKeys]) : 0.0,
                static_cast<long long>(n[kCostFile]), qn[kCostFile] ? static_cast<double>(q[kCostFile]) * k * 1000.0 / static_cast<double>(qn[kCostFile]) : 0.0,
                static_cast<long long>(n[kCostBadWrite]), qn[kCostBadWrite] ? static_cast<double>(q[kCostBadWrite]) * k * 1000.0 / static_cast<double>(qn[kCostBadWrite]) : 0.0);
            o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o),
                " | keys %lld calls (%lld real syscalls), file poll %lld calls (%lld real checks, 0 background)",
                static_cast<long long>(g_keyCalls), static_cast<long long>(g_keyReal),
                static_cast<long long>(g_fileCalls), static_cast<long long>(g_fileReal));
            o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o),
                " | bw: fresh %lld stale %lld cold %lld aged %lld revalidated %lld proactive %lld, sync VirtualQuery %lld (avg %.0f us, worst %.2f ms, %.4f ms/frame)",
                static_cast<long long>(g_bwN[kBwFresh]), static_cast<long long>(g_bwN[kBwStale]),
                static_cast<long long>(g_bwN[kBwCold]), static_cast<long long>(g_bwN[kBwAged]),
                static_cast<long long>(g_bwN[kBwReval]), static_cast<long long>(g_bwN[kBwPro]),
                static_cast<long long>(g_bwVq),
                g_bwVq ? static_cast<double>(g_bwVqQ) * k * 1000.0 / static_cast<double>(g_bwVq) : 0.0,
                static_cast<double>(g_bwVqMax) * k,
                fn > 0.0 ? static_cast<double>(g_bwVqQ) * k / fn : 0.0);
            o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " | by caller (rva n/ms):");
            for (int i = 0; i < g_bwCn; ++i)
                o += std::snprintf(b + o, sizeof b - static_cast<size_t>(o), " %llx %lld/%.2f",
                    static_cast<unsigned long long>(g_bwC[i].rva), static_cast<long long>(g_bwC[i].n),
                    static_cast<double>(g_bwC[i].q) * k);
            TO1_LOG("%s", b);
            for (int i = 0; i < kCostN; ++i) { g_cost[i].n = g_cost[i].q = g_cost[i].qn = 0; }
            g_dcN = g_dcQ = 0;
            g_dcTopN = 0;
            std::memset(g_dcTop, 0, sizeof g_dcTop);
        }

        SendReport(false);
        ResetWindow();
    }

    void ProfileTick()
    {
#ifdef TO1_RELEASE
        return;   // the ext's per-feature profiler is dev builds only
#else
        Init();
        static uint64_t last = 0;
        static int64_t frames = 0;
        ++frames;
        const uint64_t now = ::engine::frame::Ms();
        if (!last) { last = now; return; }
        if (now - last < 10000) return;
        last = now;
        const double k = MsPerTick();
        char line[1400];
        int o = std::snprintf(line, sizeof line, "profile: tick %.3f ms/frame (peak %.2f) over %lld frames |",
            static_cast<double>(g_profTickAcc) * k / static_cast<double>(frames),
            static_cast<double>(g_profTickMax) * k, static_cast<long long>(frames));
        double ms[kPfMax];
        char used[kPfMax];
        for (int i = 0; i < g_pfN; ++i) { ms[i] = static_cast<double>(g_pf[i].acc) * k / static_cast<double>(frames); used[i] = 0; }
        for (int r = 0; r < 10; ++r) {
            int best = -1;
            for (int i = 0; i < g_pfN; ++i)
                if (!used[i] && (best < 0 || ms[i] > ms[best])) best = i;
            if (best < 0 || ms[best] <= 0.0) break;
            used[best] = 1;
            o += std::snprintf(line + o, sizeof line - static_cast<size_t>(o),
                " %.40s %.3f (peak %.2f, %lld calls);", g_pf[best].name, ms[best],
                static_cast<double>(g_pf[best].max) * k, static_cast<long long>(g_pf[best].calls));
        }
        TO1_LOG("%s", line);
        for (PfRow& r : g_pf) { r.acc = 0; r.max = 0; r.calls = 0; }
        g_profTickAcc = g_profTickMax = 0;
        frames = 0;
#endif
    }

    CostScope::CostScope(int bucket) noexcept : bucket_(bucket), t0_(Qpc()) {}
    CostScope::~CostScope() { CostAdd(bucket_, Qpc() - t0_); }

    void CostAdd(int bucket, int64_t qpc)
    {
        if (bucket < 0 || bucket >= kCostN || qpc <= 0) return;
        InterlockedIncrement64(&g_cost[bucket].n);
        InterlockedExchangeAdd64(&g_cost[bucket].q, qpc);
        InterlockedIncrement64(&g_cost[bucket].qn);
    }

    void DcCost(uint64_t sid, int64_t qpc)
    {
        if (qpc <= 0) return;
        // a native that loads / streams something shows here (stall_diag's 30 ms rule)
        if (static_cast<double>(qpc) * MsPerTick() > 30.0)
            TO1_LOG("stall: dc_call %016llx took %.1f ms", static_cast<unsigned long long>(sid),
                static_cast<double>(qpc) * MsPerTick());
        InterlockedIncrement64(&g_dcN);
        InterlockedExchangeAdd64(&g_dcQ, qpc);
        // the 6 costliest sids of the window
        for (int i = 0; i < g_dcTopN; ++i)
            if (g_dcTop[i].sid == sid) { g_dcTop[i].q += qpc; return; }
        if (g_dcTopN < 6) { g_dcTop[g_dcTopN].sid = sid; g_dcTop[g_dcTopN].q = qpc; g_dcTopN++; return; }
        int worst = 0;
        for (int i = 1; i < 6; ++i) if (g_dcTop[i].q < g_dcTop[worst].q) worst = i;
        if (qpc > g_dcTop[worst].q) { g_dcTop[worst].sid = sid; g_dcTop[worst].q = qpc; }
    }

    void BwNote(int kind)
    {
        if (kind < 0 || kind >= kBwN) return;
        InterlockedIncrement64(&g_bwN[kind]);
    }
    void BwQuery(int64_t qpc, uintptr_t rva)
    {
        if (qpc <= 0) return;
        InterlockedIncrement64(&g_bwVq);
        InterlockedExchangeAdd64(&g_bwVqQ, qpc);
        LONG64 prev = g_bwVqMax;
        while (qpc > prev && InterlockedCompareExchange64(&g_bwVqMax, qpc, prev) != prev) prev = g_bwVqMax;
        for (int i = 0; i < g_bwCn; ++i)
            if (g_bwC[i].rva == rva) { g_bwC[i].n++; g_bwC[i].q += qpc; return; }
        if (g_bwCn < 8) { g_bwC[g_bwCn].rva = rva; g_bwC[g_bwCn].n = 1; g_bwC[g_bwCn].q = qpc; g_bwCn++; }
    }

    void NoteKeyCall(bool real)
    {
        InterlockedIncrement64(&g_keyCalls);
        if (real) InterlockedIncrement64(&g_keyReal);
    }
    void NoteFilePoll(bool real)
    {
        InterlockedIncrement64(&g_fileCalls);
        if (real) InterlockedIncrement64(&g_fileReal);
    }

    void NoteRxPkt() { InterlockedIncrement64(reinterpret_cast<volatile LONG64*>(&g_rxPkts)); }
    void NoteTxBytes(uint64_t bytes) { InterlockedExchangeAdd64(reinterpret_cast<volatile LONG64*>(&g_txBytes), static_cast<LONG64>(bytes)); }

    void OneWayTick(uint64_t nowMs)
    {
        if (engine::flag::Present("t2r-no-oneway.txt")) return;
        if (!net::match::liveness::Live()) { g_owIn = 0; return; }
        const double now = static_cast<double>(nowMs) / 1000.0;
        const uint64_t rx = g_rxPkts;
        if (!g_owIn) {
            g_owIn = 1; g_owFired = 0;
            g_owNow0 = g_owLastRxT = now;
            g_owLastRx = g_owRx0 = rx;
            g_owTxAtRx = g_txBytes;
            OneWay(false, 0, 0, 0, 0);
            return;
        }
        if (rx != g_owLastRx) {
            g_owLastRx = rx; g_owLastRxT = now; g_owTxAtRx = g_txBytes; g_owFired = 0;
            return;
        }
        if (g_owFired || now - g_owLastRxT < kOwQuietS) return;
        const uint64_t sent = g_txBytes - g_owTxAtRx;
        if (sent < kOwTxBytes) return;   // nobody to talk to: not one-way
        g_owFired = 1;
        const uint32_t streak = static_cast<uint32_t>(now - g_owLastRxT);
        const uint32_t inS = static_cast<uint32_t>(now - g_owNow0);
        const uint32_t rxPk = static_cast<uint32_t>(g_owLastRx - g_owRx0);
        const uint32_t txKb = static_cast<uint32_t>(sent >> 10);
        OneWay(true, static_cast<int>(streak), rxPk, txKb, static_cast<int>(inS));
        TO1_LOG("oneway: NO datagram received for %u s (%u received in this match, %u s in) while we sent %u KB since the last one - the inbound path is dead (Steam P2P / helper); reporting to the server",
            streak, rxPk, inS, txKb);
    }

    void SetReportSender(ReportSender fn) { g_sender = fn; }
    void SetVramOver(bool over) { g_vramOver = over; }

    bool SendReport(bool vramOver)
    {
        if (!g_sender) return false;
        uint8_t body[200];
        const int n = BuildReport(body, sizeof body, vramOver || g_vramOver);
        if (n <= 0) return false;
        return g_sender(body, n);
    }

    namespace {
        // The stall report body on the wire: byte-packed, little-endian.
#pragma pack(push, 1)
        struct StallReport {
            uint8_t  ver;          // 1
            uint8_t  stalls250, stalls1000;
            uint16_t worstMs;
            uint16_t avg10Ms;
            uint8_t  flags;        // ReportFlags
            uint8_t  hasTx;        // 1
            uint16_t txAvgKb, txPeakKb;
            uint8_t  loss10;
            uint8_t  txN;
        };
        struct OneWayTrailer {
            uint8_t  tag;          // 1
            uint8_t  streakS;
            uint16_t rxPk;
            uint16_t txKb;
            uint8_t  inS;
        };
        struct PeerTrailerHead { uint8_t tag; uint8_t flags; uint8_t n; };
        struct PeerEntry {
            uint8_t  slot;
            uint32_t nameHash;
            uint16_t rx, lost;
        };
#pragma pack(pop)
        static_assert(sizeof(StallReport) == 15, "stall report layout");
        static_assert(sizeof(OneWayTrailer) == 7, "one-way trailer");
        static_assert(sizeof(PeerTrailerHead) == 3, "peer trailer head");
        static_assert(sizeof(PeerEntry) == 9, "peer entry");

        // The report's flag byte.
        union ReportFlags {
            uint8_t raw;
            struct { uint8_t vramOver:1; uint8_t oneWayAlarm:1; uint8_t peers:1; uint8_t rest:5; };
        };

        uint8_t Clamp8(uint64_t v) { return static_cast<uint8_t>(v > 255 ? 255 : v); }
        uint16_t Clamp16(uint64_t v) { return static_cast<uint16_t>(v > 65535 ? 65535 : v); }
    } // namespace

    int BuildReport(uint8_t* out, int cap, bool vramOver)
    {
        if (!out || cap < static_cast<int>(sizeof(StallReport))) return 0;
        // stalls in the last 5 minutes from the stall ring
        unsigned c250 = 0, c1000 = 0, worst = 0;
        const uint64_t now = ::engine::frame::Ms();
        for (int i = 0; i < kStallRing; ++i) {
            const Stall& st = g_stalls[i];
            if (!st.t || now - st.t > 300000ull) continue;
            c250++;
            if (st.ms >= 1000) c1000++;
            if (st.ms > worst) worst = st.ms;
        }
        const uint64_t avg10 = g_frN ? static_cast<uint64_t>(g_frSum / static_cast<double>(g_frN) * 10.0) : 0;

        // trailer 3 first (its flag rides the body): per-peer msg 7 received / lost
        PeerEntry pe[8];
        int nPeers = 0;
        for (int i = 0; i < g_peerN && nPeers < 8; ++i) {
            const uint16_t rx = g_peers[i].rx, lo = g_peers[i].lost;
            if (!rx && !lo) continue;
            uint32_t h = engine::math::kFnv32Offset;
            for (int q = 0; q < 24 && g_peers[i].name[q]; ++q)
                h = (h ^ static_cast<uint8_t>(g_peers[i].name[q])) * engine::math::kFnv32Prime;
            PeerEntry& e = pe[nPeers++];
            e.slot = static_cast<uint8_t>(g_peers[i].slot);
            e.nameHash = h;
            e.rx = rx;
            e.lost = lo;
        }

        ReportFlags rf{};
        rf.vramOver = vramOver ? 1 : 0;
        rf.oneWayAlarm = g_owAlarm ? 1 : 0;
        rf.peers = nPeers ? 1 : 0;

        StallReport r{};
        r.ver = 1;
        r.stalls250 = Clamp8(c250);
        r.stalls1000 = Clamp8(c1000);
        r.worstMs = Clamp16(worst);
        r.avg10Ms = Clamp16(avg10);
        r.flags = rf.raw;
        r.hasTx = 1;
        const uint32_t ca = g_txCn ? static_cast<uint32_t>(g_txSumKb / g_txCn) : 0;
        r.txAvgKb = Clamp16(ca);
        r.txPeakKb = Clamp16(g_txPeakKb);
        r.loss10 = g_loss10;
        r.txN = Clamp8(g_txCn);

        std::memset(out, 0, static_cast<size_t>(cap));
        std::memcpy(out, &r, sizeof r);
        int blen = static_cast<int>(sizeof r);

        if (g_owAlarm) {   // trailer 2
            if (cap < blen + static_cast<int>(sizeof(OneWayTrailer))) return blen;
            OneWayTrailer o{};
            o.tag = 1;
            o.streakS = Clamp8(g_owStreakS);
            o.rxPk = Clamp16(g_owRx);
            o.txKb = Clamp16(static_cast<uint32_t>(g_owTxKb));
            o.inS = Clamp8(g_owInS);
            std::memcpy(out + blen, &o, sizeof o);
            blen += static_cast<int>(sizeof o);
        }

        if (nPeers && blen + static_cast<int>(sizeof(PeerTrailerHead) + nPeers * sizeof(PeerEntry)) <= cap) {
            const PeerTrailerHead h{ 1, 0, static_cast<uint8_t>(nPeers) };
            std::memcpy(out + blen, &h, sizeof h);
            std::memcpy(out + blen + sizeof h, pe, static_cast<size_t>(nPeers) * sizeof(PeerEntry));
            blen += static_cast<int>(sizeof h) + nPeers * static_cast<int>(sizeof(PeerEntry));
        }
        return blen;
    }

} // namespace engine::perf
