#include "net/audio/vox/voice.hpp"
#include "net/audio/vox/voice-internal.hpp"
#include "engine/core/net/socket.hpp"
#include "engine/audio/capture.hpp"
#include "engine/core/exec/thread.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/flag.hpp"

#include <iterator>
#include <winsock2.h>
#include <windows.h>

#include "net/protocol/features/voice-core.hpp"
#include "loader/boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/audio/pcm.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/script/script.hpp"
#include "engine/types/spawn-info.hpp"
#include "net/audio/world/voipspike.hpp"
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

namespace net::voice {
    using namespace detail;

namespace {

    namespace core = net::voice::core;

    constexpr int kMaxPeers = kMaxNetPlayers;

    // waveIn (system winmm; loaded explicitly so we never proxy ourselves, like engine::pcm).
    constexpr int kMicDevMax = 8;



    // dedicated match voice socket ([05][sid][src][dst][pkt], [06] bind/ack)


    // out-of-match voice through the Steam helper's lobby room (ext g_lob), see voice.hpp.
    // UDP to 127.0.0.1:<helper port>: [06] hello every 5 s; [09][count][(idx,name)...] member
    // list; [08][voice packet] both ways.
    struct Lob {
        engine::net::Socket   s = engine::net::kInvalid;
        bool     ok = false, dead = false, on = false;
        int      n = 0;
        uint8_t  idx[kLob] = {};
        char     name[kLob][25] = {};
        core::Talker t[kLob]{};
        bool     play[kLob] = {};
        uint64_t nextOpen = 0, nextHello = 0, helloMs = 0;
        int      tries = 0;
        uint32_t tx = 0, rx = 0, bad = 0, flood = 0, lists = 0;
        uint64_t rxMs[kLob] = {};
    };
        bool inited = false;
        bool on = true;                 // not off

    // ---------------------------------------------------------------- helpers
    bool VoiceOff()
    {
        if (!g.offLoaded) {
            g.offLoaded = true;
            g.off = engine::exe_side::Exists("t2r-no-voice.txt");
        }
        return g.off;
    }

    void LoadMute()
    {
        g.mute.clear();
        if (FILE* f = engine::exe_side::Open("t2r-voice-mute.txt", "r")) {
            char ln[64];
            while (g.mute.size() < 16 && std::fgets(ln, sizeof ln, f)) {
                ln[std::strcspn(ln, "\r\n")] = 0;
                if (ln[0]) g.mute.emplace_back(ln, 0, 23);
            }
            std::fclose(f);
        }
    }

    void LoadConfig()
    {
        // t2r-no-voice.txt
        g.on = !VoiceOff();
        if (VoiceOff()) { g.on = false; return; }
        g.modeOpen = false;
        g.prox = true;
        g.vad = 700.0f;
        g.gain = 1.0f;
        g.vk = 0x56;
        g.testTone = false;
        g.testPath.clear();
        g.testlive = false;
        g.lobOpen = false;
        g.lobPort = 7777;
        g.agcOn = true;

        if (FILE* f = engine::exe_side::Open("t2r-voice.txt", "r")) {
            char ln[600];
            while (std::fgets(ln, sizeof ln, f)) {
                ln[std::strcspn(ln, "\r\n")] = 0;
                char* v = std::strchr(ln, '=');
                if (v) *v++ = 0;
                if (!std::strcmp(ln, "off") || (!std::strcmp(ln, "on") && v && std::atoi(v) == 0))
                    g.on = false;
                else if (!std::strcmp(ln, "mode") && v) g.modeOpen = !std::strcmp(v, "open");
                else if (!std::strcmp(ln, "key") && v) {
                    int k = std::atoi(v);
                    if (!k && v[0]) k = (unsigned char)v[0];
                    if (k > 0 && k < 256) g.vk = k;
                }
                else if (!std::strcmp(ln, "pad") && v) g.padCmd = v;   // ext pad=<mask>: here a pad command name
                else if (!std::strcmp(ln, "vad") && v) g.vad = (float)std::atof(v);
                else if (!std::strcmp(ln, "gain") && v) g.gain = (float)std::atof(v);
                else if (!std::strcmp(ln, "prox") && v) g.prox = std::atoi(v) != 0;
                else if (!std::strcmp(ln, "test") && v) {
                    if (!std::strcmp(v, "tone")) g.testTone = true; else g.testPath = v;
                }
                else if (!std::strcmp(ln, "testlive") && v) g.testlive = std::atoi(v) != 0;
                else if (!std::strcmp(ln, "agc") && v) g.agcOn = std::atoi(v) != 0;
                else if (!std::strcmp(ln, "lobby") && v) g.lobOpen = !std::strcmp(v, "open");
                else if (!std::strcmp(ln, "helper") && v) { int pt = std::atoi(v); if (pt > 0 && pt < 65536) g.lobPort = pt; }
            }
            std::fclose(f);
        }
    }

