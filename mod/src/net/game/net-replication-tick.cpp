#include "engine/core/math.hpp"
#include "net-replication-internal.hpp"

namespace net::replication::tick {
    float Begin()
    {
        AlwaysRun();
        return TIME::GET_DELTA_TIME();
    }

    void Shared(float dt)
    {
        net::vox::Tick(dt);
        net::player::Tick(dt);
        net::netsmooth::bridge::Tick();

        UpdateKillFeed();
        UpdateListenMode();
    }

    void LocalDeath(float dt)
    {
        // ext death_check_hook (0x18003482a) + du_respawn_watch: replay the
        // rising death edge when the engine never answers Death / never starts
        // its respawn countdown. Native has no hook on player-in-state?; the
        // watchdog feeds `dead` here. t2r-no-respawn-watch.txt = off;
        // t2r-test-no-death-edge.txt = winmm never sees our Death.
        const bool realDead = PLAYER::IS_IN_STATE(SID("Death"));
        const bool dead = net::ui::death_ui::RespawnWatch(realDead, ::engine::frame::Ms());
        const bool haveLives = TheMatch().BlueLives() > 0;
        const bool scoreboard = net::gui2::ScoreboardShowing();
        auto& L = LocalState();

        if (dead && !L.wasDead && !L.respawnTimer.Running() && !scoreboard) {
            ReportOwnDeath();
            net::audio::crossbow_hud::NoteClear(false); // ext xb_clear("dead")
            SendCrossbowBolt(0, L.lastDamagerSlot, false);
            if (haveLives) StartRespawnCountdown();
            else      EnterElimSpectate();
        }

        if (dead && !haveLives && L.respawnTimer.Running() && !scoreboard)
            EnterElimSpectate();

        if (!dead && L.elimSpec)
            ExitElimSpectate();

        L.wasDead = dead;
        UpdateHealVox(dead);
        UpdateRespawnCountdown(dt);
        UpdateRespawnPending(dt);
        UpdateSpectateCamera(dt);
        TickPing(dt);

        ENTITY::SEND_EVENT(SID("disable-auto-holster"), SID("player"), MEMORY::NEW_BOXED_VALUE(BoxedValueType::kF32, 1.00f));
        DC::Call<"player-disable-explosion-state">();
    }

    void Remotes(float dt)
    {
        for (NetPlayer& p : NetPlayers::Remotes()) {
            NetSetSlotStreamAlive(p.netSlot,
                p.spawned && p.hasState && !p.animDetached &&
                (NowSec() - p.lastPacketTime) < kAliveStaleSeconds);

            // Release the held body once BOTH reasons have cleared: our own move no longer owns
            // it, and the victim has stopped reporting the melee action they were dying into.
            // The second is what a bystander waits on -- inMelee goes false the frame the
            // victim's own half ends, so the ragdoll lands exactly where they saw it.
            if (s_deathPending[p.netSlot]) {
                if (::engine::math::IsFinite(dt) && dt > 0.0f) s_deathPendingAge[p.netSlot] += dt;

                const bool stillAnimating =
                    s_deathAnimated[p.netSlot] && p.hasState && p.State().inMelee != 0 &&
                    (NowSec() - p.lastPacketTime) < kAliveStaleSeconds &&
                    s_deathPendingAge[p.netSlot] < kAnimatedDeathHoldSec;

                if (!gameplay::melee::PuppetFrozenForExecution(p.netSlot) && !stillAnimating) {
                    s_deathPending[p.netSlot] = false;
                    s_deathAnimated[p.netSlot] = false;
                    TO1_LOG("[MELEE] slot%d death animation over -- running the deferred puppet death\n",
                        p.netSlot);
                    // Reclaim FIRST. A puppet we released for our own finisher already has
                    // dead=true from that predicted kill, and Die() opens with
                    // `if (isLocal || dead) return;` -- so without this the deferred death is a
                    // silent no-op and the body never drops. ReclaimFromEngine self-guards: if
                    // the engine really did kill it, dead stays true and Die() correctly does
                    // nothing.
                    p.ReclaimFromEngine();
                    if (!p.dead) p.Die();
                }
            }

            if (!p.spawned && p.hasState && !p.dead) {
                s_deathPending[p.netSlot] = false;
                s_deathAnimated[p.netSlot] = false;
                s_deathPendingAge[p.netSlot] = 0.0f;
                AutoSpawnRemote(p);
            }

            if (p.dead && p.hasState && p.State().health > 0.0f &&
                !TheMatch().slotState[p.netSlot].dead &&
                !gameplay::melee::PuppetFrozenForExecution(p.netSlot) &&
                (NowSec() - p.lastPacketTime) < kAliveStaleSeconds &&
                p.dyingSinceMs && (::engine::frame::Ms() - p.dyingSinceMs) > kDesyncRecoverMs) {
                const PlayerNetState& rs = p.State();
                if (AllFinite(&rs.posX, 3) && IsUnitQuat(&rs.rotX)) {
                    TO1_LOG("[NET] slot%d desync: a corpse here, but they report %.0f hp -- resyncing\n",
                        p.netSlot, rs.health);
                    p.Respawn(Vector3{ rs.posX, rs.posY, rs.posZ },
                        Quaternion{ rs.rotX, rs.rotY, rs.rotZ, rs.rotW });
                    continue;
                }
            }

            // A corpse gets no replication at all
            if (p.dead) { p.TickDeath(); continue; }
            if (p.spawned && p.Exists())
                ApplyRemote(p, dt);
        }
    }

