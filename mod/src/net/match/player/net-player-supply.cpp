#include "engine/core/time/frame.hpp"
#include "net/match/flow/factionlook-core.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/player/net-player-internal.hpp"
#include "net/match/flow/match.hpp"
#include "net-engine.hpp"
#include "net-patches.hpp"
#include "anim.hpp"        // NetClearRemoteAnim -- the clear-then-kill lifetime contract
#include "net-hooks.hpp"  // SetDeathBlowVictim -- lets the death blow past the damage hooks
#include <gameplay/melee/melee.hpp>   // NotifyPuppetGone -- tear down an execution before the process dies
#include "net-matchmaking.hpp"
#include "net-gui2.hpp"
#include "net-debug.hpp"
#include "net-replication.hpp"
#include "net-common.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/character/armor-rig.hpp"
#include "net/social/clan/clanperk.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "net/online/session/net-session.hpp"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>
#include <array>
#include <limits>
#include <format>
#include <string>
#include <random>
#include <cstring>
#include <gameplay/loadout/purchase.hpp>
#include <gameplay/loadout/loadout.hpp>

#undef max


// Supply boxes + pickupable item spawning (split of the former single TU).

namespace {
    using namespace net::match::npdetail;
}

// PICKUPS AND ITEM SPAWNING

void NetPlayers::PollPlayerNeeds()
{
}

void NetPlayers::RequestSpawnItem()
{
    PollPlayerNeeds();
}

int NetPlayers::CalculateItemAmountToSpawn(net::replication::MatchState state)
{
    return (state == net::replication::MatchState::Losing) ? 3 : 0;
}

bool ShouldSpawnHealthKitInBox(net::replication::MatchState matchState)
{
    return ((matchState == net::replication::MatchState::Losing) && (PLAYER::ITEM_QTY(SID("health-kit")) <= 0) && (PLAYER::GET_HEALTH() < 50));
}

// was winmm_patches.py: box-crowbar-ungated. The compiled base hoisted the shared
// `matchState == Losing` test out of both insert gates into one branch, so the crowbar
// insert also stopped whenever the team was not losing. The crowbar insert must not
// depend on that gate: only the health-kit insert keeps it.
bool ShouldSpawnSmokeBombInBox(net::replication::MatchState matchState)
{
    (void)matchState;
    return (PLAYER::ITEM_QTY(SID("health-kit")) <= 2);
}

StringId64 NetPlayers::SpawnPickupableItem(StringId64 itemSID, int quantity, Vector3 pos, Quaternion rot)
{

    StringId64 spawnedItem = ITEM::SPAWN_PICKUP(itemSID, MEMORY::ALLOC_BOUND_FRAME(pos, rot), quantity, 1, 0);

    if (!spawnedItem)
    {
        TO1_LOG("[NetPlayer][ERROR] Failed to spawn '%s'\n", NdGameSdk::Sidbase::StringIdToStringInternal(itemSID));
        return 0;
    }
    else
    {
        TO1_LOG("[NetPlayer][SUCCESS] Spawned '%s' at: %f, %f, %f\n", NdGameSdk::Sidbase::StringIdToStringInternal(itemSID), pos.x, pos.y, pos.z);

        //ENTITY::SET_COLLISION(spawnedItem,true);//simulate gravity
    }

    return spawnedItem;
}

std::vector<std::string> sharedItemSpawnTypes =
{
    "alcohol",
    "binding",
    "blade",
    "canister",
    "explosive",
    "rag",
};