    bool NameEq(const std::string& a, const char* b) noexcept
    {
        return _stricmp(a.c_str(), b ? b : "") == 0;
    }

    bool SlotName(uint32_t slot, char* out, int cap)
    {
        if (!out || cap <= 0) return false;
        out[0] = 0;
        if (slot >= static_cast<uint32_t>(kMaxPeers)) return false;
        NetPlayer& p = NetPlayers::BySlot(static_cast<int>(slot));
        if (!p.active) return false;
        std::snprintf(out, static_cast<size_t>(cap), "%s", p.name);
        return out[0] != 0;
    }

    bool SlotActive(int slot)
    {
        if (slot < 0 || slot >= kMaxPeers) return false;
        if (slot == net::session::MySlot()) return false;
        NetPlayer& p = NetPlayers::BySlot(slot);
        return p.active && !p.isLocal;
    }

    bool Teammate(int slot) { return NetPlayers::SlotIsFriendly(slot); }

    bool SelfDead()
    {
        NetPlayer* local = NetPlayers::Local();
        return local && local->dead;
    }

    bool PeerDead(int slot)
    {
        NetPlayer& p = NetPlayers::BySlot(slot);
        return p.dead;
    }

    bool SlotPlayerPos(int slot, float out[3])
    {
        if (slot < 0 || slot >= kMaxPeers) return false;
        NetPlayer& p = NetPlayers::BySlot(slot);
        if (!p.active || !p.hasState) return false;
        out[0] = p.stateNew.posX; out[1] = p.stateNew.posY; out[2] = p.stateNew.posZ;
        return true;
    }

    bool SelfPos(float out[3])
    {
        float w[8];
        if (engine::object::LocalPlayerWorld(w)) { out[0] = w[0]; out[1] = w[1]; out[2] = w[2]; return true; }
        if (NetPlayer* l = NetPlayers::Local(); l && l->hasState) {
            out[0] = l->stateNew.posX; out[1] = l->stateNew.posY; out[2] = l->stateNew.posZ; return true;
        }
        return false;
    }

    // Pan / distance debug tooling (ext's voice debug): one line per second
    // per talking slot while t2r-voice-debug.txt exists.
    void DebugSlot(int slot, float level)
    {
        if (!engine::flag::Present("t2r-voice-debug.txt", 2000)) return;
        static uint64_t at[kMaxPeers]{};
        const uint64_t now = engine::frame::Ms();
        if (slot < 0 || slot >= kMaxPeers || now - at[slot] < 1000) return;
        at[slot] = now;
        float me[3], them[3];
        if (!SelfPos(me) || !SlotPlayerPos(slot, them)) return;
        const float dx = them[0] - me[0], dy = them[1] - me[1], dz = them[2] - me[2];
        const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
        float pan = 0.0f;
        float w[8];
        if (engine::object::LocalPlayerWorld(w) && dist > 0.01f) {
            float right[3];
            const float X[3] = { 1, 0, 0 };
            ::engine::math::QRotate(w + 4, X, right);
            pan = (dx * right[0] + dz * right[2]) / dist;
            pan = pan < -1.0f ? -1.0f : pan > 1.0f ? 1.0f : pan;
        }
        TO1_LOG("[VOICE] slot %d level %.2f dist %.1f m pan %+.2f\n",
            slot, static_cast<double>(level),
            static_cast<double>(dist), static_cast<double>(pan));
    }

    // ---------------------------------------------------------------- engine streaming
    // The ext playback route: a patched external-tone grain asks this callback for
    // 20 ms buffers, filled from the talker's 48 kHz ring. Opt-in (t2r-voice-engine.txt);
    // the chunked PCM path stays the default.
    struct VcDesc {
        const int16_t* ptr;
        uint32_t size, f0c, f10, f14;
        uint64_t loop;
        uint32_t last, fmt;
        float    rate;
        uint32_t f2c;
        uint64_t f30;
    };

    struct EngSlot {
        uint64_t handle = 0;
        int16_t  out[3][core::kOutSamples]{};
    };
    EngSlot g_eng[kMaxPeers];
    std::atomic<int> g_engPend{ -1 };
    std::atomic<uint32_t> g_engUnder{ 0 };
    SafetyHookInline g_voiceSpawn{};
    constexpr const char* kEnginePool = "sfx-tutorial-new-recipe";

