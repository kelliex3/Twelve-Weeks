// visdiag.cpp - body-visibility diagnostics (the identity / position / pose /
// context half of tools/ext/visdiag.c).
//
// Log "visdiag:". Not runtime-verified.

#include "visdiag.hpp"

#include "engine/flag.hpp"
#include "engine/frame.hpp"
#include "engine/joints.hpp"
#include "engine/local-player.hpp"
#include "engine/object.hpp"
#include "engine/armor-rig.hpp"
#include "engine/ptr.hpp"
#include "engine/transform.hpp"
#include "engine/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::visdiag {

    namespace {

        constexpr unsigned kMaxLines = 4000;
        unsigned g_lines = 0;

        struct Prev { uint64_t h = 0; float pos[3] = {}; float pel = 0.0f; int dc48 = -1; int meshVis = -1, meshN = 0;
                      int coatVis = -1; float coatDist = -1.0f; int coatFar = -1; int hid = 0; void* hideRA = nullptr; int valid = 0; };
        Prev g_prev[9];   // [0] own body, [1..8] puppet slots

        bool Off()
        {
            static int v = -1;
            if (v < 0) v = engine::flag::Present("t2r-no-visdiag.txt") ? 1 : 0;
            return v != 0;
        }

        // ---- hidden-by-us (ext vd_note_hide / vd_hidden_by_us) --------------------------
        // Records hide-object-for-one-frame calls our own code makes on a handle,
        // so the torso keeper can skip pieces we hid ourselves and the change log
        // can say "HIDDEN BY US".
        struct VdHide { uint64_t h = 0; uint64_t frame = 0; void* ra = nullptr; };
        VdHide g_vdHide[32];
        unsigned g_vdHideN = 0;

        void NoteHide(uint64_t h, void* ra) noexcept
        {
            VdHide& e = g_vdHide[g_vdHideN & 31];
            e.h = h; e.frame = engine::frame::Count(); e.ra = ra;
            g_vdHideN++;
        }

        bool HiddenByUsImpl(uint64_t h, void** ra) noexcept
        {
            const uint64_t frame = engine::frame::Count();
            for (int i = 0; i < 32; i++) {
                if (g_vdHide[i].h == h && g_vdHide[i].frame && g_vdHide[i].frame + 1 >= frame) {
                    if (ra) *ra = g_vdHide[i].ra;
                    return true;
                }
            }
            return false;
        }

        void HideObjectForOneFrame(uint64_t h) noexcept
        {
            NoteHide(h, __builtin_return_address(0));
            DcValue args{};
            args.val[0] = h;
            const DcValue* rec = DcManager::Lookup(SID("hide-object-for-one-frame"));
            if (rec && rec->val[SCRIPT_FUNC_INDEX]) {
                using Fn = uint64_t(__fastcall*)(int, DcValue*, uint64_t);
                reinterpret_cast<Fn>(rec->val[SCRIPT_FUNC_INDEX])(1, &args, 0);
            }
        }

        const char* WhoName(int who, char* b, size_t n)
        {
            if (who < 0) std::snprintf(b, n, "own");
            else std::snprintf(b, n, "slot %d", who);
            return b;
        }

        void LogChange(int who, const Prev& p, const Body& b, const char* why)
        {
            if (g_lines >= kMaxLines) return;
            ++g_lines;
            char w[24];
            TO1_LOG("visdiag: %s %s | h %llx (was %llx) proc %llx pos %.2f %.2f %.2f (was %.2f %.2f %.2f) pelvis %+.2f dc48 %d (was %d) meshes %d/%d (was %d/%d) ctx %02x",
                WhoName(who, w, sizeof w), why,
                static_cast<unsigned long long>(b.h), static_cast<unsigned long long>(p.h),
                static_cast<unsigned long long>(b.proc),
                static_cast<double>(b.pos[0]), static_cast<double>(b.pos[1]), static_cast<double>(b.pos[2]),
                static_cast<double>(p.pos[0]), static_cast<double>(p.pos[1]), static_cast<double>(p.pos[2]),
                static_cast<double>(b.pelvisOverRoot), b.dc48, p.dc48, b.meshVis, b.meshN, p.meshVis, p.meshN, b.ctx);
            TO1_LOG("visdiag: %s coat: visible meshes %d -> %d, coat prop %.2f m -> %.2f m from the body",
                w, p.coatVis, b.coatVis, static_cast<double>(p.coatDist), static_cast<double>(b.coatDist));
            if (b.hid) {
                void* ra = b.hideRA;
                TO1_LOG("visdiag: %s hidden by us (calling address %p)", w, ra);
            }
        }

    } // namespace

    namespace {

        // ---- torso keep (ext ts_is_torso / ts_body / ts_tick) ---------------------------
        // A torso piece that should draw but is hidden only by the mode flag / camera bit
        // is set drawn again while a paired move / the execution camera runs.
        // t2r-no-torso-keep.txt = log only.

        uint64_t g_tsSid[40];
        int g_tsN = -1;
        unsigned g_tsLines, g_tsKept;

        int TorsoSid(uint64_t sid)
        {
            if (g_tsN < 0) {
                g_tsN = 0;
                for (int l = 0; l < engine::armor_rig::kRigN; l++)
                    for (int k = 0; k < engine::armor_rig::kBodyN; k++) {
                        const engine::armor_rig::BodyPair* b = engine::armor_rig::BodyAt(-1, l, k);
                        if (!b) continue;
                        const char* nm[2] = { b->orig, b->copy };
                        for (int q = 0; q < 2; q++) {
                            if (!nm[q] || !std::strstr(nm[q], "torso") || !(b->mask & 2)) continue;
                            const uint64_t s = SID(nm[q]);
                            int dup = 0;
                            for (int i = 0; i < g_tsN; i++) if (g_tsSid[i] == s) dup = 1;
                            if (!dup && g_tsN < 40) g_tsSid[g_tsN++] = s;
                        }
                    }
            }
            for (int i = 0; i < g_tsN; i++) if (g_tsSid[i] == sid) return 1;
            return 0;
        }

        void TorsoBody(int who, uintptr_t proc, int logNow, int keepOn)
        {
            if (!proc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), 0x1b8)) return;
            uint8_t* dc = *reinterpret_cast<uint8_t**>(proc + 0x1b0);
            if (!dc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(dc), 0x58)) return;
            const uint32_t n = *reinterpret_cast<uint32_t*>(dc + 0x14);
            uint8_t* a = *reinterpret_cast<uint8_t**>(dc + 8);
            if (!n || n > 256 || !a || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(a), static_cast<size_t>(n) * 0x390)) return;
            const uint32_t dflags = *reinterpret_cast<uint32_t*>(dc + 0x40);
            const int pending = *reinterpret_cast<int64_t*>(dc + 0x50) != -1;
            const int dcvis = dc[0x48] && dc[0x49] && dc[0x4a];
            char buf[900]; int bl = 0, ntorso = 0, notherHid = 0;
            for (uint32_t i = 0; i < n; i++) {
                uint8_t* in = a + static_cast<size_t>(i) * 0x390;
                const uint64_t sid = *reinterpret_cast<uint64_t*>(in + 0x28);
                const int torso = TorsoSid(sid);
                int nsub = in[0x383];
                const int mvis = (in[0x384] & in[0x386]) != 0;
                const int modeflag = (dflags & 4) ? (in[0x38a] & 1) : ((in[0x38a] >> 1) & 1);
                if (nsub > 19) nsub = 19;
                int fin = 0, cam = 0, got = 0;
                for (int j = 0; j < nsub; j++) {
                    uint8_t* so = *reinterpret_cast<uint8_t**>(in + static_cast<size_t>(j) * 0x30);
                    if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), 0x1b8)) continue;
                    got++;
                    if (so[0x1b0]) fin++;
                    if (so[0x1b4] & 0x10) cam++;
                }
                if (!torso) { if (got && !fin && mvis && dcvis) notherHid++; continue; }
                ntorso++;
                // a torso piece that should draw (script mask, dc+0x48-4a, no hide-one-frame)
                // but does not: only the mode flag / the camera bit can be the reason
                const int want = mvis && dcvis && !pending;
                const int hiddenByFlag = want && got && (!fin || cam) && (modeflag || cam);
                if (hiddenByFlag && keepOn) {
                    for (int j = 0; j < nsub; j++) {
                        uint8_t* so = *reinterpret_cast<uint8_t**>(in + static_cast<size_t>(j) * 0x30);
                        if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), 0x1b8)) continue;
                        so[0x1b0] = 1;
                        so[0x1b4] &= static_cast<uint8_t>(~0x10);
                    }
                    if (g_tsKept < 60) {
                        g_tsKept++;
                        TO1_LOG("torso: KEPT %s%d piece %016llx frame %llu - draw byte was 0 on %d/%d sub-meshes (camera bit %d, mode flag %d with dc+0x40 bit2 %d, script mask %02x/%02x, dc+48/49/4a %02x %02x %02x, hide-one-frame %d): set to drawn",
                            who < 0 ? "own" : "slot ", who < 0 ? 0 : who,
                            static_cast<unsigned long long>(sid), static_cast<unsigned long long>(engine::frame::Count()),
                            got - fin, got, cam, modeflag, (dflags >> 2) & 1, in[0x384], in[0x386], dc[0x48], dc[0x49], dc[0x4a], pending);
                    }
                }
                if (logNow && bl < static_cast<int>(sizeof buf) - 160)
                    bl += std::snprintf(buf + bl, sizeof buf - static_cast<size_t>(bl),
                        " | %016llx m384 %02x m385 %02x m386 %02x m387 %02x f38a %02x drawn %d/%d camhide %d%s",
                        static_cast<unsigned long long>(sid), in[0x384], in[0x385], in[0x386], in[0x387], in[0x38a], fin, got, cam,
                        (!fin && got) ? " HIDDEN" : "");
            }
            if (logNow && g_tsLines < 1500 && ntorso) {
                g_tsLines++;
                TO1_LOG("torso: %s%d frame %llu psync %d | dc+40 %08x (bit2 %d) dc+48/49/4a %02x %02x %02x dc+50 %s | %d torso piece(s), %d other piece(s) not drawn despite masks%s",
                    who < 0 ? "own" : "slot ", who < 0 ? 0 : who, static_cast<unsigned long long>(engine::frame::Count()),
                    net::anim::psync::Active(), dflags, (dflags >> 2) & 1, dc[0x48], dc[0x49], dc[0x4a], pending ? "PENDING" : "-1",
                    ntorso, notherHid, buf);
            }
        }

        void TorsoPass()
        {
            static int off = -1;
            static uint64_t nextLog;
            if (off < 0) off = engine::flag::Present("t2r-no-torso-keep.txt") ? 1 : 0;
            const uint64_t frame = engine::frame::Count();
            // the own-body edge signature line (the engine's near-camera answer has no owner
            // here, so it reads -1; the rest is the torso pieces' draw inputs)
            {
                static uint64_t tailUntil, sigPrev;
                static unsigned nown;
                if (tailUntil && frame > tailUntil + 240) tailUntil = 0;
                if (net::match::liveness::Live() && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()))
                    tailUntil = frame + 240;
                const int act = net::match::liveness::Live()
                    && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()
                        || net::match::downed::LocalDying() || frame < tailUntil);
                if (act && nown < 200) {
                    uintptr_t proc = engine::local_player::Ptr();
                    uint8_t* dc = proc && engine::ptr::Readable(proc, 0x1b8) ? *reinterpret_cast<uint8_t**>(proc + 0x1b0) : nullptr;
                    const uint32_t n = dc && engine::ptr::Readable(reinterpret_cast<uintptr_t>(dc), 0x58) ? *reinterpret_cast<uint32_t*>(dc + 0x14) : 0;
                    uint8_t* a = n && n <= 256 ? *reinterpret_cast<uint8_t**>(dc + 8) : nullptr;
                    if (a && engine::ptr::Readable(reinterpret_cast<uintptr_t>(a), static_cast<size_t>(n) * 0x390)) {
                        uint64_t sig = 1469598103934665603ULL;
                        int nt = 0, ndrawn = 0, ncam = 0;
                        for (uint32_t i = 0; i < n; i++) {
                            uint8_t* in = a + static_cast<size_t>(i) * 0x390;
                            if (!TorsoSid(*reinterpret_cast<uint64_t*>(in + 0x28))) continue;
                            int nsub = in[0x383] > 19 ? 19 : in[0x383], fin = 0, cam = 0, got = 0;
                            for (int j = 0; j < nsub; j++) {
                                uint8_t* so = *reinterpret_cast<uint8_t**>(in + static_cast<size_t>(j) * 0x30);
                                if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), 0x1b8)) continue;
                                got++;
                                if (so[0x1b0]) fin++;
                                if (so[0x1b4] & 0x10) cam++;
                            }
                            nt++; ndrawn += fin; ncam += cam;
                            sig = (sig ^ (static_cast<uint64_t>(in[0x384]) | static_cast<uint64_t>(in[0x386]) << 8
                                | static_cast<uint64_t>(fin) << 16 | static_cast<uint64_t>(cam) << 24
                                | static_cast<uint64_t>(got) << 32)) * 1099511628211ULL;
                        }
                        const uint32_t dfl = *reinterpret_cast<uint32_t*>(dc + 0x40);
                        const uint64_t dcv = static_cast<uint64_t>(dc[0x48])
                            | static_cast<uint64_t>(dc[0x49]) << 8 | static_cast<uint64_t>(dc[0x4a]) << 16;
                        // the engine near-camera answer has no owner here: its slot stays 0 (reads -1)
                        sig = (sig ^ (dcv | static_cast<uint64_t>(dfl & 3) << 32
                            | static_cast<uint64_t>(net::match::downed::IsDown()) << 40
                            | static_cast<uint64_t>(net::anim::psync::Active()) << 41)) * 1099511628211ULL;
                        if (nt && sig != sigPrev) {
                            sigPrev = sig; nown++;
                            float t[8] = {};
                            const int pw = engine::transform::ProcessWorld(proc, t);
                            TO1_LOG("torso own: frame %llu psync %d downed %d dying %d tail %d | engine near-camera answer -1 (no owner), dc+40 %08x dc+48/49/4a %02x %02x %02x | %d torso piece(s), %d sub-meshes drawn, %d camera-hidden | root y %.2f",
                                static_cast<unsigned long long>(frame), net::anim::psync::Active(),
                                net::match::downed::IsDown(), net::match::downed::LocalDying(), frame < tailUntil,
                                dfl, dc[0x48], dc[0x49], dc[0x4a], nt, ndrawn, ncam, pw ? static_cast<double>(t[1]) : -99.0);
                        }
                    }
                }
            }
            if (!net::match::liveness::Live() || !(net::anim::paired::Active() || net::anim::psync::Active())) return;
            const uint64_t now = GetTickCount64();
            const int logNow = now >= nextLog;
            if (logNow) nextLog = now + 250;
            for (int who = -1; who < 8; who++) {
                uintptr_t proc = who < 0 ? engine::local_player::Ptr() : NetPlayers::BySlot(who).Ptr();
                if (!proc) continue;
                TorsoBody(who, proc, logNow, !off);
            }
        }

        // ---- pose pop (ext vd_pop) -----------------------------------------------------
        // A body that was lying / the victim of a paired move and whose pelvis rises
        // above 0.8 m for 2 frames ("rise"), or a body that drops 0.5 m in one frame to
        // under 0.3 m ("collapse"). At most one per body per 60 frames, 300 per session.

        struct PopState { uint64_t h = 0; int lieN = 0, upN = 0; uint64_t lieFrame = 0, lastLog = 0; float prevPel = 0.0f, liePel = 0.0f; int prevOk = 0; };
        PopState g_pop[9];
        unsigned g_popLines;

        int IsVictim(int who)
        {
            if (!net::anim::paired::Active()) return 0;
            const net::anim::paired::State& ps = net::anim::paired::Get();
            if (who < 0) return ps.role == 2;
            return ps.vic == who;
        }

        int IsReviving(int who)
        {
            if (who < 0) return net::match::downed::BeingRevived() ? 1 : 0;
            return net::match::downed::ReviveProgress(static_cast<uint8_t>(who)) > 0.0f ? 1 : 0;
        }

        void PosePop(int who, const Body& n)
        {
            PopState& p = g_pop[who + 1];
            if (!n.valid || n.pelvisOverRoot < -50.0f || n.h != p.h) {
                p = PopState{};
                p.h = n.h;
                if (!n.valid || n.pelvisOverRoot < -50.0f) return;
            }
            const uint64_t frame = engine::frame::Count();
            const int down = (n.ctx & 16) != 0, dying = (n.ctx & 32) != 0, vic = IsVictim(who);
            const int hold = down || vic || dying;
            const float pel = n.pelvisOverRoot;
            const char* kind = nullptr;
            float from = 0.0f;
            if (hold && pel < 0.5f) {
                p.lieN++; p.upN = 0;
                if (p.lieN >= 3) { p.lieFrame = frame; p.liePel = pel; }
            } else if (pel > 0.8f) {
                if (hold && p.lieFrame && frame - p.lieFrame <= 120 && !IsReviving(who)) {
                    if (++p.upN >= 2) { kind = "rise"; from = p.liePel; }
                } else if (!hold) { p.lieFrame = 0; p.upN = 0; }
                p.lieN = 0;
            } else { p.lieN = 0; p.upN = 0; }
            if (!kind && p.prevOk && p.prevPel > 0.7f && pel < 0.3f && p.prevPel - pel >= 0.5f && !dying
                && (n.ctx & (1 | 2 | 4 | 8 | 16 | 64 | 128))) {
                kind = "collapse";
                from = p.prevPel;
            }
            p.prevPel = pel; p.prevOk = 1;
            if (!kind || g_popLines >= 300 || (p.lastLog && frame - p.lastLog < 60)) return;
            p.lastLog = frame; g_popLines++;
            TO1_LOG("pose pop (%s): %s%d frame %llu pelvis %.2f -> %.2f m while %s%s%s (ctx %02x, net downed state %d, lying %llu f ago, revive %d)",
                kind, who < 0 ? "own" : "slot ", who < 0 ? 0 : who,
                static_cast<unsigned long long>(frame), static_cast<double>(from), static_cast<double>(pel),
                down ? "downed" : "", dying ? " dying" : "", vic ? " paired-victim" : "",
                n.ctx, net::match::downed::LocalState(),
                p.lieFrame ? static_cast<unsigned long long>(frame - p.lieFrame) : 0ULL, IsReviving(who));
        }

        // ---- broken-helmet visor hide (ext vz_str_visor / vz_mat_is_visor / vz_body / vz_tick) --
        // When a producer marks a body's visor broken (SetVisorBroken), scan the helmet
        // draw's render-mesh entries for the visor material and zero its index count so
        // nothing is drawn; restore when whole again. Off by default: t2r-visor-hide.txt
        // next to the exe turns it on. Log "visor draw:".
        int g_visorBroken[9];

        int VisorStrIsVisor(const char* s)
        {
            if (!s) return 0;
            size_t n = 0;
            while (n < 160 && s[n] >= 0x20 && s[n] < 0x7f) n++;
            if (n < 5 || n >= 160) return 0;
            char t[161];
            for (size_t i = 0; i < n; i++)
                t[i] = static_cast<char>((s[i] >= 'A' && s[i] <= 'Z') ? static_cast<char>(s[i] + 32) : s[i]);
            t[n] = 0;
            return std::strstr(t, "visor") != nullptr ? 1 : 0;
        }

        int VisorMatIsVisor(uint8_t* mat, char* why, size_t wn)
        {
            if (!mat || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(mat), 0x200))
                return 0;
            for (int off = 0; off < 0x200; off += 8) {
                const uint64_t q = *reinterpret_cast<const uint64_t*>(mat + off);
                if (q < 0x10000 || q > 0x7fffffffffffull) continue;
                if (!engine::ptr::Readable(q, 168)) continue;
                if (VisorStrIsVisor(reinterpret_cast<const char*>(q))) {
                    std::snprintf(why, wn, "name at material+0x%x", off);
                    return 1;
                }
                const uint64_t q2 = *reinterpret_cast<const uint64_t*>(q);
                if (q2 >= 0x10000 && q2 <= 0x7fffffffffffull && engine::ptr::Readable(q2, 168)
                    && VisorStrIsVisor(reinterpret_cast<const char*>(q2))) {
                    std::snprintf(why, wn, "name at material+0x%x->0", off);
                    return 1;
                }
            }
            return 0;
        }

        void VisorBody(int who, uint64_t h, uint8_t* proc)
        {
            static uint8_t applied[9];
            static unsigned nlog;
            static uint64_t sidm = 0, sidf = 0;
            if (!sidm) { sidm = SID("slaver-male-helmet-02"); sidf = SID("slaver-fhelm1-rattler-helmet-02"); }
            const int idx = who < 0 ? 8 : who + 1;
            const int want = g_visorBroken[idx] != 0;
            if (!want && !applied[idx]) return;
            if (!proc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), 0x1b8)) return;
            uint8_t* dc = *reinterpret_cast<uint8_t**>(proc + 0x1b0);
            if (!dc || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(dc), 0x58)) return;
            const uint32_t n = *reinterpret_cast<uint32_t*>(dc + 0x14);
            uint8_t* a = *reinterpret_cast<uint8_t**>(dc + 8);
            if (!n || n > 256 || !a || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(a), static_cast<size_t>(n) * 0x390))
                return;
            const char* wl = who < 0 ? "own" : "slot ";
            const int wi = who < 0 ? 0 : who;
            int found = 0, nhid = 0, nback = 0, nbad = 0;
            char desc[240] = "";
            int dl = 0;
            for (uint32_t i = 0; i < n; i++) {
                uint8_t* in = a + static_cast<size_t>(i) * 0x390;
                const uint64_t sid = *reinterpret_cast<const uint64_t*>(in + 0x28);
                if (sid != sidm && sid != sidf) continue;
                int nsub = in[0x383];
                if (nsub < 1 || nsub > 8) continue;
                found = 1;
                int vis[8] = {0};
                const char* how[8] = {nullptr};
                for (int j = 0; j < nsub; j++) {
                    uint8_t* so = *reinterpret_cast<uint8_t**>(in + static_cast<size_t>(j) * 0x30);
                    if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), 0x1e8)) continue;
                    uint8_t* R = *reinterpret_cast<uint8_t**>(so + 0x1e0);
                    if (!R || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(R), 0x180)) continue;
                    const uint32_t ne = *reinterpret_cast<const uint32_t*>(R + 0x170) & 0x1ffff;
                    uint8_t* ent = *reinterpret_cast<uint8_t**>(R + 0x140);
                    if (ne < 1 || ne > 8 || !ent
                        || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ent), static_cast<size_t>(ne) * 0x200))
                        continue;
                    for (uint32_t k = 0; k < ne; k++) {
                        uint8_t* e = ent + static_cast<size_t>(k) * 0x200;
                        uint8_t* mat = *reinterpret_cast<uint8_t**>(e + 0x40);
                        char why[40] = "";
                        vis[k] = VisorMatIsVisor(mat, why, sizeof why);
                        how[k] = vis[k] ? why : nullptr;
                    }
                    int anyvis = 0;
                    for (uint32_t k = 0; k < ne; k++) anyvis |= vis[k];
                    if (!anyvis && ne == 2) {
                        const uint32_t c0 = *reinterpret_cast<const uint32_t*>(ent + 0xd8);
                        const uint32_t c1 = *reinterpret_cast<const uint32_t*>(ent + 0x200 + 0xd8);
                        uint8_t* m0 = *reinterpret_cast<uint8_t**>(ent + 0x40);
                        uint8_t* m1 = *reinterpret_cast<uint8_t**>(ent + 0x200 + 0x40);
                        if (m0 != m1 && c0 && c1) {
                            if (c1 * 2 <= c0) { vis[1] = 1; how[1] = "smaller of 2 draws"; }
                            else if (c0 * 2 <= c1) { vis[0] = 1; how[0] = "smaller of 2 draws"; }
                        }
                    }
                    if (dl < static_cast<int>(sizeof desc) - 60) {
                        dl += std::snprintf(desc + dl, sizeof desc - static_cast<size_t>(dl),
                            " [lod%d R=%p draws", j, static_cast<void*>(R));
                        for (uint32_t k = 0; k < ne; k++) {
                            const uint32_t cnt = *reinterpret_cast<const uint32_t*>(
                                ent + static_cast<size_t>(k) * 0x200 + 0xd8);
                            dl += std::snprintf(desc + dl, sizeof desc - static_cast<size_t>(dl),
                                " %u%s", cnt, vis[k] ? " VISOR" : "");
                        }
                        dl += std::snprintf(desc + dl, sizeof desc - static_cast<size_t>(dl), "]");
                    }
                    for (uint32_t k = 0; k < ne; k++) {
                        if (!vis[k]) continue;
                        uint32_t* cnt = reinterpret_cast<uint32_t*>(
                            ent + static_cast<size_t>(k) * 0x200 + 0xd8);
                        if (want) {
                            if (*cnt) { *cnt = 0; nhid++; }
                        } else if (applied[idx]) {
                            // restore path: nothing saved in this minimal port
                            nbad++;
                        }
                    }
                }
            }
            if (want && found && dl > 0 && nlog < 40) {
                nlog++;
                TO1_LOG("visor draw: %s%d helmet %s (render-mesh draws before):%s",
                    wl, wi, sidm ? "slaver-male-helmet-02 / slaver-fhelm1-rattler-helmet-02" : "?", desc);
            }
            if (want && found) {
                if (!applied[idx] && nlog < 40) {
                    nlog++;
                    TO1_LOG("visor draw: %s%d face shield draws -> index count 0 (%d zeroed now)",
                        wl, wi, nhid);
                }
                applied[idx] = 1;
            } else if (!want && applied[idx]) {
                applied[idx] = 0;
                if (nlog < 40) {
                    nlog++;
                    TO1_LOG("visor draw: %s%d face shield whole again", wl, wi);
                }
            }
        }

        void VisorTick()
        {
            static int off = -1;
            if (off < 0) { off = engine::flag::Present("t2r-visor-hide.txt") ? 0 : 1; }
            if (off || !net::match::liveness::Live()) return;
            int any = 0;
            for (int i = 0; i < 9; i++) any |= g_visorBroken[i];
            static int wasAny = 0;
            if (!any && !wasAny) return;
            wasAny = any;
            for (int who = -1; who < 8; who++) {
                uint64_t h = who < 0 ? SID("player") : NetPlayers::BySlot(who).npcSid;
                if (!h) continue;
                uint8_t* proc = reinterpret_cast<uint8_t*>(
                    engine::object::ProcessOf(static_cast<StringId64>(h)));
                VisorBody(who, h, proc);
            }
        }

    } // namespace

    void SetVisorBroken(int who, bool on) noexcept
    {
        const int idx = who < 0 ? 8 : who + 1;
        if (idx >= 0 && idx < 9) g_visorBroken[idx] = on ? 1 : 0;
    }

    void HideObjectForOneFrame(uint64_t h) noexcept
    {
        NoteHide(h, __builtin_return_address(0));
        DcValue args{};
        args.val[0] = h;
        const DcValue* rec = DcManager::Lookup(SID("hide-object-for-one-frame"));
        if (rec && rec->val[SCRIPT_FUNC_INDEX]) {
            using Fn = uint64_t(__fastcall*)(int, DcValue*, uint64_t);
            reinterpret_cast<Fn>(rec->val[SCRIPT_FUNC_INDEX])(1, &args, 0);
        }
    }

    bool HiddenByUs(uint64_t h, void** ra) noexcept
    {
        return HiddenByUsImpl(h, ra);
    }

    bool On() noexcept { return !Off(); }

    uint32_t CtxBits(int who) noexcept
    {
        uint32_t c = 0;
        if (net::anim::psync::Active()) c |= 1;        // bit 0: psync
        if (who < 0 ? net::match::downed::IsDown()
                   : (who < 8 && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDown)) c |= 16;  // bit 4: downed
        if (who < 0 ? net::match::downed::LocalDying()
                   : (who < 8 && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDying)) c |= 32;  // bit 5: dying
        if (net::anim::paired::Active()) c |= 128;     // bit 7: ctxdown hands / paired
        return c;
    }

    bool ReadBody(int who, Body* out) noexcept
    {
        if (!out || who < -1 || who >= 8) return false;
        Body b;
        b.h = who < 0 ? SID("player") : NetPlayers::BySlot(who).npcSid;
        if (!b.h) { *out = b; return false; }
        b.proc = engine::object::ProcessOf(static_cast<StringId64>(b.h));
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(b.h));
        b.pos[0] = t.Position.x; b.pos[1] = t.Position.y; b.pos[2] = t.Position.z;
        float pel[3];
        b.pelvisOverRoot = engine::joints::Position(b.h, "pelvis", pel) ? pel[1] - t.Position.y : -1.0f;
        // the draw control's visibility byte (ext vd_read: dc = proc+0x1b0, dc[0x48])
        uint8_t* dc = engine::object::DrawControl(static_cast<StringId64>(b.h));
        if (dc && engine::ptr::Readable(reinterpret_cast<uintptr_t>(dc), 0x50)) {
            b.dc48 = dc[0x48];
            b.meshVis = engine::object::MeshVisibleCount(dc, &b.meshN);
        }
        // the coat props (a separate process the body mesh table never saw)
        engine::armor_rig::CoatDiag(b.h, static_cast<uintptr_t>(b.proc), b.pos, &b.coatVis, &b.coatDist);
        b.coatFar = b.coatDist >= 0.0f ? (b.coatDist > 1.5f ? 1 : 0) : -1;
        // hidden by our hide-object-for-one-frame this/last frame
        b.hid = HiddenByUsImpl(b.h, &b.hideRA) ? 1 : 0;
        b.ctx = CtxBits(who);
        b.valid = std::isfinite(b.pos[0] + b.pos[1] + b.pos[2]) ? 1 : 0;
        *out = b;
        return b.valid != 0;
    }

    void Tick()
    {
        if (Off()) return;
        TorsoPass();   // its own rate limit / line cap, independent of the visdiag cap
        VisorTick();   // visor hide, gated on t2r-visor-hide.txt + SetVisorBroken
        if (!net::match::liveness::Live()) return;
        for (int who = -1; who < 8; ++who) {
            Body b;
            const bool ok = ReadBody(who, &b);
            Prev& p = g_prev[who + 1];
            if (!ok) { p = Prev{}; continue; }
            if (!p.valid) { p.h = b.h; std::memcpy(p.pos, b.pos, sizeof p.pos); p.pel = b.pelvisOverRoot; p.dc48 = b.dc48; p.meshVis = b.meshVis; p.meshN = b.meshN;
                            p.coatVis = b.coatVis; p.coatDist = b.coatDist; p.coatFar = b.coatFar;
                            p.hid = b.hid; p.hideRA = b.hideRA; p.valid = 1; continue; }
            const char* why = nullptr;
            if (b.h != p.h) why = "PROCESS CHANGED (the body was replaced)";
            else if (!std::isfinite(b.pos[0] + b.pos[1] + b.pos[2])) why = "ROOT NaN";
            else {
                const float dx = b.pos[0] - p.pos[0], dy = b.pos[1] - p.pos[1], dz = b.pos[2] - p.pos[2];
                if (std::sqrt(dx * dx + dy * dy + dz * dz) > 0.75f) why = "ROOT JUMPED";
                else if (b.pos[0] == 0.0f && b.pos[1] == 0.0f && b.pos[2] == 0.0f) why = "ROOT AT THE ORIGIN";
                else if (p.pel >= 0.0f && b.pelvisOverRoot >= 0.0f && std::fabs(b.pelvisOverRoot - p.pel) > 0.5f) why = "PELVIS COLLAPSED / EXPLODED";
                else if (p.dc48 >= 0 && b.dc48 >= 0 && b.dc48 != p.dc48) why = "DRAW CONTROL +0x48 CHANGED";
                else if (p.meshVis >= 0 && b.meshVis >= 0 && (b.meshVis != p.meshVis || b.meshN != p.meshN)) why = "MESH VISIBILITY CHANGED";
                else if (p.coatVis >= 0 && b.coatVis >= 0 && b.coatVis != p.coatVis) why = "COAT MESHES CHANGED";
                else if (p.coatFar >= 0 && b.coatFar >= 0 && b.coatFar != p.coatFar) why = b.coatFar ? "COAT-OFF-BODY" : "COAT-BACK-ON-BODY";
                else if (p.hid != b.hid) why = b.hid ? "HIDDEN BY US" : "UNHIDDEN BY US";
            }
            PosePop(who, b);
            if (why) LogChange(who, p, b, why);
            p.h = b.h; std::memcpy(p.pos, b.pos, sizeof p.pos); p.pel = b.pelvisOverRoot; p.dc48 = b.dc48; p.meshVis = b.meshVis; p.meshN = b.meshN;
            p.coatVis = b.coatVis; p.coatDist = b.coatDist; p.coatFar = b.coatFar;
            p.hid = b.hid; p.hideRA = b.hideRA;
        }
    }

    void Reset()
    {
        for (Prev& p : g_prev) p = Prev{};
        for (PopState& p : g_pop) p = PopState{};
        g_lines = 0;
        g_popLines = 0;
        g_tsLines = g_tsKept = 0;
        g_vdHideN = 0;
        std::memset(g_visorBroken, 0, sizeof g_visorBroken);
    }

} // namespace gameplay::visdiag
