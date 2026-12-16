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

    // ---- throwable spawn chain (engine/spawn.cpp; ext throwtest.c) ----------------------
    inline constexpr std::uintptr_t kSpawnThrowable       = 0x654cd0;   // DC throw-projectile wrapper
    inline constexpr std::uintptr_t kCastThrowable        = 0x11c7070;  // spawned object -> projectile
    inline constexpr std::uintptr_t kSetThrowableVelocity = 0x11c8b00;  // (projectile, velocity)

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