    // The voice's sfx-info: a private copy of the pool sound's, with a vox-like
    // range so it is audible across the map instead of its tutorial falloff.
    char __fastcall VoiceSpawnok(uint8_t* si)
    {
        auto* arg = reinterpret_cast<engine::types::VspSpawnArg*>(si);
        const uint64_t sid = arg && engine::ptr::Readable(&arg->sid, sizeof arg->sid)
            ? arg->sid : 0;
        if (arg && sid == SID(kEnginePool) && engine::ptr::Readable(&arg->info, sizeof arg->info)) {
            auto* inf = arg->info;
            if (inf && engine::ptr::Readable(inf, sizeof *inf)) {
                static engine::types::VspInfo copy;
                copy = *inf;
                copy.r0 = 100.0f;   // heard to 100 m, like a vox line
                copy.h0 = 100.0f;
                arg->info = &copy;
            }
        }
        return g_voiceSpawn.fastcall<char>(si);
    }

    bool EngineOn()
    {
        return engine::flag::Present("t2r-voice-engine.txt", 120);
    }

    int __fastcall VoiceEngineCb(uint64_t h, uint64_t user, VcDesc* d,
                                uint32_t id0, uint32_t id1, uint8_t buf, int mode)
    {
        (void)user; (void)id0; (void)id1;
        int r = 0;
        std::lock_guard<std::mutex> lk(g.cs);
        int slot = -1;
        for (int s = 0; s < kMaxPeers; ++s)
            if (g_eng[s].handle == h) { slot = s; break; }
        if (slot < 0 && mode != 2 && mode != 3) {
            const int p = g_engPend.load();
            if (p >= 0 && p < kMaxPeers) { slot = p; g_eng[slot].handle = h; g_engPend.store(-1); }
        }
        if (slot < 0) return mode == 1 ? 2 : 0;
        if (mode == 3) { g_eng[slot].handle = 0; return 0; }
        if (mode != 1 || !d || buf > 2) return 0;

        core::Talker& t = g.talkers[slot];
        const uint32_t have = core::Buffered(t);
        const bool live = g.lastRxMs[slot]
            && engine::frame::Ms() - g.lastRxMs[slot] < 400;
        uint32_t n = have < static_cast<uint32_t>(core::kOutSamples)
            ? have : static_cast<uint32_t>(core::kOutSamples);
        int16_t* o = g_eng[slot].out[buf];
        for (uint32_t i = 0; i < n; ++i) o[i] = t.ring[(t.r + i) % core::kRing];
        t.r += n;
        if (n < static_cast<uint32_t>(core::kOutSamples)) {
            const int16_t from = n ? o[n - 1] : t.lastOut;
            for (uint32_t i = n; i < static_cast<uint32_t>(core::kOutSamples); ++i) {
                const int k = static_cast<int>(i - n);
                o[i] = k < 96 ? static_cast<int16_t>(from * (96 - k - 1) / 96) : 0;
            }
            if (live) g_engUnder.fetch_add(1, std::memory_order_relaxed);
        }
        t.lastOut = o[core::kOutSamples - 1];
        if (!have && !live) {
            r = 2;   // spurt over and played out: end the engine voice
        } else {
            std::memset(d, 0, sizeof *d);
            d->ptr = o;
            d->size = static_cast<uint32_t>(core::kOutSamples) * 2;
            d->rate = 48000.0f;
        }
        return r;
    }

    void EngineInstall()
    {
        auto* slot = reinterpret_cast<void**>(engine::exe::At(engine::addresses::kVoipCbSlot));
        if (!slot) return;
        if (!*slot) {
            *slot = reinterpret_cast<void*>(&VoiceEngineCb);
            TO1_LOG("voice: external-tone callback installed\n");
        } else if (*slot != reinterpret_cast<void*>(&VoiceEngineCb)) {
            static int warned = 0;
            if (!warned++) TO1_LOG("voice: callback slot already holds %p - engine route off\n", *slot);
        }

        // The spawn check that gives the voice its sfx-info range.
        if (!g_voiceSpawn) {
            const uintptr_t at = engine::exe::GameModule() + engine::addresses::kVoipSpawnCheck;
            if (engine::scan::Pinned(Patterns::VoipSpawnCheck, at))
                g_voiceSpawn = safetyhook::create_inline(reinterpret_cast<void*>(at),
                    reinterpret_cast<void*>(&VoiceSpawnok));
            if (!g_voiceSpawn)
                TO1_LOG("voice: spawn check not hooked - the pool sound keeps its own range\n");
        }
    }

