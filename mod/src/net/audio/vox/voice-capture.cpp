// voice-capture.cpp - the microphone capture half of voice: the waveIn thread
// and its start / stop.
//
// Part of the voice port. Split from voice.cpp; the shared state is in
// voice-internal.hpp.

#include "net/audio/vox/voice.hpp"
#include "net/audio/vox/voice-internal.hpp"
#include "engine/core/net/socket.hpp"
#include "engine/audio/capture.hpp"
#include "engine/core/exec/thread.hpp"
#include "engine/core/time/frame.hpp"
#include <iterator>
#include <winsock2.h>
#include <windows.h>
#include "net/protocol/features/voice-core.hpp"
#include "loader/boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/audio/pcm.hpp"
#include "engine/input/text-input.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/game/session/net-direct.hpp"
#include "net/match/flow/dedicated.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/online/session/net-transport.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/ui/net-gui2/net-gui2.hpp"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>
#include "net/audio/vox/voice-internal.hpp"

namespace net::voice {

    using namespace detail;

    DWORD WINAPI CapThread(LPVOID)
    {
        if (!g.ev) g.ev = engine::thread::Event();
        int16_t cbuf[kNCap][core::kFrameSamples16];
        engine::audio::capture::Buffer cap[kNCap];
        const engine::audio::capture::Format cf{ core::kRateIn, 1, 16 };
        g.cap = engine::audio::capture::Open(cf, g.ev, g.micDev);
        if (g.cap == engine::audio::capture::kNone) {
            TO1_LOG("voice: no microphone - voice out off, voice in still plays\n");
            g.run.store(false);
            return 0;
        }
        for (int i = 0; i < kNCap; ++i) {
            cap[i].data = cbuf[i];
            cap[i].bytes = core::kFrameSamples16 * 2;
            engine::audio::capture::Prepare(g.cap, cap[i]);
            engine::audio::capture::Queue(g.cap, cap[i]);
        }
        engine::audio::capture::Start(g.cap);
        TO1_LOG("voice: microphone open (16 kHz mono, %s)\n", g.modeOpen ? "open mic" : "push to talk");
        int next = 0;
        while (g.run.load()) {
            engine::thread::Wait(g.ev, 100);
            for (int k = 0; k < kNCap && engine::audio::capture::Done(cap[next]); ++k) {
                if (cap[next].recorded >= core::kFrameSamples16 * 2)
                    FrameIn(cbuf[next], 0);
                if (g.run.load()) engine::audio::capture::Requeue(g.cap, cap[next]);
                next = (next + 1) % kNCap;
            }
        }
        engine::audio::capture::Stop(g.cap);
        for (int i = 0; i < kNCap; ++i) engine::audio::capture::Unprepare(g.cap, cap[i]);
        engine::audio::capture::Close(g.cap);
        g.cap = engine::audio::capture::kNone;
        TO1_LOG("voice: microphone closed\n");
        return 0;
    }

    void CapStart()
    {
        if (g.th) return;
        if (!g.ev) g.ev = engine::thread::Event();
        g.txw.store(0); g.txr.store(0);
        g.run.store(true);
        g.th = engine::thread::Start(CapThread);
        if (g.th) engine::thread::PriorityAboveNormal(g.th);
    }

    void CapStop()
    {
        if (!g.th) return;
        g.run.store(false);
        if (g.ev) engine::thread::Signal(g.ev);
        engine::thread::Wait(g.th, 2000);
        engine::thread::Close(g.th);
        g.th = nullptr;
        g.txing.store(0);
    }

} // namespace net::voice
