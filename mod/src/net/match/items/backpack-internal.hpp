#pragma once

// Shared seam of the backpack split TUs: the wire / clip constants, the
// recorded-track state, the puppet bag state and every cross-TU function.
// Not part of the public backpack.hpp.

// ported from tools/ext/backpack.c

#include "net/match/items/backpack.hpp"
#include "engine/core/exec/exe.hpp"

#include "net/protocol/features/backpack-core.hpp"
#include "engine/core/math.hpp"
#include "engine/types/process.hpp"
#include "net/match/items/backpack-track-data.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)

#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/armor-rig.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/transform.hpp"

#include "net/match/flow/match.hpp"
#include "net-common.hpp"
#include "net-gui2.hpp"
#include "net/match/player/net-player.hpp"
#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"
#include "player-status.hpp"
#include "gameplay/melee/melee.hpp"

#include <windows.h>
#include <safetyhook.hpp>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>


namespace net::match::backpack::bpdetail {


        using engine::frame::Ms;    // ext BpMs() -- QPC ms (T60 is 16.7 ms-quantised)

        // ext g_bp_inmatch = MatchSubstate() >= 3 && <= 6: the level is far enough along that
        // our own PlayerBackpackAnimCtrl can exist. The own-side hooks / poll gate on this; the
        // net / puppet half uses the narrower MatchLive (ext MatchSubstate() == 6).
        inline bool InLevel()
        {
            const ::net::match::Phase p = ::net::match::Get().GetPhase();
            return p >= ::net::match::Phase::LoadingPlaceSpawn && p <= ::net::match::Phase::Live;
        }

        // ---- wire (ext MSG_BACKPACK / BP_VER) --------------------------------------------
        constexpr uint8_t kMsgBackpack = static_cast<uint8_t>(NEVT_BACKPACK); // pinned to the ext's byte
        constexpr uint8_t kVer         = core::BP_VER;

        constexpr int kPhaseIdle = core::kIdle, kPhaseOpen = core::kOpen;
        constexpr int kPhaseClosing = core::kClosing, kPhaseAbort = core::kAbort;
        const char* const kPhaseName[4] = {
            core::PhaseName(core::kIdle), core::PhaseName(core::kOpen),
            core::PhaseName(core::kClosing), core::PhaseName(core::kAbort)
        };

        constexpr int kClipNone = core::kNone, kClipIntro = core::kIntro;
        constexpr int kClipLoop = core::kLoop, kClipOutro = core::kOutro;
        const char* const kClipName[4] = {
            core::ClipName(core::kNone), core::ClipName(core::kIntro),
            core::ClipName(core::kLoop), core::ClipName(core::kOutro)
        };

        // ---- the puppet's craft clip names (the character column of player-inventory2.bin),
        // one set per stance (BP_CLIPS in the ext). The puppet resolves the overlay name
        // itself; the first clip its anim tables know wins. The body clip is NOT played
        // here -- net/anim already replays the owner's captured AnimCmdList; this is only
        // the clip clock. A stance whose intro is unknown falls back to the standing set.
        const char* const kClips[core::kStanceN][4][4] = {
            { { nullptr },
              { "abby-stand^craft-intro", "stand^craft-intro",
                "abby-lg-stand^craft-intro", "lg-stand^craft-intro" },
              { "abby-crouch-craft-idle", "crouch-craft-idle", nullptr, nullptr },
              { "abby-stand^craft-outro", "stand^craft-outro",
                "abby-lg-stand^craft-outro", "lg-stand^craft-outro" } },
            { { nullptr },
              { "abby-crouch-craft-intro", "crouch-craft-intro",
                "abby-lg-crouch-craft-intro", "lg-crouch-craft-intro" },
              { "abby-crouch-craft-idle", "crouch-craft-idle", nullptr, nullptr },
              { "abby-crouch-craft-outro", "crouch-craft-outro",
                "abby-lg-crouch-craft-outro", "lg-crouch-craft-outro" } },
            { { nullptr },
              { "abby-prone-craft-intro", "prone-craft-intro", nullptr, nullptr },
              { "abby-prone-craft-idle", "prone-craft-idle", nullptr, nullptr },
              { "abby-prone-craft-outro", "prone-craft-outro", nullptr, nullptr } },
            { { nullptr },
              { "abby-supine-craft-intro", "supine-craft-intro",
                "abby-lg-supine-craft-intro", "lg-supine-craft-intro" },
              { "abby-supine-craft-idle", "supine-craft-idle", nullptr, nullptr },
              { "abby-supine-craft-outro", "supine-craft-outro",
                "abby-lg-supine-craft-outro", "lg-supine-craft-outro" } }
        };