    // Start one talker's engine voice on its head when enough is buffered.
    void EngineStart(int slot)
    {
        static int patched = -1;
        if (patched < 0)
            patched = net::audio::voipspike::PatchGrainType(kEnginePool, 1) > 0 ? 1 : 0;
        if (!patched || g_eng[slot].handle) return;
        if (core::Buffered(g.talkers[slot]) < static_cast<uint32_t>(core::kOutSamples) * 4)
            return;
        auto& p = NetPlayers::BySlot(slot);
        if (!p.spawned || !p.npcSid) return;
        g_engPend.store(slot);
        AUDIO::PLAY_SOUND_AT_JOINT(SID(kEnginePool),
            static_cast<uint64_t>(p.npcSid), SID("headb"), 0, 0);
    }

    // ---------------------------------------------------------------- capture
    void FrameIn(int16_t* pcm, int forced)
    {
        // push to talk held (window focused, not typing in chat) or open mic (energy gate, 400 ms hang)
        const float gn = g.gain * 0.2f;             // no separate MICROPHONE VOLUME seam; gain= knob
        if (gn != 1.0f) {
            for (int i = 0; i < core::kFrameSamples16; ++i) {
                const float v = pcm[i] * gn;
                pcm[i] = static_cast<int16_t>(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
            }
        }
        const float rms = core::Rms(pcm, core::kFrameSamples16);
        bool want = forced > 0;
        if (!forced) {
            if (g.modeOpen && !g.lobOpen) {
                // open mic with a simple hang; we approximate with current rms each frame
                want = g.txWant.load() && rms >= g.vad;
            }
            else want = g.txWant.load() != 0;
        }
        if (!forced) {
            const bool spamHit = g.spam.Push(want, rms, engine::frame::Ms());
            if (spamHit) {
                g.spamCutUntilMs = engine::frame::Ms() + 60000;
                g.spam.ResetClock();
                TO1_LOG("voice: mic spam - mic cut for 60 s\n");
            }
        }
        const uint32_t w = g.txw.load();
        if (w - g.txr.load() >= core::kMaxTxQueue) return;   // game thread stalls (load): drop
        TxFrame* f = &g.txq[w % core::kMaxTxQueue];
        if (!want) {
            if (g.txing.load()) { f->end = true; f->seq = g.seq; g.txw.store(w + 1); }
            g.txing.store(0);
            g.levelMe.store(0);
            return;
        }
        // reset codec at spurt start
        if (!g.txing.load()) { g.e16 = core::Adpcm{}; }
        if (g.agcOn) {
            const float ag = g.agc.Push(rms);
            for (int i = 0; i < core::kFrameSamples16; ++i)
                pcm[i] = core::Agc::ApplyKnee(pcm[i] * ag);
        }
        g.txing.store(1);
        g.levelMe.store(static_cast<int>(rms * 1000.0f / 6000.0f));
        f->seq = g.seq++;
        f->end = false;
        core::Encode(g.e16, pcm, core::kFrameSamples16, f->a16);
        g.txw.store(w + 1);
    }





    // ---------------------------------------------------------------- transport
    bool VsOk(uint64_t nowMs)
    {
        return g.vs.s != engine::net::kInvalid && g.vs.ackMs != 0 && nowMs - g.vs.ackMs < 3000;
    }

    void VsClose()
    {
        if (g.vs.s != engine::net::kInvalid) {
            engine::net::Close(g.vs.s);
            TO1_LOG("voice: match server voice socket closed (sent %u, got %u, refused %u)\n",
                g.vs.tx, g.vs.rx, g.vs.bad);
        }
        g.vs = VoiceSock{};
    }

    void VsSend(uint8_t dst, const uint8_t* pl, int plen)
    {
        uint8_t m[620];
        if (g.vs.s == engine::net::kInvalid || plen < 0 || plen > static_cast<int>(sizeof m) - 7) return;
        m[0] = 0x05;
        std::memcpy(m + 1, &g.vs.sid, 4);
        m[5] = g.vs.me;
        m[6] = dst;
        if (plen) std::memcpy(m + 7, pl, static_cast<size_t>(plen));
        engine::net::Send(g.vs.s, m, 7 + plen);
        if (dst != 0xFF) ++g.vs.tx;
    }

    void VsOpen()
    {
        unsigned b0 = 0, b1 = 0, b2 = 0, b3 = 0;
        if (std::sscanf(g.vs.ip, "%u.%u.%u.%u", &b0, &b1, &b2, &b3) != 4) return;
        net::EnsureWinsock();
        const engine::net::Socket s = engine::net::OpenUdp();
        if (s == engine::net::kInvalid) return;
        const engine::net::UdpAddr to{ b0 | (b1 << 8) | (b2 << 16) | (b3 << 24),
                                       static_cast<uint16_t>(g.vs.port) };
        if (!engine::net::Connect(s, to) || !engine::net::NonBlocking(s)) {
            engine::net::Close(s);
            return;
        }
        g.vs.s = s;
        g.vs.openedMs = engine::frame::Ms();
        TO1_LOG("voice: match server voice socket to %s:%u (session %08x, slot %u)\n",
            g.vs.ip, (unsigned)g.vs.port, (unsigned)g.vs.sid, (unsigned)g.vs.me);
    }

    void VsTick(uint64_t now)
    {
        // only in a dedicated match while we are a client of the match server
        uint32_t sid = 0;
        uint8_t me = 0xFF;
        char ip[16]{};
        uint16_t port = 0;
        if (net::match::dedicated::IsDedicated() && net::session::Role() == NetRole::Client) {
            const net::match::MatchInfo& info = net::match::Get().info;
            std::memcpy(ip, info.relayIp, 15);
            port = info.relayPort;
            sid = info.sessionId;
            me = static_cast<uint8_t>(net::session::MySlot());
        }
        if (sid == 0 || me >= kMaxPeers) { if (g.vs.s != engine::net::kInvalid) VsClose(); return; }
        if (g.vs.s != engine::net::kInvalid &&
            (g.vs.sid != sid || g.vs.me != me || g.vs.port != port || std::strcmp(g.vs.ip, ip)))
            VsClose();
        if (g.vs.s == engine::net::kInvalid) {
            if (now < g.vs.nextBindMs) return;
            g.vs = VoiceSock{};
            g.vs.sid = sid; g.vs.me = me; g.vs.port = port;
            std::memcpy(g.vs.ip, ip, sizeof ip);
            VsOpen();
            if (g.vs.s == engine::net::kInvalid) { g.vs.nextBindMs = now + 5000; return; }
        }
        if (now >= g.vs.nextBindMs) { g.vs.nextBindMs = now + 1000; VsSend(0xFF, nullptr, 0); }
        for (int k = 0; k < 128; ++k) {
            uint8_t b[700];
            const int n = ::recv(g.vs.s, reinterpret_cast<char*>(b), sizeof b, 0);
            if (n <= 0) break;
            if (b[0] == 0x06) {
                if (!g.vs.ackMs && !g.vs.logged) {
                    g.vs.logged = true;
                    TO1_LOG("voice: match server voice socket up after %llu ms - dedicated match voice goes through it\n",
                        (unsigned long long)(now - g.vs.openedMs));
                }
                g.vs.ackMs = now;
                continue;
            }
            uint32_t ps = 0;
            if (n >= 7) std::memcpy(&ps, b + 1, 4);
            if (b[0] != 0x05 || n < 12 || ps != g.vs.sid || b[6] != g.vs.me || b[5] >= kMaxPeers) { ++g.vs.bad; continue; }
            ++g.vs.rx;
            Receive(b[5], b + 7, n - 7, 3);
        }
        if (g.vs.openedMs && !g.vs.ackMs && !g.vs.logged && now - g.vs.openedMs > 5000) {
            g.vs.logged = true;
            TO1_LOG("voice: the match server does not answer the voice socket (an older matchd) - the direct Steam path stays\n");
        }
    }

    // ---------------------------------------------------------------- send
    void SendPkt(const TxFrame* fr, int nf, bool end)
    {
        uint8_t p16[core::kHeaderLen + core::kPerPacket * core::kFrameBytes16];
        const uint16_t seq = nf ? fr[0].seq : 0;
        uint8_t frames[core::kPerPacket * core::kFrameBytes16]{};
        for (int k = 0; k < nf; ++k) std::memcpy(frames + k * core::kFrameBytes16, fr[k].a16, core::kFrameBytes16);
        const int plen = core::BuildPacket(core::kCodec16, seq, static_cast<uint8_t>(nf),
            end ? core::kFlagEnd : 0, frames, p16, sizeof p16);
        if (plen <= 0) return;

        if (g_lob.on) {   // lobby: to the room through the helper
            LobSend(p16, plen);
            return;
        }

        const uint64_t now = engine::frame::Ms();
        const bool vs = VsOk(now);
        const int me = net::session::MySlot();
        float selfPos[3];
        const bool haveSelf = SelfPos(selfPos);

        // send to active slots; teammates always, enemies when proximity + in range; not match server reliable
        for (int s = 0; s < kMaxPeers; ++s) {
            if (s == me || !SlotActive(s)) continue;
            if (!Teammate(s)) {
                if (!g.prox) continue;
                float d = -1.0f;
                float pp[3];
                if (haveSelf && SlotPlayerPos(s, pp)) d = core::Distance(selfPos, pp);
                if (!core::InProxRange(d)) continue;
            }
            if (vs) VsSend(static_cast<uint8_t>(s), p16, plen);
            else if (net::direct::VoiceDirectOk(static_cast<uint8_t>(s)))
                net::direct::SendVoice(static_cast<uint8_t>(s), p16, plen);
            else
                net::session::SendEventRaw(NEVT_VOICE, p16, static_cast<uint8_t>(plen), static_cast<uint8_t>(s));
        }
    }

    void DrainTx()
    {
        TxFrame pend[core::kPerPacket];
        int np = 0;
        while (g.txr.load() != g.txw.load()) {
            TxFrame* f = &g.txq[g.txr.load() % core::kMaxTxQueue];
            if (f->end) {
                if (np) SendPkt(pend, np, true); else SendPkt(nullptr, 0, true);
                np = 0;
            }
            else {
                pend[np++] = *f;
                if (np == core::kPerPacket) { SendPkt(pend, np, false); np = 0; }
            }
            g.txr.fetch_add(1);
        }
    }

    // ---------------------------------------------------------------- playback
    void ResetTalkers()
    {
        std::lock_guard<std::mutex> lk(g.cs);
        for (int s = 0; s < kMaxPeers; ++s) {
            g.talkers[s] = core::Talker{};
            g.flood[s].Reset();
            g.lastRxMs[s] = 0;
            g.level[s] = 0.0f;
        }
    }

    void PlayChunks()
    {
        if (EngineOn()) {
            EngineInstall();
            for (int s = 0; s < kMaxPeers; ++s) EngineStart(s);
            return;
        }
        // streaming callback has no native seam: drain complete 20 ms blocks as finite chunks.
        engine::pcm::Start();
        for (int s = 0; s < kMaxPeers; ++s) {
            int16_t chunk[core::kOutSamples];
            uint32_t buffered;
            float gain;
            {
                std::lock_guard<std::mutex> lk(g.cs);
                core::Talker& t = g.talkers[s];
                if (g.deadTalker[s]) { t.r = t.w; continue; }
                buffered = core::Buffered(t);
                if (buffered < static_cast<uint32_t>(core::kOutSamples)) continue;
                core::Pop(t, chunk, core::kOutSamples);
                gain = g.level[s];
            }
            (void)buffered;
            DebugSlot(s, gain);
            engine::pcm::PlayRaw(chunk, core::kOutSamples, 1.0f, 48000);
        }
        // the lobby room's talkers (out of a match)
        for (int s = 0; s < kLob; ++s) {
            int16_t chunk[core::kOutSamples];
            {
                std::lock_guard<std::mutex> lk(g.cs);
                core::Talker& t = g_lob.t[s];
                if (core::Buffered(t) < static_cast<uint32_t>(core::kOutSamples)) continue;
                core::Pop(t, chunk, core::kOutSamples);
            }
            engine::pcm::PlayRaw(chunk, core::kOutSamples, 1.0f, 48000);
        }
    }

    // ---------------------------------------------------------------- receive

} // namespace

