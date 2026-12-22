#include "engine/script/script.hpp"
#include "engine/core/math.hpp"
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

namespace LOCATOR
{
    uintptr_t GET_LOCATOR(StringId64 entity)
    {
        return DC::Call<"get-object-locator">(entity);
    }

    uintptr_t GET_JOINT_LOCATOR(StringId64 entity, StringId64 joint)
    {
        return DC::Call<"get-joint-locator">(entity, joint);
    }

    uintptr_t GET_SPAWNER_LOCATOR(StringId64 entity)
    {
        return DC::Call<"get-spawner-locator">(entity, 1);
    }

    float GET_LOCATOR_DISTANCE(uintptr_t locator1, uintptr_t locator2)
    {
        return floatFromUint64(DC::Call<"get-locator-distance">(locator1, locator2));
    }

    Vector3 GET_LOCATOR_POSITION(uintptr_t locator)
    {
        return *DC::Call<"get-locator-position", Vector3>(locator);
    }

    uintptr_t GET_LOCATOR_POSITION_PTR(uintptr_t locator)
    {
        return DC::Call<"get-locator-position">(locator);
    }

    Vector3 GET_POSITION_IN_FRONT_OF(StringId64 entity, float distanceInFront)
    {
        Transform objTransform = LOCATOR::GET_TRANSFORM(entity);

        const float axis[3] = { 0.0f, 0.0f, 1.0f };
        float forward[3];
        engine::math::QRotate(&objTransform.Rotation.x, axis, forward);
        return {
            objTransform.Position.x + forward[0] * distanceInFront,
            objTransform.Position.y + forward[1] * distanceInFront,
            objTransform.Position.z + forward[2] * distanceInFront
        };
    }

    Quaternion GET_LOCATOR_ROTATION(uintptr_t locator)
    {
        return *DC::Call<"get-locator-rotation", Quaternion>(locator);
    }

    Transform GET_TRANSFORM(StringId64 entity)
    {
        uintptr_t locator = LOCATOR::GET_LOCATOR(entity);
        Vector3 position = LOCATOR::GET_LOCATOR_POSITION(locator);
        Quaternion rotation = LOCATOR::GET_LOCATOR_ROTATION(locator);
        Transform transform(position, rotation);
        return transform;
    }

    void SET_OBJECT_LOCATOR(StringId64 entity, uintptr_t locatorOrBoundFrame)
    {
        DC::Call<"set-object-locator">(entity, locatorOrBoundFrame);
    }

    uintptr_t OFFSET_LOCATOR(uintptr_t locator, uintptr_t offset)
    {
        return DC::Call<"offset-locator">(locator, offset);
    }

    void SET_LOCATOR_POSITION(uintptr_t locator, uintptr_t point)
    {
        DC::Call<"set-locator-position">(locator, point);
    }

    uintptr_t KICK_RAYCAST(uintptr_t castFrom, uintptr_t castFromOffset, StringId64 castTowards, uint64_t unkInt)
    {
        return DC::Call<"kick-raycast">(castFrom, castFromOffset, castTowards, unkInt);
    }

    uint64_t CAMERA_THROUGH_RETICLE_LOCATOR()
    {
        return DC::Call<"camera-through-reticle-locator">();
    }

    uint64_t KICK_SPHERECAST(uint64_t start, uint64_t end, float radius, StringId64 ignore, uint32_t mask)
    {
        return DC::Call<"kick-spherecast">(start, end, radius, ignore, mask);
    }

    uint64_t WAIT_GET_OBJECT(uint64_t job)
    {
        return DC::Call<"wait-raycast-get-object">(job);
    }

    uintptr_t GET_CAST_LOCATOR(uintptr_t raycast)
    {
        return DC::Call<"get-cast-locator">(raycast);
    }

    bool IS_WITHIN_RADIUS(const Vector3& pointToCheck, const Vector3& center, double radius)
    {
        double dx = pointToCheck.x - center.x;
        double dy = pointToCheck.y - center.y;
        double dz = pointToCheck.z - center.z;
        return (dx * dx + dy * dy + dz * dz) <= (radius * radius);
    }
}