        // The prop's own clip names: "<body clip>--backpack" (the stance's FS row) in
        // sp-common's anim-abby-player-backpack.pak, then the older fallback names (FB).
        const char* const kPropClipsFs[core::kStanceN][4] = {
            { nullptr, "abby-stand^craft-intro--backpack", "abby-crouch-craft-idle--backpack",
              "abby-stand^craft-outro--backpack" },
            { nullptr, "abby-crouch-craft-intro--backpack", "abby-crouch-craft-idle--backpack",
              "abby-crouch-craft-outro--backpack" },
            { nullptr, "abby-prone-craft-intro--backpack", "abby-prone-craft-idle--backpack",
              "abby-prone-craft-outro--backpack" },
            { nullptr, "abby-supine-craft-intro--backpack", "abby-supine-craft-idle--backpack",
              "abby-supine-craft-outro--backpack" }
        };
        const char* const kPropClipsFb[4][4] = {
            { nullptr },
            { "abby-stand^craft-intro--backpack", "abby-crouch-craft-intro--backpack",
              "backpack-intro", nullptr },
            { "abby-crouch-craft-idle--backpack", "abby-crouch-craft-generic^idle--backpack",
              "backpack-loop", nullptr },
            { "abby-stand^craft-outro--backpack", "abby-crouch-craft-outro--backpack",
              "backpack-outro", nullptr }
        };

        constexpr float  kPropBlend       = 0.25f;
        constexpr double kDefaultEnterMs  = 135.0;     // the ext's enter_pred fallback
        constexpr double kPupStaleMs      = 2500.0;    // no phase message for this long = closed
        constexpr double kDefaultOnewayMs = 60.0f;     // ext PS_DEFAULT_ONEWAY
        constexpr int    kPartCap         = 64;        // was_vis[] cap (BP_NPARTS = 23)

        constexpr const char* kSatActor = "mp-t2r-satchel-bag-00001";   // ext ISP_SAT_ACTOR

        // ==================================================================================
        //  Recorded own-body prop track (ext BPT_* / BPTR_*)
        // ==================================================================================
        // While OUR prop is out, the prop's spinec joint is read in the body locator's yaw
        // frame and stored per clip (1 intro, 2 loop, 3 outro) and 25 ms step. The track is
        // saved next to the exe and streamed to the peers, so the bag on another player
        // follows that player's own recorded body-relative path. The root track (0x55) is
        // the prop's full locator relative to the body locator (position + rotation).

        constexpr double  kBptDt     = core::kBptDt;
        constexpr int     kBptN      = core::kBptN;
        constexpr int     kBptNC     = core::kBptNC;
        constexpr int     kBptChunk  = core::kBptChunkN;
        constexpr int     kBptrChunk = core::kBptrChunkN;
        constexpr uint8_t kBptVer    = static_cast<uint8_t>(NetBackpackPayload::kSpinec);
        constexpr uint8_t kBptrVer   = static_cast<uint8_t>(NetBackpackPayload::kRoot);
        constexpr uint32_t kBptMagic  = core::kBptMagic1;   // "BPT1": rows 0..3
        constexpr uint32_t kBptMagic2 = core::kBptMagic2;   // "BPT2": all stance rows
        constexpr uint32_t kBptrMagic  = core::kBptrMagic1; // "BPR1"
        constexpr uint32_t kBptrMagic2 = core::kBptrMagic2; // "BPR2"
        constexpr const char* kBptFile  = "t2r-bp-track.bin";
        constexpr const char* kBptrFile = "t2r-bp-root.bin";

        inline float    g_bpt[kBptNC][kBptN][3];
        inline uint8_t  g_bptOk[kBptNC][kBptN];
        inline uint8_t  g_bptDirty[kBptNC][kBptN];
        inline int      g_bptOpenN[kBptNC];
        inline int      g_bptInit, g_bptLive;

        inline float    g_bptr[kBptNC][kBptN][7];
        inline uint8_t  g_bptrOk[kBptNC][kBptN];
        inline uint8_t  g_bptrDirty[kBptNC][kBptN];
        inline int      g_bptrOpenN[kBptNC];
        inline int      g_bptrLive;

        inline float    g_bptp[kMaxNetPlayers][kBptNC][kBptN][3];
        inline uint8_t  g_bptpOk[kMaxNetPlayers][kBptNC][kBptN];
        inline int      g_bptNrx[kMaxNetPlayers];

