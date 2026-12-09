// The one vectored exception handler for registered engine fault sites.

#include "engine/core/fault-guard.hpp"

#include "engine/core/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstddef>
#include <cstring>

namespace engine::fault_guard {

    namespace {

        constexpr int kMaxSites = 64;
        constexpr int kMaxCalls = 16;

        struct ArmedSite {
            const Site* spec;
            std::uint64_t at;
            volatile LONG64 hits;
        };
        struct ArmedCall {
            const CallSite* spec;
            std::uint64_t at;
            volatile LONG64 hits;
        };

        ArmedSite g_sites[kMaxSites];
        int g_siteCount;
        ArmedCall g_calls[kMaxCalls];
        int g_callCount;
        const char* g_logTag = "fault-guard";
        PVOID g_veh = nullptr;

        struct TextSection {
            const std::uint8_t* at = nullptr;
            std::size_t size = 0;
        };

        TextSection Text()
        {
            static const TextSection text = [] {
                TextSection t;
                auto* exe = reinterpret_cast<std::uint8_t*>(GetModuleHandleW(nullptr));
                if (!exe)
                    return t;
                auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(exe);
                if (dos->e_magic != IMAGE_DOS_SIGNATURE)
                    return t;
                auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(exe + dos->e_lfanew);
                auto* sec = IMAGE_FIRST_SECTION(nt);
                for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i)
                    if (!std::memcmp(sec[i].Name, ".text", 5)) {
                        t.at = exe + sec[i].VirtualAddress;
                        t.size = sec[i].Misc.VirtualSize;
                        break;
                    }
                return t;
            }();
            return text;
        }

        // The 201 RVA first (fast, exact), else the unique .text match. 0 = not found / not unique.
        std::uint64_t Find(std::uint32_t rvaHint, const std::uint8_t* sig, int len)
        {
            if (!sig || len <= 0)
                return 0;
            auto* exe = reinterpret_cast<std::uint8_t*>(GetModuleHandleW(nullptr));
            if (!exe)
                return 0;
            const auto n = static_cast<std::size_t>(len);
            const std::uint8_t* cand = exe + rvaHint;
            if (engine::ptr::Readable(reinterpret_cast<std::uintptr_t>(cand), n)
                && !std::memcmp(cand, sig, n))
                return reinterpret_cast<std::uint64_t>(cand);
            const TextSection text = Text();
            if (!text.at || text.size <= n)
                return 0;
            const std::uint8_t* p = text.at;
            const std::uint8_t* end = text.at + text.size - n;
            const std::uint8_t* at = nullptr;
            while (p < end) {
                const void* hit = std::memchr(p, sig[0], static_cast<std::size_t>(end - p));
                if (!hit)
                    break;
                const auto* q = static_cast<const std::uint8_t*>(hit);
                if (!std::memcmp(q, sig, n)) {
                    if (at)
                        return 0;   // not unique
                    at = q;
                }
                p = q + 1;
            }
            return reinterpret_cast<std::uint64_t>(at);
        }

