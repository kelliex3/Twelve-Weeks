// ported from tools/ext/t2r-ext.c (the PCM mixer block) and loadseq.c's raw-PCM player

#include "engine/audio/pcm.hpp"

#include "pcm-spatial.hpp"

#include "log.hpp"

#include <windows.h>
#include <mmsystem.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>

namespace engine::pcm {

    namespace {

        // ---- mixer tuning (ext MIX_*) -------------------------------------------
        constexpr int kRate   = 48000;   // ext MIX_RATE
        constexpr int kFrames = 960;     // 20 ms of output per buffer (ext MIX_FRAMES)
        constexpr int kBufs   = 6;       // 6 x 20 ms of slack against a starved thread (ext MIX_BUFS)
        constexpr int kRamp   = 96;      // 2 ms fade in / out per voice (ext MIX_RAMP)
        constexpr int kVoices = 32;      // ext MIX_VOICES

        // ---- the winmm entry points ---------------------------------------------
        // Loaded from System32 explicitly: this module IS a winmm proxy (winmm_thunks), so a
        // plain import of waveOutOpen could resolve back to us. Same load the ext did.
        struct WaveOut {
            int      ok = 0;             // 0 unknown, 1 yes, -1 no
            MMRESULT (WINAPI* open)(HWAVEOUT*, UINT, const WAVEFORMATEX*, DWORD_PTR, DWORD_PTR, DWORD) = nullptr;
            MMRESULT (WINAPI* prep)(HWAVEOUT, LPWAVEHDR, UINT) = nullptr;
            MMRESULT (WINAPI* unprep)(HWAVEOUT, LPWAVEHDR, UINT) = nullptr;
            MMRESULT (WINAPI* write)(HWAVEOUT, LPWAVEHDR, UINT) = nullptr;
            MMRESULT (WINAPI* close)(HWAVEOUT) = nullptr;
        };
        WaveOut g_wo;

