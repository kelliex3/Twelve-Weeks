#pragma once

// Part of net-core.hpp (include that, not this): types, constants, wire field offsets and the Mv3nIo / Mv3nCtx structs.
#include "types.hpp"
#include "engine/core/math.hpp"

#include <cstdarg>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>


namespace melee::mv3 {

#ifndef MV3N_LOGCAP
#define MV3N_LOGCAP(c, n) ((c)++ < (n))
#endif

#define MV3N_SLOTS 8
#define MV3N_IH 256             // per-slot input ring (frames): > MV3_HIST + MV3_DELAY_MAX + catch-up
#define MV3N_PKT 120            // max payload
#define MV3N_K 7                // input frames per INPUT packet: 34 + 12 * 7 = 118 bytes
#define MV3N_HDR 34
#define MV3N_HASH_EVERY 30
#define MV3N_CTLQ 32
#define MV3N_CHUNK 100          // SNAP fragment payload
#define MV3N_INLEN 20
#define MV3N_FRAME_US(f) (static_cast<int64_t>((f)) * 50000 / 3)     // 1e6 / 60
#define MV3N_CATCHUP 8          // max sim steps per tick going forward
#define MV3N_STALL_END_US 2500000       // stalled this long (a member's inputs stopped) -> the session ends
#define MV3N_SILENT_US 3000000
#define MV3N_FAR_MM 4000        // leave rule: nearest enemy > 4 m ...
#define MV3N_FAR_FRAMES 60      // ... for 1 s
#define MV3N_JOIN_LEAD 30       // a join lands >= 30 frames after the master's current frame

// Field masks / shifts of the packed wire and ring values, named once.
// (The byte offsets themselves are the documented packet layout.)
static constexpr uint32_t kSeenRing      = 32;          // recent-input dedupe ring
static constexpr uint32_t kPropCtrBits   = 12;          // propose id: [me][12-bit counter]
static constexpr uint32_t kPropCtrMask   = (1u << kPropCtrBits) - 1;
static constexpr uint32_t kOfferJoinBit  = 1;           // PROPOSE flag: come join
static constexpr uint32_t kSmpRing       = 16;          // RTT samples
static constexpr uint32_t kHashRing      = 8;           // confirmed-hash ring

// ---- wire field offsets -------------------------------------------------
// Every packet is a byte buffer of little-endian fields (Mv3nW16/R16 ...).
// The offsets are named here instead of spelled inline in the codec.
namespace InWire {              // the 20-byte Mv3In payload
    constexpr int kBtn = 0, kSx = 1, kSy = 2, kWset = 3;
    constexpr int kPx = 4, kPz = 8, kPy = 12;
    constexpr int kYaw = 16, kFlags = 18;
    constexpr int kSize = 20;
}
namespace InputWire {           // INPUT: one header, then kCount entries
    constexpr int kOp        = 0;
    constexpr int kSess      = 1;
    constexpr int kF0        = 3;
    constexpr int kCount     = 5;
    constexpr int kAck       = 6;
    constexpr int kCur       = 8;
    constexpr int kAdv       = 10;
    constexpr int kHashFrame = 11;
    constexpr int kHash      = 13;
    constexpr int kPrevPx    = 17;
    constexpr int kPrevPz    = 21;
    constexpr int kPrevPy    = 25;
    constexpr int kPrevYaw   = 29;
    constexpr int kHp        = 31;
    constexpr int kHpIdx     = 33;
    constexpr int kHdr       = 34;
    // one entry
    constexpr int kEntBtn    = 0;
    constexpr int kEntSx     = 1;
    constexpr int kEntSy     = 2;
    constexpr int kEntBits   = 3;    // InputEntryBits: wset | flags | leave
    constexpr int kEntDpx    = 4;
    constexpr int kEntDpz    = 6;
    constexpr int kEntDpy    = 8;
    constexpr int kEntDyaw   = 10;
    constexpr int kEnt       = 12;
}
// Typed INPUT packet views (Mv3nSendInput / Mv3nRxInput). The bitfield is
// the packed input byte: wset (3), the four wire flags, leave (1).
union InputEntryBits {
    uint8_t raw;
    struct Bits {
        uint8_t wset     : 3;
        uint8_t canMelee : 1;
        uint8_t sprint   : 1;
        uint8_t rest     : 2;
        uint8_t leave    : 1;
    } bits;
};
static_assert(sizeof(InputEntryBits) == 1);
#pragma pack(push, 1)
struct InputEntryWire {
    uint8_t        btn;      // +0
    uint8_t        sx;       // +1
    uint8_t        sy;       // +2
    InputEntryBits bits;     // +3
    uint16_t       dpx;      // +4
    uint16_t       dpz;      // +6
    uint16_t       dpy;      // +8
    uint16_t       dyaw;     // +10
};
struct InputHeaderWire {
    uint8_t  op;         // +0
    uint16_t sess;       // +1
    uint16_t f0;         // +3
    uint8_t  count;      // +5
    uint16_t ack;        // +6
    uint16_t cur;        // +8
    uint8_t  adv;        // +10
    uint16_t hashFrame;  // +11
    uint32_t hash;       // +13
    uint32_t prevPx;     // +17
    uint32_t prevPz;     // +21
    uint32_t prevPy;     // +25
    uint16_t prevYaw;    // +29
    uint16_t hp;         // +31
    uint8_t  hpIdx;      // +33
};
struct InputPacketWire {
    InputHeaderWire hdr;
    InputEntryWire  ent[MV3N_K];
};
#pragma pack(pop)
static_assert(sizeof(InputEntryWire) == InputWire::kEnt);
static_assert(sizeof(InputHeaderWire) == InputWire::kHdr);
static_assert(offsetof(InputHeaderWire, count) == InputWire::kCount);
static_assert(offsetof(InputHeaderWire, hpIdx) == InputWire::kHpIdx);
static_assert(offsetof(InputPacketWire, ent) == InputWire::kHdr);

namespace InitWire {            // one fighter's init: [u8 team][u16 hp][Mv3In]
    constexpr int kTeam = 0;
    constexpr int kHp   = 1;
    constexpr int kIn   = 3;
    constexpr int kSize = 3 + MV3N_INLEN;
}
namespace StartWire {           // START: [op][sess][ts][t0][seed][delay][count][fighters]
    constexpr int kOp      = 0;
    constexpr int kSess    = 1;
    constexpr int kTs      = 5;
    constexpr int kT0      = 13;
    constexpr int kSeed    = 21;
    constexpr int kDelay   = 25;
    constexpr int kCount   = 26;
    constexpr int kFirst   = 27;
    constexpr int kFighter = 4 + MV3N_INLEN;
    constexpr int kSlot    = 0;
    constexpr int kTeam    = 1;
    constexpr int kHp      = 2;
    constexpr int kIn      = 4;
}
namespace SnapWire {            // SNAP fragment
    constexpr int kOp     = 0;
    constexpr int kSess   = 1;
    constexpr int kFrame  = 5;
    constexpr int kIdx    = 9;
    constexpr int kCnt    = 10;
    constexpr int kReason = 11;
    constexpr int kData   = 12;
}
namespace OfferWire {           // PROPOSE / ACCEPT: [flag][delay][init][master][sess]
    constexpr int kFlag       = 5;
    constexpr int kDelay      = 6;
    constexpr int kInit       = 7;
    constexpr int kMaster     = kInit + InitWire::kSize;   // PROPOSE only
    constexpr int kMasterSess = kMaster + 1;               // PROPOSE only
    constexpr int kMin        = kInit + InitWire::kSize;
}
namespace RedirectWire {        // REDIRECT: [master][sess]
    constexpr int kMaster = 5;
    constexpr int kSess   = 6;
    constexpr int kSize   = 8;
}
namespace JoinReqWire {         // JOINREQ: [init]
    constexpr int kInit = 5;
}
namespace JoinWire {            // JOIN: [frame][slot][team][hp][in][ts][t0][seed][delay][me][mask]
    constexpr int kFrame = 5;
    constexpr int kSlot  = 9;
    constexpr int kTeam  = 10;
    constexpr int kHp    = 11;
    constexpr int kIn    = 13;
    constexpr int kTs    = 33;
    constexpr int kT0    = 41;
    constexpr int kSeed  = 49;
    constexpr int kDelay = 53;
    constexpr int kMe    = 54;
    constexpr int kMask  = 55;
    constexpr int kSize  = 56;
}
namespace EndWire {             // END: [reason]
    constexpr int kWhy  = 5;
    constexpr int kSize = 6;
}
namespace CtlWire {             // the prefix every packet shares; reliable ones carry a sequence
    constexpr int kOp   = 0;
    constexpr int kSess = 1;
    constexpr int kSeq  = 3;
    constexpr int kHdr  = 5;
}
namespace PingWire {            // PING / PONG: [op][sess][t1][now][off]
    constexpr int kOp   = CtlWire::kOp;
    constexpr int kSess = CtlWire::kSess;
    constexpr int kT1   = 3;
    constexpr int kNow  = 11;
    constexpr int kOff  = 19;
}
static_assert(InWire::kSize == MV3N_INLEN, "Mv3In wire size");
static_assert(InputWire::kHdr == MV3N_HDR, "INPUT header size");
static_assert(InputWire::kHdr + InputWire::kEnt * MV3N_K <= MV3N_PKT, "INPUT packet fits");
static_assert(InitWire::kSize == 3 + MV3N_INLEN, "INIT payload size");
static_assert(StartWire::kFirst + 2 * StartWire::kFighter <= MV3N_PKT, "START fits two fighters");

enum { MV3N_OP_INPUT =
        1, MV3N_OP_PROPOSE, MV3N_OP_ACCEPT, MV3N_OP_START,
        MV3N_OP_REDIRECT, MV3N_OP_JOINREQ, MV3N_OP_JOIN, MV3N_OP_SNAP,
        MV3N_OP_CACK, MV3N_OP_END,
    MV3N_OP_PING, MV3N_OP_PONG
};
enum { MV3N_IDLE, MV3N_PROPOSING, MV3N_ACCEPTED, MV3N_JOINREQ,
        MV3N_JOINWAIT, MV3N_ACTIVE, MV3N_LINGER };
enum { MV3N_END_OVER =
        1, MV3N_END_LEFT, MV3N_END_MATCH, MV3N_END_STALL, MV3N_END_SILENT,
        MV3N_END_DESYNC, MV3N_END_ABORT };
static const char *const MV3N_END_NAME[] =
    { "?", "bubble over", "left", "match end", "stall", "peer silent",
"desync storm", "aborted" };

typedef struct {
    void *user;
    void (*send)(void *user, uint32_t to, const uint8_t * b, int len);
    void (*input)(void *user, Mv3In * out);    // mv3_glue_input
    void (*events)(void *user, const Mv3Evbuf * ev, int resim);        // mv3_glue_events
    void (*rolled_back)(void *user, uint32_t to_frame); // mv3_glue_rolled_back
    void (*frame)(void *user, const Mv3World * w);     // mv3_glue_frame
     int16_t(*hp) (void *user); // our hp x10 now (bubble start / join)
    int (*team_of)(void *user, uint32_t slot);
    float (*rtt_ms)(void *user, uint32_t slot); // prior RTT (psync pings), <= 0 unknown
    void (*log)(void *user, const char *msg);
    void (*hash_note)(void *user, uint32_t frame, uint32_t h);  // optional (tests): every confirmed hash computed
} Mv3nIo;

// hp_set / hp: the owner's engine hp x10 changed at this frame (mv3_net_set_hp) - every sim sets the fighter's hp before stepping it; never predicted
typedef struct {
    uint32_t f;
    uint8_t known, leave, used_ok, hp_set, used_hp_set, pad[3];
    int16_t hp, used_hp;
    Mv3In in, used;
} Mv3nIent;

typedef struct {
    Mv3nIent r[MV3N_IH];
    uint32_t first, contig, hi; // inputs first..contig all known; hi = highest known
    Mv3In base;
    uint8_t has_base;           // prediction when nothing is known yet
    // network (this slot as a peer)
    uint8_t dest;               // our INPUT / PING go to it
    uint32_t acked;             // it holds our inputs up to here
    uint32_t sent_hi;
    uint64_t last_tx_us, last_rx_us, last_ping_us, left_us;
    uint32_t left_f;
    uint32_t alt;
    struct {
        int64_t d, rtt;
    } smp[16];
    int smp_i, smp_n;
    int64_t d_us, rtt_us;
    int have_d;
    int64_t their_off;
    float adv_e;
    int8_t my_adv;
    uint32_t rx_hf, rx_h;
    uint8_t rx_have;
    uint32_t cmp_hf, cmp_floor;
    uint64_t last_snap_us, invite_us;
    uint16_t seen[32];
    uint8_t seen_i;
} Mv3nPeer;

typedef struct {
    Mv3nIo io;
    uint8_t me;
    int state;
    uint16_t sess, prop_id, prop_ctr, cseq;
    uint8_t prop_slot, prop_master, delay, my_delay;
    uint64_t prop_us;
    uint32_t seed;
    int64_t t0, off, trim;      // us
    uint32_t cur, conf, floor, end_f, leave_f, own_hi, hp_chg_f;
    int16_t own_hp, hp_sent;    // our engine hp as last reported / as last put in our input stream (-1 unknown)
    int end_why;
    char leave_why[32];
    uint64_t start_us, end_wait_us, stall_us, linger_us, act_us;
    Mv3World w;
    Mv3World snap[MV3_HIST];
    uint32_t snap_f[MV3_HIST];
    Mv3Evbuf ev;
    Mv3nPeer p[MV3N_SLOTS];
    struct {
        uint32_t f;
        uint8_t slot, team, on, pad;
        int16_t hp;
        Mv3In in;
    } j[MV3_MAX_F];
    struct {
        uint32_t slot, f;
        uint8_t on;
    } jsnap[MV3_MAX_F];         // master: the joiner waits for our world at f
    struct {
        uint32_t f, h;
    } myh[8];
    uint32_t next_hf;
    uint32_t rb_to;
    uint8_t rb_pending;
    uint32_t far_n;
    struct {
        uint8_t on, dest, len, ts_off;
        uint16_t cq;
        uint64_t next_us;
        int tries;
        uint8_t b[MV3N_PKT];
    } q[MV3N_CTLQ];
    struct {
        uint8_t from, cnt, reason;
        uint32_t f, mask;
        uint8_t d[sizeof(Mv3World) + MV3N_CHUNK];
    }
    srx;
    // stats: s_* session totals, w_* the current 5 s window
    uint32_t s_rb, s_rbf, s_rbmax, s_stall, s_desync, s_resync, s_steps;
    uint32_t w_rb, w_rbf, w_rbmax, w_stall, w_desync, w_late;
    uint64_t w_us;
    uint32_t n_logs[16];
}
Mv3nCtx;

// ---------------------------------------------------------------- small helpers

} // namespace melee::mv3