namespace OBJECT
{
    const char* GET_ART_GROUP(StringId64 entity)
    {
        const char* result = NdGameSdk::Sidbase::StringIdToStringInternal(DC::Call<"get-art-group">(entity));
        return result;
    }

    const char* GET_OBJECT_SKELETON(StringId64 entity)
    {
        const char* result = NdGameSdk::Sidbase::StringIdToStringInternal(DC::Call<"get-object-skeleton">(entity));
        return result;
    }

    const char* GET_OBJECT_ANIM(StringId64 entity)
    {
        StringId64 anim = DC::Call<"get-object-anim">(entity, 1);
        if (anim)
        {
            return NdGameSdk::Sidbase::StringIdToStringInternal(anim);
        }
        else
        {
            return "";
        }
    }

    const char* GET_OBJECT_ANIM_STATE(StringId64 entity)
    {
        StringId64 anim = DC::Call<"get-object-anim-state">(entity);
        if (anim)
        {
            return NdGameSdk::Sidbase::StringIdToStringInternal(anim);
        }
        else
        {
            return "";
        }
    }

    const char* GET_OBJECT_GESTURE(StringId64 entity)
    {
        StringId64 anim = DC::Call<"get-currently-playing-gesture">(entity, 0xFFFFFFFFFFFFFFFF);
        if (anim)
        {
            return NdGameSdk::Sidbase::StringIdToStringInternal(anim);
        }
        else
        {
            return "";
        }
    }

    StringId64 GET_OBJECT_ANIM_SID(StringId64 entity)
    {
        return DC::Call<"get-object-anim">(entity, 1);
    }

    StringId64 GET_OBJECT_ANIM_STATE_SID(StringId64 entity)
    {
        return DC::Call<"get-object-anim-state">(entity);
    }

    void HIGHLIGHT(StringId64 object, float r, float g, float b, float a)
    {
        DC::Call<"object-highlight">(object, 0, MEMORY::ALLOC_COLOR(r, g, b, a));
    }

}

namespace ENTITY
{
    Spawner* GET_SPAWNER(const char* spawnerName)
    {
        return DC::Call<"get-spawner", Spawner>(SID(spawnerName));
    }

    StringId64 SPAWN_OBJECT(StringId64 object, StringId64 processType)
    {
        return DC::Call<"spawn-object">(object, processType, 0, 0, 1, 0, 0, 0, 0);
    }

    uint64_t SPAWN_EXPLOSION(StringId64 explosionId, Vector3 position)
    {
        return DC::Call<"spawn-explosion">(MEMORY::ALLOC_VECTOR(position), explosionId, 0, 0, -1.0f, 0, 0, 0, 0);
    }

    StringId64 SPAWN_ENTITY(StringId64 spawnerName, Vector3 position, Quaternion rotation, StringId64 customLook)
    {
        StringId64 objectSID = DC::Call<"spawn-entity-at-with-look">(spawnerName, MEMORY::ALLOC_BOUND_FRAME(position, rotation), customLook);
        return objectSID;
    }

    StringId64 SPAWN(StringId64 spawnerName)
    {
        return DC::Call<"spawn-entity">(spawnerName, uint64_t{ 0 }, uint64_t{ 0 });
    }

    void SEND_EVENT(StringId64 event, StringId64 entity)
    {
        DC::Call<"send-event">(event, entity);
    }

    void SEND_EVENT(StringId64 event, StringId64 entity, uint64_t boxedValue)
    {
        DC::Call<"send-event">(event, entity, boxedValue);
    }

    void PRINT_ENTITY_INFO(StringId64 entity)
    {
        DC::Call<"entity-info->string">(entity);
    }

    bool KILL_ENTITY(StringId64 entity)
    {
        if (DC::Call<"entity-exists?">(entity))
            return DC::Call<"kill-entity-and-bound-entities">(entity);
        else
        {
            TO1_LOG("ERROR: Cannot kill process, entity does not exist.\n");
            return false;
        }
    }

    float GET_HEALTH(StringId64 entity)
    {
        uint64_t entityHealth = DC::Call<"get-object-health">(entity);
        return floatFromUint64(entityHealth);
    }

    void SET_HEALTH(StringId64 entity, float health)
    {
        DC::Call<"set-object-health">(entity, health);
    }

