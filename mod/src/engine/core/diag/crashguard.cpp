// crashguard.cpp - fail-soft recovery for engine crash sites that read a freed
// object (port of tools/ext/crashguard.c, same game build).
//
// The site table below is the whole feature: each row names a faulting
// instruction (201 RVA first, else a unique byte signature) and what the
// engine would have answered for a missing object. The vectored exception
// handler, the context edits and the recovery counters live in
// engine/fault-guard.*, so adding or removing a row never touches low-level
// exception machinery.
//
// Opt-out t2r-no-crash-guard.txt. Log "crashguard:".

#include "engine/core/diag/crashguard.hpp"
#include "engine/core/exec/patterns.hpp"

#include "engine/core/diag/fault-guard.hpp"
#include "engine/core/config/flag.hpp"
#include "log.hpp"

#include <cstdint>

namespace engine::crashguard {

    namespace {

        using Recovery = engine::fault_guard::Recovery;
        using Site = engine::fault_guard::Site;
        using CallSite = engine::fault_guard::CallSite;

        constexpr Recovery kRet   = Recovery::kReturnValue;   // pop the return address, rax = value
        constexpr Recovery kSkip  = Recovery::kSkipTo;        // continue at resume
        constexpr Recovery kInt3  = Recovery::kStepOver;      // step over the int3
        constexpr Recovery kSkipZ = Recovery::kSkipWithValue; // skip + rax = value

                                                                                                                                                                                                        
        constexpr int kSiteN = 25;
        const Site kSites[kSiteN] = {
            { "relocator", 0x6c5710, &Patterns::CrashReloc, {{7,0},{0x13,0}}, 2, kSkip, 0x16, 0x16, 0, "AiFullKnowledge::Relocate pool slot with a null / garbage vtable skipped (was exe+6c5723, 8 players)" },
            { "relocator sub", 0x6bc1a0, &Patterns::CrashReloc48, {{0,0},{8,0}}, 2, kRet, 0, 0, 0, "relocate of a slot sub-object with a null vtable skipped (was exe+6bc1a8)" },
            { "anim ring", 0x16046a0, &Patterns::CrashAnimRing, {{3,0},{6,0},{9,0}}, 3, kSkip, 0x12, 9, 0, "anim layer history record of a freed state object skipped (was exe+16046a6, 4 players)" },
            { "get parent", 0x1340b10, &Patterns::CrashParent, {{0,0},{0xc,0},{0x15,0}}, 3, kRet, 0, 0, 0, "Process::GetParent of a freed process returns 0 (was exe+1340b1c, 2 players)" },
            { "state check", 0x1341430, &Patterns::CrashStateChk, {{0,0},{0xc,0},{0x14,0},{0x18,0}}, 4, kRet, 0, 0, 0, "target state check with a broken state chain returns false (was exe+1341448, 2 players, at executions)" },
            { "leg ik", 0x47eca7, &Patterns::CrashLegIk, {{0,0x28},{7,0}}, 2, kRet, 0, 0, 0, "leg IK component with a null vtable returns 0 (was exe+47ecae)" },
            { "joint lookup", 0x1b01be0, &Patterns::CrashJoint, {{0,0}}, 1, kRet, 0, 0, 0xffffffffULL, "joint lookup on a dead object returns -1 = not found (was exe+1b01be0)" },
            { "anim control", 0x1b01ff0, &Patterns::CrashAnimCtl, {{0,0}}, 1, kRet, 0, 0, 0, "GetAnimControl on a dead object returns 0 (was exe+1b01ff0)" },
            { "composite body", 0x1b02d10, &Patterns::CrashCBody, {{0,0}}, 1, kRet, 0, 0, 0, "composite body getter on a dead object returns 0 (was exe+1b02d10)" },
            { "leg ik flag", 0x1ce9e70, &Patterns::CrashLegFlag, {{0,0},{0xc,0},{0x13,0}}, 3, kRet, 0, 0, 0, "leg IK flag read through a broken chain returns 0 (was exe+1ce9e83)" },
            { "layer list", 0x16061f9, &Patterns::CrashLyrList, {{0xb,0}}, 1, kSkip, 0x3e, 0, 0, "anim layer list walk of a missing object skipped (was exe+1606204, after an execution)" },
            { "layer reloc", 0x16043b2, &Patterns::CrashLyrReloc, {{0x17,0},{0x1a,0}}, 2, kSkip, 0x1d, 0x1d, 0, "anim layer relocate of a layer with a null / garbage vtable skipped (was exe+16043cc, 2 players)" },
            { "photo assert", 0xa2062b, &Patterns::CrashPhoto, {{5,0}}, 1, kInt3, 0, 0, 0, "PhotoModeManager::ClosePhotomodeFromPopup assert m_inExitPopUp stepped over (was exe+a20630, Photo Mode opened from the friends page)" },
            { "ctl bit walk", 0x1cfc70c, &Patterns::CrashCtlBit, {{0x11,0}}, 1, kSkip, 0xf5, 0, 0, "process bit walk: a slot whose handle no longer resolves skipped, next bit (was exe+1cfc71d)" },
            { "ctl array walk", 0x2132540, &Patterns::CrashCtlArr, {{8,0}}, 1, kSkip, 0x75, 0, 0, "process array walk: a freed entry skipped, next entry (was exe+2132548)" },
            { "fg joint set", 0x1e6013b, &Patterns::CrashFgJoint, {{0xd,0}}, 1, kSkip, 0xe8, 0, 0, "joint / mesh set routine: [obj+0x50] garbage taken as the null branch (was exe+1e60148, pipebomb, execution victim)" },
            { "fg instance", 0x1539aaf, &Patterns::CrashFgInst, {{0xb,0}}, 1, kSkip, 0x41b, 0, 0, "PrepareInstanceForRendering: an instance whose flag word cannot be read is skipped (was exe+1539aba, 2 sightings)" },
            { "hash key walk", 0x1df8cc0, &Patterns::CrashKeyWalk, {{7,0},{0x11,0}}, 2, kSkip, 0xd9, 0x14, 0, "key table walk over a freed object: entry counted as no match, next entry (was exe+1df8cd1, null vtable call)" },
            { "fse flag A", 0x20d4a72, &Patterns::CrashFseA, {{0xc,0}}, 1, kSkip, 0x44, 0, 0, "CompositeBody frame-sync-end flag store: the side array is not a pointer, skipped as when it is null (was exe+20d4a7e)" },
            { "fse flag B", 0x20d4a9c, &Patterns::CrashFseB, {{0x15,0}}, 1, kSkip, 0x1a, 0, 0, "CompositeBody frame-sync-end flag store: the side array is not a pointer, skipped as when it is null (was exe+20d4ab1, after host handover)" },
            { "relocate member", 0x5ece95, &Patterns::CrashRelMem, {{0xc,0},{0x18,0}}, 2, kSkip, 0x3c, 0x1b, 0, "relocate of a member [obj+0x6b8] with a garbage vtable skipped as when it is null (was exe+5ecead, trick stab)" },
            { "ctl listener", 0x1c1109f, &Patterns::CrashCtlLis, {{0xc,0},{0xf,0}}, 2, kSkip, 0x35, 0x12, 0, "listener [obj+0xf0] with a garbage vtable skipped as when it is null (was exe+1c110ab, match end)" },
            { "melee query", 0xe6bbab, &Patterns::CrashMelee, {{5,0},{0xb,0}}, 2, kSkip, 0x17, 0x11, 0, "script query on a freed object returns false as when the lookup finds nothing (was exe+e6bbb6, melee throw)" },
            { "anim key query", 0x15fda3a, &Patterns::CrashAnimKey, {{5,0},{0xd,0}}, 2, kSkipZ, 0x33, 0x17, 0, "anim layer binding with a zeroed object: taken as the null result, flag = 0 (was exe+15fda47, rcx 0)" },
            { "vcall valid read", 0x129f80d, &Patterns::CrashVRead, {{0xd,0},{0x10,0}}, 2, kSkipZ, 0x13, 0, 0, "validity check of a freed object (vtable 0 / -1) reads false, list walk goes on (was exe+129f81d, LCSF / KZCX / UYDP)" },
        };

                                                
        constexpr int kCallN = 6;
        const CallSite kCalls[kCallN] = {
            { "vcall reloc ptrs", 0x662cde, &Patterns::CrashVc662, {0xf}, 1, "pointer relocate of a freed sub-object skipped (was rip 0, return exe+662ced)" },
            { "vcall anim layer", 0x16b3f16, &Patterns::CrashVc16b, {6}, 1, "anim layer update of a freed child skipped (was rip 0, return exe+16b3f1c, 2 players)" },
            { "vcall state float", 0x20ec96b, &Patterns::CrashVc20e, {0xf}, 1, "float query of a freed object reads 0 = false (was rip 0, return exe+20ec97a)" },
            { "vcall body set", 0x1190806, &Patterns::CrashVc119, {0x1c}, 1, "setter on a freed body skipped (was rip 0 via call rbx, return exe+1190822)" },
            { "vcall release", 0x16089b2, &Patterns::CrashVc160, {0xe, 0x19}, 2, "release / destroy of a freed object skipped (was rip 6, return exe+16089c0)" },
            { "vcall valid", 0x129f80d, &Patterns::CrashVc129, {0x13}, 1, "validity check of a freed object reads false, list walk goes on (was rip 33e, return exe+129f820)" },
        };

    } // namespace

    void Install()
    {
        static bool done = false;
        if (done)
            return;
        done = true;
        if (engine::flag::Present("t2r-no-crash-guard.txt")) {
            TO1_LOG("crashguard: off (t2r-no-crash-guard.txt)");
            return;
        }
        engine::fault_guard::Install({ "crashguard" });
        int armed = 0;
        for (int i = 0; i < kSiteN; ++i)
            armed += engine::fault_guard::Arm(kSites[i]);
        int armedCalls = 0;
        for (int i = 0; i < kCallN; ++i)
            armedCalls += engine::fault_guard::Arm(kCalls[i]);
        TO1_LOG("crashguard: %d of %d fault sites + %d of %d null-call sites armed",
            armed, kSiteN, armedCalls, kCallN);
    }

    void Tick()
    {
        engine::fault_guard::Tick();
    }

    void Reset() {}

} // namespace engine::crashguard
