#pragma once

#include "engine/core/time/perf.hpp"

#include "engine/core/memory/memory.hpp"
#include "log.hpp"          // TO1_LOG is used below in templates
#include "sid/sid.hpp"
#include "engine/types/structs.hpp"

#include <bit>
#include <cstdint>
#include <string>
#include <functional>
#include <type_traits>
#include <vector>

#define SCRIPT_FUNC_INDEX 1

#include <algorithm>
#include <cstddef>

// The DC interpreter ABI types live with the engine types.
#include "engine/types/dc.hpp"

enum BoxedValueType : uint16_t {
	kInvalid = 0, // 0x00
	kBool = 1, // 0x01
	kI32 = 2, // 0x04
	kU32 = 3, // 0x04
	kI64 = 4, // 0x08
	kU64 = 5, // 0x08
	kF32 = 6, // 0x04
	kSymbol = 7, // 0x08
	kTimeFramePOD = 8, // 0x08
	// 9 unused
	kNetTrackerId = 10, // 0x04
	kProcessHandleMutable = 11, // 0x10
	kProcessHandle = 12, // 0x10
	kPtr = 13, // 0x08
	kPoint = 14, // 0x10
	kVector = 15, // 0x10
	kQuat = 16, // 0x10
	kLocator = 17, // 0x20
	kBoundFrame = 18, // 0x50
	kStringCopy = 19, // 0x08
	// 20 unused
	kArray = 21, // 0x08
	kColor = 22, // 0x10
	kSsAnimateParams = 23, // 0x1A0
	kNdAttackInfo = 24 // 0x20
};

enum Faction : uint64_t {
	Object = 0,
	Threat = 1,
	Player = 2,
	Militia = 3,
	Scar = 4,
	Slaver = 5,
	Infected = 6,
	Buddy = 7,
	Ally = 8,
	Civilian = 9,
	NetFfa = 10,
	NetTeam0 = 11,
	NetTeam1 = 12,
	NetTeam2 = 13,
	NetTeam3 = 14
};

enum LookAimMode : uint64_t {
	LookAimNone = 0,
	LookAimNatural = 1,
	LookAimBuddyPlayer = 2,
	LookAimBuddy = 3,
	LookAimCopyLookAt = 4,
	LookAimCurrentFacing = 5,
	// Invalid = 6, // "Use npc-set-look-aim-mode-object for type locatable"
	LookAimPath = 7,
	// Invalid = 8, // "Use npc-set-look-aim-mode-point for type point-ws"
	LookAimSearch = 9,
	LookAimSniper = 10,
	LookAimSplitBetweenAiEntities = 11,
	LookAimSplitBetweenRandomPointsInVisionCone = 12,
	LookAimTargetEntity = 13,
	LookAimTargetEntityOrPath = 15,
	// Invalid = 16, // "Use npc-set-look-aim-mode-vector for type vector-ws"
	LookAimWatch = 17,
};

// ProjectFEDRA\debug\lists\t2r-skills.txt
enum class NpcSkills : uint64_t {
	infected_explode = 0x01,
	infected_throw = 0x02,
	infected_ambush = 0x03,
	infected_investigate = 0x04,
	infected_chase = 0x05,
	infected_disengage = 0x06,
	infected_ranged_combat = 0x07,
	infected_search = 0x08,
	infected_wander = 0x09,
	infected_stir = 0x0A,
	infected_sleep = 0x0B,
	uncover = 0x0C,
	search = 0x0D,
	pursue = 0x0E,
	flank = 0x0F,
	surprise = 0x10,
	ellie_boss_throw_grenade = 0x11,
	ellie_boss_surprise = 0x12,
	ellie_boss_uncover = 0x13,
	investigate = 0x14,
	observe = 0x15,
	panic = 0x16,
	dog_panic = 0x17,
	dog_search = 0x18,
	handle_leash = 0x19,
	mourn = 0x1A,
	defend = 0x1B,
	defend_search = 0x1C,
	close_range = 0x1D,
	combat = 0x1E,
	melee = 0x1F,
	ride_horse_combat = 0x20,
	buddy_snowball = 0x21,
	buddy_combat = 0x22,
	buddy_scripted_throw = 0x23,
	sneak = 0x24,
	advance = 0x25,
	stand_ground = 0x26,
	throw_grenade = 0x27,
	avoid_vehicle = 0x28,
	stick_drive = 0x29,
	spline_network = 0x2A,
	turret = 0x2B,
	vehicle = 0x2C,
	heal = 0x2D,
	ellie_boss_sneak = 0x2E,
	ridden = 0x2F,
	horse_flee_fire = 0x30,
	horse_move_from_bad_spot = 0x31,
	heel_follow = 0x32,
	explore = 0x34,
	sniper_watch = 0x36,
	flee_infected = 0x37,
	open_door = 0x38,
	track = 0x39,
	patrol = 0x3A,
	flock = 0x3C,
	knocked_down = 0x3E
};

