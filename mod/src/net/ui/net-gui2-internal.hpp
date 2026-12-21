#include "net-gui2.hpp"
#include "net/match/flow/match.hpp"
#include "net-matchmaking.hpp"
#include "net/audio/vox/net-vox.hpp"
#include "net-account.hpp"
#include "net-connect.hpp"
#include "net-config.hpp"
#include "menu/net-menu.hpp"
#include "net-replication.hpp"
#include "net/online/session/net-session.hpp"
#include "net-hooks.hpp"
#include "net/match/player/net-player.hpp"
#include "net-debug.hpp"
#include "engine/core/time/framecap.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/core/config/window.hpp"
#include <windows.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <unordered_map>

#include "gameplay/perks/perk-registry.hpp"
#include "gameplay/loadout/weapons.hpp"
#include "gameplay/loadout/loadout.hpp"
#include "gameplay/loadout/purchase.hpp"
#include "net/social/friends/friends13.hpp"
#include "net/ui/postmatch-screens.hpp"
#include "net/ui/gearup13.hpp"
#include "net/ui/notify.hpp"
#include "net/online/daemon/steam-status.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/social/clan/clan-page-core.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/ui/customize.hpp"
#include "net/ui/lbnr-core.hpp"

#define TO1_HUD(name) SID("canvas.hudRoot.hudMenuStack.to1/" name)

// Shared internals of the net GUI owners (definitions split across the
// net-gui2-*.cpp files). The global-scope helpers that used to live in
// net-gui2.cpp's anonymous namespace are kept here with external linkage so
// every owner sees the same state.

