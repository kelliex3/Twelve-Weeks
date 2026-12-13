// The one vectored exception handler for registered engine fault sites.

#include "engine/core/diag/fault-guard.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/scan.hpp"

#include "engine/core/memory/ptr.hpp"
#include "log.hpp"

#include <windows.h>

#include <atomic>
#include <cstddef>
#include <cstring>

namespace engine::fault_guard {

    namespace {

        constexpr int kMaxSites = 64;
        constexpr int kMaxCalls = 16;
        constexpr LONG kFirstChance = 1;             // AddVectoredExceptionHandler
        constexpr LONG kRegisterLogs = 6;            // per site, with registers
        constexpr std::size_t kReturnAddressBytes = sizeof(std::uint64_t);
        constexpr std::uint64_t kInt3Bytes = 1;      // step over the breakpoint
        constexpr std::uint64_t kMinUserAddress = 0x10000;
        constexpr unsigned kUserAddressBits = 47;    // canonical x64 user addresses
        constexpr ULONG_PTR kExecuteFault = 8;       // ExceptionInformation[0]: 8 = execute

        // The VEH must never take a lock (it can run on a thread that already
        // holds one): the counters must be lock-free atomics.
        static_assert(std::atomic<long long>::is_always_lock_free,
            "the VEH counters must be lock-free");

        struct ArmedSite {
            const Site* spec;
            std::uint64_t at;
            std::atomic<long long> hits{ 0 };   // recovered count (atomic, hook threads increment)
        };
        struct ArmedCall {
            const CallSite* spec;
            std::uint64_t at;
            std::atomic<long long> hits{ 0 };
        };

        ArmedSite g_sites[kMaxSites];
        int g_siteCount;
        ArmedCall g_calls[kMaxCalls];
        int g_callCount;
        const char* g_logTag = "fault-guard";
        PVOID g_veh = nullptr;

        // The pinned RVA when its pattern still matches, else the unique match.
        std::uint64_t Find(const Patterns::Pattern* pat, std::uint32_t rvaHint)
        {
            if (!pat)
                return 0;
            std::uint8_t* const pinned = engine::exe::At(rvaHint);
            if (engine::scan::Pinned(*pat, reinterpret_cast<std::uintptr_t>(pinned)))
                return reinterpret_cast<std::uint64_t>(pinned);
            return reinterpret_cast<std::uint64_t>(engine::scan::Unique(*pat));
        }

        // Is `rip` outside every loaded module? Fast reject for the low range and
        // the non-canonical upper half, then ask the loader.
        bool OutsideEveryModule(std::uint64_t rip)
        {
            if (rip < kMinUserAddress || (rip >> kUserAddressBits) != 0)
                return true;
            HMODULE m = nullptr;
            return !GetModuleHandleExA(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCSTR>(rip), &m);
        }

        // The register edits a recovery makes, named by intent. CONTEXT is the
        // only mechanism that can resume an arbitrary faulting instruction, so
        // this wraps it rather than replacing it.
        class FaultContext {
        public:
            explicit FaultContext(CONTEXT& c) : c_(c) {}

            std::uint64_t Rip() const { return c_.Rip; }
            std::uint64_t StackTop() const { return *reinterpret_cast<std::uint64_t*>(c_.Rsp); }

            // kReturnValue: the caller sees `value`; resume after the call.
            void ReturnValue(std::uint64_t value, int stackAdjust)
            {
                c_.Rax = value;
                c_.Rip = StackTop();
                c_.Rsp += kReturnAddressBytes + static_cast<std::uint64_t>(stackAdjust);
            }

            // kStepOver: continue after the faulting instruction.
            void StepOver(std::uint64_t instructionBytes)
            {
                c_.Rip += instructionBytes;
            }

            // kSkipTo: jump to `target`.
            void ResumeAt(std::uint64_t target)
            {
                c_.Rip = target;
            }

            // kSkipTo: pop the return address only when it is the expected one.
            void PopReturnAddressIf(std::uint64_t expected)
            {
                if (StackTop() == expected)
                    c_.Rsp += kReturnAddressBytes;
            }

            void SetRax(std::uint64_t value) { c_.Rax = value; }

            // The guarded virtual call is skipped: the caller resumes after it
            // with a zeroed integer and vector answer, as a null call would give.
            void SkipCall(std::uint64_t returnAddress)
            {
                c_.Rip = returnAddress;
                c_.Rsp += kReturnAddressBytes;
                c_.Rax = 0;
                std::memset(reinterpret_cast<void*>(&c_.Xmm0), 0, sizeof c_.Xmm0);
            }

        private:
            CONTEXT& c_;
        };

        LONG Veh(EXCEPTION_POINTERS* ep)
        {
            const DWORD code = ep->ExceptionRecord->ExceptionCode;
            if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_BREAKPOINT)
                return EXCEPTION_CONTINUE_SEARCH;
            CONTEXT* c = ep->ContextRecord;
            FaultContext fc(*c);
            const std::uint64_t rip = fc.Rip();