enum AssetType : uint32_t {
	Actor = 0,
	Level = 1,
	SoundBank = 2,
	IrPack = 3,
	Music = 4,
	Speech = 5,
	Movie = 6,
	Text_ = 7,
	Misc = 8,
	Gameplay = 9,
	Dc = 10,
	Shaders = 11,
	PipelineExecutables = 12,
};

enum MenuStack : StringId64 {
	main = 0x1f5962a2ce9803c8,
	hudMenuStack = 0xeb22d2a512e236b3,
	ingame = 0x3f4ec3ecb1cadeb4
};

namespace DcManager
{
	extern uint64_t ScriptPrintAddr;
	extern uintptr_t SkeletonOverrideAddr1;
	extern uintptr_t SkeletonOverrideAddr2;

	TYPEDEF_EXTERN_FUNCTION_PTR(const DcValue*, Lookup_, StringId64 Hash, void* unk);
	const DcValue* Lookup(StringId64 Hash);

	TYPEDEF_EXTERN_FUNCTION_PTR(DcValue*, LookupInModule_, StringId64 Symbol, StringId64 Module);
	DcValue* LookupInModule(StringId64 Symbol, StringId64 Module);

	TYPEDEF_EXTERN_FUNCTION_PTR(bool, LoadActorByName_, char const* pActorName, AssetType pAssetType, bool sync);
	bool LoadActorByName(char const* pActorName, AssetType pAssetType, bool sync);

	TYPEDEF_EXTERN_FUNCTION_PTR(void, UnloadActorByName_, char const* pActorName);
	void UnloadActorByName(char const* pActorName);

	TYPEDEF_EXTERN_FUNCTION_PTR(void, LoadLevelSet_, char const* levelSetName);
	void LoadLevelSet(char const* levelSetName);

	TYPEDEF_EXTERN_FUNCTION_PTR(uint64_t, LookupObject_, void* ctx, int printError, int consumeArg);
	uint64_t LookupObject(StringId64 nameHash);
}

namespace DC
{
	// The native call ABI: (argc, argv, secondary) -> the boxed answer.
	using DcCallFunc = DcValue(__fastcall*)(int argc, DcValue* argvFirst, uint64_t argvSecond);

	// Call a resolved interpreter entry (a record's val[SCRIPT_FUNC_INDEX]).
	inline DcValue Invoke(DcValue* entry, int argc, DcValue* argvFirst, uint64_t argvSecond = 0)
	{
		return reinterpret_cast<DcCallFunc>(entry)(argc, argvFirst, argvSecond);
	}

	namespace detail
	{
		template<fixed_string functionName>
		uint64_t Invoke(int argCount, DcValue args)
		{
			constexpr StringId64 funcHash = SID(functionName.data);
			const DcValue* funcLookupPtr = DcManager::Lookup(funcHash);
			if (!funcLookupPtr)
				return -1;

			uintptr_t FuncAddr = funcLookupPtr->val[SCRIPT_FUNC_INDEX];
			LARGE_INTEGER a_, b_;
			QueryPerformanceCounter(&a_);
			const DcValue ret = DC::Invoke(reinterpret_cast<DcValue*>(FuncAddr), argCount, &args);
			QueryPerformanceCounter(&b_);
			engine::perf::DcCost(static_cast<uint64_t>(funcHash), b_.QuadPart - a_.QuadPart);
			return ret.val[0];
		}

		template<fixed_string functionName>
		uint64_t InvokeV2(int argCount, DcValue args)
		{
			(void)argCount;
			constexpr StringId64 funcHash = SID(functionName.data);
			const DcValue* funcLookupPtr = DcManager::Lookup(funcHash);
			if (!funcLookupPtr)
				return -1;

			uintptr_t FuncAddr = funcLookupPtr->val[2];
			using FnT = DcValue* (__fastcall*)(DcValue*,
				uint64_t, uint64_t, uint64_t, uint64_t,
				uint64_t, uint64_t, uint64_t, uint64_t);
			FnT fn = reinterpret_cast<FnT>(FuncAddr);

			DcValue ret{};
			fn(&ret,
				args.val[0], args.val[1], args.val[2], args.val[3],
				args.val[4], args.val[5], args.val[6], args.val[7]);
			return ret.val[0];
		}

		constexpr size_t kMaxArgs = sizeof(DcValue) / sizeof(uint64_t);

