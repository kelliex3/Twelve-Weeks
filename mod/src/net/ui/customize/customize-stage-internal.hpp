// Native owner for tools/ext/customize_stage.c (build 191). The pure layout,
// tuning, timing, camera, light and grave rules live in customize-stage-core.hpp;
// this file owns every engine effect: the fade + camera cut, composed NPC spawn
// and pose, photo-mode lights, the stage freecam and the compaction-time kill /
// reap.

#include "customize-stage.hpp"

#include "log.hpp"

#include "boot.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/armor-rig.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/input/menu-input.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/light-table.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/script/entity/transform.hpp"
#include "engine/core/config/window.hpp"
#include "net/ui/notice/notify.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "net/ui/customize/customize.hpp"
#include "sid/sid.hpp"

#include <safetyhook.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>


// Shared internals of the CUSTOMIZE stage owners (definitions split across
// customize-stage-light.cpp / -model.cpp / -grave.cpp / -freecam.cpp and the
// entry file). One runtime state, one declaration per cross-file helper.

namespace net::ui::customize::stage {


    using namespace core;



    struct Model {
        uint64_t proc = 0, id = 0;
        int fac = 0, sex = 0;
        uint8_t it[CZ_NCAT]{};
        char look[0x28] = "";
        uint64_t tSpawn = 0;
        bool passive = false;
        Vector3 pos;
            float yaw = 0.0f;
        char clip[48] = "";
        int clipTried = 0;
        uint64_t tPose = 0;
        float clipLen = 0.0f, blendNext = 0.0f;
        PoseOffset apo{};
        int slot = 0, unarmed = 0;
        uint64_t tFace = 0, tClean = 0, tEyes = 0;
        bool eyesOn = false;
    };

    struct Grave {
        uint64_t id = 0, proc = 0, tSpawn = 0, tPark = 0;
        Model m;
        Vector3 hp;
    };

    struct Freecam {
        bool allowed = false, on = false, look = false, l3r3 = false;
        uint64_t chk = 0, lastMs = 0;
        engine::menu_input::PadButtonBits pbLast{};
        Vector3 p;
            float yaw = 0.0f, pitch = 0.0f, fov = 40.0f;
        float gx = 0.0f, gz = 0.0f, ry1 = 0.0f;
            Vector3 ry0;
        uint64_t ray[3] = {0, 0, 0};
        int rayWait = 0;
        POINT anchor{};
    };

    struct Browser {
        int sel = 0;
        int idx[2] = {-1, -1};
        int nextra = 0;
        char extra[48][48] = {};
        char pick[2][48] = {};
    };

    struct State {
        bool active = false, off = false, camReady = false, lit = false;
        bool builtIn = false, yieldOff = false;
        uint64_t fileAt = 0, openAt = 0;
        uint64_t spawnMs = 0, killMs = 0, killFrame = 0, skipUntil = 0;
        uint64_t ignore = 0, plChk = 0;
        Vector3 pl0;
        bool plMoved = false;
        int front = 0, scene = 0;
        float camYawDeg = 0.0f;
        Spot lspot{};
        int lspotScene = 0;
        uint64_t swapT0 = 0;
        float userYaw = 0.0f;
        bool drag = false;
        float dragX = 0.0f;
        float zFov = 0.0f, zDp = 0.0f, zDy = 0.0f, zMy = 0.0f;
        uint64_t zMs = 0;
        int pvFoc[2] = {-1, -1};
        uint64_t pvAt[2] = {0, 0};
        int poseState = 0, poseLogged = 0;
        uint64_t poseAt = 0, poseT0 = 0, posePaksAt = 0;
        Tuning tuning{};
        LightSettings lights{};
        Layout ab[3]{}, abFile[3]{};
        core::Derived derived{};
        core::SwapFrame swap{};
        Model m[2], nx[2];
        Grave grave[kGraveN];
        uint64_t killQ[kKillQ] = {}, killAsked[kKillQ] = {};
        Freecam fc;
        Browser browser;
        int fcShield = 0;
    };
    inline State g;

