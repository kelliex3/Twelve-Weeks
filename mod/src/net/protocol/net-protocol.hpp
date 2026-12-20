#pragma once

#include <cstdint>
#include <cstddef>
#include <cstring>

#ifndef NET_PROTOCOL_HAS_STRINGID
using NetSid64 = uint64_t;
#endif

constexpr uint32_t kNetMagic = 0x4F523254;  // 'T2RO'
// was tools/features/slots8.py (8-player / 4v4 support). The shipped base binary was compiled
// with kMaxNetPlayers = 4, so slots8.py relocated the 4-entry tables and unrolled loops to 8.
// The source is already driven entirely by kMaxNetPlayers, so the port is just the constants:
// 8 net slots and the roster/protocol bump (0x29 -> 0x2A) that keeps a 4-slot build from
// parsing an 8-slot roster. Rebuild with -DTO1_SLOTS4=1 for a 4-player client.
#ifdef TO1_SLOTS4
constexpr int   kMaxNetPlayers = 4;
constexpr uint16_t kProtocolVersion = 41;
#else
constexpr int   kMaxNetPlayers = 8;
constexpr uint16_t kProtocolVersion = 42;
#endif
constexpr uint16_t kNetDefaultPort = 7777;
constexpr int   kMaxAnimCmdDwords = 1280;
constexpr int   kNetNameLen = 24;      // player display name
constexpr int   kNetLookLen = 40;      // look/model string ("marlene-player")
constexpr uint8_t kInvalidSlot = 0xFF;
constexpr uint8_t kBroadcastSlot = 0xFF;     // event target: everyone
constexpr float  kNetTimeoutSeconds = 5.0f;     // silence -> peer dropped
constexpr float  kHelloResendSeconds = 0.5f;     // client join retry
constexpr float  kJoinGiveUpSeconds = 10.0f;
constexpr float  kEventResendSeconds = 0.1f;     // reliable event retry
constexpr float  kEventExpireSeconds = 5.0f;     // give up resending after
constexpr int   kMaxPerks = 16;


constexpr size_t kPathMtuPayload = 1472;

#pragma pack(push, 1)




enum class NetBackpackPayload : uint8_t {
  kPhase   = 1,  // MSG_BACKPACK phase broadcast (BP_VER 1)
  kSpinec   = 0x54, // recorded spine-c track chunk (BPT1 / BPT2 files)
  kRoot    = 0x55, // recorded root track chunk (BPR1 / BPR2 files)
};

#include "net-daemon-protocol.hpp"

enum NetEventType : uint8_t {  NEVT_OPEN_DOOR,     // DoorOpenEvent
  NEVT_CHAT,        // string
  NEVT_THROWPROJECTILE,  // ProjectileThrowEvent
  NEVT_TAKE_DAMAGE,    // PlayerDamageEvent
  NEVT_PLAYER_DEATH,    // PlayerDeathEvent
  NEVT_PLAYER_MELEE_ATTACK,// melee action sid
  NEVT_MATCH_TIMER_SYNC,  // MatchStateSync
  NEVT_FIRE_SHOT,     // FireShotEvent
  NEVT_MATCH_OVER,     // MatchOverEvent
  NEVT_MARK_PLAYER,    // AimMarkEvent
  NEVT_VOX_LINE,      // VoxLineEvent
  NEVT_RESPAWN_REQUEST,
  NEVT_RESPAWN_GRANT,
  NEVT_PING,
  NEVT_SUSPICIOUS_PROCESS,
  NEVT_DEBUGGING,
  NEVT_PLAYER_EXECUTION,  // ExecutionEvent -- the move is starting, play your half
  NEVT_EXECUTION_REQUEST, // ExecutionRequestEvent -- may I execute you?
  NEVT_EXECUTION_REPLY,  // ExecutionReplyEvent  -- yes / no

