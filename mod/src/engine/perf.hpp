#pragma once

#include <cstdint>

// The profiler core (t2r-ext.c's PF / g_pl_* accounting + stall_diag's frame
// gap): per-feature QPC timing of our tick, frame-time statistics (average,
// worst, >25/>40/>100 ms, a 0.25 ms histogram for the pacing quantiles), our
// whole tick, the HUD draw hook and the engine-event hooks, and the 30 s
// "perf30:" line.
//
// PF(call) equivalent: `PERF_SCOPE(call)` / `PERF(id, call)` times one call and
// feeds both the per-feature table and (in a counted match window) the 30 s
// window. Features register once by their own text.
namespace engine::perf {

    inline constexpr int kPfMax = 256;
    inline constexpr int kSubMax = 64;
    inline constexpr int kHistBins = 202;   // 0.25 ms bins up to 50 ms + overflow

    void Init();                 // QPC frequency (idempotent)
    int  PfReg(const char* name);
    int  SubReg(const char* name);
    // record a named sub-step inside a feature (ext sub_rec)
    void SubCost(int id, int64_t qpc);

    // per-frame accounting
    void FrameBegin();           // stall_diag perf_note_gap: the gap since the last frame
    void TickBegin();
    void TickEnd();
    void DrawHook(int64_t qpc);
    void SoundHook(int64_t qpc);
    void BreakHook(int64_t qpc);

    // the 30 s line (mem_probe.c perf_line_tick); call once per frame after TickEnd
    void ReportTick();
    // the dev 10 s "profile:" top-10 line (ext prof_report); no-op in release builds
    void ProfileTick();

    // reset the 30 s window (also called by ReportTick)
    void ResetWindow();

    bool Counting();             // in a match, 15 s in

    // ---- scoped timing (the PF macro) ----
    class Scope {
    public:
        explicit Scope(int id) noexcept;
        ~Scope();
        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;
    private:
        int id_;
        int64_t t0_;
        uint32_t seq_;
    };

    int64_t Qpc() noexcept;
    double  MsPerTick() noexcept;   // 1000 / frequency

    // ---- the network half (perf_report_tick / perf30b), fed by the net layer ----
    // per-peer msg 7 stats since the last report (the 0xCA trailer 3)
    void PeerLoss(uint32_t slot, const char* name, uint16_t rx, uint16_t lost);
    // the tx-cap trailer (avg/peak KB/s, worst msg-7 loss x10 %, samples)
    void TxCap(uint64_t sumKb, uint32_t count, uint32_t peakKb, uint8_t loss10);
    // the one-way alarm inputs (netsmooth ow_tick)
    void OneWay(bool alarm, int streakS, uint32_t rxPkts, uint64_t txKb, int inS);

    // ---- perf30b cost buckets (perf_cost.c): the hot paths that are not PF features ----
    enum CostBucket : int { kCostRecv, kCostSendGate, kCostApply5, kCostLowSend, kCostSqTick, kCostXlog, kCostKeys, kCostFile, kCostBadWrite, kCostN };
    void CostAdd(int bucket, int64_t qpc);
    // RAII form for a function with several returns: times the whole body.
    class CostScope {
    public:
        explicit CostScope(int bucket) noexcept;
        ~CostScope();
        CostScope(const CostScope&) = delete;
        CostScope& operator=(const CostScope&) = delete;
    private:
        int bucket_;
        int64_t t0_;
    };
    // one script native call (dc_call) of `sid`, timed
    void DcCost(uint64_t sid, int64_t qpc);

    // Builds the op 0xCA body: [u8 ver=1][u8 stalls>=250][u8 stalls>=1000][u16 worst]
    // [u16 avg*10][u8 flags][u8 1][u16 avg tx][u16 peak tx][u8 loss10][u8 samples]
    // (+ trailer 2 with the alarm, trailer 3 with the peer loss). Returns the length.
    int BuildReport(uint8_t* out, int cap, bool vramOver);

    // The daemon send is the net layer's: it registers a sender at boot and the
    // 30 s report goes out through it (op 0xCA).
    using ReportSender = bool (*)(const uint8_t* body, int len);
    void SetReportSender(ReportSender fn);
    bool SendReport(bool vramOver);   // build + send; false = no sender / refused
    void SetVramOver(bool over);

    // ---- the one-way link detector (netsmooth.c ow_tick) ----
    // The net layer reports every received event / sent payload byte; once a
    // frame the detector runs and arms the alarm when we send but nothing arrives.
    void NoteRxPkt();
    void NoteTxBytes(uint64_t bytes);
    void OneWayTick(uint64_t nowMs);

    // key-state sampler / file-poll cache detail (perf30b): one call each, `real`
    // = it reached the OS (no cache) or the filesystem.
    void NoteKeyCall(bool real);

    // bad-write cache detail (perf30b): fresh / stale hits, cold / aged queries,
    // a revalidated entry (worker - 0 here), a proactive refresh (0 here).
    enum BwKind : int { kBwFresh, kBwStale, kBwCold, kBwAged, kBwReval, kBwPro, kBwN };
    void BwNote(int kind);
    void BwQuery(int64_t qpc, uintptr_t callerRva);
    void NoteFilePoll(bool real);

} // namespace engine::perf