    uint64_t ANIMATE(StringId64 entity, StringId64 animation, uint64_t allocArray)
    {
        return DC::Call<"animate_">(entity, animation, allocArray);
    }

    uint64_t REMOVE_WEAPON(StringId64 weapon)
    {
        return DC::Call<"remove-player-weapon">(weapon);
    }

    void SET_VISIBLE(StringId64 entity, bool visible)
    {
        DC::Call<"set-visible">(entity, visible);
    }

    void SET_SCALE(StringId64 entity, float scale)
    {
        DC::Call<"set-uniform-scale">(entity, scale);
    }

    void SET_COLLISION(StringId64 entity, bool collision)
    {
        if (collision)
            SEND_EVENT(SID("physicalize"), entity);
        else
            ENTITY::SEND_EVENT(SID("unphysicalize"), entity, DC::Call<"new-boxed-value">(7, 0));
    }

    const char* GET_PROCESS_TYPE(StringId64 entity)
    {
        return NdGameSdk::Sidbase::StringIdToStringInternal(DC::Call<"process-get-type">(entity));
    }

    void SET_UNSHOOTABLE(StringId64 entity, bool unshootable)
    {
        DC::Call<"set-is-unshootable">(entity, unshootable);
    }

    bool DOES_EXIST(StringId64 entity)
    {
        return DC::Call<"entity-exists?">(entity);
    }

    uint64_t IS_DEAD(StringId64 entity)
    {
        return DC::Call<"character-is-dead?">(entity);
    }

    void ATTACH(StringId64 childEntity, StringId64 parentEntity, StringId64 attachPoint)
    {
        DC::Call<"attach">(childEntity, parentEntity, attachPoint, 0);
    }

    void SET_INSTANCE_FLAG_HERO(StringId64 instance, uint64_t hero)
    {
        DC::Call<"set-instance-flag-hero">(instance, hero);
    }
}

namespace ANIMATION
{
    // The engine exposes animate_ under both namespaces; one implementation.
    uint64_t ANIMATE(StringId64 entity, StringId64 animation, uint64_t allocArray)
    {
        return ENTITY::ANIMATE(entity, animation, allocArray);
    }

    uint64_t GESTURE(StringId64 entity, StringId64 gesture)
    {
        return DC::Call<"gesture_">(entity, gesture, DC::Call<"alloc-gesture-play-params">());
    }

    uint64_t GET_PHASE(StringId64 entity, uint32_t layer, StringId64 clip)
    {
        return DC::Call<"get-animation-phase">(entity, layer, clip);
    }

    void SET_PHASE(StringId64 entity, uint32_t layer, float phase, StringId64 clip)
    {
        uint64_t b[4] = { entity, 0, layer, clip };
        std::memcpy(&b[1], &phase, sizeof phase);
        DC::Call<"set-animation-phase">(4, b);
    }

    uint64_t GET_DURATION(StringId64 entity, StringId64 clip)
    {
        return DC::Call<"get-animation-duration">(entity, clip);
    }
}

namespace TIME
{
    bool IS_GAME_PAUSED()
    {
        return DC::Call<"game-paused?">(0);
    }

    float GET_DELTA_TIME()
    {
        uint64_t deltaTime = DC::Call<"get-delta-time">();
        return floatFromUint64(deltaTime);
    }

    void SET_CLOCK_MULTIPLIER(float scale)
    {
        DC::Call<"set-clock-multiplier/f">(scale, 1);
    }
}

namespace RENDER
{
    float GET_SETTING_VALUE_FLOAT(StringId64 key)
    {
        return floatFromUint64(DC::Call<"get-render-setting-value-float">(key));
    }
}

namespace PLAYER
{
    uint64_t GET_FLASHLIGHT()
    {
        return DC::Call<"get-player-flashlight">();
    }

    bool IS_IN_STATE(StringId64 state)
    {
        return DC::Call<"player-in-state?">(state);
    }

    uint64_t IS_PRONE(uint64_t arg)
    {
        return DC::Call<"player-is-prone?">(arg);
    }

    uint64_t GET_WEAPON_ID()
    {
        return DC::Call<"get-player-weapon-id">();
    }

