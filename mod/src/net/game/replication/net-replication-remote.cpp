#include "engine/core/math.hpp"
#include "net-replication-internal.hpp"

namespace net::replication {


    void AutoSpawnRemote(NetPlayer& p)
    {
        const PlayerNetState& st = p.State();

        Vector3 pos{ st.posX, st.posY, st.posZ };
        Quaternion rot{ 0, 0, 0, 1 };

        if (::engine::math::Abs(pos.x) < 0.001f && ::engine::math::Abs(pos.y) < 0.001f && ::engine::math::Abs(pos.z) < 0.001f)
            pos = LOCATOR::GET_POSITION_IN_FRONT_OF(SID("player"), 5.0f);

        TO1_LOG("[NET] auto-spawning \"%s\" (slot %d) at %.1f %.1f %.1f\n",
            p.name, p.netSlot, pos.x, pos.y, pos.z);
        p.Spawn(pos, rot);

        if (!p.announcedSpawn) {
            const std::string msg = std::format("{} connected!", p.name);
            HUD::SHOW_NOTIFICATION(msg.c_str(), 5.0f);
            p.announcedSpawn = true;
        }
    }

    void ApplyRemote(NetPlayer& p, float dt)
    {
        uintptr_t ptr = p.Ptr();
        if (!ptr || !p.hasState) return;

        if (!ENTITY::DOES_EXIST(p.npcSid)) { NetClearRemoteAnim(p.netSlot); return; }

        if (p.dead) return;
        if (p.EngineOwned()) return;

        const PlayerNetState& st = p.State();
        const PlayerNetState& prev = p.Prev();

        // While an execution involves this puppet, the LOCAL synced melee action owns its
        // body (locator + animation) -- replication writes would fight it every frame.
        if (gameplay::melee::PuppetFrozenForExecution(p.netSlot)) {
            p.ApplyTeamFaction();
            if (st.health > 0.0f && st.health < 1.0e6f)
                p.ledger.OnStateReport(st.health, NowSec());
            return;
        }

        // position / rotation interpolation
        p.interpTimer += dt;
        float a = p.InterpAlpha();

        auto posSane = [](const float* v) {
            return AllFinite(v, 3) &&
                v[0] > -1.0e6f && v[0] < 1.0e6f &&
                v[1] > -1.0e6f && v[1] < 1.0e6f &&
                v[2] > -1.0e6f && v[2] < 1.0e6f;
            };
        if (posSane(&st.posX) && IsUnitQuat(&st.rotX) &&
            posSane(&prev.posX) && IsUnitQuat(&prev.rotX)) {
            const float ax = fminf(a, kMaxExtrapolateAlpha);
            float pos[3] = {
                ::engine::math::Lerp(st.posX, st.posX + (st.posX - prev.posX), ax),
                ::engine::math::Lerp(st.posY, st.posY + (st.posY - prev.posY), ax),
                ::engine::math::Lerp(st.posZ, st.posZ + (st.posZ - prev.posZ), ax),
            };
            float q[4] = { st.rotX, st.rotY, st.rotZ, st.rotW };

            // netsmooth live cutover: the buffered playout owns the puppet's locator. The
            // native interpolation above is retained as the fallback while the core's
            // buffer is unprimed (session start, first few lists, sender clock change) and
            // as the 100 ms handover blend. PingMs()/2 is the ext's PsyncOneway lead.
            net::netsmooth::Transform native, smoothed;
            memcpy(native.pos, pos, 12);
            memcpy(native.quat, q, 16);
            const int ping = p.PingMs();
            const double onewayMs = ping > 0 ? static_cast<double>(ping) * 0.5 : 0.0;
            if (net::netsmooth::bridge::Apply(p.netSlot, native, smoothed, onewayMs)) {
                memcpy(pos, smoothed.pos, 12);
                memcpy(q, smoothed.quat, 16);
            }

            // ext psync_locator_skip: a held puppet's root belongs to the holder,
            // not to the streamed net locator.
            if (!net::anim::psync::PuppetSuspended(p.netSlot)) {
                LOCATOR::SET_OBJECT_LOCATOR(p.npcSid,
                    MEMORY::ALLOC_BOUND_FRAME(Vector3{ pos[0], pos[1], pos[2] },
                        Quaternion{ q[0], q[1], q[2], q[3] }));
            }
        }

        NetApplyRemoteAnim(p.netSlot, p.npcSid, st.animSpine);
        NetSetPuppetWeaponIk(p.netSlot, st.weaponIk * (1.0f / 255.0f));
        p.ApplyTeamFaction();

        if (st.health > 0.0f && st.health < 1.0e6f && st.health != p.lastSyncedHealth) {
            ENTITY::SET_HEALTH(p.npcSid, st.health);
            p.lastSyncedHealth = st.health;
        }

        if (st.health > 0.0f && st.health < 1.0e6f)
            p.ledger.OnStateReport(st.health, NowSec());

        if (st.weaponId != 0 && st.weaponId != p.puppetWeapon) {
            NPC::DESTROY_WEAPON(p.npcSid);
            NPC::GIVE_WEAPON(p.npcSid, st.weaponId, 999, 0x1);
            p.puppetWeapon = st.weaponId;
        }

        if (st.weaponId != 0)
            net::engine::AttachWeaponToCorrectHand(p.Ptr(), st.weaponId, st.aimSideLeft != 0);
    }

