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

namespace DcManager
{
    uint64_t ScriptPrintAddr = 0;
    uintptr_t SkeletonOverrideAddr1 = 0;
    uintptr_t SkeletonOverrideAddr2 = 0;

    INIT_FUNCTION_PTR(Lookup_);
    const DcValue* Lookup(StringId64 Hash)
    {
        always_assert(DcManager::Lookup_ == nullptr, "Function pointer was not set!");
        return Lookup_(Hash, nullptr);
    }

    INIT_FUNCTION_PTR(LookupInModule_);
    DcValue* LookupInModule(StringId64 Symbol, StringId64 Module)
    {
        always_assert(DcManager::LookupInModule_ == nullptr, "Function pointer was not set!");
        return LookupInModule_(Symbol, Module);
    }

    INIT_FUNCTION_PTR(LoadActorByName_);
    bool LoadActorByName(char const* pActorName, AssetType pAssetType, bool sync)
    {
        always_assert(DcManager::LoadActorByName_ == nullptr, "LoadActorByName missing function pointer");
        return LoadActorByName_(pActorName, pAssetType, sync);
    }

    INIT_FUNCTION_PTR(UnloadActorByName_);
    void UnloadActorByName(char const* pActorName)
    {
        always_assert(DcManager::UnloadActorByName_ == nullptr, "UnloadActorByName missing function pointer");
        UnloadActorByName_(pActorName);
    }

    INIT_FUNCTION_PTR(LoadLevelSet_);
    void LoadLevelSet(char const* levelSetName) {
        always_assert(DcManager::LoadLevelSet_ == nullptr, "LoadLevelSet missing function pointer");
        LoadLevelSet_(levelSetName);
    }

    struct LookupContext
    {
        StringId64* args;
        int argCount;
        int currentArg;
    };

    INIT_FUNCTION_PTR(LookupObject_);
    uint64_t LookupObject(StringId64 nameHash)
    {
        StringId64 argsArray[1] = { nameHash };

        LookupContext ctx;
        ctx.args = argsArray;
        ctx.argCount = 1;
        ctx.currentArg = 0;

        return LookupObject_(&ctx, 1, 1);
    }
}

// A script float argument is the 32 float bits zero-extended into a value slot.
// std::bit_cast is the well-defined way to reinterpret the bits (no aliasing UB,
// and it can't over-read the way a uint64_t* cast on a 4-byte float would).
float floatFromUint64(uint64_t value) {
    return std::bit_cast<float>(static_cast<uint32_t>(value));
}

namespace DC
{
    uint64_t CallRaw(StringId64 funcHash, int argCount, DcValue& args)
    {
        const DcValue* rec = DcManager::Lookup(funcHash);
        if (!rec || !rec->val[SCRIPT_FUNC_INDEX])
            return -1;
        using Fn = DcValue (*)(int, DcValue*, uint64_t);
        const auto fn = reinterpret_cast<Fn>(rec->val[SCRIPT_FUNC_INDEX]);
        return fn(argCount, &args, 0).val[0];
    }

}

namespace PADINPUT
{
    bool JOYPAD_COMMAND_ACTIVE(StringId64 command)
    {
        return DC::Call<"joypad-command-active?">(command);
    }
}

namespace MEMORY
{
    uint64_t ALLOC_VECTOR(Vector3 xyz)
    {
        return DC::Call<"alloc-vector">(xyz.x, xyz.y, xyz.z, 1.0f, 0);
    }

    uint64_t ALLOC_QUATERNION(Quaternion xyzw)
    {
        return DC::Call<"alloc-quat">(xyzw.x, xyzw.y, xyzw.z, xyzw.w, 0);
    }

    uint64_t ALLOC_BOUND_FRAME(Vector3 xyz, Quaternion xyzw)
    {
        return DC::Call<"alloc-bound-frame">(MEMORY::ALLOC_VECTOR(xyz), MEMORY::ALLOC_QUATERNION(xyzw), 0, 0, 0);
    }

    uint64_t ALLOC_BOUND_FRAME_OBJECT(uint64_t objectA, uint64_t objectB, int unk_0)
    {   
        uint64_t Loc = LOCATOR::GET_LOCATOR(objectA);
        Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(Loc);
        Quaternion rot = LOCATOR::GET_LOCATOR_ROTATION(Loc);

        return DC::Call<"alloc-bound-frame">(MEMORY::ALLOC_VECTOR(pos), MEMORY::ALLOC_QUATERNION(rot), objectB, unk_0, 0);
    }

    uint64_t ALLOC_ARRAY(uint64_t unkFlag1, uint64_t unkFlag2, uint64_t unkFlag3)
    {
        return DC::Call<"#%alloc-array">(SID("single-frame"), unkFlag1, unkFlag2, unkFlag3);
    }