    bool Enabled() { return g.on && !VoiceOff(); }
    bool TalkingSelf() { return g.txing.load() != 0; }
    bool InMatch() { return InMatchNow(); }
    int  LevelSelf() { return g.levelMe.load(); }

    bool Talking(uint32_t slot)
    {
        if (slot >= static_cast<uint32_t>(kMaxPeers)) return false;
        std::lock_guard<std::mutex> lk(g.cs);
        return g.lastRxMs[slot] && engine::frame::Ms() - g.lastRxMs[slot] < 300;
    }

    int Level(uint32_t slot)
    {
        if (slot >= static_cast<uint32_t>(kMaxPeers)) return 0;
        std::lock_guard<std::mutex> lk(g.cs);
        const bool talk = g.lastRxMs[slot] && engine::frame::Ms() - g.lastRxMs[slot] < 300;
        if (!talk) return 0;
        return g.level[slot] > 0.30f ? 3 : g.level[slot] > 0.12f ? 2 : 1;
    }

    bool Muted(uint32_t slot)
    {
        char nm[32];
        if (!SlotName(slot, nm, sizeof nm)) return false;
        return detail::MutedName(nm);
    }


    bool VoiceBannedSlot(uint32_t slot)
    {
        char nm[32];
        if (!SlotName(slot, nm, sizeof nm)) return false;
        for (const std::string& b : g.vbanNames) if (NameEq(b, nm)) return true;
        return false;
    }

