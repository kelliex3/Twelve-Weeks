#pragma once

#include "gameplay/melee/duel/melee-beat.hpp"

#include <cstddef>
#include <cstdint>

// Shared between the melee-beat TUs. The public surface is melee-beat.hpp;
// this is the private seam: the duel record and the helpers the split-out
// sections call. Nothing here is exported past melee-beat.hpp.
namespace gameplay::melee_beat::detail {

    // ---- wire payloads (MSG_MEX 0x9C, duel family) --------------------------------
    // The ext's byte layout as packed structs. Multi-byte fields are the raw
    // little-endian values the ext memcpy'd.
#pragma pack(push, 1)
    struct IntentWire {         // 14 bytes
        uint8_t  family;        // kBqMexFamily
        uint8_t  op;            // kBqoIntent
        uint16_t uid;
        uint8_t  kind;          // Kind
        int32_t  stamp;
        uint8_t  row;
        uint8_t  step;
        uint16_t tce;
        uint8_t  dir;
    };
    static_assert(sizeof(IntentWire) == 14, "INTENT wire");

    struct ResultWire {         // 27 bytes, 37 with the align fields
        uint8_t  family;        // kBqMexFamily
        uint8_t  op;            // kBqoResult
        uint16_t uid;
        uint8_t  rid;           // result id (receivers dedupe by it)
        uint8_t  outcome;       // Outcome
        uint8_t  a;             // attacker slot
        uint8_t  o;             // other slot
        uint8_t  row;           // the attacker's row
        uint8_t  otherRow;      // the other's row, 255 = none
        uint8_t  perfect;
        int32_t  playAt;
        int32_t  stampA;
        int32_t  stampO;
        int32_t  nowDt;
        float    alignX;
        float    alignZ;
        uint16_t alignYawQ;     // yaw in 1/65536 turn
    };
    static_assert(sizeof(ResultWire) == 37, "RESULT wire");
    // every offset the old codec spelled inline
    static_assert(offsetof(ResultWire, rid) == 4);
    static_assert(offsetof(ResultWire, outcome) == 5);
    static_assert(offsetof(ResultWire, a) == 6);
    static_assert(offsetof(ResultWire, o) == 7);
    static_assert(offsetof(ResultWire, row) == 8);
    static_assert(offsetof(ResultWire, otherRow) == 9);
    static_assert(offsetof(ResultWire, perfect) == 10);
    static_assert(offsetof(ResultWire, playAt) == 11);
    static_assert(offsetof(ResultWire, stampA) == 15);
    static_assert(offsetof(ResultWire, stampO) == 19);
    static_assert(offsetof(ResultWire, nowDt) == 23);
    static_assert(offsetof(ResultWire, alignX) == 27);
    static_assert(offsetof(ResultWire, alignZ) == 31);
    static_assert(offsetof(ResultWire, alignYawQ) == 35);

    struct CapWire {            // 5 bytes
        uint8_t  family;        // kBqMexFamily
        uint8_t  op;            // kBqoCap
        uint16_t uid;
        uint8_t  bits;
    };
    static_assert(sizeof(CapWire) == 5, "CAP wire");
    enum CapBit : uint8_t { kCapOwner = 1, kCapPeer = 2 };
#pragma pack(pop)

    // ---- the beat record (ext g_bq) ---------------------------------------------
    struct Qent { int8_t slot = 0, kind = 0, row = 0, step = 0; int32_t stamp = 0; int16_t tce = 0, dir = 0; };
    struct Consent { int8_t slot = 0, kind = 0; int32_t stamp = 0; uint64_t at = 0; };
    struct Resend { IntentWire w{}; uint64_t at = 0; int used = 0; };
    struct Result2 { ResultWire w{}; int n = 0; uint64_t at = 0; int used = 0; };
    struct Align { int valid = 0, att = 0, vic = 0, logged = 0; float x = 0, z = 0, yaw = 0; uint64_t until = 0; };

    struct Record {
        int valid = 0, partner = -1, ownerSelf = 0, active = 0;
        uint16_t uid = 0;
        uint64_t t0 = 0, born = 0, lastAct = 0, idleLog = 0, fbUntil = 0;
        Qent q[kQN] = {};
        int nq = 0;
        Consent cons[kCN] = {};
        int ci = 0;
        Resend rs[2] = {};
        Result2 r2 = {};
        Align al = {};
        int16_t ridSeen[8] = {};
        int ridI = 0;
        int swPending = 0, cr = 0;
        uint64_t swT0 = 0, goAt = 0, expectBy = 0, parryAt = 0, shiftUntil = 0;
        int32_t swStamp = 0;
        int shiftSlot = -1;
        int parryKind = 0, parryBset = 0, parrySw = 0, parryRel = 0;
        int vfSlot = -1, nfSlot = -1;
        uint64_t vfUntil = 0, nfUntil = 0;
        int wuOn = 0;
        uint64_t wuClip = 0, wuLast = 0;
        float wuBase = 0, wuRel = 0, wuProg = 0, wuTce = 0;
        int wuN = 0;
        uint8_t rid = 0;
        int deadN = 0, nlog = 0;
    };
    inline Record g;

    // ---- clock / small helpers (melee-beat.cpp) ----
    uint64_t NowMs();
    uint64_t Frame();
    int      ClampI(int v, int lo, int hi);
    int      OnewayMs(int slot);
    int32_t  Dt(uint64_t now);
    bool     Fb(uint64_t now);

    // ---- duel accessors (melee-beat.cpp) ----
    bool     MduOn();
    int      MduSlot();
    bool     MduSwOn();
    uint64_t MduSwT0();
    float    MduSwSp();
    bool     MduPairOn();
    int      MduPairRole();
    int      MduPairRow();
    uint64_t MduPairMs();
    uint64_t MduSwClip();

    // ---- smooth (melee-beat-smooth.cpp) ----
    void WuBegin(int tce, uint64_t now);
    void WuTick(uint64_t now);
    void WuEnd(const char* why);
    bool LocXz0(int slot, float* x, float* z);
    bool AlignPick0(int a, int o, float* x, float* z, float* yaw);
    void AlignArm(int a, int o, float x, float z, float yaw, uint64_t until);

} // namespace gameplay::melee_beat::detail