        inline float    g_bptrp[kMaxNetPlayers][kBptNC][kBptN][7];
        inline uint8_t  g_bptrpOk[kMaxNetPlayers][kBptNC][kBptN];
        inline int      g_bptrNrx[kMaxNetPlayers];

        // The row this open is writing, and its contents before this open's first sample:
        // BptRecAbort puts them back (ext bpt_snap_take / bpt_rec_abort).
        inline int      g_bptSnapRow = -1;
        inline double   g_bptSnapT = 0;
        inline float    g_bptSnap[kBptN][3];
        inline uint8_t  g_bptSnapOk[kBptN];
        inline float    g_bptrSnap[kBptN][7];
        inline uint8_t  g_bptrSnapOk[kBptN];
        // ---- own phase (ext g_bpo) -------------------------------------------------------
        struct OwnState {
            int      phase = kPhaseIdle;
            double   tPhase = 0;
            uint8_t  seq = 0;
            double   nextSend = 0;
            int      copies = 0;
            double   tChange = 0;
            uint16_t enterMs = 0xffff, leaveMs = 0xffff;
            uint32_t seenEnter = 0, seenLeave = 0;
            int      stance = core::kStand;   // latched at the open, followed while open
            int      stIdle = core::kStand;   // last idle sample
            int      stCand = core::kStand, stCandN = 0;
            double   stNext = 0;
            int      recStop = 0;             // the recorder is paused
            double   recLoopT0 = 0;           // > 0: loop clock from a mid-open stance switch
        };

        inline OwnState g_bpo;

        // ==================================================================================
        //  Puppets
        // ==================================================================================
        struct PupState {
            int      phase = kPhaseIdle;
            uint8_t  seq = 0;
            double   rxMs = 0;          // last message (Ms)
            double   ctRx = 0;          // the owner's clip time (ms in phase) at rx, latency-corrected
            int      clip = kClipNone;
            double   t0 = 0;
            float    dur = 0;           // playing clip, its time 0 (Ms), length (s)
            int      stance = core::kStand;   // the owner's last stance (BPS_*)
            int      cst = core::kStand;      // the stance whose clips actually play (fallback = stand)
            uint64_t stH = 0;               // body the stOk probe belongs to
            int8_t   stOk[core::kStanceN] = {}; // 1 = that stance's intro known, 0 = not, -1 = unprobed
            const char* name = nullptr;
            uint64_t h = 0;             // puppet handle the clip runs on
            int      warnedNone = 0;
            int      wantOff = 0;       // the owner's last bagoff
            int      pmode = 0;         // 1 = animated TAB prop look, 2 = rigid per-look bag, 3 = satchel
            int      off = 0;           // 1 = we took this puppet's worn bag off and hold the prop
            uint64_t prop = 0;          // held bag prop object (0 = none)
            int      path = 0;
            double   probeT = 0;
            float    lid0[3] = { 0, 0, 0 };
            uint8_t* proc = nullptr;    // its ProcessBackpack (while the prop waits for its clips)
            uint8_t  wasVis[kPartCap] = {};
            float    floorPos[3] = { 0, 0, 0 };
            int      floorOk = 0;
            int      tsrc = 0, tsrcClip = 0;
            double   tsrcT0 = 0;
            int      rsrc = 0, rsrcClip = 0;
            double   rsrcT0 = 0;
            int      ready = 0;
            double   tOff = 0, enterPred = 0;
            float    lastSet[3] = { 0, 0, 0 };
            uint64_t lastProp = 0;
            float    bpoff[3] = { 0, 0, 0 };
            int      bpoffSt = 0;
            double   tHide = 0, tProof = 0;
        };
        inline PupState g_bpp[kMaxNetPlayers];

        // ---------------------------------------------------------------------------------
        //  The engine prop spawn (ext BpSpawnReal + the bp_pick detour + BpSendMsg2)
        //
        // A SimpleAttachable spawned from a look name has no anim set, so the animated TAB
        // prop cannot be built that way. The engine's own ProcessBackpack spawn
// (engine::addresses::kBackpackSpawnProp,
        // PlayerBackpackAnimCtrl::SpawnProp) builds a prop with the backpack-abby skeleton and
        // anim set. We run it on a COPY of our own controller (so +0x118 is a real Player and
        // the vfuncs / parent link are valid) with the puppet's locator, and detour the art
        // pick (exe 0xafd9f6) so it answers our forced art. The prop is then re-parented /
        // unparented with the engine's set-parent message (0x14cfc60 + the event sender
        // 0x15734d0) and driven by us every frame.
        //
        // The detour: the ext hand-built an RWX trampoline over the 30-byte site. The mod uses
        // a safetyhook MidHook at the site's `cmp [rsp+198h], r15` (offset +16): the callback
        // rewrites the stack slot with BpPick's answer, then the original cmp / je run
        // unchanged (0 -> skip the spawn, non-zero -> spawn). The two restored `mov`s at
        // +0 / +8 run before the hook site and are untouched.
        // ---------------------------------------------------------------------------------


