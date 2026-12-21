#pragma once

// gearup13: the shared internal surface of the GEAR UP owner.

// Native owner for tools/ext/gearup13.c. Everything that is a pure rule (list
// positions, option construction / equality, LP and UTF-8 name rules) lives in
// the gearup13-core-*.hpp headers; this header holds the one shared runtime
// state and the declarations the gearup13-*.cpp owners split between them.
// Everything here has external linkage on purpose: a header-local anonymous
// namespace would give every owner its own copy of the state.

#include "gearup13.hpp"
#include "net/match/flow/match.hpp"
#include "gearup13-core.hpp"

#include "boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "gameplay/loadout/weapons.hpp"
#include "log.hpp"       // TO1_LOG must be visible before engine/script.hpp
#include "engine/script/script.hpp"
#include "engine/input/text-input.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/match/weapons/gunlimit.hpp"
#include "net/match/weapons/gunlimit-core.hpp"
#include "net/ui/denynote.hpp"
#include "net/ui/notify.hpp"
#include "net/ui/nrui.hpp"
#include "net/ui/postmatch-screens.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>


namespace net::ui::gearup13 {

using namespace core;
namespace nrcore = ::net::ui::nrui::core;
namespace glcore = ::net::gunlimit::core;

// ---------------------------------------------------------------------------
// 2013 skill data (tools/ext/skills.c). The table is data, not a rule: the
// spend / availability / encoding rules stay in gearup13-core.hpp.
// ---------------------------------------------------------------------------
struct SkillInfo {
    const char* name;
    const char* slug;
    uint8_t   nlv;
    uint8_t   cost[3];
    uint8_t   avail;
    const char* desc[3];
};

inline const SkillInfo kSkills[kSkillCount] = {
    {},
    { "PISTOL AUTO-ZOOM", "zoom", 2, {1, 2}, 3, {"Zoom in while aiming a 9mm, Revolver, Enforcer or Burst Pistol.", "Zoom in further while aiming a 9mm, Revolver, Enforcer or Burst Pistol."} },
    { "EXPLOSION EXPERT", "explosion", 2, {1, 3}, 3, {"The radius of your explosives is 20% bigger. The radius of your Molotovs is 10% bigger.", "The radius of your explosives is 40% bigger. The radius of your Molotovs is 20% bigger."} },
    { "REVIVER", "reviver", 3, {1, 3, 4}, 7, {"Revive fallen teammates 30% faster and with 20% more health.", "Revive fallen teammates 45% faster and with 25% more health. Get 25% more Parts from revives.", "Revive fallen teammates 55% faster and with 30% more health. Get 50% more Parts from revives."} },
    { "BRAWLER", "brawler", 2, {2, 3}, 3, {"Craft modded weapons in half the time and gain 10 health back with each melee hit.", "Craft modded weapons in half the time, they have an additional hit, and gain 10 health back with each melee hit."} },
    { "COVERT TRAINING", "covert", 3, {2, 4, 5}, 7, {"Start with a shiv when you spawn.", "You won't show up in the enemy's listen mode when crouch walking, and start with a shiv when you spawn.", "You can't be marked, won't show up in the enemy's listen mode when crouch walking, and start with a shiv when you spawn."} },
    { "SHARP EARS", "ears", 3, {1, 2, 3}, 7, {"The listen mode meter regenerates 15% faster and you can listen for 20% longer.", "The listen mode meter regenerates 30% faster and you can listen for 20% longer.", "Move quickly while in listen mode. The meter regenerates 35% faster and you can listen for 30% longer."} },
    { "STRATEGIST", "strategist", 3, {1, 4, 5}, 7, {"Know when you've been marked.", "Know when you've been marked and see nearby enemies on the radar.", "Know when you've been marked, see nearby enemies on the radar, and respawn on an ally several seconds early."} },
    { "HAWK-EYED", "hawk", 3, {2, 3, 4}, 7, {"Your marks last 3 seconds longer. Aim at an enemy and press |gen:flashlight| to mark.", "Your marks last 3 seconds longer and marked enemies glow.", "Your marks last 3 seconds longer, marked enemies glow, and enemies close to your target are marked too."} },
    { "CRAFTER", "crafter", 3, {2, 4, 6}, 7, {"Craft items 75% faster.", "Craft items 75% faster. Every 3 items you craft give you a gift box for an ally.", "Craft items 75% faster. Every 2 items you craft give you a gift box for an ally."} },
    { "FIRST-AID TRAINING", "firstaid", 3, {2, 4, 6}, 7, {"Use health kits 75% faster.", "Use health kits 75% faster. Hold E next to an injured teammate to heal them 10 health every second.", "Use health kits 75% faster. Hold E next to an injured teammate to heal them 20 health every second."} },
    { "SHARPSHOOTER", "sharpshooter", 3, {2, 4, 5}, 7, {"Scope sway is reduced by 25% and damage wobble by 20%.", "Scope sway is reduced by 37% and damage wobble by 35%. Get 15 health back for each headshot.", "Scope sway is reduced by 50% and damage wobble by 65%. Get 25 health back for each headshot."} },
    { "MARATHON RUNNER", "marathon", 2, {1, 3}, 3, {"Sprint for 15% longer and sprint regenerates 15% faster.", "Sprint for 30% longer and sprint regenerates 30% faster."} },
    { "COLLECTOR", "collector", 2, {3, 5}, 3, {"Increase the number of Parts you earn by 10%.", "Increase the number of Parts you earn by 20%. (Not Parts from healing teammates.)"} },
    { "EXECUTIONER", "executioner", 3, {1, 3, 4}, 7, {"Earn double the Parts for shiv kills.", "Earn 50% more Parts for special executions, double the Parts for shiv kills, and get 1 extra shiv use every time you craft a shiv.", "Earn double the Parts for special executions and shiv kills, and get 2 extra shiv uses every time you craft a shiv."} },
    { "DAMAGE MARKER", "damage-marker", 2, {2, 4}, 3, {"Any damage you deal marks the target.", "Earn double the Parts for marking, and any damage you deal marks the target."} },
    { "GUNSLINGER", "gunslinger", 2, {2, 4}, 3, {"Pistol ammo is increased by 50% at spawn.", "Pistol ammo is doubled at spawn."} },
    { "BOMB EXPERT", "bomb", 3, {2, 3, 5}, 7, {"Smoke bombs have a very short fuse.", "Placed bombs, thrown smoke bombs and bombs have an even shorter fuse.", "You are immune to the stun of your own smoke bombs. Placed bombs, smoke bombs and bombs have a very short fuse."} },
    { "SCAVENGER", "scavenger", 3, {2, 4, 5}, 7, {"Enemies drop 50% more ammo.", "Automatically pick up ammo and supplies from kills, and enemies drop double the ammo.", "Enemies sometimes drop a crafting item, automatically pick up ammo and supplies from kills, and enemies drop double the ammo."} },
    { "AWARENESS", "awareness", 2, {1, 3}, 3, {"Enemy nametags remain on screen for 5 seconds when you take damage.", "Enemy nametags appear at twice the normal distance and remain on screen for 10 seconds when you take damage."} },
    { "FORTITUDE", "fortitude", 2, {1, 3}, 3, {"Bleed out time is increased by 25%, you crawl a little faster while downed, and earn 25 Parts after healing more than half your health.", "Start with a health kit and carry up to 4. Bleed out time +50%, more downed health, much faster downed crawling, 50 Parts after healing more than half your health."} },
    { "AGILITY", "agility", 2, {2, 4}, 3, {"Crouch walk very quickly.", "You are nearly impossible to hear while moving. Walk, climb and crouch walk very quickly."} },
    { "LONE WOLF", "lone-wolf", 2, {2, 3}, 3, {"Away from your partners (or with them downed): Agility II, Sharpshooter II, and 30 bonus Parts when you down or execute a foe.", "Away from your partners (or with them downed): Agility II, Sharpshooter II, Sharp Ears III, and 60 bonus Parts when you down or execute a foe."} },
    { "SECOND CHANCE", "second-chance", 2, {1, 2}, 3, {"Receive a health kit when you have none and are below 50% health. Get 25% more ammo after dying twice without a down or execution (stacks twice).", "Receive a health kit when you have none and are below 50% health. Get 50% more ammo and 25% cheaper armor after dying twice without a down or execution (stacks twice)."} },
    { "JACK OF ALL TRADES", "jack", 2, {5, 10}, 3, {"Contains Brawler I, Covert Training I, Sharp Ears I, Strategist I and Crafter I (8 LP).", "Contains Explosion Expert I, Reviver I, Brawler I, Covert Training I, Sharp Ears I, Strategist I, Crafter I, First-Aid Training I, Scavenger I and Second Chance I (16 LP)."} },
    { "LUCKY BREAK", "lucky", 3, {2, 3, 4}, 7, {"Upon opening a supply box, receive 50% extra pistol ammo.", "Upon opening a supply box, receive 50% extra pistol ammo, 25% extra long gun ammo and at least 2 crafting ingredients.", "Upon opening a supply box, receive 50% extra pistol ammo, 25% extra long gun ammo and at least 3 crafting ingredients."} },
    { "LETHAL EFFICIENCY", "lethal", 2, {2, 3}, 3, {"Do a faster, low-to-the-ground neck-snap that replaces special executions.", "Do an even faster, low-to-the-ground neck-snap that replaces special executions."} },
    { "COUNTER FIGHTER", "counter", 2, {2, 3}, 3, {"Your counter attack after a dodge can be started 40% longer.", "Your counter attack after a dodge can be started 40% longer, also after a late dodge, and it is ready again sooner."} },
    { "IRON GRIP", "grip", 2, {2, 3}, 3, {"You have 50% more time to break out of a pin or a pull-out.", "You have 50% more time to break out of a pin or a pull-out. Once per life the first pin or pull-out on you is broken for you."} },
    { "BLADE DISCIPLINE", "blade", 2, {1, 3}, 3, {"Your hatchets and tomahawks last 1 hit longer.", "Your hatchets and tomahawks last 1 hit longer. You start with a hatchet when you spawn without a melee weapon."} },
    { "HEAVY HANDS", "heavy", 2, {2, 6}, 3, {"Enemies you down with fists or a blunt weapon bleed out 30% faster.", "Enemies you down with fists or a blunt weapon bleed out 30% faster. A blunt weapon finisher kills outright."} },
    { "STEADY STANCE", "steady", 2, {1, 2}, 3, {"You recover at once when your blow is parried: the parrier's head start is gone.", "You recover at once when your blow is parried. Contextual weapon takedowns do not wear your weapon."} },
    { "BOXER'S FOOTWORK", "footwork", 3, {2, 4, 6}, 7, {"Your dodge is ready again 10% sooner.", "Your dodge is ready again 15% sooner.", "Your dodge is ready again 20% sooner."} },
    // tools/ext/skills_bodyshield.h: the ext's T2R_BODYSHIELD picker row
    { "BODYSHIELD", "bodyshield", 3, {4, 6, 8}, 7,
        {"Press |gen:interact| behind or beside an enemy to grab them. Choke them out, or aim to hold them as a human shield. Break free: 2.5 s of mashing.",
         "Grab an enemy, choke them out or hold them as a human shield. Breaking free takes longer: 3 s of mashing.",
         "Grab an enemy, choke them out or hold them as a human shield. Breaking free takes even longer: 3.5 s of mashing."} },
};

inline SkillDef g_defs[kSkillCount];



// Do not call this SkillId: that shadows core::SkillId(value) and silently
// turns every skill decode into an enum cast.
enum SkillKey {
    SK_ZOOM = 1, SK_EXPLO, SK_REVIVER, SK_BRAWLER, SK_COVERT, SK_EARS, SK_STRAT,
    SK_HAWK, SK_CRAFTER, SK_FAT, SK_SHARP, SK_MARATHON, SK_COLLECTOR, SK_EXEC,
    SK_DMGMARK, SK_GUNSLINGER, SK_BOMB, SK_SCAV, SK_AWARE, SK_FORT, SK_AGILITY,
    SK_LONEWOLF, SK_SECOND, SK_JACK, SK_LUCKY, SK_LETHAL, SK_RIPOSTE, SK_GRIP,
    SK_BLADE, SK_HEAVY, SK_STEADY, SK_FOOTWORK, SK_BODYSHIELD,
};

inline constexpr uintptr_t kPreferredBase = 0x180000000ULL;
inline const char* const GU_EMPTY_ICON = "hud/weapon-cross/empty-slot.svg";
inline const char* const GU_NONE_ICON = "streaming/t2r/icons/blocked.png";

// ---------------------------------------------------------------------------
// Live weapon tables, with a static fallback. The ext read these tables for
// names, icons, LP and suppressed variants. Native reads are VirtualQuery
// checked; a game update that moves them just loses the extra rows.
// ---------------------------------------------------------------------------
struct RowInfo {
    const char* name = "";
    const char* icon = GU_EMPTY_ICON;
    const char* sid = "";
    const char* desc = "";
    int     lp  = 0;
    uint32_t  start = 0;
    uint32_t  buy = 0;
    uint32_t  ammoCost = 0;
    uint32_t  ammoAmount = 0;
    bool    live = false;
};

// ext VMA() addresses are relative to the winmm image, not the game exe (the
// ext lives in winmm and resolves its own module). This module is the winmm
// proxy, so use our own image base the same way the ext used its caller's.
// When this build has no such tables the readability checks fail closed and
// Row() falls back to the static weapon table.










// ---------------------------------------------------------------------------
// Saved custom loadouts, names and the fourth skill file.
// ---------------------------------------------------------------------------
struct Store {
    bool loaded = false, namesLoaded = false, skillsLoaded = false;
    Loadout custom[kCustomMax];
    uint64_t s4[kCustomMax] = {};
    char   names[kCustomMax][kNameBytes + 2] = {};
    int   n = kCustom;
    int   active = 0;
    // ext t2r-loadout.txt header: the table base counts the file was saved
    // with, and whether the El Diablo / Frontier rows were present. Kept as
    // read so a native rewrite does not make the ext remap another build's
    // suppressed or purchasable rows.
    uint32_t hdrBase[2] = {};
    int   hdrDiablo = 0, hdrFrontier = 0;
};
inline Store g_store;


struct ClassDef {
    const char* name;
    const char* desc;
    const char* w[3];
    Loadout   lo;
    uint64_t  s4;
};
inline const ClassDef kClasses[kClassCount] = {
    { "COMMANDO", "Front line fighter. Chews through enemies at close range with a full-auto rifle, a shorty and a pump shotgun, revives fast and bleeds out slower.",
     { "rifle-mpx5", "shotgun-shorty", "shotgun-remington-pump" },
     { {0, 0, 0}, {SkillValue(SK_MARATHON, 1), SkillValue(SK_REVIVER, 2), SkillValue(SK_AWARE, 1)} }, SkillValue(SK_FORT, 1) },
    { "MARKSMAN", "Picks targets from afar. A hunting rifle, a Military Sniper in the back pocket, a steady aim, sharp ears and an eye for marking.",
     { "rifle-remington-bolt", "pistol-revolver-taurus", "rifle-milsniper" },
     { {0, 0, 0}, {SkillValue(SK_SHARP, 2), SkillValue(SK_HAWK, 1), SkillValue(SK_STRAT, 1)} }, SkillValue(SK_EARS, 1) },
    { "SHADOW", "Moves unheard and kills silently. A bow and a crossbow, a 9mm and a shiv, invisible to listen mode while crouched.",
     { "bow-ellie", "pistol-beretta", "crossbow" },
     { {0, 0, 0}, {SkillValue(SK_COVERT, 2), SkillValue(SK_EARS, 1), SkillValue(SK_AGILITY, 1)} }, 0 },
    { "SUPPORT", "Keeps the group alive. A semi-auto rifle for cover fire, a double barrel for trouble, fast health kits, quick revives and quick crafting.",
     { "rifle-m14-semi", "pistol-beretta", "shotgun-baserri-over-under" },
     { {0, 0, 0}, {SkillValue(SK_REVIVER, 2), SkillValue(SK_FAT, 2), SkillValue(SK_CRAFTER, 1)} }, SkillValue(SK_SECOND, 1) },
    { "RECON", "Scouts ahead and calls the targets. A lever-action rifle, an Enforcer and a silenced Specter, marks that last, radar and a fast step.",
     { "rifle-frontier", "pistol-cz75-enforcer", "rifle-galil" },
     { {0, 0, 0}, {SkillValue(SK_HAWK, 1), SkillValue(SK_STRAT, 2), SkillValue(SK_MARATHON, 1)} }, 0 },
    { "BARRAGE", "Wins with firepower and bombs. A Variable Rifle, a Shorty and an Assault Rifle, with bigger blasts, bombs that go off sooner and faster crafting.",
     { "rifle-vepr", "shotgun-shorty", "rifle-assault-firefly-ellie-player" },
     { {0, 0, 0}, {SkillValue(SK_BOMB, 2), SkillValue(SK_EXPLO, 1), SkillValue(SK_CRAFTER, 1)} }, SkillValue(SK_FORT, 1) },
    { "SALVO", "Volleys of fire. A Burst Rifle and a Burst Pistol with a scoped El Diablo for the pick-off, a steady aim and plenty of pistol ammo.",
     { "rifle-burst", "pistol-glock", "pistol-el-diablo" },
     { {0, 0, 0}, {SkillValue(SK_GUNSLINGER, 2), SkillValue(SK_SHARP, 1), SkillValue(SK_FORT, 1)} }, 0 },
    { "SUPPRESSION", "Silenced firepower. A suppressed Full-Auto Rifle and a suppressed 9mm: shoot without lighting up the enemy radar, hidden from listen mode while crouched.",
     { "rifle-mpx5-supp", "pistol-beretta-supp", nullptr },
     { {0, 0, 0}, {SkillValue(SK_COVERT, 2), SkillValue(SK_AGILITY, 1), SkillValue(SK_EARS, 1)} }, SkillValue(SK_STRAT, 1) },
};

inline Loadout g_classResolved[kClassCount];
inline bool  g_classBuilt = false;


inline uint64_t g_s4Current = 0;   // the fourth skill is kept outside winmm's lobby object
inline int   g_level[kSkillCount] = {};






// gu_list_lo: while the player edits the active custom, the list preview shows
// the live lobby loadout (g_lo[] catches up twice a second in the ext).

// A mid-match change must not touch the current life: the snapshot is restored
// every frame until the spawn consumes the pending pick (the ext's lo_snap_*).
struct Snapshot { bool ok = false; uint8_t w[12] = {}, k[24] = {}; uint64_t mask = 0; };
inline Snapshot g_snap;
inline int g_pending = 0;  // loadout index + 1, 0 = none


// ---------------------------------------------------------------------------
// Page state. One page, two views (the ext's G.view 0 = list, 1 = edit).
// ---------------------------------------------------------------------------
struct State {
    bool up = false, nativePushed = false, widgets = false, dirty = true, closing = false;
    int view = 0, col = 0, lst = 0, slot = GS_LARGE, opt = 0, off = 0;
    int coff = 0, cloff = 0, wcol = 0, backFrame = 0;
    int pv = -1, pvWant = 0, pvIgn = -1, pvLastHov = -1, pvLastLst = -1, pvLastWant = -1;
    int pvPhase = 0;
    float pvAlpha = 1.0f;
    uint64_t repushUntil = 0, closeAt = 0, enterMs = 0, viewT0 = 0, pageT0 = 0;
    uint64_t pvChg = 0, pvT0 = 0;
    bool hSel = true, hUp = true, hDown = true, hLeft = true, hRight = true;
    bool hBack = true, hAct = true, hEsc = true, hR = true, hNext = true, hE = true;
    uint64_t nUp = ~0ULL, nDown = ~0ULL, nPadUp = ~0ULL, nPadDown = ~0ULL;
    int hovLst = -1, hovSlot = -1, hovOpt = -1, hovLvl = -1, hovTg = -1;
    int promptAct = -1, clickFrame = -10000;
    bool nameOn = false, nameOwner = false;
    int nameMode = 0, nameSlot = -1;
    NameEdit ne;
};
inline State g;

inline Option g_opts[kMaxOptions];
inline int   g_nopt = 0;
inline int   g_inSlot[4] = { 0, 0, 0, 0 };
inline int   g_promptAct[8] = {};
inline int   g_promptN = 0;
inline uint64_t g_lastDeny = 0;
inline float  g_pageFade = 0.0f;

struct Fader { uint64_t key = 0; uint64_t seen = 0; float v = 0.0f; uint64_t last = 0; };
inline std::vector<Fader> g_faders;
inline std::vector<std::string> g_faderPaths;


// ---------------------------------------------------------------------------
// loadjson.c: the launcher's two loadout files. This owner runs whenever the
// ext is absent, even if t2r-no-gearup13.txt turned the GEAR UP page off;
// only the loaded ext suppresses it. All rules (file shape, rev supersession,
// weapon / skill picks, gate, stamp) live in gearup13-core.hpp.
// ---------------------------------------------------------------------------
inline constexpr char kLjGameFile[]   = "t2r-loadout.json";
inline constexpr char kLjLauncherFile[] = "t2r-loadout-launcher.json";

inline bool  g_ljLoaded = false;
inline int64_t g_ljApplied = 0;
inline uint64_t g_ljTickAt = 0;
inline bool  g_ljFirst = true;
inline LauncherStamp g_ljSeen;
inline std::string g_ljLast;
inline volatile LONG g_ljWrBusy = 0;



// Whole file (<= cap-1 bytes) -> NUL-terminated buf. The read goes through the
// exe-side path but bypasses its presence cache: the launcher may have just
// replaced the file, and a cached "absent" would silently drop a real edit.


// loadjson.c lj_user_edit: an edit made here makes any not-yet-applied launcher
// file older than the game. Its rev counts as applied so it cannot overwrite
// the newer in-game edit; the next export publishes that rev to the launcher.

struct LjWrite {
    char  path[MAX_PATH];
    char  tmp[MAX_PATH + 8];
    char* txt;
    size_t len;
    int  cls, idx;
};



// Resolve a launcher id against the live table (with the static fallback) and
// keep the old row for an unknown id. The Launcher itself is never for sale.




// One option row as the list draws it (the ext's GuRow view).
struct OptView {
    char  name[160] = {};
    char  icon[160] = {};
    char  cost[64] = {};
    char  desc[512] = {};
    bool  eq = false, dim = false, locked = false, haveVariant = false;
    int  variant = 0;
    uint32_t rowNow = 0;
};

// ---- shared internals (definitions split across the gearup13-*.cpp files) ----
    DWORD WINAPI LjWriteWorker(LPVOID u);
    Loadout Current() noexcept;
    OptView ViewOption(const Option& o, const Loadout& cur);
    OptionSources Sources(int slot) noexcept;
    RowInfo Row(int ws, uint32_t row) noexcept;
    bool HasRow(int ws, uint32_t row) noexcept;
    bool Hover(const char* rel);
    bool IsStockLoadoutPage(uint64_t top) noexcept;
    bool LauncherOn() noexcept;
    bool LjImport();
    bool LjRead(const char* name, char* buf, size_t cap, size_t& out) noexcept;
    bool NativeOn() noexcept;
    bool OnStack() noexcept;
    bool SetName(int slot, const char* name, const char* why);
    bool SkillUnlocked(int id, int lv) noexcept;
    bool TableCounts(uint32_t out[3]) noexcept;
    bool ValidLoadout(const Loadout& l) noexcept;
    bool WriteLobby(const Loadout& l, bool forced) noexcept;
    const Loadout& ListLoadout(int idx, Loadout& tmp, uint64_t& s4);
    const Loadout& SavedLoadout(int idx, uint64_t& s4);
    const char* LoadoutNameText(int idx, char* out, size_t cap);
    const char* SafeStr(const void* p) noexcept;
    const char* SkillDescription(int id, int lv) noexcept;
    const char* SkillIcon(int id) noexcept;
    gameplay::weapons::Slot StaticSlot(int ws) noexcept;
    int ClampedLp(int v) noexcept;
    int Count(int ws) noexcept;
    int FindRowSid(int ws, const char* sid) noexcept;
    int FindRowSidLoose(int ws, const char* sid) noexcept;
    int LjRow(int ws, const LauncherWeaponPick& pick) noexcept;
    int LoadoutCost(const Loadout& l) noexcept;
    int OtherSkillSlot(int id, int slot) noexcept;
    int SkillCost(int id, int lv) noexcept;
    int StaticCount(int ws) noexcept;
    int SuppRow(int ws, int row) noexcept;
    int64_t LjNowMs() noexcept;
    size_t RowStride(int ws) noexcept;
    uint64_t Frame() noexcept;
    uint64_t PageId() noexcept;
    uint64_t StockId(const char* page) noexcept;
    uint64_t W(const char* rel) noexcept;
    uintptr_t TableVa(int ws) noexcept;
    uintptr_t Va(uintptr_t vma) noexcept;
    uintptr_t VmBase() noexcept;
    void Alpha(const char* rel, float a);
    void BackInput();
    void Bar(const char* rel, float x0, float x1, float y, float frac);
    void ClosePage(bool fromList);
    void Commit();
    void DefaultCustom(Loadout& l) noexcept;
    void DefaultLevels();
    void DenyLp(const char* name, int cost, int left);
    void DenyNote(const char* msg);
    void Desc(const char* rel, const char* text, float box, float pt, float avail);
    void DrawDetails(uint64_t now);
    void DrawEdit(uint64_t now);
    void DrawFades(uint64_t now);
    void DrawList(uint64_t now);
    void DrawNameBox(uint64_t now);
    void DrawOptions(uint64_t now);
    void DrawSlots(uint64_t now);
    void EditInput(uint64_t now, bool click);
    void EnterPage();
    void EnterSlot(int s);
    void Equip(const Option& o);
    void FadePath(const char* path, bool on, uint64_t now);
    void FadeTick(uint64_t now);
    void Fit(const char* rel, const char* text, float box, float pt, bool grey = false );
    void FitGrey(const char* rel, const char* text, float box, float pt);
    void GotoEdit();
    void GotoList();
    void Img(const char* rel, const char* path);
    void InitDefs();
    void LeavePage();
    void ListInput(uint64_t now, bool click);
    void LjExport(bool force);
    void LjStateLoad();
    void LjTick(uint64_t now);
    void NameBegin(int mode, int slot, const char* def);
    void NameCreate();
    void NameDecodeTo(const char* text, NameEdit& e);
    void NameEnd(bool save, const char* why);
    void NameTick(uint64_t now, bool click);
    void NamesLoad();
    void NamesSave();
    void PageFade(uint64_t now);
    void PopPage();
    void PreviewLeaves(float a);
    void PreviewReset();
    void PreviewTick(uint64_t now);
    void PromptsEdit();
    void PromptsList();
    void PromptsName();
    void PushPage();
    void RebuildOptions();
    void ResetLevelsFor(int slot);
    void ResetLoadout();
    void ResolveClasses();
    void ScanHovers();
    void SelectLoadout(int idx, bool edit);
    void SetLoState(postmatch::LoState s);
    void SetVariant(int variant);
    void Sfx(const char* name);
    void SkillsLoad();
    void SkillsSave();
    void SnapTake();
    void SnapTick();
    void StoreLoad();
    void StoreSave();
    void StripTags(const char* in, char* out, size_t cap) noexcept;
    void Txt(const char* rel, const char* text);
    void UserEdit();
    void ViewSlide(uint64_t now);
    void Vis(const char* rel, bool on);

}
