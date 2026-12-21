#include "net/ui/match-flow/match-flow-internal.hpp"

namespace net::ui::match_flow {

    void ResetRuntime()
    {
        g = Runtime{};
        core::Reset(g.m);
        g.lsTipCatDb = DbSlot{};
        g.lsTipDb = DbSlot{};
        g.lsSpinDb = DbSlot{};
    }

    int HornScene()
    {
        if (DEBUG::IS_TASK_ACTIVE(SID("starlight-levels"),
                                  SID("starlight-main-menu")))
            return 1;
        if (DEBUG::IS_TASK_ACTIVE(SID("starlight-levels"),
                                  SID("starlight-t2-main-menu")))
            return 2;
        const int fac = net::clan::Get().fac;
        return fac == 1 || fac == 2 ? fac : 0;
    }


    uintptr_t ModuleBase()
    {
        return gHooks.module ? reinterpret_cast<uintptr_t>(gHooks.module)
                       : reinterpret_cast<uintptr_t>(::GetModuleHandleW(nullptr));
    }

    void LsNoteMeta(uint64_t now)
    {
        g.lsMeta = g.meta;
        g.lsMetaHave = g.metaHave;
        g.lsMetaAt = now;
        g.lsMetaTry = now;
    }

    // One bounded [u16 len][op][64B token][<=1B payload] exchange.
#pragma pack(push, 1)
    struct RpcBody {
        char    token[kTokenLen];
        uint8_t payload;
    };
    struct RpcFrame {
        DaemonFrameHeader hdr;
        RpcBody           body;
    };
#pragma pack(pop)
    static_assert(sizeof(RpcFrame) == 3 + kTokenLen + 1, "vote / booster RPC frame");

    bool Ask(uint8_t op, const uint8_t* payload, int plen,
             char* reply, int cap, bool* sentOut ,
             uint8_t expected )
    {
        sockaddr_in a{};
        if (!net::daemon::Addr(&a) || !net::account::HaveToken())
            return false;
        if (std::strlen(net::account::Token()) != kTokenLen
            || plen < 0 || plen > 1)
            return false;
        RpcFrame frame{};
        const int n = 1 + plen;
        frame.hdr.len = static_cast<uint16_t>(n);
        frame.hdr.op = op;
        std::memcpy(frame.body.token, net::account::Token(), kTokenLen);
        if (plen > 0) frame.body.payload = payload[0];

        char buf[kReplyCap];
        int sent = 0;
        const bool poll = op == kOpRead || op == kOpMetaRead;
        const int got = net::daemon::Rpc(a, reinterpret_cast<const uint8_t*>(&frame), n + 2,
            buf, sizeof buf,
            poll ? (op == kOpRead ? kReadConnMs : kMetaConnMs) : kSendConnMs,
            poll ? (op == kOpRead ? kReadIoMs : kMetaIoMs) : kSendIoMs,
            poll ? (op == kOpRead ? kReadReplyMs : kMetaReplyMs) : kSendReplyMs,
            &sent);
        if (sentOut) *sentOut = sent != 0;
        if (got < 3 || !sent)
            return false;
        const auto* rh = reinterpret_cast<const DaemonFrameHeader*>(buf);
        const int len = static_cast<int>(rh->len);
        if (len < 1 || len + 2 > got || rh->op != expected)
            return false;
        const int ntext = len - 1;
        if (ntext < 0 || ntext >= cap)
            return false;
        std::memcpy(reply, buf + sizeof(DaemonFrameHeader), static_cast<size_t>(ntext));
        reply[ntext] = 0;
        net::daemon::MarkAlive();
        return true;
    }


    void RpcTick(uint64_t now, int stage)
    {
        const bool open = stage == 1 && g.m.ok && g.m.st == 1;
        const int votedMap = g.voted >= 0 && g.voted < core::kVoteN
            ? g.m.m[g.voted] : -1;

        // A click into a dead tunnel is re-sent when a newer state still
        // says another (or no) vote for the same option -> same map.
        if (core::NeedResend(g.voted, g.wantVote >= 0, open, g.busy,
                             g.m.my, g.votedMap, votedMap, g.m.n,
                             g.version, g.voteVer, g.resends)) {
            TO1_LOG("mfnr: option %d is not on the server (says %d) - resend %d\n",
                    g.voted, g.m.my, g.resends + 1);
            g.wantVote = g.voted;
            ++g.resends;
        }

        char text[kReplyCap];
        if (g.wantVote >= 0 && stage == 1 && !g.busy && now >= g.sendAt) {
            const uint8_t option = static_cast<uint8_t>(g.wantVote);
            const uint32_t ver = g.version;
            g.busy = true;
            bool sent = false;
            const bool ok = Ask(kOpSend, &option, 1, text, sizeof text, &sent);
            g.busy = false;
            // ext plays the cue and commits its optimism when the request
            // goes out, not when the state reply happens to come back.
            if (sent) {
                AUDIO::PLAY_SOUND(SID("sfx-select"));
                g.voted = g.wantVote;
                g.votedMap = g.voted < core::kVoteN && g.voted < g.m.n
                    ? g.m.m[g.voted] : -1;
                g.voteVer = ver;
                g.wantVote = -1;
                g.pollAt = now + core::kPollMs;
                g.lv = g.voted;
                g.lvmap = g.votedMap;
                g.lastVer = ~uint32_t{ 0 };
                TO1_LOG("mfnr: voted for option %d\n", g.voted);
            }
            if (ok) {
                if (core::Parse(g.m, text)) ++g.version;
                g.sendAt = 0;
            } else {
                // Only a daemon that never took the request is retried on
                // a timer; a lost reply waits for the next state via
                // NeedResend(), so the same vote is not blindly duplicated.
                g.sendAt = sent ? 0 : now + core::kResendMs;
            }
        } else if (g.active && now >= g.pollAt && !g.busy
                   && (stage == 1 || (g.sawVote && !core::Decided(g.m)))) {
            g.busy = true;
            const bool ok = Ask(kOpRead, nullptr, 0, text, sizeof text);
            g.busy = false;
            if (ok && core::Parse(g.m, text))
                ++g.version;
            g.pollAt = now + core::kPollMs;
        }

        if (core::Decided(g.m)) {
            g.voteMap = g.m.w;
            if (g.loggedW != g.m.w) {
                g.loggedW = g.m.w;
                TO1_LOG("mfnr: vote closed, map %d (%s) -> lobby map byte\n",
                        g.m.w, core::MapName(g.m.w));
            }
        }
    }

} // namespace net::ui::match_flow