void NetPlayers::SpawnItemsFromSupplyBox(SupplyBox& box)
{

    if (box.itemSpawnPoints.empty())
    {
        TO1_LOG("[NetPlayer] No valid item spawn points found\n");
        return;
    }

    TO1_LOG("[NetPlayer] Detected a total of %d possible spawn points for this box\n", box.itemSpawnPoints.size());

    int itemsToSpawnMin = 3;
    int itemsToSpawnMax = 6;
    int randRange = itemsToSpawnMax - itemsToSpawnMin + 1;
    int itemsToSpawn = rand() % (randRange)+itemsToSpawnMin;

    const int myTeamSlot = net::matchmaking::MyTeam();
    const int enemyTeamSlot = (net::matchmaking::MyTeam() == MM_TEAM_WLF) ? MM_TEAM_SERAPHITES : MM_TEAM_WLF;

    net::replication::MatchState rubberbandingState = net::replication::CalculateRubberbandingTeamState(myTeamSlot, enemyTeamSlot);

    int extraItems = NetPlayers::CalculateItemAmountToSpawn(rubberbandingState); //Add a few items if your team is losing

    itemsToSpawn += extraItems;

    // Don't try to spawn more items than there are spawn locations.
    itemsToSpawn = std::min(
        itemsToSpawn,
        static_cast<int>(box.itemSpawnPoints.size())
    );

    TO1_LOG("[NetPlayer] Spawning a total of %d items\n", itemsToSpawn);

    box.spawnedItems.clear();

    // Add current weapons in use to pool of available item drops

    std::vector<std::string> availableItemSpawnTypes = sharedItemSpawnTypes;

    StringId64 secondaryWeapSid = net::gui2::SecondaryWeaponSid();
    StringId64 secondaryAmmoType = WEAPON::DEFAULT_AMMO_ID(secondaryWeapSid);
    const char* secondaryAmmoTypeName = NdGameSdk::Sidbase::StringIdToStringInternal(secondaryAmmoType);

    availableItemSpawnTypes.push_back(secondaryAmmoTypeName);

    StringId64 primaryWeapSid = net::gui2::PrimaryWeaponSid();

    if (!primaryWeapSid) { //get more chances of getting secondary weapon ammo if no primary equipped
        primaryWeapSid = net::gui2::SecondaryWeaponSid();
    }

    StringId64 primaryAmmoType = WEAPON::DEFAULT_AMMO_ID(primaryWeapSid);
    const char* primaryAmmoTypeName = NdGameSdk::Sidbase::StringIdToStringInternal(primaryAmmoType);

    availableItemSpawnTypes.push_back(primaryAmmoTypeName);

    //shuffle the spawn points order in the vector as to not repeat the same
    //this makes it look like the items spawned 'randomly' without risking choosing the
    //same point in this item spawn wave twice (so that items don't overlap)
    unsigned seedSpawnPoints = std::chrono::system_clock::now().time_since_epoch().count();
    auto rngSpawnPoints = std::default_random_engine{ seedSpawnPoints };
    std::shuffle(std::begin(box.itemSpawnPoints), std::end(box.itemSpawnPoints), rngSpawnPoints);

    //Same as for the spawn points, shuffle once then pick an item from the list
    //so that the same doesn't repeat
    unsigned seedItems = std::chrono::system_clock::now().time_since_epoch().count();
    auto rngItems = std::default_random_engine{ seedItems };
    std::shuffle(std::begin(availableItemSpawnTypes), std::end(availableItemSpawnTypes), rngItems);

    // Insert medkit to index 0
    if (ShouldSpawnHealthKitInBox(rubberbandingState)) availableItemSpawnTypes.insert(availableItemSpawnTypes.begin(), "health-kit");

    // Inser smokebomb to index 1
    if (ShouldSpawnSmokeBombInBox(rubberbandingState)) availableItemSpawnTypes.insert(availableItemSpawnTypes.begin()+1, "crowbar");

    //#TODO: Give purchasable ammo if team is losing and sudden death mode

    int j = 0;

    for (int i = 0; i < itemsToSpawn; ++i)
    {
        int j = i;
        if (j >= availableItemSpawnTypes.size()) j -= availableItemSpawnTypes.size(); //hacky "wrap around" the list if current index is bigger than list

        StringId64 selectedSpawn = box.itemSpawnPoints.at(i);

        uint64_t Loc = LOCATOR::GET_SPAWNER_LOCATOR(selectedSpawn);
        Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(Loc);
        Quaternion rot = LOCATOR::GET_LOCATOR_ROTATION(Loc);

        std::string itemToSpawn = availableItemSpawnTypes.at(j);

        int quantity = 0;

        if (itemToSpawn.find("ammo") != std::string::npos)
        {   //#TODO Remove hacky hardcoded 4 here for actually getting the weapon's current ammo
            quantity = net::replication::CalculateAmmoDrop(4, net::replication::GetAmmoProfileFromAmmoSID(SID(itemToSpawn.c_str())), rubberbandingState);
        }
        else if(itemToSpawn.find("health-kit") != std::string::npos || itemToSpawn.find("smoke-bomb") != std::string::npos)
        {
            quantity = 1;
        }
        else
        {
            quantity = 3; //#TODO #HACK Restore up to 4 again once crafting is available //full ingredient
        }

        if (quantity == 0)
        {
            TO1_LOG("[NetPlayer] Item quantity to spawn is 0, aborting spawning pickup\n");
            continue;
        }

        StringId64 spawnedItem = SpawnPickupableItem(SID(itemToSpawn.c_str()), quantity, pos, rot);

        if (spawnedItem)
        {
            box.spawnedItems.push_back(spawnedItem);
        }
    }
}

