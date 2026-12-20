// visdiag-torso.cpp - the torso keep pass (port of the ts_* half of
// tools/ext/visdiag.c).
//
// A torso piece that should draw but is hidden only by the mode flag /
// camera bit is set drawn again while a paired move / execution camera runs.
// t2r-no-torso-keep.txt = log only. Log "torso:".

#include "visdiag-internal.hpp"

#include "log.hpp"
#include "engine/character/armor-rig.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/transform.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "sid/sid.hpp"

#include <cstdio>
#include <cstring>

namespace gameplay::visdiag {

    namespace {

        using engine::types::DrawControl;
        using engine::types::MeshInstance;
        using engine::types::SubMesh;

        // Caps and cadence (ext ts_*):
        constexpr int      kTorsoMax      = 40;    // distinct torso sids
        constexpr int      kKeptLogMax    = 60;    // "KEPT" lines
        constexpr int      kDetailLogMax  = 1500;  // per-piece detail lines
        constexpr unsigned kOwnLinesMax   = 200;   // own-body signature lines
        constexpr uint64_t kTailFrames    = 240;   // keep logging ~4 s (60 fps) after the last special move
        constexpr uint64_t kLogEveryMs    = 250;   // detail-line cadence

        // The composed-body presence bit the ext requires before a pair name
        // is used (armor_rig::BodyPair::mask, filled by the compose owner).
        constexpr int kPairPresent = 2;

        // ---- own-body signature ------------------------------------------------
        // FNV-1a over the torso draw inputs (ext ts_tick). The packing is the
        // ext's signature layout, not an engine structure:
        //   per LOD entry  byte 0 scriptVisible0, byte 1 scriptVisible2,
        //                  byte 2 drawn sub-meshes, byte 3 camera-hidden,
        //                  byte 4 sub-meshes seen
        //   per control    bytes 0..2 dc+0x48/49/4a, byte 3 drawFlags & 3,
        //                  bits 40 / 41 downed / psync
        // It only has to change when an input changes; the exact value is not
        // compared against anything but itself.
        constexpr unsigned kSigByte        = 8;    // bits per packed byte
        constexpr unsigned kSigFlagsShift  = 32;   // drawFlags & kSigDrawFlags
        constexpr unsigned kSigDownedShift = 40;
        constexpr unsigned kSigPsyncShift  = 41;
        constexpr uint64_t kSigDrawFlags   = 3;    // the low draw flags folded in


        uint64_t g_tsSid[kTorsoMax];
        int g_tsN = -1;
        unsigned g_tsLines, g_tsKept;

        // The draw state of the first `nsub` LOD slots: how many are present
        // (*seen), drawn (*drawn) and camera-hidden (*camHidden).
        void CountSlots(SubMesh* const slots[], int nsub, int& drawn, int& camHidden, int& seen)
        {
            drawn = camHidden = seen = 0;
            for (int j = 0; j < nsub; ++j) {
                SubMesh* so = slots[j];
                if (!so) continue;
                ++seen;
                if (so->IsDrawn()) ++drawn;
                if (so->CameraHidden()) ++camHidden;
            }
        }

