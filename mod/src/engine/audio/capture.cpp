#include "engine/audio/capture.hpp"

#include <windows.h>
#include <mmsystem.h>

#include <cstring>

namespace engine::audio::capture {

    namespace {
        // The system winmm, loaded explicitly so we never proxy ourselves.
        struct Winmm {
            HMODULE m = nullptr;
            MMRESULT(WINAPI* open)(LPHWAVEIN, UINT, LPCWAVEFORMATEX, DWORD_PTR, DWORD_PTR, DWORD) = nullptr;
            MMRESULT(WINAPI* prep)(HWAVEIN, LPWAVEHDR, UINT) = nullptr;
            MMRESULT(WINAPI* unprep)(HWAVEIN, LPWAVEHDR, UINT) = nullptr;
            MMRESULT(WINAPI* add)(HWAVEIN, LPWAVEHDR, UINT) = nullptr;
            MMRESULT(WINAPI* start)(HWAVEIN) = nullptr;
            MMRESULT(WINAPI* reset)(HWAVEIN) = nullptr;
            MMRESULT(WINAPI* close)(HWAVEIN) = nullptr;
        };
        Winmm& Wm()
        {
            static Winmm w;
            if (w.m) return w;
            char dir[MAX_PATH];
            if (!::GetSystemDirectoryA(dir, MAX_PATH)) return w;
            std::strcat(dir, "\\winmm.dll");
            w.m = ::LoadLibraryA(dir);
            if (!w.m) return w;
            w.open   = reinterpret_cast<decltype(w.open)>(::GetProcAddress(w.m, "waveInOpen"));
            w.prep   = reinterpret_cast<decltype(w.prep)>(::GetProcAddress(w.m, "waveInPrepareHeader"));
            w.unprep = reinterpret_cast<decltype(w.unprep)>(::GetProcAddress(w.m, "waveInUnprepareHeader"));
            w.add    = reinterpret_cast<decltype(w.add)>(::GetProcAddress(w.m, "waveInAddBuffer"));
            w.start  = reinterpret_cast<decltype(w.start)>(::GetProcAddress(w.m, "waveInStart"));
            w.reset  = reinterpret_cast<decltype(w.reset)>(::GetProcAddress(w.m, "waveInReset"));
            w.close  = reinterpret_cast<decltype(w.close)>(::GetProcAddress(w.m, "waveInClose"));
            if (!w.open || !w.prep || !w.unprep || !w.add || !w.start || !w.reset || !w.close) {
                w.open = nullptr;
                w.m = nullptr;
            }
            return w;
        }
        WAVEHDR* Hdr(Buffer& b) { return reinterpret_cast<WAVEHDR*>(b.header); }
        const WAVEHDR* Hdr(const Buffer& b) { return reinterpret_cast<const WAVEHDR*>(b.header); }
    } // namespace

    Handle Open(const Format& f, void* event, int device)
    {
        Winmm& w = Wm();
        if (!w.open) return kNone;
        WAVEFORMATEX wf{};
        wf.wFormatTag = WAVE_FORMAT_PCM;
        wf.nChannels = f.channels;
        wf.nSamplesPerSec = f.rate;
        wf.nBlockAlign = static_cast<WORD>(f.channels * f.bits / 8);
        wf.nAvgBytesPerSec = f.rate * wf.nBlockAlign;
        wf.wBitsPerSample = f.bits;
        HWAVEIN h = nullptr;
        const UINT dev = device > 0 ? static_cast<UINT>(device - 1) : WAVE_MAPPER;
        MMRESULT r = w.open(&h, dev, &wf, reinterpret_cast<DWORD_PTR>(event), 0, CALLBACK_EVENT);
        if (r && dev != WAVE_MAPPER)
            r = w.open(&h, WAVE_MAPPER, &wf, reinterpret_cast<DWORD_PTR>(event), 0, CALLBACK_EVENT);
        return r ? kNone : h;
    }

    void Close(Handle h)
    {
        if (h && Wm().close) Wm().close(static_cast<HWAVEIN>(h));
    }

    bool Prepare(Handle h, Buffer& b)
    {
        if (!h || !b.data || !Wm().prep) return false;
        WAVEHDR* d = Hdr(b);
        std::memset(d, 0, sizeof *d);
        d->lpData = static_cast<LPSTR>(b.data);
        d->dwBufferLength = b.bytes;
        return Wm().prep(static_cast<HWAVEIN>(h), d, sizeof *d) == MMSYSERR_NOERROR;
    }

    bool Unprepare(Handle h, Buffer& b)
    {
        return h && Wm().unprep && Wm().unprep(static_cast<HWAVEIN>(h), Hdr(b), sizeof(WAVEHDR)) == MMSYSERR_NOERROR;
    }

    bool Queue(Handle h, Buffer& b)
    {
        return h && Wm().add && Wm().add(static_cast<HWAVEIN>(h), Hdr(b), sizeof(WAVEHDR)) == MMSYSERR_NOERROR;
    }

    bool Start(Handle h)
    {
        return h && Wm().start && Wm().start(static_cast<HWAVEIN>(h)) == MMSYSERR_NOERROR;
    }

    void Stop(Handle h)
    {
        if (h && Wm().reset) Wm().reset(static_cast<HWAVEIN>(h));
    }

    bool Done(Buffer& b)
    {
        const WAVEHDR* d = Hdr(b);
        b.recorded = d->dwBytesRecorded;
        return (d->dwFlags & WHDR_DONE) != 0;
    }

    void Requeue(Handle h, Buffer& b)
    {
        if (!h) return;
        WAVEHDR* d = Hdr(b);
        d->dwFlags &= ~WHDR_DONE;
        d->dwBytesRecorded = 0;
        Queue(h, b);
    }

} // namespace engine::audio::capture
