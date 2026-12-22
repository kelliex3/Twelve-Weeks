#pragma once

#include <cstdint>

// One registry for every raw exe address the mod's engine layer knows.
//
// Feature code must not spell an RVA itself: resolve it here (or through a
// wrapper in engine/ that does), so a game update or a re-derivation touches
// one file instead of every feature. Each entry names what the address is and
// which wrapper owns it.
//
// RVAs are relative to the shipped tlou-ii.exe (image base 0x140000000,
// build 1.6.10721). Every consumer still validates the bytes it reads before
// calling through them (engine::ptr::Readable); an address here is a hint,
// never a guarantee.

namespace engine::addresses {

    // ---- object / draw control (engine/object.cpp) ------------------------------------
    inline constexpr std::uintptr_t kDrawControlMeshIndex  = 0x1482160;  // (dc, sid) -> mesh index
    inline constexpr std::uintptr_t kDrawControlMeshHidden = 0x1483960;  // (dc, idx, -1) -> hidden
    inline constexpr std::uintptr_t kDrawControlHideMesh   = 0x1482a30;  // (dc, sid, -1, 0)
    inline constexpr std::uintptr_t kDrawControlShowMesh   = 0x1488380;  // (dc, sid, -1, 0)
    inline constexpr std::uintptr_t kRegionManager         = 0x4250be0;  // pointer global -> engine::types::RegionManager

    // ---- load heap / render buffer (gameplay/diag/loadheap.cpp) ------------------------
    inline constexpr std::uintptr_t kLoadHeapLevel        = 0x4896760;  // LoadingHeap (level)
    inline constexpr std::uintptr_t kLoadHeapPso          = 0x48963b0;  // LoadingHeap (PSO pre-loading)
    inline constexpr std::uintptr_t kRenderBufferObject   = 0x45280b0;  // allocator object
    inline constexpr std::uintptr_t kRenderBufferBase     = 0x45284e8;  // CPU base pointer slot

    // ---- render / highlight (engine/render/highlight.cpp) -----------------------------
    inline constexpr std::uintptr_t kCharacterHighlight = 0xBD50;  // character-highlight

    // ---- match end (net/match/interrogation.cpp) ---------------------------------------
    // winmm's match-end call (ext exe 0x180062B00): GameFn<void(*)(int)>(kMatchEnd)(win).
    inline constexpr std::uintptr_t kMatchEnd = 0x62b00;

    // ---- ragdoll handoff (net/match/player/net-player-death.cpp) -------------------------
    inline constexpr std::uintptr_t kPhysicalizeRagdoll = 0x1CEB020;  // (npc, full, settings, 0, noCollide) -> char
    inline constexpr std::uintptr_t kRagdollSetOn      = 0x1E143C0;  // (ctrl, on) -> int64

    // ---- supply box slot count (net/match/items/supplybox.cpp) -------------------------
    // winmm's fill: lea ecx,[rdi+rax+3] disp (ext kCode4CE9D); patched to 3 or 0x7F.
    inline constexpr std::uintptr_t kSupplyBoxSlotCount = 0x4ce9d;

    // ---- backpack prop spawn (net/match/items/backpack-prop.cpp) ----------------------
    inline constexpr std::uintptr_t kBackpackSpawnProp   = 0xafd7f0;  // PlayerBackpackAnimCtrl::SpawnProp
    inline constexpr std::uintptr_t kBackpackPickSite    = 0xafd9f6;  // the art pick (pattern: PlayerBackpackAnimCtrl_PickSite)
    inline constexpr std::uintptr_t kProcessEventSender   = 0x15734d0; // the process event sender
    inline constexpr std::uintptr_t kSetParentMsgBuilder  = 0x14cfc60; // set-parent argument builder

    // ---- explosive bow (net/match/weapons/expbow2013.cpp) -------------------------------
    inline constexpr std::uintptr_t kExpBowArrowUpdate = 0x1198510;  // FUN_141198510
    inline constexpr std::uintptr_t kExpBowGetLocator  = 0x133DB30;  // locator -> position ptr

    // ---- weather / region audio (net/match/presentation/weather.cpp) -------------------
    inline constexpr std::uintptr_t kWeatherGate  = 0x1bc9dc0;  // region_task_gate_active
    inline constexpr std::uintptr_t kWeatherSpawn = 0x1bc9ab0;  // region aux SfxProcess spawn
    inline constexpr std::uintptr_t kWeatherStop  = 0x1bc8420;  // region aux stop
    inline constexpr std::uintptr_t kWeatherVoice = 0x1aa5ba0;  // AudioManager voice command
    inline constexpr std::uintptr_t kSubsystemTableGetter = 0x1270a80;  // (0xb, 0) (same site as kPcmOptionsTable)

    // ---- blood module pool (net/match/presentation/bloodbuild-pair.cpp) ----------------
    inline constexpr std::uintptr_t kBloodPoolGlobal = 0x92d9720;  // +0x70 = the module pool
    inline constexpr std::uintptr_t kBloodPoolRef    = 0x20803a0;  // (pool, sid) hold
    inline constexpr std::uintptr_t kBloodPoolUnref  = 0x2080430;  // (pool, sid) release
    inline constexpr std::uintptr_t kBloodPoolThunk  = 0x1b5a440;  // mov rcx,[rcx+70]; jmp
    inline constexpr std::uintptr_t kBloodPoolHas    = 0x207cff0;  // (pool, sid) -> present
    inline constexpr std::uintptr_t kBloodPoolSlotOf = 0x207cfc0;  // (pool, sid) -> slot

