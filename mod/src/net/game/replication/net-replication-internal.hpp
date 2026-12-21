#include <span>

#include "log.hpp"      // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-replication.hpp"
#include "net-replication-events.hpp"
#include "net/match/player/net-player.hpp"
#include "anim.hpp"
#include "net-engine.hpp"
#include "net/online/session/net-session.hpp"
#include "net-hooks.hpp"
#include "net-patches.hpp"
#include "kill-feed.hpp"
#include "net/ui/killfeed/kill-feed-icons.hpp"
#include "net/ui/hud/dodge-bar.hpp"
#include "net/ui/prompt/prompt-anim.hpp"
#include "net/ui/prompt/prompt-producer.hpp"
#include "net/ui/hud/radar-box.hpp"
#include "net/ui/lobby/sbteam.hpp"
#include "net/ui/settext/settext-hook.hpp"
#include "net/ui/kick/kick-note.hpp"
#include "net/ui/launch/launch-notice.hpp"
#include "menu/loadseq.hpp"
#include "menu/sendoff.hpp"
#include "menu/titlebg.hpp"
#include "net-gui2.hpp"
#include "scopeglint.hpp"
#include "notify.hpp"
#include "net/protocol/glass.hpp"
#include "net/game/session/peertrust.hpp"
#include "engine/core/weapon-def.hpp"
#include "net/match/weapons/gunlimit.hpp"
#include "net/match/downed/helpcall.hpp"
#include "net/match/modes/interrogation/interrogation.hpp"
#include "net/match/modes/interrogation/interrogation-hud.hpp"
#include "net/match/modes/interrogation/intwarp.hpp"
#include "net/online/daemon/report/report.hpp"
#include "net/match/flow/afk.hpp"
#include "net-direct.hpp"
#include "net/online/daemon/jip-report.hpp"
#include "net/online/daemon/requeue.hpp"
#include "net/match/flow/kick-state.hpp"
#include "net/match/flow/dedicated.hpp"
#include "net/audio/vox/voice.hpp"
#include "net/audio/world/voipspike.hpp"
#include "net/protocol/features/melee-bridge.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
#include "net/match/items/gift.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/input/text-input.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/perks/bodyshield.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "gameplay/melee/camera/melee-camcont.hpp"
#include "gameplay/melee/drop/melee-drop.hpp"
#include "gameplay/melee/duel/melee-beat.hpp"
#include "gameplay/melee/drop/melee-autodraw.hpp"
#include "gameplay/melee/hit/melee-hitfx.hpp"
#include "gameplay/melee/env/melee-pace.hpp"
#include "gameplay/melee/env/melee-stagger.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-stance.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/hit/melee-feel.hpp"
#include "gameplay/melee/env/melee-npcwind.hpp"
#include "gameplay/melee/dodge/melee-qte.hpp"
#include "gameplay/melee/take/melee-seq.hpp"
#include "gameplay/melee/camera/melee-spcam.hpp"
#include "gameplay/melee/env/meleeenv.hpp"
#include "gameplay/melee/camera/meleefov.hpp"
#include "gameplay/world-prompt.hpp"
#include "gameplay/melee/env/motion.hpp"
#include "gameplay/melee/drop/melee-aimkeep.hpp"
#include "gameplay/melee/mv3/mv3-anim.hpp"
#include "gameplay/melee/mv3/mv3-glue.hpp"
#include "engine/core/time/perf.hpp"
#include "gameplay/diag/dpadlog.hpp"
#include "gameplay/diag/pairtest.hpp"
#include "gameplay/levelcull.hpp"
#include "gameplay/diag/holster-trace.hpp"
#include "gameplay/diag/fallprobe.hpp"
#include "gameplay/dev/bot.hpp"
#include "net/protocol/features/wpnbreak.hpp"
#include "gameplay/armor.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "net/protocol/features/pairshift.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-bridge.hpp"
#include "net/match/presentation/bloodbuild.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/weapons/exec-gore.hpp"
#include "net/match/melee/paired-hooks.hpp"
#include "net/match/presentation/death-react.hpp"
#include "net/match/presentation/feel.hpp"
#include "engine/render/clipfx.hpp"
#include "engine/render/camera/down-cam.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/game/smooth/net-smooth-bridge.hpp"
#include "net/social/friends/friends13.hpp"
#include "net/chat/chat.hpp"
#include "net/social/ui/rank-badge.hpp"
#include "net/social/ui/name-rim.hpp"
#include "net/social/ui/search-rows.hpp"
#include "net/social/clan/clan-page-data.hpp"
#include "net/social/clan/clan-page-ui.hpp"
#include "net/match/items/itemspots.hpp"
#include "net/match/items/medkits.hpp"
#include "net/match/items/nrbox.hpp"
#include "net/match/weapons/placed-bomb.hpp"
#include "net/match/weapons/revive2013.hpp"
#include "net/match/player/hwid.hpp"
#include "net/rpcstate.hpp"
#include "net/match/items/supplybox.hpp"
#include "net/match/items/stockpickup.hpp"
#include "net/match/flow/overtime.hpp"
#include "net/ui/modepick/modepick.hpp"
#include "net/ui/lobby/privlobby.hpp"
#include "net/ui/lobby/privlobby.hpp"
#include "net/match/flow/lms.hpp"
#include "net/social/mission.hpp"
#include "net/social/clan/clancard.hpp"
#include "net/social/clan/clanend.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/online/daemon/clan-state.hpp"
#include "net/ui/postmatch/postmatch-screens.hpp"
#include "net/ui/gearup13/gearup13.hpp"
#include "net/ui/achieve/achieve.hpp"
#include "net/ui/choose/choose.hpp"
#include "net/ui/customize/customize.hpp"
#include "net/ui/customize/customize-challenges.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "net/ui/customize/customize-stage.hpp"
#include "net/ui/hud/death-ui.hpp"
#include "net/ui/nrui/nrui.hpp"
#include "net/ui/match-flow/match-flow.hpp"
#include "net/ui/postmatch/pmunlock.hpp"
#include "net/match/items/backpack.hpp"
#include "net/match/items/containers.hpp"
#include "net/match/weapons/dragon2013.hpp"
#include "net/match/weapons/expbow2013.hpp"
#include "net/match/weapons/explosives2013.hpp"
#include "net/match/weapons/flame2013.hpp"
#include "net/match/presentation/flashlight.hpp"
#include "net-timer.hpp"
#include "net/audio/hud/alertsting.hpp"
#include "net/audio/hud/stun-tone.hpp"
#include "net/audio/hud/crossbow-hud.hpp"
#include "net/audio/hud/stun-cough.hpp"
#include "net/audio/vox/downed-vox.hpp"
#include "net/audio/exec/exec-beg.hpp"
#include "net/audio/exec/exec-sp.hpp"
#include "net/audio/exec/explus.hpp"
#include "net/audio/vox/intfoley.hpp"
#include "net/audio/vox/intvox.hpp"
#include "net/audio/world/pmsfx.hpp"
#include "net/audio/world/footsteps.hpp"
#include "net/audio/world/sp-parity.hpp"
#include "net/audio/world/vintage.hpp"
#include "net/audio/vox/voxchar.hpp"
#include "net/audio/vox/vox-effort.hpp"
#include "net/audio/world/bomb-roll.hpp"
#include "net/audio/music/death-theme.hpp"
#include "net/audio/music/downed-music.hpp"
#include "player-status.hpp"
#include "net/audio/music/music-tier.hpp"
#include "net/audio/music/music-sight.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/render/camera/free-camera.hpp"
#include "net/audio/world/near-miss.hpp"
#include "net/audio/world/immersion.hpp"
#include "net/match/melee/joelmm.hpp"
#include "net/match/presentation/mp-snow.hpp"
#include "net/match/presentation/weather.hpp"
#include "net/audio/music/music-hold.hpp"
#include "net/audio/exec/exec-music.hpp"
#include "net/audio/exec/shivsting.hpp"
#include "net/audio/world/xcam-bridge.hpp"
#include "gameplay/melee/dodge/stun-lock.hpp"
#include "gameplay/melee/dodge/slowdown.hpp"