    void GameplayAndHud(float dt)
    {
        net::engine::ApplyWeaponSkeleton(NetPlayers::LocalPtr());
        // for (NetPlayer& p : NetPlayers::Remotes())
        //   if (p.spawned && p.Exists())
        //     net::engine::ApplyWeaponSkeleton(p.Ptr());

        UpdateTeamHighlight();
        gameplay::perks::Tick(dt);
        gameplay::melee::Tick(dt);

        // HUD
        if (!s_debugMenuOpen && !TIME::IS_GAME_PAUSED() && !net::gui2::PauseMenuOpen() && !net::gui2::ScoreboardShowing()) {
            net::gui2::Spawn();
            net::gui2::RefreshWidgets();
            const uint64_t hudNow = ::engine::frame::Ms();
            net::ui::radar_box::BeginFrame(hudNow); // resolve t2rRbx widgets, clear this frame's blips
            if (!net::ui::killfeed::Active()) DrawKillFeed();
            net::ui::killfeed::Draw(); // icon row names, drawn under the HUD widgets
            net::ui::dodge_bar::Draw(); // dodge cooldown bar (text fallback)
            DrawRadar();
            net::ui::radar_box::EndFrame(hudNow);  // place crate / arc widgets from those blips
            net::ui::prompt_producer::Tick(hudNow); // native Show() feeds (dodge window, supply box)
            net::ui::prompt_anim::Draw(hudNow);   // self-drawn key prompts (no winmm hook)
            net::notify::Draw();  // styled notification text (the widgets are driven by notify::Tick)
            net::interrogation_hud::Draw(); // 2013 Interrogation HUD (widgets + text fallback)
            net::afk::Draw();   // anti-AFK warning (ported from tools/ext/afk.c)
        }
    }

    void Controls()
    {
        const bool mnk = INPUT_DEVICE::IS_MNK_PRIMARY();
        for (NetPlayer& p : NetPlayers::Remotes()) {
            if (!p.spawned || !p.npcSid || p.EngineOwned()) continue;
            if (mnk) DC::Call<"player-disable-aim-assist-on-object">(p.npcSid);
            else   DC::Call<"player-enable-aim-assist-on-object">(p.npcSid);
        }

        // disable gameplay controls while in menus
        if (net::gui2::PauseMenuOpen() || MENU2::IS_PAGE_ON_STACK(MenuStack::hudMenuStack, SID("to1/backpack-menu")))
            PADINPUT::DISABLE_ALL_COMMANDS_EXCEPT(SID("menu-back"), SID("menu-select"), SID("menu-left"), SID("menu-up"), SID("menu-right"), SID("menu-down"), SID("menu-up-hold"), SID("menu-down-hold"), SID("menu-select-vc"));
    }

} // namespace net::replication::tick
