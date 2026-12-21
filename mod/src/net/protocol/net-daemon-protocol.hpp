#pragma once

#include <cstdint>

// The daemon wire enums (the matchmaker / daemon RPC channel), split from
// net-protocol.hpp so the daemon protocol has its own home. net-protocol.hpp
// includes this header, so existing consumers are unchanged.

enum class NetDirectOp : uint8_t {
  kData = 0x05,  // direct peer payload (ext netdirect.c)
  kHello = 0x06,  // direct peer handshake
  kAck  = 0x07,  // direct peer handshake reply
};

// NOTE - the daemon op namespace overlaps the peer event namespace numerically:
//   kData 0x05 / kHello 0x06 / kAck 0x07 / kAchLive 0xAB / kAfkTrailer 0xAF /
//   kClanPageRep 0xB7  vs the NetEventType ids of the same bytes.
// They are two distinct sockets' namespaces - a byte is read as a NetDaemonOp on
// the daemon connection and as a NetEventType on the peer channel - so nothing is
// ambiguous at runtime. The NEVT side cannot move (0x05-0x07 are the spared early
// block, 0xAB/0xAF/0xB7 are ext-pinned); renumbering this side is a daemon wire
// change that awaits an explicit decision.

enum class NetDaemonOp : uint8_t {
  kAfkTrailer   = 0xAF,  // 4-byte tag inside the 0xE3 report: [0xAF][u16 idle s][flags]
  kJipTeamSwap  = 0xA7,  // trailing [u8 n][n x (slot, team)] block in the 0xE5 reply
  // 2013 CLAN state / page / post-match report (tools/ext/t2r-ext.c, clan13.c).
  // Same server socket as every other daemon RPC here; pinned to the ext bytes so an
  // ext client and a mod client can talk to the same daemon during the cutover.
  kClanPageReq  = 0xB6,  // [64B token][u8 lang][u8 section][u32 seen id][u16 day][u8 cap=1]
  kClanPageRep  = 0xB7,  // "<section text>" (tab-separated rows, parsed by clan-page-core.hpp)
  kClanStateRead = 0xE0,  // [64B token] -> kClanStateReply
  kClanStateReply = 0xE1,  // "fac=1 st=1 day=3 ..." (parsed by clan-state.hpp)
  kClanReport   = 0xE2,  // [64B token][u32 seq][u32 parts][u8 flags][u8 n][n x (u8 label,u16 count)]
  // REPORT PLAYER (tools/ext/report.c, build 202): [64B token]->0xD7 match list, [64B token][1][bits][slot][8B mid][u16 len][text]->0xD5.
  kReportListReq = 0xD6,  // [64B token] -> kReportListRep
  kReportListRep = 0xD7,  // "n=..\nm|<mid>|<age>\np|<mid>|<slot>|<steamid>|<name>.."
  kReportReq   = 0xD4,  // [64B token][u8 1][u8 bits][u8 slot][8B mid][u16 len][text] -> kReportRep
  kReportRep   = 0xD5,  // "ok=1 code=R12" / "ok=0 err=.."
  kClanChooseSide = 0xE4,  // [64B token][u8 side+1][u8 caps=0x01] -> kClanStateReply
  // Build-191 map vote (tools/daemon.py T2R_MAP_VOTE / tools/ext/mfnr.c).
  // Both requests answer with the same 0xEB state text; the option byte is
  // written only by 0xEC. Names pinned to the ext bytes for cutover.
  kMapVoteRead  = 0xEA,  // [64B token] -> kMapVoteReply
  kMapVoteReply  = 0xEB,  // "st=1 n=3 m0=... v0=... my=-1 w=-1 pc=2 ..."
  kMapVoteSend  = 0xEC,  // [64B token][u8 option] -> kMapVoteReply
  // 2013 one-use boosters / daily missions (tools/ext/t2r-ext.c, clan.py).
  // Same daemon socket; names pinned to the ext bytes. Both requests answer
  // with the same 0xE9 meta text; 0xEE is the state-changing booster pick.
  kMetaRead    = 0xE8,  // [64B token] -> kMetaReply
  kMetaReply   = 0xE9,  // "v=1 bc1=2 ... bp=3 ba=0 bn=4 mi=1 mp=2 ... mf=8"
  kBoosterPick  = 0xEE,  // [64B token][u8 booster id] -> kMetaReply
  kMissionPick  = 0xEF,  // [64B token][u8 mission id] -> kMetaReply (build-202 clan13 CHOOSE MISSION)
  // Achievements client half (tools/ext/achieve.c). Same ext bytes, added as
  // names only -- no existing opcode is moved during cutover.
  // HWID report (tools/ext/hwid.c): [64B token][ver1][mask][12B per present bit] -> kHwidAck "ok=1".
  kHwidReport   = 0xB2,  // hardware-id report [token][ver][mask][12B per present bit]
  kHwidAck    = 0xB3,  // "ok=1" reply
  kAchReport   = 0xA9,  // [64B token][u32 seq][u8 n][n x (u8 label,u16 count)] -> table
  kAchTable    = 0xAA,  // [64B token] -> "ACH <unlocked> <tot>\n<rows>\n[LIVE 1]"
  kAchLive    = 0xAB,  // [64B token][u8 n][n x (u8 label,u16 count)] -> table
  kNoticePoll   = 0xBA,  // notice poll
  kNoticeReply  = 0xBB,  // notice reply
  kRequeuePoll  = 0xBC,  // requeue poll
  kRequeueReply  = 0xBD,  // requeue reply
  kRankTable   = 0xBF,  // request and reply are the same byte
  kFriendsRequest = 0xD8,
  kFriendsReply  = 0xD9,
  // Per-team gun limit (tools/ext/gunlimit.c, op 0xDE / 0xDF): [64B token][u16 mask] ->
  // "on=.. team=.. mask=.. deny=.. full=.. pend=..".
  kGunlimitReq  = 0xDE,  // [64B token][u16 intended limit mask] -> kGunlimitRep
  kGunlimitRep  = 0xDF,  // key=value reply, parsed by net/match/gunlimit/gunlimit-core.hpp
  // Interrogation mode (tools/ext/interrogation.c, op 0xDC / 0xDD): [64B token][u8 sub][u16 seq][u8 arg] ->
  // key=value reply.
  kInterrogatReq = 0xDC,  // [64B token][u8 sub][u16 seq][u8 arg] -> kInterrogatRep
  kInterrogatRep = 0xDD,  // key=value reply, parsed by net/match/interrogation/interrogation-core.hpp
  // Dedicated match client half (tools/ext/dedicated.c, op 0xC4 / 0xC5):
  // [64B token][u8 canPlay][u8 n][n x (u8 index,u16 rtt)][u8 pref] -> kDedicatedCapsReply.
  kDedicatedCaps   = 0xC4,
  kDedicatedCapsReply = 0xC5,  // [u8 n][n x (u8 iplen, ip, u16 port)], parsed by dedicated-core.hpp
  kJipClockReport = 0xE3,
  kJipClockReply = 0xE5,
  kPrivLobby    = 0xF8,  // the private-lobby block (net/ui/privlobby)
};

enum class NetDaemonChatSub : uint8_t {
  kSay  = 14, // S_CHAT
  kPSay = 15, // CH_S_PSAY
  kPChat = 16, // CH_S_PCHAT
  kMLog = 17, // CH_S_MLOG (server-side report-log copy)
  kLSay = 18, // CH_S_LSAY
  kLChat = 19, // CH_S_LCHAT
  kMute = 20, // CH_S_MUTE (Twelve-Weeks-Main 5c1f540 social.py S_MUTE): "am I muted"
  kACHAT = 22, // CH_S_ACHAT (5c1f540 social.py S_ACHAT): the admin lines of our match; arg = last id seen
};

// The netdiag performance report (ext clan_send): the 0xCA op carries
// [64B token][perf body] after the frame header.
inline constexpr uint8_t kOpPerfReport = 0xCA;

// The daemon frame every RPC uses: [u16 len][u8 op][body].
#pragma pack(push, 1)
struct DaemonFrameHeader {
    uint16_t len;
    uint8_t  op;
};
#pragma pack(pop)
static_assert(sizeof(DaemonFrameHeader) == 3, "daemon frame");