    // ---- paired-move hold hooks (net/match/melee/paired-hooks.cpp) ---------------------
    inline constexpr std::uintptr_t kPairedCompVt = 0x2ca7958;  // the comp vtable
    inline constexpr std::uintptr_t kPairedStart  = 0x2028660;  // death start
    inline constexpr std::uintptr_t kPairedCtrl   = 0x20280a0;  // clear ctrl (PairedHooks_CtrlClear)
    inline constexpr std::uintptr_t kPairedList   = 0x2029960;  // clear list (PairedHooks_ListClear)
    inline constexpr std::uintptr_t kPairedSetHp  = 0x1fecf70;  // set hp (PairedHooks_SetHp)
    inline constexpr std::uintptr_t kPairedDead   = 0x500b0;    // peer dead (PairedHooks_PeerDead)

    // ---- boot level / package lifecycle (loader/boot.cpp) -----------------------------
    inline constexpr std::uintptr_t kBootLevelReset        = 0x1B98130;  // level reset
    inline constexpr std::uintptr_t kInteractiveLogoutLevel = 0x13D75B0; // (level)
    inline constexpr std::uintptr_t kFreeBackground        = 0x1E99EA0;  // (levelMgr, background)
    inline constexpr std::uintptr_t kPreparePackageLogout  = 0x1A50620;  // (packageMgr, package)

    // ---- pull-out supine hooks (net/match/melee/melee-pullout-supine.cpp) --------------
    inline constexpr std::uintptr_t kSetSupine = 0xa68270;  // CharacterProne::SetSupine(cp, u8 on)
    inline constexpr std::uintptr_t kGoProne   = 0xcdcf90;  // GoProne(ctrl, int mode, u8, u8, float, u8)

    // ---- pathfind request handles (net/match/player/net-player-spawn.cpp) ----------------
    inline constexpr std::uintptr_t kPathfindManager = 0x93BD110;             // PathfindManager object
    inline constexpr std::uintptr_t kPathfindManagerRemoveRequest = 0x1CE2320; // (manager, &handle)

    // ---- throwable spawn chain (engine/spawn.cpp; ext throwtest.c) ----------------------
    inline constexpr std::uintptr_t kSpawnThrowable       = 0x654cd0;   // DC throw-projectile wrapper
    inline constexpr std::uintptr_t kCastThrowable        = 0x11c7070;  // spawned object -> projectile
    inline constexpr std::uintptr_t kSetThrowableVelocity = 0x11c8b00;  // (projectile, velocity)

    // ---- weapon def lookup (ext pstow_def / MSG_PSTOW trust) ---------------------------
    // (sid) -> weapon definition ptr; ext rejects when null or unreadable (0x160 bytes).
    inline constexpr std::uintptr_t kWeaponDefLookup      = 0x1163aa0;
    inline constexpr std::size_t    kWeaponDefProbeBytes  = 0x160;

    // ---- character / rig (engine/character/*) ------------------------------------------
    inline constexpr std::uintptr_t kLook2Lookup      = 0x13578a0;  // (sid, "look2", 0) -> look2 record
    inline constexpr std::uintptr_t kBackpackCtrlVt   = 0x2c99d98;  // PlayerBackpackAnimCtrl vtable
    inline constexpr std::uintptr_t kBackpackEnter    = 0xaff010;   // EnterBackpack
    inline constexpr std::uintptr_t kBackpackLeave    = 0xaff400;   // LeaveBackpack
    inline constexpr std::uintptr_t kWeaponReparent   = 0xafc740;   // ReparentWeapons
    inline constexpr std::uintptr_t kWeaponAttach     = 0x1cd2140;  // instant attach
    inline constexpr std::uintptr_t kWeaponAttachBlend = 0x1cd2210; // blended attach (0.2 s)

    // ---- world transform reader (engine/transform.cpp) --------------------------------
    inline constexpr std::uintptr_t kProcessWorld = 0x133DB30;  // (process+0x100, out[8]) -> world pos+rot

    // ---- render camera / down-cam (engine/render-camera.cpp, engine/down-cam.cpp) -----
    inline constexpr std::uintptr_t kRenderCameraSet = 0x1477750;  // FUN_141477750
    inline constexpr std::uintptr_t kRenderCameraCallSite = 0x1B26D10;  // lea rcx,[rdi+130h]; call kRenderCameraSet
    inline constexpr std::uintptr_t kRenderCameraManagerSlot = 0x92B6C10;  // FUN_141b207b0(0) slot
    inline constexpr std::uintptr_t kRenderCameraManagerGen = 0x92B6C18;

    // ---- debug draw (engine/debugdraw.cpp) --------------------------------------------
    inline constexpr std::uintptr_t kDcDebugDrawSuppress = 0x82476C4;  // g_dcDebugDrawSuppress
    inline constexpr std::uintptr_t kPrimServerInitialized = 0x8248270;  // g_primServerInitialized