namespace net::gui2::detail {


net::match::Match& TheMatch();

using net::match::Phase;
Phase CurPhase();

void  SetPhase(Phase p);

StringId64 node(const char* rel);

StringId64 cnode(const char* rel);

StringId64 nodef(const char* fmt, int i);

StringId64 focused();


constexpr uint64_t kMouseLeft = 2;

constexpr float kFrontEndFps = 60.0f;
bool mouseEdge();

bool hovered(StringId64 widgetPath);

bool pressed(StringId64 cmd);

bool selectTarget(StringId64 widgetPath);

void       sound(StringId64 sfx);

void       setVis(StringId64 w, bool on);

void       setTxt(StringId64 w, const char* t);

void       setImg(StringId64 w, const char* p);

void       setPct(StringId64 w, float pct);



constexpr int kMapRows = 8;
constexpr int kPickerRows = 8;
constexpr int kSkillRows = 10;   // Skill0..Skill9 exist on the picker page
const char* const kSkillSlots[] = { "SkillOne", "SkillTwo", "SkillThree" };
const int kSkillSlotCount = int(sizeof(kSkillSlots) / sizeof(kSkillSlots[0]));

inline int g_editSkillSlot = -1;   // which slot picker-skill is editing
inline bool s_gearWasOpen = false;  // ext g_loState: previous frame's GEAR UP page edge
StringId64 skillSlotNode(int i, const char* leaf = nullptr);

void setLpTotal();

void fillSkillDetail(const gameplay::Perk* p);

void refreshSkillRows();

void skillPicker(bool entered);


inline int        g_map = 0;
inline StringId64 g_lastPage = StringId64(0);

constexpr StringId64 kDsReticleMode = SID("to1-reticle-mode");
constexpr StringId64 kReticleOptionCiphers[] = {
    SID("TO1_RETICLE_MOVING"), SID("TO1_RETICLE_MARKER"), SID("TO1_RETICLE_GREY"), SID("TO1_RETICLE_NONE") };
constexpr int kReticleModeCount = int(sizeof(kReticleOptionCiphers) / sizeof(kReticleOptionCiphers[0]));
inline int g_reticleValue = 1; // default marker widget (was winmm_patches.py: reticle-marker-default)

constexpr StringId64 kDsMenuFpsCap = SID("to1-menu-fps-cap");
constexpr StringId64 kOnOffCiphers[] = { SID("MENU_OFF"), SID("MENU_ON") };
constexpr int kOnOffCount = int(sizeof(kOnOffCiphers) / sizeof(kOnOffCiphers[0]));
inline int g_menuFpsCapValue = 1; // default on

constexpr StringId64 kDsRadarMode = SID("to1-radar-mode");
constexpr StringId64 kRadarModeCiphers[] = { SID("TO1_RADAR_SQUARE"), SID("TO1_RADAR_CIRCLE") };
constexpr int kRadarModeCount = int(sizeof(kRadarModeCiphers) / sizeof(kRadarModeCiphers[0]));
inline int g_radarValue = 0; // default square

inline SafetyHookInline g_hkDsGetItemData;
inline SafetyHookInline g_hkDsGetRange;
inline SafetyHookInline g_hkDsGetValuePtr;
uint64_t DsSid(void* ds);

const StringId64* DsOptions(void* ds, int& countOut);

void* __fastcall hk_DsGetItemData(void* ds, int index, void* widget);

void __fastcall hk_DsGetRange(void* ds, int* minOut, int* maxOut, int* defOut);

int* __fastcall hk_DsGetValuePtr(void* ds);

void EnsureReticleDataSource();

const char* Username();


// ext lbnr.c: frame placement, BACK click and our own row. The table itself
// is filled below from the native matchmaking entries, and generation-based
// widget invalidation is replaced by the native page-enter edge.
struct LbUi {
    bool     placed = false;
    uint64_t resolveAt = 0, ownAt = 0;
};
inline LbUi g_lb;
void LbnrTick(bool entered, uint64_t now);


inline const char* g_teamSymbol = "hud/interactions/marker-scars.png";
const int   kLobbyRows  = 8;
const int   kLobbySlots = kLobbyRows; // was winmm_patches.py: lobby8-* (6 patches)
inline bool        g_searching = false;
enum class Lobby { Idle, Found, MapShown, Countdown };
inline Lobby       g_lobby = Lobby::Idle;
inline int         g_lastTickCd = 0;
inline bool        g_connecting = false;
inline bool        g_connectDone = false;
inline uint64_t    g_assetWaitMs = 0;
const uint64_t kAssetSettleMs = 500;
const uint64_t kMatchConnectGraceMs = 30000;
void fillLobby(const char* fill, bool spin, const net::matchmaking::MatchInfo* m);

void resetLobbyHold();

void showMatchMap();

void abortToMenu();


// backpack (in match purchases)
// Row 0 buys primary ammo, row 1 secondary ammo. Row 2 buys the slotted purchasable, then becomes an ammo row for it.
constexpr int kBackpackRows = 3;
constexpr gameplay::weapons::Slot kBackpackSlot[kBackpackRows] = {
    gameplay::weapons::Slot::Primary,
    gameplay::weapons::Slot::Secondary,
    gameplay::weapons::Slot::Purchasable,
};
bool backpackRowBuysWeapon(gameplay::weapons::Slot s);

int backpackRowSlots(gameplay::weapons::Slot* out);

void refreshBackpackRows();

void fillBackpackDesc(int row);

void backpackMenu(bool entered);

void picker(gameplay::weapons::Slot slot, bool entered);

void loadoutPage();

void loadoutMenu(bool entered);

void creditsPage(bool entered);

int openPatchnotesInBrowser();

void mainMenu(bool entered);

void mapSelect(bool entered);

void connectingPage(bool entered);

void lockToMenu();

bool ScoreboardIsTop();


// ext t2r-ext.c feature_match_loadout: CHANGE LOADOUT is opened from the
// in-match pause menu's menuList.changeLoadout button, or from F1 (which
// opens the pause menu first). The list sits above it with the pause items
// hidden, so the radar / HUD stay out of its way.
const char* const kPauseItems[] = {
    "anim-group.title", "anim-group.menuList", "anim-group.scoreBanner",
    "anim-group.pauseTimer", "anim-group.pauseMission", "anim-group.cardBlur",
    "anim-group.cardBg", "anim-group.cardLineTop", "anim-group.cardLineBottom",
    "anim-group.scoreboard", "anim-group.footerLine", "anim-group.buttonLegend",
    "anim-group.pzScore", "anim-group.pzRules", "anim-group.pzLight",
    "anim-group.pzFoot", "anim-group.pzClockLabel", "anim-group.pzChat",
    "anim-group.pzPBadge",
};
inline bool s_pauseItemsHidden = false;
void pauseItemsVisible(bool on);

void updatePauseMenu();

} // namespace net::gui2::detail

namespace net::gui2 {

    inline StringId64 w_scoreBanner = 0;
    inline StringId64 w_deathBanner = 0;
    inline StringId64 w_currencyHUD = 0;
    inline StringId64 w_waiting = 0;   // "WAITING FOR PLAYERS"

    inline bool s_deathBannerWanted = false;
    inline bool s_deathBannerSuppressed = false;   // native death screen is up
    inline bool s_hudHiddenForPause = false;
    inline bool s_nativeHudCovered = false;

    using net::match::kStartLives;
    using net::match::EndSeq;

    constexpr uint64_t kScoreboardHoldMs = 10000;








    using net::match::PlayerStats;



    using net::match::kMatchSeconds;














