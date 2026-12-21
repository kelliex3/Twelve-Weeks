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

namespace DEBUG
{
    void PLAY_TASK(StringId64 taskNode, StringId64 taskSubNode1, StringId64 taskSubNode2)
    {
        DC::Call<"task-play-debug!">(taskNode, taskSubNode1, taskSubNode2);
    }

    bool IS_TASK_ACTIVE(StringId64 taskNode, StringId64 taskSubNode)
    {
        uint64_t taskFind = DC::Call<"task-find">(taskNode, taskSubNode);
        return DC::Call<"task-subnode-active?">(taskFind);
    }

    void DISABLE_VIS()
    {
        DC::Call<"disable-vis">();
    }

    bool IS_DEV_MENU_OPEN()
    {
        return DC::Call<"is-dev-menu-open?">();
    }

    // Also can be used for loading modules. If it cant reload it, it will load it. You will
    // also see some text pop up in debug rendering when calling this.
    bool RELOAD_MODULE(StringId64 moduleName)
    {
        return DC::Call<"reload-module">(moduleName);
    }
}

namespace SYSTEM
{
    Vector3 QUAT_TO_EULER(Quaternion quaternion)
    {
        Vector3* quatPtr = DC::Call<"quat-to-euler", Vector3>(MEMORY::ALLOC_QUATERNION(quaternion));
        return *quatPtr;
    }

    Quaternion EULER_TO_QUAT(Vector3 euler)
    {
        // Convert degrees to radians.
        float roll = euler.x * engine::math::kDegToRad * 0.5f;
        float pitch = euler.y * engine::math::kDegToRad * 0.5f;
        float yaw = euler.z * engine::math::kDegToRad * 0.5f;

        // Compute sin and cos values
        float sinRoll = std::sin(roll);
        float cosRoll = std::cos(roll);
        float sinPitch = std::sin(pitch);
        float cosPitch = std::cos(pitch);
        float sinYaw = std::sin(yaw);
        float cosYaw = std::cos(yaw);

        // Compute quaternion components (xyzw order)
        Quaternion q;
        q.x = sinRoll * cosPitch * cosYaw - cosRoll * sinPitch * sinYaw;
        q.y = cosRoll * sinPitch * cosYaw + sinRoll * cosPitch * sinYaw;
        q.z = cosRoll * cosPitch * sinYaw - sinRoll * sinPitch * cosYaw;
        q.w = cosRoll * cosPitch * cosYaw + sinRoll * sinPitch * sinYaw;

        return q;
    }

    bool WORLD_TO_SCREEN(Vector3 position, Vector2& out)
    {
        const Vector2* r = DC::Call<"world-space-to-screen-space", Vector2>(
            0, MEMORY::ALLOC_VECTOR(position));
        if (!r)
            return false;   // the native refused
        out = *r;
        return true;
    }

    Vector2 WORLD_TO_SCREEN(Vector3 position)
    {
        Vector2 r{};
        WORLD_TO_SCREEN(position, r);
        return r;
    }

    uint64_t FRAME_COUNT()
    {
        return DC::Call<"get-current-frame-count">();
    }

    float UINT64_TO_FLOAT(uint64_t value)
    {
        return floatFromUint64(value);
    }

    float GET_SCREEN_WIDTH()
    {
        uint64_t screenWidth = DC::Call<"get-screen-width">();
        return floatFromUint64(screenWidth);
    }
}

namespace HUD
{
    bool IS_READ_PAGE_ACTIVE()
    {
        return DC::Call<"hud2-read-page-active?">(1);
    }

    void SHOW_READ_PAGE(StringId64 cipher)
    {
        DC::Call<"hud2-show-read-page">(cipher, 0, 0, 1, 0);
    }

    void SET_READ_PAGE_VISIBILITY(bool toggle)
    {
        DC::Call<"hud2-hide-read-page">(toggle);
    }

    float GET_BLACK_FADE()
    {
        uint64_t blackFade = DC::Call<"get-black-fade">();
        return floatFromUint64(blackFade);
    }

    void FADE_TO_BLACK(float timeToFade, float blackHold, float a3, float a4)
    {
        DC::Call<"fade-to-black">(timeToFade, blackHold, a3, a4);
    }

    void SHOW_NOTIFICATION(const char* message, float durationSeconds, int messageType, StringId64 customCipherId)
    {
        char* cipherText = DC::Call<"cipher-get-text", char>(customCipherId);
        std::strcpy(cipherText, message);

        DC::Call<"hud-show-cipher-message">(messageType, customCipherId, durationSeconds, 2, SID("none"), 0.5f);
    }

