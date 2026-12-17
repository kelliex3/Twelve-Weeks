#include "net/match/player/hwid.hpp"

#include "loader/hwid.hpp"

#include "log.hpp"
#include "net/base/net-account.hpp"
#include "net/online/daemon-rpc.hpp"
#include "net/protocol/net-protocol.hpp"

#include <winsock2.h>
#include <windows.h>

#include <cstring>
#include <vector>

namespace net::match::hwid {

    namespace {

        constexpr int kCompLen = 12;        // first 12 bytes of SHA-256("T2R-HWID1" tag data)
        constexpr int kMaxTries = 3;
        constexpr size_t kTokenLen = 64;

        // 0 not started, 1 gathering, 2 done; one gather per session.
        struct State {
            int done = 0, tries = 0, state = 0;
            uint64_t next = 0;
            uint8_t buf[2 + 36];
            int len = 0;
            int runs = 0;
        };

        State g;

        // **reuse `mod/src/loader/hwid.*` `::hwid::Get`.**
        // `::hwid::Get` already gathers + hashes sources once; this does NOT
        // re-read registry / SMBIOS / disk. `::hwid::Serialize` is the base
        // matchmaker block. `hwid.c` 0xB2 additionally uses `hw_comp`
        // 12-byte SHA-256("T2R-HWID1") components. No duplicate collection.
        void Build(State& s)
        {
            const ::hwid::Report& r = ::hwid::Get();
            int o = 2;
            s.buf[0] = 1;               // ver=1
            s.buf[1] = 0;               // mask

            auto put = [&](const ::hwid::ComponentHash& h, uint8_t bit) {
                for (int i = 0; i < kCompLen && o < 2 + 36; ++i)
                    s.buf[o++] = static_cast<uint8_t>(h[static_cast<size_t>(i)]);
                s.buf[1] |= bit;
            };

            if (r.hasMachineGuid) put(r.machineGuid, 1);
            if (r.hasSmbiosUuid)  put(r.smbiosUuid, 2);
            if (!r.diskSerials.empty()) put(r.diskSerials[0], 4);
            // MACs left out. `::hwid::Serialize` available for matchmaker users.

            s.len = s.buf[1] ? o : 0;
            s.state = 2;
            ++s.runs;
        }

    } // namespace

    void Reset() { g = State{}; }
    bool Done() { return g.done != 0; }
    int Tries() { return g.tries; }

    // `hwid_report_tick`: one gather (worker seam `Build`), slow retry, 3 tries.
    void Tick(uint64_t now)
    {
        if (g.done || g.tries >= kMaxTries || now < g.next) return;
        if (!g.next) { g.next = now + 6000; return; }   // 6 s after boot

        if (g.state == 0) {                              // gather once
            g.state = 1;
            Build(g);
            g.next = now + 500;
            return;
        }

        if (!g.len) { g.tries = kMaxTries; return; }

        sockaddr_in addr{};
        if (!net::daemon::Addr(&addr) || !net::account::HaveToken()) { g.next = now + 20000; return; }
        const char* token = net::account::Token();
        if (!token || std::strlen(token) != kTokenLen) { g.next = now + 20000; return; }

        // op kHwidReport 0xB2 [token][ver][mask][12B per present bit]
        uint8_t frame[3 + kTokenLen + 2 + 36];
        const int plen = g.len;
        const int n = 1 + static_cast<int>(kTokenLen) + plen;   // + op
        frame[0] = static_cast<uint8_t>(n);
        frame[1] = static_cast<uint8_t>(n >> 8);
        frame[2] = static_cast<uint8_t>(NetDaemonOp::kHwidReport);
        std::memcpy(frame + 3, token, kTokenLen);
        std::memcpy(frame + 3 + kTokenLen, g.buf, static_cast<size_t>(plen));

        char reply[64];
        int sent = 0;
        const int got = net::daemon::Rpc(addr, frame, n + 2, reply, sizeof reply - 1,
                                         2000, 2000, 2000, &sent);

        if (sent) { ++g.tries; g.next = now + 15000; } else { g.next = now + 20000; }

        // reply kHwidAck 0xB3 "ok=1": stop.
        const int len = got >= 3 ? (static_cast<uint8_t>(reply[0]) | (static_cast<uint8_t>(reply[1]) << 8)) : 0;
        if (len >= 1 && got >= len + 2
            && static_cast<uint8_t>(reply[2]) == static_cast<uint8_t>(NetDaemonOp::kHwidAck))
            g.done = 1;
    }

} // namespace net::match::hwid
