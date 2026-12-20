#pragma once

// Shared between the voice TUs. The public surface is voice.hpp.

#include "net/audio/vox/voice.hpp"
#include "net/protocol/features/voice-core.hpp"
#include "engine/core/net/socket.hpp"
#include "engine/audio/capture.hpp"
#include "engine/core/exec/thread.hpp"

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace net::voice::detail {

    struct VoiceSock {
        engine::net::Socket s = engine::net::kInvalid;
        uint32_t sid = 0;
        uint8_t me = 0xFF;
        char ip[16]{};
        uint16_t port = 0;
        uint64_t nextBindMs = 0, ackMs = 0, openedMs = 0;
        bool logged = false;
        uint32_t tx = 0, rx = 0, bad = 0;
    };

    struct TxFrame {
        uint16_t seq = 0;
        bool     end = false;
        uint8_t  a16[core::kFrameBytes16]{};
    };

    struct State {
        bool inited = false;
        bool on = true;                 // not off
        bool modeOpen = false;          // open mic vs push to talk
        bool prox = true;               // proximity chat with enemies
        int  vk = 0x56;                 // 'V'
        std::string padCmd;             // pad button command held = push to talk (ext pad mask)
        float vad = 700.0f;
        float gain = 1.0f;
        bool testTone = false;
        std::string testPath;
        bool testlive = false;
        bool lobOpen = false;
        int  lobPort = 7777;
        int  micDev = 0;

        bool offLoaded = false, off = false;

        std::atomic<bool> run{false};
        std::atomic<int>  txWant{0};
        std::atomic<int>  txing{0};
        std::atomic<int>  levelMe{0};
        engine::thread::Handle th = nullptr;
        engine::thread::Handle ev = nullptr;
        engine::audio::capture::Handle cap = engine::audio::capture::kNone;

        std::atomic<uint32_t> txw{0}, txr{0};
        TxFrame txq[core::kMaxTxQueue];
        uint16_t seq = 0;
        core::Adpcm e16;

        bool agcOn = true;
        core::Agc agc;
        core::SpamDetector spam;
        uint64_t spamCutUntilMs = 0;

        // playback
        std::mutex cs;
        core::Talker talkers[core::kMaxPeers]{};
        core::Flood flood[core::kMaxPeers]{};
        uint64_t lastRxMs[core::kMaxPeers]{};
        float level[core::kMaxPeers]{};
        bool deadTalker[core::kMaxPeers]{};

        // mute
        std::vector<std::string> mute;
        uint64_t nextCfgMs = 0;

        // voice ban
        int vbanLeft = 0;
        uint64_t vbanMs = 0;
        std::string vbanWhy;
        std::vector<std::string> vbanNames;

        bool wasInMatch = false;

        VoiceSock vs;
    };

    // the one voice state, shared by the voice TUs
    inline State g;

    inline constexpr int kLob = 12;   // ext VC_LOB
    inline constexpr int kNCap = 12;   // capture buffers queued with waveIn

    struct LobbyVoice {
        engine::net::Socket   s = engine::net::kInvalid;
        bool     on = false, ok = false, dead = false;
        uint32_t bad = 0;
        int      idx[kLob] = {};
        char     name[kLob][64] = {};
        int      n = 0, tries = 0;
        uint64_t nextHello = 0, helloMs = 0, nextOpen = 0;
        uint64_t rxMs[kLob] = {};
        uint64_t rx = 0, tx = 0, lists = 0;
        bool     play[kLob] = {};
        core::Talker t[kLob] = {};
    };

    extern LobbyVoice g_lob;

    // the voice state these read (voice.cpp)
    std::mutex& Mutex();
    bool On();
    int  LobbyPort();

    // shared packet helpers (voice.cpp)
    void PushInto(core::Talker& t, const core::PacketView& v, bool muted, uint64_t now, uint64_t lastMs);
    bool MutedName(const char* name);
    void LobSend(const uint8_t* pkt, int n);
    bool InMatchNow();
    // encode one captured frame (voice.cpp)
    void FrameIn(std::int16_t* pcm, int forced);
    // the capture thread's start / stop (voice-capture.cpp)
    void CapStart();
    void CapStop();
    bool LobbyOpen();

    // the lobby room (voice-lobby.cpp)
    void LobClose();
    void LobOpen();
    void LobRx(int idx, const uint8_t* b, int n);
    const char* LobName(int idx);
    void LobReset();
    void LobTick(uint64_t now);

} // namespace net::voice::detail