        constexpr uint64_t kMsgSetParent  = 0xe93d6ecbdf018772ULL;
        constexpr uint64_t kMsgShowObject = 0xc2f7fb66d732410bULL;   // what EnterBackpack sends

        inline volatile uint64_t g_spawnArt   = 0;        // ext g_bpSpawnArt: forced art while we spawn
        inline volatile uint8_t* g_lastCtrl = nullptr;  // ext g_bpCtrl (bookkeeping for the own side)
        inline volatile uint8_t* g_lastPlayer = nullptr;  // ext g_bpPlayer
        inline volatile uint32_t g_ctrlGen    = 0;        // ext g_bpCtrlGen
        inline SafetyHookMid     g_pickHook;
        inline int               g_pickState = 0;         // 0 untried, 1 installed, -1 failed


        // ext BpPick: the detour answers the spawn art. Per-look (the faction-look tables) is
        // gated: without it the engine's own pick is returned unchanged, but a forced art
        // (g_spawnArt, set by SpawnReal) always wins.
        inline uint64_t BpPick(uint8_t* player, uint64_t art, uint8_t* ctrl)
        {
            const uint64_t forced = g_spawnArt;
            if (forced)
                return forced;
            g_lastCtrl = ctrl;
            g_lastPlayer = player;
            g_ctrlGen = g_ctrlGen + 1;
            ::engine::backpack_prop::NoteCtrl(ctrl, player,
                player ? ::engine::backpack_prop::PlayerLook(player) : 0);
            return art;   // (per-look gated: the engine's own art)
        }

    // ---- cross-TU functions ------------------------------------------------------
    int BptComplete(const uint8_t* ok, int* nOut);
    int BptGetT(const float (*tb)[3], const uint8_t* ok, double ms, float* out);
    int BptrGetT(const float (*tb)[7], const uint8_t* ok, double ms, float* out);
    void PropClip(int s, int clip, float ph, float blend);
    void PropUnparent(uint8_t* proc);
    void Qrotv(const float* q, const float* v, float* o);
    uint64_t SpawnReal(const float* loc8, uint64_t art, uint8_t** procOut);

    bool BptRecOn();
    void BptSendTick(double now);
    bool RigidOptin();
    void PupPropKill(int s, int live);

