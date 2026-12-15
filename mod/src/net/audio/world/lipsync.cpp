// lipsync.cpp - voice chat moves the talker's mouth (port of tools/ext/lipsync.c).
//
// The engine's own lip sync (VoxController vtable +0xf0 -> NdLipsyncArticulationBlend)
// gets the talker's controller from the face articulation component; the face Update
// asks slot +0x140 whether the vox line is in a talking state before it starts the
// default talk facial anim. Both slots of the 7 VoxController vtables are patched:
// for a body that talks on voice chat we fill the blend with our phonemes and say
// "talking". The controller's owner is the handle at +0x50 -> [+8] with the
// generation check at +0x58 / process +0x94 (voxchar's OwnerOf).
//
// t2r-lip-test.txt = the phoneme A/B test (step 1..40, 41 mix, 42 talk anim only,
// 44 shout pose; "N hold" for screenshots). 43 (a real vox line) has no vox-play
// owner in this checkout and says so. The test's jaw measure needs jaw / headb.
//
// Log "lipsync:" / "lip test:". Not runtime-verified.

#include "net/audio/world/lipsync.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/audio/vox/voice.hpp"
#include "net/audio/vox/voxchar.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "net/ui/customize-stage.hpp"
#include "sid/sid.hpp"

#include <windows.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace net::audio::lipsync {

    namespace {

        constexpr uint64_t kImageBase = 0x140000000ULL;
        constexpr uint32_t kVtSlot    = 0xf0;
        constexpr uint32_t kFnRva     = 0x32bf50;
        constexpr uint32_t kTalkSlot  = 0x140;
        constexpr uint32_t kTalkRva   = 0x32d4e0;
        constexpr uint32_t kTalkRa    = 0x161e1c0;   // the face Update's call of slot +0x140
        constexpr int      kMax       = 10;

        // NdLipsyncArticulationBlend, 0x24 bytes.
        struct Blend {
            uint32_t at;
            uint8_t  ph[6], w[6];
            uint32_t bt;
            uint8_t  bph[6], bw[6];
            uint32_t now;
        };
        using ArtFn  = void* (*)(void*, Blend*);
        using TalkFn = unsigned char (*)(void*);

        ArtFn  g_origArt;
        TalkFn g_origTalk;

        struct Talker { int slot = -1; float amp = 0.0f; uint32_t seed = 0; uint64_t until = 0; };
        Talker g_talk[kMax];

        int      g_hooked = 0;            // 0 not yet, 1 installed, -1 failed
        int      g_test, g_testFixed, g_testHold, g_off, g_nset;
        uint8_t  g_set[40];

        volatile int g_testOvr;
        volatile LONG g_hits, g_ours, g_talks;
        volatile LONG g_nb;

        uint64_t g_nextCfg, g_tclk, g_tlast;
        int      g_testLast = -1;

        // test measure: jaw rotation relative to headb
        struct Measure { float base[4]; int baseOk, nOff, nOn; float off, on; } g_m[3];
        struct Acc { float sOff, sOn; int n; } g_acc[3][42];

        uintptr_t Exe() { return reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)); }
        uint32_t Rand(uint32_t* s) { *s = *s * 1664525u + 1013904223u; return *s >> 8; }

        uint8_t* Body(int slot)
        {
            if (slot < 0) return reinterpret_cast<uint8_t*>(engine::local_player::Ptr());
            if (slot >= 8) return nullptr;
            return reinterpret_cast<uint8_t*>(NetPlayers::BySlot(slot).Ptr());
        }

        // The VoxController of a body (character->vt[0x648]()); null when it cannot be read.
        void* VcOf(uint8_t* obj)
        {
            if (!obj || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(obj), 8)) return nullptr;
            void** vt = *reinterpret_cast<void***>(obj);
            const uintptr_t exe = Exe();
            if (!vt || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(vt) + 0x648, 8)) return nullptr;
            const uintptr_t fn = reinterpret_cast<uintptr_t>(vt[0x648 / 8]);
            if (fn < exe || fn > exe + 0x4000000) return nullptr;   // not an exe method: not a character
            void* vc = reinterpret_cast<void* (*)(void*)>(fn)(obj);
            return vc && engine::ptr::Readable(reinterpret_cast<uintptr_t>(vc), 0x40) ? vc : nullptr;
        }

        int Find(void* vc, uint64_t now)
        {
            const int n = g_nb;
            if (n <= 0) return -1;
            uint8_t* o = reinterpret_cast<uint8_t*>(voxchar::OwnerOf(reinterpret_cast<uintptr_t>(vc)));
            for (int i = 0; i < n && i < kMax; i++) {
                if (now >= g_talk[i].until) continue;
                uint8_t* body = Body(g_talk[i].slot);
                if (!body) continue;
                if (o && o == body) return i;
                if (VcOf(body) == vc) return i;
            }
            return -1;
        }

        void* ArtHook(void* vc, Blend* out)
        {
            void* r = g_origArt(vc, out);
            InterlockedIncrement(&g_hits);
            if (!out || g_off) return r;
            if (g_test) {
                const int p = g_testOvr;
                if (p < 1 || p > 41) return r;          // 42 = the talk facial anim only
                std::memset(out, 0, sizeof *out);
                if (p == 41) {                          // "mix": every phoneme allowed, a new pair every 90 ms
                    uint32_t s = 0x2545f491u ^ static_cast<uint32_t>(GetTickCount64() / 90);
                    Rand(&s);
                    out->ph[0] = static_cast<uint8_t>(1 + Rand(&s) % 40); out->w[0] = 100;
                    out->ph[1] = static_cast<uint8_t>(1 + Rand(&s) % 40); out->w[1] = 40;
                    if (out->ph[1] == out->ph[0]) out->ph[1] = out->w[1] = 0;
                } else {
                    out->ph[0] = static_cast<uint8_t>(p);
                    out->w[0] = 100;
                }
                return r;
            }
            if (!g_nset) return r;
            const uint64_t now = GetTickCount64();
            const int i = Find(vc, now);
            if (i < 0) return r;
            float a = g_talk[i].amp;
            if (a <= 0.02f) return r;
            if (a > 1.0f) a = 1.0f;
            uint32_t s = g_talk[i].seed ^ static_cast<uint32_t>(now / 90);   // a new mouth shape every 90 ms
            Rand(&s);
            std::memset(out, 0, sizeof *out);
            out->ph[0] = g_set[Rand(&s) % g_nset]; out->w[0] = static_cast<uint8_t>(a * 100.0f);
            out->ph[1] = g_set[Rand(&s) % g_nset]; out->w[1] = static_cast<uint8_t>(a * 40.0f);
            if (out->ph[1] == out->ph[0]) out->ph[1] = out->w[1] = 0;
            InterlockedIncrement(&g_ours);
            return r;
        }

        unsigned char TalkHook(void* vc)
        {
            const unsigned char r = g_origTalk(vc);
            if (r || g_off) return r;
            const uint32_t ra = static_cast<uint32_t>(
                reinterpret_cast<uintptr_t>(__builtin_return_address(0)) - Exe());
            if (ra != kTalkRa) return r;
            if (g_test) {
                if (g_testOvr && g_testOvr <= 42) { InterlockedIncrement(&g_talks); return 1; }
                return r;
            }
            const int i = Find(vc, GetTickCount64());
            if (i < 0 || g_talk[i].amp <= 0.02f) return r;
            InterlockedIncrement(&g_talks);
            return 1;
        }

        void Install()
        {
            if (g_hooked) return;
            const uintptr_t exe = Exe();
            g_origArt = reinterpret_cast<ArtFn>(exe + kFnRva);
            g_origTalk = reinterpret_cast<TalkFn>(exe + kTalkRva);
            static const uint64_t VT[] = { 0x142b09a78ULL, 0x142b0fce0ULL, 0x142b6f830ULL,
                                           0x142c4e940ULL, 0x142c4eb10ULL, 0x142ced4f8ULL, 0x142ced6f8ULL };
            int n = 0, nt = 0, bad = 0;
            for (size_t i = 0; i < sizeof VT / sizeof *VT; i++)
                for (int k = 0; k < 2; k++) {
                    // VT[] = the +0xf0 slot itself; +0x140 = VT[] + 0x50 (same in all 7)
                    void** slot = reinterpret_cast<void**>(exe + (VT[i] - kImageBase) + (k ? kTalkSlot - kVtSlot : 0));
                    void* want = k ? reinterpret_cast<void*>(g_origTalk) : reinterpret_cast<void*>(g_origArt);
                    void* ours = k ? reinterpret_cast<void*>(&TalkHook) : reinterpret_cast<void*>(&ArtHook);
                    if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(slot), 8)) { bad++; continue; }
                    if (*slot != ours) {
                        if (*slot != want) { bad++; continue; }
                        DWORD old;
                        if (!VirtualProtect(slot, 8, PAGE_READWRITE, &old)) { bad++; continue; }
                        *slot = ours;
                        VirtualProtect(slot, 8, old, &old);
                    }
                    if (k) nt++; else n++;
                }
            g_hooked = n ? 1 : -1;
            TO1_LOG("lipsync: articulation slot +0x%x patched in %d, talk slot +0x%x in %d of %d VoxController vtables%s (marker lip-1124o)",
                kVtSlot, n, kTalkSlot, nt, static_cast<int>(sizeof VT / sizeof *VT),
                bad ? " - some slots differ" : "");
        }

        void Cfg()
        {
            g_off = 0; g_test = 0; g_testFixed = 0; g_testHold = 0; g_nset = 0;
            for (int i = 1; i <= 40; i++) g_set[g_nset++] = static_cast<uint8_t>(i);
            FILE* f = engine::exe_side::Open("t2r-lip-test.txt", "r");
            if (f) {
                int p = 0; char w[16] = {0};
                const int k = std::fscanf(f, "%d %15s", &p, w);
                if (k >= 1 && p >= 1 && p <= 44) g_testFixed = p;
                if (k == 2 && !std::strcmp(w, "hold") && g_testFixed) g_testHold = 1;
                std::fclose(f);
                g_test = 1;
            }
            f = engine::exe_side::Open("t2r-lip.txt", "r");
            if (f) {
                char ln[256];
                while (std::fgets(ln, sizeof ln, f)) {
                    ln[std::strcspn(ln, "\r\n")] = 0;
                    if (!std::strcmp(ln, "off")) g_off = 1;
                    else if (!std::strncmp(ln, "set=", 4)) {
                        g_nset = 0;
                        for (char* p = ln + 4; *p && g_nset < 40; ) {
                            const int v = static_cast<int>(std::strtol(p, &p, 10));
                            if (v >= 1 && v <= 40) g_set[g_nset++] = static_cast<uint8_t>(v);
                            while (*p == ',' || *p == ' ') p++;
                            if (*p && (*p < '0' || *p > '9')) break;
                        }
                    }
                }
                std::fclose(f);
            }
        }

        // ---- the phoneme test measure (jaw relative to headb) -------------------------
        int Rel(int f, float r[4])
        {
            const uint64_t id = f < 2 ? net::ui::customize::stage::ModelId(f)
                                      : (net::match::liveness::Live() ? SID("player") : 0);
            if (!id) return 0;
            float pj[3], qj[4] = {}, ph[3], qh[4] = {};
            if (!engine::object::JointLocator(id, "jaw", pj, qj) || !engine::object::JointLocator(id, "headb", ph, qh)) {
                static int nl;
                if (nl++ < 4) TO1_LOG("lip test: model %d has no jaw / headb locator", f);
                return 0;
            }
            const float x = -qh[0], y = -qh[1], z = -qh[2], w = qh[3];   // rel = conj(qh) * qj (xyzw)
            r[0] = w * qj[0] + x * qj[3] + y * qj[2] - z * qj[1];
            r[1] = w * qj[1] - x * qj[2] + y * qj[3] + z * qj[0];
            r[2] = w * qj[2] + x * qj[1] - y * qj[0] + z * qj[3];
            r[3] = w * qj[3] - x * qj[0] - y * qj[1] - z * qj[2];
            return 1;
        }

        void MeasureOne(int f, uint64_t t)
        {
            float r[4];
            if (!Rel(f, r)) return;
            if (!g_m[f].baseOk) { std::memcpy(g_m[f].base, r, sizeof r); g_m[f].baseOk = 1; return; }
            float d = std::fabs(r[0] * g_m[f].base[0] + r[1] * g_m[f].base[1]
                             + r[2] * g_m[f].base[2] + r[3] * g_m[f].base[3]);
            if (d > 1.0f) d = 1.0f;
            const float deg = 2.0f * std::acos(d) * 57.29578f;
            if (t < 1500) { if (deg > g_m[f].off) g_m[f].off = deg; g_m[f].nOff++; }
            else if (t >= 2000) { if (deg > g_m[f].on) g_m[f].on = deg; g_m[f].nOn++; }
        }

        // The test controls 43 (a real vox line) / 44 (the shout emotion pose).
        void TestControl(int p, uint64_t now)
        {
            if (p == 43) {
                // a real vox line: play the screen line at exe+0xA7660[(now/4000)%7]
                // through the engine's vox-play function at exe+0x4B800.
                const uintptr_t exe = Exe();
                const char* const* scr = reinterpret_cast<const char* const*>(exe + 0xA7660);
                if (!engine::ptr::Readable(reinterpret_cast<uintptr_t>(scr), 8)) return;
                const char* line = scr[(now / 4000) % 7];
                if (!line || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(line), 1)) return;
                using VoxPlay = void(__fastcall*)(uint64_t, uint32_t, uint64_t);
                const uintptr_t voxFn = exe + 0x4B800;
                if (voxFn < exe || voxFn > exe + 0x4000000 || !engine::ptr::Readable(voxFn, 8)) return;
                const int me = net::session::MySlot();
                if (me < 0) return;
                reinterpret_cast<VoxPlay>(voxFn)(0, static_cast<uint32_t>(me), SID(line));
                TO1_LOG("lip test: step 43 vox line %s on slot %d", line, me);
            } else if (p == 44) {
                const float secs = 1.5f, fade = 0.1f, w = 1.0f;
                if (net::match::liveness::Live())
                    DC::Call<"player-set-emotion">(SID("shout"), secs, fade, w);
                for (int m = 0; m < 2; m++) {
                    const uint64_t id = net::ui::customize::stage::ModelId(m);
                    if (!id) continue;
                    const uint64_t r = DC::Call<"npc-set-emotion">(id, SID("shout"), secs, fade, w);
                    TO1_LOG("lip test: stage model %d shout -> %llx", m, static_cast<unsigned long long>(r));
                }
            }
        }

    } // namespace

    void Tick()
    {
        const uint64_t now = GetTickCount64();
        if (!g_nextCfg || now >= g_nextCfg) {
            g_nextCfg = now + 3000;
            const int was = g_test, wset = g_nset;
            Cfg();
            if (was != g_test || wset != g_nset)
                TO1_LOG("lipsync: %s, %d phoneme(s) in the voice set%s",
                    g_test ? "PHONEME TEST" : "voice chat", g_nset, g_off ? " (off: t2r-lip.txt)" : "");
        }
        if (!g_hooked) Install();
        if (g_hooked < 0) return;

        if (g_test && g_testHold) {                    // screenshots: the step stays on
            static uint64_t next; static int lastp;
            const int p = g_testFixed;
            g_testOvr = p;
            if (p != lastp) { next = 0; lastp = p; TO1_LOG("lip test: HOLD step %d", p); }
            if (now >= next && (p == 43 || p == 44)) {
                next = now + (p == 43 ? 4000 : 1200);
                TestControl(p, now);
            }
            return;
        }

        if (g_test) {
            // the test clock runs only while a body can be measured
            float rr[4];
            int any = 0;
            for (int f = 0; f < 3; f++) any |= Rel(f, rr);
            const uint64_t dt = g_tlast ? now - g_tlast : 0;
            g_tlast = now;
            if (!any) { g_testOvr = 0; return; }
            g_tclk += dt > 100 ? 100 : dt;
            const uint64_t step = g_tclk / 3000, t = g_tclk % 3000;
            const int idx = static_cast<int>(step % 41);
            const int p = g_testFixed ? g_testFixed : idx ? idx : 41;   // 41 = mix
            if (static_cast<int>(step) != g_testLast) {
                const int lp = g_testLast < 0 ? -1
                    : g_testFixed ? g_testFixed
                    : (g_testLast % 41) ? g_testLast % 41 : 41;
                for (int f = 0; f < 3 && lp > 0; f++)
                    if (g_m[f].nOff && g_m[f].nOn) {
                        TO1_LOG("lip test: phoneme %d model %d jaw off %.2f on %.2f deg (samples %d / %d)",
                            lp, f, static_cast<double>(g_m[f].off), static_cast<double>(g_m[f].on),
                            g_m[f].nOff, g_m[f].nOn);
                        g_acc[f][lp].sOff += g_m[f].off;
                        g_acc[f][lp].sOn += g_m[f].on;
                        g_acc[f][lp].n++;
                    }
                if (idx == 0 && g_testLast >= 0) {
                    TO1_LOG("lip test: cycle done (articulation calls so far %ld, talk says %ld)",
                        static_cast<long>(g_hits), static_cast<long>(g_talks));
                    for (int f = 0; f < 3; f++) {
                        char ln[900]; int o = 0;
                        for (int q = 1; q <= 41 && o < static_cast<int>(sizeof ln) - 24; q++)
                            if (g_acc[f][q].n)
                                o += std::snprintf(ln + o, sizeof ln - static_cast<size_t>(o), " %d:%.1f", q,
                                    static_cast<double>((g_acc[f][q].sOn - g_acc[f][q].sOff) / g_acc[f][q].n));
                        if (o) TO1_LOG("lip test: model %d mean on-off deg:%s", f, ln);
                    }
                }
                std::memset(g_m, 0, sizeof g_m);
                g_testLast = static_cast<int>(step);
            }
            const int was = g_testOvr;
            g_testOvr = t >= 1500 ? p : 0;
            if (!was && g_testOvr == 43) TestControl(43, now);
            else if (!was && g_testOvr == 44) TestControl(44, now);
            if (t >= 1200) for (int f = 0; f < 3; f++) MeasureOne(f, t);
            return;
        }

        g_testLast = -1; g_testOvr = 0; g_tlast = 0;
        if (!voice::Enabled() || !net::match::liveness::Live()) { g_nb = 0; return; }
        int n = 0;
        const int me = net::session::MySlot();
        if (voice::TalkingSelf()) {
            float a = static_cast<float>(voice::LevelSelf()) / 1000.0f;
            if (a > 1.0f) a = 1.0f;
            if (n < kMax && Body(-1)) { g_talk[n].slot = -1; g_talk[n].amp = a * 2.5f; g_talk[n].seed = 0x9e3779b9u; g_talk[n].until = now + 250; n++; }
        }
        for (uint32_t s = 0; s < 8; s++) {
            if (static_cast<int>(s) == me || !voice::Talking(s)) continue;
            if (n >= kMax || !Body(static_cast<int>(s))) continue;
            g_talk[n].slot = static_cast<int>(s);
            g_talk[n].amp = static_cast<float>(voice::Level(s)) / 3.0f * 2.5f;
            g_talk[n].seed = 0x85ebca6bu * (s + 1);
            g_talk[n].until = now + 250;
            n++;
        }
        g_nb = n;
        static uint64_t nextLog; static int nl;
        if (n && now >= nextLog && nl < 20) {
            nextLog = now + 30000;
            nl++;
            TO1_LOG("lipsync: %d talking bod%s, articulation calls %ld, ours %ld, talk %ld",
                n, n == 1 ? "y" : "ies", static_cast<long>(g_hits), static_cast<long>(g_ours), static_cast<long>(g_talks));
        }
    }

    void Reset()
    {
        for (Talker& t : g_talk) t = Talker{};
        g_nb = 0;
        g_tclk = g_tlast = 0;
        g_testLast = -1;
        g_testOvr = 0;
        std::memset(g_m, 0, sizeof g_m);
        std::memset(g_acc, 0, sizeof g_acc);
        g_nextCfg = 0;
    }

} // namespace net::audio::lipsync
