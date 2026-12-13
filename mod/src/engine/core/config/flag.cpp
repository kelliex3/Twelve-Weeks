#include "engine/core/config/flag.hpp"
#include "engine/core/time/perf.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"

#include "log.hpp"

#include <windows.h>

#include <mutex>
#include <string>
#include <unordered_map>

namespace engine::flag {

    namespace {

        struct Entry {
            bool     present;
            uint64_t at;
        };

        std::mutex& cacheLock()
        {
            static std::mutex m;
            return m;
        }

        std::unordered_map<std::string, Entry>& cache()
        {
            static std::unordered_map<std::string, Entry> c;
            return c;
        }

    }

    bool Present(const char* file, int everyFrames)
    {
        engine::perf::CostScope cost(engine::perf::kCostFile);
        if (!file || !*file)
            return false;
        if (everyFrames < 1)
            everyFrames = 1;

        const uint64_t now = ::engine::frame::Ms();
        // The ext counted frames; the tick runs at ~60 fps, so convert.
        const uint64_t ttlMs = static_cast<uint64_t>(everyFrames) * 1000ull / 60ull;

        {
            std::lock_guard<std::mutex> lock(cacheLock());
            auto it = cache().find(file);
            if (it != cache().end() && now - it->second.at < ttlMs) {
                engine::perf::NoteFilePoll(false);   // served from the cache
                return it->second.present;
            }
        }

        engine::perf::NoteFilePoll(true);   // a real filesystem check (no background re-poll here)
        const bool present = engine::exe_side::Exists(file);

        {
            std::lock_guard<std::mutex> lock(cacheLock());
            auto& e = cache()[file];
            if (e.present != present)
                TO1_LOG("flag: %s %s\n", file, present ? "present" : "gone");
            e.present = present;
            e.at = now;
        }
        return present;
    }

    bool Absent(const char* file, int everyFrames)
    {
        return !Present(file, everyFrames);
    }

    void Reset()
    {
        std::lock_guard<std::mutex> lock(cacheLock());
        cache().clear();
    }

}