        LONG Veh(EXCEPTION_POINTERS* ep)
        {
            const DWORD code = ep->ExceptionRecord->ExceptionCode;
            if (code != 0xc0000005 && code != 0x80000003)
                return EXCEPTION_CONTINUE_SEARCH;
            CONTEXT* c = ep->ContextRecord;
            const std::uint64_t rip = c->Rip;

            for (int i = 0; i < g_siteCount; ++i) {
                ArmedSite& armed = g_sites[i];
                const Site& st = *armed.spec;
                for (int k = 0; k < st.faultCount; ++k) {
                    if (rip != armed.at + static_cast<std::uint64_t>(st.faults[k].offset))
                        continue;
                    const LONG n = static_cast<LONG>(InterlockedIncrement64(&armed.hits));
                    if (n <= 6)
                        TO1_LOG("%s: %s recovered #%ld (%s): rip %llx rax %llx rbx %llx rcx %llx rdx %llx rsi %llx rdi %llx r8 %llx r9 %llx mode %d",
                            g_logTag, st.name, static_cast<long>(n), st.description,
                            static_cast<unsigned long long>(rip),
                            static_cast<unsigned long long>(c->Rax), static_cast<unsigned long long>(c->Rbx),
                            static_cast<unsigned long long>(c->Rcx), static_cast<unsigned long long>(c->Rdx),
                            static_cast<unsigned long long>(c->Rsi), static_cast<unsigned long long>(c->Rdi),
                            static_cast<unsigned long long>(c->R8), static_cast<unsigned long long>(c->R9),
                            static_cast<int>(st.recovery));
                    switch (st.recovery) {
                    case Recovery::kReturnValue:
                        c->Rax = st.value;
                        c->Rip = *reinterpret_cast<std::uint64_t*>(c->Rsp);
                        c->Rsp += 8 + static_cast<std::uint64_t>(st.faults[k].stackAdjust);
                        break;
                    case Recovery::kStepOver:
                        c->Rip = armed.at + static_cast<std::uint64_t>(st.faults[k].offset) + 1;
                        break;
                    case Recovery::kSkipTo:
                    case Recovery::kSkipWithValue:
                        if (st.returnCheckOffset
                            && *reinterpret_cast<std::uint64_t*>(c->Rsp)
                               == armed.at + static_cast<std::uint64_t>(st.returnCheckOffset))
                            c->Rsp += 8;
                        c->Rip = armed.at + static_cast<std::uint64_t>(st.resumeOffset);
                        if (st.recovery == Recovery::kSkipWithValue)
                            c->Rax = st.value;
                        break;
                    }
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }

            // ---- null / garbage virtual calls (the fault is at the target, not in the exe) ----
            if (code == 0xc0000005 && ep->ExceptionRecord->NumberParameters >= 2
                && ep->ExceptionRecord->ExceptionInformation[0] == 8   // execute fault
                && ep->ExceptionRecord->ExceptionInformation[1] == rip // fault at rip itself
                && !engine::ptr::Readable(static_cast<std::uintptr_t>(c->Rsp), 8))
                return EXCEPTION_CONTINUE_SEARCH;
            const std::uint64_t ra = *reinterpret_cast<std::uint64_t*>(c->Rsp);
            for (int i = 0; i < g_callCount; ++i) {
                ArmedCall& armed = g_calls[i];
                const CallSite& cv = *armed.spec;
                int k = 0;
                while (k < cv.returnCount
                       && ra != armed.at + static_cast<std::uint64_t>(cv.returnOffsets[k]))
                    ++k;
                if (k == cv.returnCount)
                    continue;
                // the call's target must be outside every module (no callee code ran)
                bool outside = (rip < 0x10000) || (rip >> 47) != 0;
                if (!outside) {
                    HMODULE m = nullptr;
                    outside = !GetModuleHandleExA(
                        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                        reinterpret_cast<LPCSTR>(rip), &m);
                }
                if (!outside)
                    return EXCEPTION_CONTINUE_SEARCH;
                const LONG64 n = InterlockedIncrement64(&armed.hits);
                if (n <= 6)
                    TO1_LOG("%s: %s recovered #%lld (%s): call to %llx returned 0 at +%x, rax %llx rcx %llx rbx %llx rsi %llx rdi %llx",
                        g_logTag, cv.name, static_cast<long long>(n), cv.description,
                        static_cast<unsigned long long>(rip), cv.returnOffsets[k],
                        static_cast<unsigned long long>(c->Rax), static_cast<unsigned long long>(c->Rcx),
                        static_cast<unsigned long long>(c->Rbx), static_cast<unsigned long long>(c->Rsi),
                        static_cast<unsigned long long>(c->Rdi));
                c->Rip = ra;
                c->Rsp += 8;
                c->Rax = 0;
                std::memset(reinterpret_cast<void*>(&c->Xmm0), 0, sizeof c->Xmm0);
                return EXCEPTION_CONTINUE_EXECUTION;
            }
            return EXCEPTION_CONTINUE_SEARCH;
        }

    } // namespace

    void Install(const Config& config)
    {
        if (config.logTag)
            g_logTag = config.logTag;
        if (g_veh)
            return;
        g_veh = AddVectoredExceptionHandler(1, reinterpret_cast<PVECTORED_EXCEPTION_HANDLER>(Veh));
    }

    int Arm(const Site& site)
    {
        if (g_siteCount >= kMaxSites)
            return 0;
        const std::uint64_t at = Find(site.rvaHint, site.signature, site.signatureLength);
        if (!at) {
            TO1_LOG("%s: %s not armed (bytes missing / not unique)", g_logTag, site.name);
            return 0;
        }
        g_sites[g_siteCount] = ArmedSite{ &site, at, 0 };
        ++g_siteCount;
        return 1;
    }

    int Arm(const CallSite& site)
    {
        if (g_callCount >= kMaxCalls)
            return 0;
        const std::uint64_t at = Find(site.rvaHint, site.signature, site.signatureLength);
        if (!at) {
            TO1_LOG("%s: %s not armed (bytes missing / not unique)", g_logTag, site.name);
            return 0;
        }
        g_calls[g_callCount] = ArmedCall{ &site, at, 0 };
        ++g_callCount;
        return 1;
    }

    void Tick()
    {
        static LONG64 seenSites[kMaxSites];
        for (int i = 0; i < g_siteCount; ++i) {
            const LONG64 n = g_sites[i].hits;
            if (n <= 6 || n == seenSites[i])
                continue;
            TO1_LOG("%s: %s %lld recoveries total", g_logTag, g_sites[i].spec->name,
                static_cast<long long>(n));
            seenSites[i] = n;
        }
        static LONG64 seenCalls[kMaxCalls];
        for (int i = 0; i < g_callCount; ++i) {
            const LONG64 n = g_calls[i].hits;
            if (n <= 6 || n == seenCalls[i])
                continue;
            TO1_LOG("%s: %s %lld recoveries total", g_logTag, g_calls[i].spec->name,
                static_cast<long long>(n));
            seenCalls[i] = n;
        }
    }

} // namespace engine::fault_guard