    void SHOW_NOTIFICATION_CIPHER(StringId64 cipherId, float durationSeconds, int messageType)
    {
        DC::Call<"hud-show-cipher-message">(messageType, cipherId, durationSeconds, 2, SID("none"), 0.5f);
    }
}

namespace SL
{
    void REQUEST_KEYBOARD_INPUT(std::function<void(const std::string&)> callback)
    {
        (void)callback;
        TO1_LOG("SL::REQUEST_KEYBOARD_INPUT: keyboard input not available in standalone build\n");
    }

    void CLEAN_MEMORY()
    {
        StringId64 currentTaskNode = DC::Call<"task-get-current-node-id">();
        StringId64 currentSubNode = DC::Call<"task-get-current-subnode-id">();

        DEBUG::PLAY_TASK(currentTaskNode, currentSubNode, 0);

        for (const auto& actorName : loadedActors) {
            MEMORY::UNLOAD_ACTOR(actorName.c_str());
        }
        loadedActors.clear();

        DEBUG::PLAY_TASK(SID("project-fedra"), SID("dialogue-reviewer"), 0);
    }
}

namespace GUI2
{
    StringId64 SPAWN_WIDGET(StringId64 canvas, const char* widgetPath)
    {
        return DC::Call_V2<"gui2-spawn-widget">(canvas, MEMORY::ALLOC_STRING(widgetPath), 0, 1);
    }

    StringId64 BUILD_WIDGET_PATH(StringId64 instance, const char* rel,
                                 const char* child, const char* leaf)
    {
        return DC::Call<"gui2-build-widget-path">(instance,
            MEMORY::ALLOC_STRING(rel),
            child ? MEMORY::ALLOC_STRING(child) : 0,
            leaf ? MEMORY::ALLOC_STRING(leaf) : 0, 0, 0, 0, 0);
    }

    void SET_WIDGET_TEXT(StringId64 path, const char* text)
    {
        DC::Call<"gui2-set-widget-text-devonly">(path, MEMORY::ALLOC_STRING(text));
    }

    void SET_WIDGET_IMAGE(StringId64 wPath, const char* imagePath)
    {
        DC::Call<"gui2-set-widget-image">(wPath, MEMORY::ALLOC_STRING(imagePath));
    }

    void SET_WIDGET_VISIBLE(StringId64 wPath, bool visible)
    {
        DC::Call<"gui2-set-widget-visible">(wPath, visible);
    }

    void SET_WIDGET_ALPHA(StringId64 wPath, float alpha)
    {
        DC::Call<"gui2-set-widget-alpha">(wPath, alpha);
    }

    bool WIDGET_EXISTS(StringId64 widget)
    {
        return DC::Call<"gui2-widget-exists?">(widget);
    }

    void SET_PROGRESS_BAR_PERCENT(StringId64 widget, float percent, float z, uint32_t flags)
    {
        // todo: document flags
        DC::Call<"gui2-set-progress-bar-percent">(widget, percent, z, flags);
    }
}

namespace MENU2
{
    void PUSH_PAGE(MenuStack stack, const char* pagePath)
    {
        DC::Call<"menu2-push-page">(stack, MEMORY::ALLOC_STRING(pagePath), 0);
    }

    StringId64 GET_PATH(const char* widget, const char* path)
    {
        const std::string widgetPath = std::string("canvas.hudRoot.hudMenuStack.") + widget;
        return DC::Call<"gui2-find-widget-path">(MEMORY::ALLOC_STRING(path), SID(widgetPath.c_str()), 0, 0, 0, 0, 0, 0, 0);
    }

    StringId64 GET_TOP_PAGE_IN_STACK(MenuStack stack)
    {
        return DC::Call<"menu2-get-top-page-in-stack">(stack, 0);
    }

    StringId64 GET_PATH_IN_CURRENT_PAGE(const char* path, MenuStack stack)
    {
        return DC::Call<"gui2-find-widget-path">(MEMORY::ALLOC_STRING(path), GET_TOP_PAGE_IN_STACK(stack), 0, 0, 0, 0, 0, 0, 0);
    }

    bool IS_PAGE_ON_STACK(MenuStack stack, StringId64 page)
    {
        return DC::Call<"menu2-is-page-on-stack?">(stack, page);
    }

    void POP_PAGE(StringId64 stack, StringId64 page)
    {
        DC::Call<"menu2-pop-page">(stack, page);
    }

    void DISABLE_PAUSE_MENU()
    {
        DC::Call<"disable-pause-menu/f">();
    }
}

namespace INPUT_DEVICE
{
    bool IS_MNK_PRIMARY()
    {
        return DC::Call<"is-mnk-primary-input-device?">() != 0;
    }
}

