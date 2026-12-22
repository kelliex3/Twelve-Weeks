// Native owner for build-191 CHOOSE YOUR SIDE (tools/ext/choose.c + side_tick in
// t2r-ext.c). The pure stage/focus/tween/intro curves live in choose-core.hpp;
// this file owns the widgets, input, RPC and file seams. The private PCM clips (choose_intro.pcm,
// choose_vox.pcm), the game's under-black mixer and the final render-camera track
// are not available to a native owner: those calls stay explicit inert seams,
// and the authored camera model is applied here to the five parallax widgets
// instead. No toggle sidecar is ever written; t2r-intro-seen.txt is a watched-
// through data stamp and is the only file this owner creates.

#include "choose.hpp"

#include <winsock2.h>
#include <windows.h>

#include "boot.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/config/locale.hpp"
#include "engine/input/menu-input.hpp"
#include "log.hpp"       // TO1_LOG must precede engine/script.hpp
#include "engine/script/script.hpp"
#include "engine/script/ui/widget.hpp"
#include "engine/core/config/window.hpp"
#include "net/base/net-account.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/online/daemon/daemon-rpc.hpp"
#include "net/social/clan/clanend.hpp"
#include "net/protocol/net-protocol.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

// Shared internals of the CHOOSE YOUR SIDE owner (definitions split across
// choose-data.cpp / choose-page.cpp / choose.cpp). One runtime state, one
// declaration per cross-file helper: no header-local anonymous namespace, so
// every TU sees the same objects.

namespace net::ui::choose {

    // ext g_side_closed_at: when the side page last closed (the clan-entry holds).
    inline uint64_t g_closedAt = 0;


    using namespace core;

    constexpr int  kReplyCap = 4096;
    constexpr int  kConnMs  = 2500;
    constexpr int  kIoMs   = 3500;
    constexpr int  kReplyMs = 4000;

    // choose.c: CHI_ART_MS (the layers / shade / UI stay hidden until the
    // tarp lifts, except on a skip).
    constexpr int64_t kIntroArtMs = 2500;

    // t2r-ext.c CH_OLD: the frames + figures kept for the opt-out look.
    const char* const kOld[] = {
        "glowW", "glowS", "sideTitle", "sideTitleLine", "sideDivider",
        "frameBgW", "frameW", "figW", "frameBgS", "frameS", "figS",
        "sideName", "sideDesc", "sideWarn", "sideHint", "sideHintPad",
        "sideSelectIcon", "sideSelectText"
    };
    const char* const K[2] = { "W", "S" };
    const char* const N[2] = { "wlf", "ser" };
    const char* const SIDE_NAME[3] = { "", "WLF", "SERAPHITES" };
    const char* const SIDE_DESC[3] = {
        "",
        "Soldiers who drove FEDRA out of Seattle and took the city for themselves. Disciplined, well armed and dug in around the stadium. They trust training, numbers and firepower, and burn out anyone who threatens their walls.",
        "Followers of the Prophet, living off the land on the islands around the city. They turned their backs on the old world and its machines. Patient, silent and deadly with a bow - they speak in whistles and strike from the trees."
    };
    const char* const INTRO_TEXT[4] = {
        "It's been 25 years since the Outbreak. In Seattle, the Washington Liberation Front and the Seraphites fight over territory, supplies, and lives to grow their size and influence. There is safety in numbers - each faction is trying to rebuild its population by finding supplies.",
        "",
        "Your clan is gone. The last of your survivors starved, sickened or walked away. The war goes on without them - choose a side and start again.",
        "Your clan survived twelve weeks. Others will tell stories about the camp you kept alive. Choose a side for the next fight."
    };
    const char kChWarn[]  = "Your faction choice lasts until your clan dies or survives long enough to win.";
    const char kRcNote[]  = "New look. Choose your side again - your clan keeps its progress.";
    const char kHintOver[] = "A / D OR CLICK A SIDE";
    const char kHintFocus[] = "A / D SWITCH   ESC BACK";
    const char kSeenFile[] = "t2r-intro-seen.txt";
bool ArtDisabled();

bool IntroDisabled();

const char* ArtTest();


    // chi_* state. The lore / end-tag PCM voices and the game's mixer duck
    // have no native producer; the visible part of the cinematic (lines,
    // beats, SKIP, UI fade, tarp, camera height) is driven here.
    struct Intro {
        bool   on = false, skippable = false, seen = false;
        bool   skipping = false, jumped = false, uiOn = false;
        bool   artOn = false, linesOff = false;
        uint64_t t0 = 0, skipAt = 0;
    };

    struct Runtime {
        Page  page;
        Art  art;
        Payoff payoff;
        Intro intro;
        bool  entered = false;
        bool  rc = false;

        bool  hSel = true, hBack = true, hLeft = true, hRight = true;
        bool  hPrev = true, hNext = true, rbHeld = false;
        int  hintArt = -1, hintOld = -1, hHov = -1;
        int  descTgt = -1, wasTg = -2, wasFocus = -2;
        uint64_t descTAt = 0;

        float  gl[2] = { 0.0f, 0.0f };
        uint64_t glAt = 0;
        uint64_t grainAt = 0;
        uint32_t grain = 91;
        uint64_t sideWaitUntil = 0;
    };
    inline Runtime g;

    // ---- widget helpers (ext ch_w / ch_a / ui_text / ui_image) ------------
uint64_t SidePage();

uint64_t SideRoot();

bool SidePageUpInternal();

uint64_t W(const char* rel);

void Vis(const char* rel, bool on);

void Alpha(const char* rel, float a);

    // ch_a: a completely invisible widget is 0.003, never 0.
void ChA(const char* rel, float a);

void Piv(const char* rel, float x, float y);

void Scale(const char* rel, float s);

void TextRaw(const char* rel, const char* s);

void Text(const char* rel, const char* en);

void Image(const char* rel, const char* path);

bool Over(const char* rel, bool arm);

void Sfx(const char* name);

void PadHint(const char* key, const char* pad, int& dev);


    // ---- the 0xE4 side send: exact ext bytes, expected 0xE1 reply ---------
bool SendSide(int side);


    // ---- side page static fill ------------------------------------------

    void ChiArt(bool on);
void SideImages();

void OldFocus(int f);


    // ch_show: reset CH / CHI / CHP and switch between the key art and the
    // 2013 frames + figures.
void ChShow(uint64_t now);


    // ---- intro cinematic ---------------------------------------------------
bool IntroSeen();

void SaveIntroSeen();

int64_t IntroElapsed(const Intro& i, uint64_t now);

void ChiArt(bool on);

void FillIntroLines();

void IntroBegin(uint64_t now, bool allowSkip);

void ChiSkip(uint64_t now);

void IntroTick(uint64_t now);


    // ---- the key-art tick (choose.c ch_tick) -------------------------------
void ChalkStart(int side);

void PayoffTick(uint64_t now);

void ApplyRamps(uint64_t now);

void DrawArt(uint64_t now, bool introActive);

void GlowTick(uint64_t now);


    // ---- page entry / leave ----------------------------------------------
void FillIntroCard(const net::clan::State& c);

void RcNote();

void EnterPage(const net::clan::State& c, uint64_t now);

void ClosePage(const char* why);

void ConfirmSelect(uint64_t now);

    bool ArtDisabled();
    bool IntroDisabled();
    const char* ArtTest();
    void ClosePage(const char* why);
    void EnterPage(const net::clan::State& c, uint64_t now);

} // namespace net::ui::choose