    // ---- GUI2 low (engine/gui2-low.cpp) -----------------------------------------------
    inline constexpr std::uintptr_t kGui2GetSystem = 0x1270A80;  // FUN_141270a80(23)
    inline constexpr std::uintptr_t kGui2Find = 0x1E8F190;    // (system, path) -> widget
    inline constexpr std::uintptr_t kGui2Child = 0x1E8F5E0;   // (u64* out, path)
    inline constexpr std::uintptr_t kGui2Sibling = 0x1E8F700; // (u64* out, path)
    inline constexpr std::uintptr_t kGui2SetAlpha = 0x1E5B4D0; // (widget*, float)
    inline constexpr std::uintptr_t kGui2IsHovered        = 0x1E91510;  // (widget path) -> hovered
    inline constexpr std::uintptr_t kGui2Alloc            = 0x122DB10;  // (bytes) -> block
    inline constexpr std::uintptr_t kGui2WrapList         = 0x14CF860;  // (array, count) -> list
    inline constexpr std::uintptr_t kDsGetItemData        = 0x1C7B8F0;  // DataSourceSelector item
    inline constexpr std::uintptr_t kDsGetRange           = 0x1C7FF20;
    inline constexpr std::uintptr_t kDsGetValuePtr        = 0x1C82970;
    inline constexpr std::uintptr_t kGui2CreateDataSource = 0x1E47930;
    inline constexpr std::uintptr_t kReticleDataSource    = 0x949F7A6;  // Menu2::DataSourceSelector object
    inline constexpr std::uintptr_t kHud2RootGet = 0x1F21500;            // hud2 root widget getter
    inline constexpr std::uintptr_t kHud2RootGetHealthAndAmmo = 0xF79F90; // (root) -> health/ammo widget

    // ---- widget corner reader (engine/widget.cpp) -------------------------------------
    inline constexpr std::uintptr_t kWidgetCorners = 0x20029c0;  // 4-corner reader

    // ---- lobby (engine/lobby.cpp) -----------------------------------------------------

    // ---- mesh ray (engine/meshray.cpp) ------------------------------------------------
    inline constexpr std::uintptr_t kMeshRayCasterPtr = 0x8E04A10;   // g_meshRayCaster
    inline constexpr std::uintptr_t kMeshRayCastRayJob = 0x15B20C0;  // MeshRayCaster_CastRayJob
    inline constexpr std::uintptr_t kMeshRayGameFrameNumber = 0x12D5660; // GameFrameNumber

    // ---- edge probe (engine/edge-probe.cpp) -------------------------------------------
    inline constexpr std::uintptr_t kEdgeProbeSite = 0xa8682d;  // exit mov eax, r15d; vzeroupper

    // ---- VFX (engine/vfx.cpp) ---------------------------------------------------------
    inline constexpr std::uintptr_t kVfxKillPro = 0x1b59010;   // kill function
    inline constexpr std::uintptr_t kVfxCallCce = 0x1b60d30;   // call cce
    inline constexpr std::uintptr_t kVfxKillFn = 0x37dee90;    // kill function ptr
    inline constexpr std::uintptr_t kVfxGetMgr = 0x92d9720;    // get mgr
    inline constexpr std::uintptr_t kVfxLeaInuse = 0x1b44933;  // lea instruction check
    inline constexpr std::uintptr_t kVfxCmpN = 0x1b44951;      // cmp instruction check

    // ---- clipfx (engine/clipfx.cpp) ---------------------------------------------------
    inline constexpr std::uintptr_t kClipfxFireEffect = 0x38a260;     // EffectControl::FireEffect
    inline constexpr std::uintptr_t kClipfxEffectControlVt = 0x2b274d8; // EffectControl vtable +0x48
    inline constexpr std::uintptr_t kClipfxEffectAnimInfoCtor = 0x1c2ec30; // EffectAnimInfo ctor
    inline constexpr std::uintptr_t kClipfxHandleEventDefault = 0x1b04824; // HandleEvent default case
    inline constexpr std::uintptr_t kClipfxBaseEffectInfo = 0x1b0c160; // Character base effect-info builder
    inline constexpr std::uintptr_t kClipfxSjfOwner = 0x1ddc32f;
    inline constexpr std::uintptr_t kClipfxSjfMode = 0x1ddc539;
    inline constexpr std::uintptr_t kClipfxSjfMode2 = 0x1ddc557;
    inline constexpr std::uintptr_t kClipfxCullLogger = 0x1a92110; // cull logger mid-hook
    inline constexpr std::uintptr_t kClipfxOptionsTable = 0x1270a80; // options table getter (0xb, 0)
    inline constexpr std::uintptr_t kClipfxVoicePlaying = 0x1a8fa70; // (mgr, voice) -> is the voice playing

    // ---- pad (engine/pad.cpp) ---------------------------------------------------------
    inline constexpr std::uintptr_t kPadNoFocus = 0x08E03F65;  // "Enable Joypad w/o Focus"
    inline constexpr std::uintptr_t kPadUpdate = 0x1593350;    // Joypad::Update
    inline constexpr std::uintptr_t kPadReader = 0x158EB70;    // command reader
    inline constexpr std::uintptr_t kPadSteam = 0x1591190;     // Steam Input command reader

    // ---- lethal-fall probe / fix (gameplay/diag/fallprobe*) ----------------------------
    // The four mid-hooked engine entries, the kill-threshold instructions we repoint,
    // and the shared G the fall-height query compares against.
    inline constexpr std::uintptr_t kFallDieProbe          = 0xb56500;  // lethal-fall probe entry
    inline constexpr std::uintptr_t kFallController        = 0xb8acb0;  // fall controller update
    inline constexpr std::uintptr_t kFallToGroundDie       = 0xb55d40;  // fall-to-ground-die Enter
    inline constexpr std::uintptr_t kFallControlUpdate     = 0xb89360;  // control update (+0x24 fall timer)
    inline constexpr std::uintptr_t kFallLandingChooser    = 0xe0abd0;  // landing record chooser (not hooked: xmm args)

