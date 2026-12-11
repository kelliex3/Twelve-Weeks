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
    // These five are the ext's kFnNetPlayersCtx / kFnBySlot / kFnTeamOf / kNetCtx /
    // kPartyStatus. In the ext they are WINMM-MODULE symbols (tools/ext/
    // t2r-engine-symbols.def lists them in the 0x180000000 image; VMA() rebases
    // them onto g_winmm), NOT game-exe RVAs. engine/script/lobby.cpp currently
    // applies them to engine::exe::GameModule(), which is a known defect: migrate
    // each to the mod's own native state before trusting it.
    inline constexpr std::uintptr_t kLobbyNetPlayers = 0x4BF70;   // kFnNetPlayersCtx (mod module)
    inline constexpr std::uintptr_t kLobbyBySlot = 0x50FD0;       // kFnBySlot (mod module)
    inline constexpr std::uintptr_t kLobbyTeamOf = 0x4C030;       // kFnTeamOf (mod module)
    inline constexpr std::uintptr_t kLobbyNetCtx = 0x135388;      // kNetCtx (mod module)
    inline constexpr std::uintptr_t kLobbyPartyStatus = 0x167968; // kPartyStatus (mod module)
    inline constexpr std::uintptr_t kLobbyUiRefreshFlag = 0x180162914; // the UI refresh flag (mod image VA)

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
