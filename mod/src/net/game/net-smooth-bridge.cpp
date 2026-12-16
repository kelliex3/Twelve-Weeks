// The Win32 bridge of the netsmooth port: the shared send-cap gate and the
// anim replay clock target (tools/ext/netsmooth.c commit 5c1f540), split from
// the pure core in net-smooth-core.hpp.

#include "net-smooth.hpp"

#include <chrono>
#include <cstdio>

#ifdef _WIN32
#   ifndef WIN32_LEAN_AND_MEAN
#       define WIN32_LEAN_AND_MEAN
#   endif
#   include <windows.h>
#endif

namespace net::netsmooth {

// ============================================================================================
// Twelve-Weeks-Main commit 5c1f540 (tools/ext/netsmooth.c): native send cap + anim-clock target.
// The reference patched winmm; this tree owns the network stack, so the same decisions are
// ordinary code called from net-session SendPhase() and anim-rx UpdatePlayClock().
// ============================================================================================

// ---- send cap -------------------------------------------------------------------------
volatile int      g_nsCapHz    = 0;    // effective Hz; 0 = every frame
volatile uint32_t g_nsCapOk    = 0;    // frames sent through the gate
volatile uint32_t g_nsCapSkip  = 0;    // frames skipped by the gate
double            g_nsNextSend = 0.0;
int               g_capLogged  = 0;

// ---- anim replay clock target (produced by Sample(), read by anim-rx) ------------------
NsAnimT g_nsAnim[kSlots] = {};

// ---- ext NsNowMs -----------------------------------------------------------------------
double NsNowMs()
{
#ifdef _WIN32
    static LARGE_INTEGER f = {};
    LARGE_INTEGER c;
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return f.QuadPart ? (double)c.QuadPart * 1000.0 / (double)f.QuadPart : 0.0;
#else
    return (double)std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch()).count() / 1.0e6;
#endif
}

// ---- send cap decision (ext NsSendGate + NsReadSwitches send-cap half) -----------------
// Native protocol has no pose-ring advertisement, so the default is every frame; the
// sidecar file still opts into a cap. (The reference's 30 Hz default keyed off .t2r8.)
int NsDefaultSendCapHz() { return 0; }
int NsSendCapHz()         { return g_nsCapHz; }
uint32_t NsCapOk()        { return g_nsCapOk; }
uint32_t NsCapSkip()      { return g_nsCapSkip; }

int NsClampSendCapHz(int hz)
{
    if (hz > 0 && hz < kSendCapMinHz) hz = kSendCapMinHz;   // ext: hz 1..19 -> 20
    if (hz < 0) hz = 0;
    return hz;
}

void NsSetSendCapHz(int hz) { g_nsCapHz = NsClampSendCapHz(hz); }
void NsSetSendCapHzDefault() { g_nsCapHz = NsDefaultSendCapHz(); }

// Shared msg-5 + msg-7 decision, called once per frame from net-session SendPhase().
// 0 = skip this frame.
int NsSendGateAt(double nowMs)
{
    const int hz = g_nsCapHz;
    if (hz <= 0) { g_nsCapOk = g_nsCapOk + 1; return 1; }
    const double iv = 1000.0 / hz;
    if (nowMs >= g_nsNextSend - 1.5) {
        g_nsNextSend = nowMs - g_nsNextSend > iv ? nowMs + iv : g_nsNextSend + iv;
        g_nsCapOk = g_nsCapOk + 1;
        return 1;
    }
    g_nsCapSkip = g_nsCapSkip + 1;
    return 0;
}

int NsSendGate() { return NsSendGateAt(NsNowMs()); }

// ext NsReadSwitches send-cap half (t2r-net-sendcap.txt, re-read every 5 s by the caller).
// absent file = default; opened-but-invalid body = hz 0 (every frame); clamps; no logging.
void NsReadSendCapFile(const char* path)
{
    int hz = NsDefaultSendCapHz();
    if (path) {
        if (std::FILE* f = std::fopen(path, "r")) {
            if (std::fscanf(f, "%d", &hz) != 1) hz = 0;       // ext: invalid body -> hz=0
            if (hz > 0 && hz < kSendCapMinHz) hz = kSendCapMinHz;
            if (hz < 0) hz = 0;
            std::fclose(f);
        }
    }
    g_nsCapHz = hz;
}

// ---- anim replay clock target (ext NsClockSrc) -----------------------------------------
// Sample() stores the rebased target for each primed slot; anim-rx uses it when valid and
// otherwise keeps its own (newest - 25 ms) clock.
float NsClockSrc(int slot, float def)
{
    return (unsigned)slot < kSlots && g_nsAnim[slot].valid ? g_nsAnim[slot].tgt : def;
}

} // namespace net::netsmooth
