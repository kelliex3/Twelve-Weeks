#include "net-replication-internal.hpp"

namespace net::replication {


    int CalculateAmmoDrop(
        int currentAmmo,
        AmmoDropProfile ammoDropProfile,
        MatchState state)
    {
        int stateOffset = 0;

        switch (state)
        {
        case MatchState::Winning:
            stateOffset = -ammoDropProfile.stateStep;
            break;

        case MatchState::Losing:
            stateOffset = +ammoDropProfile.stateStep;
            break;

        case MatchState::Contested:
            stateOffset = 0;
            break;
        }

        int target = ammoDropProfile.baseTarget + stateOffset + (currentAmmo % ammoDropProfile.cycleLength);

        return (std::max)(0, target - currentAmmo);
    }


    MatchState CalculateRubberbandingTeamState(int localSlot, int enemySlot) {

        const int localTeamScore = TheMatch().LivesForTeam(net::matchmaking::SlotTeam(localSlot));
        const int enemyTeamScore = TheMatch().LivesForTeam(net::matchmaking::SlotTeam(enemySlot));

        // Rubberbanding ammo drops to promote comebacks
        // If killer team is 4 or more lives ahead of the victim's team it means they're winning, and they need less resources
        // If killer team is 3 or more lives behind of the victim's team it means they're losing, and they need more ammo 
        // If none of the above happens, just go for the regular drops per ammo type as it's contested and balanced 

        if (localTeamScore >= enemyTeamScore + 4)
        {
            return MatchState::Winning;
            TO1_LOG("[NetPlayer] Match State is: Winning (local team is at least 4 lives ahead of the enemy team). Nerfing drops.\n");
        }
        else if (localTeamScore + 3 <= enemyTeamScore)
        {
            return MatchState::Losing;
            TO1_LOG("[NetPlayer] Match State is: Losing (local team is at least 3 lives behind the enemy team). Buffing drops.\n");
        }
        else
        {
            return MatchState::Contested;
            TO1_LOG("[NetPlayer] Match State is: Contested (no team is >= 4 lives over the other).\n");
        }

    }