    int Icon(uint32_t slot)
    {
        if (!Enabled() || slot >= static_cast<uint32_t>(kMaxPeers)) return 0;
        if (static_cast<int>(slot) == net::session::MySlot()) {
            if (!g.txing.load()) return 0;
            const int l = g.levelMe.load();
            return l > 300 ? 3 : l > 120 ? 2 : 1;
        }
        bool talk;
        float lv;
        {
            std::lock_guard<std::mutex> lk(g.cs);
            talk = g.lastRxMs[slot] && engine::frame::Ms() - g.lastRxMs[slot] < 300;
            lv = g.level[slot];
        }
        if (Muted(slot)) return talk ? 4 : 5;
        if (!talk) return 0;
        return lv > 0.30f ? 3 : lv > 0.12f ? 2 : 1;
    }

    int MuteToggleName(const char* name)
    {
        if (!name || !name[0]) return 0;
        int found = -1;
        for (size_t i = 0; i < g.mute.size(); ++i) if (NameEq(g.mute[i], name)) found = static_cast<int>(i);
        if (found >= 0) g.mute.erase(g.mute.begin() + found);
        else if (g.mute.size() < 16) g.mute.emplace_back(name, 0, 23);
        else { g.mute.erase(g.mute.begin()); g.mute.emplace_back(name, 0, 23); }
        if (FILE* f = engine::exe_side::Open("t2r-voice-mute.txt", "w")) {
            for (const std::string& n : g.mute) std::fprintf(f, "%s\n", n.c_str());
            std::fclose(f);
            engine::exe_side::Forget("t2r-voice-mute.txt");
        }
        TO1_LOG("voice: %s %s\n", name, found >= 0 ? "unmuted" : "muted");
        return found < 0;
    }

