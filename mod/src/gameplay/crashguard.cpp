// crashguard.cpp - fail-soft recovery for engine crash sites that read a freed
// object (port of tools/ext/crashguard.c, same game build).
//
// A vectored exception handler recovers only at the exact fault instructions of
// the armed sites. Every site is found by its bytes (the 201 RVA first, else a
// unique .text search). Recovery is counted per site; the first 6 per site are
// logged with registers, the rest summed by Tick. Opt-out t2r-no-crash-guard.txt.
//
// Log "crashguard:". Not runtime-verified.

#include "crashguard.hpp"

#include "engine/flag.hpp"
#include "engine/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace gameplay::crashguard {

    namespace {

        enum Mode { kRet = 1, kSkip = 2, kInt3 = 3, kSkipZ = 4 };
        struct Fault { int off, adj; };
        struct Site {
            const char* name;
            uint32_t rva;
            const uint8_t* sig;
            int siglen;
            Fault f[4];
            int nf;
            int mode;
            int resume;
            int cret;
            uint64_t ret;
            const char* what;
        };

        const uint8_t sigReloc[] = { 0x49,0x8b,0x0c,0x24, 0x49,0x03,0xcf, 0x48,0x8b,0x01, 0x4c,0x8b,0xcf, 0x4c,0x8b,0xc6, 0x49,0x8b,0xd6, 0xff,0x50,0x60, 0x48,0xff,0xc3, 0x4c,0x03,0xfd };
        const uint8_t sigReloc48[] = { 0x48,0x8b,0x41,0x48, 0x48,0x83,0xc1,0x48, 0x48,0xff,0x60,0x08, 0xcc };
        const uint8_t sigAnimRing[] = { 0x49,0x8b,0xcf, 0x49,0x8b,0x07, 0xff,0x50,0x08, 0x8b,0x08, 0x89,0x8c,0xfd,0x90,0x05,0x00,0x00 };
        const uint8_t sigParent[] = { 0x48,0x8b,0x81,0x80,0x00,0x00,0x00, 0x48,0x85,0xc0, 0x74,0x0e, 0x48,0x8b,0x40,0x30, 0x48,0x85,0xc0, 0x74,0x05, 0x48,0x8b,0x40,0x08, 0xc3 };
        const uint8_t sigStateChk[] = { 0x48,0x8b,0x81,0x98,0x00,0x00,0x00, 0x48,0x85,0xc0, 0x74,0x14, 0x48,0x8b,0x00, 0x48,0x85,0xc0, 0x74,0x0c, 0x48,0x8b,0x40,0x10, 0x48,0x39,0x50,0x18, 0x0f,0x94,0xc0, 0xc3, 0x32,0xc0, 0xc3 };
        const uint8_t sigLegIk[] = { 0x48,0x8b,0x00, 0x48,0x83,0xc4,0x28, 0x48,0xff,0xa0,0x80,0x00,0x00,0x00, 0x33,0xc0, 0x48,0x83,0xc4,0x28, 0xc3 };
        const uint8_t sigJoint[] = { 0x48,0x8b,0x89,0xc0,0x01,0x00,0x00, 0xb8,0xff,0xff,0xff,0xff, 0x48,0x85,0xc9, 0x74,0x08, 0x45,0x33,0xc0 };
        const uint8_t sigAnimCtl[] = { 0x48,0x8b,0x81,0xc0,0x01,0x00,0x00, 0xc3, 0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc };
        const uint8_t sigCBody[] = { 0x48,0x8b,0x81,0xb0,0x01,0x00,0x00, 0xc3, 0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc,0xcc };
        const uint8_t sigLegFlag[] = { 0x48,0x8b,0x81,0x98,0x08,0x00,0x00, 0x48,0x85,0xc0, 0x74,0x0c, 0x48,0x8b,0x80,0x40,0x01,0x00,0x00, 0x0f,0xb6,0x40,0x44, 0xc3, 0xc3 };
        const uint8_t sigLyrReloc[] = { 0x41,0x8b,0xcf, 0x4c,0x8b,0xce, 0x48,0xc1,0xe1,0x09, 0x4c,0x8b,0xc5, 0x48,0x03,0x8b,0x48,0x06,0x00,0x00, 0x49,0x8b,0xd6, 0x48,0x8b,0x01, 0xff,0x50,0x50, 0x41,0xff,0xc7 };
        const uint8_t sigPhoto[] = { 0xe8,0xb0,0xeb,0x80,0x00, 0xcc, 0x48,0x85,0xdb, 0x74,0x04, 0x33,0xc9, 0xff,0xd3 };
        const uint8_t sigLyrList[] = { 0x49,0x8b,0xe8, 0x33,0xdb, 0x48,0x8b,0xf2, 0x48,0x8b,0xf9, 0x39,0x99,0x40,0x06,0x00,0x00, 0x76,0x2b };
        const uint8_t sigCtlBit[] = { 0x39,0x88,0x94,0x00,0x00,0x00, 0x75,0x09, 0x4c,0x8b,0xf0, 0x90, 0xc6,0x40,0x32,0x01, 0x90, 0x49,0x8b,0xae,0xa8,0x04,0x00,0x00 };
        const uint8_t sigCtlArr[] = { 0x48,0x8b,0x84,0xfc,0xa0,0x00,0x00,0x00, 0x48,0x8b,0xb0,0xa8,0x04,0x00,0x00, 0x48,0x8b,0xce, 0xe8 };
        const uint8_t sigFgJoint[] = { 0x48,0x81,0xc6,0x90,0x04,0x00,0x00, 0x0f,0x84,0xdb,0x00,0x00,0x00, 0x88,0x9e,0x80,0x00,0x00,0x00, 0x48,0x89,0x6c,0x24,0x78, 0x8b,0xeb, 0x41,0x39,0x18, 0x0f };
        const uint8_t sigFgInst[] = { 0x48,0x8b,0x5c,0x24,0x48, 0xeb,0x04, 0x4c,0x8d,0x77,0x30, 0x41,0xf6,0x06,0x03, 0x4c,0x8d,0x6f,0x30 };
        const uint8_t sigKeyWalk[] = { 0x49,0x8b,0x3c,0x24, 0x49,0x03,0xfe, 0x49,0x8b,0x07, 0x48,0x8d,0x55,0xb7, 0x49,0x8b,0xcf, 0xff,0x50,0x08, 0x8b,0x08, 0x39,0x4f };
        const uint8_t sigFseA[] = { 0x49,0x8b,0x46,0x08, 0x48,0x8d,0x0c,0x76, 0x48,0xc1,0xe1,0x05, 0x40,0x88,0x7c,0x01,0x4d, 0xeb,0x31, 0x48 };
        const uint8_t sigFseB[] = { 0x44,0x89,0x3c,0xb0, 0x4d,0x85,0xf6, 0x74,0x11, 0x49,0x8b,0x46,0x08, 0x48,0x8d,0x0c,0x76, 0x48,0xc1,0xe1,0x05, 0x44,0x88,0x7c,0x01,0x4d };
        const uint8_t sigRelMem[] = { 0x48,0x8b,0x8b,0xb8,0x06,0x00,0x00, 0x48,0x85,0xc9, 0x74,0x30, 0x48,0x8b,0x01, 0x4c,0x8b,0xcf, 0x4c,0x8b,0xc6, 0x48,0x8b,0xd5, 0xff,0x50,0x08, 0x48,0x8b,0x8b,0xb8,0x06,0x00,0x00, 0x48,0x85,0xc9, 0x74,0x15, 0x48 };
        const uint8_t sigCtlLis[] = { 0x48,0x8b,0x8b,0xf0,0x00,0x00,0x00, 0x48,0x85,0xc9, 0x74,0x29, 0x48,0x8b,0x01, 0xff,0x50,0x08, 0xa8,0x01, 0x74,0x1f, 0x48 };
        const uint8_t sigMelee[] = { 0x48,0x85,0xc0, 0x74,0x12, 0x48,0x8b,0x10, 0x48,0x8b,0xc8, 0xff,0x92,0x90,0x0e,0x00,0x00, 0x48,0x85,0xc0, 0x0f,0x95,0xc3, 0x48,0x89,0x1f, 0x48 };
        const uint8_t sigAnimKey[] = { 0x48,0x85,0xc0, 0x74,0x2e, 0x48,0x8b,0x08, 0x48,0x8d,0x54,0x24,0x60, 0x4c,0x8b,0x41,0x08, 0x48,0x8b,0xc8, 0x41,0xff,0xd0, 0x48,0x8b,0x0e };
        const uint8_t sigVRead[] = { 0x48,0x8b,0x4d,0x08, 0x48,0x85,0xc9, 0x0f,0x84,0x11,0x04,0x00,0x00, 0x48,0x8b,0x01, 0xff,0x50,0x18, 0x84,0xc0 };

#define S(a) static_cast<int>(sizeof a)
        constexpr int kSiteN = 25;
        const Site kSites[kSiteN] = {
            { "relocator", 0x6c5710, sigReloc, S(sigReloc), {{7,0},{0x13,0}}, 2, kSkip, 0x16, 0x16, 0, "AiFullKnowledge::Relocate pool slot with a null / garbage vtable skipped (was exe+6c5723, 8 players)" },
            { "relocator sub", 0x6bc1a0, sigReloc48, S(sigReloc48), {{0,0},{8,0}}, 2, kRet, 0, 0, 0, "relocate of a slot sub-object with a null vtable skipped (was exe+6bc1a8)" },
            { "anim ring", 0x16046a0, sigAnimRing, S(sigAnimRing), {{3,0},{6,0},{9,0}}, 3, kSkip, 0x12, 9, 0, "anim layer history record of a freed state object skipped (was exe+16046a6, 4 players)" },
            { "get parent", 0x1340b10, sigParent, S(sigParent), {{0,0},{0xc,0},{0x15,0}}, 3, kRet, 0, 0, 0, "Process::GetParent of a freed process returns 0 (was exe+1340b1c, 2 players)" },
            { "state check", 0x1341430, sigStateChk, S(sigStateChk), {{0,0},{0xc,0},{0x14,0},{0x18,0}}, 4, kRet, 0, 0, 0, "target state check with a broken state chain returns false (was exe+1341448, 2 players, at executions)" },
            { "leg ik", 0x47eca7, sigLegIk, S(sigLegIk), {{0,0x28},{7,0}}, 2, kRet, 0, 0, 0, "leg IK component with a null vtable returns 0 (was exe+47ecae)" },
            { "joint lookup", 0x1b01be0, sigJoint, S(sigJoint), {{0,0}}, 1, kRet, 0, 0, 0xffffffffULL, "joint lookup on a dead object returns -1 = not found (was exe+1b01be0)" },
            { "anim control", 0x1b01ff0, sigAnimCtl, S(sigAnimCtl), {{0,0}}, 1, kRet, 0, 0, 0, "GetAnimControl on a dead object returns 0 (was exe+1b01ff0)" },
            { "composite body", 0x1b02d10, sigCBody, S(sigCBody), {{0,0}}, 1, kRet, 0, 0, 0, "composite body getter on a dead object returns 0 (was exe+1b02d10)" },
            { "leg ik flag", 0x1ce9e70, sigLegFlag, S(sigLegFlag), {{0,0},{0xc,0},{0x13,0}}, 3, kRet, 0, 0, 0, "leg IK flag read through a broken chain returns 0 (was exe+1ce9e83)" },
            { "layer list", 0x16061f9, sigLyrList, S(sigLyrList), {{0xb,0}}, 1, kSkip, 0x3e, 0, 0, "anim layer list walk of a missing object skipped (was exe+1606204, after an execution)" },
            { "layer reloc", 0x16043b2, sigLyrReloc, S(sigLyrReloc), {{0x17,0},{0x1a,0}}, 2, kSkip, 0x1d, 0x1d, 0, "anim layer relocate of a layer with a null / garbage vtable skipped (was exe+16043cc, 2 players)" },
            { "photo assert", 0xa2062b, sigPhoto, S(sigPhoto), {{5,0}}, 1, kInt3, 0, 0, 0, "PhotoModeManager::ClosePhotomodeFromPopup assert m_inExitPopUp stepped over (was exe+a20630, Photo Mode opened from the friends page)" },
            { "ctl bit walk", 0x1cfc70c, sigCtlBit, S(sigCtlBit), {{0x11,0}}, 1, kSkip, 0xf5, 0, 0, "process bit walk: a slot whose handle no longer resolves skipped, next bit (was exe+1cfc71d)" },
            { "ctl array walk", 0x2132540, sigCtlArr, S(sigCtlArr), {{8,0}}, 1, kSkip, 0x75, 0, 0, "process array walk: a freed entry skipped, next entry (was exe+2132548)" },
            { "fg joint set", 0x1e6013b, sigFgJoint, S(sigFgJoint), {{0xd,0}}, 1, kSkip, 0xe8, 0, 0, "joint / mesh set routine: [obj+0x50] garbage taken as the null branch (was exe+1e60148, pipebomb, execution victim)" },
            { "fg instance", 0x1539aaf, sigFgInst, S(sigFgInst), {{0xb,0}}, 1, kSkip, 0x41b, 0, 0, "PrepareInstanceForRendering: an instance whose flag word cannot be read is skipped (was exe+1539aba, 2 sightings)" },
            { "hash key walk", 0x1df8cc0, sigKeyWalk, S(sigKeyWalk), {{7,0},{0x11,0}}, 2, kSkip, 0xd9, 0x14, 0, "key table walk over a freed object: entry counted as no match, next entry (was exe+1df8cd1, null vtable call)" },
            { "fse flag A", 0x20d4a72, sigFseA, S(sigFseA), {{0xc,0}}, 1, kSkip, 0x44, 0, 0, "CompositeBody frame-sync-end flag store: the side array is not a pointer, skipped as when it is null (was exe+20d4a7e)" },
            { "fse flag B", 0x20d4a9c, sigFseB, S(sigFseB), {{0x15,0}}, 1, kSkip, 0x1a, 0, 0, "CompositeBody frame-sync-end flag store: the side array is not a pointer, skipped as when it is null (was exe+20d4ab1, after host handover)" },
            { "relocate member", 0x5ece95, sigRelMem, S(sigRelMem), {{0xc,0},{0x18,0}}, 2, kSkip, 0x3c, 0x1b, 0, "relocate of a member [obj+0x6b8] with a garbage vtable skipped as when it is null (was exe+5ecead, trick stab)" },
            { "ctl listener", 0x1c1109f, sigCtlLis, S(sigCtlLis), {{0xc,0},{0xf,0}}, 2, kSkip, 0x35, 0x12, 0, "listener [obj+0xf0] with a garbage vtable skipped as when it is null (was exe+1c110ab, match end)" },
            { "melee query", 0xe6bbab, sigMelee, S(sigMelee), {{5,0},{0xb,0}}, 2, kSkip, 0x17, 0x11, 0, "script query on a freed object returns false as when the lookup finds nothing (was exe+e6bbb6, melee throw)" },
            { "anim key query", 0x15fda3a, sigAnimKey, S(sigAnimKey), {{5,0},{0xd,0}}, 2, kSkipZ, 0x33, 0x17, 0, "anim layer binding with a zeroed object: taken as the null result, flag = 0 (was exe+15fda47, rcx 0)" },
            { "vcall valid read", 0x129f80d, sigVRead, S(sigVRead), {{0xd,0},{0x10,0}}, 2, kSkipZ, 0x13, 0, 0, "validity check of a freed object (vtable 0 / -1) reads false, list walk goes on (was exe+129f81d, LCSF / KZCX / UYDP)" },
        };
#undef S

        uint64_t g_at[kSiteN];
        volatile LONG64 g_n[kSiteN];
        int g_logged[kSiteN];
        int g_armed = 0;

        // ---- null / garbage virtual calls (non-unique crash sites) ----
        // A virtual call through a freed object's vtable jumped to rip 0 / garbage; the crash is at the
        // target, so no engine instruction faults there. The return address on the stack names the guarded
        // call, and the faulting rip is outside every module (no callee code ran). The guard pops the
        // return address and returns rax = 0, xmm0 = 0 as if the call did nothing.
        struct CallSite {
            const char* name;
            uint32_t rva;
            const uint8_t* sig;
            int siglen;
            int ret[2];   // offsets of the guarded call's return addresses in sig
            int nr;
            const char* what;
        };

        const uint8_t sigVc662[] = { 0x48,0x8b,0x01, 0x4c,0x8b,0xcf, 0x4c,0x8b,0xc6, 0x48,0x8b,0xd5, 0xff,0x50,0x38, 0x48,0x8b,0x4b,0x18, 0x48,0x85,0xc9, 0x74,0x12 };
        const uint8_t sigVc16b[] = { 0x48,0x8b,0x01, 0xff,0x50,0x28, 0x48,0x8b,0x07, 0x48,0x8b,0xcf, 0xff,0x50,0x28, 0x48,0x8b,0x4f,0x50 };
        const uint8_t sigVc20e[] = { 0x48,0x83,0x38,0x00, 0x75,0x46, 0x48,0x8b,0x07, 0x48,0x8b,0xcf, 0xff,0x50,0x30 };
        const uint8_t sigVc119[] = { 0x48,0x8b,0x07, 0x48,0x8b,0x98,0x98,0x02,0x00,0x00, 0x48,0x8b,0x06, 0xff,0x90,0xa0,0x02,0x00,0x00, 0xc5,0xf8,0x28,0xc8, 0x48,0x8b,0xcf, 0xff,0xd3 };
        const uint8_t sigVc160[] = { 0x48,0x8b,0x41,0x10, 0x48,0x89,0x43,0x20, 0x48,0x8b,0x01, 0xff,0x50,0x18, 0x48,0x8b,0x4b,0x10, 0x33,0xd2, 0x48,0x8b,0x01, 0xff,0x10, 0x33,0xc0 };
        const uint8_t sigVc129[] = { 0x48,0x8b,0x4d,0x08, 0x48,0x85,0xc9, 0x0f,0x84,0x11,0x04,0x00,0x00, 0x48,0x8b,0x01, 0xff,0x50,0x18, 0x84,0xc0 };

        constexpr int kCallN = 6;
#define S(a) static_cast<int>(sizeof a)
        const CallSite kCalls[kCallN] = {
            { "vcall reloc ptrs", 0x662cde, sigVc662, S(sigVc662), {0xf}, 1, "pointer relocate of a freed sub-object skipped (was rip 0, return exe+662ced)" },
            { "vcall anim layer", 0x16b3f16, sigVc16b, S(sigVc16b), {6}, 1, "anim layer update of a freed child skipped (was rip 0, return exe+16b3f1c, 2 players)" },
            { "vcall state float", 0x20ec96b, sigVc20e, S(sigVc20e), {0xf}, 1, "float query of a freed object reads 0 = false (was rip 0, return exe+20ec97a)" },
            { "vcall body set", 0x1190806, sigVc119, S(sigVc119), {0x1c}, 1, "setter on a freed body skipped (was rip 0 via call rbx, return exe+1190822)" },
            { "vcall release", 0x16089b2, sigVc160, S(sigVc160), {0xe, 0x19}, 2, "release / destroy of a freed object skipped (was rip 6, return exe+16089c0)" },
            { "vcall valid", 0x129f80d, sigVc129, S(sigVc129), {0x13}, 1, "validity check of a freed object reads false, list walk goes on (was rip 33e, return exe+129f820)" },
        };
#undef S

        uint64_t g_atv[kCallN];
        volatile LONG64 g_nv[kCallN];
        int g_armedCalls = 0;

    } // namespace

    void Install()
    {
        static bool done = false;
        if (done) return;
        done = true;
        if (engine::flag::Present("t2r-no-crash-guard.txt")) { TO1_LOG("crashguard: off (t2r-no-crash-guard.txt)"); return; }
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(exe);
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(exe + dos->e_lfanew);
        auto* sec = IMAGE_FIRST_SECTION(nt);
        const uint8_t* t0 = nullptr;
        size_t tn = 0;
        for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i)
            if (!std::memcmp(sec[i].Name, ".text", 5)) { t0 = exe + sec[i].VirtualAddress; tn = sec[i].Misc.VirtualSize; break; }
        if (!t0) { TO1_LOG("crashguard: no .text"); return; }
        for (int i = 0; i < kSiteN; ++i) {
            const Site& st = kSites[i];
            const uint8_t* at = nullptr;
            const uint8_t* cand = exe + st.rva;
            if (engine::ptr::Readable(reinterpret_cast<uintptr_t>(cand), static_cast<size_t>(st.siglen))
                && !std::memcmp(cand, st.sig, static_cast<size_t>(st.siglen))) at = cand;
            else {
                const uint8_t* p = t0;
                const uint8_t* end = t0 + tn - st.siglen;
                while (p < end) {
                    const void* hit = std::memchr(p, st.sig[0], static_cast<size_t>(end - p));
                    if (!hit) break;
                    const uint8_t* q = static_cast<const uint8_t*>(hit);
                    if (!std::memcmp(q, st.sig, static_cast<size_t>(st.siglen))) {
                        if (at) { at = nullptr; break; }   // not unique
                        at = q;
                    }
                    p = q + 1;
                }
            }
            if (!at) { TO1_LOG("crashguard: %s not armed (bytes missing / not unique)", st.name); continue; }
            g_at[i] = reinterpret_cast<uint64_t>(at);
            ++g_armed;
        }
        for (int i = 0; i < kCallN; ++i) {
            const CallSite& cv = kCalls[i];
            const uint8_t* at = nullptr;
            const uint8_t* cand = exe + cv.rva;
            if (engine::ptr::Readable(reinterpret_cast<uintptr_t>(cand), static_cast<size_t>(cv.siglen))
                && !std::memcmp(cand, cv.sig, static_cast<size_t>(cv.siglen))) at = cand;
            else {
                const uint8_t* p = t0;
                const uint8_t* end = t0 + tn - cv.siglen;
                while (p < end) {
                    const void* hit = std::memchr(p, cv.sig[0], static_cast<size_t>(end - p));
                    if (!hit) break;
                    const uint8_t* q = static_cast<const uint8_t*>(hit);
                    if (!std::memcmp(q, cv.sig, static_cast<size_t>(cv.siglen))) {
                        if (at) { at = nullptr; break; }
                        at = q;
                    }
                    p = q + 1;
                }
            }
            if (!at) { TO1_LOG("crashguard: %s not armed (bytes missing / not unique)", cv.name); continue; }
            g_atv[i] = reinterpret_cast<uint64_t>(at);
            ++g_armedCalls;
        }
        AddVectoredExceptionHandler(1, +[](EXCEPTION_POINTERS* ep) -> LONG {
            const DWORD code = ep->ExceptionRecord->ExceptionCode;
            if (code != 0xc0000005 && code != 0x80000003) return EXCEPTION_CONTINUE_SEARCH;
            const uint64_t rip = ep->ContextRecord->Rip;
            CONTEXT* c = ep->ContextRecord;
            for (int i = 0; i < kSiteN; ++i) {
                if (!g_at[i]) continue;
                const Site& st = kSites[i];
                for (int k = 0; k < st.nf; ++k) {
                    if (rip != g_at[i] + static_cast<uint64_t>(st.f[k].off)) continue;
                    const LONG n = static_cast<LONG>(InterlockedIncrement64(&g_n[i]));
                    if (n <= 6) {
                        TO1_LOG("crashguard: %s recovered #%ld (%s): rip %llx rax %llx rbx %llx rcx %llx rdx %llx rsi %llx rdi %llx r8 %llx r9 %llx mode %d",
                            st.name, static_cast<long>(n), st.what, static_cast<unsigned long long>(rip),
                            static_cast<unsigned long long>(c->Rax), static_cast<unsigned long long>(c->Rbx),
                            static_cast<unsigned long long>(c->Rcx), static_cast<unsigned long long>(c->Rdx),
                            static_cast<unsigned long long>(c->Rsi), static_cast<unsigned long long>(c->Rdi),
                            static_cast<unsigned long long>(c->R8), static_cast<unsigned long long>(c->R9), st.mode);
                    }
                    if (st.mode == kRet) {
                        c->Rax = st.ret;
                        c->Rip = *reinterpret_cast<uint64_t*>(c->Rsp);
                        c->Rsp += 8 + static_cast<uint64_t>(st.f[k].adj);
                    } else if (st.mode == kInt3) {
                        c->Rip = g_at[i] + static_cast<uint64_t>(st.f[k].off) + 1;
                    } else {   // kSkip / kSkipZ
                        if (st.cret && *reinterpret_cast<uint64_t*>(c->Rsp) == g_at[i] + static_cast<uint64_t>(st.cret))
                            c->Rsp += 8;
                        c->Rip = g_at[i] + static_cast<uint64_t>(st.resume);
                        if (st.mode == kSkipZ) c->Rax = st.ret;
                    }
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }
            // ---- null / garbage virtual calls (crash at rip 0 / garbage, seen via return address) ----
            const DWORD code2 = ep->ExceptionRecord->ExceptionCode;
            if (code2 == 0xc0000005 && ep->ExceptionRecord->NumberParameters >= 2
                && ep->ExceptionRecord->ExceptionInformation[0] == 8   // execute fault
                && ep->ExceptionRecord->ExceptionInformation[1] == rip   // fault at rip itself
                && !engine::ptr::Readable(c->Rsp, 8)) return EXCEPTION_CONTINUE_SEARCH;
            const uint64_t ra = *reinterpret_cast<uint64_t*>(c->Rsp);
            for (int i = 0; i < kCallN; ++i) {
                if (!g_atv[i]) continue;
                const CallSite& cv = kCalls[i];
                int k = 0;
                while (k < cv.nr && ra != g_atv[i] + static_cast<uint64_t>(cv.ret[k])) k++;
                if (k == cv.nr) continue;
                // the call's target must be outside every module (no callee code ran)
                bool outside = (rip < 0x10000) || (rip >> 47) != 0;
                if (!outside) {
                    HMODULE m = nullptr;
                    outside = !GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                        reinterpret_cast<LPCSTR>(rip), &m);
                }
                if (!outside) return EXCEPTION_CONTINUE_SEARCH;
                const LONG64 n = InterlockedIncrement64(&g_nv[i]);
                if (n <= 6) {
                    TO1_LOG("crashguard: %s recovered #%lld (%s): call to %llx returned 0 at +%x, rax %llx rcx %llx rbx %llx rsi %llx rdi %llx",
                        cv.name, static_cast<long long>(n), cv.what,
                        static_cast<unsigned long long>(rip), cv.ret[k],
                        static_cast<unsigned long long>(c->Rax), static_cast<unsigned long long>(c->Rcx),
                        static_cast<unsigned long long>(c->Rbx), static_cast<unsigned long long>(c->Rsi),
                        static_cast<unsigned long long>(c->Rdi));
                }
                c->Rip = ra;
                c->Rsp += 8;
                c->Rax = 0;
                std::memset(reinterpret_cast<void*>(&c->Xmm0), 0, sizeof c->Xmm0);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            return EXCEPTION_CONTINUE_SEARCH;
        });
        TO1_LOG("crashguard: %d of %d fault sites + %d of %d null-call sites armed", g_armed, kSiteN, g_armedCalls, kCallN);
    }

    void Tick()
    {
        static LONG64 seen[kSiteN];
        for (int i = 0; i < kSiteN; ++i) {
            const LONG64 n = g_n[i];
            if (n <= 6 || n == seen[i]) continue;
            TO1_LOG("crashguard: %s %lld recoveries total", kSites[i].name, static_cast<long long>(n));
            seen[i] = n;
        }
        static LONG64 vseen[kCallN];
        for (int i = 0; i < kCallN; ++i) {
            const LONG64 n = g_nv[i];
            if (n <= 6 || n == vseen[i]) continue;
            TO1_LOG("crashguard: %s %lld recoveries total", kCalls[i].name, static_cast<long long>(n));
            vseen[i] = n;
        }
    }

    void Reset() {}

} // namespace gameplay::crashguard
