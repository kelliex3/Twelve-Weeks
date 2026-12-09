// visdiag.cpp - body-visibility diagnostics (port of tools/ext/visdiag.c:
// change log, pose pop, torso keep, broken-helmet visor hide).
//
// Everything that reads the engine's draw-control / mesh-instance / render-mesh
// layout goes through the typed views in engine/process.hpp and
// engine/draw-control.*, so this file names fields instead of offsets.
//
// Log "visdiag:".

#include "visdiag.hpp"

#include "log.hpp"
#include "engine/character/armor-rig.hpp"
#include "engine/types/body.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/core/flag.hpp"
#include "engine/core/frame.hpp"
#include "engine/script/local-player.hpp"
#include "engine/script/object.hpp"
#include "engine/core/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/script/transform.hpp"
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

        using engine::types::DrawControl;
        using engine::types::DrawEntry;
        using engine::types::MeshInstance;
        using engine::types::RenderMesh;
        using engine::types::SubMesh;

        // Bodies: slots 0..7 then us at kUs (the ext's T2R_MAX_PEERS then T2R_US).
        constexpr int kSlots = 8;
        constexpr int kUs = kSlots;
        constexpr int kBodies = kSlots + 1;

        int BodyIndex(int who) { return who < 0 ? kUs : who; }
        const char* WhoLabel(int who) { return who < 0 ? "own" : "slot "; }
        int WhoNumber(int who) { return who < 0 ? 0 : who; }
        uint64_t WhoHandle(int who)
        {
            return who < 0 ? SID("player") : NetPlayers::BySlot(who).npcSid;
        }

        constexpr uint64_t kFnvOffset = 1469598103934665603ULL;
        constexpr uint64_t kFnvPrime = 1099511628211ULL;

        constexpr unsigned kMaxLines = 4000;
        unsigned g_lines = 0;

        bool Off()
        {
            static int v = -1;
            if (v < 0) v = engine::flag::Present("t2r-no-visdiag.txt") ? 1 : 0;
            return v != 0;
        }

        // ---- hidden-by-us (ext vd_note_hide / vd_hidden_by_us) --------------------------
        // Records hide-object-for-one-frame calls our own code makes on a handle,
        // so the torso keeper can skip pieces we hid ourselves and the change log
        // can say "hidden by us".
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
            for (int i = 0; i < 32; ++i) {
                if (g_vdHide[i].h == h && g_vdHide[i].frame && g_vdHide[i].frame + 1 >= frame) {
                    if (ra) *ra = g_vdHide[i].ra;
                    return true;
                }
            }
            return false;
        }

        // ---- one body's diagnostic state ------------------------------------------------
        struct BodyState {
            engine::body::Snapshot snap;
            int coatVis = -1;
            float coatDist = -1.0f;
            int coatFar = -1;
            int hid = 0;
            void* hideRA = nullptr;
            uint32_t ctx = 0;
        };

        struct Prev {
            uint64_t h = 0;
            uint64_t proc = 0;
            float pos[3] = {};
            float pel = 0.0f;
            int dc48 = -1;
            int meshVis = -1, meshN = 0;
            int coatVis = -1;
            float coatDist = -1.0f;
            int coatFar = -1;
            int hid = 0;
            void* hideRA = nullptr;
            int valid = 0;
        };
        Prev g_prev[kBodies];

        void Store(Prev& p, const BodyState& b) noexcept
        {
            p.h = b.snap.handle;
            p.proc = b.snap.process;
            std::memcpy(p.pos, b.snap.world, sizeof p.pos);
            p.pel = b.snap.pelvisOverRoot;
            p.dc48 = b.snap.drawControlByte;
            p.meshVis = b.snap.visibleMeshes;
            p.meshN = b.snap.meshCount;
            p.coatVis = b.coatVis;
            p.coatDist = b.coatDist;
            p.coatFar = b.coatFar;
            p.hid = b.hid;
            p.hideRA = b.hideRA;
            p.valid = 1;
        }

        // One body's full diagnostic read: the shared engine snapshot plus the
        // visdiag-only coat, hidden-by-us and paired-move context.
        BodyState ReadBodyState(int who) noexcept
        {
            BodyState b;
            b.snap = engine::body::Read(WhoHandle(who));
            if (!b.snap.handle)
                return b;
            engine::armor_rig::CoatDiag(b.snap.handle, b.snap.process, b.snap.world,
                &b.coatVis, &b.coatDist);
            b.coatFar = b.coatDist >= 0.0f ? (b.coatDist > 1.5f ? 1 : 0) : -1;
            b.hid = HiddenByUsImpl(b.snap.handle, &b.hideRA) ? 1 : 0;
            b.ctx = CtxBits(who);
            return b;
        }

        void LogChange(int who, const Prev& p, const BodyState& b, const char* why)
        {
            if (g_lines >= kMaxLines) return;
            ++g_lines;
            char w[24];
            std::snprintf(w, sizeof w, "%s%d", WhoLabel(who), WhoNumber(who));
            TO1_LOG("visdiag: %s frame %llu [%s ]: meshes %d/%d -> %d/%d, dc+48 %02x -> %02x, proc %llx -> %llx, pos %.2f %.2f %.2f (was %.2f %.2f %.2f), pelvis %.2f -> %.2f m | ctx %02x",
                w, static_cast<unsigned long long>(engine::frame::Count()), why,
                p.meshVis, p.meshN, b.snap.visibleMeshes, b.snap.meshCount,
                p.dc48 & 0xff, b.snap.drawControlByte & 0xff,
                static_cast<unsigned long long>(p.proc), static_cast<unsigned long long>(b.snap.process),
                static_cast<double>(b.snap.world[0]), static_cast<double>(b.snap.world[1]),
                static_cast<double>(b.snap.world[2]),
                static_cast<double>(p.pos[0]), static_cast<double>(p.pos[1]),
                static_cast<double>(p.pos[2]),
                static_cast<double>(p.pel), static_cast<double>(b.snap.pelvisOverRoot), b.ctx);
            TO1_LOG("visdiag: %s coat: visible meshes %d -> %d, coat prop %.2f m -> %.2f m from the body",
                w, p.coatVis, b.coatVis, static_cast<double>(p.coatDist), static_cast<double>(b.coatDist));
            if (b.hid)
                TO1_LOG("visdiag: %s hidden by us (calling address %p)", w, b.hideRA);
        }

        // ---- torso keep (ext ts_is_torso / ts_body / ts_tick) ---------------------------
        // A torso piece that should draw but is hidden only by the mode flag /
        // camera bit is set drawn again while a paired move / execution camera runs.
        // t2r-no-torso-keep.txt = log only.

        uint64_t g_tsSid[40];
        int g_tsN = -1;
        unsigned g_tsLines, g_tsKept;

        int TorsoSid(uint64_t sid)
        {
            if (g_tsN < 0) {
                g_tsN = 0;
                for (int l = 0; l < engine::armor_rig::kRigN; ++l)
                    for (int k = 0; k < engine::armor_rig::kBodyN; ++k) {
                        const engine::armor_rig::BodyPair* b = engine::armor_rig::BodyAt(-1, l, k);
                        if (!b) continue;
                        const char* nm[2] = { b->orig, b->copy };
                        for (int q = 0; q < 2; ++q) {
                            if (!nm[q] || !std::strstr(nm[q], "torso") || !(b->mask & 2)) continue;
                            const uint64_t s = SID(nm[q]);
                            int dup = 0;
                            for (int i = 0; i < g_tsN; ++i)
                                if (g_tsSid[i] == s) dup = 1;
                            if (!dup && g_tsN < 40) g_tsSid[g_tsN++] = s;
                        }
                    }
            }
            for (int i = 0; i < g_tsN; ++i)
                if (g_tsSid[i] == sid) return 1;
            return 0;
        }

        void TorsoBody(int who, uint64_t handle, uintptr_t proc, int logNow, int keepOn)
        {
            const auto view = engine::draw_control::Open(proc);
            if (!view) return;
            const DrawControl& dc = *view.dc;
            char buf[900];
            int bl = 0, ntorso = 0, notherHid = 0;
            for (uint32_t i = 0; i < view.count; ++i) {
                const MeshInstance& in = view.instances[i];
                const int torso = TorsoSid(in.sid);
                const int mvis = in.ScriptVisible() ? 1 : 0;
                const int modeflag = in.ModeHidden(dc.ModeFlagBit2()) ? 1 : 0;
                SubMesh* slots[engine::draw_control::kMaxSubMeshes] = {};
                const int nsub = engine::draw_control::SubMeshSlots(
                    in, slots, engine::draw_control::kMaxSubMeshes);
                int fin = 0, cam = 0, got = 0;
                for (int j = 0; j < nsub; ++j) {
                    SubMesh* so = slots[j];
                    if (!so) continue;
                    ++got;
                    if (so->IsDrawn()) ++fin;
                    if (so->CameraHidden()) ++cam;
                }
                if (!torso) {
                    if (got && !fin && mvis && dc.Visible()) ++notherHid;
                    continue;
                }
                ++ntorso;
                // a torso piece that should draw (script mask, dc+0x48-4a, no
                // hide-one-frame) but does not: only the mode flag / camera bit can be why
                const int want = mvis && dc.Visible() && !dc.HidePending();
                const int hiddenByFlag = want && got && (!fin || cam) && (modeflag || cam);
                if (hiddenByFlag && keepOn && !HiddenByUsImpl(handle, nullptr)) {
                    for (int j = 0; j < nsub; ++j) {
                        SubMesh* so = slots[j];
                        if (!so) continue;
                        so->SetDrawn(true);
                        so->ClearCameraHidden();
                    }
                    if (g_tsKept < 60) {
                        ++g_tsKept;
                        TO1_LOG("torso: KEPT %s%d piece %016llx frame %llu - draw byte was 0 on %d/%d sub-meshes (camera bit %d, mode flag %d with dc+0x40 bit2 %d, script mask %02x/%02x, dc+48/49/4a %02x %02x %02x, hide-one-frame %d): set to drawn",
                            WhoLabel(who), WhoNumber(who), static_cast<unsigned long long>(in.sid),
                            static_cast<unsigned long long>(engine::frame::Count()),
                            got - fin, got, cam, modeflag, (dc.drawFlags >> 2) & 1,
                            in.scriptVisible0, in.scriptVisible2, dc.visible0, dc.visible1, dc.visible2,
                            dc.HidePending() ? 1 : 0);
                    }
                }
                if (logNow && bl < static_cast<int>(sizeof buf) - 160)
                    bl += std::snprintf(buf + bl, sizeof buf - static_cast<size_t>(bl),
                        " | %016llx m384 %02x m385 %02x m386 %02x m387 %02x f38a %02x drawn %d/%d camhide %d%s",
                        static_cast<unsigned long long>(in.sid), in.scriptVisible0, in.scriptVisible1,
                        in.scriptVisible2, in.scriptVisible3, in.modeHideFlags, fin, got, cam,
                        (!fin && got) ? " HIDDEN" : "");
            }
            if (logNow && g_tsLines < 1500 && ntorso) {
                ++g_tsLines;
                TO1_LOG("torso: %s%d frame %llu psync %d | dc+40 %08x (bit2 %d) dc+48/49/4a %02x %02x %02x dc+50 %s | %d torso piece(s), %d other piece(s) not drawn despite masks%s",
                    WhoLabel(who), WhoNumber(who), static_cast<unsigned long long>(engine::frame::Count()),
                    net::anim::psync::Active() ? 1 : 0, dc.drawFlags, (dc.drawFlags >> 2) & 1,
                    dc.visible0, dc.visible1, dc.visible2, dc.HidePending() ? "PENDING" : "-1",
                    ntorso, notherHid, buf);
            }
        }

        void TorsoPass()
        {
            static int off = -1;
            static uint64_t nextLog;
            if (off < 0) off = engine::flag::Present("t2r-no-torso-keep.txt") ? 1 : 0;
            const uint64_t frame = engine::frame::Count();
            // the own-body edge signature line (the engine's near-camera answer has
            // no owner here, so it reads -1; the rest is the torso pieces' draw inputs)
            {
                static uint64_t tailUntil = 0, sigPrev = 0;
                static unsigned nown;
                if (tailUntil && frame > tailUntil + 240) tailUntil = 0;
                if (net::match::liveness::Live() && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()))
                    tailUntil = frame + 240;
                const int act = net::match::liveness::Live()
                    && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()
                        || net::match::downed::LocalDying() || frame < tailUntil);
                if (act && nown < 200) {
                    const uintptr_t proc = engine::local_player::Ptr();
                    const auto view = engine::draw_control::Open(proc);
                    if (view) {
                        const DrawControl& dc = *view.dc;
                        uint64_t sig = kFnvOffset;
                        int nt = 0, ndrawn = 0, ncam = 0;
                        for (uint32_t i = 0; i < view.count; ++i) {
                            const MeshInstance& in = view.instances[i];
                            if (!TorsoSid(in.sid)) continue;
                            SubMesh* slots[engine::draw_control::kMaxSubMeshes] = {};
                            const int nsub = engine::draw_control::SubMeshSlots(
                                in, slots, engine::draw_control::kMaxSubMeshes);
                            int fin = 0, cam = 0, got = 0;
                            for (int j = 0; j < nsub; ++j) {
                                SubMesh* so = slots[j];
                                if (!so) continue;
                                ++got;
                                if (so->IsDrawn()) ++fin;
                                if (so->CameraHidden()) ++cam;
                            }
                            ++nt; ndrawn += fin; ncam += cam;
                            sig = (sig ^ (static_cast<uint64_t>(in.scriptVisible0)
                                | static_cast<uint64_t>(in.scriptVisible2) << 8
                                | static_cast<uint64_t>(fin) << 16
                                | static_cast<uint64_t>(cam) << 24
                                | static_cast<uint64_t>(got) << 32)) * kFnvPrime;
                        }
                        const uint64_t dcv = static_cast<uint64_t>(dc.visible0)
                            | static_cast<uint64_t>(dc.visible1) << 8
                            | static_cast<uint64_t>(dc.visible2) << 16;
                        // the engine near-camera answer has no owner here: its slot stays 0 (reads -1)
                        sig = (sig ^ (dcv | static_cast<uint64_t>(dc.drawFlags & 3) << 32
                            | static_cast<uint64_t>(net::match::downed::IsDown()) << 40
                            | static_cast<uint64_t>(net::anim::psync::Active()) << 41)) * kFnvPrime;
                        if (nt && sig != sigPrev) {
                            sigPrev = sig; ++nown;
                            float t[8] = {};
                            const bool pw = engine::transform::ProcessWorld(proc, t);
                            TO1_LOG("torso own: frame %llu psync %d downed %d dying %d tail %d | engine near-camera answer -1 (no owner), dc+40 %08x dc+48/49/4a %02x %02x %02x | %d torso piece(s), %d sub-meshes drawn, %d camera-hidden | root y %.2f",
                                static_cast<unsigned long long>(frame), net::anim::psync::Active() ? 1 : 0,
                                net::match::downed::IsDown() ? 1 : 0, net::match::downed::LocalDying() ? 1 : 0,
                                frame < tailUntil ? 1 : 0, dc.drawFlags, dc.visible0, dc.visible1, dc.visible2,
                                nt, ndrawn, ncam, pw ? static_cast<double>(t[1]) : -99.0);
                        }
                    }
                }
            }
            if (!net::match::liveness::Live() || !(net::anim::paired::Active() || net::anim::psync::Active()))
                return;
            const uint64_t now = GetTickCount64();
            const int logNow = now >= nextLog;
            if (logNow) nextLog = now + 250;
            for (int who = -1; who < kSlots; ++who) {
                const uintptr_t proc = who < 0 ? engine::local_player::Ptr() : NetPlayers::BySlot(who).Ptr();
                if (!proc) continue;
                TorsoBody(who, WhoHandle(who), proc, logNow, !off);
            }
        }

        // ---- pose pop (ext vd_pop) -----------------------------------------------------
        // A body that was lying / the victim of a paired move and whose pelvis rises
        // above 0.8 m for 2 frames ("rise"), or a body that drops 0.5 m in one frame to
        // under 0.3 m ("collapse"). At most one per body per 60 frames, 300 per session.

        struct PopState { uint64_t h = 0; int lieN = 0, upN = 0; uint64_t lieFrame = 0, lastLog = 0; float prevPel = 0.0f, liePel = 0.0f; int prevOk = 0; };
        PopState g_pop[kBodies];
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

        void PosePop(int who, const BodyState& b)
        {
            PopState& p = g_pop[BodyIndex(who)];
            const float pel = b.snap.pelvisOverRoot;
            if (!b.snap.valid || pel < -50.0f || b.snap.handle != p.h) {
                p = PopState{};
                p.h = b.snap.handle;
                if (!b.snap.valid || pel < -50.0f) return;
            }
            const uint64_t frame = engine::frame::Count();
            const int down = (b.ctx & 16) != 0, dying = (b.ctx & 32) != 0, vic = IsVictim(who);
            const int hold = down || vic || dying;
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
                && (b.ctx & (1 | 2 | 4 | 8 | 16 | 64 | 128))) {
                kind = "collapse";
                from = p.prevPel;
            }
            p.prevPel = pel; p.prevOk = 1;
            if (!kind || g_popLines >= 300 || (p.lastLog && frame - p.lastLog < 60)) return;
            p.lastLog = frame; g_popLines++;
            TO1_LOG("pose pop (%s): %s%d frame %llu pelvis %.2f -> %.2f m while %s%s%s (ctx %02x, net downed state %d, lying %llu f ago, revive %d)",
                kind, WhoLabel(who), WhoNumber(who),
                static_cast<unsigned long long>(frame), static_cast<double>(from), static_cast<double>(pel),
                down ? "downed" : "", dying ? " dying" : "", vic ? " paired-victim" : "",
                b.ctx, net::match::downed::LocalState(),
                p.lieFrame ? static_cast<unsigned long long>(frame - p.lieFrame) : 0ULL, IsReviving(who));
        }

        // ---- broken-helmet visor hide (ext vz_* ) --------------------------------------
        // When a producer marks a body's visor broken (SetVisorBroken), scan the helmet
        // draw's render-mesh entries for the visor material and zero its index count so
        // nothing is drawn; restore when whole again. Off by default:
        // t2r-visor-hide.txt next to the exe turns it on. Log "visor draw:".
        int g_visorBroken[kBodies];
        bool g_visorApplied[kBodies];
        uint64_t g_sidm = 0, g_sidf = 0;
        unsigned g_visorLines = 0;

        struct VisorSaved { DrawEntry* entry = nullptr; void* material = nullptr; uint32_t original = 0; };
        VisorSaved g_visorSaved[kBodies][24];

        struct VisorClass { DrawEntry* entry = nullptr; void* material = nullptr; int visor = 0; char why[40] = {}; };
        VisorClass g_visorClass[48];
        int g_visorClassN = 0;

        int VisorStr(const char* s)
        {
            if (!s) return 0;
            size_t n = 0;
            while (n < 160 && s[n] >= 0x20 && s[n] < 0x7f) ++n;
            if (n < 5 || n >= 160) return 0;
            char t[161];
            for (size_t i = 0; i < n; ++i)
                t[i] = static_cast<char>((s[i] >= 'A' && s[i] <= 'Z') ? static_cast<char>(s[i] + 32) : s[i]);
            t[n] = 0;
            return std::strstr(t, "visor") != nullptr ? 1 : 0;
        }

        int VisorMat(const void* matRaw, char* why, size_t wn)
        {
            const auto* mat = static_cast<const uint8_t*>(matRaw);
            if (!mat || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(mat), 0x200))
                return 0;
            for (int off = 0; off < 0x200; off += 8) {
                const uint64_t q = *reinterpret_cast<const uint64_t*>(mat + off);
                if (q < 0x10000 || q > 0x7fffffffffffull) continue;
                if (!engine::ptr::Readable(q, 168)) continue;
                if (VisorStr(reinterpret_cast<const char*>(q))) {
                    std::snprintf(why, wn, "name at material+0x%x", off);
                    return 1;
                }
                const uint64_t q2 = *reinterpret_cast<const uint64_t*>(q);
                if (q2 >= 0x10000 && q2 <= 0x7fffffffffffull && engine::ptr::Readable(q2, 168)
                    && VisorStr(reinterpret_cast<const char*>(q2))) {
                    std::snprintf(why, wn, "name at material+0x%x->0", off);
                    return 1;
                }
            }
            return 0;
        }

        void VisorBody(int who, uint8_t* proc)
        {
            if (!g_sidm) { g_sidm = SID("slaver-male-helmet-02"); g_sidf = SID("slaver-fhelm1-rattler-helmet-02"); }
            const int idx = BodyIndex(who);
            const int want = g_visorBroken[idx] != 0;
            if (!want && !g_visorApplied[idx]) return;
            const auto view = engine::draw_control::Open(reinterpret_cast<uintptr_t>(proc));
            if (!view) return;
            const char* wl = WhoLabel(who);
            const int wi = WhoNumber(who);
            int found = 0, nhid = 0, nback = 0, nbad = 0;
            for (uint32_t i = 0; i < view.count; ++i) {
                const MeshInstance& in = view.instances[i];
                if (in.sid != g_sidm && in.sid != g_sidf) continue;
                const int nsub = in.subMeshCount;
                if (nsub < 1 || nsub > 8) continue;
                char desc[240] = "";
                int dl = 0;
                for (int j = 0; j < nsub; ++j) {
                    SubMesh* so = in.subMeshes[j];
                    if (!so || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(so), sizeof(SubMesh))) continue;
                    RenderMesh* R = so->renderMesh;
                    if (!R || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(R), sizeof(RenderMesh))) continue;
                    const int ne = R->EntryCount();
                    if (ne < 1 || ne > 8) continue;
                    if (!R->entries || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(R->entries),
                            static_cast<size_t>(ne) * sizeof(DrawEntry))) continue;
                    found = 1;
                    int vis[8] = {};
                    const char* how[8] = {};
                    for (int k = 0; k < ne; ++k) {
                        DrawEntry* e = R->Entry(k);
                        void* mat = reinterpret_cast<void*>(e->material);
                        int hit = -1;
                        for (int c = 0; c < g_visorClassN; ++c)
                            if (g_visorClass[c].entry == e && g_visorClass[c].material == mat) { hit = c; break; }
                        if (hit < 0) {
                            const int c = g_visorClassN < 48 ? g_visorClassN++
                                : static_cast<int>((reinterpret_cast<uintptr_t>(e) >> 9) % 48);
                            g_visorClass[c].entry = e;
                            g_visorClass[c].material = mat;
                            g_visorClass[c].why[0] = 0;
                            g_visorClass[c].visor = VisorMat(mat, g_visorClass[c].why, sizeof g_visorClass[c].why);
                            hit = c;
                        }
                        vis[k] = g_visorClass[hit].visor;
                        how[k] = g_visorClass[hit].why;
                    }
                    int anyvis = 0;
                    for (int k = 0; k < ne; ++k) anyvis |= vis[k];
                    if (!anyvis && ne == 2) {   // no name found: the clearly smaller draw of two different materials
                        uint32_t c0 = R->Entry(0)->IndexCount();
                        uint32_t c1 = R->Entry(1)->IndexCount();
                        void* m0 = reinterpret_cast<void*>(R->Entry(0)->material);
                        void* m1 = reinterpret_cast<void*>(R->Entry(1)->material);
                        // a draw we zeroed earlier reads 0: use its saved count
                        for (int s = 0; s < 24; ++s) {
                            if (g_visorSaved[idx][s].entry == R->Entry(0)) c0 = g_visorSaved[idx][s].original;
                            if (g_visorSaved[idx][s].entry == R->Entry(1)) c1 = g_visorSaved[idx][s].original;
                        }
                        if (m0 != m1 && c0 && c1) {
                            if (c1 * 2 <= c0) { vis[1] = 1; how[1] = "smaller of 2 draws"; }
                            else if (c0 * 2 <= c1) { vis[0] = 1; how[0] = "smaller of 2 draws"; }
                        }
                    }
                    for (int k = 0; k < ne; ++k) {
                        DrawEntry* e = R->Entry(k);
                        int s = -1, fr = -1;
                        for (int q = 0; q < 24; ++q) {
                            if (g_visorSaved[idx][q].entry == e) { s = q; break; }
                            if (fr < 0 && !g_visorSaved[idx][q].entry) fr = q;
                        }
                        if (dl < static_cast<int>(sizeof desc) - 60)
                            dl += std::snprintf(desc + dl, sizeof desc - static_cast<size_t>(dl),
                                " [lod%d R=%p draw%d %s idx %u%s%s]", j, static_cast<void*>(R), k,
                                vis[k] ? "VISOR" : "shell", e->IndexCount(), vis[k] ? " by " : "",
                                vis[k] ? how[k] : "");
                        if (!vis[k]) continue;
                        if (want) {
                            if (s < 0) {
                                if (fr < 0 || e->IndexCount() == 0) { ++nbad; continue; }
                                s = fr;
                                g_visorSaved[idx][s].entry = e;
                                g_visorSaved[idx][s].material = e->material;
                                g_visorSaved[idx][s].original = e->IndexCount();
                            }
                            if (e->IndexCount()) { e->SetIndexCount(0); ++nhid; }
                        } else if (s >= 0) {
                            if (g_visorSaved[idx][s].material == e->material && e->IndexCount() == 0) {
                                e->SetIndexCount(g_visorSaved[idx][s].original);
                                ++nback;
                            }
                            g_visorSaved[idx][s].entry = nullptr;
                        }
                    }
                }
                if (want && !g_visorApplied[idx] && g_visorLines < 40) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d helmet %s (nsub %d LOD objects, render-mesh draws before):%s",
                        wl, wi, in.sid == g_sidm ? "slaver-male-helmet-02" : "slaver-fhelm1-rattler-helmet-02",
                        nsub, desc);
                }
            }
            if (want && found) {
                if (!g_visorApplied[idx] && g_visorLines < 40) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d face shield draws -> index count 0 (%d zeroed now, %d unusable)",
                        wl, wi, nhid, nbad);
                }
                g_visorApplied[idx] = true;
            } else if (!want && g_visorApplied[idx]) {
                g_visorApplied[idx] = false;
                for (int q = 0; q < 24; ++q) g_visorSaved[idx][q].entry = nullptr;
                if (g_visorLines < 40) {
                    ++g_visorLines;
                    TO1_LOG("visor draw: %s%d face shield whole again - %d draws restored", wl, wi, nback);
                }
            }
        }

        void VisorTick()
        {
            static int off = -1;
            if (off < 0) off = engine::flag::Present("t2r-visor-hide.txt") ? 0 : 1;
            if (off || !net::match::liveness::Live()) return;
            int any = 0;
            for (int i = 0; i < kBodies; ++i) any |= g_visorBroken[i];
            static int wasAny = 0;
            if (!any && !wasAny) return;
            wasAny = any;
            for (int who = -1; who < kSlots; ++who) {
                const uint64_t h = WhoHandle(who);
                if (!h) continue;
                uint8_t* proc = reinterpret_cast<uint8_t*>(
                    engine::object::ProcessOf(static_cast<StringId64>(h)));
                VisorBody(who, proc);
            }
        }

    } // namespace

    void SetVisorBroken(int who, bool on) noexcept
    {
        if (who < -1 || who >= kSlots) return;
        g_visorBroken[BodyIndex(who)] = on ? 1 : 0;
    }

    void HideObjectForOneFrame(uint64_t h) noexcept
    {
        NoteHide(h, __builtin_return_address(0));
        DC::Call<"hide-object-for-one-frame">(h);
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
                   : (who < kSlots && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDown)) c |= 16;  // bit 4: downed
        if (who < 0 ? net::match::downed::LocalDying()
                   : (who < kSlots && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDying)) c |= 32;  // bit 5: dying
        if (net::anim::paired::Active()) c |= 128;     // bit 7: ctxdown hands / paired
        return c;
    }

    bool ReadBody(int who, Body* out) noexcept
    {
        if (!out || who < -1 || who >= kSlots) return false;
        const BodyState b = ReadBodyState(who);
        Body r;
        r.h = b.snap.handle;
        r.proc = b.snap.process;
        std::memcpy(r.pos, b.snap.world, sizeof r.pos);
        r.pelvisOverRoot = b.snap.pelvisOverRoot;
        r.dc48 = b.snap.drawControlByte;
        r.meshVis = b.snap.visibleMeshes;
        r.meshN = b.snap.meshCount;
        r.coatVis = b.coatVis;
        r.coatDist = b.coatDist;
        r.coatFar = b.coatFar;
        r.hid = b.hid;
        r.hideRA = b.hideRA;
        r.ctx = b.ctx;
        r.valid = b.snap.valid ? 1 : 0;
        *out = r;
        return r.valid != 0;
    }

    void Tick()
    {
        if (Off()) return;
        TorsoPass();   // its own rate limit / line cap, independent of the visdiag cap
        VisorTick();   // visor hide, gated on t2r-visor-hide.txt + SetVisorBroken
        if (!net::match::liveness::Live()) return;
        for (int who = -1; who < kSlots; ++who) {
            const BodyState b = ReadBodyState(who);
            Prev& p = g_prev[BodyIndex(who)];
            if (!b.snap.valid) { p = Prev{}; continue; }
            if (!p.valid) { Store(p, b); continue; }
            const char* why = nullptr;
            if (b.snap.handle != p.h) why = "PROCESS CHANGED (the body was replaced)";
            else if (b.snap.process != p.proc) why = "PROCESS RE-INSTANCED";
            else {
                const float dx = b.snap.world[0] - p.pos[0], dy = b.snap.world[1] - p.pos[1],
                            dz = b.snap.world[2] - p.pos[2];
                if (std::sqrt(dx * dx + dy * dy + dz * dz) > 0.75f) why = "ROOT JUMPED";
                else if (b.snap.world[0] == 0.0f && b.snap.world[1] == 0.0f && b.snap.world[2] == 0.0f) why = "ROOT AT THE ORIGIN";
                else if (p.pel >= 0.0f && b.snap.pelvisOverRoot >= 0.0f && std::fabs(b.snap.pelvisOverRoot - p.pel) > 0.5f) why = "PELVIS COLLAPSED / EXPLODED";
                else if (p.dc48 >= 0 && b.snap.drawControlByte >= 0 && b.snap.drawControlByte != p.dc48) why = "DRAW CONTROL +0x48 CHANGED";
                else if (p.meshVis >= 0 && b.snap.visibleMeshes >= 0 && (b.snap.visibleMeshes != p.meshVis || b.snap.meshCount != p.meshN)) why = "MESH VISIBILITY CHANGED";
                else if (p.coatVis >= 0 && b.coatVis >= 0 && b.coatVis != p.coatVis) why = "COAT MESHES CHANGED";
                else if (p.coatFar >= 0 && b.coatFar >= 0 && b.coatFar != p.coatFar) why = b.coatFar ? "COAT-OFF-BODY" : "COAT-BACK-ON-BODY";
                else if (p.hid != b.hid) why = b.hid ? "HIDDEN BY US" : "UNHIDDEN BY US";
            }
            PosePop(who, b);
            if (why) LogChange(who, p, b, why);
            Store(p, b);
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
        g_visorLines = 0;
        g_visorClassN = 0;
        std::memset(g_visorBroken, 0, sizeof g_visorBroken);
        std::memset(g_visorApplied, 0, sizeof g_visorApplied);
        std::memset(g_visorSaved, 0, sizeof g_visorSaved);
        std::memset(g_visorClass, 0, sizeof g_visorClass);
        g_tsN = -1;
    }

} // namespace gameplay::visdiag