    int MuteToggle(uint32_t slot)
    {
        char nm[32];
        return SlotName(slot, nm, sizeof nm) ? MuteToggleName(nm) : 0;
    }

    void VbanSet(int left, const char* why, const char* const* names, int nameCount)
    {
        const bool was = g.vbanLeft != 0;
        const bool is = left != 0;
        if (was != is)
            TO1_LOG("voice: %s by the server%s%s\n", is ? "VOICE BANNED" : "voice ban over",
                is && why && why[0] ? ": " : "", is && why ? why : "");
        g.vbanLeft = left;
        g.vbanMs = engine::frame::Ms();
        g.vbanWhy = is && why ? why : "";
        g.vbanNames.clear();
        for (int i = 0; i < nameCount && i < 12 && names; ++i) g.vbanNames.emplace_back(names[i]);
    }

    int VbanLeft()
    {
        if (g.vbanLeft <= 0) return g.vbanLeft;
        const int64_t left = static_cast<int64_t>(g.vbanLeft)
            - static_cast<int64_t>((engine::frame::Ms() - g.vbanMs) / 1000);
        return left > 0 ? static_cast<int>(left) : 0;
    }

    // ---------------------------------------------------------------- receive
    void Receive(uint32_t src, const uint8_t* b, int n, int path)
    {
        if (!Enabled() || src >= static_cast<uint32_t>(kMaxPeers)) return;
        core::PacketView v;
        if (!core::ParsePacket(b, n, v)) return;
        const uint64_t now = engine::frame::Ms();
        const int s = static_cast<int>(src);
        // flood cap: honest talker sends 50 frames/s; > 80 frames/s dropped
        if (!g.flood[s].Admit(v.nf, now, core::kFloodPerSecond)) return;
        bool muted;
        {
            std::lock_guard<std::mutex> lk(g.cs);
            muted = Muted(src) || g.deadTalker[s];
        }
        std::lock_guard<std::mutex> lk(g.cs);
        const uint64_t lastRx = g.lastRxMs[s];
        PushInto(g.talkers[s], v, muted, now, lastRx);
        // level
        if (!muted) {
            // approximate level from buffered presence
            g.level[s] = g.level[s] * 0.8f + 0.2f;
        }
        g.lastRxMs[s] = now;
        (void)path;
    }

    // ---------------------------------------------------------------- lobby voice (ext g_lob)

    void ReceiveEvent(uint32_t slot, const uint8_t* buf, uint8_t size)
    {
        if (!buf || size < core::kHeaderLen || size >= 1024) return;
        Receive(slot, buf, size, 2);
    }

