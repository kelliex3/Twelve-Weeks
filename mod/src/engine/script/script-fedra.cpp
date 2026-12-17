#include "engine/script/script.hpp"
#include "engine/core/exec/patterns.hpp"
#include "loader/config.hpp"
#include "sid/sidbase.hpp"
#include "log.hpp"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <unordered_set>


// Actors loaded through MEMORY::LOAD_ACTOR, unloaded by SL::CLEAN_MEMORY.
static std::vector<std::string> loadedActors;

namespace FEDRA
{
    namespace {

        // The engine's look2 record: only the fields this loader reads.
        struct LookAssetList {          // stride 0x10, at +0x90 (T2) / +0xa0 (T1X)
            const void* array;          // +0x00
            uint32_t    count;          // +0x08
            uint32_t    reserved0C;
        };
        static_assert(sizeof(LookAssetList) == 0x10);

        struct LookKitArray {           // +0x190
            uint64_t    count;          // +0x00
            const void* array;          // +0x08
        };
        static_assert(sizeof(LookKitArray) == 0x10);

        struct LookRecord {
            uint8_t        reserved000[0x10];
            const char*    skeletonName;   // +0x10
            uint8_t        reserved018[0x90 - 0x18];
            LookAssetList assetLists[4];   // +0x90  meshes / props / dependents / additional
            uint8_t        reserved0D0[0x190 - 0xd0];
            LookKitArray   kits;           // +0x190
        };
        static_assert(offsetof(LookRecord, skeletonName) == 0x10);
        static_assert(offsetof(LookRecord, assetLists) == 0x90);
        static_assert(offsetof(LookRecord, kits) == 0x190);

        struct KitEntry {               // stride 0x10
            const char* name;           // +0x00
            uint8_t     reserved008[8];
        };
        static_assert(sizeof(KitEntry) == 0x10);

        struct AssetEntry {
            uint8_t     reserved000[0x10];
            const char* name;           // +0x10
        };
        static_assert(offsetof(AssetEntry, name) == 0x10);

        constexpr uint64_t  kMaxKitCount     = 100;
        constexpr uintptr_t kSpawnerLookName = 0x188;
    }

    bool IS_PLAYER_AT_MAIN_MENU()
    {
        return DEBUG::IS_TASK_ACTIVE(SID("project-fedra"), SID("project-fedra-main-menu"));
    }

    bool IS_PLAYER_AT_BASE()
    {
        return DEBUG::IS_TASK_ACTIVE(SID("project-fedra"), SID("fedra-base-fob"));
    }

    std::vector<StringId64> GET_ALL_NPCS()
    {
        std::vector<StringId64> npcList;
        uint64_t getSpawners = SID("all-npcs");
        uint64_t spawnerCount = DC::Call<"darray-count">(getSpawners);

        for (int i = 0; i < spawnerCount; i++) {
            uint64_t spawnerAddr = DC::Call<"darray-at">(getSpawners, i);
            StringId64 spawnerSid = *(StringId64*)spawnerAddr;
            npcList.push_back(spawnerSid);
        }

        return npcList;
    }

    std::vector<StringId64> GET_ALL_ENEMIES()
    {
        std::vector<StringId64> enemyList;
        uint64_t getSpawners = SID("all-enemy-npcs");
        uint64_t spawnerCount = DC::Call<"darray-count">(getSpawners);

        for (int i = 0; i < spawnerCount; i++) {
            uint64_t spawnerAddr = DC::Call<"darray-at">(getSpawners, i);
            StringId64 spawnerSid = *(StringId64*)spawnerAddr;
            enemyList.push_back(spawnerSid);
        }

        return enemyList;
    }

    std::vector<StringId64> GET_ALL_BUDDIES()
    {
        std::vector<StringId64> enemyList;
        uint64_t getSpawners = SID("all-buddy-npcs");
        uint64_t spawnerCount = DC::Call<"darray-count">(getSpawners);

        for (int i = 0; i < spawnerCount; i++) {
            uint64_t spawnerAddr = DC::Call<"darray-at">(getSpawners, i);
            StringId64 spawnerSid = *(StringId64*)spawnerAddr;
            enemyList.push_back(spawnerSid);
        }

        return enemyList;
    }