        int TorsoSid(uint64_t sid)
        {
            if (g_tsN < 0) {
                g_tsN = 0;
                for (int l = 0; l < engine::armor_rig::kRigN; ++l)
                    for (int k = 0; k < engine::armor_rig::kBodyN; ++k) {
                        const engine::armor_rig::BodyPair* b = engine::armor_rig::BodyAt(-1, l, k);
                        if (!b) continue;
                        for (const char* nm : { b->orig, b->copy }) {
                            if (!nm || !std::strstr(nm, "torso") || !(b->mask & kPairPresent)) continue;
                            const uint64_t s = SID(nm);
                            int dup = 0;
                            for (int i = 0; i < g_tsN; ++i)
                                if (g_tsSid[i] == s) dup = 1;
                            if (!dup && g_tsN < kTorsoMax) g_tsSid[g_tsN++] = s;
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
                CountSlots(slots, nsub, fin, cam, got);
                if (!torso) {
                    if (got && !fin && mvis && dc.Visible()) ++notherHid;
                    continue;
                }
                ++ntorso;
                // a torso piece that should draw (script mask, dc+0x48-4a, no
                // hide-one-frame) but does not: only the mode flag / camera bit can be why
                const int want = mvis && dc.Visible() && !dc.HidePending();
                const int hiddenByFlag = want && got && (!fin || cam) && (modeflag || cam);
                if (hiddenByFlag && keepOn && !detail::HiddenByUsImpl(handle, nullptr)) {
                    for (int j = 0; j < got; ++j) {   // slots[0..got) are the examined LODs
                        SubMesh* so = slots[j];
                        if (!so) continue;
                        so->SetDrawn(true);
                        so->ClearCameraHidden();
                    }
                    if (g_tsKept < kKeptLogMax) {
                        ++g_tsKept;
                        TO1_LOG("torso: KEPT %s%d piece %016llx frame %llu - draw byte was 0 on %d/%d sub-meshes (camera bit %d, mode flag %d with dc+0x40 bit2 %d, script mask %02x/%02x, dc+48/49/4a %02x %02x %02x, hide-one-frame %d): set to drawn",
                            detail::WhoLabel(who), detail::WhoNumber(who), static_cast<unsigned long long>(in.sid),
                            static_cast<unsigned long long>(engine::frame::Count()),
                            got - fin, got, cam, modeflag, dc.ModeFlagBit2() ? 1 : 0,
                            in.scriptVisible0, in.scriptVisible2, dc.visible0, dc.visible1, dc.visible2,
                            dc.HidePending() ? 1 : 0);
                    }
                }
                if (logNow && bl < static_cast<int>(sizeof buf) - 160)
                    bl += std::snprintf(buf + bl, sizeof buf - static_cast<size_t>(bl),
                        " | %016llx m384 %02x m385 %02x m386 %02x m387 %02x f38a %02x drawn %d/%d camhide %d%s",
                        static_cast<unsigned long long>(in.sid), in.scriptVisible0, in.scriptVisible1,
                        in.scriptVisible2, in.scriptVisible3, in.modeHideFlags.raw, fin, got, cam,
                        (!fin && got) ? " HIDDEN" : "");
            }
            if (logNow && g_tsLines < kDetailLogMax && ntorso) {
                ++g_tsLines;
                TO1_LOG("torso: %s%d frame %llu psync %d | dc+40 %08x (bit2 %d) dc+48/49/4a %02x %02x %02x dc+50 %s | %d torso piece(s), %d other piece(s) not drawn despite masks%s",
                    detail::WhoLabel(who), detail::WhoNumber(who), static_cast<unsigned long long>(engine::frame::Count()),
                    net::anim::psync::Active() ? 1 : 0, dc.drawFlags.raw, dc.ModeFlagBit2() ? 1 : 0,
                    dc.visible0, dc.visible1, dc.visible2, dc.HidePending() ? "PENDING" : "-1",
                    ntorso, notherHid, buf);
            }
        }

    } // namespace

    namespace detail {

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
                if (tailUntil && frame > tailUntil + kTailFrames) tailUntil = 0;
                if (net::match::liveness::Live() && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()))
                    tailUntil = frame + kTailFrames;
                const int act = net::match::liveness::Live()
                    && (net::anim::paired::Active() || net::anim::psync::Active() || net::match::downed::IsDown()
                        || net::match::downed::LocalDying() || frame < tailUntil);
                if (act && nown < kOwnLinesMax) {
                    const uintptr_t proc = engine::local_player::Ptr();
                    const auto view = engine::draw_control::Open(proc);
                    if (view) {
                        const DrawControl& dc = *view.dc;
                        uint64_t sig = kFnvOffset64;
                        int nt = 0, ndrawn = 0, ncam = 0;
                        for (uint32_t i = 0; i < view.count; ++i) {
                            const MeshInstance& in = view.instances[i];
                            if (!TorsoSid(in.sid)) continue;
                            SubMesh* slots[engine::draw_control::kMaxSubMeshes] = {};
                            const int nsub = engine::draw_control::SubMeshSlots(
                                in, slots, engine::draw_control::kMaxSubMeshes);
                            int fin = 0, cam = 0, got = 0;
                            CountSlots(slots, nsub, fin, cam, got);
                            ++nt; ndrawn += fin; ncam += cam;
                            sig = Fnv1aStep(sig, static_cast<uint64_t>(in.scriptVisible0)
                                | static_cast<uint64_t>(in.scriptVisible2) << kSigByte
                                | static_cast<uint64_t>(fin) << (2 * kSigByte)
                                | static_cast<uint64_t>(cam) << (3 * kSigByte)
                                | static_cast<uint64_t>(got) << (4 * kSigByte));
                        }
                        const uint64_t dcv = static_cast<uint64_t>(dc.visible0)
                            | static_cast<uint64_t>(dc.visible1) << kSigByte
                            | static_cast<uint64_t>(dc.visible2) << (2 * kSigByte);
                        // the engine near-camera answer has no owner here: its slot stays 0 (reads -1)
                        sig = Fnv1aStep(sig, dcv
                            | static_cast<uint64_t>(dc.drawFlags.raw & kSigDrawFlags) << kSigFlagsShift
                            | static_cast<uint64_t>(net::match::downed::IsDown()) << kSigDownedShift
                            | static_cast<uint64_t>(net::anim::psync::Active()) << kSigPsyncShift);
                        if (nt && sig != sigPrev) {
                            sigPrev = sig; ++nown;
                            float t[8] = {};
                            const bool pw = engine::transform::ProcessWorld(proc, t);
                            TO1_LOG("torso own: frame %llu psync %d downed %d dying %d tail %d | engine near-camera answer -1 (no owner), dc+40 %08x dc+48/49/4a %02x %02x %02x | %d torso piece(s), %d sub-meshes drawn, %d camera-hidden | root y %.2f",
                                static_cast<unsigned long long>(frame), net::anim::psync::Active() ? 1 : 0,
                                net::match::downed::IsDown() ? 1 : 0, net::match::downed::LocalDying() ? 1 : 0,
                                frame < tailUntil ? 1 : 0, dc.drawFlags.raw, dc.visible0, dc.visible1, dc.visible2,
                                nt, ndrawn, ncam, pw ? static_cast<double>(t[1]) : -99.0);
                        }
                    }
                }
            }
            if (!net::match::liveness::Live() || !(net::anim::paired::Active() || net::anim::psync::Active()))
                return;
            const uint64_t now = engine::frame::Ms();
            const int logNow = now >= nextLog;
            if (logNow) nextLog = now + kLogEveryMs;
            for (int who = -1; who < kSlots; ++who) {
                const uintptr_t proc = who < 0 ? engine::local_player::Ptr() : NetPlayers::BySlot(who).Ptr();
                if (!proc) continue;
                TorsoBody(who, WhoHandle(who), proc, logNow, !off);
            }
        }

        void ResetTorso()
        {
            g_tsLines = g_tsKept = 0;
            g_tsN = -1;
        }

    } // namespace detail

} // namespace gameplay::visdiag
