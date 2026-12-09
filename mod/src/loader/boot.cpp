#include "boot.hpp"

// -----------------------------------------------------------------------------
// Umbrella headers — one per domain folder, replacing the long list of
// individual net/**/*.hpp includes. Each umbrella pulls in every public
// header in its folder so boot.cpp stays short and dependency-explicit.
// -----------------------------------------------------------------------------
#include "engine/engine.hpp"
#include "engine/core/flag.hpp"
#include "engine/core/ptr.hpp"
#include "gameplay/gameplay.hpp"
#include "menu/loadseq.hpp"
#include "menu/net-menu.hpp"
#include "menu/sendoff.hpp"
#include "menu/titlebg.hpp"
#include "net/net.hpp"
#include "net/anim/pairshift.hpp"
#include "net/anim/psync.hpp"
#include "sid/sid.hpp"
#include "sid/sidbase.hpp"
#include "loader/config.hpp"
#include "loader/hwid.hpp"
#include "log.hpp"

#include <safetyhook.hpp>
#include <cstdio>
#include <cstring>

void NetTick();

// Forward declarations for feature registration (defined in feature_registration.cpp).
namespace boot::feature_reg {
    void RegisterPreNet();
    void RegisterNet();
    void RegisterHudAndStun();
    void RegisterAudio();
    void RegisterSession();
    void RegisterLate();
}

bool s_debugMenuOpen = false;
int  g_forcePlayerSkel = 0; // 0 default, 1 force ellie anims, 2 force abby anims

namespace boot {

	static SafetyHookInline gSkelType1Hook; // IsCharacterType1 (sub_140DB4030)
	static SafetyHookInline gSkelType2Hook; // IsCharacterType2 (sub_140DB3300)

	static bool __fastcall hk_IsCharacterType1(void* rcx) {
		switch (g_forcePlayerSkel) {
		case 1:  return true;    // ellie
		case 2:  return false;   // abby
		default: return gSkelType1Hook.fastcall<bool>(rcx);
		}
	}

	static bool __fastcall hk_IsCharacterType2(void* rcx) {
		switch (g_forcePlayerSkel) {
		case 1:  return false;   // ellie
		case 2:  return true;    // abby
		default: return gSkelType2Hook.fastcall<bool>(rcx);
		}
	}
	static SafetyHookInline gLevelResetHook;
	static void (__fastcall* gInteractiveLogoutLevel)(uintptr_t level) = nullptr;

	static __int64 __fastcall hk_LevelReset(uintptr_t level) {
		if (level && gInteractiveLogoutLevel && *reinterpret_cast<const uintptr_t*>(level + 0x130) != 0)
			gInteractiveLogoutLevel(level);
		return gLevelResetHook.fastcall<__int64>(level);
	}

	static SafetyHookInline gFreeBackgroundHook;

	struct LevelBackgroundView {
		uint8_t pad[0x130];
		uintptr_t pBackground;
	};

	static __int64 __fastcall hk_FreeBackground(uintptr_t levelMgr, uintptr_t background) {
		if (background && gInteractiveLogoutLevel) {
			LevelBackgroundView view{};
			view.pBackground = background;
			gInteractiveLogoutLevel(reinterpret_cast<uintptr_t>(&view));
		}
		return gFreeBackgroundHook.fastcall<__int64>(levelMgr, background);
	}

	static SafetyHookInline gPrepareLogoutHook;

	static char __fastcall hk_PreparePackageForLogout(uintptr_t packageMgr, uintptr_t package) {
		if (package) {
			const uintptr_t level = *reinterpret_cast<const uintptr_t*>(package + 0x9B0);
			if (level && *reinterpret_cast<const uintptr_t*>(level + 0x130) != 0)
				*reinterpret_cast<uint8_t*>(level + 0x275) = 1;
		}
		return gPrepareLogoutHook.fastcall<char>(packageMgr, package);
	}

