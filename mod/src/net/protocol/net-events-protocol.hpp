#pragma once

#include <cstdint>
#include <cstddef>
#include <cstring>

// The event wire structs (one per NetEventType), split from net-protocol.hpp.
// Included by net-protocol.hpp after the shared constants and the event enum.
// The shared NetSid64 alias and the event ids come from there.

#ifndef NET_PROTOCOL_HAS_STRINGID
using NetSid64 = uint64_t;
#endif

#pragma pack(push, 1)
// ext MSG_UPGSYNC 0x96: [u8 ver 1][u8 n][n x {u64 base weapon sid, u8 level 1..2}]
// - the weapon upgrades the sender carries.
struct UpgSyncHeader {
        uint8_t ver;
        uint8_t n;
};
struct UpgRow {
        uint64_t base;
        uint8_t  level;
};
static_assert(sizeof(UpgSyncHeader) == 2, "upgrade sync header");
static_assert(sizeof(UpgRow) == 9, "upgrade row");

// ext MSG_BOXOPEN 0x95: [u8 1 start / 0 cancelled][u8 stance 0 standing / 1 crouched].
struct BoxOpenMsg {
        uint8_t on;
        uint8_t stance;
};
static_assert(sizeof(BoxOpenMsg) == 2, "box open");

// ext MSG_BOMB_TRACK 0x7D: [f32 pos 3][f32 vel 3][u64 sid] - where the sender's
// own nail / stun / smoke bomb is and how fast it moves (every 3 frames).
struct BombTrackMsg {
        float    pos[3];
        float    vel[3];
        uint64_t sid;
};
static_assert(sizeof(BombTrackMsg) == 32, "bomb track");

// ext MSG_STUN_REST 0x7C: [f32 pos 3][u64 sid] - the sender's stun / smoke
// bomb rests there, so its fuse burst (the cloud) happens at that spot.
struct StunRestMsg {
        float    pos[3];
        uint64_t sid;
};
static_assert(sizeof(StunRestMsg) == 20, "stun rest");

// ext MSG_GORE_SYNC 0x74: [u8 headshot][u64 weapon][u8 victim - newer senders].
struct GoreSyncMsg {
        uint8_t  headshot;
        uint64_t weapon;
        uint8_t  victim;
};
static_assert(sizeof(GoreSyncMsg) == 10, "gore sync");
inline constexpr std::size_t kGoreSyncMin = 9;   // the victim byte is optional

// ext MSG_HITFX 0x6D: [u8 kind 1 molotov / 2 stun bomb / 3 blast].
struct HitFxMsg {
        uint8_t kind;
};
static_assert(sizeof(HitFxMsg) == 1, "hit fx");

// ext MSG_BOMB_BURST 0x6B: [f32 pos 3][u64 projectile sid].
struct BombBurstMsg {
        float    pos[3];
        uint64_t projectileSid;
};
static_assert(sizeof(BombBurstMsg) == 20, "bomb burst");

// ext MSG_PSTOW 0x6A: pstow_msg_t - the sender's loadout guns.
inline constexpr int kPstowMax = 6;   // PSTOW_MAX
struct PstowMsg {
        uint8_t  ver;
        uint8_t  n;
        uint8_t  seq;
        uint8_t  pad;
        uint64_t sid[kPstowMax];
};
static_assert(sizeof(PstowMsg) == 4 + kPstowMax * 8, "pstow");

// ext MSG_KNIFE 0x64: [u8 which 0 dagger-scar-lev / 1 knife-survival-mel].
struct KnifeMsg {
        uint8_t which;
};
static_assert(sizeof(KnifeMsg) == 1, "knife");

// ext MSG_INTRO_GUARD 0x6F: [u8 1 = the sender's intro runs / 0 = over].
struct IntroGuardMsg {
        uint8_t running;
};
static_assert(sizeof(IntroGuardMsg) == 1, "intro guard");