		template <typename T>
		constexpr uint64_t ToSlot(T value)
		{
			if constexpr (std::is_same_v<T, float>)
				return std::bit_cast<uint32_t>(value);
			else if constexpr (std::is_same_v<T, double>)
				return std::bit_cast<uint32_t>(static_cast<float>(value));
			else if constexpr (std::is_pointer_v<T>)
				return reinterpret_cast<uint64_t>(value);   // argv-style pointer args ride a slot
			else
				return static_cast<uint64_t>(value);
		}

		template <typename... Args>
		DcValue Pack(Args... args)
		{
			static_assert(sizeof...(Args) <= kMaxArgs,
				"DC::Call: more arguments than DcValue has slots");

			return DcValue{ { ToSlot(args)... } };
		}
	}

	template <fixed_string functionName, typename OutT = uint64_t, typename... Args>
	std::conditional_t<std::is_same_v<OutT, uint64_t>, uint64_t, OutT*> Call(Args... args)
	{
        const uint64_t raw = detail::Invoke<functionName>(static_cast<int>(sizeof...(Args)), detail::Pack(args...));
        if constexpr (!std::is_same_v<OutT, uint64_t>)
            return reinterpret_cast<OutT*>(raw);
        else
            return raw;
	}

	template <fixed_string functionName, typename... Args>
	uint64_t Call_V2(Args... args)
	{
		return detail::InvokeV2<functionName>(static_cast<int>(sizeof...(Args)), detail::Pack(args...));
	}

	// A TYPED binding (ext skills.c / afk.c): rec+8 holds a descriptor (the DcCallFunc the
	// interpreter uses), rec+0x10 the C++ impl called directly -- arguments in RCX/RDX/R8/R9,
	// the result in RAX. DC::Call jumps into rec+8 and would crash on these ("its rec+8 is a
	// descriptor", ext PlayerMenuActive). Use this only for the typed-binding natives
	// (menu2-player-menu-active?, the upgrade natives, ...); a missing native answers -1.
	template <fixed_string functionName, typename RetT = uint64_t, typename... Args>
	RetT CallTyped(Args... args)
	{
		constexpr StringId64 funcHash = SID(functionName.data);
		const DcValue* rec = DcManager::Lookup(funcHash);
		if (!rec || !rec->val[2])
			return static_cast<RetT>(-1);
		using Fn = RetT(__fastcall*)(Args...);
		return reinterpret_cast<Fn>(rec->val[2])(args...);
	}

	template<fixed_string functionName>
	uint64_t GetFunctionAddress()
	{
		constexpr StringId64 funcHash = SID(functionName.data);
		const DcValue* funcLookupPtr = DcManager::Lookup(funcHash);
		if (funcLookupPtr)
			return funcLookupPtr->val[SCRIPT_FUNC_INDEX];

		TO1_LOG("ERROR: This DC function does not exist.\n");
		return -1;
	}

	template<fixed_string functionName>
	uint64_t PrintFunctionAddress()
	{
		constexpr StringId64 funcHash = SID(functionName.data);
		const DcValue* funcLookupPtr = DcManager::Lookup(funcHash);
		if (funcLookupPtr)
		{
			TO1_LOG("%s Returned: 0x%016llx\n", functionName.data,
				static_cast<unsigned long long>(funcLookupPtr->val[SCRIPT_FUNC_INDEX]));
			return 0;
		}

		TO1_LOG("ERROR: This DC function does not exist.\n");
		return -1;
	}
	// A native record's two entry points: val[1] is the interpreter descriptor
	// DC::Call jumps into; val[2] is the direct C++ implementation typed
	// bindings expose (0 when there is none).
	inline uintptr_t InterpreterEntry(const DcValue* rec) { return rec ? rec->val[1] : 0; }
	inline uintptr_t DirectEntry(const DcValue* rec) { return rec ? rec->val[2] : 0; }
	inline bool HasInterpreter(const DcValue* rec) { return InterpreterEntry(rec) != 0; }
	inline bool HasDirect(const DcValue* rec) { return DirectEntry(rec) != 0; }

	// Invoke a native by its numeric SID, for the few whose name string is not
	// known (e.g. the text lookup behind localisation). Same call shape as Call.
	uint64_t CallRaw(StringId64 funcHash, int argCount, DcValue& args);

	// A native's answer word: the engine's conventions on val[0] - a bool in
	// the low byte, a float in the low dword, ~0 = refused.
	// A DC answer's boolean low byte (the engine packs bool answers there).
	inline bool AnswerBool(uint64_t a) noexcept { return DcAnswer{ a }.Bool(); }
	// True only when the native answered (not -1) and its bool is set.
	inline bool AnswerTrue(uint64_t a) noexcept { return DcAnswer{ a }.True(); }

}