	static constexpr size_t kPauseOnFocusLossOffset = 0x4574;
	static constexpr size_t kMuteOnFocusLossOffset = 0x4578;

	static void EnforceFocusLossSettings() {
		auto* info = reinterpret_cast<uint8_t*>(engine::GetGameInfo());
		if (!info) return;

		uint8_t& pauseOnFocusLoss = info[kPauseOnFocusLossOffset];
		uint8_t& muteOnFocusLoss = info[kMuteOnFocusLossOffset];

		static bool logged = false;
		if (!logged) {
			logged = true;
			TO1_LOG("[boot] focus-loss settings: pause=%u mute=%u\n",
				pauseOnFocusLoss, muteOnFocusLoss);
		}

		if (pauseOnFocusLoss) pauseOnFocusLoss = 0;
		if (muteOnFocusLoss) muteOnFocusLoss = 0;
	}

	static bool ApplyBootPatches(HMODULE module) {
		static const unsigned char kTestTasksTrue[] = { 0x40, 0xB6, 0x01 };
		auto testTasks = Utility::WritePatchPattern(module, Patterns::TestTasksMenu, kTestTasksTrue, sizeof(kTestTasksTrue));

		static const unsigned char kNop6[] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
		auto levelDef = Utility::WritePatchPattern(module, Patterns::LevelDefDebugBreak, kNop6, sizeof(kNop6));

		if (!levelDef)
			TO1_LOG("[boot] WARNING: failed to patch pLevelDef debug break.\n");
		return testTasks && levelDef;
	}

	static safetyhook::MidHook gFrameHook;
	static bool s_extLoaded = false;   // set once by TickExt, read by ExtLoaded

	// was tools/features/ext_loader.py: the byte-patch cave hooked the per-frame MP tick
	// (FUN_180063370 == net::gui2::UpdateMenu) and loaded t2r-ext.dll + called t2r_tick.
	// In source, UpdateMenu calls this at the same point.
	void TickExt()
	{
		using TickFn = void (*)();
		static HMODULE s_ext = nullptr;
		static TickFn  s_tick = nullptr;
		static bool    s_done = false;
		if (!s_done) {
			s_done = true;
			s_ext = LoadLibraryW(L"t2r-ext.dll");
			if (s_ext)
				s_tick = reinterpret_cast<TickFn>(GetProcAddress(s_ext, "t2r_tick"));
			s_extLoaded = s_tick != nullptr;
			TO1_LOG("[boot] t2r-ext: dll %s, t2r_tick %s\n",
				s_ext ? "loaded" : "not found", s_tick ? "resolved" : "missing");
		}
		if (s_tick) s_tick();
	}

	bool ExtLoaded()
	{
		// TickExt() runs inside UpdateMenu (from NetTick) before every native
		// module tick, so this is the settled answer for the current frame.
		return s_extLoaded;
	}

	// The ext called stuntone_stunned() / the stun-cough own branch directly from
	// stun_local. The native stun producer publishes the same start through
	// gameplay::stun_lock::Until(); a rising edge is the once-per-lock confirmation.
	static void BridgeLocalStunAudio()
	{
		if (const NetPlayer* p = NetPlayers::Local()) {
			const char* look = p->LookOrDefault();
			net::audio::stun_cough::SetOwnFemale(look && std::strstr(look, "female") != nullptr);
		}
		static uint64_t lastUntil = 0;
		const uint64_t until = gameplay::stun_lock::Until();
		if (until && until != lastUntil) {
			net::audio::stun_tone::Stunned();
			net::audio::stun_cough::NoteOwnStun(
				until > gameplay::stun_lock::kTotalMs
					? until - gameplay::stun_lock::kTotalMs : 0);
		}
		lastUntil = until;
	}