    uint64_t IS_SPRINTING()
    {
        return DC::Call<"player-is-sprinting?">(1ull);
    }

    uint64_t SET_SPRINT_TYPE(StringId64 type)
    {
        return DC::Call<"set-sprint-type">(type);
    }

    uint64_t IS_FIRING()
    {
        return DC::Call<"player-is-firing?">();
    }

    uint64_t DRAW_WEAPON_BY_NAME(StringId64 weapon, float blend)
    {
        return DC::Call<"player-draw-weapon-by-name">(weapon, blend);
    }

    int GET_HEALTH()
    {
        return DC::Call<"get-player-health">();
    }

    int GET_MAX_HEALTH()
    {
        return 100; //DC::Call<"get-object-max-health">();
    }

    void SET_HEALTH(int health)
    {
        DC::Call<"set-player-health">(health);
    }

    float GET_HEAL_PROGRESS()
    {
        uint64_t raw = DC::Call<"player-get-heal-progress">();
        return floatFromUint64(raw);
    }

    uint64_t ITEM_QTY(StringId64 item)
    {
        return DC::Call_V2<"player-inventory-get-item-quantity">(item);
    }

    void GIVE_ITEM(StringId64 item, uint64_t count)
    {
        DC::Call_V2<"player-inventory-add-item-quantity">(item, count, 0);
    }

    void GIVE_WEAPON(StringId64 weapon, uint64_t ammo, uint64_t a2, uint64_t draw)
    {
        DC::Call<"give-player-weapon">(weapon, ammo, a2, draw);
    }

    void SET_TOTAL_AMMO(StringId64 weapon, uint64_t ammo)
    {
        DC::Call<"set-total-ammo">(weapon, ammo);
    }

    uint64_t FORCE_CROUCH()
    {
        return DC::Call<"player-force-crouch">();
    }
}

namespace CAMERA
{
    const Vector3* GET_DIR_THROUGH_RETICLE()
    {
        return DC::Call<"camera-get-dir-through-reticle", const Vector3>();
    }

    uint64_t GET_CAMERA_LOCATOR()
    {
        return DC::Call<"camera-locator">(0);
    }

    uint64_t CANCEL_AIM_OVERRIDE()
    {
        return DC::Call<"camera-cancel-aim-override">();
    }

    uint64_t AIM_OVERRIDE_DIRECTION(float yawDeg, float pitchDeg)
    {
        return DC::Call<"camera-aim-override-direction">(yawDeg, pitchDeg);
    }

    float GET_FOV_DEGREES()
    {
        const DC::DcAnswer ans{ DC::Call<"camera-get-fov-degrees">() };
        return ans.Valid() ? ans.F32() : 0.0f;
    }

    void SET_OVERLAY(StringId64 overlay)
    {
        DC::Call<"camera-set-overlay">(overlay);
    }

    void OVERRIDE_FOV(float fov)
    {
        DC::Call<"override-fov">(fov);
    }

    void SET_CAMERA_POSITION(Vector3 pos, Quaternion rot)
    {
        DC::Call<"debug-set-camera-position/f">(MEMORY::ALLOC_BOUND_FRAME(pos, rot));
    }
}

namespace GAMEPLAY
{
    bool IS_ANY_ENEMY_NEARBY(uintptr_t locator, float radius)
    {
        uint64_t enemyArray = SID("all-enemy-npcs");
        uint64_t enemyCount = DC::Call<"darray-count">(enemyArray);
        for (uint64_t i = 0; i < enemyCount; i++) {
            uint64_t enemyAddr = DC::Call<"darray-at">(enemyArray, i);
            uint64_t enemySid = *(uint64_t*)enemyAddr;

            if (LOCATOR::GET_LOCATOR_DISTANCE(locator, LOCATOR::GET_LOCATOR(enemySid)) <= radius)
                return true;
        }

        return false;
    }
}

namespace LEVEL
{
    uint64_t IS_LOADED(StringId64 level)
    {
        return DC::Call<"is-level-loaded?">(level);
    }

    uint64_t WANT_FULLY_SPAWNED()
    {
        return LEVEL::WANT_FULLY_SPAWNED();
    }
}