    inline constexpr std::uintptr_t kFallDieDistanceSite   = 0xb8ba37;  // vcomiss xmm1, [rip+..]
    inline constexpr std::uintptr_t kFallDieDistanceConst  = 0x2b0a788; // stock 6.0 m predicted-drop kill distance
    inline constexpr std::uintptr_t kFallDieSpeedSite      = 0xb8bb8c;  // vmovups xmm0, [rip+..]
    inline constexpr std::uintptr_t kFallDieSpeedConst     = 0x2c06480; // stock -10 m/s x4 fast-fall kill speed
    inline constexpr std::uintptr_t kFallHeightSite        = 0xb876d3;  // vcomiss xmm2, [rip+..]
    inline constexpr std::uintptr_t kFallGravity           = 0x4103e9c; // global G, stock 5.9 m

    // The G readers the bisect switch repoints at our cave.
    inline constexpr std::uintptr_t kFallGReaderHeightQuery   = 0xb8779a; // q280 (exe+b876f0) lethal height
    inline constexpr std::uintptr_t kFallGReaderCtlLatch      = 0xb8b26a; // fall controller lethal latch
    inline constexpr std::uintptr_t kFallGReaderLanding       = 0xe07037; // landing function (exe+e06c90)
    inline constexpr std::uintptr_t kFallGReaderLanding2      = 0xe07ae9; // landing function 2 (exe+e07780)
    inline constexpr std::uintptr_t kFallGReaderHeightCompare = 0xb87604; // fall height > G query

    // Player health apply-damage (vtable slot 3) and the code span the slot before it
    // must point into before a .rdata table is accepted as a health vtable.
    inline constexpr std::uintptr_t kFallHealthApplyDamage    = 0x1feb9a0;
    inline constexpr std::uintptr_t kFallHealthVtableCodeSpan = 0x3000000;

    // ---- barrel-check reticle (gameplay/barrel-check-reticle.cpp) ----------------------
    // A hooked reticle update function: where its body starts and ends (the
    // return-address window).
    struct RvaRange { std::uintptr_t begin, end; };
    inline constexpr RvaRange kReticleUpdate[] = {
        { 0xf71b80, 0xf71d34 }, { 0xf72e90, 0xf73227 },
        { 0xf744c0, 0xf7460d }, { 0xf75180, 0xf75561 },
        { 0xf75880, 0xf7590d }, { 0xf75cf0, 0xf75dbd },
        { 0xf762c0, 0xf76475 }, { 0xf7b310, 0xf7b39d },
    };
    inline constexpr std::uintptr_t kReticleScreenPos   = 0xc72670;  // the screen-position hook
    inline constexpr std::uintptr_t kGui2SetWidgetColor  = 0x1e5b7c0; // set-widget-color
    inline constexpr std::uintptr_t kGui2CompositeOrigin = 0x1e4ee00; // composite origin recompute

    // ---- first-aid training perk (gameplay/perks/definitions/first-aid-training.cpp) ---
    inline constexpr std::uintptr_t kHasUpgrade          = 0xd2d2b0;   // the upgrade query (inline hook)
    inline constexpr std::uintptr_t kHealthKitSpeedGlobal = 0x4104340; // the health-kit heal speed value

    // ---- agility perk (gameplay/perks/definitions/agility.cpp) -------------------------
    inline constexpr std::uintptr_t kAgilityPhaseUpdate = 0x15fdce0;  // anim phase update (inline hook)
    inline constexpr std::uintptr_t kAgilityClamberPost = 0xdfbce0;   // clamber end
    inline constexpr std::uintptr_t kAgilityLedgePost   = 0xbf3270;   // ledge end
    inline constexpr std::uintptr_t kAnimGetBaseLayer   = 0x14440d0;  // anim control -> base layer

    // ---- paired power ragdoll (net/anim/paired.cpp) -------------------------------------
    inline constexpr std::uintptr_t kEnablePowerRagdoll = 0x1ceb020; // EnablePowerRagdoll
    inline constexpr std::uintptr_t kRagdollSettings    = 0x2ca6fd8; // its settings pointer

    // ---- animation internals (net/anim/anim-internal.hpp) ------------------------------
    inline constexpr std::uintptr_t kAnimLookupAnim   = 0x167e1f0; // AnimTable::LookupAnim
    inline constexpr std::uintptr_t kAnimFeather     = 0x14f1110; // FeatherBlendTable::CreateChannelFactorsForAnimCmd
    inline constexpr std::uintptr_t kAnimFeatherTable = 0x84f8520; // &g_featherBlendTable (its `this`)
    inline constexpr std::uintptr_t kAnimFbGetId     = 0x14f1b40; // GetFeatherBlendId
    inline constexpr std::uintptr_t kAnimFbLogin     = 0x14f1fc0; // LoginFeatherBlend
    inline constexpr std::uintptr_t kAnimFbGetEntry  = 0x14f1ac0; // GetEntry
    inline constexpr std::uintptr_t kAnimLookupExact = 0x1351a30; // LookupAnimExact
    inline constexpr std::uintptr_t kAnimOverlayRemap    = 0x15ba320; // the overlay remap walk
    inline constexpr std::uintptr_t kAnimStateOf         = 0x16017d0; // the state-instance reader

    // ---- voice character (net/audio/vox/voxchar.cpp) -----------------------------------
    inline constexpr std::uintptr_t kSetCharacter = 0x336b20; // the character setter

    // ---- SP audio parity (net/audio/world/sp-parity.cpp) -------------------------------
    inline constexpr std::uintptr_t kSpParityEcVtable = 0x2b27490; // the effect-control vtable
    inline constexpr std::uintptr_t kSpParityGate     = 0x38b3df;  // the bag foley gate
    inline constexpr std::uintptr_t kSpParitySndHook  = 0x1dd7630; // the sound hook