	// FrameTick is a phase list. Each helper owns one ordered slice of the frame;
	// when adding an owner, put it in the phase whose ordering it needs (installs
	// before NetTick, HUD before page owners, audio after its producers, ...)
	// instead of appending another line to one long body.
	namespace tick {

		static uint64_t Begin()
		{
			engine::frame::Tick();    // g_frame / g_t60 clock (ported from tools/ext/t2r-ext.c)
			const uint64_t now = ::GetTickCount64();
			engine::text_input::BeginFrame();  // one shared keyboard sampler for chat + friends
			engine::menu_input::BeginFrame(now);  // one hook-free menu sampler (kick / launch notices)
			return now;
		}

		static void PreNet(uint64_t now)
		{
			engine::feature::RunPhase(engine::feature::Phase::kPreNet, now);
		}

		static void Net()
		{
#ifdef TO1_DEBUG
			NetMenuTick();            // net debug menu (toggle/input/render)
#endif
			{ engine::perf::Scope sc(engine::perf::PfReg("net::NetTick")); NetTick(); }   // the entire MP driver (also ticks t2r-ext via UpdateMenu)
			// Owners that need the settled ExtLoaded() answer run here, after NetTick
			// (UpdateMenu ticks t2r-ext inside it, so PreNet is one frame too early).
			engine::feature::RunPhase(engine::feature::Phase::kNet, ::GetTickCount64());
			// melee camera continuity filter on the final render camera
			{
				float pos[3], fwd[3];
				if (engine::render_camera::Get(pos, fwd)) {
					const uintptr_t camLoc = CAMERA::GET_CAMERA_LOCATOR();
					if (camLoc) {
						const Transform ct = LOCATOR::GET_TRANSFORM(camLoc);
						const float quat[4] = { ct.Rotation.x, ct.Rotation.y, ct.Rotation.z, ct.Rotation.w };
						float resPos[3], resRot[3];
						gameplay::melee_camcont::Filter(quat, pos, 1.0f / 60.0f, net::anim::paired::Active() || net::anim::psync::Active(), resPos, resRot);
						// the continuity residual (rotation vector rad, position m) eases back to 0:
						// the displayed camera = engine camera o residual^-1
						const float a = std::sqrt(resRot[0]*resRot[0] + resRot[1]*resRot[1] + resRot[2]*resRot[2]);
						Quaternion qres;
						if (a < 1e-6f) qres = Quaternion{ resRot[0]*0.5f, resRot[1]*0.5f, resRot[2]*0.5f, 1.0f };
						else {
							const float s = std::sin(a * 0.5f) / a;
							qres = Quaternion{ resRot[0]*s, resRot[1]*s, resRot[2]*s, std::cos(a * 0.5f) };
						}
						const Quaternion qout{ quat[0], quat[1], quat[2], quat[3] };
						// qdisp = qout * conj(qres), conj(r) = (-rx,-ry,-rz,rw)
						const float x0 = qout.x, y0 = qout.y, z0 = qout.z, w0 = qout.w;
						const float rx = qres.x, ry = qres.y, rz = qres.z, rw = qres.w;
						Quaternion qdisp;
						qdisp.w = w0 * rw + x0 * rx + y0 * ry + z0 * rz;
						qdisp.x = -w0 * rx + x0 * rw - y0 * rz + z0 * ry;
						qdisp.y = -w0 * ry + x0 * rz + y0 * rw - z0 * rx;
						qdisp.z = -w0 * rz - x0 * ry + y0 * rx + z0 * rw;
						const float n = std::sqrt(qdisp.w*qdisp.w + qdisp.x*qdisp.x + qdisp.y*qdisp.y + qdisp.z*qdisp.z);
						if (n > 0.0f && (resPos[0] != 0.0f || resPos[1] != 0.0f || resPos[2] != 0.0f || a > 1e-5f)) {
							qdisp.w /= n; qdisp.x /= n; qdisp.y /= n; qdisp.z /= n;
							CAMERA::SET_CAMERA_POSITION(
								Vector3{ ct.Position.x - resPos[0], ct.Position.y - resPos[1], ct.Position.z - resPos[2] },
								qdisp);
						}
					}
				}
			}
		}