namespace PADINPUT
{
	// joypad-command-active? - the engine's answer for one input command.
	bool JOYPAD_COMMAND_ACTIVE(StringId64 command);
	// joypad-disable-commands <command...> - the engine ignores the named
	// commands (arg-count preserving: the native sees argc).
	template <typename... Cmds> void DISABLE_COMMANDS(Cmds... commands)
	{
		DC::Call<"joypad-disable-commands">(commands...);
	}
	// joypad-disable-all-commands-except <command...> - only the named ones stay live.
	template <typename... Cmds> void DISABLE_ALL_COMMANDS_EXCEPT(Cmds... commands)
	{
		DC::Call<"joypad-disable-all-commands-except">(commands...);
	}
	// start-rumble <settings> ... - the pad's rumble actuator (argc preserved).
	template <typename... Args> uint64_t START_RUMBLE(Args... a)
	{
		return DC::Call<"start-rumble">(a...);
	}
}

float    floatFromUint64(uint64_t value);

namespace MEMORY
{
	uint64_t ALLOC_VECTOR(Vector3 xyz);
	uint64_t ALLOC_QUATERNION(Quaternion xyzw);
	uint64_t ALLOC_BOUND_FRAME(Vector3 xyz, Quaternion xyzw);
	uint64_t ALLOC_BOUND_FRAME_OBJECT(uint64_t objectA, uint64_t objectB, int unk_0);
	uint64_t ALLOC_ARRAY(uint64_t unkFlag1, uint64_t unkFlag2, uint64_t unkFlag3);
	uint64_t ALLOC_POINT(float x, float y, float z, float w);
	uint64_t ALLOC_STRING(const char* text);
	uint64_t ALLOC_COLOR(float r, float g, float b, float a);
	uint64_t NEW_BOXED_VALUE(BoxedValueType type, uint64_t value);
	uint64_t ALLOC_SPAWN_PLAYER(StringId64 spawner);
	bool LOAD_ACTOR(const char* actorName, AssetType assetType, bool sync);
	void UNLOAD_ACTOR(const char* actorName);
	void LOAD_LEVEL_SET(char const* levelSetName);
	void LOAD_LEVEL(char const* levelName);
	void UNLOAD_LEVEL(char const* levelName);
}

namespace LOCATOR
{
	uintptr_t GET_LOCATOR(StringId64 entity);
	uintptr_t GET_JOINT_LOCATOR(StringId64 entity, StringId64 joint);
	uintptr_t GET_SPAWNER_LOCATOR(StringId64 entity);
	float GET_LOCATOR_DISTANCE(uintptr_t locator1, uintptr_t locator2);
	Vector3 GET_LOCATOR_POSITION(uintptr_t locator);
	uintptr_t GET_LOCATOR_POSITION_PTR(uintptr_t locator);
	Vector3 GET_POSITION_IN_FRONT_OF(StringId64 entity, float distanceInFront);
	Quaternion GET_LOCATOR_ROTATION(uintptr_t locator);
	Transform GET_TRANSFORM(StringId64 entity);
	void SET_OBJECT_LOCATOR(StringId64 entity, uintptr_t locatorOrBoundFrame); // a bound frame or a locator pointer. A locator (e.g. a raycast locator) copies more than transform - it also carries what the raycast attached to.
	uintptr_t OFFSET_LOCATOR(uintptr_t locator, uintptr_t offset); // offset = ALLOC_VECTOR with the values to offset the locator by
	void SET_LOCATOR_POSITION(uintptr_t locator, uintptr_t point); // set-locator-position (point = ALLOC_POINT)
	uintptr_t KICK_RAYCAST(uintptr_t castFrom, uintptr_t castFromOffset, StringId64 castTowards, uint64_t unkInt); // castFrom = where the cast is shot from | castFromOffset = offset-locator result tuning how far the cast reaches | castTowards = direction | unkInt = unknown
	uintptr_t GET_CAST_LOCATOR(uintptr_t raycast);
	bool IS_WITHIN_RADIUS(const Vector3& pointToCheck, const Vector3& center, double radius);
}

namespace OBJECT
{
	const char* GET_ART_GROUP(StringId64 entity);
	const char* GET_OBJECT_SKELETON(StringId64 entity);
	const char* GET_OBJECT_ANIM(StringId64 entity);
	const char* GET_OBJECT_ANIM_STATE(StringId64 entity);
	const char* GET_OBJECT_GESTURE(StringId64 entity);
	StringId64 GET_OBJECT_ANIM_SID(StringId64 entity);
	StringId64 GET_OBJECT_ANIM_STATE_SID(StringId64 entity);
	void HIGHLIGHT(StringId64 object, float r, float g, float b, float a);
}

