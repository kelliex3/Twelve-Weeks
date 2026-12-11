// melee_duel_contact.c transcribed to native engine conventions.
// DUEL CONTACT: every duel blow visibly connects; victim reaction starts on the
// frame the fist / blade touches, on BOTH screens. Mechanics untouched. Log "mct:".
// Opt-OUT `t2r-duel-no-contact.txt`; `t2r-duel-contact-no-yaw.txt`;
// `t2r-duel-contact-no-xfade.txt`; `t2r-duel-contact-no-own-xfade.txt`.
// `t2r-mct-*`. Native `gameplay::melee_dodge`, `net::anim::{paired,psync}`,
// `engine::anim`, `engine::raycast`, `LOCATOR`, `DC::Call`, `gameplay::ctxdown`,
// `gameplay::melee_duel`. No raw VA, no fabricated bytes. Not runtime-verified.

#include "gameplay/melee/melee-duel-contact.hpp"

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

    namespace {
    struct Warp {
        int on = 0, state = 0, row = 0, reached = 0, released = 0, taken = 0;
        int plain = 0, plainAt = 0, plainDone = 0;
        uint32_t slot = 0;
        uint64_t h = 0, sid = 0, tArm = 0, T = 0, reachedAt = 0, plainT0 = 0;
        float hdReach = 0.0f, rdReach = 0.0f, D = 0.0f, dur = 0.0f, tcS = 0.0f, rate = 1.0f;
        float plainMin = -1.0f;
        const char * plainJn = "?";
        float o[2] = {
        0,
        0
        }, oy = 0.0f, oArm[2] = {
        0,
        0
        }, oyArm = 0.0f, os[2] = {
        0,
        0
        }, dys = 0.0f, pullMax = 0.0f;
        float oF[2] = {
        0,
        0
        }, oyF = 0.0f, da = 0.0f;
        double lastT = 0.0, fadeT0 = 0.0;
        int nset = 0, held = 0, raySt = 0;
        uint64_t rj[2] = {
        0,
        0
        };
    };
    struct Meas {
        uint32_t uid = 0;
        int role = 0, done = 0, okImp = 0;
        int still[2] = {
        0,
        0
        }, run[2] = {
        0,
        0
        }, runmax[2] = {
        0,
        0
        };
        double t0 = 0.0, ai = 0.0, vi = 0.0;
        float ct[2] = {
        -1.0f,
        -1.0f
        }, dur[2] = {
        0.0f,
        0.0f
        }, dmin = -1.0f, roots = -1.0f, auth = -1.0f;
        float d35 = -1.0f, cmin = 0.0f, rmin = -1.0f;
        const char * jn = "?";
        const char * j35 = "?";
        int repOk = 0, repHeld = 0;
        float repDelta = 0.0f, warp = 0.0f;
    };
    struct State {
        bool on = false, cfgLogged = false;
        int noYaw = 0, noXfade = 0, noOwn = 0;
        uint64_t cfgAt = 0;
        Warp w;
        Meas m;
        struct {
        uint32_t uid = 0;
        int held = 0;
        float delta = 0.0f, warp = 0.0f;
        }
        pend;
        uint32_t nBlows = 0, nFar = 0, nRep = 0, nNoStart = 0, stillSum = 0;
        double distSum = 0.0, reactSum = 0.0, repSum = 0.0;
        uint64_t sumAt = 0;
    };
    State g;
    uint64_t gCarriedF = 0, gCarriedH = 0;
    struct ReachHold {
        int on = 0;
        uint32_t slot = 0;
        uint64_t me = 0, att = 0, w = 0, ammo = 0, t0 = 0;
        float dmg = 0.0f;
        uint8_t flag = 0;
    }
    gMrh;
    int gMrhReplay = 0;
    float g_hsRate = 0.0f;   // g_ps.hs_rate: armed at the pair START's hit-confirm wait

    uint64_t NowMs() {
        const double m = engine::frame::NowMs();
        return m > 0.0 ? (uint64_t) m : 0ull;
    }
    float Wrap(float a) {
        while (a > 180.0f) a -= 360.0f;
        while (a < -180.0f) a += 360.0f;
        return a;
    }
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
    bool RayBlocked(uint64_t job) {
    if (!job) return false;
    // ext ray_blocked(job): 1 blocked, 0 clear, -1 unknown. The native ray answer:
    // engine::raycast::RayT returns the hit fraction (-1 = no result yet, -2 = no job).
    const float t = engine::raycast::RayT(job);
    if (t == -1.0f || t == -2.0f) return false;   // unknown: the caller keeps waiting
    return t >= 0.0f && t < 0.9f;
    } // ray_blocked
    uint64_t WorldRayKickM(const float a[3],
    const float b[3], uint64_t ignore, uint32_t mask) {
    return engine::raycast::KickWorldRay(Vector3 {
        a[0], a[1], a[2]
    }, Vector3 {
        b[0], b[1], b[2]
    }, mask, ignore);
    }
    uint64_t Fnv64Rt(const char * s) noexcept {
    uint64_t h = 14695981039346656037ull;
    for (; s && * s; ++s) {
        h ^= (unsigned char) * s;
        h *= 1099511628211ull;
    }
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
    engine::anim::PsAp8(ap, a8);
    engine::anim::PsCompose(a8, c8, w);
    const Transform t = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ent));
    if (!std::isfinite(w[0]) || !std::isfinite(t.Position.x)) return false;
    const float s8[8] = { t.Position.x, t.Position.y, t.Position.z, 1.0f,
                            t.Rotation.x, t.Rotation.y, t.Rotation.z, t.Rotation.w };
    *od = std::sqrt((w[0] - s8[0]) * (w[0] - s8[0]) + (w[2] - s8[2]) * (w[2] - s8[2]));
    *oy = std::fabs(engine::anim::Uc4Wrap(engine::anim::Uc4Yaw(w) - engine::anim::Uc4Yaw(s8)));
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
    uint64_t MduClipK(const void * move) {
    // ext mdu_clip_k: the clip-time scale for rows whose SP switch time lies before
    // the clip's hit window (the profile's clip time is scaled by clip-ms / tc-ms).
    if (!move) return 1000;
    const uint64_t mv = *static_cast<const uint64_t *>(move);
    const int row = gameplay::melee_duel::RowOf(mv);
    if (row < 0) return 1000;
    const int tc = gameplay::melee_duel::RowTcMs(row), hw0 = gameplay::melee_duel::RowHw0(row);
    if (tc > 0 && hw0 > tc) return static_cast<uint64_t>(1000.0f * static_cast<float>(hw0) / static_cast<float>(tc));
    return 1000;
    } // mdu_clip_k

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

    bool DuelPair() noexcept {
    return PsyncKind() == static_cast < int > (net::anim::psync::kCtxdown) && PsyncNseg() <= 1 && MduMove(PsyncMove());
    }

    float HandDist(uint64_t att, uint64_t vic,
    const char ** jn) {
    const char * H[2] = {
        "l_hand_prop_attachment",
        "r_hand_prop_attachment"
    };
    const char * V[2] = {
        "headb",
        "spined"
    };
    float hp[2][3], vp[2][3];
    bool okh[2], okv[2];
    float best = -1.0f;
    for (int i = 0; i < 2; ++i) {
        okh[i] = GxJointPos(att, H[i], hp[i]);
        okv[i] = GxJointPos(vic, V[i], vp[i]);
    }
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
        if (!okh[i] || !okv[j]) continue;
        const float dx = hp[i][0] - vp[j][0],
            dy = hp[i][1] - vp[j][1],
            dz = hp[i][2] - vp[j][2];
        const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (best < 0.0f || d < best) {
            best = d;
            if (jn) * jn = j ? (i ? "chest (right hand)" : "chest (left hand)") : (i ? "head (right hand)" : "head (left hand)");
        }
        }
    return best;
    }

    float ReachDist(uint64_t att, uint64_t vic, uint64_t wpn,
    const char ** jn) {
    float best = HandDist(att, vic, jn);
    if (!wpn || wpn == ~0ULL || wpn == SID("abby-unarmed") || (!MeleeClassOf(wpn) && !MeleeClassOf(BaseWeapon(wpn)))) return best;
    const char * V[2] = {
        "headb",
        "spined"
    };
    float eb[3], wr[3];
    if (!GxJointPos(att, "r_elbow", eb) || !GxJointPos(att, "r_wrist", wr)) return best;
    float ax = wr[0] - eb[0], ay = wr[1] - eb[1], az = wr[2] - eb[2], al = std::sqrt(ax * ax + ay * ay + az * az);
    if (!(al > 0.05f)) return best;
    ax /= al;
    ay /= al;
    az /= al;
    for (int j = 0; j < 2; ++j) {
        float vp[3];
        if (!GxJointPos(vic, V[j], vp)) continue;
        float px = vp[0] - wr[0], py = vp[1] - wr[1], pz = vp[2] - wr[2], t = px * ax + py * ay + pz * az;
        t = t < 0.0f ? 0.0f : t > kWpnLenM ? kWpnLenM : t;
        const float dx = px - ax * t,
        dy = py - ay * t,
        dz = pz - az * t,
        d = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (best < 0.0f || d < best) {
        best = d;
        if (jn) * jn = j ? "chest (weapon segment, est.)" : "head (weapon segment, est.)";
        }
    }
    return best;
    }

    namespace {
    void Fade(const char * why) {
        Warp & w = g.w;
        if (!w.on || w.state == 2) return;
        w.state = 2;
        w.fadeT0 = PsyncMs();
        w.oF[0] = w.o[0];
        w.oF[1] = w.o[1];
        w.oyF = w.oy;
    }

    // mct_carry_at: carried puppet pose. `h`, `l8`, `o8_out`. 1 = carried.
    int CarryAt(uint64_t h,
        const float * l, float * o8out) {
        Warp & w = g.w;
        if (!h || !w.on || h != w.h || !g.on) return 0;
        float mb[16];
        float me[3];
        // `player_locator` seam -> our world pos; conservative.
        if (!l || !PsLocOk(l)) return 0;
        const double t = PsyncMs();
        const uint64_t now = NowMs();
        float P[3] = {
        l[0],
        l[1],
        l[2]
        };
        const float yaw0 = 0.0f; // uc4_yaw(l) seam
        // our pos seam
        me[0] = me[1] = me[2] = 0.0f;
        float dx = P[0] - me[0], dz = P[2] - me[2], d = std::sqrt(dx * dx + dz * dz);
        if (d > 4.0f || d < 0.05f) {
        w.on = 0;
        return 0;
        }
        if (engine::flag::Present("t2r-mct-path-rays.txt")) {
        /* path rays only rule with file */ } else w.raySt = 1;
        if (w.state == 1 && w.raySt == 0) {
        /* path rays... */
        w.raySt = 1;
        }
        if (t - w.lastT > 0.5) {
        w.lastT = t;
        if (w.state == 1) {
            const bool freeze = MduSwingOn() || PsyncRole() == 1 || MdgIframesNow(now) || (MduPressMs() && now - MduPressMs() < 700);
            if (!freeze || !w.nset) {
            float gap = w.D - d;
            if (gap < -kMaxPull) gap = -kMaxPull;
            if (gap > kMaxPull) gap = kMaxPull;
            w.os[0] = dx / d * gap;
            w.os[1] = dz / d * gap;
            const float px = P[0] + w.os[0],
                pz = P[2] + w.os[1];
            w.dys = Wrap(::atan2f(me[0] - px, me[2] - pz) * 57.29578f + w.da - yaw0);
            if (!engine::flag::Present("t2r-mct-yaw-old.txt") && (w.dys > kDyawCap || w.dys < -kDyawCap)) w.dys = w.dys > 0 ? kDyawCap : -kDyawCap;
            w.nset = 1;
            }
            const float s = w.T > w.tArm ? Smooth((float)((int64_t) now - (int64_t) w.tArm) / (float)(w.T - w.tArm)) : 1.0f;
            const float on0 = w.oArm[0] * (1.0f - s) + w.os[0] * s,
            on1 = w.oArm[1] * (1.0f - s) + w.os[1] * s;
            const float oyn = w.oyArm * (1.0f - s) + w.dys * s;
            float ex = on0 - w.o[0], ez = on1 - w.o[1], el = std::sqrt(ex * ex + ez * ez);
            if (el > kStep) {
            ex *= kStep / el;
            ez *= kStep / el;
            }
            w.o[0] += ex;
            w.o[1] += ez;
            float ey = Wrap(oyn - w.oy);
            if (ey > kYStep) ey = kYStep;
            else if (ey < -kYStep) ey = -kYStep;
            w.oy = Wrap(w.oy + ey);
            const float ol = std::sqrt(w.o[0] * w.o[0] + w.o[1] * w.o[1]);
            if (ol > w.pullMax) w.pullMax = ol;
        } else {
            const float s = Smooth((float)((t - w.fadeT0) / kFadeMs));
            if (s >= 1.0f) {
            w.on = 0;
            return 0;
            }
            w.o[0] = w.oF[0] * (1.0f - s);
            w.o[1] = w.oF[1] * (1.0f - s);
            w.oy = w.oyF * (1.0f - s);
        }
        }
        const float y = (yaw0 + w.oy) * 0.00872665f;
        float o8[8] = {
        P[0] + w.o[0],
        P[1],
        P[2] + w.o[1],
        1.0f,
        0.0f,
        ::sinf(y),
        0.0f,
        ::cosf(y)
        };
        if (!PsLocOk(o8)) return 0;
        std::memcpy(o8out, o8, sizeof o8);
        return 1;
    }

    // ext mct_cancel_carry44: the pair's loser-cut drops the carried warp.
    int CancelCarry(uint32_t slot, const char * why) {
        Warp & w = g.w;
        if (!w.on) return 0;
        w.on = 0;
        w.o[0] = w.o[1] = 0.0f;
        w.oy = 0.0f;
        TO1_LOG("mct: carry on slot %u cancelled (%s)", slot, why ? why : "?");
        return 1;
    }

    // mct_replica_tick: victim-screen replica timing + warp + plain-blow + metrics half.
    void ReplicaTick(uint64_t now) {
        Warp & w = g.w;
        if (!w.on) return;
        if (MduSlot() != (int) w.slot || PuppetHandle(w.slot) != w.h) {
        Fade("the duel / puppet changed");
        return;
        }
        if (w.state == 1 && !w.taken && now > w.T + (uint64_t) kWaitMs + 60) {
        if (!w.plain) ++g.nNoStart;
        Fade(w.plain ? "a plain blow: its -hit follow-through played, no pair" : "no pair START: a miss here");
        }
        // plain-blow `mct_note_plain` -hit clip on puppet + reach
        if (w.plainT0 && !w.plainDone) {
        const char * jn = "?";
        float hd = ReachDist(w.h, SIDPlayer(), MduVicMelee((int) w.slot), & jn);
        const int pel = (int)(now - w.plainT0);
        if (hd >= 0.0f && (w.plainMin < 0.0f || hd < w.plainMin)) {
            w.plainMin = hd;
            w.plainAt = pel;
            w.plainJn = jn;
        }
        if (pel > (int) kWinMs) {
            w.plainDone = 1;
        }
        }
        if (w.released || !(w.dur > 0.2f)) return;
        // the replica's live phase on the pair clock (ext psync_phase)
        const uint64_t phRaw = PsyncPhase(w.h, w.sid);
        if (phRaw == ~0ULL) return;
        const float ph = std::bit_cast<float>(static_cast<uint32_t>(phRaw));
        if (ph < 0.0f) return;
        const float ct = ph * w.dur;
        float rate = w.rate;
        if (!w.reached && ct >= w.tcS - 0.004f) {
            w.reached = 1;
            w.reachedAt = now;
            const char * jn = "?";
            w.hdReach = ReachDist(w.h, SIDPlayer(), MduVicMelee(static_cast<int>(w.slot)), & jn);
            float vb[16], mb[16];
            const bool plOk = PsyncLoc(w.h, vb) != 0, meOk = PlayerLocator(mb);
            const float * pl = plOk ? vb : nullptr;
            const float * me = meOk ? mb : nullptr;
            w.rdReach = pl && me ? std::sqrt((pl[0]-me[0])*(pl[0]-me[0]) + (pl[2]-me[2])*(pl[2]-me[2])) : -1.0f;
            TO1_LOG("mct: slot %u's replica on its contact frame %+lld ms vs the planned START arrival: hand %.2f m from our %s, roots %.2f m (authored %.2f)%s",
                w.slot, static_cast<long long>(static_cast<int64_t>(now) - static_cast<int64_t>(w.T)),
                static_cast<double>(w.hdReach), jn, static_cast<double>(w.rdReach), static_cast<double>(w.D),
                w.hdReach > kFarM ? (w.rdReach >= 0.0f && std::fabs(w.rdReach - w.D) <= 0.15f
                    ? " - the fist is not in yet at the swing's last frame (roots on the authored distance; the -hit pair's CONTACT line is the verdict)"
                    : " - NO VISIBLE CONTACT (roots off the authored distance)") : "");
        }
        if (!w.reached) {
            // closed loop onto the START: the rate that puts the contact frame on its arrival
            const float rem = static_cast<float>(static_cast<int64_t>(w.T) - static_cast<int64_t>(now)) / 1000.0f;
            rate = rem > 0.02f ? (w.tcS - ct) / rem : 1.0f;
            rate = rate < 0.35f ? 0.35f : rate > 1.4f ? 1.4f : rate;
        } else if (now < w.T + static_cast<uint64_t>(kWaitMs) && !w.taken && !w.plain &&
                   !(MdgOwnClipOn() && !engine::flag::Present("t2r-mct-hold-on-dodge.txt"))) {
            // hit-stop on the contact frame for the START (at most kWaitMs)
            rate = kHoldRate;
            w.held++;
        } else {
            // no START: a miss here, the follow-through plays at 1.0
            rate = 1.0f;
            w.released = 1;
            TO1_LOG("mct: slot %u's replica waited %d frames on its contact - %s: it plays its follow-through (a miss on this screen)",
                w.slot, w.held, w.plain ? "a plain blow whose -hit clip could not start" : "no START");
        }
        if (w.nset < 4 || std::fabs(rate - w.rate) > 0.015f) {
            DtlSpeed(w.h, w.sid, rate);
            w.rate = rate;
            w.nset++;
        }
    }

    // mct_measure_tick: contact metrics on both halves (CONTACT + 30s summary). Native seams.
    void MeasureTick() {
        Meas & m = g.m;
        const bool run = (PsyncRole() == 1 || PsyncRole() == 2) && DuelPair() && PsyncEntAtt() && PsyncEntVic();
        const double t = PsyncMs();
        if (run && PsyncUid() != m.uid) {
        m = Meas {};
        m.uid = PsyncUid();
        m.role = PsyncRole();
        m.t0 = t;
        m.ct[0] = m.ct[1] = -1.0f;
        m.dmin = -1.0f;
        m.dur[0] = static_cast<float>(PsyncDur(PsyncEntAtt(), PsyncAttSid())) / 1000.0f;
        m.dur[1] = static_cast<float>(PsyncDur(PsyncEntVic(), PsyncVicSid())) / 1000.0f;
        float ca[8], cv[8];
        m.auth = PsyncOffset(PsyncEntAtt(), PsyncAttSid(), ca) && PsyncOffset(PsyncEntVic(), PsyncVicSid(), cv)
            ? std::sqrt((ca[0]-cv[0])*(ca[0]-cv[0]) + (ca[2]-cv[2])*(ca[2]-cv[2])) : -1.0f;
        }
        if (!m.uid || m.done) return;
        if (!run || PsyncUid() != m.uid) {
        m.done = 1;
        return;
        }
        // per-half contact scan
        for (int k = 0; k < 2; ++k) {
        const uint64_t ent = k ? PsyncEntVic() : PsyncEntAtt();
        const uint64_t sid = k ? PsyncVicSid() : PsyncAttSid();
        const uint64_t phRaw = PsyncPhase(ent, sid);
        if (phRaw == ~0ULL || !(m.dur[k] > 0.0f)) continue;
        const float ph = std::bit_cast<float>(static_cast<uint32_t>(phRaw));
        if (ph < 0.0f) continue;
        const float ct = ph * m.dur[k] * 1000.0f;
        if (t - m.t0 < 400.0) {
            if (m.ct[k] >= 0.0f && ct - m.ct[k] < 1.0f && ct < m.dur[k] * 1000.0f - 20.0f) { m.still[k]++; if (++m.run[k] > m.runmax[k]) m.runmax[k] = m.run[k]; } else m.run[k] = 0;
        }
        m.ct[k] = ct;
        if (k == 0 && ct <= static_cast<float>(kWinMs)) {
            const char * jn = "?";
            const int subReach = engine::perf::SubReg("contact.reach");
            const int64_t qReach = engine::perf::Qpc();
            const float hd = ReachDist(PsyncEntAtt(), PsyncEntVic(), net::anim::paired::Get().weapon, & jn);
            engine::perf::SubCost(subReach, engine::perf::Qpc() - qReach);
            float a[16], v[16];
            const bool pa = PsyncLoc(PsyncEntAtt(), a) != 0, pv = PsyncLoc(PsyncEntVic(), v) != 0;
            const float rd0 = pa && pv ? std::sqrt((a[0]-v[0])*(a[0]-v[0]) + (a[2]-v[2])*(a[2]-v[2])) : -1.0f;
            if (hd >= 0.0f && (m.dmin < 0.0f || hd < m.dmin)) { m.dmin = hd; m.jn = jn; m.cmin = ct; m.rmin = rd0; }
            if (m.ai <= 0.0 && ct >= kImpactMs) { m.ai = t; m.d35 = hd; m.j35 = jn; m.roots = rd0; }
        } else if (k == 0 && m.ai <= 0.0 && ct >= kImpactMs) { m.ai = t; m.d35 = -1.0f; m.roots = -1.0f; }
        if (k == 1 && m.vi <= 0.0 && ct >= kImpactMs) m.vi = t;
        }
        // both impacts reached (or 700 ms): the CONTACT line
        if ((m.ai > 0.0 && m.vi > 0.0 && m.ct[0] > static_cast<float>(kWinMs)) || t - m.t0 > 700.0) {
        m.done = 1;
        const float rd = m.ai > 0.0 && m.vi > 0.0 ? static_cast<float>(m.vi - m.ai) : 9999.0f;
        g.nBlows++; g.stillSum += static_cast<uint32_t>(m.still[0] + m.still[1]);
        // ps31 / ps32 / ps33: a landed blow of ours arms the opener rule's ender memory
        if (m.role == 1) {
            const int mrow = gameplay::melee_duel::RowOf(PsyncMove());
            if (mrow >= 0)
                gameplay::meleeenv::NoteLandedRow(mrow, static_cast<uint64_t>(t * 1000.0));
        }
        if (m.dmin >= 0.0f) { g.distSum += m.dmin; if (m.dmin > kFarM) g.nFar++; }
        if (rd < 9000.0f) g.reactSum += std::fabs(rd);
        TO1_LOG("mct: u%08x r%d CONTACT: closest %.2f m to the victim's %s at +%.0f ms clip (roots %.2f m there), %.2f m at the +%.0f ms impact frame, roots %.2f m (authored %.2f); victim impact %+.0f ms vs the attacker's; frames not advancing in the first 400 ms: attacker %d (longest %d), victim %d (longest %d)%s",
            m.uid, m.role, static_cast<double>(m.dmin), m.jn ? m.jn : "?", static_cast<double>(m.cmin), static_cast<double>(m.rmin),
            static_cast<double>(m.d35), static_cast<double>(kImpactMs), static_cast<double>(m.roots), static_cast<double>(m.auth),
            static_cast<double>(rd), m.still[0], m.runmax[0], m.still[1], m.runmax[1],
            m.dmin > kFarM ? " - NO VISIBLE CONTACT" : "");
        }
    }

    // mct_reach_tick + `mct_reach_hold` (victim decides reach-miss; no damage; `MDG_SEND_RES`).
    void ReachTick(uint64_t now) {
        if (!gMrh.on) return;
        const Warp & rw = g.w;
        const bool live = On() && MduSlot() == (int) gMrh.slot && rw.on && rw.slot == gMrh.slot && !rw.taken;
        const bool outr = live && rw.reached && rw.hdReach > kFarM && rw.rdReach > rw.D + kReachRootM;
        if (live && !(outr && rw.released) && now - gMrh.t0 < (uint64_t) kReachHoldMs && !(rw.reached && !outr)) return;
        ReachHold h = gMrh;
        gMrh.on = 0;
        if (outr && rw.released) {
        TO1_LOG("DUEL: blow from slot %u refused - out of reach on our screen (hand %.2f m / roots %.2f m, contact %.2f m): damage %.0f dropped, the attacker is told it whiffed",
            h.slot, static_cast<double>(rw.hdReach), static_cast<double>(rw.rdReach), static_cast<double>(rw.D), static_cast<double>(h.dmg));
        MdgSendRes();
        return;
        } // refused: no damage, attacker told it whiffed
        // replay the held blow through the engine hit path (recv_hit_hook)
        if (h.me && h.att) {
            net::hooks::PuppetTeleportScope allow;
            net::engine::FireAttack(h.me, h.att, h.w, h.ammo, h.dmg, false);
        }
        gMrhReplay = 0;
    }
    }

    // ---- psync lifecycle hooks (registered below) ------------------------------------
    // mct_note_pair: paired.c psync_play took the attacker puppet - the START of the
    // blow the replica was swinging (victim screen).
    void NotePair(uint32_t slot) {
    // sptl: measure this exchange against SP's timeline.
    melee_duel_sptl::NotePairStart();
    Warp & w = g.w;
    if (!g.on || PsyncRole() != 2 || !DuelPair()) return;
    const uint64_t now = NowMs();
    if (!(w.on && w.slot == slot && w.state == 1)) return;
    float mb[16], ab[16];
    const bool meOk = PlayerLocator(mb);
    const bool paOk = PsyncLoc(net::anim::paired::Get().entAtt, ab) != 0;
    const float d = meOk && paOk ? std::sqrt((ab[0]-mb[0])*(ab[0]-mb[0]) + (ab[2]-mb[2])*(ab[2]-mb[2])) : -1.0f;
    g.pend.uid = PsyncUid();
    g.pend.held = w.held;
    g.pend.warp = w.pullMax;
    g.pend.delta = w.reached ? static_cast<float>(static_cast<int64_t>(now) - static_cast<int64_t>(w.reachedAt))
                             : -static_cast<float>(static_cast<int64_t>(w.T) - static_cast<int64_t>(now));
    g.nRep++;
    g.repSum += std::fabs(g.pend.delta);
    TO1_LOG("mct: u%08x START of slot %u's blow arrived %+.0f ms vs its replica's contact frame (%s, %d frames hit-stopped there) - bodies %.2f m apart (authored %.2f), warp carried the puppet up to %.2f m",
        g.pend.uid, slot, static_cast<double>(g.pend.delta), w.reached ? "reached" : "not reached yet",
        w.held, static_cast<double>(d), static_cast<double>(w.D), static_cast<double>(w.pullMax));
    w.taken = 1;
    w.on = 0;   // psync owns the puppet from here
    }

    // mct_pin_from0: a duel pin blow START on us (surface frame) starts at frame 0.
    int PinFrom0(uint64_t move, float skipMs) {
    if (!On()) return 0;
    const int p = CdPairOfMove(move);
    if (CdLocalMove(move)) return 0;
    TO1_LOG("mct: pin blow %s on us from frame 0 (was a %.0f ms skip): its replica reaches its contact on this arrival, the impact is shown",
        p >= 0 ? gameplay::ctxdown::At(p).name : "?", static_cast<double>(skipMs));
    return 1;
    }

    // mct_hitstop_arm: the attacker's hit-confirm wait plays both halves from frame 0 at
    // this rate (no frozen victim); 0 = no hold.
    void HitstopArm(float vlagMs) {
    if (!On() || !(vlagMs > 0.0f)) return;
    float r = kImpactMs / vlagMs;
    if (r < kHsMin) r = kHsMin;
    if (r > 0.9f) return;
    g_hsRate = r;
    TO1_LOG("mct: hit-confirm wait %.0f ms: both halves from frame 0 at x%.2f (fist onto the face, the victim reaches its impact as the wait ends) - no frozen victim, no fist moving on",
        static_cast<double>(vlagMs), static_cast<double>(r));
    }

    void Tick() // mct_tick
    {
    // register our pair-lifecycle hooks once
    static bool hooksSet = false;
    if (!hooksSet) {
        hooksSet = true;
        net::anim::psync::Callbacks cb;
        cb.notePair = &NotePair;
        cb.pinFrom0 = &PinFrom0;
        cb.hitstopArm = &HitstopArm;
        net::anim::psync::SetCallbacks(cb);
    }
    const uint64_t now = NowMs();
    if (!On()) {
        g.w.on = 0;
        ReachTick(now);
        return;
    }
    if (!g.sumAt) g.sumAt = now;
    ReplicaTick(now); // mct_replica_tick
    ReachTick(now); // mct_reach_tick
    MeasureTick(); // mct_measure_tick
    if (now - g.sumAt >= (uint64_t) kSumMs) {
        if (g.nBlows || g.nRep || g.nNoStart)
            TO1_LOG("mct: 30 s summary - %u blows: hand -> victim closest in the impact window avg %.2f m, %u farther than %.2f m (no visible contact); |victim impact - attacker impact| avg %.0f ms; %u frames of a half not advancing; victim screen: %u STARTs avg |%.0f| ms off the replica's contact frame, %u replicas without a START",
                g.nBlows, g.nBlows ? g.distSum / g.nBlows : 0.0, g.nFar, static_cast<double>(kFarM),
                g.nBlows ? g.reactSum / g.nBlows : 0.0, g.stillSum,
                g.nRep, g.nRep ? g.repSum / g.nRep : 0.0, g.nNoStart);
        g.nBlows = g.nFar = g.nRep = g.nNoStart = g.stillSum = 0;
        g.distSum = g.reactSum = g.repSum = 0.0;
        g.sumAt = now;
    }
    }

    void Reset() {
    g = State {};
    gMrh = ReachHold {};
    gMrhReplay = 0;
    }

} // namespace gameplay::melee_duel_contact