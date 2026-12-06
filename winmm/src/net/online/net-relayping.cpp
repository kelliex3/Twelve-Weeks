#include "net-relayping.hpp"
#include "net-config.hpp"
#include "net-transport.hpp"
#include "relay-protocol.h"
#include "net-debug.hpp"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <algorithm>

#pragma comment(lib, "ws2_32.lib")

namespace net::relayping {

    // ---- tuning -----------------------------------------------------------------
    static const uint64_t kProbeIntervalMs = 1000;   // one probe per relay per second
    static const uint64_t kProbeTimeoutMs  = 1000;   // a probe unanswered this long = a miss
    static const int      kSamples         = 4;      // report the min RTT over the last N probes
    static const uint16_t kMaxRttMs        = 60000;  // clamp below MM_PING_UNREACHABLE (0xFFFF)

    // ---- per-relay measurement --------------------------------------------------
    struct Target {
        std::string ip;                       // kept to detect a config change
        uint16_t    port      = 0;
        sockaddr_in addr{};
        bool        validAddr = false;        // false if the ip wasn't a dotted IPv4
        bool        awaiting  = false;        // a probe is outstanding
        uint32_t    nonce     = 0;            // nonce of the outstanding probe
        uint64_t    sentMs    = 0;            // when the last probe was sent
        uint16_t    ring[kSamples];           // recent RTTs; MM_PING_UNREACHABLE = miss/empty
        int         ringPos   = 0;
    };

    static std::vector<Target> g_targets;
    static SOCKET   g_sock   = INVALID_SOCKET;
    static uint32_t g_nextNonce = 1;          // never 0 (keeps a fresh nonce distinct from cleared)

    // ---- helpers ----------------------------------------------------------------
    // Best (min) valid RTT currently in a target's ring, or MM_PING_UNREACHABLE if the
    // last kSamples probes all missed (or none have completed yet).
    static uint16_t reportPing(const Target& t)
    {
        uint16_t best = MM_PING_UNREACHABLE;
        for (int k = 0; k < kSamples; ++k)
            if (t.ring[k] < MM_PING_UNREACHABLE && t.ring[k] < best) best = t.ring[k];
        return best;
    }

    // Rebuild the target list from net::config whenever it changes (or first appears).
    // Resets all measurements -- the relay set changed, so old RTTs are meaningless.
    static void rebuildIfNeeded()
    {
        int n = net::config::RelayCount();
        if (n > MM_MAX_RELAYS) n = MM_MAX_RELAYS;

        bool same = (n == static_cast<int>(g_targets.size()));
        for (int i = 0; same && i < n; ++i) {
            net::config::RelayInfo ri = net::config::Relay(i);
            if (g_targets[i].ip != ri.ip || g_targets[i].port != ri.port) same = false;
        }
        if (same) return;

        g_targets.clear();
        for (int i = 0; i < n; ++i) {
            net::config::RelayInfo ri = net::config::Relay(i);
            Target t;
            t.ip   = ri.ip ? ri.ip : "";
            t.port = ri.port;
            t.addr.sin_family = AF_INET;
            t.addr.sin_port   = htons(ri.port);
            t.addr.sin_addr.s_addr = inet_addr(t.ip.c_str());
            t.validAddr = (t.addr.sin_addr.s_addr != INADDR_NONE) && !t.ip.empty();
            for (int k = 0; k < kSamples; ++k) t.ring[k] = MM_PING_UNREACHABLE;
            g_targets.push_back(std::move(t));
        }
        TO1_LOG("[PING] relay targets: %d\n", static_cast<int>(g_targets.size()));
    }

    static bool ensureSocket()
    {
        if (g_sock != INVALID_SOCKET) return true;
        if (net::EnsureWinsock() != 0) return false;
        g_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (g_sock == INVALID_SOCKET) return false;
        u_long nb = 1;
        ioctlsocket(g_sock, FIONBIO, &nb);
        return true;
    }

