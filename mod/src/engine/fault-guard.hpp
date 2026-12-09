#pragma once

#include <cstdint>

// Fail-soft recovery for engine faults at known instructions (ported from
// crashguard.c). A caller registers a Site -- a faulting instruction found by
// RVA hint or unique byte signature, plus how to resume -- and this module
// owns the single vectored exception handler that applies it.
//
// Site tables stay declarative: they say where a fault is expected and what
// the engine would have answered for a missing object. Nothing in a table
// touches the CONTEXT; that lives here.
namespace engine::fault_guard {

    enum class Recovery : std::uint8_t {
        kReturnValue   = 1,  // pop the return address, put `value` in rax
        kSkipTo        = 2,  // continue at site + resumeOffset
        kStepOver      = 3,  // continue after the faulting instruction (int3)
        kSkipWithValue = 4,  // kSkipTo + `value` in rax
    };

    struct FaultPoint {
        int offset = 0;       // faulting instruction offset inside the matched site
        int stackAdjust = 0;  // extra bytes popped with the return address (kReturnValue)
    };

    struct Site {
        const char* name = nullptr;
        std::uint32_t rvaHint = 0;
        const std::uint8_t* signature = nullptr;
        int signatureLength = 0;
        FaultPoint faults[4] = {};
        int faultCount = 0;
        Recovery recovery = Recovery::kReturnValue;
        int resumeOffset = 0;       // kSkipTo / kSkipWithValue
        int returnCheckOffset = 0;  // pop the return address only if it equals site + this
        std::uint64_t value = 0;    // rax on recovery
        const char* description = nullptr;
    };

    // A virtual call through a freed object's vtable: the fault lands outside
    // every module, and the return address on the stack names the guarded call.
    struct CallSite {
        const char* name = nullptr;
        std::uint32_t rvaHint = 0;
        const std::uint8_t* signature = nullptr;
        int signatureLength = 0;
        int returnOffsets[2] = {};
        int returnCount = 0;
        const char* description = nullptr;
    };

    struct Config {
        const char* logTag = "fault-guard";
    };

    // Register the one vectored exception handler (idempotent).
    void Install(const Config& config);
    // Find the site by RVA hint, else by a unique .text match, and arm it.
    // Returns 1 when armed, 0 when the bytes are missing / not unique.
    int Arm(const Site& site);
    int Arm(const CallSite& site);
    // The summed recovery lines past each site's first 6.
    void Tick();

} // namespace engine::fault_guard