//SUPPLY BOXES

void net::player::Tick(float dt)
{
    NetPlayers::UpdateSupplyBoxesInteractBridge();
    NetPlayers::UpdateSupplyBoxes(dt);
}

void net::player::OnMatchLive()
{
    NetPlayers::InitializeSupplyBoxes();

    // The faction look: an own spawn announces this life (ext FlCoreOwnSpawn
    // -> FlCoreMsg -> MSG_FACTION_LOOK broadcast).
    namespace fl = net::match::factionlook::core;
    if (fl::OwnSpawn(fl::g_state, net::session::MySlot(), 0, engine::frame::Ms()) == 1) {
        FactionLookMsg msg{};
        if (fl::Msg(fl::g_state, msg))
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_FACTION_LOOK),
                reinterpret_cast<const uint8_t*>(&msg),
                static_cast<uint8_t>(sizeof msg), kBroadcastSlot);
    }
}

static constexpr float SUPPLY_BOX_REFILL_DELAY = 120.0f; //In seconds. 2 minutes like OG Factions
static constexpr float SUPPLY_BOX_REFILL_MIN_DIST = 15.0f; //In meters, how far away from the box the player needs to be for the timer to count for the refill

void NetPlayers::InitializeSupplyBoxes()
{
    TO1_LOG("[NetPlayer] Initializing Supply Boxes...\n");

    NetPlayers::supplyBoxes.clear();

    // was winmm_patches.py: supplybox-12-cap / supplybox-12-resize / supplybox-12-loop.
    // The base hard-coded 4 in three places (the "capacity > 3" in-place re-init, the resize
    // count and the lookup loop bound). Sizing the vector from one constant drops the shortcut
    // and looks up to1-supplybox-1..12; a box number the level lacks stays an empty entry.
    constexpr int num_boxes = 12;
    NetPlayers::supplyBoxes.resize(num_boxes);

    for (int i = 0; i < num_boxes; ++i)
    {
        SupplyBox& box = NetPlayers::supplyBoxes.at(i);
        std::string boxName = "to1-supplybox-" + std::to_string(i+1);

        StringId64 boxSID = SID(boxName.c_str());

        if (!boxSID) continue; //invalid box name, skipping

        box.boxSID = boxSID;

        for (int j = 0; j < 16; j++) {

            std::string itemSpawnPos = std::format("{}-itempos-{}", boxName, j+1);

            StringId64 spawnPointSid = SID(itemSpawnPos.c_str());;

            if (!spawnPointSid) {
                continue; // skip index since it's no longer valid
            }

            uint64_t Loc = LOCATOR::GET_SPAWNER_LOCATOR(spawnPointSid);
            Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(Loc);

            if (pos.x == 0.0f && pos.y == 0.0 && pos.z == 0.0f) {
                continue; // skip index since it somehow leaked and position is in world origin
            }

            box.itemSpawnPoints.push_back(spawnPointSid);

            TO1_LOG("[NetPlayer] Initialized %s for %s, with pos %llu\n", itemSpawnPos.c_str(), boxName.c_str(), pos);
        }

        box.CreateSupplyBoxInteractable();
        box.EnableSupplyBoxInteraction();

        TO1_LOG("[NetPlayer] Finished Initializing Supply Box %s\n", boxName.c_str());
    }

    if (NetPlayers::supplyBoxes.empty())
    {
        TO1_LOG("[NetPlayer][WARNING] Couldn't find any Supply Boxes spawners to initialize\n");
    }
}