    // ---- voip spike (net/audio/world/voipspike.cpp) -------------------------------------
    inline constexpr std::uintptr_t kVoipSpawnCheck = 0x1ddbc10; // the spawn check
    inline constexpr std::uintptr_t kVoipCbSlot     = 0x9625ba0; // the waveform callback slot
    inline constexpr std::uintptr_t kVoipSettingsGet = 0x1270a80; // the settings pool object
    inline constexpr std::uintptr_t kVoipNameHash   = 0x2674fd0; // name -> hash
    inline constexpr std::uintptr_t kVoipBankLookup = 0x2645cb0; // bank, name, hash -> index
    inline constexpr std::uintptr_t kVoipSfxAt      = 0x2654870; // bank, index -> sfx
    // the two sound banks (list 0 / list 1)
    inline constexpr std::uintptr_t kVoipBanks[2]   = { 0x9626de0, 0x9626dc8 };

    // ---- near-miss (net/audio/world/near-miss.cpp) --------------------------------------
    inline constexpr std::uintptr_t kPlayerProcess      = 0x50390;    // the local player process
    inline constexpr std::uintptr_t kNearMissWeaponCtrl = 0xbdc1f0;   // player -> weapon controller
    inline constexpr std::uintptr_t kNearMissHeldFrame  = 0x1184b60;  // weapon -> its ammo frame
    inline constexpr std::uintptr_t kNearMissAmmoOf     = 0x1185160;  // frame -> ammo
    inline constexpr std::uintptr_t kNearMissInventory  = 0xdaa1c0;   // player -> inventory
    inline constexpr std::uintptr_t kNearMissReserve    = 0x1185ec0;  // frame, ammo, inv -> reserve
    inline constexpr std::uintptr_t kNearMissClip       = 0x1185ea0;  // frame, ammo -> clip
    inline constexpr std::uintptr_t kNearMissAimHelper  = 0xdabea0;   // player -> aim helper
    inline constexpr std::uintptr_t kNearMissAimSolve   = 0xc72440;   // aim solve into a 12-float buffer

    // ---- lipsync (net/audio/world/lipsync.cpp) -----------------------------------------
    inline constexpr std::uintptr_t kLipsyncScreenNames = 0xa7660; // the screen-name table
    inline constexpr std::uintptr_t kLipsyncArtFn      = 0x32bf50;  // the articulation blend
    inline constexpr std::uintptr_t kLipsyncTalkFn     = 0x32d4e0;  // the talk blend
    inline constexpr std::uintptr_t kLipsyncFaceUpdate = 0x161e1c0; // the face Update's call site
    // the seven VoxController vtables (image base removed)
    inline constexpr std::uintptr_t kLipsyncVtables[] = {
        0x2b09a78, 0x2b0fce0, 0x2b6f830, 0x2c4e940, 0x2c4eb10, 0x2ced4f8, 0x2ced6f8,
    };
    inline constexpr std::uintptr_t kLipsyncVoxPlay     = 0x4b800; // the voice-play method

    // ---- music sight tag projection (net/audio/music/music-sight.cpp) --------------------
    inline constexpr std::uintptr_t kMusicSightCamFn   = 0x13904d0; // camera getter
    inline constexpr std::uintptr_t kMusicSightProjFn  = 0x1393b00; // world -> screen
    inline constexpr std::uintptr_t kMusicSightSite    = 0x13af1a4; // the call-site block
    inline constexpr std::uintptr_t kMusicSightScreenW = 0x3614600;
    inline constexpr std::uintptr_t kMusicSightScreenH = 0x3614604;

    // ---- animation hooks (net/anim/anim-hooks.cpp) -------------------------------------
    inline constexpr std::uintptr_t kAnimPostAnim        = 0x1ceb380; // PostAnimBlending_Async body
    inline constexpr std::uintptr_t kAnimCreateAnimCmds  = 0x14427a0; // AnimControl::CreateAnimCmds

    // ---- animation effects (net/anim/anim-fx.cpp) --------------------------------------
    inline constexpr std::uintptr_t kAnimEffectScan       = 0x161c1e0; // effect-track phase-range scan
    inline constexpr std::uintptr_t kWeaponModifierUpdate = 0x6ab1a0;  // the weapon modifier's Update

    // ---- weapon break (gameplay/melee/wpnbreak.cpp) ------------------------------------
    inline constexpr std::uintptr_t kScriptManagerLookupSymbol = 0x1357810;  // script symbol lookup (ext nae_tick)

    // ---- melee autodraw (gameplay/melee/melee-autodraw.cpp) ---------------------------
    inline constexpr std::uintptr_t kPlayerCannotSwitch    = 0xbe0190;  // "cannot switch weapon?" gate (ext xr_cannot_switch)
    inline constexpr std::uintptr_t kPlayerDrawWeapon      = 0xbde7c0;  // PlayerItemController::DrawWeapon (ext xr_draw_forced)

    // ---- holster tracer (gameplay/diag/holster-trace*) ---------------------------------
    // The eight engine entries it mid-hooks (trace only; the function runs unchanged).
    // The ReparentWeapons site is kWeaponReparent above, not duplicated here.
    inline constexpr std::uintptr_t kHolsterPutIn              = 0x1168060;  // PutInHolster
    inline constexpr std::uintptr_t kHolsterPutWeapon          = 0xbdd9d0;   // PutWeaponInHolster
    inline constexpr std::uintptr_t kHolsterNpcHolster         = 0x680f90;   // npc-grip-holster/unholster
    inline constexpr std::uintptr_t kHolsterNpcGrip            = 0x67e230;   // npc-grip-set
    inline constexpr std::uintptr_t kHolsterNpcGestureHolster  = 0x67f230;   // npc-holster-gesture
    inline constexpr std::uintptr_t kHolsterNpcGestureUnholster = 0x67f890;  // npc-unholster-gesture
    inline constexpr std::uintptr_t kHolsterNpcQuick           = 0x6800a0;   // npc-quick/slow-holster-gesture