namespace NPC
{
    const char* GET_FACTION_NAME(StringId64 npc)
    {
        return NdGameSdk::Sidbase::StringIdToStringInternal(DC::Call<"fact-symbol">(npc, SID("faction"), 1, 0));
    }

    Faction GET_FACTION_ID(StringId64 npc)
    {
        return (Faction)DC::Call<"npc-get-faction-id">(npc);
    }

    bool CAN_SEE(StringId64 npc, StringId64 target)
    {
        return DC::Call<"npc-can-see?">(npc, target);
    }

    void START_SEARCH(Faction faction)
    {
        DC::Call<"npc-start-search">(faction);
    }

    void SET_FACTION_ID(StringId64 npc, Faction faction)
    {
        DC::Call<"set-object-faction">(npc, faction);
    }

    void HIGHLIGHT(StringId64 npc, float r, float g, float b, float a)
    {
        DC::Call<"character-highlight">(npc, 0, MEMORY::ALLOC_COLOR(r, g, b, a));
    }

    uint64_t CLEAR_LOOK_AT(StringId64 npc)
    {
        return DC::Call<"npc-clear-look-at">(npc);
    }

    bool IS_ALIVE(StringId64 npc)
    {
        return DC::Call<"npc-alive?">(npc);
    }
    uint64_t TELEPORT_TO(StringId64 npc, uint64_t boundFrame)
    {
        return DC::Call<"npc-teleport-to">(npc, boundFrame);
    }

    void GIVE_WEAPON(StringId64 npc, StringId64 weapon, int ammo, int keep)
    {
        DC::Call<"npc-give-weapon">(npc, weapon, ammo, keep);
    }

    uint64_t SET_SCRIPT_MODE(StringId64 npc, uint64_t mode, uint64_t arg)
    {
        return DC::Call<"npc-set-script-mode">(npc, mode, arg);
    }

}

namespace MELEE
{
    uint64_t ABORT_ACTION(StringId64 entity)
    {
        return DC::Call<"abort-melee-action">(entity);
    }

    uint64_t IN_ATTACK(StringId64 entity)
    {
        return DC::Call<"character-in-melee-attack?">(entity);
    }

    const char* GET_CURRENT_MELEE_ACTION_NAME(StringId64 entity)
    {
        return NdGameSdk::Sidbase::StringIdToStringInternal(DC::Call<"get-current-melee-action-name">(entity));
    }

    StringId64 GET_CURRENT_MELEE_ACTION(StringId64 entity)
    {
        return DC::Call<"get-current-melee-action-name">(entity);
    }

    uint64_t START_ACTION(StringId64 entity, StringId64 target, StringId64 move,
                          uint64_t a4, uint64_t a5, uint64_t a6,
                          uint64_t a7, uint64_t a8)
    {
        return DC::Call<"start-melee-action">(entity, target, move, a4, a5, a6, a7, a8);
    }
}

namespace WEAPON
{
    StringId64 DEFAULT_AMMO_ID(StringId64 weapon)
    {
        return DC::Call<"weapon-get-default-ammo-id">(weapon);
    }

    int GET_TOTAL_AMMO(StringId64 weapon)
    {
        return static_cast<int>(DC::Call<"get-total-ammo">(weapon));
    }
}

namespace ITEM
{
    StringId64 SPAWN_PICKUP(StringId64 item, uint64_t location, uint64_t count,
                           uint64_t a, uint64_t b)
    {
        return DC::Call_V2<"spawn-item-pickup">(item, location, count, a, b);
    }

    uint64_t AMMO_PROCESS_FROM_WEAPON_PICKUP(StringId64 pickup)
    {
        return DC::Call<"get-ammo-process-from-weapon-pickup">(pickup);
    }

    uint64_t PICKUP_ITEM_ID(StringId64 pickup)
    {
        return DC::Call<"item-pickup-get-item-id">(pickup);
    }

    uint64_t PICKUP_AMOUNT(StringId64 pickup)
    {
        return DC::Call<"item-pickup-get-amount">(pickup);
    }

    uint64_t OPENABLE_SPAWNED_PICKUP(StringId64 container)
    {
        return DC::Call<"get-openable-spawned-pickup">(container);
    }
}