  NEVT_FINISHER_END      = 0x41,
  NEVT_ARMOR             = 0x42,
  NEVT_DOWNED            = 0x43,
  NEVT_REVIVE            = 0x44,
  NEVT_STUNNED           = 0x45,
  NEVT_FIN_POS           = 0x46,  // ext MSG_FIN_POS: the attacker's view of the finisher pair
  NEVT_REACH             = 0x47,
  NEVT_GUN_EXEC          = 0x48,
  NEVT_EXEC_E            = 0x49,
  NEVT_ARMOR_HIT         = 0x4A,
  NEVT_PSYNC             = 0x4B,
  NEVT_KNOCKDOWN         = 0x4C,
  NEVT_DMELEE            = 0x4E,
  NEVT_STUN_BURST        = 0x4F,
  NEVT_SKILLS            = 0x50,
  NEVT_GIFT              = 0x53,
  NEVT_GIFT_STOCK        = 0x56,
  NEVT_GIFT_ACK          = 0x57,
  NEVT_FACTION_LOOK      = 0x58,  // ext MSG_FACTION_LOOK: the faction look sync
  NEVT_CUSTOM_LOOK       = 0x59,
  NEVT_BACKPACK          = 0x5B,
  NEVT_BS                = 0x5C,
  NEVT_INTERROGATE       = 0x60,
  NEVT_MINE              = 0x62,
  NEVT_KNIFE            = 0x64,  // ext MSG_KNIFE: the knife selection
  NEVT_CLOOT             = 0x66,
  NEVT_MEDKIT            = 0x67,
  NEVT_ISPOT             = 0x68,
  NEVT_PSTOW            = 0x6A,  // ext MSG_PSTOW: the sender's loadout guns
  NEVT_BOMB_BURST       = 0x6B,  // ext MSG_BOMB_BURST: the sender's nail bomb burst
  NEVT_HIT_REL           = 0x6C,
  NEVT_HITFX            = 0x6D,  // ext MSG_HITFX: the victim reports a hit marker
  NEVT_XBOLT             = 0x6E,
  NEVT_INTRO_GUARD       = 0x6F,  // ext MSG_INTRO_GUARD: the sender's intro runs / is over
  NEVT_DEATHREACT        = 0x72,
  NEVT_HITREACT          = 0x73,
  NEVT_GORE_SYNC         = 0x74,  // ext MSG_GORE_SYNC: the shooter's killing shot on a downed player
  NEVT_MARKPT            = 0x77,
  NEVT_GLASS             = 0x7A,
  NEVT_EXPBOW_BURST      = 0x7B,
  NEVT_STUN_REST         = 0x7C,  // ext MSG_STUN_REST: the sender's stun / smoke bomb rests here
  NEVT_BOMB_TRACK        = 0x7D,  // ext MSG_BOMB_TRACK: the sender's live bomb position / velocity
  NEVT_FLAME             = 0x90,
  NEVT_SCOPE_GLINT       = 0x91,
  NEVT_PAIRTEST          = 0x92,
  NEVT_BLASTRES          = 0x93,
  NEVT_KFWEAPON          = 0x94,
  NEVT_BOXOPEN           = 0x95,  // ext MSG_BOXOPEN: the supply-box reach gesture
  NEVT_UPGSYNC           = 0x96,  // ext MSG_UPGSYNC: the sender's weapon upgrades
  NEVT_DODGE_SWING       = 0x97,
  NEVT_DODGE_RES         = 0x98,
  NEVT_DODGE_PRESS       = 0x99,
  NEVT_HITREACT2         = 0x9A,
  NEVT_WPNBREAK          = 0x9B,  // ext MSG_WPNBREAK: melee weapon break (wpnbreak.c)
  NEVT_MEX               = 0x9C,
  NEVT_HELPCALL          = 0x9D,
  NEVT_MV3               = 0x9E,
  NEVT_SRVSPN            = 0xA1,
  NEVT_MOWN              = 0xA6,
  NEVT_FLASH             = 0xAB,
  NEVT_WEATHER           = 0xAC,
  NEVT_SHOTRAY           = 0xAF,
  NEVT_DRAGON            = 0xB7,
  NEVT_CHAT_C7           = 0xC7,
  NEVT_VOICE             = 0xD0,
};

// ---- other wire opcodes introduced by the ext -> mod port -------------------------------
// One source of truth for every byte that goes on a wire. Peer events use NetEventType above;
// the direct-melee helper, the daemon RPC services and the backpack payload versions live
// here so a feature module never has to pin its own copy of an ext byte. Values are the ext's
// exact numbers -- do not renumber them (they must interoperate during cutover).




// 0xD8 sub-ops used by the in-game chat (tools/social.py). The 0xD8/0xD9 op pair is
// already registered above; these are the exact sub-byte values from chat.c, kept here
// so no feature module pins its own copy of a wire number.




#pragma pack(pop)

// The item / world messages that are NOT NetEventType ids (checked before the
// event switch): one home for every owner.

// the session / replication wire (split out of this monolith)
#include "net-session-protocol.hpp"

// the event wire structs (split out of this monolith)
#include "net-events-protocol.hpp"