namespace RENDER
{
	// override-render-settings <setting> ... - args preserved (argc matters).
	template <typename... Args> uint64_t OVERRIDE_SETTINGS(Args... a)
	{
		return DC::Call<"override-render-settings">(a...);
	}
}

namespace RENDER
{
	// get-render-setting-value-float: one float render setting by key.
	float GET_SETTING_VALUE_FLOAT(StringId64 key);
}

namespace HUD
{
	bool IS_READ_PAGE_ACTIVE();
	void SHOW_READ_PAGE(StringId64 cipher);
	void SET_READ_PAGE_VISIBILITY(bool toggle);
	float GET_BLACK_FADE(); // Returns 1.0f if screen is black
	void FADE_TO_BLACK(float timeToFade, float blackHold, float a3 = 0.0f, float a4 = 0.0f);

	void SHOW_NOTIFICATION(const char* message, float durationSeconds, int messageType = 1, StringId64 customCipherId = SID("CUSTOM_CIPHER_MESSAGE")); // Requires modification of text/eng.common and uke.common (uk english) to add CUSTOM_CIPHER_MESSAGE as an entry.
	void SHOW_NOTIFICATION_CIPHER(StringId64 cipherId, float durationSeconds, int messageType = 1);
	// messageType:
	//		0 = debug (shows at the bottom of the screen like a subtitle)
	//		1 = normal (normal notification that fades in and shows on the left)
	//		2 = player (fades in and shows next to the player)
	//		6 = debug with fade (shows at the bottom of the screen like a subtitle)
}

namespace ANIMATION
{
	uint64_t ANIMATE(StringId64 entity, StringId64 animation, uint64_t allocArray);
	uint64_t GESTURE(StringId64 entity, StringId64 gesture);   // allocates its own play params
	// set-animation-phase(entity, layer, phase, clip)
	void SET_PHASE(StringId64 entity, uint32_t layer, float phase, StringId64 clip);
	// get-animation-phase(entity, layer, clip): the raw answer (a float in the low dword, ~0 = refused)
	uint64_t GET_PHASE(StringId64 entity, uint32_t layer, StringId64 clip);
	// get-animation-duration: raw answer (a float in the low dword, ~0 = refused).
	uint64_t GET_DURATION(StringId64 entity, StringId64 clip);
	// stop-animating <entity> <layer> <blend> <sid> ... - argc preserved.
	template <typename... Args> uint64_t STOP_ANIMATING(Args... a)
	{
		return DC::Call<"stop-animating">(a...);
	}
}

namespace TIME
{
	bool IS_GAME_PAUSED();
	float GET_DELTA_TIME();
	void SET_CLOCK_MULTIPLIER(float scale);
	uint64_t FRAME_COUNT();   // get-current-frame-count
}

namespace RAYCAST
{
	// camera-through-reticle-locator: the ray origin the game's own scripts use.
	uint64_t CAMERA_THROUGH_RETICLE_LOCATOR();
	// kick-spherecast(start, end, radius, ignore, mask): the async job id (0 refused).
	uint64_t KICK_SPHERECAST(uint64_t start, uint64_t end, float radius, StringId64 ignore, uint32_t mask);
	// wait-raycast-get-object(job): the hit object (0 pending / none).
	uint64_t WAIT_GET_OBJECT(uint64_t job);
}

namespace AUDIO
{
	// set-per-frame-mixer-override <...> (argc preserved)
	template <typename... Args> uint64_t SET_PER_FRAME_MIXER_OVERRIDE(Args... a) { return DC::Call<"set-per-frame-mixer-override">(a...); }
	void PLAY_SOUND(StringId64 sfxName);
	// play-sound's raw answer: 0 / ~0 mean the event is not loaded.
	uint64_t TRY_PLAY_SOUND(StringId64 sfxName);
	void PLAY_SOUND_AT_POSITION(StringId64 sfxName, uint64_t positionPtr);
	// play-sound-at-joint: named once, forwards the exact argument list (the
	// native sees the argument count, so callers keep every argument).
	template <typename... Args>
	uint64_t PLAY_SOUND_AT_JOINT(Args... args)
	{
		return DC::Call<"play-sound-at-joint">(args...);
	}
	// say(npc, line, priority, 0): the voice line on a body.
	uint64_t PLAY_VOICE_LINE(StringId64 npc, StringId64 voiceLineID, uint64_t priority = 2);// from vox-igc
	// get-current-music-playlist: the playing playlist id (0 = none).
	uint64_t CURRENT_MUSIC_PLAYLIST();
	void AUDIO_GAMEPLAY_EVENT(StringId64 eventId, uint64_t position, StringId64 causeEntity); // causeEntity = entity that caused the event
	void PLAY_MUSIC_PLAYLIST(StringId64 playlistId);
	void STOP_MUSIC_PLAYLIST();
	void SET_MASK_FLAG(StringId64 entity, StringId64 maskFlag);
	void CLEAR_MASK_FLAG(StringId64 entity);
}