    inline uintptr_t gModule = 0;
    inline bool gHookAttempted = false;
    inline uint64_t gCompactionFrame = 0;
    inline SafetyHookInline gCompactionHook;
    inline int gWatchCompact = -1, gWatchSkip = -1, gWatchReap = -1;

    // Mirrors ext's static "read this sidecar once" gates. These files are
    // always read-only from the native owner.
bool Sidecar(const char* name, int& cache);

const char* FacName(int fac);

bool Valid(uint64_t id);

bool Alive(const Model& m);

uint64_t Frame();

bool Edge(int vk);

void Notify(const char* text, float secs);

void Fade(float in, float hold, float out);


    // ---------------------------------------------------------- sidecars
template <class F>
    void EachLine(const char* text, F fn);

void MergeLayout(Layout& dst, const Layout& src);

void ReadFile(uint64_t now);

void LightLoad();

void LightSave();

void LightStep(int dir);

float LightPercent();

const char* CineStep();


    // ------------------------------------------------------ photo lights
uintptr_t ModuleBase();

engine::types::PhotoLightSlot* LightSlots();

bool LightGate(bool open);

void WriteSlot(engine::types::PhotoLightSlot& q, const LightSlot& s);

void LightsOff();

void Lights(int sc, const Vector3& cam, const Vector3& front, const Vector3& back);


    // --------------------------------------------------- kill / reap / hook
bool ReapDeadList();

void KillEntity(uint64_t id);

void KillDrainImpl();

void KillRequest(uint64_t id);

void __fastcall CompactionHook(void* pm);

void EnsureCompactionHook();


    // ---------------------------------------------------------- geometry
bool PlayerLoc(float out[3]);

bool SpotFor(int sc, Spot& out);

void Derive(int sc);


    // ----------------------------------------------------------- outfit
void WantItems(int fac, int sex, uint8_t* out, uint64_t now);

void SpawnAs(Model& m, int slot, int fac, const char* look,
                 const Vector3& pos, float yaw, uint64_t now);

void SpawnIt(Model& m, int slot, int fac, int sex, const uint8_t* it,
                 const Vector3& pos, float yaw, uint64_t now);

void Spawn(Model& m, int fac, const Vector3& pos, float yaw, uint64_t now);


    // -------------------------------------------------------------- pose
int SlotOf(const Model& m);

const char* SlotClip(const Model& m);

float ActorLoaded(const char* actor);

void PoseData(int sc, uint64_t now);

void PosePaks(uint64_t now);

void PosePick(Model& m);

void PosePlay(Model& m, const Vector3& pos, float yaw, float blend);

void Place(Model& m, const Vector3& pos, float yaw, uint64_t now);


    // ------------------------------------------------------- model care
void Unarm(Model& m, uint64_t now);

void FaceSet(Model& m, uint64_t now);

void Clean(Model& m, uint64_t now);

void Eyes(Model& m, const Vector3& cam, uint64_t now);

void Passive(Model& m, uint64_t now, const Vector3& cam);

void PlayerGuard(uint64_t now);

void PlayerGuardOff();


    // ------------------------------------------------ graveyard / pool
bool GraveRoom();

bool KillPending();

bool PoolTake(int fac, int sex, const uint8_t* it, Model& out);

void Retire(Model& m, uint64_t now);

void GraveTick(uint64_t now);


    // --------------------------------------------------------- freecam

