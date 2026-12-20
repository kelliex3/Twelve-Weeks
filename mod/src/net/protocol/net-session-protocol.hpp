#pragma once

// The net-session / replication wire: the packet header, the handshake payloads,
// the per-player state and the anim command frame. Included by net-protocol.hpp
// after the shared constants (it builds on kNetNameLen, kMaxNetPlayers, ...).

enum class NetPacketType : uint8_t {
    Hello = 1,  // client -> host : "let me in" (HelloPayload)
    Welcome = 2,  // host -> client : "you are slot N" (RosterPayload, yourSlot set)
    Reject = 3,  // host -> client : version mismatch / server full (RejectPayload)
    Roster = 4,  // host -> all  : membership changed (RosterPayload)
    State = 5,  // both ways   : PlayerNetState (+ embedded reliable events)
    Goodbye = 6,  // either way   : clean disconnect
    AnimCmd = 7,  // both ways   : AnimCmdPayload -- the sender's captured AnimCmdList
};

enum class NetRejectReason : uint8_t {
    VersionMismatch = 1,
    ServerFull = 2,
};

#pragma pack(push, 1)

struct NetPacketHeader {
    uint32_t magic;    // kNetMagic
    uint16_t version;   // kProtocolVersion
    uint8_t type;     // NetPacketType
    uint8_t senderSlot;
    uint32_t sequence;
};
static_assert(sizeof(NetPacketHeader) == 12, "header layout");

struct HelloPayload {
    char name[kNetNameLen];
    char look[kNetLookLen];
};
static_assert(sizeof(HelloPayload) == 64, "HelloPayload layout");

constexpr uint8_t kTeamUnknown = 0xFF;

struct RosterEntry {
    uint8_t slot;
    uint8_t active;         // 1 = occupied
    uint8_t team;          // matchmaker team (0=Seraphites, 1=WLF; kTeamUnknown=unresolved).
    // Host-authoritative: the host stamps it from its complete match
    // roster, so no client depends on its own private matchmaker copy.
    char  name[kNetNameLen];
    char  look[kNetLookLen];
};
static_assert(sizeof(RosterEntry) == 67, "RosterEntry layout");

struct RosterPayload {
    uint8_t   yourSlot;      // only meaningful in Welcome; kInvalidSlot otherwise
    uint8_t   count;       // entries used
    RosterEntry players[kMaxNetPlayers];
};
static_assert(sizeof(RosterPayload) == 2 + sizeof(RosterEntry) * kMaxNetPlayers, "RosterPayload layout (grows with kMaxNetPlayers)");

struct RejectPayload {
    uint8_t reason;        // NetRejectReason
    uint16_t hostVersion;
};
static_assert(sizeof(RejectPayload) == 3, "RejectPayload layout");

struct PlayerNetState {
    float posX, posY, posZ;
    float rotX, rotY, rotZ, rotW;
    uint8_t isAiming;
    uint8_t isCrouched;
    uint8_t isProne;
    uint8_t isSprinting;
    uint8_t isJumping;
    uint8_t isFiring;
    uint8_t isReloading;
    uint8_t inMelee;
    uint8_t inDebugFly;
    uint8_t inBackpack;
    uint8_t isMnk;
    // Weapon-IK feather fade, 0..255 == 0..1. The engine's gate for two-handed weapon
    // grip IK: 0 while the weapon is stowed, ramps across draw/holster, 1 with it out.
    // Read off the local player's own arm controller (engine::GetWeaponIkFade) and
    // replayed onto the puppet as the weapon-ik-feather MASTER weight -- the puppet
    // cannot derive it itself (our replay replaces its anim-state layer walk wholesale,
    // so ND's own NPC emitter never runs and the IK is never applied).
    uint8_t weaponIk;
    uint8_t aimSideLeft;
    NetSid64 weaponId;
    NetSid64 meleeAction;
    uint32_t shotCount;
    float  health;
    float camPosX, camPosY, camPosZ;
    float camRotX, camRotY, camRotZ, camRotW;
    float  animSpine[20];
    uint16_t eventBytes;
    uint8_t eventBuf[1024];
};
static_assert(offsetof(PlayerNetState, eventBuf) == 175, "PlayerNetState fixed-part layout");
static_assert(sizeof(PlayerNetState) == 1199, "PlayerNetState layout");

inline size_t NetStateWireSize(uint16_t eventBytes)
{
    return offsetof(PlayerNetState, eventBuf) + eventBytes;
}


constexpr int kMaxAnimCmdBytes = 4068;
struct AnimCmdPayload {
    uint32_t skelId; // sender's ArtItemSkeleton id (*(u32*)(skel+52))
    uint32_t sendMs;
    uint8_t dictEpoch;
    uint16_t bits;
    uint8_t data[kMaxAnimCmdBytes];
};
static_assert(offsetof(AnimCmdPayload, data) == 11, "AnimCmdPayload fixed-part layout");
static_assert(sizeof(AnimCmdPayload) == 4079, "AnimCmdPayload layout");

inline size_t NetAnimCmdWireSize(uint16_t bits)
{
    return offsetof(AnimCmdPayload, data) + ((static_cast<size_t>(bits) + 7u) / 8u);
}

constexpr size_t kMaxPacketSize = sizeof(NetPacketHeader) + sizeof(PlayerNetState);

#pragma pack(pop)