    // ---- level def collection (gameplay/diag/ldcwatch.cpp) ----------------------------
    // The global that holds LevelDefCollection*, and the collection's own find /
    // insert / init. The table layout is engine/types/level-def.hpp.
    inline constexpr std::uintptr_t kLevelDefCollection = 0x360e590;  // LevelDefCollection* global
    inline constexpr std::uintptr_t kLevelDefFind       = 0x1c31a70;  // (table, out, key) -> entry
    inline constexpr std::uintptr_t kLevelDefInsert     = 0x1c32970;  // (table, out, key, def)
    inline constexpr std::uintptr_t kLevelDefInit       = 0x1c31f00;  // table init (header layout check)

    // ---- settings pool probe / fail-soft / guard (engine/core/diag/settings-*) ---------
    // The control global and the code/data sites the three halves touch. The
    // object layout is engine/types/settings.hpp; the assert block and NewSetting
    // prologue are Patterns:: entries checked with engine::scan::Pinned.
    inline constexpr std::uintptr_t kSettingsControl         = 0x8d60110;  // SettingsControl global
    inline constexpr std::uintptr_t kSettingsAllocAssert     = 0x1552a6c;  // AllocSetting assert block, first insn (redirected)
    inline constexpr std::uintptr_t kSettingsAllocEpilogue   = 0x1552b94;  // AllocSetting's own epilogue
    inline constexpr std::uintptr_t kSettingsNewSetting      = 0x15534f0;  // NewSetting prologue (guarded)
    inline constexpr std::uintptr_t kSettingsValueRangeBegin = 0x834fb70;  // value address range start (+0x791a priority)
    inline constexpr std::uintptr_t kSettingsValueRangeEnd   = 0x83541b0;  // value address range end

    // ---- subtitle diagnostics (engine/core/diag/sub-diag.cpp) --------------------------
    // The Subtitles singleton (its line queue and mode byte are fields of the typed
    // view in sub-diag.cpp) and the three functions the diagnostic hooks. Their
    // prologues are Patterns::Subtitles* checked with engine::scan::Pinned.
    inline constexpr std::uintptr_t kSubtitles              = 0x8D38010;  // Subtitles singleton
    inline constexpr std::uintptr_t kSubtitlesClear         = 0x153B920;  // Subtitles::Clear
    inline constexpr std::uintptr_t kSubtitlesClearUniqueId = 0x153BDF0;  // Subtitles::ClearUniqueId
    inline constexpr std::uintptr_t kSubtitlesShow          = 0x153EA30;  // Subtitles::Show

    // ---- engine calls shared by net-engine / net-hooks / shoulder ---------------------
    // Function entries the net owners call (or hook) after a pointer/null check.
    inline constexpr std::uintptr_t kProcKill           = 0x1341470;  // kill a process
    inline constexpr std::uintptr_t kProcRequestState   = 0x1342560;  // request a state descriptor
    inline constexpr std::uintptr_t kItemCtrlHeldWeapon = 0xBDC1F0;   // (item controller) -> held weapon
    inline constexpr std::uintptr_t kWeaponDefId        = 0x1163D80;  // (weapon, out[24]) -> def id
    inline constexpr std::uintptr_t kProcessListGetAt   = 0x1E236A0;  // (list, index) -> entry
    inline constexpr std::uintptr_t kHeldAsWeapon       = 0x1160970;  // (held entry) -> weapon
    inline constexpr std::uintptr_t kWeaponIsFirearm    = 0x11619F0;  // (weapon) -> is firearm
    inline constexpr std::uintptr_t kSymbolOf           = 0xEDE220;   // (object) -> symbol
    inline constexpr std::uintptr_t kAttackInfoCtor     = 0x394C10;   // (attack info, kind) -> build
    inline constexpr std::uintptr_t kAttackInfoFire     = 0x395360;   // (attack info, target) -> fired
    inline constexpr std::uintptr_t kAttachPointOf      = 0x1CD4870;  // (obj, out sid)
    inline constexpr std::uintptr_t kWeaponArmIndex     = 0x1161390;  // (weapon sid, obj) -> arm
    inline constexpr std::uintptr_t kWeaponAnimType     = 0x1163A40;  // (weapon) -> anim type

    // ---- glass sync (net/game/glass.cpp; ext glass.c) ----------------------------------
    // The breakable base handler the hook wraps, the engine's own event sender the
    // receiver replays through, and the pane lookup by obj+0xc0 id. The object and
    // event layouts are engine/types/breakable.hpp; the prologues are
    // Patterns::Glass* checked with engine::scan::Pinned.
    inline constexpr std::uintptr_t kGlassHandleEvent = 0x84a820;  // Simple/BigBreakable HandleEvent (base)
    inline constexpr std::uintptr_t kGlassEventSender = 0x15734d0; // the engine's own event sender
    inline constexpr std::uintptr_t kGlassFindPane    = 0x1b0a970; // (pane id) -> object