    static void recordSample(Target& t, uint16_t rttMs)
    {
        t.ring[t.ringPos] = rttMs;
        t.ringPos = (t.ringPos + 1) % kSamples;
        t.awaiting = false;
    }

    static void sendProbe(Target& t, uint64_t now)
    {
        RelayPing p;
        p.type  = RELAY_PING;
        p.nonce = g_nextNonce++;
        if (g_nextNonce == 0) g_nextNonce = 1;
        t.nonce    = p.nonce;
        t.sentMs   = now;
        t.awaiting = true;
        sendto(g_sock, reinterpret_cast<const char*>(&p), sizeof(p), 0,
            reinterpret_cast<const sockaddr*>(&t.addr), sizeof(t.addr));
    }
    static void drainReplies(uint64_t now)
    {
        for (;;) {
            sockaddr_in from{};
            int         fromLen = sizeof(from);
            uint8_t     buf[64];
            int n = recvfrom(g_sock, reinterpret_cast<char*>(buf), sizeof(buf), 0,
                reinterpret_cast<sockaddr*>(&from), &fromLen);
            if (n == SOCKET_ERROR) break;
            if (n < static_cast<int>(sizeof(RelayPing))) continue;
            if (buf[0] != RELAY_PONG) continue;

            RelayPing p; memcpy(&p, buf, sizeof(p));
            for (auto& t : g_targets) {
                if (t.awaiting && t.nonce == p.nonce) {
                    uint64_t rtt = (now >= t.sentMs) ? now - t.sentMs : 0;
                    uint16_t v   = (rtt >= kMaxRttMs) ? kMaxRttMs : static_cast<uint16_t>(rtt);
                    recordSample(t, v);
                    break;
                }
            }
        }
    }

    // ---- match-server ping ------------------------------------------------------
    // The scoreboard used to show the game's own ping event round trip. That event rides inside the State packets (send gate, server
    // bundle window, one frame on each side), so it read about twice the network round trip. This probes the session's server address
    // directly with RELAY_PING (matchd and the relays answer it statelessly) from its own thread: blocking receive, timed with
    // QueryPerformanceCounter, one probe per second, the median of the last kSrvSamples answers. t2r-ping-game-events.txt = old value.
    static const int      kSrvSamples   = 5;
    static const DWORD    kSrvTimeoutMs = 1000;
    static std::mutex       g_srvMu;
    static sockaddr_in      g_srvAddr{};            // guarded by g_srvMu
    static bool             g_srvWant = false;      // guarded by g_srvMu
    static std::atomic<int> g_srvPing{ -1 };
    static bool             g_srvStarted = false;   // game thread only