    static const char* const kPoseClips[] = {
        "rogue-mode-rattler-factions", "rogue-mode-scar-archer", "rogue-mode-bosses--rattler-king",
        "npc-m-nw-mm-ambi-idle", "npc-m-nw-mm-uneasy-idle", "npc-m-nw-mm-aggr-idle",
        "npc-m-p-mm-aggr-idle", "npc-m-lg-mm-aggr-idle", "npc-m-lg-tilt-mm-aggr-idle",
        "npc-m-1hblade-mm-aggr-idle", "npc-m-1hblade-melee-idle", "npc-mm-ambi-buddy-idle",
        "npc-m-p-mm-injured-idle", "npc-m-nw-mm-panic-idle", "npc-m-p-crouch-idle",
        "npc-m-p-ambi-investigate-idle", "cap-npc-m-wait-arms-folded-loop",
        "cap-npc-m-wait-shoulder-lean-loop", "cap-npc-m-ambi-idle-shoulder-on-wall-loop",
        "cap-npc-m-stand-talking-fw-a-loop", "cap-npc-m-ambi-idle-lean-wall-loop",
        "cap-npc-m-wall-lean-back-loop", "cap-npc-m-share-booze-wait-a",
        "cap-npc-m-share-booze-wait-b", "cap-npc-m-lean-fw-wall-1m-loop",
        "cap-npc-m-explore-wait-lean-1m-loop", "cap-lead-npc-lean-rail-loop",
        "cap-lead-npc-lean-wall-loop", "cap-npc-m-ambi-lean-on-table-0-9m-loop",
        "cap-npc-m-sit-on-1m-idle", "npc-pap-nw-uneasy-idle-look-around-a",
        "npc-pap-nw-uneasy-idle-look-around-b", "npc-pap-nw-uneasy-idle-look-around-c",
        "npc-pap-nw-uneasy-idle-look-around-d", "npc-pap-nw-uneasy-idle-look-around-e",
        "npc-pap-nw-uneasy-idle-look-around-f", "npc-pap-nw-uneasy-idle-look-around-g",
        "npc-pap-nw-uneasy-idle-guard-door-lt-a", "npc-pap-nw-uneasy-idle-guard-door-rt-a",
        "npc-pap-nw-ambi-idle-look-around-small-a", "npc-pap-nw-ambi-idle-look-around-small-b",
        "npc-pap-nw-ambi-idle-look-around-small-c", "npc-pap-nw-ambi-idle-look-around-small-d",
        "npc-pap-nw-ambi-idle-look-around-small-e", "npc-pap-nw-ambi-idle-look-around-small-f",
        "efj-lounging-idle--male-a", "efj-lounging-idle--male-b",
        "efj-lounging-idle--female-a", "npc-standing-ambi-idle",
        "gen-market-seller-01-m", "gen-market-search-lean-down-m", "gen-market-search-02-m",
        "gen-market-search-03-m", "gen-market-search-08-m", "gen-market-search-09-m",
        "gen-market-search-05-f", "gen-market-vendor-01-f", "gen-market-group-01-buyer-m",
        "gen-market-group-03-buyer-m", "gen-market-group-04-buyer-m",
        "gen-market-group-05-buyer-m", "gen-market-group-10-buyer-m",
        "gen-market-group-11-buyer-m", "gen-market-group-01-vendor",
        "gen-market-group-05-vendor", "gen-market-group-07-vendor",
        "gen-market-group-10-vendor", "gen-market-group-01-buyer-f",
        "gen-market-group-03-buyer-f", "gen-market-group-04-buyer-f",
        "gen-market-group-11-buyer-f"};
const char* PoseName(int i);

void PoseExtra();

void AppendSaved(const char* text);

void PoseBrowse(engine::menu_input::PadButtonBits pressed, uint64_t now);

void SetFreecam(bool on, const Vector3& cam, float viewYawDeg, const char* why);

void SaveFreecamShot(int sc);

bool FreecamTick(int sc, const Vector3& cam, float viewYawDeg, float pose[6], uint64_t now);


    // ------------------------------------------------------------ stage
void Off(const char* why, bool fade, uint64_t now);

void ApplyZoom(float pose[6], const Vector3& front, const Vector3& cam,
                    uint64_t now);

void WriteCamera(const float pose[6]);

} // namespace net::ui::customize::stage
