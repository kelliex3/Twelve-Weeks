#pragma once

#include <cstdint>

// Shared between the dpadlog TUs. The public surface is dpadlog.hpp; this is
// the private seam: the runtime-named DC bridge, the item / weapon table, the
// carried-inventory line and the cross / wheel widget walk.
namespace gameplay::dpadlog::detail {

    // DC's "no answer" and "never set" sentinels. DC::CallRaw answers -1 when
    // the native is missing; the change detectors start from kUnset.
    inline constexpr uint64_t kNoAnswer = ~uint64_t{0};
    inline constexpr uint64_t kUnset    = kNoAnswer - 1;
    inline constexpr uint32_t kNoState  = ~uint32_t{0};

    // A native answer's boolean low byte (the engine packs a bool answer there).
    inline constexpr uint64_t kAnswerBoolMask = 0xff;

    // A DC call whose native name is runtime data (the command / query tables),
    // so DC::Call<"literal"> cannot be used. Only the two argument slots are
    // packed here; the call itself is DC::CallRaw (the same interpreter entry
    // DC::Call jumps into), so there is no second marshalling implementation.
    uint64_t DcName(const char* name, int argc = 0, uint64_t a0 = 0, uint64_t a1 = 0);

    // The item / weapon name for a SID, or nullptr when no table owns it.
    const char* ItemName(uint64_t sid);

    // The carried-inventory line, logged only when its signature changes.
    void LogCarried(bool first);

    // The cross / wheel widget walk and its per-widget change log. `want` is
    // the caller's cross-open intent (middle mouse or an open command).
    void TickWidgets(uint64_t nowMs, bool want);
    void ResetWidgets();

} // namespace gameplay::dpadlog::detail