		static void HudAndStun(uint64_t now)
		{
			engine::feature::RunPhase(engine::feature::Phase::kHudAndStun, now);
			BridgeLocalStunAudio();  // native stun start -> confirmation tone + own cough cadence
		}

		static void Audio(uint64_t now)
		{
			engine::feature::RunPhase(engine::feature::Phase::kAudio, now);
		}

		static void Session(uint64_t now)
		{
			engine::feature::RunPhase(engine::feature::Phase::kSession, now);
		}

		static void Late()
		{
			engine::feature::RunPhase(engine::feature::Phase::kLate, engine::frame::Count());
		}

		static void DeferredStartup()
		{
			static bool initialized = false;
			if (initialized)
				return;
			if (!boot::ExtLoaded()) engine::highlight::Install();   // native highlight_hook
			gSkelType1Hook = safetyhook::create_inline(
				(void*)DcManager::SkeletonOverrideAddr1, (void*)hk_IsCharacterType1);
			gSkelType2Hook = safetyhook::create_inline(
				(void*)DcManager::SkeletonOverrideAddr2, (void*)hk_IsCharacterType2);

			DC::Call<"load-level">(MEMORY::ALLOC_STRING("starlight-mod-menu"));

			hwid::Get();

#ifdef TO1_DEBUG
			if (TO1_DEV_LOADDEVLEVEL)
			{
				DEBUG::PLAY_TASK(SID("starlight-levels"), SID("starlight-main-menu"), 0);
			}
#endif

			initialized = true;
		}

		static void Finalize()
		{
			EnforceFocusLossSettings();
			engine::framecap::Tick();
		}

	} // namespace tick

