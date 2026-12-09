#include "engine/core/feature_registry.hpp"

#include <vector>

namespace engine::feature {

    namespace {

        struct Entry {
            Phase phase;
            TickFn fn;
            const char* name;
        };

        std::vector<Entry>& TicksFor(Phase phase)
        {
            static std::vector<Entry> ticks[static_cast<std::size_t>(Phase::kCount)];
            return ticks[static_cast<std::size_t>(phase)];
        }

    } // namespace

    namespace detail {
        void RegisterFn(Phase phase, TickFn fn, const char* name)
        {
            TicksFor(phase).push_back(Entry{ phase, std::move(fn), name });
        }
    }

    void RunPhase(Phase phase, uint64_t nowMs)
    {
        for (const Entry& e : TicksFor(phase))
            e.fn(nowMs);
    }

} // namespace engine::feature