    AmmoDropProfile GetAmmoProfileFromAmmoSID(StringId64 ammoSID) {
        switch (ammoSID) {
        case SID("ammo-arrow"):
            return {
                .baseTarget = 5,
                .cycleLength = 3,
                .stateStep = 3,
            };
        case SID("ammo-crossbow"):
            return {
                .baseTarget = 4,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-flamethrower"):
            return {
                .baseTarget = 100,
                .cycleLength = 2,
                .stateStep = 20,
            };
        case SID("ammo-pistol"):
            return {
                .baseTarget = 8,
                .cycleLength = 3,
                .stateStep = 3,
            };
        case SID("ammo-revolver"):
            return {
                .baseTarget = 8,
                .cycleLength = 3,
                .stateStep = 3,
            };
        case SID("ammo-rifle"):
            return {
                .baseTarget = 6,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-rifle-mpx5"):
            return {
                .baseTarget = 6,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-rifle-tommy"):
            return {
                .baseTarget = 6,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-rifle-vepr"):
            return {
                .baseTarget = 7,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-shotgun"):
            return {
                .baseTarget = 4,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-shotgun-baserri"):
            return {
                .baseTarget = 4,
                .cycleLength = 2,
                .stateStep = 2,
            };
        case SID("ammo-xcaliber"):
            return {
                .baseTarget = 4,
                .cycleLength = 2,
                .stateStep = 2,
            };
        default:
            return {
                .baseTarget = 4,
                .cycleLength = 2,
                .stateStep = 2,
            };
        }
    }


    void AwardParts(int partsAmount, int slot, std::string reason)
    {
        if (slot < 0 || slot >= kMaxNetPlayers || partsAmount == 0) return;

        int& balance = TheMatch().stats[slot].parts;
        balance += partsAmount;

        TO1_LOG("[parts] slot%d %+d for %s -> %d\n",
            slot, partsAmount, reason.c_str(), balance);

        if (slot == net::session::MySlot()) {
            gameplay::perks::NotifyPartsAwarded(partsAmount);
            // ext AwardHook's local tally for the to1/clan-postmatch breakdown.
            // Wire-local only (no 0xE2 here): the ext still owns the report while
            // it is the loaded bridge, and the mod owns the page it fills.
            net::clan::NoteAward(reason.c_str(), partsAmount);
        }
    }

    void SpawnItemFromKill(int killerSlot, int victimSlot, StringId64 weaponSid)
    {
        StringId64 victimEntiySID = NetPlayers::BySlot(victimSlot).npcSid;

        /*
        uint64_t victimLoc = LOCATOR::GET_JOINT_LOCATOR(victimEntiySID, SID("spinea"));

        if (!victimLoc) {
            victimLoc = LOCATOR::GET_LOCATOR(victimEntiySID); // Couldn't find a valid joint for the victim, defaulting to entity root
        }*/

        uint64_t victimLoc = LOCATOR::GET_LOCATOR(victimEntiySID); // Couldn't find a valid joint for the victim, defaulting to entity root

        Vector3 victimPos = LOCATOR::GET_LOCATOR_POSITION(victimLoc);
        Quaternion victimRot = LOCATOR::GET_LOCATOR_ROTATION(victimLoc);

        //get ammo type from weapon used to execute the kill. to be replaced with a needs system

        StringId64 ammoType = WEAPON::DEFAULT_AMMO_ID(weaponSid);

        const char* ammoTypeName = NdGameSdk::Sidbase::StringIdToStringInternal(ammoType);

        TO1_LOG("[NetPlayer] Ammo type for %s is %s\n", NdGameSdk::Sidbase::StringIdToStringInternal(weaponSid), ammoTypeName);

        if (!ammoType)
        {
            TO1_LOG("[NetPlayer][ERROR] Invalid ammo type %s\n", ammoTypeName);
            return;
        }

        int weaponTotalAmmo = WEAPON::GET_TOTAL_AMMO(weaponSid);

        MatchState rubberbandingState = CalculateRubberbandingTeamState(killerSlot, victimSlot);

        int ammoQuantityToDrop = CalculateAmmoDrop(weaponTotalAmmo, GetAmmoProfileFromAmmoSID(ammoType), rubberbandingState);

        if (ammoQuantityToDrop == 0)
        {
            TO1_LOG("[NetPlayer] Ammo quantity to spawn is 0, aborting spawning pickup\n");
            return;
        }

        TO1_LOG("[NetPlayer][SUCCESS] Spawning %d rounds of %s...\n", ammoQuantityToDrop, ammoTypeName);

        StringId64 spawnedItem = ITEM::SPAWN_PICKUP(ammoType, victimLoc, ammoQuantityToDrop, 1, 0);

        if (!spawnedItem)
        {
            TO1_LOG("[NetPlayer][ERROR] Failed to spawn a pickup for '%s'\n", ammoTypeName);
        }
        else
        {
            TO1_LOG("[NetPlayer][SUCCESS] Spawned %d of '%s' at: %f, %f, %f\n", ammoQuantityToDrop, ammoTypeName, victimPos.x, victimPos.y, victimPos.z);
            //ENTITY::SET_COLLISION(spawnedItem,true); //simulate gravity
        }

    }

    // We died. Tell everyone, and apply it here too (we never receive our own broadcast).
    void ReportOwnDeath()
    {
        const int mySlot = net::session::MySlot();
        if (mySlot < 0) return;

        // Who killed us, in priority order:
        // 1. The FIRST person to send a lethal claim. They committed to the kill, forced it through
        //   with kForceKillDamage, and have already drawn their red reticle -- so this is not a
        //   judgement call, it is the shot that actually ended us. With several people firing at
        //   once this is what makes the answer deterministic: earliest claim to arrive, full stop.
        // 2. Otherwise the last person to damage us, if recent enough to plausibly be the cause --
        //   covers deaths nobody claimed (bleed-out, a fall right after a fight).
        // 3. Otherwise nobody: an environmental death, which still shows in the feed.
        int   killerSlot = -1;
        uint64_t weaponSid = 0;
        bool   headshot = false;

        auto& L = LocalState();
        if (L.firstLethalSlot >= 0) {
            killerSlot = L.firstLethalSlot;
            weaponSid = L.firstLethalWeapon;
            headshot = L.firstLethalHead;
        }
        else if (L.lastDamagerSlot >= 0 &&
            (NowSec() - L.lastDamageAt) <= kDamageCreditWindowSec) {
            killerSlot = L.lastDamagerSlot;
            weaponSid = L.lastDamageWeapon;
            headshot = L.lastDamageHead;
        }

        PlayerDeathEvent death{};
        death.weaponSid = weaponSid;
        death.headshotKill = headshot ? 1 : 0;  // the SHOOTER saw the hit zone and sent it to us
        death.victimSlot = static_cast<uint8_t>(mySlot);
        death.killerSlot = (killerSlot >= 0) ? static_cast<uint8_t>(killerSlot) : kInvalidSlot;
        net::session::SendEvent(NEVT_PLAYER_DEATH, death);

        ApplyConfirmedDeath(mySlot, killerSlot, weaponSid, headshot);

        gameplay::DeathContext dctx;
        dctx.killerSlot = killerSlot;
        dctx.weaponSid = weaponSid;
        dctx.headshot = headshot;
        gameplay::perks::NotifyDeath(dctx);
        gameplay::purchase::OnDeath();

        L.firstLethalSlot = -1;
        L.lastDamagerSlot = -1;
        L.lastDamageAt = -1000.0f;
    }

    // A side is eliminated when it is out of lives AND every player on it is dead.
    bool SideEliminated(bool mine)
    {
        if (!TheMatch().MatchRunning()) return false;

        const int myTeam = net::matchmaking::MyTeam();
        if (myTeam < 0) return false;

        const int lives = mine ? TheMatch().BlueLives() : TheMatch().RedLives();
        if (lives > 0) return false;

        int onSide = 0, alive = 0;
        bool anyUnresolved = false;

        auto check = [&](NetPlayer& pl) {
            if (!pl.active) return;
            const int plTeam = TeamOf(pl);
            if (plTeam < 0) { anyUnresolved = true; return; }
            if ((plTeam == myTeam) != mine) return;
            ++onSide;
            if (IsAlive(pl)) ++alive;
            };
        if (NetPlayer* me = NetPlayers::Local()) check(*me);
        for (NetPlayer& r : NetPlayers::Remotes()) check(r);

        if (anyUnresolved) return false;

        return onSide > 0 && alive == 0;
    }



    void TickMatchAuthority(float dt)
    {
        TheMatch().nowSec += dt;
        TickAliveGrace(dt);

        TheMatch().TickMatch(dt);

        if (!net::session::IsHost() || net::gui2::ScoreboardShowing()) {
            s_blueElimFor = s_redElimFor = 0.0f;
            return;
        }

        if (!TheMatch().MatchRunning() && !TheMatch().MatchExpired()) {
            net::gui2::StartMatch();
            s_matchSyncAccum = kMatchSyncInterval;
        }
        s_matchSyncAccum += dt;
        if (s_matchSyncAccum >= kMatchSyncInterval) {
            s_matchSyncAccum -= kMatchSyncInterval;
            const NetTimerSync t = TheMatch().MatchSnapshot();
            MatchStateSync ms{ t.running, t.remaining, t.duration,
                                { static_cast<uint8_t>(TheMatch().LivesForTeam(0)),
                                 static_cast<uint8_t>(TheMatch().LivesForTeam(1)) } };
            net::session::SendEvent(NEVT_MATCH_TIMER_SYNC, ms);
        }

        // End the match when the clock hits 0:00, or a team is out of lives AND all of that
        // team's players are dead. Elimination must hold CONTINUOUSLY for kElimConfirmSeconds:
        // a single-frame health glitch, a packet gap, or the instant a respawn spends the last
        // life must never end a match. MatchExpired() is a latch, so the timer route needs no
        // hysteresis. BeginMatchOver() latches ScoreboardShowing(), so this fires exactly once.
        const bool timeUp = TheMatch().MatchExpired();
        s_blueElimFor = SideEliminated(true) ? (s_blueElimFor + dt) : 0.0f;
        s_redElimFor = SideEliminated(false) ? (s_redElimFor + dt) : 0.0f;
        const bool blueElim = s_blueElimFor >= kElimConfirmSeconds;  // my team wiped
        const bool redElim = s_redElimFor >= kElimConfirmSeconds;  // enemy wiped

        if (!timeUp && !blueElim && !redElim) return;

        // Decide the winning team (0 = Seraphites, 1 = WLF, 2 = draw, -1 = unknown)
        const int myTeam = net::matchmaking::MyTeam();
        int winner = -1;
        if (myTeam >= 0) {
            if (blueElim != redElim) {
                winner = redElim ? myTeam : (1 - myTeam); // the side NOT eliminated wins
            }
            else {
                const int blue = TheMatch().BlueLives();
                const int red = TheMatch().RedLives();
                winner = (blue > red) ? myTeam
                    : (blue < red) ? (1 - myTeam)
                    : MM_WINNER_DRAW;
            }
        }
        TO1_LOG("[MATCH] OVER — timeUp=%d blueElim=%d redElim=%d winner=%d\n",
            timeUp ? 1 : 0, blueElim ? 1 : 0, redElim ? 1 : 0, winner);

        MatchOverEvent mo{ static_cast<int8_t>(winner) };
        net::session::SendEvent(NEVT_MATCH_OVER, mo); // tell every client (carries the winner)
        net::gui2::BeginMatchOver(winner);
    }

} // namespace net::replication
