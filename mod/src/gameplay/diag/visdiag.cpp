// visdiag.cpp - body-visibility diagnostics (port of tools/ext/visdiag.c):
// the change log, the pose pop and the public body API.
//
// The torso keep pass is visdiag-torso.cpp and the broken-helmet visor hide is
// visdiag-visor.cpp. Everything that reads the engine's draw-control /
// mesh-instance / render-mesh layout goes through the typed views in
// engine/process.hpp and engine/draw-control.*, so this file names fields
// instead of offsets.
//
// Log "visdiag:".

#include "gameplay/diag/visdiag.hpp"

#include "visdiag-internal.hpp"

#include "log.hpp"
#include "engine/core/math.hpp"
#include "engine/character/armor-rig.hpp"
#include "engine/types/body.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::visdiag {

    namespace {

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
        Prev g_prev[detail::kBodies];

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
            b.snap = engine::body::Read(detail::WhoHandle(who));
            if (!b.snap.handle)
                return b;
            engine::armor_rig::CoatDiag(b.snap.handle, b.snap.process, b.snap.world,
                &b.coatVis, &b.coatDist);
            b.coatFar = b.coatDist >= 0.0f ? (b.coatDist > 1.5f ? 1 : 0) : -1;
            b.hid = detail::HiddenByUsImpl(b.snap.handle, &b.hideRA) ? 1 : 0;
            b.ctx = CtxBits(who);
            return b;
        }

        void LogChange(int who, const Prev& p, const BodyState& b, const char* why)
        {
            if (g_lines >= kMaxLines) return;
            ++g_lines;
            char w[24];
            std::snprintf(w, sizeof w, "%s%d", detail::WhoLabel(who), detail::WhoNumber(who));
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

        // ---- pose pop (ext vd_pop) -----------------------------------------------------
        // A body that was lying / the victim of a paired move and whose pelvis rises
        // above 0.8 m for 2 frames ("rise"), or a body that drops 0.5 m in one frame to
        // under 0.3 m ("collapse"). At most one per body per 60 frames, 300 per session.

        struct PopState { uint64_t h = 0; int lieN = 0, upN = 0; uint64_t lieFrame = 0, lastLog = 0; float prevPel = 0.0f, liePel = 0.0f; int prevOk = 0; };
        PopState g_pop[detail::kBodies];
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
            PopState& p = g_pop[detail::BodyIndex(who)];
            const float pel = b.snap.pelvisOverRoot;
            if (!b.snap.valid || pel < -50.0f || b.snap.handle != p.h) {
                p = PopState{};
                p.h = b.snap.handle;
                if (!b.snap.valid || pel < -50.0f) return;
            }
            const uint64_t frame = engine::frame::Count();
            const int down = (b.ctx & kCtxDowned) != 0, dying = (b.ctx & kCtxDying) != 0, vic = IsVictim(who);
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
                && (b.ctx & kCtxCollapse)) {
                kind = "collapse";
                from = p.prevPel;
            }
            p.prevPel = pel; p.prevOk = 1;
            if (!kind || g_popLines >= 300 || (p.lastLog && frame - p.lastLog < 60)) return;
            p.lastLog = frame; g_popLines++;
            TO1_LOG("pose pop (%s): %s%d frame %llu pelvis %.2f -> %.2f m while %s%s%s (ctx %02x, net downed state %d, lying %llu f ago, revive %d)",
                kind, detail::WhoLabel(who), detail::WhoNumber(who),
                static_cast<unsigned long long>(frame), static_cast<double>(from), static_cast<double>(pel),
                down ? "downed" : "", dying ? " dying" : "", vic ? " paired-victim" : "",
                b.ctx, net::match::downed::LocalState(),
                p.lieFrame ? static_cast<unsigned long long>(frame - p.lieFrame) : 0ULL, IsReviving(who));
        }

    } // namespace

    namespace detail {

        uint64_t WhoHandle(int who)
        {
            return who < 0 ? SID("player") : NetPlayers::BySlot(who).npcSid;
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

    } // namespace detail

    void HideObjectForOneFrame(uint64_t h) noexcept
    {
        NoteHide(h, __builtin_return_address(0));
        DC::Call<"hide-object-for-one-frame">(h);
    }

    bool HiddenByUs(uint64_t h, void** ra) noexcept
    {
        return detail::HiddenByUsImpl(h, ra);
    }

    bool On() noexcept { return !Off(); }

    uint32_t CtxBits(int who) noexcept
    {
        uint32_t c = 0;
        if (net::anim::psync::Active()) c |= kCtxPsync;
        if (who < 0 ? net::match::downed::IsDown()
                   : (who < detail::kSlots && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDown)) c |= kCtxDowned;
        if (who < 0 ? net::match::downed::LocalDying()
                   : (who < detail::kSlots && net::match::downed::PeerState(static_cast<uint8_t>(who)) == net::match::downed::kStateDying)) c |= kCtxDying;
        if (net::anim::paired::Active()) c |= kCtxPaired;
        return c;
    }

    bool ReadBody(int who, Body* out) noexcept
    {
        if (!out || who < -1 || who >= detail::kSlots) return false;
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
        detail::TorsoPass();   // its own rate limit / line cap, independent of the visdiag cap
        detail::VisorTick();   // visor hide, gated on t2r-visor-hide.txt + SetVisorBroken
        if (!net::match::liveness::Live()) return;
        for (int who = -1; who < detail::kSlots; ++who) {
            const BodyState b = ReadBodyState(who);
            Prev& p = g_prev[detail::BodyIndex(who)];
            if (!b.snap.valid) { p = Prev{}; continue; }
            if (!p.valid) { Store(p, b); continue; }
            const char* why = nullptr;
            if (b.snap.handle != p.h) why = "PROCESS CHANGED (the body was replaced)";
            else if (b.snap.process != p.proc) why = "PROCESS RE-INSTANCED";
            else {
                if (::engine::math::Distance(b.snap.world, p.pos) > 0.75f) why = "ROOT JUMPED";
                else if (b.snap.world[0] == 0.0f && b.snap.world[1] == 0.0f && b.snap.world[2] == 0.0f) why = "ROOT AT THE ORIGIN";
                else if (p.pel >= 0.0f && b.snap.pelvisOverRoot >= 0.0f && ::engine::math::Abs(b.snap.pelvisOverRoot - p.pel) > 0.5f) why = "PELVIS COLLAPSED / EXPLODED";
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
        g_vdHideN = 0;
        detail::ResetTorso();
        detail::ResetVisor();
    }

} // namespace gameplay::visdiag
