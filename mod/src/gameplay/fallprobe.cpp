// fallprobe.cpp - the lethal-fall threshold fix (port of fallprobe.c's fh_install
// and fh_g_tick for the same game build).
//
// Three kill paths are repointed at our own constants in a code cave near the
// exe: the fall-die probe distance (stock 6.0 m), the fast-fall speed (stock
// -10 m/s, repointed as a 4-float vector), and the +0x278 fall-height compare
// plus its G readers (stock G ~5.9 m). The landing tier covers the new bounds.
// Each site is validated by what its rip-relative operand points at, so a moved
// instruction fails closed instead of corrupting code.
//
// Log "fall-die distance:" / "fall G site:". Not runtime-verified.

#include "fallprobe.hpp"

#include "engine/core/flag.hpp"
#include "engine/core/memory.hpp"
#include "engine/core/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace gameplay::fallprobe {

    namespace {

        struct Cave {
            float dieMin = 0.0f;        // [0]
            float speed[4] = {};        // [4..7]
            float lethalH = 0.0f;       // [8]
            float g = 0.0f;            // [9]
        };
        Cave* g_cave = nullptr;
        int   g_installed = 0;
        int   g_gState = 0;   // 0 not checked, 1 watching, 2 done / off

        // a rip-relative load / compare at s: the 4 opcode bytes, and its target is `want`
        bool RipSite(const uint8_t* s, const uint8_t op[4], const uint8_t* want)
        {
            if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(s), 8)) return false;
            if (std::memcmp(s, op, 4) != 0) return false;
            int32_t d = 0;
            std::memcpy(&d, s + 4, 4);
            return s + 8 + d == want;
        }

        bool Repoint(uint8_t* site, const uint8_t* target)
        {
            const int64_t rel = reinterpret_cast<const uint8_t*>(target) - (site + 8);
            if (rel > 0x7fffffffLL || rel < -0x80000000LL) { TO1_LOG("fall fix: cave out of rip range"); return false; }
            DWORD old = 0;
            if (!VirtualProtect(site, 8, PAGE_EXECUTE_READWRITE, &old)) return false;
            const int32_t d = static_cast<int32_t>(rel);
            std::memcpy(site + 4, &d, 4);
            VirtualProtect(site, 8, old, &old);
            FlushInstructionCache(GetCurrentProcess(), site, 8);
            return true;
        }

        // ---- the probe logging (fallprobe.c's non-fix half) --------------------
        bool ProbeOn()
        {
            static int v = 0;
            static uint64_t at = 0;
            const uint64_t now = GetTickCount64();
            if (!at || now - at > 60) { at = now; v = engine::flag::Present("t2r-fallprobe.txt") ? 1 : 0; }
            return v != 0;
        }

        using HpFn = uint64_t (*)(void*, float, uint64_t, uint64_t, uint64_t, uint64_t);
        HpFn  g_hpOrig = nullptr;
        void* g_hpObj = nullptr;
        void** g_hpSlot = nullptr;

        uint64_t HpWrap(void* t, float d, uint64_t a, uint64_t b, uint64_t c, uint64_t e)
        {
            if (d >= 50.0f) {   // every engine damage of >= 50 on OUR Player, with the call stack
                void* bt[14];
                const USHORT k = RtlCaptureStackBackTrace(1, 14, bt, nullptr);
                char st[400];
                size_t l = 0;
                st[0] = 0;
                const uint8_t* exe = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
                for (USHORT j = 0; j < k && l + 24 < sizeof st; ++j)
                    l += static_cast<size_t>(std::snprintf(st + l, sizeof st - l, " exe+%llx",
                        static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(bt[j]) - reinterpret_cast<uintptr_t>(exe))));
                TO1_LOG("fallprobe: HEALTH DAMAGE %.1f on %s (%p) from%s", static_cast<double>(d),
                    t == g_hpObj ? "OUR Player" : "an object", t, st);
            }
            return g_hpOrig(t, d, a, b, c, e);
        }

        void HpScanInstall()
        {
            uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
            auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(exe);
            auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(exe + dos->e_lfanew);
            auto* sec = IMAGE_FIRST_SECTION(nt);
            const uint64_t want = reinterpret_cast<uint64_t>(exe + 0x1feb9a0);
            int n = 0;
            for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
                if (std::memcmp(sec[i].Name, ".rdata", 6) != 0) continue;
                uint64_t* q = reinterpret_cast<uint64_t*>(exe + sec[i].VirtualAddress);
                const size_t cnt = sec[i].Misc.VirtualSize / 8;
                for (size_t k = 3; k < cnt && n < 6; ++k) {
                    if (q[k] != want || q[k - 1] < reinterpret_cast<uint64_t>(exe)
                        || q[k - 1] > reinterpret_cast<uint64_t>(exe) + 0x3000000) continue;
                    if (!g_hpOrig) g_hpOrig = reinterpret_cast<HpFn>(want);
                    DWORD old = 0;
                    VirtualProtect(&q[k], 8, PAGE_READWRITE, &old);
                    q[k] = reinterpret_cast<uint64_t>(&HpWrap);
                    VirtualProtect(&q[k], 8, old, &old);
                    TO1_LOG("fallprobe: health vtable %p slot 3 wrapped at startup", static_cast<void*>(&q[k - 3]));
                    ++n;
                }
            }
            if (!n) TO1_LOG("fallprobe: health apply-damage (exe+1feb9a0) not found in any .rdata vtable - wrapper installs at the first die-probe call");
        }

        void HpHookInstall(void* player)
        {
            static int done = 0;
            if (done || !player || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(player) + 0x610, 8)) return;
            void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(player) + 0x610);
            if (!obj || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(obj), 8)) return;
            void** vt = *reinterpret_cast<void***>(obj);
            if (!vt || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(vt), 0x20)) return;
            done = 1;
            g_hpObj = obj;
            if (vt[3] == reinterpret_cast<void*>(&HpWrap)) {
                TO1_LOG("fallprobe: our health object is %p (vtable already wrapped)", obj);
                return;
            }
            g_hpOrig = reinterpret_cast<HpFn>(vt[3]);
            g_hpSlot = &vt[3];
            DWORD old = 0;
            VirtualProtect(&vt[3], 8, PAGE_READWRITE, &old);
            vt[3] = reinterpret_cast<void*>(&HpWrap);
            VirtualProtect(&vt[3], 8, old, &old);
            TO1_LOG("fallprobe: health vtable slot 3 of %p wrapped", obj);
        }

        // exe+b56500 entry: the lethal-fall probe. Its float arg is in xmm1, which a
        // mid hook's GP context cannot read; the state pointer, player pose and
        // return site are logged.
        void DieProbeHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn()) return;
            void* self = reinterpret_cast<void*>(ctx.rcx);
            HpHookInstall(self ? *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x118) : nullptr);
            static uint64_t last = 0;
            static int nres = 0;
            const uint64_t now = GetTickCount64();
            if (now < last + 150 && nres >= 40) return;
            last = now;
            ++nres;
            const Transform pl = LOCATOR::GET_TRANSFORM(SID("player"));
            const uintptr_t ret = ctx.rsp ? *reinterpret_cast<uintptr_t*>(ctx.rsp) : 0;
            TO1_LOG("fallprobe: die-probe entered | player %.2f %.2f %.2f | state %p ret exe+%llx",
                static_cast<double>(pl.Position.x), static_cast<double>(pl.Position.y),
                static_cast<double>(pl.Position.z), self,
                static_cast<unsigned long long>(ret - reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr))));
        }

        // exe+b8acb0 entry: the fall controller whose +0x350 ground probe the kill
        // compare reads. Logs the probe and the movement queries.
        void CtlHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn()) return;
            const uint8_t* c = reinterpret_cast<const uint8_t*>(ctx.rcx);
            if (!c || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(c), 0x400)) return;
            static uint64_t last = 0;
            const uint64_t now = GetTickCount64();
            if (now < last + 33) return;
            last = now;
            const float* f = reinterpret_cast<const float*>(c + 0x340);
            const float* g = reinterpret_cast<const float*>(c + 0x350);
            TO1_LOG("fallprobe: ctl %p | probe pos %.2f %.2f %.2f | normal %.2f %.2f %.2f | dist(+370) %.3f valid(+380) %u | +340 %.2f %.2f %.2f %.2f",
                static_cast<const void*>(c), static_cast<double>(g[0]), static_cast<double>(g[1]), static_cast<double>(g[2]),
                static_cast<double>(g[4]), static_cast<double>(g[5]), static_cast<double>(g[6]),
                static_cast<double>(g[8]), c[0x380], static_cast<double>(f[0]), static_cast<double>(f[1]),
                static_cast<double>(f[2]), static_cast<double>(f[3]));
        }

        // exe+b55d40 = fall-to-ground-die Enter(state, ?, float *probe): probe = the
        // controller's ground-probe {pos xyz, w, normal xyz, w, distance at +0x20}.
        void FallDownHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn()) return;
            const float* probe = reinterpret_cast<const float*>(ctx.r8);
            if (!probe || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(probe), 0x24)) return;
            const Transform pl = LOCATOR::GET_TRANSFORM(SID("player"));
            TO1_LOG("fallprobe: FALL-TO-GROUND-DIE entered | player %.2f %.2f %.2f | probe ground %.2f %.2f %.2f normal.y %.2f distance %.2f m (kill band %.1f..16.0)",
                static_cast<double>(pl.Position.x), static_cast<double>(pl.Position.y), static_cast<double>(pl.Position.z),
                static_cast<double>(probe[0]), static_cast<double>(probe[1]), static_cast<double>(probe[2]),
                static_cast<double>(probe[5]), static_cast<double>(probe[8]),
                static_cast<double>(g_cave ? g_cave->dieMin : kFallDieMin));
        }

        // exe+b89360 = the control update: its +0x24 timer kills the fall when > 5.0 s.
        void CtlTimerHook(SafetyHookContext& ctx)
        {
            if (!ProbeOn()) return;
            const uint8_t* o = reinterpret_cast<const uint8_t*>(ctx.rcx);
            if (!o || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(o), 0x40)) return;
            static uint64_t last = 0;
            const uint64_t now = GetTickCount64();
            if (now < last + 250) return;
            last = now;
            TO1_LOG("fallprobe: ctl-update %p timer +0x24 %.3f s (kill when > 5.0 s) +0x20 %.3f",
                static_cast<const void*>(o),
                static_cast<double>(*reinterpret_cast<const float*>(o + 0x24)),
                static_cast<double>(*reinterpret_cast<const float*>(o + 0x20)));
        }

        // allocate the cave within +-2 GB of the exe (the rip displacement's range)
        Cave* AllocCave(uint8_t* exe)
        {
            SYSTEM_INFO si{};
            GetSystemInfo(&si);
            const uintptr_t gran = si.dwAllocationGranularity ? si.dwAllocationGranularity : 0x10000;
            const uintptr_t lo = reinterpret_cast<uintptr_t>(exe);
            for (uintptr_t off = 0x1000000; off < 0x70000000ull; off += 0x1000000) {
                for (int dir = 0; dir < 2; ++dir) {
                    uintptr_t hint = dir ? lo + off : (lo > off ? lo - off : 0);
                    hint &= ~(gran - 1);
                    if (!hint) continue;
                    void* p = VirtualAlloc(reinterpret_cast<void*>(hint), 0x1000,
                                           MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
                    if (p) return static_cast<Cave*>(p);
                }
            }
            return nullptr;
        }

    } // namespace

    void Install()
    {
        if (g_installed) return;
        g_installed = 1;
        // the probe / health half installs whatever the fix switch says
        HpScanInstall();
        {
            uint8_t* base = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
            const auto hp = Utility::MakeMidHook(base + 0xb56500, DieProbeHook, L"fallprobe", L"DieProbe");
            const auto ctl = Utility::MakeMidHook(base + 0xb8acb0, CtlHook, L"fallprobe", L"FallCtl");
            const auto fd = Utility::MakeMidHook(base + 0xb55d40, FallDownHook, L"fallprobe", L"FallDown");
            const auto tm = Utility::MakeMidHook(base + 0xb89360, CtlTimerHook, L"fallprobe", L"CtlTimer");
            TO1_LOG("fallprobe: die-probe hook %s, fall controller hook %s, fall-to-ground-die hook %s, control-update timer hook %s (log while t2r-fallprobe.txt exists)",
                hp ? "OK" : "FAIL", ctl ? "OK" : "FAIL", fd ? "OK" : "FAIL", tm ? "OK" : "FAIL");
            TO1_LOG("fallprobe: landing record chooser (exe+e0abd0) not hooked - all its inputs are xmm floats, unreadable in a mid hook");
        }
        if (engine::flag::Present("t2r-no-fall-fix.txt")) {
            TO1_LOG("fall fix: off (t2r-no-fall-fix.txt) - stock fall kill thresholds");
            return;
        }
        uint8_t* exe = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
        if (!exe) return;

        // ---- the predicted-drop kill distance (stock 6.0 m) ----
        uint8_t* site = exe + 0xb8ba37;
        static const uint8_t expect[4] = { 0xc5, 0xf8, 0x2f, 0x0d };   // vcomiss xmm1, [rip+..] -> exe+2b0a788
        if (!RipSite(site, expect, exe + 0x2b0a788) || *reinterpret_cast<const float*>(exe + 0x2b0a788) != 6.0f) {
            TO1_LOG("HOOK FAIL fall-die distance: exe+b8ba37 differs, not patched");
        } else {
            if (!g_cave) g_cave = AllocCave(exe);
            if (!g_cave) { TO1_LOG("fall-die distance: no memory near the exe"); return; }
            g_cave->dieMin = kFallDieMin;
            for (int i = 0; i < 4; ++i) g_cave->speed[i] = -kFallDieSpeed;
            g_cave->lethalH = kFallLethalM;
            g_cave->g = kFallLethalM;
            if (Repoint(site, reinterpret_cast<uint8_t*>(&g_cave->dieMin)))
                TO1_LOG("fall-die distance: the predicted-drop kill threshold is %.1f m (stock 6.0)", static_cast<double>(kFallDieMin));

            // ---- the fast-fall kill speed (stock -10 m/s x4) ----
            uint8_t* site2 = exe + 0xb8bb8c;
            static const uint8_t expect2[4] = { 0xc5, 0xf8, 0x10, 0x05 };   // vmovups xmm0, [rip+..] -> exe+2c06480
            const float* cst = reinterpret_cast<const float*>(exe + 0x2c06480);
            if (RipSite(site2, expect2, reinterpret_cast<const uint8_t*>(cst)) && cst[0] == -10.0f && cst[3] == -10.0f) {
                if (Repoint(site2, reinterpret_cast<uint8_t*>(g_cave->speed)))
                    TO1_LOG("fall-die speed: the fast-fall kill threshold is %.1f m/s (stock 10.0)", static_cast<double>(kFallDieSpeed));
            } else {
                TO1_LOG("HOOK FAIL fall-die speed: exe+b8bb8c differs, not patched");
            }

            // ---- the +0x278 fall-height compare ----
            uint8_t* site3 = exe + 0xb876d3;
            static const uint8_t expect3[4] = { 0xc5, 0xf8, 0x2f, 0x15 };   // vcomiss xmm2, [rip+..] -> exe+4103e9c
            if (RipSite(site3, expect3, exe + 0x4103e9c)) {
                if (Repoint(site3, reinterpret_cast<uint8_t*>(&g_cave->lethalH)))
                    TO1_LOG("fall-lethal height: the +0x278 query compares against %.1f m (stock G ~5 m)", static_cast<double>(kFallLethalM));
            } else {
                TO1_LOG("HOOK FAIL fall-lethal height: exe+b876d3 differs, not patched");
            }

            // ---- the G readers (bisect switch) ----
            if (engine::flag::Present("t2r-no-fall-sites.txt")) {
                TO1_LOG("fall G sites: off (t2r-no-fall-sites.txt)");
            } else {
                struct Site { uint32_t off; uint8_t b[4]; const char* what; };
                static const Site gs[] = {
                    { 0xb8779a, { 0xc5, 0xfa, 0x10, 0x05 }, "q280 (exe+b876f0) lethal height" },
                    { 0xb8b26a, { 0xc5, 0xfa, 0x10, 0x05 }, "fall controller lethal latch (exe+b8b26a)" },
                    { 0xe07037, { 0xc5, 0x78, 0x2f, 0x25 }, "landing function (exe+e06c90)" },
                    { 0xe07ae9, { 0xc5, 0xf8, 0x2f, 0x15 }, "landing function 2 (exe+e07780)" },
                    { 0xb87604, { 0xc5, 0xf8, 0x2f, 0x15 }, "fall height > G query (exe+b87604)" },
                };
                for (const Site& st : gs) {
                    uint8_t* s = exe + st.off;
                    if (!RipSite(s, st.b, exe + 0x4103e9c)) {
                        TO1_LOG("HOOK FAIL fall G site %s: exe+%x differs, not patched", st.what, st.off);
                        continue;
                    }
                    if (Repoint(s, reinterpret_cast<uint8_t*>(&g_cave->g)))
                        TO1_LOG("fall G site: %s now reads %.1f m from our cave (stock: the global G, 5.9)",
                            st.what, static_cast<double>(kFallLethalM));
                }
            }
        }
    }

    void Tick()
    {
        if (g_gState == 2) return;
        if (engine::flag::Present("t2r-no-fall-fix.txt") || engine::flag::Present("t2r-no-fall-g.txt")) {
            g_gState = 2;
            TO1_LOG("fall lethal G: off (switch file) - stock 5.9 m");
            return;
        }
        g_gState = 1;
        float* g = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr)) + 0x4103e9c);
        if (!engine::ptr::Writable(reinterpret_cast<uintptr_t>(g), 4)) return;
        // the game writes 5.9 again after our set: watched every frame
        if (*g > 5.85f && *g < 5.95f) {
            static int nset = 0;
            *g = kFallLethalM;
            if (nset < 8) {
                ++nset;
                TO1_LOG("fall lethal G: exe+4103e9c 5.9 -> %.1f m (the MP lethal fall height, all readers; set #%d)",
                    static_cast<double>(kFallLethalM), nset);
            }
        }
    }

    void Reset()
    {
        // the patches are process-wide; a session reset does not undo them
        g_gState = 0;
    }

} // namespace gameplay::fallprobe