void NetPlayers::UpdateSupplyBoxes(float dt)
{
    if (NetPlayers::supplyBoxes.empty()) return;
    const float now = net::match::Get().NowSec();


    for (SupplyBox& box : NetPlayers::supplyBoxes)
    {
        if (box.opened) {

            if (box.GetDistanceToPlayer() < SUPPLY_BOX_REFILL_MIN_DIST) //If player is too close to the box, we offset the timer to refill to force them to move away from the box
            {
                box.refillTime += dt;
            }
            else //Only try to reset the box if we're far enough away, even if we're past the reset time goal
            {
                if (now >= box.refillTime)
                {
                    NetPlayers::ResetSupplyBox(box);
                }
            }
        }
    }
}

void NetPlayers::ResetSupplyBox(SupplyBox& box)
{
    box.refillTime = -1.0f;
    box.opened = false;
    box.EnableSupplyBoxInteraction();
    ENTITY::ANIMATE(box.boxSID, SID("close"), MEMORY::ALLOC_ARRAY(16, 1, 1)); //reset to closed

    //Despawn items already spawned by box previously
    for (StringId64 item : box.spawnedItems) ENTITY::KILL_ENTITY(item);

    box.spawnedItems = {};
    box.spawnedItems.resize(0);
}

//Interact
void NetPlayers::UpdateSupplyBoxesInteractBridge()
{
    if (NetPlayers::supplyBoxes.empty()) return; //early out if no interactables on the level

    if (!net::gui2::InMatch() || net::gui2::ScoreboardShowing() ||
        net::gui2::PauseMenuOpen() || net::matchmaking::MyTeam() < 0) {
        return;
    }

    NetPlayers::sortedAvailableSupplyBoxes = NetPlayers::supplyBoxes;

    std::sort(NetPlayers::sortedAvailableSupplyBoxes.begin(), NetPlayers::sortedAvailableSupplyBoxes.end(), [](NetPlayers::SupplyBox& lhs, NetPlayers::SupplyBox& rhs)
    {
        float lhs_distance = lhs.GetDistanceToPlayer();
        float rhs_distance = rhs.GetDistanceToPlayer();
        return lhs_distance < rhs_distance;
    });

    NetPlayers::supplyBoxes = NetPlayers::sortedAvailableSupplyBoxes;

    NetPlayers::SupplyBox& winnerBox = NetPlayers::supplyBoxes.front();

    float minDistance = std::numeric_limits<float>::max();
    const float kInteractDistance = 1.5f; //In meters
    float distanceChosenBox = winnerBox.GetDistanceToPlayer();
    bool playerInInteractRadius = distanceChosenBox <= kInteractDistance;

    bool kPressedInteract = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("interact"));
    const bool kIsAiming = PLAYER::IS_AIMING();

    if (kPressedInteract && !kIsAiming && playerInInteractRadius) {
        TO1_LOG("[NetPlayer] Interacted with %s, which is %s\n", NdGameSdk::Sidbase::StringIdToStringInternal(winnerBox.boxSID), winnerBox.opened ? "opened" : "not opened");
        NetPlayers::OpenSupplyBox(winnerBox);
    }
}

void NetPlayers::OpenSupplyBox(SupplyBox& box)
{
    if (box.CanOpenSupplyBox(net::match::Get().NowSec()) == false ) return;

    ENTITY::ANIMATE(box.boxSID, SID("open"), MEMORY::ALLOC_ARRAY(16, 1, 1));

    PLAYER::FORCE_CROUCH();
    ENTITY::ANIMATE(SID("player"), SID("t2r-abby-scav-low-crate-open-start"), MEMORY::ALLOC_ARRAY(16, 4, 1));

    AUDIO::PLAY_SOUND(SID("sfx-t2r-igc-loot-crate-open"));

    box.DisableSupplyBoxInteraction();
    NetPlayers::SpawnItemsFromSupplyBox(box);
    box.opened = true;
    box.refillTime = net::match::Get().NowSec() + SUPPLY_BOX_REFILL_DELAY;
}