    void UpdateTeamHighlight()
    {
        const int myTeam = net::matchmaking::MyTeam();
        if (myTeam < 0) return;
        for (NetPlayer& p : NetPlayers::Remotes()) {
            if (!p.Exists() || !p.npcSid || p.EngineOwned()) continue;
            const int t = TeamOf(p);
            if (t < 0 || t != myTeam) continue;

            NPC::HIGHLIGHT(p.npcSid, kTeamBlueR / 255.0f, kTeamBlueG / 255.0f, kTeamBlueB / 255.0f, 1.0f); // applied every frame
        }
    }

    // Limited LISTEN MODE Durability



    // SHARP EARS scales the numbers above: 30% longer sessions, 35% faster recovery.


    bool s_wasPressingListen = false; //Button state from prev frame
    bool s_listenSessionActive = false;//Current hold successfully activated Listen Mode

    void UpdateListenMode()
    {
        if (!net::gui2::InMatch() || net::gui2::ScoreboardShowing() ||
            net::gui2::PauseMenuOpen() || net::matchmaking::MyTeam() < 0) {
            return;
        }

        float dt = TIME::GET_DELTA_TIME();
        if (dt <= 0.0f) return; // paused
        if (dt > 0.1f) dt = 0.1f;

        const bool sharp = gameplay::perks::IsActive(gameplay::PerkId::SHARPEARS);
        const float spendSpeed = kListenModeSpendingSpeed / (sharp ? kSharpDurationScale : 1.0f);
        const float recoverSpeed = kListenModeRecoverySpeed * (sharp ? kSharpRecoveryScale : 1.0f);
        const float reactAt = sharp ? kSharpReactThreshold : kListenModeReactivationThreshold;

        const bool holdingListen = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("listen-hold"));
        const bool aiming = PLAYER::IS_AIMING();

        const bool newPress = holdingListen && !s_wasPressingListen;

        if (newPress && !aiming && kListenModeDurability > reactAt)
        {
            s_listenSessionActive = true;
        }

        if (!holdingListen)
        {
            s_listenSessionActive = false;
        }

        if (s_listenSessionActive && holdingListen && !aiming)
        {
            // Spend while held
            kListenModeDurability -= spendSpeed * dt;

            if (kListenModeDurability <= 0.0f)
            {
                kListenModeDurability = 0.0f;

                // Treat reaching zero as an artificial key release.
                // The player must physically release and press again,
                // and durability must be > the reactivation threshold
                // before another session can start
                s_listenSessionActive = false;
            }
            else
            {
                //DC::Call<"joypad-force-command">(SID("listen-hold"));
                DC::Call<"joypad-force-commands">(SID("listen"), SID("listen-toggle"), SID("listen-hold"));

                if (sharp)
                    DC::Call<"player-set-motion-match-crouch-speed-multiplier/f">(kSharpMoveScale);
            }
        }
        else
        {
            // Released, aiming, or spent: disable Listen Mode and recover durability

            PADINPUT::DISABLE_COMMANDS(SID("listen"), SID("listen-toggle"), SID("listen-hold"));

            kListenModeDurability += recoverSpeed * dt;

            if (kListenModeDurability > 1.0f) kListenModeDurability = 1.0f;
        }

        DC::Call<"swim-set-breath-meter">(kListenModeDurability);