    uint64_t ALLOC_STRING(const char* text)
    {
        uint64_t arrayPointer = MEMORY::ALLOC_ARRAY(0x23, 2, 1);
        char* memoryAddress = reinterpret_cast<char*>(arrayPointer);
        std::strcpy(memoryAddress, text);
        return arrayPointer;
    }

    uint64_t ALLOC_POINT(float x, float y, float z, float w)
    {
        return DC::Call<"alloc-point">(x, y, z, w);
    }

    uint64_t ALLOC_COLOR(float r, float g, float b, float a)
    {
        return DC::Call<"alloc-color">(r, g, b, a, 0);
    }

    uint64_t NEW_BOXED_VALUE(BoxedValueType type, uint64_t value)
    {
        return DC::Call<"new-boxed-value">(type, value);
    }

    uint64_t ALLOC_SPAWN_PLAYER(StringId64 spawner)
    {
        uint64_t arrayPointer = MEMORY::ALLOC_ARRAY(0x23, 2, 1);
        unsigned char* memoryAddress = reinterpret_cast<unsigned char*>(arrayPointer);

        unsigned char bytes[] = {
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xB9, 0x7E, 0x3B, 0xB0, 0xFA, 0x80, 0x45,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x3F, 0x26, 0x4A, 0x75, 0xF0, 0xE8, 0xC1, 0x7B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x7F, 0x74, 0xDF, 0x48, 0x7D, 0xC7, 0x26, 0xB3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x39, 0xEA, 0xD4, 0x37, 0x3E, 0xC1, 0x0F, 0x1F, 0x02, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0xBF, 0x0A, 0xD7,
            0x23, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x78, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        };

        std::memcpy(memoryAddress, bytes, sizeof(bytes));

        *reinterpret_cast<uint64_t*>(memoryAddress + 0x8) = spawner; // player spawn point
        *reinterpret_cast<uint64_t*>(memoryAddress + 0x40) = spawner; // camera spawn point

        return arrayPointer;
    }

    bool LOAD_ACTOR(const char* actorName, AssetType assetType, bool sync)
    {
        bool load = DcManager::LoadActorByName(actorName, assetType, sync);
        if (load)
            loadedActors.push_back(actorName);
        return load;
    }

    void UNLOAD_ACTOR(const char* actorName)
    {
        DcManager::UnloadActorByName(actorName);
    }

    void LOAD_LEVEL_SET(char const* levelSetName)
    {
        DcManager::LoadLevelSet(levelSetName);
    }

    void LOAD_LEVEL(char const* levelName)
    {
        DC::Call<"load-level">(MEMORY::ALLOC_STRING(levelName));
    }

    void UNLOAD_LEVEL(char const* levelName)
    {
        DC::Call<"unload-level">(MEMORY::ALLOC_STRING(levelName));
    }

}

namespace engine
{
    bool InitScript(HMODULE gameModule)
    {

                DcManager::Lookup_ = (DcManager::Lookup__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::ScriptManager_Lookup);

                DcManager::LookupInModule_ = (DcManager::LookupInModule__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::ScriptManager_LookupInModule);

                DcManager::LoadActorByName_ = (DcManager::LoadActorByName__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::LoadActorByName);

                DcManager::UnloadActorByName_ = (DcManager::UnloadActorByName__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::UnloadActorByName);

                DcManager::LoadLevelSet_ = (DcManager::LoadLevelSet__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::LoadLevelSet);

                DcManager::LookupObject_ = (DcManager::LookupObject__ptr)Utility::FindAndPrintPattern(gameModule, Patterns::LookupObject);

                DcManager::SkeletonOverrideAddr1 = Utility::FindAndPrintPattern(gameModule, Patterns::SkelOverrideHook_1);

                DcManager::SkeletonOverrideAddr2 = Utility::FindAndPrintPattern(gameModule, Patterns::SkelOverrideHook_2);

        if (!DcManager::Lookup_ || !DcManager::LookupInModule_ ||
            !DcManager::SkeletonOverrideAddr1 || !DcManager::SkeletonOverrideAddr2) {
            TO1_LOG("[script] FATAL: core DC patterns not found.\n");
            return false;
        }

        if (!DcManager::LoadActorByName_)
            TO1_LOG("[script] WARNING: LoadActorByName pattern not found.\n");
        if (!DcManager::UnloadActorByName_)
            TO1_LOG("[script] WARNING: UnloadActorByName pattern not found.\n");
        if (!DcManager::LoadLevelSet_)
            TO1_LOG("[script] WARNING: LoadLevelSet pattern not found.\n");
        if (!DcManager::LookupObject_)
            TO1_LOG("[script] WARNING: LookupObject pattern not found.\n");

        return true;
    }
}