#include <cmath>
#include <chrono>
#include <cstring>
#include <random>
#include <format>
#include <algorithm>
#include <array>
#include "net-matchmaking.hpp"
#include "net/match/flow/match.hpp"
#include "net/audio/vox/net-vox.hpp"
#include "net-debug.hpp"
#include "gameplay/perks/definitions/hawk_eyed.hpp"
#include <gameplay/perks/perk-registry.hpp>
#include <gameplay/loadout/purchase.hpp>
#include <gameplay/melee/melee.hpp>

// Shared state, constants and cross-TU helpers of net-replication's owners.
// The runtime state lives here once (inline) instead of as file-local statics,
// so the tick and reset owners can be separate translation units.

namespace net::replication {

    inline LocalCapture g_local;
    inline bool    s_specActive = false;  // false until the first spectate frame -> snap, then smooth
    inline Vector3  s_specPos{};
    inline Quaternion s_specRot{};
    inline bool s_deathPending[kMaxNetPlayers] = {};
    inline bool s_deathAnimated[kMaxNetPlayers] = {};
    inline float s_deathPendingAge[kMaxNetPlayers] = {};
    inline float      s_matchSyncAccum = 0.0f;
    inline float      s_pingAccum = 0.0f;
    inline float kListenModeDurability = 1.0f;
    inline float      s_blueElimFor = 0.0f;
    inline float      s_redElimFor = 0.0f;