            for (int i = 0; i < g_siteCount; ++i) {
                ArmedSite& armed = g_sites[i];
                const Site& st = *armed.spec;
                for (int k = 0; k < st.faultCount; ++k) {
                    if (rip != armed.at + static_cast<std::uint64_t>(st.faults[k].offset))
                        continue;
                    const long long n = armed.hits.fetch_add(1, std::memory_order_relaxed) + 1;
                    if (n <= kRegisterLogs)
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
                        fc.ReturnValue(st.value, st.faults[k].stackAdjust);
                        break;
                    case Recovery::kStepOver:
                        fc.StepOver(kInt3Bytes);
                        break;
                    case Recovery::kSkipTo:
                    case Recovery::kSkipWithValue:
                        if (st.returnCheckOffset)
                            fc.PopReturnAddressIf(armed.at + static_cast<std::uint64_t>(st.returnCheckOffset));
                        fc.ResumeAt(armed.at + static_cast<std::uint64_t>(st.resumeOffset));
                        if (st.recovery == Recovery::kSkipWithValue)
                            fc.SetRax(st.value);
                        break;
                    }
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }

            // ---- null / garbage virtual calls (the fault is at the target, not in the exe) ----
            if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2
                && ep->ExceptionRecord->ExceptionInformation[0] == kExecuteFault
                && ep->ExceptionRecord->ExceptionInformation[1] == rip // fault at rip itself
                && !engine::ptr::Readable(static_cast<std::uintptr_t>(c->Rsp), kReturnAddressBytes))
                return EXCEPTION_CONTINUE_SEARCH;
            const std::uint64_t ra = fc.StackTop();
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
                if (!OutsideEveryModule(rip))
                    return EXCEPTION_CONTINUE_SEARCH;
                const long long n = armed.hits.fetch_add(1, std::memory_order_relaxed) + 1;
                if (n <= kRegisterLogs)
                    TO1_LOG("%s: %s recovered #%lld (%s): call to %llx returned 0 at +%x, rax %llx rcx %llx rbx %llx rsi %llx rdi %llx",
                        g_logTag, cv.name, static_cast<long long>(n), cv.description,
                        static_cast<unsigned long long>(rip), cv.returnOffsets[k],
                        static_cast<unsigned long long>(c->Rax), static_cast<unsigned long long>(c->Rcx),
                        static_cast<unsigned long long>(c->Rbx), static_cast<unsigned long long>(c->Rsi),
                        static_cast<unsigned long long>(c->Rdi));
                fc.SkipCall(ra);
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
        g_veh = AddVectoredExceptionHandler(kFirstChance, reinterpret_cast<PVECTORED_EXCEPTION_HANDLER>(Veh));
    }

    int Arm(const Site& site)
    {
        if (g_siteCount >= kMaxSites)
            return 0;
        const std::uint64_t at = Find(site.pattern, site.rvaHint);
        if (!at) {
            TO1_LOG("%s: %s not armed (bytes missing / not unique)", g_logTag, site.name);
            return 0;
        }
        g_sites[g_siteCount].spec = &site;
        g_sites[g_siteCount].at = at;
        g_sites[g_siteCount].hits.store(0, std::memory_order_relaxed);
        ++g_siteCount;
        return 1;
    }

    int Arm(const CallSite& site)
    {
        if (g_callCount >= kMaxCalls)
            return 0;
        const std::uint64_t at = Find(site.pattern, site.rvaHint);
        if (!at) {
            TO1_LOG("%s: %s not armed (bytes missing / not unique)", g_logTag, site.name);
            return 0;
        }
        g_calls[g_callCount].spec = &site;
        g_calls[g_callCount].at = at;
        g_calls[g_callCount].hits.store(0, std::memory_order_relaxed);
        ++g_callCount;
        return 1;
    }

    void Tick()
    {
        static long long seenSites[kMaxSites];
        for (int i = 0; i < g_siteCount; ++i) {
            const long long n = g_sites[i].hits.load(std::memory_order_relaxed);
            if (n <= kRegisterLogs || n == seenSites[i])
                continue;
            TO1_LOG("%s: %s %lld recoveries total", g_logTag, g_sites[i].spec->name,
                static_cast<long long>(n));
            seenSites[i] = n;
        }
        static long long seenCalls[kMaxCalls];
        for (int i = 0; i < g_callCount; ++i) {
            const long long n = g_calls[i].hits.load(std::memory_order_relaxed);
            if (n <= kRegisterLogs || n == seenCalls[i])
                continue;
            TO1_LOG("%s: %s %lld recoveries total", g_logTag, g_calls[i].spec->name,
                static_cast<long long>(n));
            seenCalls[i] = n;
        }
    }

} // namespace engine::fault_guard