    static DWORD WINAPI srvThread(LPVOID)
    {
        SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (s == INVALID_SOCKET) { TO1_LOG("[PING] match server probe: socket() error %d\n", WSAGetLastError()); return 0; }
        DWORD tmo = kSrvTimeoutMs;
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&tmo), sizeof(tmo));
        LARGE_INTEGER freq; QueryPerformanceFrequency(&freq);
        int ring[kSrvSamples]; int pos = 0, logged = 0;
        for (int& r : ring) r = -1;
        sockaddr_in cur{};
        uint32_t nonce = 0x80000000u;               // its own range: the menu probes count up from 1 on another socket
        for (;;) {
            sockaddr_in a{}; bool want;
            { std::lock_guard<std::mutex> lk(g_srvMu); a = g_srvAddr; want = g_srvWant; }
            if (!want) {
                if (cur.sin_port) { cur = sockaddr_in{}; for (int& r : ring) r = -1; g_srvPing = -1; }
                Sleep(250);
                continue;
            }
            if (a.sin_addr.s_addr != cur.sin_addr.s_addr || a.sin_port != cur.sin_port) {
                cur = a; for (int& r : ring) r = -1; pos = 0; g_srvPing = -1; logged = 0;
            }
            RelayPing p; p.type = RELAY_PING; p.nonce = ++nonce;
            LARGE_INTEGER t0; QueryPerformanceCounter(&t0);
            sendto(s, reinterpret_cast<const char*>(&p), sizeof(p), 0, reinterpret_cast<const sockaddr*>(&cur), sizeof(cur));
            int rtt = -1;
            for (;;) {
                uint8_t buf[64]; sockaddr_in from{}; int fl = sizeof(from);
                int n = recvfrom(s, reinterpret_cast<char*>(buf), sizeof(buf), 0, reinterpret_cast<sockaddr*>(&from), &fl);
                LARGE_INTEGER t1; QueryPerformanceCounter(&t1);
                double ms = double(t1.QuadPart - t0.QuadPart) * 1000.0 / double(freq.QuadPart);
                if (n == SOCKET_ERROR) break;                   // timeout (or the socket broke): a miss
                if (n >= static_cast<int>(sizeof(RelayPing)) && buf[0] == RELAY_PONG) {
                    RelayPing q; memcpy(&q, buf, sizeof(q));
                    if (q.nonce == p.nonce) { rtt = static_cast<int>(ms + 0.5); break; }
                }
                if (ms >= kSrvTimeoutMs) break;                 // late answers to older probes kept coming: give up on this one
            }
            ring[pos] = rtt; pos = (pos + 1) % kSrvSamples;
            int v[kSrvSamples], nv = 0;
            for (int r : ring) if (r >= 0) v[nv++] = r;
            if (nv) { std::sort(v, v + nv); g_srvPing = v[nv / 2]; }
            if (nv && !logged) { logged = 1; TO1_LOG("[PING] match server probe: first answer %d ms\n", v[nv / 2]); }
            LARGE_INTEGER t2; QueryPerformanceCounter(&t2);
            double spent = double(t2.QuadPart - t0.QuadPart) * 1000.0 / double(freq.QuadPart);
            if (spent < 1000.0) Sleep(static_cast<DWORD>(1000.0 - spent));
        }
    }

    static bool srvOff()
    {
        static int v = -1; static uint64_t at = 0;
        uint64_t now = GetTickCount64();
        if (v < 0 || now - at >= 2000) { at = now; v = GetFileAttributesA("t2r-ping-game-events.txt") != INVALID_FILE_ATTRIBUTES ? 1 : 0; }
        return v == 1;
    }

    static void srvTick()
    {
        sockaddr_in a{};
        const bool want = !srvOff() && net::transport::IsRelay() && net::transport::RelayServerAddr(&a);
        { std::lock_guard<std::mutex> lk(g_srvMu); g_srvWant = want; if (want) g_srvAddr = a; }
        if (want && !g_srvStarted && net::EnsureWinsock() == 0) {
            g_srvStarted = true;
            HANDLE h = CreateThread(nullptr, 0, srvThread, nullptr, 0, nullptr);
            if (h) { SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL); CloseHandle(h); }
            TO1_LOG("[PING] match server probe thread %s\n", h ? "started" : "FAILED");
        }
    }

    int MatchServerPingMs()
    {
        return (srvOff() || !net::transport::IsRelay()) ? -1 : g_srvPing.load();
    }

    void Tick()
    {
        srvTick();
        rebuildIfNeeded();
        if (g_targets.empty()) return;         // nothing to ping (no relays known yet)
        if (!ensureSocket())   return;

        uint64_t now = GetTickCount64();
        drainReplies(now);                     // credit replies before timing out probes

        for (auto& t : g_targets) {
            if (!t.validAddr) continue;        // bad/unresolvable ip: stays unreachable
            if (t.awaiting && now - t.sentMs > kProbeTimeoutMs)
                recordSample(t, MM_PING_UNREACHABLE);        // missed: record as unreachable
            if (!t.awaiting && now - t.sentMs >= kProbeIntervalMs)
                sendProbe(t, now);
        }
    }

    void Fill(uint16_t out[MM_MAX_RELAYS])
    {
        for (int i = 0; i < MM_MAX_RELAYS; ++i)
            out[i] = (i < static_cast<int>(g_targets.size())) ? reportPing(g_targets[i])
                                                              : MM_PING_UNREACHABLE;
    }

}