namespace DEBUG
{
	void PLAY_TASK(StringId64 taskNode, StringId64 taskSubNode1, StringId64 taskSubNode2);
	bool IS_TASK_ACTIVE(StringId64 taskNode, StringId64 taskSubNode);
	void DISABLE_VIS(); // novis, but needs to be looped for map to be visible
	bool IS_DEV_MENU_OPEN();
	bool RELOAD_MODULE(StringId64 moduleName); // Also can be used for loading modules. If it cant reload it, it will load it. You will also see some text pop up in debug rendering when calling this.
}

namespace SYSTEM
{
	Vector3 QUAT_TO_EULER(Quaternion quaternion);
	Quaternion EULER_TO_QUAT(Vector3 euler);
	Vector2 WORLD_TO_SCREEN(Vector3 position);
	// The same, false when the native refuses (out untouched then).
	bool WORLD_TO_SCREEN(Vector3 position, Vector2& out);
	float UINT64_TO_FLOAT(uint64_t value);
	float GET_SCREEN_WIDTH();
}

namespace PLAYER
{
	bool IS_IN_STATE(StringId64 state);
	// get-player-flashlight: the local player's flashlight object (0 = none).
	uint64_t GET_FLASHLIGHT();
	uint64_t IS_PRONE(uint64_t arg = 0);   // player-is-prone?
	uint64_t GET_WEAPON_ID();              // get-player-weapon-id: the held item
	uint64_t IS_SPRINTING();              // player-is-sprinting?
	// set-sprint-type: "sprint" / "run" (the sprint meter's exhausted switch).
	uint64_t SET_SPRINT_TYPE(StringId64 type);
	uint64_t IS_FIRING();                 // player-is-firing?
	uint64_t DRAW_WEAPON_BY_NAME(StringId64 weapon, float blend); // player-draw-weapon-by-name

	// Raw player queries, arg-count preserving (the native sees argc).
	template <typename... Args> uint64_t IS_CROUCHED(Args... a) { return DC::Call<"player-is-crouched?">(a...); }
	// player-is-supine?
	template <typename... Args> uint64_t IS_SUPINE(Args... a) { return DC::Call<"player-is-supine?">(a...); }
	template <typename... Args> uint64_t IS_AIMING(Args... a) { return DC::Call<"player-is-aiming?">(a...); }
	template <typename... Args> uint64_t HAS_WEAPON(Args... a) { return DC::Call<"has-weapon?">(a...); }
	// get-player-weapon-ammo-in-clip [weapon]
	template <typename... Args> uint64_t WEAPON_AMMO_IN_CLIP(Args... a) { return DC::Call<"get-player-weapon-ammo-in-clip">(a...); }
	template <typename... Args> uint64_t HOLSTER_WEAPON_INSTANTLY(Args... a) { return DC::Call<"holster-player-weapon-instantly">(a...); }
	template <typename... Args> uint64_t INSTANT_DRAW_WEAPON_BY_NAME(Args... a) { return DC::Call<"player-instant-draw-weapon-by-name">(a...); }
	int GET_HEALTH();
	int GET_MAX_HEALTH();
	void SET_HEALTH(int health);
	float GET_HEAL_PROGRESS(); // 0..1 while a health kit is being used, 0 otherwise
	// player-inventory-* (the v2 typed bindings): how many of an item we carry,
	// and add through the engine's own inventory.
	uint64_t ITEM_QTY(StringId64 item);
	void GIVE_ITEM(StringId64 item, uint64_t count);
	// give-player-weapon(weapon, ammo, ?, draw) / set-total-ammo(weapon, ammo)
	void GIVE_WEAPON(StringId64 weapon, uint64_t ammo, uint64_t a2 = 0, uint64_t draw = 1);
	void SET_TOTAL_AMMO(StringId64 weapon, uint64_t ammo);
	// player-force-crouch: put the local player into the crouch stance.
	uint64_t FORCE_CROUCH();
}

