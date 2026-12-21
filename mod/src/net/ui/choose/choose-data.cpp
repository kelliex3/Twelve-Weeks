#include "net/ui/choose/choose-internal.hpp"

namespace net::ui::choose {


    bool SendSide(int side)
    {
        sockaddr_in addr{};
        if (!net::daemon::Addr(&addr) || !net::account::HaveToken())
            return false;
        const char* tok = net::account::Token();
        if (std::strlen(tok) != kChooseTokenLen || side < 0 || side > 1)
            return false;
        // caps is CLAN_CAP_RECHOOSE either way: the daemon ignores it when
        // no re-choice is pending, exactly as the ext builds it.
        struct ChooseSideFrame {
            DaemonFrameHeader hdr;
            ChooseSideBody    body;
        } frame{};
        frame.hdr.len = static_cast<uint16_t>(sizeof frame.body);
        frame.hdr.op  = static_cast<uint8_t>(NetDaemonOp::kClanChooseSide);
        std::memcpy(frame.body.token, tok, kChooseTokenLen);
        frame.body.side = static_cast<uint8_t>(side + 1);
        frame.body.caps = kClanCapRechoose;
        static_assert(sizeof(ChooseSideFrame) == 3 + sizeof(ChooseSideBody), "0xE4 frame");

        char rep[kReplyCap];
        int sent = 0;
        const int got = net::daemon::Rpc(addr, reinterpret_cast<const uint8_t*>(&frame),
                                         static_cast<int>(sizeof frame),
                                         rep, sizeof rep, kConnMs, kIoMs, kReplyMs, &sent);
        if (got < 3 || !sent)
            return false;
        int total = 0;
        if (net::daemon::FrameState(rep, got, sizeof rep, &total) != 1 || total > got)
            return false;
        const auto* rh = reinterpret_cast<const DaemonFrameHeader*>(rep);
        if (rh->op != static_cast<uint8_t>(NetDaemonOp::kClanStateReply))
            return false;
        net::daemon::MarkAlive();
        return true;
    }


    bool IntroSeen()
    {
        if (FILE* f = engine::exe_side::Open(kSeenFile, "r")) {
            std::fclose(f);
            return true;
        }
        return false;
    }

    void SaveIntroSeen()
    {
        if (FILE* f = engine::exe_side::Open(kSeenFile, "wb")) {
            std::fputs("1", f);
            std::fclose(f);
        }
    }

    int64_t IntroElapsed(const Intro& i, uint64_t now)
    {
        return static_cast<int64_t>(now) - static_cast<int64_t>(i.t0);
    }

} // namespace net::ui::choose