	static void FrameTick(SafetyHookContext&)
	{
		engine::perf::FrameBegin();   // the frame gap (stall_diag): stats, histogram, pacing
		gameplay::stall_diag::TickBegin();   // the > 200 ms gap line + watchdog
		engine::perf::TickBegin();
		uint64_t now = 0;
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Begin")); now = tick::Begin(); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::PreNet")); tick::PreNet(now); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Net")); tick::Net(); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::HudAndStun")); tick::HudAndStun(now); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Audio")); tick::Audio(now); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Session")); tick::Session(now); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Late")); tick::Late(); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::DeferredStartup")); tick::DeferredStartup(); }
		{ engine::perf::Scope sc(engine::perf::PfReg("tick::Finalize")); tick::Finalize(); }
		gameplay::stall_diag::TickEnd();
		engine::perf::TickEnd();
		engine::perf::ReportTick();   // the 30 s "perf30:" line
		engine::perf::ProfileTick();  // the dev 10 s "profile:" top-10 line
	}

	// InitCore reads as a short checklist; fatal gates stay in init::Engine so the
	// caller's return path is obvious, and the non-fatal installers are named for
	// what they own.
	namespace init {

		static bool Engine(HMODULE gameModule, HMODULE selfModule)
		{
			if (!engine::InitGameInfo(gameModule)) {
				TO1_LOG("[boot] FATAL: game-info init failed.\n");
				return false;
			}

			// Read-only final render camera observer (ext icam capture). Hooks f+15, past the
			// ext's 15-byte prologue detour, so install order vs t2r-ext.dll does not matter;
			// idempotent inside Install().
			if (!engine::render_camera::Install())
				TO1_LOG("[boot] WARNING: render-camera observer not installed; audio/sight keep their fallback camera.\n");

			if (!engine::archive::Init(gameModule, selfModule)) {
				TO1_LOG("[boot] FATAL: embedded psarc init failed.\n");
				return false;
			}

			if (!engine::InitScript(gameModule)) {
				TO1_LOG("[boot] FATAL: script init failed.\n");
				return false;
			}

			// The stage's compaction hook is deferred until early ticks have let
			// ExtLoaded() settle; storing the module here keeps that first tick cheap.
			net::ui::customize::stage::Install(gameModule);

			// The match-flow LOADING hook uses the same settled-tick install; the
			// module is only stored here so it cannot detour an ext-loaded prologue.
			net::ui::mfnr::Install(gameModule);

			if (!engine::InitDebugDraw(gameModule)) {
				TO1_LOG("[boot] FATAL: debug draw init failed.\n");
				return false;
			}

#ifdef TO1_DEBUG
			if (!engine::debugdraw::Init(gameModule))
				TO1_LOG("[boot] WARNING: engine debug-prim init-gate patch failed; 3D debug draw unavailable.\n");
#endif
			return true;
		}

		static void LevelCleanupHooks(HMODULE gameModule)
		{
			gPrepareLogoutHook = safetyhook::create_inline(
				reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(gameModule) + 0x1B98130),
				reinterpret_cast<void*>(hk_PreparePackageForLogout));
			if (!gPrepareLogoutHook)
				TO1_LOG("[boot] WARNING: PreparePackageForLogout hook failed; vegetation slot leak fix inactive.\n");

			gInteractiveLogoutLevel = reinterpret_cast<void(__fastcall*)(uintptr_t)>(
				reinterpret_cast<uintptr_t>(gameModule) + 0x13D75B0);
			gLevelResetHook = safetyhook::create_inline(
				reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(gameModule) + 0x1E99EA0),
				reinterpret_cast<void*>(hk_LevelReset));
			if (!gLevelResetHook)
				TO1_LOG("[boot] WARNING: Level reset hook failed; vegetation slot release on level free inactive.\n");
			gFreeBackgroundHook = safetyhook::create_inline(
				reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(gameModule) + 0x1A50620),
				reinterpret_cast<void*>(hk_FreeBackground));
			if (!gFreeBackgroundHook)
				TO1_LOG("[boot] WARNING: Background release hook failed; vegetation slot release on content-layer drop inactive.\n");
		}

		static bool GameData(HMODULE gameModule)
		{
			if (!Utility::memory::InitMemoryMap(gameModule)) {
				TO1_LOG("[boot] FATAL: memory-map table not found.\n");
				return false;
			}

			ApplyBootPatches(gameModule);
			NdGameSdk::Sidbase::InitSidbase(PROJECT_DATA_DIR "/sidbase.bin");
			return true;
		}

		static bool FrameHook(HMODULE gameModule)
		{
			auto tick = (void*)Utility::FindAndPrintPattern(gameModule, Patterns::CommonGame_CommonGameLoop_GameDebugUpdate);
			if (!tick) {
				TO1_LOG("[boot] FATAL: GameDebugUpdate pattern not found.\n");
				return false;
			}
			gFrameHook = Utility::MakeMidHook(tick, FrameTick,
				Patterns::CommonGame_CommonGameLoop_GameDebugUpdate.name, TO1_NAME("FrameTick"));
			return static_cast<bool>(gFrameHook);
		}

	} // namespace init

	bool InitCore(HMODULE gameModule, HMODULE selfModule)
	{
		if (!init::Engine(gameModule, selfModule))
			return false;
		init::LevelCleanupHooks(gameModule);
		if (!init::GameData(gameModule))
			return false;
		if (!init::FrameHook(gameModule))
			return false;

		// Fill the feature registry before the first frame runs. boot.cpp itself
		// no longer names individual features; feature_registration.cpp does.
		boot::feature_reg::RegisterPreNet();
		boot::feature_reg::RegisterNet();
		boot::feature_reg::RegisterHudAndStun();
		boot::feature_reg::RegisterAudio();
		boot::feature_reg::RegisterSession();
		boot::feature_reg::RegisterLate();
		return true;
	}
}