namespace CAMERA
{
	uint64_t GET_CAMERA_LOCATOR();
	// The reticle direction (camera-get-dir-through-reticle), null on refusal.
	const Vector3* GET_DIR_THROUGH_RETICLE();
	// The game camera's vertical FOV in degrees (0 when the native refuses).
	float GET_FOV_DEGREES();
	void SET_OVERLAY(StringId64 overlay);
	// camera-cancel-aim-override / camera-aim-override-direction(yawDeg, pitchDeg)
	uint64_t CANCEL_AIM_OVERRIDE();
	uint64_t AIM_OVERRIDE_DIRECTION(float yawDeg, float pitchDeg);
	void OVERRIDE_FOV(float fov);
	void SET_CAMERA_POSITION(Vector3 pos, Quaternion rot);
	// camera-animation-enable <...> - a camera shake / animation (argc preserved).
	template <typename... Args> uint64_t ANIMATION_ENABLE(Args... a)
	{
		return DC::Call<"camera-animation-enable">(a...);
	}
}

namespace ENTITY
{
	Spawner* GET_SPAWNER(const char* spawnerName);
	StringId64 SPAWN_OBJECT(StringId64 object, StringId64 processType);
	uint64_t SPAWN_EXPLOSION(StringId64 explosionId, Vector3 position);
	StringId64 SPAWN_ENTITY(StringId64 spawnerName, Vector3 position, Quaternion rotation, StringId64 customLook = 0);
	// spawn-entity: the plain spawner spawn (no position / look arguments).
	StringId64 SPAWN(StringId64 spawnerName);
	// send-event(event, entity[, boxed value]): deliver an engine event to an object.
	void SEND_EVENT(StringId64 event, StringId64 entity);
	void SEND_EVENT(StringId64 event, StringId64 entity, uint64_t boxedValue);
	void PRINT_ENTITY_INFO(StringId64 entity);
	bool KILL_ENTITY(StringId64 entity);
	float GET_HEALTH(StringId64 entity);
	void SET_HEALTH(StringId64 entity, float health);
	uint64_t ANIMATE(StringId64 entity, StringId64 animation, uint64_t allocArray);
	uint64_t REMOVE_WEAPON(StringId64 weapon);   // remove-player-weapon
	void SET_VISIBLE(StringId64 entity, bool visible);
	void SET_SCALE(StringId64 entity, float scale);
	void SET_COLLISION(StringId64 entity, bool collision);
	const char* GET_PROCESS_TYPE(StringId64 entity);
	void SET_UNSHOOTABLE(StringId64 entity, bool unshootable);
	bool DOES_EXIST(StringId64 entity);
	uint64_t IS_DEAD(StringId64 entity);   // character-is-dead?
	void ATTACH(StringId64 childEntity, StringId64 parentEntity, StringId64 attachPoint);
	// set-instance-flag-hero(instance, hero): the attached instance draws as the hero's.
	void SET_INSTANCE_FLAG_HERO(StringId64 instance, uint64_t hero);
	// apply-look-palette: argc preserved (the native sees the argument count).
	template <typename... Args>
	uint64_t APPLY_LOOK_PALETTE(Args... a) { return DC::Call<"apply-look-palette">(a...); }
}

namespace GAMEPLAY
{
	bool IS_ANY_ENEMY_NEARBY(uintptr_t locator, float radius);
}

namespace LEVEL
{
	// is-level-loaded? - the level's streamed package is loaded.
	uint64_t IS_LOADED(StringId64 level);
	// task-want-load-levels-fully-spawned? - the load task wants every level spawned.
	uint64_t WANT_FULLY_SPAWNED();
}

namespace NPC
{
	// npc-set-emotion <...> (argc preserved)
	template <typename... Args> uint64_t SET_EMOTION(Args... a) { return DC::Call<"npc-set-emotion">(a...); }
	const char* GET_FACTION_NAME(StringId64 npc);
	Faction GET_FACTION_ID(StringId64 npc);
	bool CAN_SEE(StringId64 npc, StringId64 target);
	void START_SEARCH(Faction faction);
	void SET_FACTION_ID(StringId64 npc, Faction faction);
	void HIGHLIGHT(StringId64 npc, float r, float g, float b, float a);
	bool IS_ALIVE(StringId64 npc);
	uint64_t CLEAR_LOOK_AT(StringId64 npc);   // npc-clear-look-at
	// npc-teleport-to(npc, boundFrame)
	uint64_t TELEPORT_TO(StringId64 npc, uint64_t boundFrame);
	// npc-destroy-weapon (argc preserved: callers pass one or two args)
	template <typename... Args> void DESTROY_WEAPON(Args... a) { DC::Call<"npc-destroy-weapon">(a...); }
	void GIVE_WEAPON(StringId64 npc, StringId64 weapon, int ammo = 999, int keep = 1); // npc-give-weapon
	// npc-set-script-mode(npc, mode, arg)
	uint64_t SET_SCRIPT_MODE(StringId64 npc, uint64_t mode, uint64_t arg);
}

