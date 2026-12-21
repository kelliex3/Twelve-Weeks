// voice-lobby.cpp - the lobby voice room (ext g_lob): the helper socket on
// 127.0.0.1, its pacing and the talker table.
//
// Part of the voice port (tools/ext: voice.c / the lobby helper). Split from
// voice.cpp; the shared state is in voice-internal.hpp.

#include "net/audio/vox/voice.hpp"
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

namespace net::voice::detail {

// The helper's lobby packets (ext): hello [06], member list [09][count]
    // followed by (idx, name) pairs, and a voice payload [08][idx] + bytes.
#pragma pack(push, 1)
    struct LobbyHello   { uint8_t op; };
    struct LobbyMembers { uint8_t op; uint8_t count; };
    struct LobbyVoicePkt { uint8_t op; uint8_t idx; };
#pragma pack(pop)
    static_assert(sizeof(LobbyHello) == 1, "lobby hello");
    static_assert(sizeof(LobbyMembers) == 2, "lobby member list head");
    static_assert(sizeof(LobbyVoicePkt) == 2, "lobby voice head");


    // ext g_lob: the lobby voice room (a socket to the Steam helper, the
    // talkers and its pacing).
    LobbyVoice g_lob;

    void LobClose()
    {
        if (g_lob.s != engine::net::kInvalid) { engine::net::Close(g_lob.s); g_lob.s = engine::net::kInvalid; }
        g_lob.on = false;
        g_lob.ok = false;
        g_lob.n = 0;
    }

    void LobOpen()
    {
        if (g_lob.s != engine::net::kInvalid) return;
        // The helper is an external process on loopback; the socket itself is the engine seam.
        const engine::net::Socket s = engine::net::OpenUdp();
        if (s == engine::net::kInvalid) return;
        const engine::net::UdpAddr to{ 0x7f000001u /* 127.0.0.1 */,
                                       static_cast<uint16_t>(LobbyPort()) };
        if (!engine::net::Connect(s, to)) { engine::net::Close(s); return; }
        engine::net::NonBlocking(s);
        g_lob.s = s;
        g_lob.ok = false;
        g_lob.nextHello = 0;
    }

    const char* LobName(int idx)
    {
        for (int i = 0; i < g_lob.n; ++i) if (g_lob.idx[i] == idx) return g_lob.name[i];
        return nullptr;
    }

    void LobRx(int idx, const uint8_t* b, int n)
    {
        if (!On() || !g_lob.on || idx < 0 || idx >= kLob) { ++g_lob.bad; return; }
        const char* nm = LobName(idx);
        if (!nm) { ++g_lob.bad; return; }
        core::PacketView v;
        if (!core::ParsePacket(b, n, v)) { ++g_lob.bad; return; }
        const uint64_t now = engine::frame::Ms();
        int k = -1;
        for (int i = 0; i < kLob; ++i) if (g_lob.idx[i] == idx) { k = i; break; }
        if (k < 0) return;
        const bool muted = MutedName(nm);
        std::lock_guard<std::mutex> lk(Mutex());
        PushInto(g_lob.t[k], v, muted, now, g_lob.rxMs[k]);
        g_lob.rxMs[k] = now;
        ++g_lob.rx;
    }

    void LobReset()
    {
        std::lock_guard<std::mutex> lk(Mutex());
        for (auto& t : g_lob.t) t = core::Talker{};
        for (bool& p : g_lob.play) p = false;
    }

    void LobTick(uint64_t now)
    {
        if (!LobbyOpen() || g_lob.dead) return;
        if (InMatchNow()) { if (g_lob.s != engine::net::kInvalid) LobClose(); return; }
        if (g_lob.s == engine::net::kInvalid) {
            if (now < g_lob.nextOpen) return;
            g_lob.nextOpen = now + 5000;
            LobOpen();
            if (g_lob.s == engine::net::kInvalid) return;
        }
        if (now >= g_lob.nextHello) {
            const LobbyHello h{ 0x06 };
            engine::net::Send(g_lob.s, &h, sizeof h);
            g_lob.nextHello = now + 5000;
            if (!g_lob.ok) { g_lob.helloMs = now; ++g_lob.tries; }
        }
        if (!g_lob.ok && g_lob.tries >= 3 && now - g_lob.helloMs > 2000) {
            g_lob.dead = true;
            LobClose();
            TO1_LOG("voice: lobby voice off - the Steam helper on 127.0.0.1:%d did not answer with a member list (none running, or an older helper)", LobbyPort());
            return;
        }
        for (int k = 0; k < 64; ++k) {
            uint8_t b[700];
            const int n = ::recv(g_lob.s, reinterpret_cast<char*>(b), sizeof b, 0);
            if (n <= 0) break;
            LobbyMembers lm{};
            if (n >= static_cast<int>(sizeof lm))
                std::memcpy(&lm, b, sizeof lm);
            if (lm.op == 0x09 && n >= 2) {
                const int cnt = lm.count;
                int o = 2, m = 0;
                uint8_t idx[kLob] = {};
                char name[kLob][25] = {};
                for (int i = 0; i < cnt && m < kLob && o + 2 <= n; ++i) {
                    const int ix = b[o], nl = b[o + 1];
                    if (o + 2 + nl > n || ix >= kLob) break;
                    idx[m] = static_cast<uint8_t>(ix);
                    std::snprintf(name[m], 25, "%.*s", nl > 24 ? 24 : nl, reinterpret_cast<const char*>(b + o + 2));
                    o += 2 + nl;
                    ++m;
                }
                const bool changed = !g_lob.ok || m != g_lob.n ||
                    std::memcmp(idx, g_lob.idx, static_cast<size_t>(m)) != 0 ||
                    std::memcmp(name, g_lob.name, sizeof(name[0]) * static_cast<size_t>(m)) != 0;
                if (!g_lob.ok) TO1_LOG("voice: lobby voice ready (the Steam helper speaks it)");
                g_lob.ok = true;
                ++g_lob.lists;
                std::memset(g_lob.name, 0, sizeof g_lob.name);
                std::memcpy(g_lob.idx, idx, static_cast<size_t>(m));
                std::memcpy(g_lob.name, name, sizeof(name[0]) * static_cast<size_t>(m));
                g_lob.n = m;
                if (changed) {
                    char lb[300];
                    int lo = 0;
                    for (int i = 0; i < m && lo < 280; ++i)
                        lo += std::snprintf(lb + lo, sizeof lb - lo, "%s%s", i ? ", " : "", name[i]);
                    TO1_LOG("voice: lobby voice room: %d other player(s)%s%s", m, m ? ": " : "", lb);
                    LobReset();
                }
                continue;
            }
            LobbyVoicePkt lv{};
            if (n >= static_cast<int>(sizeof lv))
                std::memcpy(&lv, b, sizeof lv);
            if (lv.op == 0x08 && n >= 7) { LobRx(lv.idx, b + sizeof lv, n - static_cast<int>(sizeof lv)); continue; }
        }
        g_lob.on = On() && g_lob.ok && g_lob.n > 0;
    }

} // namespace net::voice::detail