    bool BptOff();
    // gap-tolerant read: between the nearest recorded samples around the clip time, held // at the first / last one outside them int BptGetT(const float (*tb)[3], const uint8_t* ok, double ms, float* out);
    // usable = at least 16 samples (400 ms) and no hole over 200 ms between the first and last int BptComplete(const uint8_t* ok, int* nOut);
    void BptrLoad();
    void BptLoadHeader();
    void BptSave();
    void BptrSave();
    int BptGet(int clip, double ms, float* out);
    // gap tolerant as BptGetT; the rotation is blended in the same hemisphere and renormalised int BptrGetT(const float (*tb)[7], const uint8_t* ok, double ms, float* out);
    int BptrValid(const float* v);
    // ---- quaternion helpers (ext Qrotv / BpQmul) ------------------------------------- void Qrotv(const float* q, const float* v, float* o);
    void BpQmul(const float* a, const float* b, float* o);
    // ---- own sampling (ext BptOwnSample / BptrOwnSample) ------------------------------ int BptrProcLoc(const engine::types::Process* pr, float* l8);
    // owner: the prop root relative to the body locator: // p = conj(qb) (p_prop - p_body), q = conj(qb) q_prop void BptrOwnSample(const engine::types::Process* pr, const float* loc, int clip, int i);
    void BptOpenDone();
    void BptrOpenDone();
    // own close: log what this open recorded, save it, resend the whole track void BptOpenDone();
    // ---- own stance / snapshot (ext BpOwnStanceMeasure / bpt_snap_take / bpt_rec_abort)
    int OwnStanceMeasure(unsigned* raw);
    void BpSend(double now);
    void BptSnapTake(int row, double tPhase);
    void BptRecAbort(const char* why, double now);
    void BpOwnStanceTick(double now);
    // ---- own phase (ext BpSend / BpOwnSet) ------------------------------------------- void BpSend(double now);
    void BptOwnSample(double now);
    int BptrSendOne();
    // MSG_BACKPACK track chunk: [u8 0x54][u8 clip][u16 first idx][u8 n][u8 0] then // n x;
    void BptNetRecv(int s, const uint8_t* b, uint64_t len);
    void BptrNetRecv(int s, const uint8_t* b, uint64_t len);
    void BpOwnSet(int phase, double now, const char* why);
    int OwnDead();
    void BpOwnTick(double now);
    uint64_t PuppetHandle(int slot);
    float OnewayMs(int slot);
    // ---- the prop's clip names (ext BpPropClipName)
    const char* PropClipName(int s, int clip, uint64_t prop);
    // prop clip in step with the puppet's craft clip `clip` at phase ph void PropClip(int s, int clip, float ph, float blend);
    void PropPose(uint64_t o, const float* pos, const float* loc8);
    void PropOnBody(uint64_t o, const float* loc8);
    uint64_t SpawnProp(const char* art);
    void PickHook(SafetyHookContext& ctx);
    void InstallPickHook();
    bool PickReady();
    // ext BpSpawnReal: run the engine's own prop spawn on a copy of our controller with the // puppet's locator. Returns the prop handle (0 = none) and hands back its process. uint64_t SpawnReal(const float* loc8, uint64_t art, uint8_t** procOut);
    // ext BpSendMsg2: send a process event, dropping it when the cached process is stale // (its handle slot no longer points back at it -- the crash the ext saw at exe+1573557). void SendMsg2(uint8_t* proc, uint64_t msg, void* arg);
    // ext BpSendMsg: the no-argument form.
    void SendMsg(uint8_t* proc, uint64_t msg);
    // ext BpPropUnparent: the spawn parents the prop to our player; re-send set-parent with // a null handle so the prop's per-frame update never reads our backpack state. void PropUnparent(uint8_t* proc);
    // ext BpPropParentPuppet: the same set-parent message with the puppet as the target, so
    // the prop's state graph is driven by the puppet's clip column.
    int PropParentPuppet(uint8_t* proc, uint64_t puppetH);
    bool PupOffDisabled();
    // bag back on the puppet: the parts that were shown at the take-off, the prop gone void PupBagOn(int s, uint64_t h, int live, const char* why);
    // ext BpPupRow / BpPropLookOf: the puppet look's pool row (FACTION_LOOKS / // FACTION_LOOKS_WINTER) and the per-look TAB prop look. The pool tables are ported // (engine/armor-rig), and PropLookOf now reads the ported per-look table // (engine::backpack_prop::LookProp / PropLookName). PupRow still needs g_flSpawnStr[s] // (the look string each puppet was last spawned with, set by the unported faction-look // spawn system), so it stays gated: no row -> the rigid prop falls back to the satchel // actor (mode 3). int PupRow(int s, int* pool, int* idx);
    const char* PropLookOf(int pool, int idx);
    // the owner took the bag off: the prop first, then the worn parts go (no prop = no change) // go = 0: get the prop ready but keep the worn bag on; go = 1: the swap void PupBagOff(int s, uint64_t h, double now, int go);
    // ---- the open-offset / track replay (ext BpPupOpenOffset) ------------------------- void PupOpenOffset(int s, uint64_t h, const float* loc, double now);
    // every frame while off: animated = on the puppet's locator; rigid = hand (intro / outro) // or floor (loop); the hidden parts re-asserted every 200 ms void PupBagTick(int s, uint64_t h, double now);
    void PupStop(int s, float blend, const char* why);
    // first clip of stance st / clip the puppet's tables know (0 = none), length in *dur const char* ClipFind(uint64_t h, int st, int clip, float* dur);
    // the stance the puppet plays for the owner's stance: that one when this body knows // its intro (probed once per body), else the standing set int PupStance(int s, uint64_t h);
    // start `clip` on the puppet at clip time ct (ms); 0 = nothing playable. The body clip // itself is replayed by net/anim; here we only resolve the clip name / length (the clip // clock) and drive the prop. int PupPlay(int s, uint64_t h, int clip, double ct, float blend, double now);
    // bring the puppet to what the owner's phase / clip time says (late joiner, lost packets) void PupSync(int s, uint64_t h, double now);
    void PupTick(double now);
    // ================================================================================== // Own-side per-frame poll (ext FeatureBackpackProp, the parts that are not hooks) // ================================================================================== void OwnPoll(double now, bool inMatch);

} // namespace net::match::backpack::bpdetail