// ext MSG_FIN_POS 0x46: the victim's locator, the attacker's locator, the
// elapsed time and the "FPOS" magic.
struct FinPosMsg {
        float    vicPos[3];
        float    vicQuat[4];
        float    attPos[3];
        float    attQuat[4];
        uint16_t elapsed;
        uint32_t magic;      // 0x46504f53 = "FPOS"
};
static_assert(sizeof(FinPosMsg) == 62, "finisher position");

// ext MSG_FACTION_LOOK 0x58: [team][cur idx / 0xff][next idx][u16 life seq][FL_VER][counter]
struct FactionLookMsg {
        uint8_t  team;
        uint8_t  cur;
        uint8_t  next;
        uint16_t seq;
        uint8_t  ver;
        uint8_t  counter;
};


struct ExecutionEvent {
    uint8_t victimSlot;
    NetSid64 moveSid;
};
static_assert(sizeof(ExecutionEvent) == 9, "ExecutionEvent layout");

// A finisher is agreed BEFORE either machine commits to it. The attacker asks, the victim
// answers, and only an accepted request releases a puppet or starts a move. Without this both
// players could commit simultaneously and each end up holding a corpse for someone still alive
// -- reconcilable only after the fact, and only if both messages arrived.
struct ExecutionRequestEvent {
    uint8_t victimSlot;
};
static_assert(sizeof(ExecutionRequestEvent) == 1, "ExecutionRequestEvent layout");

struct ExecutionReplyEvent {
    uint8_t attackerSlot;
    uint8_t accepted;  // 0 = refused
};
static_assert(sizeof(ExecutionReplyEvent) == 2, "ExecutionReplyEvent layout");

struct AimMarkEvent {
    uint8_t markedSlot;
};
static_assert(sizeof(AimMarkEvent) == 1, "AimMarkEvent layout");

struct VoxLineEvent {
    uint8_t speakerSlot;
    NetSid64 lineSid;
};
static_assert(sizeof(VoxLineEvent) == 9, "VoxLineEvent layout");

struct ProjectileThrowEvent {
    float  fromPos[3];
    float  toPos[3];
    float  vel[3];
    NetSid64 throwableSid;
};
static_assert(sizeof(ProjectileThrowEvent) == 44, "ProjectileThrowEvent layout");


struct MatchStateSync {
    uint8_t timerRunning;
    float  timerRemaining;
    float  timerDuration;
    uint8_t teamLives[2];
};
static_assert(sizeof(MatchStateSync) == 11, "MatchStateSync layout");

struct RespawnGrantEvent {
    NetSid64 spawnerSid; // which to1-spawn-point-N the host chose
    uint8_t slot;
    uint8_t team;
};
static_assert(sizeof(RespawnGrantEvent) == 10, "RespawnGrantEvent layout");

struct PlayerDamageEvent {
    NetSid64 weaponSid;
    NetSid64 weaponAmmoSid;
    float  damage;
    uint8_t lethalClaim;
    uint8_t headshot;
};
static_assert(sizeof(PlayerDamageEvent) == 22, "PlayerDamageEvent layout");

struct PlayerDeathEvent {
    NetSid64 weaponSid;
    uint8_t headshotKill;
    uint8_t victimSlot;
    uint8_t killerSlot;
};
static_assert(sizeof(PlayerDeathEvent) == 11, "PlayerDeathEvent layout");

struct DoorOpenEvent {
    NetSid64 doorSid;
    NetSid64 stateSid;
};
static_assert(sizeof(DoorOpenEvent) == 16, "DoorOpenEvent layout");

struct FireShotEvent {
    float ori[4];
    float org[4];
    float launchVel[3];
};
static_assert(sizeof(FireShotEvent) == 44, "FireShotEvent layout");

// ext MSG_STUNNED payload is [u8 dir+1][u8 frame parity]; only byte 0 is read by the ext and
// by us. 0 = front, 1 = back, 2 = left, 3 = right (ext g_stunDir). `dir` here is already +1.
struct StunnedEvent {
    uint8_t dirPlusOne;
};
static_assert(sizeof(StunnedEvent) == 1, "StunnedEvent layout");

