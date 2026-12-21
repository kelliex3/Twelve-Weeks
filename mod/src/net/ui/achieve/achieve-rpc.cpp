#include "net/ui/achieve/achieve-internal.hpp"

namespace net::ui::achieve::detail {

    bool Ask(uint8_t op, const uint8_t* pl, int plen, uint8_t want,
                char* reply, int cap)
    {
        sockaddr_in addr{};
        if (!net::daemon::Addr(&addr) || !net::account::HaveToken())
            return false;
        const size_t tok = std::strlen(net::account::Token());
        if (tok != kTokenLen || plen < 0 || 1 + plen > 4096 - 3)
            return false;
        uint8_t frame[4096];
        const int body = 1 + plen;
        auto* fh = reinterpret_cast<DaemonFrameHeader*>(frame);
        fh->len = static_cast<uint16_t>(body);
        fh->op = op;
        std::memcpy(frame + sizeof(DaemonFrameHeader), net::account::Token(), kTokenLen);
        if (plen > 0)
            std::memcpy(frame + sizeof(DaemonFrameHeader) + kTokenLen, pl,
                static_cast<size_t>(plen));

        char buf[kReplyCap];
        int sent = 0;
        const int got = net::daemon::Rpc(addr, frame, body + 2, buf,
                                            cap < kReplyCap ? cap : kReplyCap,
                                            kConnMs, kIoMs, kReplyMs, &sent);
        if (got < 3 || !sent) return false;
        const auto* rh = reinterpret_cast<const DaemonFrameHeader*>(buf);
        const int len = static_cast<int>(rh->len);
        if (len < 1 || len + 2 > got || rh->op != want)
            return false;
        const int ntext = std::min(len - 1, cap - 1);
        std::memcpy(reply, buf + sizeof(DaemonFrameHeader), static_cast<size_t>(ntext));
        reply[ntext] = 0;
        net::daemon::MarkAlive();
        return true;
    }

    bool AskTable(uint64_t now)
    {
        char text[kReplyCap];
        if (!Ask(static_cast<uint8_t>(NetDaemonOp::kAchTable), nullptr, 0,
                    static_cast<uint8_t>(NetDaemonOp::kAchTable), text, sizeof text))
            return false;
        const bool ok = ApplyTable(text);
        (void)now;
        return ok;
    }

    void ArmReport(uint64_t now)
    {
        if (g.endLatched) return;
        g.endLatched = true;
        g.repPend = true;
        g.repTries = 0;
        g.repLen = 0;
        g.repAt = now + kReportFirstMs;   // after the 0xE2 match report
    }

    void TickReport(uint64_t now)
    {
        if (!g.repPend || now < g.repAt) return;
        // Mission counters 1..63 now have a native producer: the same
        // g_mis_cnt tally net::clan::NoteAward feeds from the award path.
        uint16_t mis[kLabN]{};
        for (int id = 1; id < kLabN; ++id) {
            const int v = net::clan::mission::MatchCount(id);
            mis[id] = v <= 0 ? 0 : v > 65535 ? 65535 : static_cast<uint16_t>(v);
        }
        if (g.repLen == 0)
            g.repLen = BuildReport(g.cnt, mis, kLabN, g.seq, g.rep);
        char reply[kReplyCap];
        const bool ok = Ask(static_cast<uint8_t>(NetDaemonOp::kAchReport),
                            g.rep.Bytes(), g.repLen,
                            static_cast<uint8_t>(NetDaemonOp::kAchReport),
                            reply, sizeof reply);
        if (ok) {
            ApplyTable(reply);
            g.repPend = false;
            g.repLen = 0;
            ++g.seq;
            g.endLatched = false;
            return;
        }
        ++g.repTries;
        if (g.repTries >= kReportMaxTries) {
            g.repPend = false;
            g.endLatched = false;
            TO1_LOG("ach: 0xA9 gave up after %d tries\n", g.repTries);
            return;
        }
        g.repAt = now + (g.repTries == 1 ? kReportFailMs : kReportRetryMs);
    }

    void TickLive(uint64_t now)
    {
        if (!g.table.live || !net::match::liveness::Live() || now < g.liveNext)
            return;
        g.liveNext = now + kLivePeriodMs;
        // ext ach_cnt_now(): mission ids 1..63 come from g_mis_cnt, so a
        // live (0xAB) unlock sees this match's mission progress too.
        uint16_t mis[kLabN]{};
        for (int id = 1; id < kLabN; ++id) {
            const int v = net::clan::mission::MatchCount(id);
            mis[id] = v <= 0 ? 0 : v > 65535 ? 65535 : static_cast<uint16_t>(v);
        }
        const int i = NextLive(g.table, g.cnt, mis, kLabN, g.liveBase,
                                g.liveTries, g.liveAt, now);
        if (i < 0) return;
        LivePacket pl;
        const int len = BuildLive(g.cnt, mis, kLabN, pl);
        char reply[kReplyCap];
        const bool ok = Ask(static_cast<uint8_t>(NetDaemonOp::kAchLive), pl.Bytes(), len,
                            static_cast<uint8_t>(NetDaemonOp::kAchLive),
                            reply, sizeof reply);
        g.liveTries[i] = ok ? kLiveMaxTries : static_cast<uint8_t>(g.liveTries[i] + 1);
        g.liveAt[i] = now;
        if (!ok) return;
        for (int k = 0; k < kLabN; ++k)
            g.liveBase[k] = g.cnt[k] > 65535 ? 65535 : static_cast<uint16_t>(std::max(0, g.cnt[k]));
        ApplyTable(reply);
    }

} // namespace net::ui::achieve::detail
