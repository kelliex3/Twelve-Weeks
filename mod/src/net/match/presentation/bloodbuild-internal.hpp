#pragma once

// Shared seam of the backpack split TUs: the wire / clip constants, the
// recorded-track state, the puppet bag state and every cross-TU function.
// Not part of the public backpack.hpp.

// ported from tools/ext/bloodbuild.c (a purely local, cosmetic feature; no network message)
//
// The ext C is the behavioural reference. Everything here is per-client: a per-body `blood` /
// `dirt` level driven by events every screen already sees identically (synced health, the
// paired-move surface, down / death, the downed crawl, the life counter), escalating into the
// engine's own `part-effect` blood-mask events (engine::clipfx) and particle group spawns
// (engine::vfx). The three private generated tables the ext reads (CTX_FX / KNIFE_HIT_FX /
// FIN_ANIMS) are absent locally, so the port keeps the ext's faithful early-out behind
// T2R_DATA_CTX_FX (see bloodbuild.hpp).

#include "net/match/presentation/bloodbuild.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/types/process.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"   // the deterministic rules (pure C++17, no engine state)

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)

#include "engine/character/backpack-prop.hpp"
#include "engine/render/clipfx.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/render/vfx.hpp"

#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/take/melee2013.hpp"

#include "net/match/flow/match.hpp"
#include "net-common.hpp"
#include "net/match/player/net-player.hpp"
#include "paired.hpp"
#include "net/match/modes/interrogation/interrogation.hpp"
#include "player-status.hpp"

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdio>

namespace net::match::bloodbuild::detail {


        // ---- constants (ext bloodbuild.c) ------------------------------------------------
        constexpr int kUs       = kMaxNetPlayers;         // ext T2R_US = T2R_MAX_PEERS
        constexpr int kBodies   = kMaxNetPlayers + 1;     // ext BB_N: slots 0..7 puppets, kUs = us
        constexpr int kMaxWounds = 6;                     // ext BB_WOUNDS: bm-knife-wound-cloth joints
        constexpr int kWoundMax  = 6;                     // ext BB_WOUND_MAX: wounds per life
        constexpr int kMaxSpurt  = 24;                    // ext BB_SPN
        constexpr int kMaxShivFx = 12;                    // ext BB_SHIVN
        constexpr int kQueue     = 24;                    // ext g_bbQ size

        // ext BB_WJ / BB_WW are pinned in bloodbuild-core.hpp (with their rules);
        // only the engine-facing joint name is needed here.
        using core::kZoneJoint;

        // ext BB_MODS: the modules held while in a match (the mud interaction groups, the wipe).
        const char* const kBbMods[2] = {
            "part-module/part-interaction-mud-character",
            "part-module/part-sle-blood-clear-igc"
        };

        // ext BbThroatMove MX_T / FIN_T: the 2013 / finisher moves whose victim clip cuts the neck.
        const char* const kMxThroat[] = {
            "machete-decapitate", "machete-execute-right", "shiv-stealth-back",
            "fist-insta-shiv-stand-back", "shiv-ground-execution-right"
        };
        const char* const kFinThroat[] = {
            "neck-slice", "neck-chop", "neck-tear", "decap", "throat-slit"
        };

        // ---- the private generated tables (absent unless T2R_DATA_CTX_FX) -----------------
        // Row layouts copied from ctxdown.c's CTX_FX / KNIFE_HIT_FX; the generated headers
        // define CTX_FX_DATA / KNIFE_HIT_FX_DATA (rows without the sentinel) and CTX_FX_N /
        // KNIFE_HIT_FX_N. finisher_anims.h defines the FIN_ANIMS array directly (the ext
        // includes it and reads FIN_ANIMS[i].{move,att,vic}).
        struct CtxFxRow {
            const char*    pair;
            int            seg, role, ms;
            float          frame;
            uint64_t       name;
            const char*    pn;
            const char*    jn;
            int            n;
            const uint64_t (*pp)[2];
        };
        struct KnifeHitFxRow {
            uint64_t       move;
            const char*    mn;
            const char*    clip;
            int            ms;
            float          frame;
            uint64_t       name;
            const char*    pn;
            const char*    jn;
            int            n;
            const uint64_t (*pp)[2];
        };

#ifdef T2R_DATA_CTX_FX
#include "ctx_fx_events.h"
#include "finisher_anims.h"
#define BB_CTX_FX_ROWS   CTX_FX_DATA
#define BB_KNIFE_FX_ROWS KNIFE_HIT_FX_DATA
#else
#define BB_CTX_FX_ROWS
#define BB_KNIFE_FX_ROWS
#endif