        bool WaveOutReady()
        {
            if (g_wo.ok)
                return g_wo.ok > 0;
            g_wo.ok = -1;
            char dir[MAX_PATH];
            if (!GetSystemDirectoryA(dir, MAX_PATH))
                return false;
            strcat(dir, "\\winmm.dll");
            HMODULE m = LoadLibraryA(dir);
            if (!m)
                return false;
            g_wo.open  = reinterpret_cast<MMRESULT (WINAPI*)(HWAVEOUT*, UINT, const WAVEFORMATEX*, DWORD_PTR, DWORD_PTR, DWORD)>(GetProcAddress(m, "waveOutOpen"));
            g_wo.prep  = reinterpret_cast<MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT)>(GetProcAddress(m, "waveOutPrepareHeader"));
            g_wo.unprep = reinterpret_cast<MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT)>(GetProcAddress(m, "waveOutUnprepareHeader"));
            g_wo.write = reinterpret_cast<MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT)>(GetProcAddress(m, "waveOutWrite"));
            g_wo.close = reinterpret_cast<MMRESULT (WINAPI*)(HWAVEOUT)>(GetProcAddress(m, "waveOutClose"));
            if (g_wo.open && g_wo.prep && g_wo.unprep && g_wo.write && g_wo.close)
                g_wo.ok = 1;
            return g_wo.ok > 0;
        }

        // ---- the voice table (ext g_mixv) ---------------------------------------
        struct Slot {
            const Sample* src = nullptr;
            int           n = 0;
            double        pos = 0.0, step = 0.0;
            float         gl = 0.0f, gr = 0.0f;     // gain the mixer is at this block
            float         tgl = 0.0f, tgr = 0.0f;   // target gain it ramps to (3D voices)
            float         base = 1.0f;              // gain before the user volume (3D voices)
            int           dyn = 0;                  // 3D voice: gains recomputed per frame
            uint64_t      ent = 0;                  // source body (SID("player") / a puppet)
            float         wp[3] = {};               // source world position (ent 0 / fallback)
            float         rnear = 0.0f, rfar = 0.0f;// short-range falloff (> 0 = its own curve)
            int           played = 0;
            int           fadeN = 0, fadeLeft = 0;
            int           on = 0;
        };
        Slot             g_mixv[kVoices];
        std::mutex       g_mixLock;
        std::atomic<int> g_mixState{0};   // 0 not started, 1 running, -1 failed

        // Everything a start path must decide. Every slot initialisation goes
        // through FillSlot, so a new slot field can never be left unset by one
        // caller and set by another.
        struct VoiceDesc {
            const Sample* src = nullptr;
            int      n = 0;
            double   pos = 0.0;
            int      rate = 0;
            float    gl = 0.0f, gr = 0.0f;
            float    base = 1.0f;
            int      dyn = 0;
            uint64_t ent = 0;
            const float* wp = nullptr;
            float    rnear = 0.0f, rfar = 0.0f;
        };

        void FillSlot(Slot& s, const VoiceDesc& d) noexcept
        {
            s.src = d.src;
            s.n = d.n;
            s.pos = d.pos;
            s.step = static_cast<double>(d.rate) / kRate;
            s.played = 0;
            s.fadeN = 0;
            s.fadeLeft = 0;
            s.gl = s.tgl = d.gl;
            s.gr = s.tgr = d.gr;
            s.base = d.base;
            s.dyn = d.dyn;
            s.ent = d.ent;
            s.rnear = d.rnear;
            s.rfar = d.rfar;
            if (d.wp)
                std::memcpy(s.wp, d.wp, sizeof s.wp);
            else
                std::memset(s.wp, 0, sizeof s.wp);
            s.on = 1;
        }

        // A free slot; caller holds g_mixLock. `skip` excludes the first half of a pair.
        int FreeSlotLocked(int skip = -1) noexcept
        {
            for (int v = 0; v < kVoices; ++v)
                if (v != skip && !g_mixv[v].on)
                    return v;
            return -1;
        }

        Voice StartSlot(const VoiceDesc& d)
        {
            if (!Start() || !d.src || d.n < 2 || d.rate <= 0)
                return {};
            std::lock_guard<std::mutex> lk(g_mixLock);
            const int v = FreeSlotLocked();
            if (v < 0)
                return {};
            FillSlot(g_mixv[v], d);
            return { v, d.src };
        }

        // Runs `fn(slot)` under the mixer lock only while the handle still plays
        // its source. The one place every handle-based entry point validates.
        template <typename Fn>
        bool WithLive(const Voice& v, Fn&& fn)
        {
            if (v.slot < 0 || g_mixState.load(std::memory_order_acquire) != 1)
                return false;
            std::lock_guard<std::mutex> lk(g_mixLock);
            Slot& s = g_mixv[v.slot];
            if (!s.on || s.src != v.src)
                return false;
            fn(s);
            return true;
        }

        DWORD WINAPI MixThread(LPVOID)
        {
            HANDLE ev = CreateEventA(nullptr, FALSE, FALSE, nullptr);
            static Sample  buf[kBufs][kFrames * 2];
            static WAVEHDR hdr[kBufs];
            static float   acc[kFrames * 2];
            WAVEFORMATEX fmt{};
            fmt.wFormatTag      = WAVE_FORMAT_PCM;
            fmt.nChannels       = 2;
            fmt.nSamplesPerSec  = kRate;
            fmt.nAvgBytesPerSec = kRate * 4;
            fmt.nBlockAlign     = 4;
            fmt.wBitsPerSample  = 16;
            if (!ev) {
                g_mixState.store(-1);
                return 0;
            }
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
            int opens = 0;
            for (;;) {
                // A lost device (unplugged headset, driver reset, default device switched)
                // made every waveOutWrite fail and the mixer go silent for good: reopen the
                // stream after repeated failures.
                HWAVEOUT h = nullptr;
                const MMRESULT mr = g_wo.open(&h, WAVE_MAPPER, &fmt, (DWORD_PTR)ev, 0, CALLBACK_EVENT);
                if (mr != MMSYSERR_NOERROR) {
                    if (!opens) {
                        g_mixState.store(-1);
                        TO1_LOG("[PCM] waveOut open failed (%u)\n", static_cast<unsigned>(mr));
                        return 0;
                    }
                    Sleep(1000);        // device gone for now: retry, voices keep being consumed
                    {
                        std::lock_guard<std::mutex> lk(g_mixLock);
                        for (int v = 0; v < kVoices; v++)
                            g_mixv[v].on = 0;
                    }
                    continue;
                }
                for (int b = 0; b < kBufs; b++) {
                    memset(&hdr[b], 0, sizeof hdr[b]);
                    hdr[b].lpData = reinterpret_cast<LPSTR>(buf[b]);
                    hdr[b].dwBufferLength = sizeof buf[b];
                    g_wo.prep(h, &hdr[b], sizeof hdr[b]);
                    hdr[b].dwFlags |= WHDR_DONE;
                }
                if (!opens++)
                    TO1_LOG("[PCM] one waveOut stream, %d Hz stereo, %d x %d ms buffers, %d voices\n",
                        kRate, kBufs, kFrames * 1000 / kRate, kVoices);
                int fails = 0;
                while (fails < 8) {
                    int wrote = 0;
                    for (int b = 0; b < kBufs && fails < 8; b++) {
                        if (!(hdr[b].dwFlags & WHDR_DONE))
                            continue;
                        memset(acc, 0, sizeof acc);
                        {
                            std::lock_guard<std::mutex> lk(g_mixLock);
                            for (int v = 0; v < kVoices; v++) {
                                Slot& s = g_mixv[v];
                                if (!s.on)
                                    continue;
                                const Sample* src = s.src;
                                const int     n = s.n;
                                const double  st = s.step;
                                float         gl = s.gl, gr = s.gr;
                                // Ramp the live gain to the target across the block (3D voices
                                // set tgl/tgr each frame; a 2D voice has tgl == gl, so this is a
                                // no-op). ext: dgl = (tgl - gl) / MIX_FRAMES.
                                const float   dgl = (s.tgl - gl) * (1.0f / kFrames);
                                const float   dgr = (s.tgr - gr) * (1.0f / kFrames);
                                double pos = s.pos;
                                int played = s.played;
                                int fadeN = s.fadeN, fadeLeft = s.fadeLeft;
                                for (int f = 0; f < kFrames; f++) {
                                    const int k = static_cast<int>(pos);
                                    if (k + 1 >= n) {
                                        s.on = 0;
                                        break;
                                    }
                                    if (fadeN && fadeLeft <= 0) {
                                        s.on = 0;
                                        break;
                                    }
                                    const float t = static_cast<float>(pos - k);
                                    const float x = src[k] + (src[k + 1] - src[k]) * t;
                                    float rg = 1.0f;
                                    if (played < kRamp)
                                        rg = static_cast<float>(played) / kRamp;
                                    const float left = static_cast<float>(n - 1 - k) / static_cast<float>(st);
                                    if (left < kRamp)
                                        rg *= left / kRamp;
                                    if (fadeN) {
                                        rg *= static_cast<float>(fadeLeft) / fadeN;
                                        fadeLeft--;
                                    }
                                    played++;
                                    acc[2 * f]     += x * gl * rg;
                                    acc[2 * f + 1] += x * gr * rg;
                                    gl += dgl;
                                    gr += dgr;
                                    pos += st;
                                }
                                s.pos = pos;
                                s.played = played;
                                if (fadeN)
                                    s.fadeLeft = fadeLeft;
                                s.gl = s.tgl;
                                s.gr = s.tgr;
                            }
                        }
                        for (int f = 0; f < kFrames * 2; f++) {
                            float x = acc[f] * (1.0f / 32768.0f);
                            if (x != x)
                                x = 0.0f;
                            const float ax = x < 0 ? -x : x;
                            if (ax > 0.8f) {    // soft limiter: knee 0.8, tanh to 1.0 (summed voices used to hard-clip)
                                const float y = 0.8f + 0.2f * tanhf((ax - 0.8f) * 5.0f);
                                x = x < 0 ? -y : y;
                            }
                            buf[b][f] = static_cast<Sample>(x * 32767.0f);
                        }
                        hdr[b].dwFlags &= ~WHDR_DONE;
                        if (g_wo.write(h, &hdr[b], sizeof hdr[b]) != MMSYSERR_NOERROR) {
                            hdr[b].dwFlags |= WHDR_DONE;
                            fails++;
                            Sleep(20);
                        } else {
                            fails = 0;
                            wrote = 1;
                        }
                    }
                    if (!wrote && fails < 8)
                        WaitForSingleObject(ev, 50);
                }
                TO1_LOG("[PCM] waveOutWrite keeps failing - reopening the stream\n");
                for (int b = 0; b < kBufs; b++)
                    g_wo.unprep(h, &hdr[b], sizeof hdr[b]);
                g_wo.close(h);
                Sleep(500);
            }
        }

        // Start the mixer once; fills two free slots for a stereo wave under one lock.
        // `start` is a source-sample offset (phase-matched music stage changes), and the
        // per-channel gains let a caller ramp a crossfade from silence.
        bool StartStereoAt(const Sample* l, const Sample* r, int n,
                           float gl0, float gr0, int rate, double start,
                           Voice& outL, Voice& outR)
        {
            outL = {};
            outR = {};
            if (!Start() || !l || !r || n < 2 || rate <= 0)
                return false;
            double pos = start;
            if (!(pos >= 0.0))
                pos = 0.0;
            if (pos > static_cast<double>(n - 2))
                pos = static_cast<double>(n - 2);
            std::lock_guard<std::mutex> lk(g_mixLock);
            const int a = FreeSlotLocked();
            const int b = a < 0 ? -1 : FreeSlotLocked(a);
            if (b < 0)
                return false;
            VoiceDesc dl;
            dl.src = l; dl.n = n; dl.pos = pos; dl.rate = rate; dl.gl = gl0;
            VoiceDesc dr;
            dr.src = r; dr.n = n; dr.pos = pos; dr.rate = rate; dr.gr = gr0;
            FillSlot(g_mixv[a], dl);
            FillSlot(g_mixv[b], dr);
            outL = { a, l };
            outR = { b, r };
            return true;
        }

        bool StartStereo(const Sample* l, const Sample* r, int n, float gain, int rate,
                         Voice& outL, Voice& outR)
        {
            return StartStereoAt(l, r, n, gain, 0.0f, rate, 0.0, outL, outR);
        }

        // Start a voice. dyn voices keep ent/wp/base/rnear/rfar for VoicesUpdate to follow.
        // ext PcmPlayVoice.
        Voice StartVoice(const Sample* src, int n, float gl, float gr, int rate, int dyn,
                         uint64_t ent, const float* wp, float base,
                         float rnear = 0.0f, float rfar = 0.0f)
        {
            const float vol = SfxUserVolume();
            VoiceDesc d;
            d.src = src;
            d.n = n;
            d.rate = rate;
            d.gl = gl * vol;
            d.gr = gr * vol;
            d.base = base;
            d.dyn = dyn;
            d.ent = ent;
            d.wp = wp;
            d.rnear = dyn ? rnear : 0.0f;
            d.rfar = dyn ? rfar : 0.0f;
            return StartSlot(d);
        }

    }

    void SetSessionVolume(float v)
    {
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        const int q = static_cast<int>(v * 0xFFFF + 0.5f);
        static int lastQ = -1;
        if (q == lastQ) return;
        static MMRESULT (WINAPI* setVol)(HWAVEOUT, DWORD) = nullptr;
        if (!setVol) {
            char dir[MAX_PATH];
            if (!GetSystemDirectoryA(dir, MAX_PATH)) return;
            std::strcat(dir, "\\winmm.dll");
            HMODULE m = LoadLibraryA(dir);
            if (m) {
                // Avoid -Wcast-function-type: the symbol's signature matches our
                // typedef, but FARPROC is declared as a generic function pointer.
                FARPROC raw = GetProcAddress(m, "waveOutSetVolume");
                static_assert(sizeof raw == sizeof setVol);
                std::memcpy(&setVol, &raw, sizeof setVol);
            }
            if (!setVol) return;
        }
        setVol(reinterpret_cast<HWAVEOUT>(static_cast<uintptr_t>(WAVE_MAPPER)),
            static_cast<DWORD>(q) | (static_cast<DWORD>(q) << 16));
        lastQ = q;
    }

    bool Start()
    {
        if (g_mixState.load(std::memory_order_acquire) == 0) {
            int expected = 0;
            if (g_mixState.compare_exchange_strong(expected, 1)) {
                if (!WaveOutReady()) {
                    g_mixState.store(-1);
                } else {
                    HANDLE t = CreateThread(nullptr, 0, MixThread, nullptr, 0, nullptr);
                    if (t) {
                        SetThreadPriority(t, THREAD_PRIORITY_HIGHEST);
                        CloseHandle(t);
                    } else {
                        g_mixState.store(-1);
                    }
                }
            }
        }
        return g_mixState.load(std::memory_order_acquire) == 1;
    }

    namespace {
        Voice StartPlain(const Sample* src, int n, float gl, float gr, int rate)
        {
            VoiceDesc d;
            d.src = src;
            d.n = n;
            d.rate = rate;
            d.gl = gl;
            d.gr = gr;
            return StartSlot(d);
        }
    }

    Voice Play(const Sample* src, int n, float gl, float gr, int rate)
    {
        const float vol = SfxUserVolume();
        return StartPlain(src, n, gl * vol, gr * vol, rate);
    }

    Voice PlayRaw(const Sample* src, int n, float gain, int rate)
    {
        return StartPlain(src, n, gain, gain, rate);
    }

    bool PlayStereo(const Sample* l, const Sample* r, int n, float gain, int rate,
                    Voice& outL, Voice& outR)
    {
        return StartStereo(l, r, n, gain * SfxUserVolume(), rate, outL, outR);
    }

    bool PlayStereoRaw(const Sample* l, const Sample* r, int n, float gain, int rate,
                       Voice& outL, Voice& outR)
    {
        return StartStereo(l, r, n, gain, rate, outL, outR);
    }

    bool PlayStereoRawAt(const Sample* l, const Sample* r, int n,
                         float gainL, float gainR, int rate, double startFrame,
                         Voice& outL, Voice& outR)
    {
        return StartStereoAt(l, r, n, gainL, gainR, rate, startFrame, outL, outR);
    }

    namespace {
        // The one 3D start path: resolve the placement, apply an optional short
        // range, and start a dynamic voice that follows the source live.
        Voice PlayAtEx(const Sample* src, int n, float gain, int rate, StringId64 ent,
                       const float* wpos, float rnear, float rfar)
        {
            if (!src || n < 2 || rate <= 0)
                return {};
            Placement p;
            const char* why = "";
            if (ent == SID("player")) {
                // ours: spatial if we can, else full-level 2D (it IS ours)
                if (!ResolvePlacement(ent, nullptr, p, &why))
                    return StartVoice(src, n, gain, gain, rate, 0, 0, nullptr, 1.0f);
            } else if (!ResolvePlacement(ent, wpos, p, &why)) {
                return {};
            }
            if (rfar > 0.0f)
                p.gain = RangeGain(p.pos, rnear, rfar);
            float l, r;
            ToStereo(gain, p.gain, p.pan, &l, &r);
            // out of earshot at the start: still a (silent) dynamic voice, so a body that
            // walks toward the sound becomes audible (VoicesUpdate follows it live)
            return StartVoice(src, n, l, r, rate, 1, ent, p.pos, gain, rnear, rfar);
        }
    }

    Voice PlayAt(const Sample* src, int n, float gain, int rate, StringId64 ent,
                 const float* wpos)
    {
        return PlayAtEx(src, n, gain, rate, ent, wpos, 0.0f, 0.0f);
    }

    Voice PlayAtRange(const Sample* src, int n, float gain, int rate, const float* wpos,
                      float rnear, float rfar)
    {
        return PlayAtEx(src, n, gain, rate, 0, wpos, rnear, rfar);
    }

    Voice PlayAtEntityRange(const Sample* src, int n, float gain, int rate,
                            StringId64 ent, float rnear, float rfar)
    {
        return PlayAtEx(src, n, gain, rate, ent, nullptr, rnear, rfar);
    }

    int ActiveVoices()
    {
        if (g_mixState.load(std::memory_order_acquire) != 1)
            return 0;
        std::lock_guard<std::mutex> lk(g_mixLock);
        int n = 0;
        for (int v = 0; v < kVoices; ++v)
            if (g_mixv[v].on)
                ++n;
        return n;
    }

    void VoicesUpdate()
    {
        int any = 0;
        for (int v = 0; v < kVoices; v++)
            if (g_mixv[v].on && g_mixv[v].dyn) {
                any = 1;
                break;
            }
        if (!any || g_mixState.load(std::memory_order_acquire) != 1)
            return;
        const float vol = SfxUserVolume();
        for (int v = 0; v < kVoices; v++) {
            if (!g_mixv[v].on || !g_mixv[v].dyn)
                continue;
            Placement p;
            const char* why = "";
            if (!ResolvePlacement(g_mixv[v].ent, g_mixv[v].wp, p, &why))
                continue;                   // keep the last targets
            if (g_mixv[v].rfar > 0.0f)
                p.gain = RangeGain(p.pos, g_mixv[v].rnear, g_mixv[v].rfar);
            float l, r;
            ToStereo(g_mixv[v].base, p.gain, p.pan, &l, &r);
            std::lock_guard<std::mutex> lk(g_mixLock);
            if (g_mixv[v].on) {
                std::memcpy(g_mixv[v].wp, p.pos, sizeof p.pos);
                g_mixv[v].tgl = l * vol;
                g_mixv[v].tgr = r * vol;
            }
        }
    }

    bool Live(const Voice& v)
    {
        if (v.slot < 0 || g_mixState.load(std::memory_order_acquire) != 1)
            return false;
        std::lock_guard<std::mutex> lk(g_mixLock);
        const Slot& s = g_mixv[v.slot];
        return s.on && s.src == v.src;
    }

    void SetGain(Voice& v, float gain)
    {
        const float g = gain > 0.0f ? gain : 0.0f;
        const float vol = SfxUserVolume();
        WithLive(v, [g, vol](Slot& s) {
            if (s.dyn)
                s.base = g;              // the next VoicesUpdate rebuilds l/r with it
            else
                s.tgl = s.tgr = g * vol;  // 2D: start already applied the slider
        });
    }

    void SetTargetGainRaw(Voice& v, float gl, float gr)
    {
        WithLive(v, [gl, gr](Slot& s) {
            s.tgl = gl > 0.0f ? gl : 0.0f;
            s.tgr = gr > 0.0f ? gr : 0.0f;
        });
    }

    bool RawGains(const Voice& v, float& gl, float& gr)
    {
        gl = gr = 0.0f;
        return WithLive(v, [&gl, &gr](Slot& s) { gl = s.tgl; gr = s.tgr; });
    }

    double Position(const Voice& v)
    {
        double pos = -1.0;
        WithLive(v, [&pos](Slot& s) { pos = s.pos; });
        return pos;
    }

    float ForegroundPeak(const Sample* const* ignore, int ignoreCount)
    {
        if (g_mixState.load(std::memory_order_acquire) != 1)
            return 0.0f;
        float peak = 0.0f;
        std::lock_guard<std::mutex> lk(g_mixLock);
        for (int v = 0; v < kVoices; v++) {
            const Slot& s = g_mixv[v];
            if (!s.on || s.dyn || !s.src || s.step <= 0.0)
                continue;
            bool skip = false;
            for (int i = 0; i < ignoreCount && ignore; ++i)
                if (ignore[i] == s.src) { skip = true; break; }
            if (skip)
                continue;
            const double rate = s.step * kRate;
            if (rate <= 0.0 || s.n < rate * 0.5)
                continue;
            float gn = s.gl > s.gr ? s.gl : s.gr;
            if (s.fadeN > 0)
                gn *= static_cast<float>(s.fadeLeft) / static_cast<float>(s.fadeN);
            if (gn <= 0.0f)
                continue;
            int p0 = static_cast<int>(s.pos);
            if (p0 < 0) p0 = 0;
            int p1 = p0 + static_cast<int>(rate * 0.08);
            if (p1 > s.n) p1 = s.n;
            for (int i = p0; i < p1; i += 4) {
                const float x = s.src[i] < 0 ? static_cast<float>(-s.src[i])
                                              : static_cast<float>(s.src[i]);
                const float level = x / 32768.0f * gn;
                if (level > peak)
                    peak = level;
            }
        }
        return peak;
    }

    void Cut(Voice& v, int ms)
    {
        WithLive(v, [ms](Slot& s) {
            if (ms <= 0)
                s.on = 0;
            else
                s.fadeLeft = s.fadeN = ms * kRate / 1000;
        });
        v = {};
    }

    void Invalidate(Voice& v)
    {
        v = {};
    }

}