namespace MELEE
{
	// character-in-melee-attack? - the body is in a melee attack
	uint64_t IN_ATTACK(StringId64 entity);
	// abort-melee-action: end the body's running melee action.
	uint64_t ABORT_ACTION(StringId64 entity);
	const char* GET_CURRENT_MELEE_ACTION_NAME(StringId64 entity);
	StringId64 GET_CURRENT_MELEE_ACTION(StringId64 entity);
	// start-melee-action(entity, target, move, ...) - the engine's own melee start.
	uint64_t START_ACTION(StringId64 entity, StringId64 target, StringId64 move,
	                      uint64_t a4 = 0, uint64_t a5 = 0, uint64_t a6 = 1,
	                      uint64_t a7 = 0, uint64_t a8 = 0);
}

namespace FEDRA
{
	bool IS_PLAYER_AT_MAIN_MENU();
	bool IS_PLAYER_AT_BASE();
	std::vector<StringId64> GET_ALL_NPCS();
	std::vector<StringId64> GET_ALL_ENEMIES();
	std::vector<StringId64> GET_ALL_BUDDIES();
	void SWAP_LOOK_ID(StringId64 lookId);
	void LOAD_LOOK_ASSETS(const std::string& lookName, bool isRootCall = true);
	void CHANGE_MODEL(const char* lookId); 	// NOTE: starlight-mod-menu level must be loaded in memory for CHANGE_MODEL to work
	// spawn-player at an explicit transform (the shared method CHANGE_MODEL uses).
	void SPAWN_PLAYER_AT(const char* lookId, Vector3 position, Quaternion rotation);
}

namespace SL
{
	void REQUEST_KEYBOARD_INPUT(std::function<void(const std::string&)> callback);
	void CLEAN_MEMORY();
}

namespace GUI2
{
	StringId64 SPAWN_WIDGET(StringId64 canvas, const char* widgetPath);
	// gui2-build-widget-path(instance, rel[, child[, leaf]]): the baked path
	// handle under an instance. Unused components stay 0 like the raw native.
	StringId64 BUILD_WIDGET_PATH(StringId64 instance, const char* rel,
	                             const char* child = nullptr, const char* leaf = nullptr);
	void SET_WIDGET_TEXT(StringId64 path, const char* text);
	void SET_WIDGET_IMAGE(StringId64 wPath, const char* imagePath);
	void SET_WIDGET_VISIBLE(StringId64 wPath, bool visible);
	void SET_WIDGET_ALPHA(StringId64 wPath, float alpha);
	bool WIDGET_EXISTS(StringId64 widget);
	// gui2-set-progress-bar-percent(widget, percent, z, flags)
	void SET_PROGRESS_BAR_PERCENT(StringId64 widget, float percent,
	                              float z = 0.0f, uint32_t flags = 12);
}

namespace WEAPON
{
	StringId64 DEFAULT_AMMO_ID(StringId64 weapon);   // weapon-get-default-ammo-id
	int GET_TOTAL_AMMO(StringId64 weapon);           // get-total-ammo
}

namespace ITEM
{
	// spawn-item-pickup is a typed-binding native (rec+0x10), so it goes
	// through DC::Call_V2; the plain Call path would crash on it.
	StringId64 SPAWN_PICKUP(StringId64 item, uint64_t location, uint64_t count,
	                       uint64_t a = 1, uint64_t b = 0);
	// The pickup queries stockpickup reads (ps50):
	uint64_t AMMO_PROCESS_FROM_WEAPON_PICKUP(StringId64 pickup);  // get-ammo-process-from-weapon-pickup
	uint64_t PICKUP_ITEM_ID(StringId64 pickup);                   // item-pickup-get-item-id
	uint64_t PICKUP_AMOUNT(StringId64 pickup);                    // item-pickup-get-amount
	uint64_t OPENABLE_SPAWNED_PICKUP(StringId64 container);       // get-openable-spawned-pickup
}

namespace INPUT_DEVICE
{
	bool IS_MNK_PRIMARY();   // is-mnk-primary-input-device?
}

namespace MENU2
{
	void PUSH_PAGE(MenuStack stack, const char* pagePath);
	StringId64 GET_PATH(const char* widget, const char* path);
	StringId64 GET_TOP_PAGE_IN_STACK(MenuStack stack);
	StringId64 GET_PATH_IN_CURRENT_PAGE(const char* path, MenuStack stack);
	bool IS_PAGE_ON_STACK(MenuStack stack, StringId64 page);
	void POP_PAGE(StringId64 stack, StringId64 page = 0);   // menu2-pop-page
	void DISABLE_PAUSE_MENU();                             // disable-pause-menu/f
}

namespace engine
{
	bool InitScript(HMODULE gameModule);
}