        const CtxFxRow kCtxFx[] = {
            BB_CTX_FX_ROWS
            { nullptr, 0, 0, 0, 0.0f, 0, nullptr, nullptr, 0, nullptr }
        };
        const KnifeHitFxRow kKnifeHitFx[] = {
            BB_KNIFE_FX_ROWS
            { 0, nullptr, nullptr, 0, 0.0f, 0, nullptr, nullptr, 0, nullptr }
        };
        constexpr int kCtxFxCount = static_cast<int>(sizeof kCtxFx / sizeof kCtxFx[0]) - 1;
        constexpr int kKnifeHitFxCount = static_cast<int>(sizeof kKnifeHitFx / sizeof kKnifeHitFx[0]) - 1;

#undef BB_CTX_FX_ROWS
#undef BB_KNIFE_FX_ROWS

        // ---- structs (ext) ---------------------------------------------------------------
        struct BbFx {
            engine::clipfx::Entry e;
            uint64_t              clip;
            const char*           nm;
            const char*           jn;
            int                   ok;
        };

        struct BbBody {
            uint64_t h;             // puppet handle (a respawn is a new character) / SID("player")
            uint32_t life;          // ours: the life token
            int      seen;          // state initialised
            float    hp;
            int      hpOk;
            float    blood, dirt;   // 0..100
            int      wounds, body, mouth, hand, mud, bysplat;
            int      downed, dead;  // last seen
            float    crawlM, px, pz;
            int      posOk;
            float    speed;
            uint64_t born;          // frame the life was first seen
        };

        struct BbPend {
            double      due;
            int         who, kind, zone, tries;
            const char* tag;
            double      at;
        };

        enum {
            kBkWound = 1, kBkBody, kBkMouth, kBkHand, kBkMud, kBkClear, kBkThroat, kBkSpurt
        };

        // ---- state (ext) -----------------------------------------------------------------
        inline BbFx g_bbW[kMaxWounds]; // wound masks, zone order of kZoneJoint
        inline BbFx g_bbBody, g_bbMouth, g_bbHand, g_bbThroat, g_bbFace, g_bbNose;
        inline BbFx g_bbSp[kMaxSpurt];
        inline int  g_bbSpRel[kMaxSpurt], g_bbNsp;
        inline int  g_bbIg0, g_bbNig;
        inline uint8_t g_bbIg2[kMaxSpurt];

        inline int g_bbInit, g_bbNfx;

        inline BbBody g_bb[kBodies];
        inline BbPend g_bbQ[kQueue];
        inline int      g_bbUidWait;
        inline uint32_t g_bbUidSeen;
        inline uint64_t g_bbFired, g_bbFailed;

        inline int      g_bbPin;
        inline uint8_t* g_bbPinPool;
        inline bool     g_bbPinBad;

        struct { uint64_t ent; int who; double due; } g_gxbPool[4];

        // ext g_bbMeleeAt / g_bbMeleeBlade (t2r-ext.c): a melee blow note, so a wound within
        // 1.2 s is stamped where SP's blunt / fist clips stamp their victim (the head).
        inline uint64_t g_bbMeleeAt[kBodies];
        inline uint8_t  g_bbMeleeBlade[kBodies];

        // ---- ext MeleeBladeKills (t2r-ext.c) ---------------------------------------------
        // The exact melee_hitfx weapon-class table (tools/ext/melee_hitfx.c MHFX_TAB; FNV64
        // is the mod's SID()). A blade is class 2; the two-hand flag / name are kept so the
        // table stays faithful even though the kill rule only asks for the class.
        enum MhfxClassId { kMhfxNone = 0, kMhfxBlunt = 1, kMhfxBlade = 2 };
        struct MhfxRow {
            uint64_t    sid;
            int         cls;
            int         twoHands;
            const char* name;
        };
        constexpr MhfxRow kMhfxTab[] = {
            { SID("crowbar"),                    kMhfxBlunt, 0, "crowbar" },
            { SID("lead-pipe"),                  kMhfxBlunt, 0, "lead-pipe" },
            { SID("short-pipe"),                 kMhfxBlunt, 0, "short-pipe" },
            { SID("pipe-wrench"),                kMhfxBlunt, 0, "pipe-wrench" },
            { SID("hammer-modern"),              kMhfxBlunt, 0, "hammer-modern" },
            { SID("hammer-scar"),                kMhfxBlunt, 0, "hammer-scar" },
            { SID("club-1h-police"),             kMhfxBlunt, 0, "club-1h-police" },
            { SID("club-1h-scar"),               kMhfxBlunt, 0, "club-1h-scar" },
            { SID("baseball-bat"),               kMhfxBlunt, 1, "baseball-bat" },
            { SID("two-by-four"),                kMhfxBlunt, 1, "two-by-four" },
            { SID("club-2h-scar"),               kMhfxBlunt, 1, "club-2h-scar" },
            { SID("sledgehammer"),               kMhfxBlunt, 1, "sledgehammer" },
            { SID("pickaxe"),                    kMhfxBlunt, 1, "pickaxe" },
            { SID("machete"),                    kMhfxBlade, 0, "machete" },
            { SID("machete-scar"),               kMhfxBlade, 0, "machete-scar" },
            { SID("tomahawk"),                   kMhfxBlade, 0, "tomahawk" },
            { SID("hatchet-modern"),             kMhfxBlade, 0, "hatchet-modern" },
            { SID("hatchet"),                    kMhfxBlade, 0, "hatchet" },
            { SID("fireman-axe"),                kMhfxBlade, 1, "fireman-axe" },
            { SID("knife"),                      kMhfxBlade, 0, "knife" },
            { SID("switchblade"),                kMhfxBlade, 0, "switchblade" },
            { SID("shiv"),                       kMhfxBlade, 0, "shiv" },
            { SID("knife-survival-mel-player"),  kMhfxBlade, 0, "knife-survival-mel-player" },
            { SID("dagger-scar-lev-player"),     kMhfxBlade, 0, "dagger-scar-lev-player" },
            { SID("abby-unarmed"),               kMhfxBlunt, 0, "abby-unarmed" },
        };