        s_wasPressingListen = holdingListen;
    }

    void ApplyConfirmedDeath(int victimSlot, int killerSlot, uint64_t weaponSid, bool headshot)
    {
        if (victimSlot < 0 || victimSlot >= kMaxNetPlayers) return;
        const int mySlot = net::session::MySlot();

        const bool haveKiller = (killerSlot >= 0 && killerSlot < kMaxNetPlayers &&
            killerSlot != victimSlot);

        const char* victimName = (victimSlot == mySlot) ? net::session::LocalName()
            : NetPlayers::BySlot(victimSlot).name;
        const char* killerName = !haveKiller ? nullptr
            : (killerSlot == mySlot ? net::session::LocalName()
                : NetPlayers::BySlot(killerSlot).name);

        const char* weaponName = NdGameSdk::Sidbase::StringIdToStringInternal(weaponSid);

        // Ext death-vocal arm sites: a headshot death is a forced, immediate gargle
        // on our own body (the paired Death-enter / execution-beg path) and a short
        // 90 ms delayed gargle on a puppet, forced when the kill lands inside an
        // execution so it does not depend on a recent head-pellet mark.
        if (headshot) {
            if (victimSlot == mySlot) {
                net::audio::downed_vox::ArmHeadshot(SID("player"), true, 0);
            }
            else {
                const uint64_t victimSid = NetPlayers::BySlot(victimSlot).npcSid;
                const bool exec = gameplay::melee::PuppetFrozenForExecution(victimSlot);
                net::audio::downed_vox::ArmHeadshot(victimSid, exec, exec ? 0 : 90);
            }
        }

        //SPAWN AMMO ON KILL - only for the clien who just killed an enemy, and if it wasn't a suicide
        if (haveKiller && killerSlot == mySlot && victimSlot != mySlot) {
            SpawnItemFromKill(killerSlot, victimSlot, weaponSid);
        }

        if (haveKiller && killerSlot == mySlot && victimSlot != mySlot && !NetPlayers::SlotIsFriendly(victimSlot))
            net::vox::PlayForLocal(net::vox::Scenario::EnemyKill);

        // The icon feed owns the visible feed while its widgets are live: the mod's
        // debug-draw text feed is our own producer, so suppressing it needs no detour.
        // t2r-old-killfeed.txt keeps the old text rows (killfeed::Active() is false).
        const bool iconFeed = net::ui::killfeed::Active();
        net::ui::killfeed::OnKill(
            static_cast<uint8_t>(victimSlot), static_cast<uint8_t>(killerSlot),
            haveKiller, weaponSid, victimName, killerName,
            (victimSlot == mySlot) || NetPlayers::SlotIsFriendly(victimSlot),
            (killerSlot == mySlot) || NetPlayers::SlotIsFriendly(killerSlot));
        if (!iconFeed) {
            if (haveKiller) {
                AddKillFeedEntry(killerName, victimName,
                    (killerSlot == mySlot) || NetPlayers::SlotIsFriendly(killerSlot),
                    (victimSlot == mySlot) || NetPlayers::SlotIsFriendly(victimSlot));
            }
            else {
                AddDeathFeedEntry(victimName,
                    (victimSlot == mySlot) || NetPlayers::SlotIsFriendly(victimSlot));
            }
        }

        if (victimSlot >= 0 && victimSlot < kMaxNetPlayers) TheMatch().slotState[victimSlot].dead = true;

        if (victimSlot != mySlot) {
            NetPlayer& victim = NetPlayers::BySlot(victimSlot);
            // Two reasons to hold the body. The first is ours -- we are a participant and our
            // own move owns it. The second is anybody's: the victim is playing out a finisher,
            // which a THIRD party has no other way to know. Without it a bystander sees the
            // victim ragdoll a fraction of a second into a two-second animation, because the
            // kill confirms long before the move ends and a dead puppet gets no anim replay.
            const bool animated = DeathIsAnimated(victim, weaponSid);
            if (gameplay::melee::PuppetFrozenForExecution(victimSlot) || animated) {
                s_deathPending[victimSlot] = true;
                s_deathAnimated[victimSlot] = animated;
                s_deathPendingAge[victimSlot] = 0.0f;
                TO1_LOG("[MELEE] slot%d death confirmed mid-%s -- holding the body\n",
                    victimSlot, animated ? "animation" : "execution");
            }
            else {
                victim.ReclaimFromEngine();
                if (!victim.dead) victim.Die();
            }
        }

        net::gui2::RecordKill(haveKiller ? killerSlot : -1, victimSlot, headshot);

        if (victimSlot == mySlot) {
            net::gui2::SetDeathBannerKiller(haveKiller ? killerName : victimName, weaponName);
            // Native death card credit: the same confirmed kill the mod already uses
            // for the kill feed / banner. Ext's live lobby-credit fallback stays in
            // ext while it is the bridge; no extra wire event is sent.
            net::ui::death_ui::NoteDeath(killerSlot, weaponSid, killerName);
            // Native du_edge_note: the confirmed lethal kill is the earliest reliable
            // signal (the engine's Death state can lead an execution's kill frame).
            {
                const bool exec = gameplay::melee::PuppetFrozenForExecution(victimSlot);
                const char* wid = weaponName ? weaponName : "";
                const bool fire = std::strstr(wid, "molotov") ||
                    std::strstr(wid, "fire") || std::strstr(wid, "flame");
                net::ui::death_ui::NoteEdge(
                    exec ? net::ui::death_ui::core::EdgeKind::Execution
                         : fire ? net::ui::death_ui::core::EdgeKind::MolotovBurn
                                : net::ui::death_ui::core::EdgeKind::DownedLethal,
                    ::engine::frame::Ms(), killerSlot, weaponSid);
            }
            if (haveKiller && killerSlot != mySlot) {
                LocalState().killerSlot = killerSlot;
                s_specActive = false;
            }
        }

        TO1_LOG("[NET] %s killed %s (%s%s)\n",
            haveKiller ? killerName : "(world)", victimName,
            weaponName, headshot ? ", headshot" : "");
    }

} // namespace net::replication
