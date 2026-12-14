// melee-duel-contact-seams.cpp - the native engine / paired / psync seams of
// the duel contact (the small wrappers melee-duel-contact.cpp calls).
//
// Part of the melee_duel_contact port (tools/ext/melee_duel_contact.c); the
// public surface is melee-duel-contact.hpp.

#include "melee-duel-contact-internal.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/memory/memory.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-beat.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/net-player.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "net/online/net-session.hpp"
#include "gameplay/melee/meleeenv.hpp"
#include "engine/core/time/perf.hpp"
#include "gameplay/melee/ctxdown.hpp"
#include "gameplay/melee/motion.hpp"
#include "gameplay/melee/melee-duel-pin.hpp"
#include "net/game/net-hooks.hpp"
#include "net/game/net-engine.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-duel-sptl.hpp"

#include <bit>
#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_contact {

    uint64_t NowMs() {
        const double m = engine::frame::NowMs();
        return m > 0.0 ? (uint64_t) m : 0ull;
    }
    

    float Smooth(float u) noexcept {
    if (u <= 0.0f) return 0.0f;
        if (u >= 1.0f) return 1.0f;
        return u * u * (3.0f - 2.0f * u);
    }

    // ---- native seams ---------------------------------------------------------------
    bool GxJointPos(uint64_t ent,
    const char * joint, float * out3) {
    if (!ent || !joint || !out3) return false;
        // Resolve the joint locator on the entity and read its world position.
        const uint64_t loc = LOCATOR::GET_JOINT_LOCATOR(static_cast<StringId64>(ent), SID(joint));
        if (!loc) return false;
        const Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(loc);
        if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(pos.z)) return false;
        out3[0] = pos.x;
        out3[1] = pos.y;
        out3[2] = pos.z;
        return true;
    } // native joint seam
    uint64_t SIDPlayer() {
    return SID("player");
    }
    bool MduOn() {
    return gameplay::melee_duel::Active();
    }
    bool MduMove(uint64_t move) {
    return gameplay::melee_duel::IsMduMove(move);
    } // mdu_move
    uint64_t MduVicMelee(int slot) {
    if (slot < 0 || slot >= kMaxNetPlayers) return 0;
        return NetPlayers::BySlot(slot).puppetWeapon;
    } // mdu_vic_melee
    uint64_t PuppetHandle(uint32_t slot) {
    if (slot >= kMaxNetPlayers) return 0;
        return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
    } // puppet_handle
    uint64_t PsyncPuppet(int slot) {
    if (slot < 0 || slot >= kMaxNetPlayers) return 0;
        const auto& ps = net::anim::paired::Get();
        if (ps.role == 1) return ps.entVic;   // attacker -> victim puppet
        if (ps.role == 2) return ps.entAtt;   // victim -> attacker puppet
        return 0;
    } // psync_puppet
    uint64_t PsyncLoc(uint64_t ent, float * buf) {
    if (!ent || !buf) return 0;
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!std::isfinite(t.Position.x)) return 0;
        buf[0] = t.Position.x; buf[1] = t.Position.y; buf[2] = t.Position.z; buf[3] = 1.0f;
        buf[4] = t.Rotation.x; buf[5] = t.Rotation.y; buf[6] = t.Rotation.z; buf[7] = t.Rotation.w;
        return 1;
    } // psync_loc
    bool PlayerLocator(float * buf) {
    if (!buf) return false;
        const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        if (!std::isfinite(t.Position.x)) return false;
        buf[0] = t.Position.x; buf[1] = t.Position.y; buf[2] = t.Position.z; buf[3] = 1.0f;
        buf[4] = t.Rotation.x; buf[5] = t.Rotation.y; buf[6] = t.Rotation.z; buf[7] = t.Rotation.w;
        return true;
    } // player_locator
    bool PsLocOk(const float * l8) {
    if (!l8) return false;
        for (int i = 0; i < 8; ++i) if (i != 3 && !std::isfinite(l8[i])) return false;
        const float n = l8[4]*l8[4] + l8[5]*l8[5] + l8[6]*l8[6] + l8[7]*l8[7];
        return n > 0.25f && n < 4.0f && std::fabs(l8[0]) < 1e5f && std::fabs(l8[1]) < 1e5f && std::fabs(l8[2]) < 1e5f;
    } // ps_loc_ok
    // the clip NAME of a wire SID, from the tables that carry both (duel swings + ctxdown halves)
    const char * ClipNameOf(uint64_t sid) {
    if (!sid) return nullptr;
        for (int r = 0; r < gameplay::melee_duel::RowCount(); ++r) {
        const char * n = gameplay::melee_duel::RowSwingName(r);
            if (n && SID(n) == sid) return n;
        }
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
        const auto & p = gameplay::ctxdown::At(i);
            for (int s = 0; s < p.nseg; ++s) {
            if (p.seg[s].att && SID(p.seg[s].att) == sid) return p.seg[s].att;
                if (p.seg[s].vic && SID(p.seg[s].vic) == sid) return p.seg[s].vic;
            }
        }
        return nullptr;
    }
    uint64_t PsyncMs() {
    return NowMs();
    } // psync_ms
    uint64_t PsyncDur(uint64_t ent, uint64_t clipSid) {
    if (!ent || !clipSid) return 0;
        const char * n = ClipNameOf(clipSid);
        if (!n) return 0;
        return static_cast<uint64_t>(engine::anim::Len(static_cast<StringId64>(ent), n) * 1000.0f);
    } // psync_dur
    uint64_t PsyncOffset(uint64_t ent, uint64_t clipSid, float * buf) {
    if (!ent || !clipSid || !buf) return 0;
        float out8[8];
        if (!engine::anim::PsyncOffset(ent, clipSid, out8)) return 0;
        std::memcpy(buf, out8, sizeof out8);
        return 1;
    } // psync_offset
    uint64_t PsyncPhase(uint64_t ent, uint64_t clipSid) {
    if (!ent || !clipSid) return ~0ULL;
        // the move clock phase of the running pair half (ext psync_phase)
        const auto & ps = net::anim::paired::Get();
        if (!ps.role || !net::anim::psync::Active()) return ~0ULL;
        if (ent != ps.entAtt && ent != ps.entVic) return ~0ULL;
        const float dur = ent == ps.entAtt ? ps.attDur : ps.vicDur;
        if (!(dur > 0.0f) || !(ps.t0Ms > 0.0)) return ~0ULL;
        const float t = static_cast<float>((net::anim::paired::Ms() - ps.t0Ms) / 1000.0);
        const float ph = t / dur;
        const uint32_t bits = std::bit_cast<uint32_t>(ph < 0.0f ? 0.0f : ph > 1.0f ? 1.0f : ph);
        return bits;
    } // psync_phase -> -1
    uint64_t MdgClipLen(uint64_t clipSid) {
    if (!clipSid) return 0;
        const char * n = ClipNameOf(clipSid);
        return n ? static_cast<uint64_t>(engine::anim::Len(SID("player"), n) * 1000.0f) : 0;
    } // mdg_clip_len
    uint64_t MhrAnimate(uint64_t ent, uint64_t clipSid, float phase, float blend) {
    if (!ent || !clipSid) return ~0ULL;
        return engine::anim::AnimateFromSid(static_cast<StringId64>(ent), static_cast<StringId64>(clipSid), blend, phase);
    } // mhr_animate
    void MoWrite(uint64_t ent,
    const float * buf, int src) {
    if (!ent || !buf) return;
        // Build the bound-frame locator, then write it through the ONE Motion funnel
        // (gameplay::motion owns every melee body write).
        Vector3 pos{buf[0], buf[1], buf[2]};
        Quaternion rot{buf[4], buf[5], buf[6], buf[7]};
        const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(pos, rot);
        gameplay::motion::MoWrite(ent, reinterpret_cast<const void *>(bf), "duel.mct_warp", src);
    } // mo_write MO_SRC("duel.mct_warp")
    void DtlSpeed(uint64_t ent, uint64_t clipSid, float speed) {
    if (!ent || !clipSid) return;
        // Set animation speed via DC::Call.
        DC::Call<"set-animation-speed">(ent, clipSid, static_cast<uint64_t>(speed * 1000.0f), 0ull, 0ull, 0ull);
    } // dtl_speed
    // ext ray_blocked(job): 1 blocked, 0 clear, -1 unknown. The native ray answer
    // (engine::raycast::RayT) is the hit fraction; -1 = no result yet, -2 = no job.
    int RayBlocked(uint64_t job)
    {
        if (!job)
            return -1;
        const float t = engine::raycast::RayT(job);
        if (t == -1.0f || t == -2.0f)
            return -1;   // unknown: the caller keeps waiting
        return t >= 0.0f && t < 0.9f ? 1 : 0;
    }
    uint64_t WorldRayKickM(const float a[3],
    const float b[3], uint64_t ignore, uint32_t mask) {
    return engine::raycast::KickWorldRay(Vector3 {
        a[0], a[1], a[2]
        }, Vector3 {
        b[0], b[1], b[2]
        }, mask, ignore);
    }
    uint64_t Fnv64Rt(const char* s) noexcept
    {
        uint64_t h = kFnvOffset64;
        for (; s && *s; ++s)
            h = Fnv1aStep(h, static_cast<unsigned char>(*s));
        return h;
    }
    bool MdgIsBlow(uint64_t weapon) {
    // A melee weapon is a "blow" if it's a non-zero weapon id.
        return weapon != 0;
    }
    bool MdgIsThrown(uint64_t) {
    return false;
    } // mhs_is_blow/mdg_is_thrown
    bool MdgOwnClipOn() {
    return gameplay::melee_dodge::MdgOwnClipOn();
    }
    bool MdgIframes(uint64_t now) {
    return gameplay::melee_dodge::Iframes(now);
    }
    bool BqHitForced(uint32_t slot) {
    // Check if the beat queue has a forced hit for this slot.
        return gameplay::melee_beat::HitForced(slot);
    } // bq_hit_forced
    void MdgSendRes() {
    // Send MSG_DODGE_RES (0x98) to indicate a dodged/missed blow.
        const uint8_t body[1] = { 0 };
        net::session::SendEventRaw(static_cast<uint8_t>(0x98), body, sizeof body, 0xff);
    } // MSG_DODGE_RES miss
    // psync / paired accessors
    int PsyncKind() {
    return net::anim::paired::Get().kind;
    }
    int PsyncRole() {
    return net::anim::paired::Get().role;
    }
    int PsyncNseg() {
    // the running pair's ctxdown row segment count
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i)
        if (SID(gameplay::ctxdown::At(i).name) == net::anim::paired::Get().move) return gameplay::ctxdown::At(i).nseg;
        return 1;
    }
    uint64_t PsyncMove() {
    return net::anim::paired::Get().move;
    }
    uint64_t PsyncEntAtt() {
    return net::anim::paired::Get().entAtt;
    }
    uint64_t PsyncEntVic() {
    return net::anim::paired::Get().entVic;
    }
    uint64_t PsyncAttSid() {
    return net::anim::paired::Get().entAtt;
    }
    uint64_t PsyncVicSid() {
    return net::anim::paired::Get().entVic;
    }
    uint32_t PsyncUid() {
    return net::anim::paired::Get().uid;
    }
    float PsyncVlag() {
    // the receiver's start advance (one-way), seconds: ext g_ps.vlag
        return net::anim::psync::Role() == 2 ? static_cast<float>(net::anim::psync::SkipFrames()) / 60.0f : 0.0f;
    } // g_ps.vlag
    // ext paired.c psync_play: each half's offset from its spot at the START phase (m / deg)
    bool HalfOffsets(int k, float * od, float * oy) {
    const auto & ps = net::anim::paired::Get();
        if (!ps.move || !net::anim::psync::Active()) return false;
        const float * ap = net::anim::psync::Ap();
        if (!ap) return false;
        int row = -1;
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) if (SID(gameplay::ctxdown::At(i).name) == ps.move) { row = i; break; }
        if (row < 0 || gameplay::ctxdown::At(row).nseg <= 0) return false;
        const char * sid = k ? gameplay::ctxdown::At(row).seg[0].vic : gameplay::ctxdown::At(row).seg[0].att;
        const float dur = k ? ps.vicDur : ps.attDur;
        const uint64_t ent = k ? ps.entVic : ps.entAtt;
        if (!ent) return false;
        float ph = dur > 0.0f ? std::fmax(0.0f, static_cast<float>(net::anim::psync::SkipFrames()) / 60.0f / dur) : 0.0f;
        if (ph > 0.95f) ph = 0.95f;
        float c8[8];
        if (!engine::anim::PsyncExpected(ent, SID(sid), ph, c8)) return false;
        float a8[8], w[8];
        engine::anim::ApToLoc8(ap, a8);
        engine::anim::PsCompose(a8, c8, w);
        const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
        if (!std::isfinite(w[0]) || !std::isfinite(t.Position.x)) return false;
        const float s8[8] = { t.Position.x, t.Position.y, t.Position.z, 1.0f,
                            t.Rotation.x, t.Rotation.y, t.Rotation.z, t.Rotation.w };
        *od = std::sqrt((w[0] - s8[0]) * (w[0] - s8[0]) + (w[2] - s8[2]) * (w[2] - s8[2]));
        *oy = std::fabs(engine::anim::WrapDeg(engine::anim::YawDeg(w) - engine::anim::YawDeg(s8)));
        return true;
    }
    float PsyncOffD(int k) { float d = 0.0f, y = 0.0f; return HalfOffsets(k, &d, &y) ? d : -1.0f; } // g_ps_off_d
    float PsyncOffY(int k) { float d = 0.0f, y = 0.0f; return HalfOffsets(k, &d, &y) ? y : 0.0f; }  // g_ps_off_y
    float PsyncBlend() {
    // ext g_ps_blend: at least PS_BLEND (0.3 s), grown by the halves' offsets at SP's
        // measured pull rates (attacker 4.15 m/s / 210 deg/s, victim 1.5 m/s / 180 deg/s).
        float pull = 0.3f;
        for (int k = 0; k < 2; ++k) {
        const float od = PsyncOffD(k), oy = PsyncOffY(k);
            if (od < 0.0f) continue;
            const float need = k ? std::fmax(od / 1.5f, oy / 180.0f) : std::fmax(od / 4.15f, oy / 210.0f);
            if (need > pull) pull = need;
        }
        return pull;
    } // g_ps_blend
    float HitConfirmMs() noexcept { return g_vlagMs; }
    float HitConfirmRate() noexcept { return g_hsRate; }
    float PsyncHsRate() {
    // ext g_ps.hs_rate: armed by the pair START's hit-confirm wait (HitstopArm).
        return g_hsRate;
    } // g_ps.hs_rate
    int PsyncDc() {
    // is the running pair a dodge counter (a "dc-*" kind-3/4/5 row)?
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
        const auto& p = gameplay::ctxdown::At(i);
            if (SID(p.name) == net::anim::paired::Get().move) return (p.kind == 3 || p.kind == 4 || p.kind == 5) && std::strncmp(p.name, "dc-", 3) == 0;
        }
        return false;
    } // ps_dc()
    // ctxdown seams
    int CdPairLoaded(int i) {
    if (i < 0 || i >= gameplay::ctxdown::Count()) return 0;
        const auto& p = gameplay::ctxdown::At(i);
        // A row is loaded if both halves' clips have a readable duration.
        for (int s = 0; s < p.nseg && s < gameplay::ctxdown::kMaxSeg; ++s) {
        if (engine::anim::Len(SID(p.seg[s].att), "") <= 0.0f) return 0;
            if (engine::anim::Len(SID(p.seg[s].vic), "") <= 0.0f) return 0;
        }
        return 1;
    }
    int CdPairOfMove(uint64_t move) {
    for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
        if (SID(gameplay::ctxdown::At(i).name) == move) return i;
        }
        return -1;
    } // cd_pair_loaded/cd_pair_of_move
    int CdLocalMove(uint64_t move) {
    // ext cd_local_move: the duel / finisher / pin / counter rows fit locally (the
        // victim's own ap), not on the sender's frame.
        int p = -1;
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) if (SID(gameplay::ctxdown::At(i).name) == move) { p = i; break; }
        const char * n = p >= 0 ? gameplay::ctxdown::At(p).name : "";
        if (std::strstr(n, "wall") || std::strstr(n, "cover")) return 0;
        if (std::strncmp(n, "mf-", 3) == 0 && !engine::flag::Present("t2r-fin-local-fit.txt")) return 0;
        return std::strncmp(n, "md-", 3) == 0 || std::strncmp(n, "mf-", 3) == 0 ||
             std::strncmp(n, "mp-", 3) == 0 || std::strncmp(n, "dc-", 3) == 0;
    } // cd_local_move
    const char * CdPairsName(int i) {
    if (i < 0 || i >= gameplay::ctxdown::Count()) return "?";
        return gameplay::ctxdown::At(i).name;
    }
    const char * CdAtt0(int i) {
    if (i < 0 || i >= gameplay::ctxdown::Count()) return "";
        return gameplay::ctxdown::At(i).seg[0].att;
    }
    const char * CdVic0(int i) {
    if (i < 0 || i >= gameplay::ctxdown::Count()) return "";
        return gameplay::ctxdown::At(i).seg[0].vic;
    } // CD_PAIRS
    int CdOffsetAt(uint64_t ent, const char * clip, float p0, float * out8) {
    return gameplay::ctxdown::OffsetAt(ent, clip, p0, out8) ? 1 : 0;
    } // cd_offset_at
    int MpnHintCd(int row1) {
    return gameplay::melee_duel_pin::HintCd(row1);
    } // mpn_hint_cd
    // duel seams
    int MduSlot() {
    return gameplay::melee_duel::State().slot;
    }
    bool MduSwingOn() {
    return gameplay::melee_duel::State().swOn;
    }
    uint64_t MduSwT0() {
    return gameplay::melee_duel::State().swT0;
    }
    bool MduOnFlag() {
    return gameplay::melee_duel::State().on;
    }
    uint64_t MduPressMs() {
    return gameplay::melee_dodge::PressMs();
    } // g_mdg.press_ms
    bool MdgIframesNow(uint64_t now) {
    return gameplay::melee_dodge::Iframes(now);
    }
    // weapon
    bool MeleeClassOf(uint64_t w) {
    // native melee table (bloodbuild-core): true when w is a melee weapon.
        namespace bb = net::match::bloodbuild::core;
        if (!w || w == ~0ULL) return false;
        return bb::MeleeClassOf(w) != bb::kNotMelee || bb::MeleeClassOf(bb::BaseWeapon(w)) != bb::kNotMelee;
    }
    uint64_t BaseWeapon(uint64_t w) {
    return net::match::bloodbuild::core::BaseWeapon(w);
    }
    uint64_t MduClipKOfRow(int row) noexcept {
    // ext mdu_clip_k: the clip-time scale for rows whose SP switch time lies before
        // the clip's hit window (the profile's clip time is scaled by clip-ms / tc-ms).
        if (row < 0) return 1000;
        const int tc = gameplay::melee_duel::RowTcMs(row), hw0 = gameplay::melee_duel::RowHw0(row);
        if (tc > 0 && hw0 > tc) return static_cast<uint64_t>(1000.0f * static_cast<float>(hw0) / static_cast<float>(tc));
        return 1000;
    } // mdu_clip_k
    uint64_t MduClipK(const void * move) {
        return move ? MduClipKOfRow(gameplay::melee_duel::RowOf(*static_cast<const uint64_t *>(move))) : 1000;
    }

    bool On() {
    if (!MduOn()) {
        g.on = false;
            return false;
        }
        const uint64_t now = NowMs();
        if (!g.cfgAt || now - g.cfgAt >= 2000) {
        g.cfgAt = now ? now : 1;
            g.on = !engine::flag::Present("t2r-duel-no-contact.txt");
            g.noYaw = engine::flag::Present("t2r-duel-contact-no-yaw.txt") ? 1 : 0;
            g.noXfade = engine::flag::Present("t2r-duel-contact-no-xfade.txt") ? 1 : 0;
            g.noOwn = engine::flag::Present("t2r-duel-contact-no-own-xfade.txt") ? 1 : 0;
        }
        return g.on;
    }

} // namespace gameplay::melee_duel_contact
