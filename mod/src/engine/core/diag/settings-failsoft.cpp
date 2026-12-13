// settings-failsoft.cpp - the settings pool fail-soft (port of
// tools/ext/settings_probe.c, same game build).
//
// AllocSetting asserts when a bucket's bitmap has no slot under the limit. The
// first instruction of the assert block (addresses::kSettingsAllocAssert) is
// redirected to a stub that counts, keeps the slot index (rdi) and bucket (r15),
// returns 0 (no setting) and jumps to the function's own epilogue
// (addresses::kSettingsAllocEpilogue). NewSetting's callers test rax, so the
// setting is dropped instead of crashing.
//
// The ext's separate NewSetting guard hook is settings-guard.cpp.
//
// Log "settings fail-soft:". Not runtime-verified.

#include "engine/core/diag/settings-probe.hpp"
#include "engine/core/diag/settings-probe-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/settings.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace gameplay::settings_probe::detail {

    namespace {

        // The assert block the redirect reads: the guard compare just before the
        // redirect point, then the instruction pair it replaces. A typed view so
        // the two offsets are named and pinned.
        struct AllocAssertSite {
            std::uint8_t guard[9];  ///< <c>-9</c>: cmp rdi, rax ; jb (slot under the limit)
            std::uint8_t body[7];   ///< <c>0</c>: xor edx, edx ; mov [rsp+50h], rbx
        };
        static_assert(offsetof(AllocAssertSite, body) == 9);
        static_assert(sizeof(AllocAssertSite) == 16);

        // The jmp rel32 written over the first bytes of `body`.
        constexpr std::size_t kRedirectBytes = 5;
        // The stub allocation: code first, then its counters (slot index, bucket).
        constexpr std::size_t kStubBytes   = 128;
        constexpr std::size_t kStubData    = 64;
        constexpr std::size_t kStubCodeMax = 32;

        // The first burst is logged at once, then one line per kReportMs.
        constexpr LONG      kReportBurst = 3;
        constexpr ULONGLONG kReportMs    = 5000;

        volatile LONG*     g_cnt  = nullptr;
        volatile uint64_t* g_last = nullptr;   // [0] slot index, [1] bucket

        bool Off()
        {
            return engine::flag::Present("t2r-no-settings-failsoft.txt");
        }

        // Append the rip-relative displacement to `target` after the opcode
        // bytes already in code[0, n): the next instruction starts at n + 4.
        void EmitDisp(std::uint8_t* code, std::size_t& n, const std::uint8_t* at,
                      const void* target)
        {
            const auto rel = static_cast<std::int32_t>(
                reinterpret_cast<std::intptr_t>(target)
                    - reinterpret_cast<std::intptr_t>(at + n + sizeof(std::int32_t)));
            std::memcpy(code + n, &rel, sizeof rel);
            n += sizeof rel;
        }

        void FailSoftInstall()
        {
            if (Off()) {
                TO1_LOG("settings fail-soft: off (t2r-no-settings-failsoft.txt)");
                return;
            }
            auto* site = engine::exe::At<AllocAssertSite>(
                engine::addresses::kSettingsAllocAssert - offsetof(AllocAssertSite, body));
            if (!engine::scan::Pinned(Patterns::SettingsAllocAssertBlock, reinterpret_cast<std::uintptr_t>(site))
                || !engine::scan::Pinned(Patterns::SettingsAllocEpilogue,
                    reinterpret_cast<std::uintptr_t>(engine::exe::At(engine::addresses::kSettingsAllocEpilogue)))) {
                TO1_LOG("HOOK FAIL settings fail-soft: exe code differs, not installed");
                return;
            }
            auto* stub = static_cast<std::uint8_t*>(engine::patch::AllocNear(site->body, kStubBytes));
            if (!stub) { TO1_LOG("HOOK FAIL settings fail-soft: no stub memory"); return; }
            std::uint8_t* data = stub + kStubData;
            g_cnt = reinterpret_cast<volatile LONG*>(data);
            g_last = reinterpret_cast<volatile uint64_t*>(data + 8);

            std::uint8_t code[kStubCodeMax];
            std::size_t n = 0;
            code[n++] = 0xf0; code[n++] = 0xff; code[n++] = 0x05;   // lock inc dword [rip+cnt]
            EmitDisp(code, n, stub, data);
            code[n++] = 0x48; code[n++] = 0x89; code[n++] = 0x3d;   // mov [rip+last], rdi
            EmitDisp(code, n, stub, data + 8);
            code[n++] = 0x4c; code[n++] = 0x89; code[n++] = 0x3d;   // mov [rip+last+8], r15
            EmitDisp(code, n, stub, data + 16);
            code[n++] = 0x31; code[n++] = 0xc0;                     // xor eax, eax
            code[n++] = 0xe9;                                       // jmp epilogue
            EmitDisp(code, n, stub, engine::exe::At(engine::addresses::kSettingsAllocEpilogue));
            if (!engine::patch::WriteCode(stub, code, n)) {
                TO1_LOG("HOOK FAIL settings fail-soft: stub not writable");
                return;
            }

            std::uint8_t jmp[kRedirectBytes] = { 0xe9 };
            const auto rel = static_cast<std::int32_t>(
                reinterpret_cast<std::intptr_t>(stub)
                    - reinterpret_cast<std::intptr_t>(site->body + kRedirectBytes));
            std::memcpy(jmp + 1, &rel, sizeof rel);
            if (!engine::patch::WriteCode(site->body, jmp, sizeof jmp)) {
                TO1_LOG("HOOK FAIL settings fail-soft: site not writable");
                return;
            }
            TO1_LOG("settings fail-soft: installed at exe+%x (stub %p) - a full settings bucket drops the new setting instead of the int3 at exe+1552b4d",
                static_cast<unsigned>(engine::addresses::kSettingsAllocAssert), static_cast<void*>(stub));
        }

        void FailSoftReport()
        {
            static LONG seen = 0;
            static ULONGLONG last = 0;
            if (!g_cnt || *g_cnt == seen) return;
            const LONG n = *g_cnt;
            const ULONGLONG t = ::engine::frame::Ms();
            if (seen >= kReportBurst && t - last < kReportMs) return;
            last = t;
            const auto* ctl = engine::exe::At<engine::types::SettingsControl>(
                engine::addresses::kSettingsControl);
            const uint64_t bucket = g_last[1];
            const uint32_t mx = engine::ptr::Load<uint32_t>(&ctl->header.maxSettings);
            const uint32_t prio = bucket < engine::types::kSettingsBuckets
                ? engine::ptr::Load<uint32_t>(&ctl->header.priority[bucket]) : 0;
            const std::uint8_t* exe = engine::exe::Bytes();
            TO1_LOG("settings fail-soft: %ld setting(s) not applied, the settings pool was full (total %ld; bucket %llu priority %u, slot index %llu, max %u; last empty NewSetting: caller exe+%llx, value at exe+%llx, priority %llu, %ld empty so far) - was the exe+1552b4d crash",
                static_cast<long>(n - seen), static_cast<long>(n), static_cast<unsigned long long>(bucket), prio,
                static_cast<unsigned long long>(g_last[0]), mx,
                g_nullRa ? static_cast<unsigned long long>(g_nullRa - reinterpret_cast<uint64_t>(exe)) : 0ULL,
                g_nullVal ? static_cast<unsigned long long>(g_nullVal - reinterpret_cast<uint64_t>(exe)) : 0ULL,
                static_cast<unsigned long long>(g_nullPrio), static_cast<long>(g_nullSettings));
            seen = n;
        }

    } // namespace

    void InstallFailSoft() { FailSoftInstall(); }
    void TickFailSoft() { FailSoftReport(); }

} // namespace gameplay::settings_probe::detail