    void SWAP_LOOK_ID(StringId64 lookId)
    {
        DC::Call<"player-swap-look-id">(lookId, 1, 1);
    }

    // Cache to prevent loading the same look multiple times in one call chain
    static std::unordered_set<std::string> loadedLooks;
    static std::unordered_set<std::string> allLookNames;
    static bool lookListInitialized = false;

    void InitializeLookList() {
        if (lookListInitialized) {
            return;
        }

        // Read the look list file (one data dir for every config -- see dist/README.md)
        std::ifstream lookListFile(PROJECT_DATA_DIR "/t2r-looks.txt");
        if (!lookListFile.is_open()) {
            TO1_LOG("WARNING: Could not open t2r-looks.txt to initialize look list\n");
            return;
        }

        std::string lookName;
        while (std::getline(lookListFile, lookName)) {
            // Trim whitespace and skip empty lines
            lookName.erase(0, lookName.find_first_not_of(" \t\r\n"));
            lookName.erase(lookName.find_last_not_of(" \t\r\n") + 1);

            if (!lookName.empty()) {
                allLookNames.insert(lookName);
            }
        }

        lookListFile.close();
        lookListInitialized = true;
        TO1_LOG("Initialized look list with %zu looks\n", allLookNames.size());
    }

    // Static cache for valid actors from actor97.txt
    static std::unordered_set<std::string> validActors;
    static bool validActorsLoaded = false;

    // Helper function to load the valid actors list (called once)
    void LoadValidActorsList() {
        if (validActorsLoaded) return;

        std::ifstream file("build/pc/main/actor97.txt");
        if (!file.is_open()) {
            TO1_LOG("WARNING: Could not open build/pc/main/actor97.txt\n");
            validActorsLoaded = true; // Mark as loaded to avoid repeated attempts
            return;
        }

        std::string line;
        while (std::getline(file, line)) {
            // Trim trailing whitespace/carriage returns
            while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t')) {
                line.pop_back();
            }
            if (!line.empty()) {
                validActors.insert(line);
            }
        }