    // ---------------------------------------------------------------- frame
    void Tick()
    {
        const uint64_t now = engine::frame::Ms();
        if (!g.inited) {
            g.inited = true;
            LoadConfig();
            LoadMute();
            TO1_LOG("voice: %s, %s, proximity %s\n",
                g.on ? "on" : "OFF", g.modeOpen ? "open mic" : "push to talk", g.prox ? "on" : "off");
            net::direct::SetVoiceSink(&Receive);
        }
        if (now >= g.nextCfgMs) {
            g.nextCfgMs = now + 2000;
            LoadConfig();
            LoadMute();
        }
        if (!g.on) { /* voice out off; still drain nothing */ }

        VsTick(now);

        const bool inMatch = InMatchNow();
        if (!inMatch) {
            if (g.wasInMatch) { g.wasInMatch = false; ResetTalkers(); VsClose(); }
            LobTick(now);        // out of a match: the Steam helper's lobby room voice
            if (!g_lob.on) { if (g.th) CapStop(); return; }
            // lobby: the same push-to-talk gate, the room carries the packets
            const bool test = g.testTone || !g.testPath.empty();
            bool key = test || g.modeOpen ||
                (engine::window::Focused() && engine::window::KeyDown(g.vk) && !engine::text_input::Active());
            if (!key && !g.padCmd.empty() && engine::window::Focused())
                key = engine::pad::Held(g.padCmd.c_str());
            if (SelfDead()) key = false;
            g.txWant.store(key ? 1 : 0);
            if (!g.th) CapStart();
            DrainTx();
            PlayChunks();
            return;
        }
        if (!g.wasInMatch) { g.wasInMatch = true; ResetTalkers(); }

        // transmit gate
        const bool test = g.testTone || !g.testPath.empty();
        const bool real = !test || g.testlive;
        bool key = test || g.modeOpen ||
            (engine::window::Focused() && engine::window::KeyDown(g.vk) && !engine::text_input::Active());
        // ext pad: a pad button held is push to talk too (native: a joypad command name)
        if (!key && !g.padCmd.empty() && engine::window::Focused())
            key = engine::pad::Held(g.padCmd.c_str());
        if (key && real && VbanLeft()) key = false;                  // voice banned: nothing is sent
        if (key && real && now < g.spamCutUntilMs) key = false;     // mic-spam cut
        if (SelfDead()) key = false;                                // dead: silent until respawn
        g.txWant.store(key ? 1 : 0);

        if (!g.th) CapStart();
        DrainTx();

        // dead-talker cut
        for (int s = 0; s < kMaxPeers; ++s) {
            const bool d = PeerDead(s);
            std::lock_guard<std::mutex> lk(g.cs);
            if (d && !g.deadTalker[s]) {
                g.deadTalker[s] = true;
                g.talkers[s].r = g.talkers[s].w;
                g.level[s] = 0.0f;
                g.lastRxMs[s] = 0;
            }
            else if (!d) g.deadTalker[s] = false;
        }
        // ignore dead incoming for self muting too
        (void)SelfDead();

        PlayChunks();

        // decay idle levels
        for (int s = 0; s < kMaxPeers; ++s) {
            std::lock_guard<std::mutex> lk(g.cs);
            if (!g.lastRxMs[s] || now - g.lastRxMs[s] > 300) g.level[s] *= 0.9f;
        }
    }

    void Reset()
    {
        CapStop();
        ResetTalkers();
        VsClose();
        {
            std::lock_guard<std::mutex> lk(g.cs);
            for (int s = 0; s < kMaxPeers; ++s) g.deadTalker[s] = false;
        }
        g.txw.store(0); g.txr.store(0);
        g.txing.store(0);
        g.levelMe.store(0);
        g.wasInMatch = false;
        g.spamCutUntilMs = 0;
    }

namespace detail {
    std::mutex& Mutex() { return g.cs; }
    bool On() { return g.on; }
    int  LobbyPort() { return g.lobPort; }
    bool LobbyOpen() { return g.lobOpen; }
    bool InMatchNow()
    {
        return g.on && ::net::gui2::InMatch() && ::net::session::Role() != NetRole::None;
    }

    // the shared packet helpers, owned here
    void PushInto(core::Talker& t, const core::PacketView& v, bool muted, uint64_t now, uint64_t lastRx)
    {
        (void)core::PushPacket(t, v, muted, now, lastRx);
    }

    bool MutedName(const char* name)
    {
        if (!name) return false;
        for (const std::string& m : g.mute) if (NameEq(m, name)) return true;
        for (const std::string& b : g.vbanNames) if (NameEq(b, name)) return true;
        return false;
    }

    void LobSend(const uint8_t* pkt, int n)
    {
        if (g_lob.s == engine::net::kInvalid || !pkt || n <= 0 || n > 599) return;
        uint8_t m[600];
        m[0] = 0x08;
        std::memcpy(m + 1, pkt, static_cast<size_t>(n));
        engine::net::Send(g_lob.s, m, n + 1);
        ++g_lob.tx;
    }

} // namespace detail

} // namespace net::voice