    // ---- cross-TU functions ------------------------------------------------------
    // ext MeleeBladeKills: defined near the end; used by BbPairTick above it. bool MeleeBladeKills(uint64_t weapon);
    // ---- small helpers ---------------------------------------------------------------
    double PsyncMs();
    uint8_t* BbMe();
    const char* BbName(int who);
    // BbHash / BbZone now live in the pure core (core::Hash / core::PickZone).
    uint64_t BbEnt(int who);
    int BbBodyOfEnt(uint64_t ent);
    // ext BbOff / BbNoDirt / BbNoShiv (CfxeFile: a 2 s cached sidecar test).
    bool BbOff();
    bool BbNoDirt();
    bool BbNoShiv();
    void BbSet(BbFx* f, uint64_t clip, uint64_t nm_sid, const char* nm, const char* jn, int n, const uint64_t (*pp)[2], float frame);
    void BbQueue(int who, int kind, int zone, double delayMs);
    void BbInit();
    void BbEscalate(int who);
    // a hit taken: `drop` health lost, `hpAfter` = the health after it (same on every screen)
    void BbHit(int who, float drop, float hpAfter);
    const float* BbPos(int who, float* buf);
    // a body died / was executed: bystanders within 5 m get a light splatter.
    void BbNearby(int src, const char* why);
    // Throat-slash moves: the 2013 pairs, the finishers whose victim clip cuts the neck, // and the contextual takedowns with a neck slice (the clip's gush row = the cut). // *at = ms from the move's start.
    int BbThroatMove(double* at, double dflt);
    // the shiv kills whose blade goes through the NECK, with the contact time (ms).
    int BbShivNeck(double* at);
    // one queued effect on a body (the engine event path for the masks, a group spawn for // the dirt / wipe).
    void BbDo(const BbPend* p);
    // the Interrogation's head slams: second 0 = the slam into the ground (a small hit), // 1 = the final smash (the whole head-smash effect set).
    int BbIgSlam(uint64_t ent, int second);
    // A finisher aborted before its kill frame left its queued masks to fire on a clean
    // dodge; cancel the two bodies' not-yet-due effects. t2r-bb-abort-keep.txt = old.
    void BbCancelPair(int a, int v);
    // paired moves = executions / takedowns on every screen (the same move on all of them).
    void BbPairTick();
    // extra modules held while in a match (the mud interaction groups, the blood wipe):
    // the same module-reference API feel.c's blood_pin uses.
    void BbPin(int want);
    // a new life for the body: clean. void BbReset(int who, uint64_t h, uint32_t life);
    void BbBodyTick(int who, int st, int dead, float hp, const float* pos, uint64_t h, uint32_t life);
    // ---- gun execution shots (exec_gore) -------------------------------------------- // every shot stamps a wound mask at once; the last one leaves SP's blood pool under // the corpse (one pool per kill, a random group of blood-pool-01..08, at the body root).
    void GxbWound(int who, int zone);
    void GxbPool(uint64_t ent, int who, double delayMs);
    void GxbTick();
    int MhfxClass(uint64_t weapon, int* twoHands, const char** name);
    // ext FemUnarmedId: a female life's empty hands are a knife id. Its look / sound // stays the knife's, but every RULE is the fists' (no blade kill). bool FemUnarmedId(uint64_t weapon);
    // ext MeleeRuleBlade: a real blade for the kill rules (not fists / not a female's
    // unarmed knife id / not the invalid weapon id).
    bool MeleeRuleBlade(uint64_t weapon);
    // ext IntLive(): !g_noInt && g_int.ok && g_int.on && MatchSubstate() == 6. The // server's 0xDD mode answer is now ported: net::interrogation::Active() reads the // native 0xDC/0xDD owner (`g_int.ok && g_int.on`, not opted out, substate 6), with // its own old-server fallback to Supply Raid after 3 unanswered asks. Falls back to // the in-match gate when no native interrogation owner state exists.
    bool IntLive();
    bool MeleeBladeKills(uint64_t weapon);

        bool LogCap(int& c, int n);

        float FrameMsC();

} // namespace net::match::bloodbuild::detail