    // ---- net-patches (net/game/net-patches.cpp) ---------------------------------------
    // Process-list link guard: the singleton node and the list's link/unlink.
    inline constexpr std::uintptr_t kPatchProcListSingleton = 0x380A398;
    inline constexpr std::uintptr_t kPatchProcLink          = 0x1A52C90;
    inline constexpr std::uintptr_t kPatchProcUnlink        = 0x1A53630;
    // HUD root guards.
    inline constexpr std::uintptr_t kPatchWidgetFirstChild  = 0x1340B10;
    inline constexpr std::uintptr_t kPatchHudRootSite       = 0x87E2AE;
    inline constexpr std::uintptr_t kPatchHudRootSkip       = 0x87E2C3;
    // Save / stats / draw-item suppression.
    inline constexpr std::uintptr_t kPatchRestoreStats      = 0x342130;
    inline constexpr std::uintptr_t kPatchDrawItem          = 0x129D890;
    inline constexpr std::uintptr_t kPatchApplySaveData     = 0x120E7E0;
    // Material-patch ring + queue.
    inline constexpr std::uintptr_t kPatchMatRingLoad       = 0x1395664;
    inline constexpr std::uintptr_t kPatchMatPatchCount     = 0x824CBD8;
    inline constexpr std::uintptr_t kPatchMatAddAssert      = 0x13949D6;
    inline constexpr std::uintptr_t kPatchMatTblAssert      = 0x13956C9;
    inline constexpr std::uintptr_t kPatchMatDrain          = 0x1394CA0;
    // GUI2 owner-vcall guard.
    inline constexpr std::uintptr_t kPatchOwnerVCall        = 0x15A1315;
    inline constexpr std::uintptr_t kPatchOwnerNull         = 0x15A132D;
    inline constexpr std::uintptr_t kPatchPurecall          = 0x287143C;
    inline constexpr std::uintptr_t kPatchTextBegin         = 0x0001000;
    inline constexpr std::uintptr_t kPatchTextEnd           = 0x2A8C000;
    inline constexpr std::uintptr_t kPatchImageEnd          = 0x9A68000;
    inline constexpr std::uintptr_t kPatchAbort             = 0x28AFC14;
    inline constexpr std::uintptr_t kPatchOwnerTail         = 0x15A13D3;
    inline constexpr std::uintptr_t kPatchOwnerTailEnd      = 0x15A13DE;

    // ---- net-hooks (net/game/net-hooks*.cpp) -------------------------------------------
    // One name per hook site, split by the TU that installs it. The overlay stub is a
    // no-op function the hook writes a `ret` over.
    inline constexpr std::uintptr_t kHookOverlayRetStub       = 0x040AFE0;
    // combat: shot / fire / projectile / door / sprint / damage receive.
    inline constexpr std::uintptr_t kHookShot                = 0x1182D5B;
    inline constexpr std::uintptr_t kHookWeaponEmitProjectile = 0x118CEF0;
    inline constexpr std::uintptr_t kHookSpawnProjectile     = 0x118F920;
    inline constexpr std::uintptr_t kHookFireCue             = 0x1184462;
    inline constexpr std::uintptr_t kHookProjectileThrow     = 0x0DC38E0;
    inline constexpr std::uintptr_t kHookDoorOpen            = 0xB63250;
    inline constexpr std::uintptr_t kHookShouldSprint        = 0xCD3D50;
    inline constexpr std::uintptr_t kHookBulletHit           = 0x11A0280;
    inline constexpr std::uintptr_t kHookHealthApplyDamage   = 0x1FEB9A0;
    inline constexpr std::uintptr_t kAnimRemapLeaf           = 0x1444D80;  // (anim, out leaf, key)
    inline constexpr std::uintptr_t kAnimLookupLeaf          = 0x1444A80;  // (anim, out, leaf)
    // melee: attack / damage / target / dispatch.
    inline constexpr std::uintptr_t kHookTryAttack           = 0xECA210;
    inline constexpr std::uintptr_t kHookMeleeTargetFilter   = 0xEBED00;
    inline constexpr std::uintptr_t kHookMeleeEventScript    = 0xEF8FE0;
    inline constexpr std::uintptr_t kHookFindMeleeMove       = 0xE41B10;
    inline constexpr std::uintptr_t kMeleeSearchAttackerSet  = 0xE51870;
    inline constexpr std::uintptr_t kMeleeSearchProcess      = 0xE51920;
    inline constexpr std::uintptr_t kMeleeEventAttacker      = 0xEDC870;
    inline constexpr std::uintptr_t kMeleeDamageTargetInRadius = 0x0EDA170;
    // guards: puppet / engine validity / joints.
    inline constexpr std::uintptr_t kHookCompositeMotionApply = 0x1E0D600;
    inline constexpr std::uintptr_t kHookAnimLayerCurInst    = 0x1601830;
    inline constexpr std::uintptr_t kHookJointLocator        = 0x1353B80;
    inline constexpr std::uintptr_t kHookJointEval           = 0x1353420;
    inline constexpr std::uintptr_t kHookUpdateRootLocator   = 0x1D59650;
    inline constexpr std::uintptr_t kHookTeleportToBoundFrame = 0x1D58840;
    inline constexpr std::uintptr_t kHookNpcLegIkMode        = 0x6A3170;
    inline constexpr std::uintptr_t kHookNpcFootPlantParams  = 0x4FC3A0;
    inline constexpr std::uintptr_t kHookApproxPathUsesTap   = 0x1CDE8F0;
    inline constexpr std::uintptr_t kHookCompositeBindPhysFx = 0x1E078E0;
    inline constexpr std::uintptr_t kHookHandleResolve      = 0x15F9980;
    // lifecycle: death state / HUD / crafting / vox.
    inline constexpr std::uintptr_t kHookDeathStateUpdate   = 0xB5D010;
    inline constexpr std::uintptr_t kDeathStateBaseUpdate   = 0xAD9540;
    inline constexpr std::uintptr_t kHookPlayerDeath        = 0xB59DD0;
    inline constexpr std::uintptr_t kHookHideUninvolved     = 0x0B5DF40;
    inline constexpr std::uintptr_t kHookVoxMute            = 0x0DB9960;
    inline constexpr std::uintptr_t kHookCraftPush          = 0x0F7B740;
    inline constexpr std::uintptr_t kHookCraftExit          = 0x0BBD630;
    inline constexpr std::uintptr_t kHookDestroyHudRoot     = 0x1F21570;
    // shoulder: the swap and camera-offset owners, and the player calls they make.
    inline constexpr std::uintptr_t kHookTryShoulderSwap     = 0xAD3E80;
    inline constexpr std::uintptr_t kHookStrafeShoulderOffset = 0x0816EA0;
    inline constexpr std::uintptr_t kPlayerIsMirrored        = 0x0DAB150;
    inline constexpr std::uintptr_t kPlayerSetMirrored       = 0x0DC0360;
    inline constexpr std::uintptr_t kPlayerSetMirrorCopies   = 0x0D90800;
    inline constexpr std::uintptr_t kAnimParamAllocSlot      = 0x1257740;
    inline constexpr std::uintptr_t kAnimParamSet            = 0x202A910;
    inline constexpr std::uintptr_t kSwitchItemHand          = 0x0BDEB90;