    void SetDeathBannerWeaponIcon(const char* weaponName);








    struct DeathBannerIconLeaf { const char* weapon; const char* leaf; };
    constexpr DeathBannerIconLeaf kDeathBannerIconLeaves[] = {
        { "bow-ellie",                  "w_bow"     },
        { "crossbow",                   "w_xbow"    },
        { "flamethrower",               "w_flame"   },
        { "pistol-beretta",             "w_beretta" },
        { "pistol-glock",               "w_glock"   },
        { "pistol-revolver-taurus",     "w_taurus"  },
        { "pistol-xcaliber",            "w_xcal"    },
        { "rifle-assault-firefly",      "w_firefly" },
        { "rifle-galil",                "w_galil"   },
        { "rifle-mpx5",                 "w_mpx5"    },
        { "rifle-remington-bolt",       "w_rembolt" },
        { "rifle-vepr",                 "w_vepr"    },
        { "shotgun-baserri-over-under", "w_baserri" },
        { "shotgun-remington-pump",     "w_rempump" },
    };







    constexpr int kScoreboardRows = 4;

    // Read-only mirror of the scoreboard names this module writes (ext's
    // g_rkb_sbw / g_rkb_sbn note). The rim owner reads it instead of installing
    // a second settext hook: engine::widget's single observer cannot see these
    // DC-driven writes. Slot = team * 4 + row, matching team%d_row%d_nmRim%d.
    inline char s_scoreName[8][48]{};


    constexpr const char* kMnkInputSvg = "pc/menu/keyboard-mouse.svg";
    constexpr const char* kPadInputSvg = "pc/hud/view-controls/dualsense-tab.svg";








    constexpr uint32_t kHud2RootGetRva = 0x1F21500;
    constexpr uint32_t kHud2RootGetHealthAndAmmoRva = 0xF79F90;
    constexpr uintptr_t kGui2WidgetSetVisibleVtblOffset = 744;






    // ---------------------------------------------------------------- Esc/Start end-scoreboard peek (ported from tools/ext/escscore.c)
    // During the end scoreboard, Esc or pad Start/Options toggles the scoreboard
    // anim-group visibility so the player can peek at the world behind it. The end
    // clock keeps running. Off: t2r-no-end-peek.txt.
        inline bool g_endPeek = false;
        inline bool g_endPeekWas = false;
        inline uint64_t g_endPeekProbeAt = 0;
        inline int g_endPeekProbeIdx = 0;
        inline const char* g_endPeekPadCmd = nullptr;




        struct EndPeekXInputState {
            DWORD dwPacketNumber;
            WORD  wButtons;
            BYTE  bLeftTrigger;
            BYTE  bRightTrigger;
            SHORT sThumbLX;
            SHORT sThumbLY;
            SHORT sThumbRX;
            SHORT sThumbRY;
        };














    inline bool g_menuMusicPlaying = false;

    constexpr StringId64 kMenuMusicPlaylist = SID("*music-playlist-t2r-credits-in-menu*");
    const uint64_t kMenuMusicRefireGraceMs = 2000;
    inline uint64_t g_menuMusicFiredMs = 0;

    bool EndPeekEdge();
    bool EndPeekOff();
    bool EndPeekPadState(WORD* buttons, BYTE* lt, BYTE* rt, SHORT* lx, SHORT* ly);
    bool UpdateMatchEnd();
    bool NativeHudCovered();
    const PlayerStats& StatsFor(int slot);
    int MyTeamIdx();
    uintptr_t CurrencyHudPath(const char* leaf);
    uintptr_t DeathBannerPath(const char* leaf);
    uintptr_t ScoreBannerPath(const char* leaf);
    void FillScoreboardTeam(int displayTeam, int realTeam);
    void RefreshCurrencyHUD();
    void RefreshEmbeddedScoreBanner();
    void RefreshResultText();
    void RefreshScoreBanner();
    void RefreshScoreboard();
    void ReleaseNativeHudCover();
    void SetDeathBannerWeaponIcon(const char* weaponName);
    void SetNativeHealthAmmoVisible(bool visible);
    void sbSet(int team, int row, const char* field, const char* text);
    void sbSetImg(int team, int row, const char* field, const char* path);
    void sbSetVis(int team, int row, const char* field, bool vis);
    void EndPeekReset(bool showScoreboard);
    void EndPeekSetScoreboard(bool show);
    void HideAllWidgets();
    void UpdateEndPeek();
    void UpdateHudPauseVisibility();
    void UpdateMenuMusic(bool want);
    void UpdateNativeHudCover();

} // namespace net::gui2