    constexpr float kRespawnSeconds = 10.0f;
    constexpr float kMaxExtrapolateAlpha = 0.7f;
    constexpr float kRespawnGraceSeconds = 3.0f;
    constexpr float kAliveStaleSeconds = 3.0f;
    constexpr uint64_t kDesyncRecoverMs = 3000;
    constexpr float kAnimatedDeathHoldSec = 4.0f;
    constexpr float kGrantTimeoutSec = 3.0f;
    constexpr float kGrantCooldownSec = 2.5f;
    constexpr float kPingInterval = 1.0f;
    constexpr float kListenModeDuration = 5.0f;
    constexpr float kListenModeSpendingSpeed = 1.0f / kListenModeDuration;
    constexpr float kListenModeRecoveryDuration = 25.0f;
    constexpr float kListenModeRecoverySpeed = 1.0f / kListenModeRecoveryDuration;
    constexpr float kListenModeReactivationThreshold = 0.5f;
    constexpr float kSharpDurationScale = 1.30f;
    constexpr float kSharpRecoveryScale = 1.35f;
    constexpr float kSharpReactThreshold = 0.25f;
    constexpr float kElimConfirmSeconds = 0.5f;
    constexpr float kHealDoneFrac = 0.9f;
    constexpr float kSpectateAtSeconds = 7.0f; // start spectating killer at 7 seconds
    constexpr float kSpectateSmoothing = 10.0f;  // exponential follow rate (higher = tighter)
    constexpr float kDamageCreditWindowSec = 6.0f; // who to credit for a kill: the last player to damage the victim within this window gets the kill credit.
    constexpr float kElimDeathCamSeconds = 3.0f;  // own death cam before following anyone
    constexpr float kSpecOrphanHold = 2.0f;  // hold the last pose when no target is left
    constexpr float kSpecStuckWarnSecs = 30.0f; // diagnostic only
    constexpr float kSharpMoveScale = 3.00f; // 3x faster
    int TeamOf(const NetPlayer& p);
    bool IsAlive(const NetPlayer& p);
    void NoteRespawn(int netSlot);
    constexpr float kMatchSyncInterval = 1.0f;  // seconds between host broadcasts
    bool DeathIsAnimated(const NetPlayer& p, uint64_t weaponSid);
    void TickAliveGrace(float dt);

    // ---- core helpers used across owners -------------------------------------
    float NowSec();
    net::match::LocalPlayerState& LocalState();
    net::match::Match& TheMatch();
    void AlwaysRun();
    void ApplyRemote(NetPlayer& p, float dt);
    void AutoSpawnRemote(NetPlayer& p);
    void EnterElimSpectate();
    void ExitElimSpectate();
    void ReportOwnDeath();
    void SendCrossbowBolt(uint8_t state, int shooter, bool pulledOut);
    void StartRespawnCountdown();
    void TickPing(float dt);
    void UpdateHealVox(bool dead);
    void UpdateListenMode();
    void UpdateRespawnCountdown(float dt);
    void UpdateRespawnPending(float dt);
    void UpdateSpectateCamera(float dt);
    void UpdateTeamHighlight();

    uint32_t Ms();
    int LivesForSlot(int slot);
    int NumSpawnPoints();
    int PickRespawnPoint(int forSlot);
    void HostGrantRespawn(int slot);
    void RequestRespawn();
    void DoRespawn(uint64_t spawnerSid);
    void ApplyRespawnGrant(int slot, uint64_t spawnerSid, int absTeam);
    void PlaceLocalAtSpawn(int spawnIndex);
    Quaternion NLerpQuat(const Quaternion& a, const Quaternion& b, float t);
    bool SpectateTargetValid(int slot);
    int PickSpectateTarget(int exclude);
    bool DriveCameraFromSlot(int slot, float dt);

    void ApplyConfirmedDeath(int victimSlot, int killerSlot, uint64_t weaponSid, bool headshot);

    int CalculateAmmoDrop(
        int currentAmmo,
        AmmoDropProfile ammoDropProfile,
        MatchState state);
    MatchState CalculateRubberbandingTeamState(int localSlot, int enemySlot);
    AmmoDropProfile GetAmmoProfileFromAmmoSID(StringId64 ammoSID);
    void AwardParts(int partsAmount, int slot, std::string reason);
    void SpawnItemFromKill(int killerSlot, int victimSlot, StringId64 weaponSid);
    bool SideEliminated(bool mine);
    void TickMatchAuthority(float dt);

    namespace tick {
        float Begin();
        void Shared(float dt);
        void LocalDeath(float dt);
        void Remotes(float dt);
        void GameplayAndHud(float dt);
        void Controls();
    }

    namespace reset {
        void LocalRuntime();
        void GameplayOwners();
        void SessionOwners();
        void AudioOwners();
        void MatchAuthority();
    }

    // The per-frame phase list (net-replication-registration.cpp owns the
    // order, like boot's feature_registration).
    namespace steps {
        struct TickStep  { const char* name; void (*fn)(float); };
        struct ResetStep { const char* name; void (*fn)(); };
        std::span<const TickStep>  TickSteps();
        std::span<const ResetStep> ResetSteps();
    }

} // namespace net::replication