    // ---- customize stage (net/ui/customize-stage-*.cpp) --------------------------------
    inline constexpr std::uintptr_t kPhotoLightManager  = 0x4250bc0;  // pointer global -> photo manager (+0xd40 light slots)
    inline constexpr std::uintptr_t kPhotoLightGate     = 0x3ffc82;   // the conditional jump LightGate patches
    inline constexpr std::uintptr_t kProcessCompaction  = 0x14476D0;  // Process::Compaction
    inline constexpr std::uintptr_t kProcessCleanupDead = 0x133f260;  // Process::CleanupDeadList

    // ---- match flow loading screen (net/ui/match-flow-loading.cpp) ---------------------
    inline constexpr std::uintptr_t kLoadingScreenInstance   = 0x35524b0;  // the engine LoadingScreen object
    inline constexpr std::uintptr_t kLoadingScreenEnable     = 0x3d1370;   // LoadingScreen::Enable wrapper
    inline constexpr std::uintptr_t kLoadingScreenSetEnabled = 0x3d13e0;   // the hooked SetEnabled

    // ---- weapon def / inventory (engine/character/armor-rig.cpp) ------------------------
    inline constexpr std::uintptr_t kWeaponIsWeapon  = 0x1160970;  // (weapon process) -> bool
    inline constexpr std::uintptr_t kWeaponType      = 0x11641a0;  // (weapon process) -> type 1..5

    // ---- DC symbol lookup (net/audio/world/p1-regions.cpp) ------------------------------
    inline constexpr std::uintptr_t kDcSymbolLookup = 0x1356d60;  // (sid) -> the bound symbol slot

    // ---- attach-point resolver swap (net/match/weapons/sidearm-points.cpp) -------------
    inline constexpr std::uintptr_t kAttachPointResolve = 0x15f5200;  // (sys, out, sid) -> found
    inline constexpr std::uintptr_t kAttachUpdaterLookupCall  = 0x1afa856;  // call the resolver
    inline constexpr std::uintptr_t kAttachUpdaterLookupReturn = 0x1afa85b; // its return address
    inline constexpr std::uintptr_t kAttachUpdaterWriterCall  = 0x1afa873;  // call the entry writer
    inline constexpr std::uintptr_t kAttachEntryWriter       = 0x15f6770;

    // ---- holster-fix state request (net/match/weapons/holster-fix.cpp) ------------------
    inline constexpr std::uintptr_t kItemStateRequest = 0x1608B50;  // StateMachine::Request
    inline constexpr std::uintptr_t kHolsterStateDesc = 0x35C0330;  // ItemController::Holster descriptor
    inline constexpr std::uintptr_t kAutoHolsterFirst = 0xbe036c;   // PlayerItemController::Update auto-holster
    inline constexpr std::uintptr_t kAutoHolsterLast  = 0xbe0698;
    inline constexpr std::uintptr_t kHolsterPhase1    = 0xd7b220;   // HolsterItemFromAnimActionPhase1
    inline constexpr std::uintptr_t kHolsterActionBegin = 0xd79960; // the holster action's Begin
    inline constexpr std::uintptr_t kHolsterActionArm = 0xd7b3f0;   // the put-away arm-layer action
    inline constexpr std::uintptr_t kActionOwner      = 0x1c18d20;  // (action) -> owning process

    // ---- settext hooks (net/ui/settext-hook.cpp) ----------------------------------------
    inline constexpr std::uintptr_t kSetTextMenu = 0x64450;  // menu stack setter
    inline constexpr std::uintptr_t kSetTextHud  = 0xDE90;   // hud-root setter

    // ---- the shipped exe identity (version guards for pinned data addresses) -----------
    inline constexpr std::uint32_t kExeTimestamp = 0x687DF976u;   // tlou-ii.exe 1.6.10721
    inline constexpr std::uint32_t kExeSizeOfImage = 0x09A68000u;

    // ---- PCM (engine/audio/pcm.cpp) ----------------------------------------------------
    // Options table / option getter / mixer group volume (inferred from the ext's
    // disassembly; re-derive against the mod's build when one is available).
    inline constexpr std::uintptr_t kPcmOptionsTable = 0x1270a80;      // (0xb, 0) -> options object
    inline constexpr std::uintptr_t kPcmOptionGetter = 0x1a8bcb0;      // (options, index) -> float
    inline constexpr std::uintptr_t kPcmMixerGroupVolume = 0x2639350;  // (group) -> float volume

} // namespace engine::addresses