        file.close();
        validActorsLoaded = true;
        TO1_LOG("Loaded %zu valid actors from actor97.txt\n", validActors.size());
    }

    void LOAD_LOOK_ASSETS(const std::string& lookName, bool isRootCall) {
        // Initialize the look list on first call
        if (!lookListInitialized) {
            InitializeLookList();
        }

        // Load the valid actors list on first call
        LoadValidActorsList();

        // Clear cache on root call
        if (isRootCall) {
            loadedLooks.clear();
        }

        // Skip if already loaded in this chain
        if (loadedLooks.contains(lookName)) {
            return;
        }
        loadedLooks.insert(lookName);

        // Get the look pointer from game memory
        DcValue* lookPtrReturn = DcManager::LookupInModule(SID(lookName.c_str()), SID("look2/characters"));
        if (!lookPtrReturn || !lookPtrReturn->val[0]) {
            lookPtrReturn = DcManager::LookupInModule(SID(lookName.c_str()), SID("look2/animals"));
        }


        if (!lookPtrReturn || !lookPtrReturn->val[0]) {
            TO1_LOG("WARNING: Look '%s' not found in game memory\n", lookName.c_str());
            return;
        }

        uint64_t lookPtr = lookPtrReturn->val[0];

        // Helper lambda to load a package
        auto loadPackage = [](const std::string& pakName) {
            if (!MEMORY::LOAD_ACTOR(pakName.c_str(), AssetType::Actor, false)) {
                TO1_LOG("WARNING: Failed to load package '%s'\n", pakName.c_str());
                return false;
            }
            return true;
            };

        // Helper lambda to safely read a null-terminated string from memory
        auto readString = [](uintptr_t ptr) -> std::string {
            if (!ptr) return "";
            try {
                return std::string((const char*)ptr);
            }
            catch (...) {
                return "";
            }
            };

        const auto* look = reinterpret_cast<const LookRecord*>(lookPtr);

        // Load the skeleton first
        std::string skelName = readString(reinterpret_cast<uintptr_t>(look->skeletonName));

        if (!skelName.empty()) {
            //TO1_LOG("Loading skeleton: %s\n", skelName.c_str());
            loadPackage(skelName);
        }
        else {
            //TO1_LOG("WARNING: No skeleton found for look '%s'\n", lookName.c_str());
        }

        // Load Kits after skeleton
        const uint64_t kitCount = look->kits.count;
        const auto* kitArray = reinterpret_cast<const KitEntry*>(look->kits.array);

        if (kitArray && kitCount > 0 && kitCount < kMaxKitCount) { // Sanity check on count
            for (uint64_t i = 0; i < kitCount; i++) {
                std::string kitName = readString(reinterpret_cast<uintptr_t>(kitArray[i].name));

                if (!kitName.empty()) {
                    //TO1_LOG("Loading kit: %s\n", kitName.c_str());
                    loadPackage(kitName);
                }
            }
        }

        // Process each asset type (Meshes, Props, Dependents, AdditionalDependents)
        for (int assetType = 0; assetType < 4; assetType++) {
            const LookAssetList& list = look->assetLists[assetType];
            const auto* assets = reinterpret_cast<const AssetEntry* const*>(list.array);
            if (!assets || list.count == 0) {
                continue;
            }

            // Iterate through assets in this list
            for (uint32_t i = 0; i < list.count; i++) {
                const AssetEntry* asset = assets[i];
                if (!asset) {
                    continue;
                }

                std::string assetName = readString(reinterpret_cast<uintptr_t>(asset->name));

                if (assetName.empty()) {
                    continue;
                }

                // Check if this asset name is in our look list
                if (allLookNames.contains(assetName)) {
                    // If this asset is the current look we're processing, just load it as a package
                    if (assetName == lookName) {
                        //TO1_LOG("Loading asset (self-reference): %s\n", assetName.c_str());
                        if (validActors.contains(assetName)) {
                            loadPackage(assetName);
                        }
                        else {
                            //TO1_LOG("Skipping asset '%s' - not in actor97.txt\n", assetName.c_str());
                        }
                    }
                    // Otherwise, recursively load the referenced look
                    else {
                        //TO1_LOG("Loading referenced look: %s\n", assetName.c_str());
                        LOAD_LOOK_ASSETS(assetName, false);
                    }
                }
                else {
                    // Load as regular asset package only if it exists in actor97.txt
                    if (validActors.contains(assetName)) {
                        loadPackage(assetName);
                    }
                    else {
                        //TO1_LOG("Skipping asset '%s' - not in actor97.txt\n", assetName.c_str());
                    }
                }
            }
        }
    }

    // The shared spawn-player method: place the model-changer spawner at the
    // wanted transform with `lookId`, then spawn. NOTE: starlight-mod-menu
    // level must be loaded in memory for this to work.
    void SPAWN_PLAYER_AT(const char* lookId, Vector3 position, Quaternion rotation)
    {
        Spawner* spawner = ENTITY::GET_SPAWNER("starlight-model-changer");
        if (!spawner) return;

        spawner->m_pos = position;
        spawner->m_posW = 0.0f;
        spawner->m_rot = rotation;

        std::strcpy(reinterpret_cast<char*>(reinterpret_cast<uintptr_t>(spawner) + kSpawnerLookName), lookId);

        DC::Call<"spawn-player">(MEMORY::ALLOC_SPAWN_PLAYER(SID("starlight-model-changer")), 0);
    }

    void CHANGE_MODEL(const char* lookId)
    {
        Transform playerTransform = LOCATOR::GET_TRANSFORM(SID("player"));
        SPAWN_PLAYER_AT(lookId, playerTransform.Position, playerTransform.Rotation);
    }
}

