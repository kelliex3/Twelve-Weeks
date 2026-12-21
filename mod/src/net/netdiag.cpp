// netdiag.cpp - count winmm's ws2_32 traffic and report the connect check
// (port of tools/ext/netdiag.c, adapted to the unified module).
//
// The ext patched fixed winmm IAT slots (VMA 0x180129988 ...). Here the mod IS
// the winmm it patches, so the slots are found by walking our own module's
// import table for ws2_32 and replacing the five entries by counting wrappers.
// The counters and the "connect check:" heuristics are the ext's.
//
// Log "netdiag:" / "connect check:". Not runtime-verified.

#include "netdiag.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/perf.hpp"
#include "net/base/net-account.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace net::netdiag {

    namespace {

        using connect_t = int(WINAPI*)(uintptr_t, const void*, int);
        using send_t = int(WINAPI*)(uintptr_t, const char*, int, int);
        using recv_t = int(WINAPI*)(uintptr_t, char*, int, int);
        using sendto_t = int(WINAPI*)(uintptr_t, const char*, int, int, const void*, int);
        using recvfrom_t = int(WINAPI*)(uintptr_t, char*, int, int, void*, int*);
        using wsaerr_t = int(WINAPI*)(void);
        using wsaset_t = void(WINAPI*)(int);

        connect_t  g_connect = nullptr;
        send_t     g_send = nullptr;
        recv_t     g_recv = nullptr;
        sendto_t   g_sendto = nullptr;
        recvfrom_t g_recvfrom = nullptr;
        wsaerr_t   g_wsaerr = nullptr;
        wsaset_t   g_wsaset = nullptr;

        struct Cnt {
            volatile LONG connN = 0, connOk = 0, connErr = 0;
            volatile LONG tcpTx = 0, tcpRx = 0, tcpRxErr = 0;
            volatile LONG udpTx = 0, udpTx03 = 0, udpRx = 0, udpRx04 = 0, udpTxErr = 0;
            volatile uint64_t tcpRxMs = 0, udpRx04Ms = 0, udpTx03Ms = 0;
        };
        Cnt g_cnt;
        Cnt g_mark;
        uint64_t g_markMs = 0;
        volatile uint32_t g_connIp = 0, g_udpIp = 0, g_rxIp = 0;
        volatile uint16_t g_connPort = 0, g_udpPort = 0, g_rxPort = 0;
        volatile LONG g_connLastErr = 0;
        bool g_on = false;

        void Addr(const void* sa, int len, volatile uint32_t* ip, volatile uint16_t* port)
        {
            const uint8_t* a = static_cast<const uint8_t*>(sa);
            if (!a || len < 8 || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(a), 8)) return;
            if (*reinterpret_cast<const uint16_t*>(a) != 2) return;   // AF_INET only
            *port = static_cast<uint16_t>(a[2] << 8 | a[3]);
            std::memcpy(const_cast<uint32_t*>(ip), a + 4, 4);
        }

        const char* IpStr(uint32_t ip, uint16_t port, char* b, size_t n)
        {
            const uint8_t* q = reinterpret_cast<const uint8_t*>(&ip);
            if (!ip) std::snprintf(b, n, "none");
            else std::snprintf(b, n, "%u.%u.%u.%u:%u", q[0], q[1], q[2], q[3], port);
            return b;
        }

        int WINAPI ConnectW(uintptr_t s, const void* sa, int len)
        {
            const int r = g_connect(s, sa, len);
            const int e = r ? (g_wsaerr ? g_wsaerr() : -1) : 0;
            Addr(sa, len, &g_connIp, &g_connPort);
            InterlockedIncrement(&g_cnt.connN);
            if (!r) InterlockedIncrement(&g_cnt.connOk);
            else if (e != 10035) { InterlockedIncrement(&g_cnt.connErr); g_connLastErr = e; }   // WSAEWOULDBLOCK = in progress
            if (r && g_wsaset) g_wsaset(e);   // the caller reads WSAGetLastError after us
            return r;
        }
        int WINAPI SendW(uintptr_t s, const char* b, int n, int f)
        {
            const int r = g_send(s, b, n, f);
            if (r > 0) InterlockedIncrement(&g_cnt.tcpTx);
            return r;
        }
        int WINAPI RecvW(uintptr_t s, char* b, int n, int f)
        {
            const int r = g_recv(s, b, n, f);
            if (r > 0) { InterlockedIncrement(&g_cnt.tcpRx); g_cnt.tcpRxMs = engine::frame::Ms(); }
            else {
                const int e = r ? (g_wsaerr ? g_wsaerr() : -1) : 0;
                if (e != 10035) InterlockedIncrement(&g_cnt.tcpRxErr);
                if (r && g_wsaset) g_wsaset(e);
            }
            return r;
        }
        int WINAPI SendtoW(uintptr_t s, const char* b, int n, int f, const void* to, int tl)
        {
            const int r = g_sendto(s, b, n, f, to, tl);
            if (r > 0) {
                InterlockedIncrement(&g_cnt.udpTx);
                if (n > 0 && engine::ptr::Readable(reinterpret_cast<uintptr_t>(b), 1) && static_cast<uint8_t>(b[0]) == 0x03) {
                    InterlockedIncrement(&g_cnt.udpTx03);
                    g_cnt.udpTx03Ms = engine::frame::Ms();
                    Addr(to, tl, &g_udpIp, &g_udpPort);
                }
            } else {
                InterlockedIncrement(&g_cnt.udpTxErr);
            }
            return r;
        }
        int WINAPI RecvfromW(uintptr_t s, char* b, int n, int f, void* from, int* fl)
        {
            const int r = g_recvfrom(s, b, n, f, from, fl);
            if (r > 0) {
                InterlockedIncrement(&g_cnt.udpRx);
                if (static_cast<uint8_t>(b[0]) == 0x04) {
                    InterlockedIncrement(&g_cnt.udpRx04);
                    g_cnt.udpRx04Ms = engine::frame::Ms();
                    if (fl && engine::ptr::Readable(reinterpret_cast<uintptr_t>(fl), 4)) Addr(from, *fl, &g_rxIp, &g_rxPort);
                }
            }
            return r;
        }

        // The 0xCA perf report's daemon send (ext clan_send): [u16 len][0xCA][64B token][body].
        bool SendPerf(const uint8_t* body, int len)
        {
            if (!body || len <= 0) return false;
            sockaddr_in a{};
            if (!net::daemon::Addr(&a)) return false;
            const char* tok = net::account::Token();
            if (!tok) return false;
            constexpr int kTok = 64;
            uint8_t payload[kTok + 128];
            if (len > static_cast<int>(sizeof payload) - kTok) len = static_cast<int>(sizeof payload) - kTok;
            std::memcpy(payload, tok, kTok);
            std::memcpy(payload + kTok, body, static_cast<size_t>(len));
            const int plen = kTok + len;
            uint8_t frame[2 + 1 + sizeof payload];
            const int wire = 1 + plen;   // op + token + body
            frame[0] = static_cast<uint8_t>(wire);
            frame[1] = static_cast<uint8_t>(wire >> 8);
            frame[2] = 0xCA;
            std::memcpy(frame + 3, payload, static_cast<size_t>(plen));
            char rep[512];
            int sent = 0;
            net::daemon::Rpc(a, frame, wire + 2, rep, sizeof rep, 300, 300, 800, &sent);
            return sent != 0;
        }

        // One import: replace the IAT entry when it really is ws2_32's function.
        bool WrapEntry(void** p, const char* name, void* wrap, void** orig)
        {
            HMODULE ws = GetModuleHandleA("ws2_32.dll");
            void* real = ws ? reinterpret_cast<void*>(GetProcAddress(ws, name)) : nullptr;
            if (!p || !real || *p != real) {
                TO1_LOG("netdiag: import %s at %p is not ws2_32's (%p vs %p) - not wrapped", name,
                    static_cast<void*>(p), p ? *p : nullptr, real);
                return false;
            }
            DWORD old = 0;
            if (!VirtualProtect(p, 8, PAGE_READWRITE, &old)) return false;
            *orig = real;
            InterlockedExchangePointer(reinterpret_cast<void* volatile*>(p), wrap);
            VirtualProtect(p, 8, old, &old);
            return true;
        }

    } // namespace

    bool On() { return g_on; }

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;
        if (engine::flag::Present("t2r-no-netdiag.txt")) {
            TO1_LOG("netdiag: off (t2r-no-netdiag.txt)");
            return;
        }
        engine::perf::SetReportSender(&SendPerf);   // the 0xCA perf report path
        HMODULE ws = GetModuleHandleA("ws2_32.dll");
        if (!ws) { TO1_LOG("netdiag: ws2_32 not loaded - not installed"); return; }
        g_wsaerr = reinterpret_cast<wsaerr_t>(GetProcAddress(ws, "WSAGetLastError"));
        g_wsaset = reinterpret_cast<wsaset_t>(GetProcAddress(ws, "WSASetLastError"));

        // our own module's import table (the unified ext + winmm)
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(reinterpret_cast<uintptr_t>(&Install)), &self);
        if (!self) { TO1_LOG("netdiag: no own module"); return; }
        auto* base = reinterpret_cast<uint8_t*>(self);
        auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
        const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        if (!dir.VirtualAddress) { TO1_LOG("netdiag: no import directory"); return; }
        auto* desc = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress);

        int n = 0;
        for (; desc->Name; ++desc) {
            const char* dll = reinterpret_cast<const char*>(base + desc->Name);
            if (_stricmp(dll, "ws2_32.dll") != 0) continue;
            auto* thunk = reinterpret_cast<IMAGE_THUNK_DATA*>(base + (desc->OriginalFirstThunk ? desc->OriginalFirstThunk : desc->FirstThunk));
            auto* iat = reinterpret_cast<void**>(base + desc->FirstThunk);
            for (; thunk->u1.AddressOfData; ++thunk, ++iat) {
                if (thunk->u1.Ordinal & IMAGE_ORDINAL_FLAG) continue;
                auto* byName = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + thunk->u1.AddressOfData);
                const char* fn = reinterpret_cast<const char*>(byName->Name);
                if (!std::strcmp(fn, "connect")) n += WrapEntry(iat, fn, reinterpret_cast<void*>(&ConnectW), reinterpret_cast<void**>(&g_connect));
                else if (!std::strcmp(fn, "send")) n += WrapEntry(iat, fn, reinterpret_cast<void*>(&SendW), reinterpret_cast<void**>(&g_send));
                else if (!std::strcmp(fn, "recv")) n += WrapEntry(iat, fn, reinterpret_cast<void*>(&RecvW), reinterpret_cast<void**>(&g_recv));
                else if (!std::strcmp(fn, "sendto")) n += WrapEntry(iat, fn, reinterpret_cast<void*>(&SendtoW), reinterpret_cast<void**>(&g_sendto));
                else if (!std::strcmp(fn, "recvfrom")) n += WrapEntry(iat, fn, reinterpret_cast<void*>(&RecvfromW), reinterpret_cast<void**>(&g_recvfrom));
            }
        }
        g_on = n == 5;
        TO1_LOG("netdiag: %d of 5 ws2_32 imports wrapped (connect / send / recv / sendto / recvfrom: counts only) - 'connect check:' at each TWELVE WEEKS entry", n);
    }

    void Mark()
    {
        if (!g_on) return;
        g_mark = g_cnt;
        g_markMs = engine::frame::Ms();
    }

    void Report(bool ok)
    {
        if (!g_on || !g_markMs) return;
        const uint64_t now = engine::frame::Ms();
        const Cnt c = g_cnt, m = g_mark;
        const long tx03 = c.udpTx03 - m.udpTx03, rx04 = c.udpRx04 - m.udpRx04, tcpTx = c.tcpTx - m.tcpTx, tcpRx = c.tcpRx - m.tcpRx;
        const long conn = c.connN - m.connN, connErr = c.connErr - m.connErr, rxErr = c.tcpRxErr - m.tcpRxErr;
        char a[32], u[32], r[32], l[32];
        const char* why = ok ? "OK"
            : (tx03 > 0 && rx04 == 0) ? "FAILED - UDP pings to the server got NO reply (UDP blocked on the way: firewall / router / ISP / VPN)"
            : (conn > 0 && connErr > 0) ? "FAILED - the TCP connect to the server failed"
            : (tcpTx > 0 && tcpRx == 0) ? "FAILED - TCP sent, nothing came back from the server"
            : (tx03 == 0 && tcpTx == 0) ? "FAILED - winmm sent nothing in the window"
            : "FAILED - server answered (cause not in the socket counts)";
        TO1_LOG("connect check: %s | %.1f s window | UDP 03 sent %ld (to %s, last %.1f s ago), 04 back %ld (from %s, last %s), other UDP in %ld, send errors %ld"
                " | TCP connects %ld (errors %ld, last error %ld, to %s), sends %ld, receives %ld (last %.1f s ago), receive errors / closes %ld",
            why, static_cast<double>(now - g_markMs) / 1000.0, tx03, IpStr(g_udpIp, g_udpPort, u, sizeof u),
            c.udpTx03Ms ? static_cast<double>(now - c.udpTx03Ms) / 1000.0 : -1.0, rx04, IpStr(g_rxIp, g_rxPort, r, sizeof r),
            c.udpRx04Ms ? (std::snprintf(l, sizeof l, "%.1f s ago", static_cast<double>(now - c.udpRx04Ms) / 1000.0), l) : "never",
            static_cast<long>(c.udpRx - m.udpRx) - rx04, static_cast<long>(c.udpTxErr - m.udpTxErr),
            conn, connErr, static_cast<long>(g_connLastErr), IpStr(g_connIp, g_connPort, a, sizeof a), tcpTx, tcpRx,
            c.tcpRxMs ? static_cast<double>(now - c.tcpRxMs) / 1000.0 : -1.0, rxErr);
        g_markMs = 0;
    }

} // namespace net::netdiag
