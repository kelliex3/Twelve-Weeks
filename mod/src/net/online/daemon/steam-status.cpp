#include "engine/core/time/frame.hpp"
#include "engine/core/config/exe_side.hpp"
#include "net/online/daemon/steam-status.hpp"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

namespace net::steam {

    namespace {

        // The exe-side path through the engine seam (no GetModuleFileNameA here).
        bool ExeSideFile(const char* name, char* out, size_t cap)
        {
            return engine::exe_side::FullPath(name, out, static_cast<int>(cap));
        }

        bool FlagFile(const char* name)
        {
            char path[MAX_PATH];
            if (!ExeSideFile(name, path, sizeof path))
                return false;
            return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
        }

    } // namespace

    bool SteamOnly()
    {
        static const bool only =
#ifdef TO1_RELEASE
            true
#else
            FlagFile("t2r-steam-only.txt")
#endif
            && !FlagFile("t2r-linux.txt");
        return only;
    }

    bool Connected()
    {
        static uint64_t at = 0;
        static bool up = false;
        const uint64_t now = engine::frame::Ms();
        if (at && now - at < 1000)
            return up;
        at = now;
        up = false;
        char path[MAX_PATH];
        if (!engine::exe_side::TempPath("t2r-steam-status.txt", path, MAX_PATH))
            return false;
        FILE* f = std::fopen(path, "r");
        if (!f)
            return false;
        int v = 0;
        long long t = 0;
        if (std::fscanf(f, "%d %lld", &v, &t) == 2 && v == 1
            && std::llabs(static_cast<long long>(std::time(nullptr)) - t) < 70)
            up = true;
        std::fclose(f);
        return up;
    }

    bool RefuseFindMatch()
    {
        return SteamOnly() && !Connected();
    }

} // namespace net::steam