// ext MSG_SHOTRAY payload (17 bytes): [u8 reserved][f32 origin x3][i8 dir*127 x3][u8 len m].
// Kept byte-identical to the ext so the two transports can interoperate during cutover.
// `len == 0` means unknown; the ext receiver then uses 120 m.
struct ShotRayEvent {
    uint8_t reserved;
    float  origin[3];
    int8_t dir[3];
    uint8_t lenM;
};
static_assert(sizeof(ShotRayEvent) == 17, "ShotRayEvent layout");

// ext MSG_WEATHER payload (4 bytes): [u8 ver 1][u8 on][u16 strength x 10000].
// Broadcast by the host to 0xff. WeatherEvent is the wire shape; the owner decodes
// the raw bytes through weather-core.hpp so version / length validation and the
// `on == 0` hard clear use the same tested rules as the ext.
struct WeatherEvent {
    uint8_t ver;
    uint8_t on;
    uint16_t strength;
};
static_assert(sizeof(WeatherEvent) == 4, "WeatherEvent layout");

// ext MSG_STUN_BURST payload: [f32 pos x3] ([u64 sid] is appended by a current build and is
// optional here -- the native receiver reads only the fixed 12-byte prefix). The ext rejects
// non-finite / absurd coordinates before using the point; that validation lives in the owner.
struct StunBurstEvent {
    float pos[3];
};
static_assert(sizeof(StunBurstEvent) == 12, "StunBurstEvent layout");

// ext MSG_XBOLT payload: [u8 state 1 bolt in / 0 out][u8 shoulder 0 left / 1 right]
// [u8 shooter slot][u8 pull 1 came out alive (pull / heal), 0 down / death / match end].
// Broadcast by the victim; the native crossbow-HUD owner uses `state` + `hitMs` (stamped on
// receive) for the impact / pulse loop and `pull` for the pulled-out cue.
struct CrossbowBoltEvent {
    uint8_t state;
    uint8_t shoulder;
    uint8_t shooter;
    uint8_t pull;
};
static_assert(sizeof(CrossbowBoltEvent) == 4, "CrossbowBoltEvent layout");

struct MatchOverEvent {
    int8_t winner;
};
static_assert(sizeof(MatchOverEvent) == 1, "MatchOverEvent layout");

struct PingEvent {
    uint32_t sendMs;
    uint16_t hostPingMs;
    uint8_t reply;
};
static_assert(sizeof(PingEvent) == 7, "PingEvent layout");

// The anti-debug report bits (anti-debugging.hpp kDbg*).
union DebuggingFlags {
    uint16_t raw;
    struct Bits {
        uint16_t pebFlag         : 1;   // 0x0001
        uint16_t port            : 1;   // 0x0002
        uint16_t objectHandle    : 1;   // 0x0004
        uint16_t flagsCleared    : 1;   // 0x0008
        uint16_t globalFlag      : 1;   // 0x0010
        uint16_t hardwareBreak   : 1;   // 0x0020
        uint16_t kernel          : 1;   // 0x0040
        uint16_t reserved7       : 1;
        uint16_t int3Swallowed   : 1;   // 0x0100
        uint16_t int2dSwallowed  : 1;   // 0x0200
        uint16_t rest            : 6;
    } bits;
};
static_assert(sizeof(DebuggingFlags) == 2);

struct DebuggingEvent {
    DebuggingFlags flags;
};
static_assert(sizeof(DebuggingEvent) == 2, "DebuggingEvent layout");

constexpr int kNetProcessNameLen = 64;

struct SuspiciousProcessEvent {
    uint32_t pid;
    char   processName[kNetProcessNameLen];
};
static_assert(sizeof(SuspiciousProcessEvent) == 68, "SuspiciousProcessEvent layout");

static_assert(sizeof(FactionLookMsg) == 7, "faction look");
#pragma pack(pop)
