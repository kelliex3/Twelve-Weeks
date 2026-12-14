#pragma once

#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-pin-core.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"

#include <cstdint>

// Shared between the melee-duel-pin TUs. The public surface is
// melee-duel-pin.hpp; this is the private seam: the pin state and the generated
// SP pin / move tables every part indexes.
namespace gameplay::melee_duel_pin {

    inline bool OffFlag() { return engine::flag::Present("t2r-no-duel-pin.txt"); }

    inline uint64_t ClockMs()
    {
        const double m = engine::frame::NowMs();
        return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
    }

    struct PinState {
        bool   active = false;
        uint32_t slot = 0;
        uint64_t startMs = 0;
        uint64_t lastBlowMs = 0;
        int    blows = 0;
        int    set = core::kFist;
        int    surf = 0;
        int    wbroke = 0;
        uint64_t pairEndMs = 0;
        float  wallFrom[3] = {}, wallTo[3] = {};
        float  ap[7] = {};   // the pin's wall frame
        bool   qteOpen = false;
        uint64_t qteOpenMs = 0;
        uint64_t qteEndMs = 0;
        int    qteId = -1, qteShown = -1, qteSlot = -1;   // v5-pinfix3 5: prompt state shown (-1 none, 0 WAIT, 1 PRESS, 2 FAILED)
        bool   qteOk = false;
        uint64_t lastPressMs = 0, prevPressMs = 0;   // anti-mash: a press counts only 250 ms after the previous
        uint64_t dropUntil = 0;                     // the escaped blow's pair is refused for 900 ms
        uint64_t escCoolUntil = 0;
        uint64_t holdAttUntil = 0;
        uint64_t pinRecentUntil = 0;
        uint64_t swingGuardUntil = 0;
        bool   prevPress = false;
        // the wall probe behind the victim (async ray: kick one frame, read later)
        uint64_t wallJob = 0;
        uint32_t wallSlot = 0;
        uint64_t wallH = 0;
        int      wallSet = 0;
        uint64_t wallAt = 0;
    };
    inline PinState g;
    struct Fin { int ok = 0, pair = -1, slot = -1; uint64_t endMs = 0; float ap[7] = {}; };
    inline Fin g_fin;

    // ---- the pin row table (mduel_pins.h) -----------------------------------------
    #include "gameplay/melee/ctxdown-rows/mduel_moves.h"
#include "gameplay/melee/ctxdown-rows/mduel_pins.h"
    inline int g_rowCd[MPN_ROWS_N];
    inline int g_rowInit = 0;

    // mpn_vic_swing: a bystander's copy of the call and its per-slot last answer
    struct BystRep { uint64_t t = 0; int win = 0, row = 0; };
    inline BystRep g_bystRep[kMaxPeers];
    inline bool g_bystCall = false;

    // ---- pin parts (melee-duel-pin-rows.cpp / -pair.cpp) ----
    bool BystOff();
    void Deliver(int s, int k, const char* why);
    void End(const char* why, int notify);
    void FinisherHook(int slot, uint64_t vh, const char* why);
    void Init();
    bool MyLoc8(float o8[8]);
    void AttOutDeferTick();   // ext mpn_out39_tick: release the last pair's attacker half
    int PickTakedown(int slot, uint64_t vh, uint64_t apIn, float ap[7], int surf);
    bool Play(int row, int s, uint64_t h, const float* ap, const char* tag);
    int Rows(int set, int surf, int kind, int step, int* out, int max);
    void VicSwing(uint32_t slot, const MpnRowT* r, int win, uint64_t sentClip);

} // namespace gameplay::melee_duel_pin
