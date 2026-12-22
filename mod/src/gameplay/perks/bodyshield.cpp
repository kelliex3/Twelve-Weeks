// Native body-shield owner: real clock, shared input, the ext's MSG_BS 0x5C body
// and the SP melee meatshield chain.

#include "engine/core/math.hpp"
#include "gameplay/perks/bodyshield.hpp"

#include "net/protocol/features/bodyshield-core.hpp"

#include "boot.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/game/session/net-engine.hpp"
#include "net/game/hooks/net-hooks.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "gameplay/perks/skill-sync-core.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/ui/prompt/prompt-anim.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>

namespace gameplay::perks::bodyshield {

    namespace {

    // ext sk_iron_free: Iron Grip II breaks the first pin / pull-out / body
    // shield grab on us for free, once per life (moved here from the old
    // skills.c adapter).
    bool g_ironUsed = false;

    bool IronFree(const char* what)
    {
        const int grip = gameplay::perks::skill_sync::core::kGrip;
        if (g_ironUsed || gameplay::perks::skill_sync::LocalEffectiveLevel(grip) < 2)
            return false;
        g_ironUsed = true;
        TO1_LOG("[bodyshield] Iron Grip II broke the %s for free (once per life)",
                what ? what : "grab");
        return true;
    }

    void ResetIronFree()
    {
        g_ironUsed = false;
    }

        namespace core = gameplay::perks::bodyshield::core;
        namespace prompt_anim = net::ui::prompt_anim;
        using prompt_anim::core::Kind;

        bool g_installed = false;

        uint64_t ClockMs()
        {
            return engine::frame::Ms();
        }

        // The grab is a native owner now: the ext's bodyshield is compile-gated
        // off in the public ext (T2R_BODYSHIELD), so we do not stand down for it.
        bool NativeOwner()
        {
            return kEnabled && net::match::liveness::Live();
        }

        bool Off()  // opt-out sidecar: the grab is off when the file is present
        {
            return engine::flag::Present("t2r-no-bodyshield.txt");
        }

        enum Role : int { kNone = 0, kAttacker = 1, kVictim = 2 };

        // One grab, shared by both roles. The core machines live inside and own
        // every rules decision; this struct only carries the transport / clock.
        struct Grab {
            int    role = kNone;
            uint32_t uid = 0;
            int    slot = -1;    // the OTHER body
            uint64_t move = 0;
            uint64_t t0 = 0;     // local start clock
            core::Attacker a;
            core::Victim  v;

            bool   hurt = false;
            int64_t  killAt = 0;
            bool   killed = false;
            bool   ended = false;
            bool   final = false;
            bool   ironChecked = false;
            bool   wasShield = false;
            bool   aimUp = false;

            int    segment = 0;   // 0 enter, 1 hold, 2 end
            uint64_t segmentAt = 0;
            uint64_t endAt = 0;

            uint64_t ffUntil = 0;
            const char* msg = nullptr;
            uint64_t msgUntil = 0;

            // outbox: the last AIM / KILL / END, sent core::kResendN times
            uint8_t  obOp = 0;
            uint8_t  obReason = 0;
            int    obSent = 0;
            uint64_t obT0 = 0;
        } g;

        std::array<uint64_t, kMaxNetPlayers> gCool{};
        uint8_t gNextId = 1;
        bool   g_ePrev = false;
        bool   g_psEndNotify = true;
        bool   g_wasDead = false;
        engine::pad::MeleeEdgeState g_killEdge;
        float  g_lastHp = -1.0f;

        int Rel()
        {
            const uint64_t now = ClockMs();
            return now >= g.t0 ? static_cast<int>(now - g.t0) : 0;
        }

        bool Alive()
        {
            return engine::local_player::Health() > 0.0f &&
                    !net::match::downed::IsDown();
        }

        bool PeerValid(int slot)
        {
            if (slot < 0 || slot >= kMaxNetPlayers)
                return false;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            return p.active && p.spawned && !p.dead && !p.dying && p.npcSid != 0;
        }

        float YawFromQuat(const Quaternion& q) noexcept
        {
            const float den = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);
            return ::engine::math::IsFinite(den) ? std::atan2(2.0f * (q.w * q.y + q.x * q.z), den) : 0.0f;
        }

        // The victim's forward on the horizontal plane, the way bs_pick reads a
        // locator. `q` is xyzw.
        void ForwardXZ(const Quaternion& q, float& fx, float& fz) noexcept
        {
            fx = 2.0f * (q.x * q.z + q.w * q.y);
            fz = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
        }

        // `own_female`: the local life's sex, native `NetPlayers::OwnFemale`.
        bool OwnFemale()
        {
            return NetPlayers::OwnFemale();
        }

        int LocalSlot()
        {
            return net::session::MySlot();
        }

        // ---- wire ---------------------------------------------------------------------
        void SendOp(uint8_t op, uint8_t reason, uint16_t kb, uint8_t to)
        {
            if (!g.uid || g.role == kNone)
                return;
            core::Wire w{ op, reason, kb, g.uid };
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_BS), &w,
                                        static_cast<uint8_t>(sizeof w), to);
        }

        void PostOp(uint8_t op, uint8_t reason)
        {
            g.obOp = op;
            g.obReason = reason;
            g.obSent = 1;
            g.obT0 = ClockMs();
            SendOp(op, reason, 0, kBroadcastSlot);
        }

        void FlushOutbox()
        {
            if (!g.obOp || g.role == kNone)
                return;
            const int since = static_cast<int>(ClockMs() - g.obT0);
            if (!core::ResendDue(g.obSent, since))
                return;
            g.obSent++;
            SendOp(g.obOp, g.obReason, 0, kBroadcastSlot);
        }

        void SendStart(int slot)
        {
            const core::StartWire s{
                static_cast<uint8_t>(core::kOpStart),
                static_cast<uint8_t>(core::MoveLevel(g.move)),
                static_cast<uint8_t>(core::MoveSet(g.move)),
                static_cast<uint8_t>(core::MoveDir(g.move)),
                g.uid, 0
            };
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_BS), &s,
                                        static_cast<uint8_t>(sizeof s),
                                        static_cast<uint8_t>(slot));
        }

        // ---- clips --------------------------------------------------------------------
        struct Ents {
            uint64_t att = 0;
            uint64_t vic = 0;
        };

        Ents PairEnts()
        {
            Ents e;
            if (g.role == kAttacker) {
                e.att = SID("player");
                e.vic = PeerValid(g.slot) ? NetPlayers::BySlot(g.slot).npcSid : 0;
            }
            else if (g.role == kVictim) {
                e.att = PeerValid(g.slot) ? NetPlayers::BySlot(g.slot).npcSid : 0;
                e.vic = SID("player");
            }
            return e;
        }

        float ClipLen(uint64_t ent, const char* clip)
        {
            return ent && clip ? engine::anim::Len(ent, clip) : 0.0f;
        }

        void PlayPair(const char* attClip, const char* vicClip, float blend)
        {
            const Ents e = PairEnts();
            if (e.att && attClip)
                engine::anim::AnimateFrom(e.att, attClip, blend, 0.0f);
            if (e.vic && vicClip)
                engine::anim::AnimateFrom(e.vic, vicClip, blend, 0.0f);
        }

        // Shorter positive half length in seconds; 0 when neither half is resident.
        float PairLen(const char* attClip, const char* vicClip)
        {
            const Ents e = PairEnts();
            const float a = ClipLen(e.att, attClip);
            const float v = ClipLen(e.vic, vicClip);
            if (a > 0.0f && v > 0.0f) return std::min(a, v);
            return a > 0.0f ? a : v;
        }

        // Every clip of the chain must be resident on this build, exactly as the
        // ext refuses a grab that would play a broken pair.
        bool ClipsResident(int set, int dir)
        {
            const core::ClipSet& s = core::Clips(set);
            const uint64_t player = SID("player");
            const char* chk[] = {
                s.enter[dir][0], s.enter[dir][1], s.hold[0], s.hold[1],
                s.holdAim[0], s.holdAim[1], s.escape[0], s.escape[1],
                s.kill[0], s.kill[1], s.killAbort[0], s.killAbort[1],
                s.dies[0], s.dies[1],
            };
            for (const char* clip : chk)
                if (ClipLen(player, clip) <= 0.0f)
                    return false;
            return true;
        }

        void PlayEnter()
        {
            const core::ClipSet& s = core::Clips(core::MoveSet(g.move));
            const int dir = core::MoveDir(g.move);
            PlayPair(s.enter[dir][0], s.enter[dir][1], 0.5f);
            g.segment = 0;
            const float len = PairLen(s.enter[dir][0], s.enter[dir][1]);
            g.segmentAt = ClockMs() + static_cast<uint64_t>((len > 0.0f ? len : 0.8f) * 1000.0f);
        }

        void PlayHold()
        {
            const core::ClipSet& s = core::Clips(core::MoveSet(g.move));
            const char* att = g.aimUp ? s.holdAim[0] : s.hold[0];
            const char* vic = g.aimUp ? s.holdAim[1] : s.hold[1];
            PlayPair(att, vic, 0.25f);
            g.segment = 1;
            g.segmentAt = 0;
        }

        void PlayEnd(int reason, bool finPending)
        {
            if (g.ended || g.segment == 2)
                return;
            const core::ClipSet& s = core::Clips(core::MoveSet(g.move));
            const char* att = s.escape[0];
            const char* vic = s.escape[1];
            if (reason == core::kEndKilled) {
                att = s.kill[0];
                vic = s.kill[1];
            }
            else if (reason == core::kEndShotDead) {
                att = s.dies[0];
                vic = s.dies[1];
                g.final = true;
            }
            else if (reason == core::kEndDamage && finPending) {
                att = s.killAbort[0];
                vic = s.killAbort[1];
            }
            PlayPair(att, vic, 0.25f);
            g.ended = true;
            g.segment = 2;
            const float len = PairLen(att, vic);
            g.endAt = ClockMs() + static_cast<uint64_t>((len > 0.0f ? len : 1.2f) * 1000.0f) + 400;
        }

        void Clear(const char* why)
        {
            (void)why;  // logged only
            if (g.role != kNone)
                TO1_LOG("[bodyshield] u%08x cleared (%s), role %d", g.uid,
                        why ? why : "?", g.role);
            const uint64_t ff = g.ffUntil;
            // release the native psync pair on the move's end
            net::anim::psync::Abort("bodyshield end", g_psEndNotify, 0);
            g_psEndNotify = false;
            g = Grab{};
            g.ffUntil = ff;  // the friendly-fire tail outlives the move
        }

        // ---- prompts ------------------------------------------------------------------
        bool AnchorPeer(int slot, float& x, float& y)
        {
            x = -1.0f;
            y = -1.0f;
            if (!PeerValid(slot))
                return false;
            const Transform t = LOCATOR::GET_TRANSFORM(NetPlayers::BySlot(slot).npcSid);
            return prompt_anim::Project(t.Position.x, t.Position.y + 1.0f, t.Position.z, x, y);
        }

        void Prompts()
        {
            if (!NativeOwner())
                return;
            if (g.role == kAttacker) {
                const int rel = Rel();
                if (!g.ended && g.a.state == core::kGrabHold) {
                    float x = -1.0f, y = -1.0f;
                    AnchorPeer(g.slot, x, y);
                    const core::ClipSet& s = core::Clips(core::MoveSet(g.move));
                    if (rel < g.a.kbMs)
                        prompt_anim::Show(0, Kind::Wait, "",
                                         static_cast<float>(rel) / static_cast<float>(g.a.kbMs),
                                         x, y);
                    else
                        prompt_anim::Show(0, Kind::Press, s.killWord, -1.0f, x, y);
                }
                return;
            }
            if (g.role != kVictim)
                return;
            const int rel = Rel();
            float x = -1.0f, y = -1.0f;
            AnchorPeer(g.slot, x, y);
            if (g.v.state == core::kGrabShield)
                prompt_anim::Show(0, Kind::Mash, "BREAK FREE (F)",
                                 g.v.mash.fill > 0.99f ? 0.99f : g.v.mash.fill, x, y);
            else if (core::VicQteOpen(g.v, rel))
                prompt_anim::Show(0, Kind::Press, "ESCAPE!", -1.0f, x, y);
            else if (g.msg && ClockMs() < g.msgUntil)
                prompt_anim::Show(0, Kind::Text, g.msg, -1.0f, x, y);
        }

        // ---- input --------------------------------------------------------------------
        bool AimHeld()
        {
            return engine::local_player::IsAiming() ||
                    engine::window::KeyDown(engine::window::kRButton) ||
                    engine::pad::Held("aim");
        }

        bool EEdge()
        {
            const bool down = engine::window::KeyDown('E') || engine::pad::Held("interact");
            const bool edge = down && !g_ePrev;
            g_ePrev = down;
            return edge;
        }

        bool KillEdge(uint64_t now)
        {
            const bool key = engine::window::KeyDown('F');
            return engine::pad::MeleeEdge(g_killEdge, now, key, false) > 0;
        }

        // ---- target selection ---------------------------------------------------------
        bool SidesSwapped()
        {
            return engine::flag::Present("t2r-bs-swap-sides.txt");
        }

        // Nearest standing enemy inside the ext's reach whose front does not face
        // us. `dir` is the enter variant (back / left / right).
        int FindTarget(int* dir)
        {
            if (dir)
                *dir = core::kDirBack;
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const uint64_t now = ClockMs();
            int best = -1;
            float bestD2 = core::kReachM * core::kReachM;
            for (const NetPlayer& p : NetPlayers::Remotes()) {
                const int slot = p.netSlot;
                if (slot < 0 || slot >= kMaxNetPlayers || NetPlayers::SlotIsFriendly(slot) ||
                    !PeerValid(slot) || now < gCool[slot])
                    continue;
                if (net::match::downed::PeerState(static_cast<uint8_t>(slot)) != net::match::downed::kStateUp)
                    continue;
                if (net::anim::psync::BusySlot(slot))
                    continue;
                const Transform them = LOCATOR::GET_TRANSFORM(p.npcSid);
                const float dx = me.Position.x - them.Position.x;
                const float dz = me.Position.z - them.Position.z;
                const float dy = me.Position.y - them.Position.y;
                const float d2 = engine::math::SqLen2(dx, dz);
                if (!::engine::math::IsFinite(d2) || d2 > bestD2 || dy * dy > 0.36f)
                    continue;
                const float d = engine::math::Len2(dx, dz);
                if (d < 0.05f)
                    continue;
                float fx = 0.0f, fz = 0.0f;
                ForwardXZ(them.Rotation, fx, fz);
                const float dot = (fx * dx + fz * dz) / d;
                if (dot > 0.5f)
                    continue;  // in front of them: no grab
                const float cr = (fx * dz - fz * dx) / d;
                const int side = (cr > 0.0f) != SidesSwapped()
                    ? core::kDirLeft : core::kDirRight;
                if (d2 < bestD2) {
                    bestD2 = d2;
                    best = slot;
                    if (dir)
                        *dir = dot < -0.5f ? core::kDirBack : side;
                }
            }
            return best;
        }

        void ShowGrabPrompt()
        {
            int dir = core::kDirBack;
            const int slot = FindTarget(&dir);
            if (slot < 0)
                return;
            float x = -1.0f, y = -1.0f;
            AnchorPeer(slot, x, y);
            prompt_anim::Show(0, Kind::Press, "GRAB", -1.0f, x, y);
        }

        // ---- begin --------------------------------------------------------------------
        void BeginAttacker(int slot, int dir)
        {
            const int lv = gameplay::perks::skill_sync::LocalEffectiveLevel(gameplay::perks::skill_sync::core::kBodyShield);
            if (lv <= 0)
                return;
            const int set = OwnFemale() ? core::kSetEllie : core::kSetAbby;
            if (!ClipsResident(set, dir)) {
                TO1_LOG("[bodyshield] clip set %d dir %d is not loaded - no grab", set, dir);
                return;
            }
            g = Grab{};
            g.role = kAttacker;
            g.uid = (static_cast<uint32_t>(LocalSlot()) << 24) | ++gNextId;
            g.slot = slot;
            g.move = core::MoveWord(lv, set, dir);
            g.t0 = ClockMs();
            core::AttBegin(g.a, lv,
                            gameplay::perks::skill_sync::KnownSkillLevel(slot, gameplay::perks::skill_sync::core::kGrip));
            g_lastHp = engine::local_player::Health();

            PlayEnter();
            g.aimUp = false;
            net::anim::paired::BeginBodyShieldAttacker(
                LocalSlot(), slot, NetPlayers::BySlot(slot).npcSid, g.uid, g.move);
            // full native psync wire: PS_BODYSHIELD START + ACK/END/ABORT lifecycle
            {
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                const float yaw = YawFromQuat(me.Rotation);
                const core::PairPlace pl = core::PairFor(
                    &me.Position.x, yaw);  // approximate ap; placement refined per frame
                float ap7[7] = { me.Position.x + std::sin(yaw) * 0.55f, me.Position.y,
                                 me.Position.z + std::cos(yaw) * 0.55f,
                                 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
                (void)pl;
                const core::ClipSet& cs = core::Clips(core::MoveSet(g.move));
                net::anim::psync::Start(static_cast<int>(net::anim::psync::kBodyShield),
                    static_cast<uint32_t>(slot), cs.enter[core::MoveDir(g.move)][0],
                    cs.enter[core::MoveDir(g.move)][1], ap7, -1.0f,
                    net::anim::psync::kFAnchorVic, net::anim::psync::kPairNone, 0, g.move);
            }
            SendStart(slot);  // bodyshield's own grab-start on NEVT_BS

            TO1_LOG("[bodyshield] u%08x GRAB slot %d (level %d, set %d, dir %d) - kill block %d ms",
                    g.uid, slot, lv, set, dir, g.a.kbMs);
        }

        void BeginVictim(uint8_t sender, const uint8_t* body, uint8_t size)
        {
            if (size < sizeof(core::StartWire) || g.role != kNone)
                return;
            core::StartWire s;
            std::memcpy(&s, body, sizeof s);
            const uint64_t move = core::MoveWord(s.level, s.set, s.dir);
            if (!core::MoveOk(move)) {
                TO1_LOG("[bodyshield] START from slot %u with a bad move word %016llx - refused",
                        sender, static_cast<unsigned long long>(move));
                return;
            }
            if (!Alive() || net::match::downed::LocalDying() || !PeerValid(sender))
                return;
            const int set = core::MoveSet(move);
            const int dir = core::MoveDir(move);
            if (!ClipsResident(set, dir)) {
                TO1_LOG("[bodyshield] START from slot %u: clips missing - refused", sender);
                return;
            }
            g = Grab{};
            g.role = kVictim;
            g.uid = s.uid;
            g.slot = sender;
            g.move = move;
            g.t0 = ClockMs() - std::min<uint64_t>(s.skipMs, 2000);
            core::VicBegin(g.v, g.uid, core::MoveLevel(move),
                            gameplay::perks::skill_sync::LocalEffectiveLevel(gameplay::perks::skill_sync::core::kGrip),
                            false);
            g_lastHp = engine::local_player::Health();

            PlayEnter();
            net::anim::paired::BeginBodyShieldVictim(
                sender, LocalSlot(), NetPlayers::BySlot(sender).npcSid, g.uid, g.move);
            SendOp(static_cast<uint8_t>(core::kOpAcc), 0,
                    static_cast<uint16_t>(g.v.tier.kbMs), static_cast<uint8_t>(sender));

            TO1_LOG("[bodyshield] u%08x GRABBED by slot %u (level %d, set %d, dir %d) - escape prompt at %d ms for %d ms (Iron Grip %d), kill block %d ms",
                    g.uid, sender, core::MoveLevel(move), set, dir, g.v.openMs,
                    g.v.tier.qteZoneMs, gameplay::perks::skill_sync::LocalEffectiveLevel(gameplay::perks::skill_sync::core::kGrip),
                    g.v.tier.kbMs);
        }

        // ---- end ----------------------------------------------------------------------
        // finPending: the finisher was running and is broken by damage -> its
        // abort pair (the ext's bs_end_for reason == DAMAGE && fin_pending).
        void FinishEnd(int reason, bool finPending = false)
        {
            PlayEnd(reason, finPending);
        }

        void AttackerFrame()
        {
            const int rel = Rel();
            const float hp = engine::local_player::Health();
            if (g_lastHp > 0.0f && hp > 0.0f && hp < g_lastHp - 0.5f)
                g.hurt = true;
            g_lastHp = hp;
            const bool hurt = g.hurt || !Alive();
            g.hurt = false;

            if (g.killAt) {
                if (rel >= g.killAt) {
                    g.killAt = 0;
                    g.final = true;
                    return;
                }
                if (!hurt)
                    return;
                g.a.state = core::kGrabEnd;
                g.a.end = core::kEndDamage;
                g.killAt = 0;
                PostOp(static_cast<uint8_t>(core::kOpEnd),
                        static_cast<uint8_t>(core::kEndDamage));
                FinishEnd(core::kEndDamage, true);  // the finisher was running
                return;
            }
            if (g.ended)
                return;

            switch (core::AttStep(g.a, rel, AimHeld(), KillEdge(ClockMs()), hurt)) {
            case core::kAShieldOn:
                g.aimUp = true;
                PlayHold();
                PostOp(static_cast<uint8_t>(core::kOpAim), 1);
                break;
            case core::kAKill: {
                const core::ClipSet& s = core::Clips(core::MoveSet(g.move));
                g.killAt = rel + static_cast<int64_t>(s.killS * 1000.0f);
                PostOp(static_cast<uint8_t>(core::kOpKill),
                        static_cast<uint8_t>(core::kEndKilled));
                FinishEnd(core::kEndKilled);
                TO1_LOG("[bodyshield] u%08x %s at %d ms (kill at %lld ms)",
                        g.uid, s.killWord, rel,
                        static_cast<long long>(g.killAt));
                break;
            }
            case core::kARelease:
                PostOp(static_cast<uint8_t>(core::kOpEnd),
                        static_cast<uint8_t>(g.a.end));
                FinishEnd(g.a.end);
                if (core::EndEscapes(g.a.end) && g.slot >= 0 &&
                    g.slot < kMaxNetPlayers)
                    gCool[g.slot] = ClockMs() + core::kRegrabCoolMs;
                break;
            default:
                break;
            }
        }

        void VictimDie()
        {
            if (g.killed)
                return;
            g.killed = true;
            const uint64_t weapon = core::KillWeapon(core::MoveSet(g.move));
            const uintptr_t me = engine::local_player::Ptr();
            const uintptr_t att = PeerValid(g.slot)
                ? static_cast<uintptr_t>(DcManager::LookupObject(
                     NetPlayers::BySlot(g.slot).npcSid))
                : 0;
            TO1_LOG("[bodyshield] u%08x the finisher kills us (weapon %llx)", g.uid,
                    static_cast<unsigned long long>(weapon));
            if (me)
                net::engine::FireAttack(me, att, weapon, 0, 250.0f, false);
            if (me && engine::local_player::Health() > 0.0f)
                net::engine::KillProcess(me);
        }

        void VictimEscape(int reason)
        {
            PostOp(static_cast<uint8_t>(core::kOpEnd), static_cast<uint8_t>(reason));
            FinishEnd(reason);
            if (g.wasShield)
                g.ffUntil = ClockMs() + core::kFfTailMs;
            if (reason == core::kEndQte || reason == core::kEndIron)
                g.msg = "ESCAPED!", g.msgUntil = ClockMs() + 1200;
            TO1_LOG("[bodyshield] u%08x ESCAPED at %d ms (%s)", g.uid, Rel(),
                    core::EndName(reason));
        }

        void VictimFrame()
        {
            const int rel = Rel();
            if (g.killAt) {
                if (rel >= g.killAt) {
                    g.final = true;
                    VictimDie();
                    g.killAt = 0;
                }
                return;
            }
            if (g.ended)
                return;

            if (g.v.state == core::kGrabShield
                && (!Alive() || net::match::downed::LocalDying())) {
                PostOp(static_cast<uint8_t>(core::kOpEnd),
                        static_cast<uint8_t>(core::kEndShotDead));
                FinishEnd(core::kEndShotDead);
                g.ffUntil = ClockMs() + core::kFfTailMs;
                return;
            }

            if (g.v.state == core::kGrabHold && !g.ironChecked && rel >= g.v.openMs) {
                g.ironChecked = true;
                if (IronFree("body shield grab"))
                    g.v.ironFree = true;
            }

            core::VicResult r = core::kVNone;
            if (EEdge())
                r = core::VicPressE(g.v, rel);
            if (KillEdge(ClockMs()))
                core::VicPressF(g.v, rel);
            if (r == core::kVNone)
                r = core::VicTick(g.v, rel);

            if (r == core::kVEscape) {
                VictimEscape(g.v.end);
                return;
            }
            if (r == core::kQVteFail) {
                g.msg = g.v.qte == core::kQteBurn ? "Too early" : "Too late";
                g.msgUntil = ClockMs() + 600;
            }
        }

        // A session / life edge resets the once-per-life Iron Grip latch.
        void WatchLife()
        {
            const float hp = engine::local_player::Health();
            if (hp <= 0.0f) {
                g_wasDead = true;
            }
            else if (g_wasDead) {
                g_wasDead = false;
                ResetIronFree();
            }
        }

        // ---- placement ----------------------------------------------------------------
        void TickPlacement()
        {
            if (g.role == kNone || g.ended || !PeerValid(g.slot))
                return;
            if (!NativeOwner() || (g.role == kVictim && !Alive()))
                return;

            float attRoot[3];
            float yaw = 0.0f;
            if (g.role == kAttacker) {
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                attRoot[0] = me.Position.x;
                attRoot[1] = me.Position.y;
                attRoot[2] = me.Position.z;
                yaw = YawFromQuat(me.Rotation);
            }
            else {
                const Transform them = LOCATOR::GET_TRANSFORM(
                    NetPlayers::BySlot(g.slot).npcSid);
                attRoot[0] = them.Position.x;
                attRoot[1] = them.Position.y;
                attRoot[2] = them.Position.z;
                yaw = YawFromQuat(them.Rotation);
            }

            const core::PairPlace place = core::PairFor(attRoot, yaw);
            const Quaternion facing{ 0.0f, std::sin(yaw * 0.5f), 0.0f,
                                     std::cos(yaw * 0.5f) };
            const Vector3 vicPos{ place.vicPos[0], place.vicPos[1], place.vicPos[2] };

            if (g.role == kAttacker) {
                net::hooks::PuppetTeleportScope allow;
                NPC::TELEPORT_TO(
                    NetPlayers::BySlot(g.slot).npcSid,
                    MEMORY::ALLOC_BOUND_FRAME(vicPos, facing));
            }
            else {
                LOCATOR::SET_OBJECT_LOCATOR(
                    SID("player"), MEMORY::ALLOC_BOUND_FRAME(vicPos, facing));
            }
        }

    } // namespace

    void Install()
    {
        if constexpr (!kEnabled)
            return;
        if (g_installed)
            return;
        g_installed = true;
        TO1_LOG("[bodyshield] native owner installed");
    }

    void Tick()
    {
        if (!g_installed || !NativeOwner())
            return;
        WatchLife();
        if (g.ffUntil && ClockMs() >= g.ffUntil)
            g.ffUntil = 0;

        if (g.role != kNone) {
            FlushOutbox();
            if (g.segment == 0 && g.segmentAt && ClockMs() >= g.segmentAt)
                PlayHold();
            if (g.role == kAttacker)
                AttackerFrame();
            else if (g.role == kVictim)
                VictimFrame();
            if (g.ended && g.endAt && ClockMs() >= g.endAt)
                Clear("end segment finished");
            Prompts();
            return;
        }

        if (Off() || !Alive() || net::match::downed::LocalDying()
            || net::anim::psync::Active() || net::anim::paired::Active())
            return;
        if (gameplay::perks::skill_sync::LocalEffectiveLevel(gameplay::perks::skill_sync::core::kBodyShield) <= 0)
            return;

        int dir = core::kDirBack;
        const int slot = FindTarget(&dir);
        if (slot < 0)
            return;
        ShowGrabPrompt();
        if (EEdge())
            BeginAttacker(slot, dir);
    }

    void PostNetTick()
    {
        if (!g_installed || !NativeOwner())
            return;
        TickPlacement();
    }

    void OnEvent(uint8_t sender, const uint8_t* body, uint8_t size)
    {
        if (!g_installed || !NativeOwner() || !body || size < 4)
            return;
        const uint8_t op = body[0];
        if (op == core::kOpStart) {
            BeginVictim(sender, body, size);
            return;
        }
        if (size < sizeof(core::Wire) || g.role == kNone ||
            sender == static_cast<uint8_t>(LocalSlot()) ||
            static_cast<int>(sender) != g.slot)
            return;
        core::Wire w;
        std::memcpy(&w, body, sizeof w);
        if (w.uid != g.uid)
            return;

        const bool fromAttacker = g.role == kVictim;
        switch (w.op) {
        case core::kOpAcc:
            if (g.role == kAttacker)
                core::AttAcc(g.a, w.kbMs);
            break;
        case core::kOpAim:
            if (!fromAttacker || g.ended)
                break;
            if (g.v.state == core::kGrabHold) {
                core::VicShield(g.v, Rel());
                g.wasShield = true;
            }
            g.aimUp = true;
            if (g.segment == 1)
                PlayHold();
            break;
        case core::kOpKill:
            if (!fromAttacker || g.final || g.killed || g.killAt)
                break;
            if (g.ended || !core::VicKillOk(g.v, Rel())) {
                if (g.v.end)
                    PostOp(static_cast<uint8_t>(core::kOpEnd),
                            static_cast<uint8_t>(g.v.end));
                break;
            }
            g.v.state = core::kGrabKill;
            g.killAt = Rel() + static_cast<int64_t>(
                core::Clips(core::MoveSet(g.move)).killS * 1000.0f);
            FinishEnd(core::kEndKilled);
            break;
        case core::kOpEnd:
            if (w.reason > core::kEndGone || g.final)
                break;
            if (g.role == kAttacker) {
                g.a.state = core::kGrabEnd;
                g.a.end = w.reason;
                g.killAt = 0;
                if (core::EndEscapes(w.reason) && g.slot >= 0 && g.slot < kMaxNetPlayers)
                    gCool[g.slot] = ClockMs() + core::kRegrabCoolMs;
            }
            else {
                const bool pend = g.killAt != 0;
                if (g.killed || (g.ended && !pend))
                    break;
                g.v.state = core::kGrabEnd;
                g.v.end = w.reason;
                g.killAt = 0;
                if (g.wasShield)
                    g.ffUntil = ClockMs() + core::kFfTailMs;
                if (w.reason == core::kEndStopAim)
                    g.msg = "BROKE FREE!", g.msgUntil = ClockMs() + 1200;
                FinishEnd(w.reason, pend && w.reason == core::kEndDamage);
                break;
            }
            FinishEnd(w.reason);
            break;
        default:
            break;
        }
    }

    void OnDamage(int senderSlot, float damage)
    {
        if (g.role != kAttacker || !(damage > 0.0f) || senderSlot == g.slot)
            return;
        g.hurt = true;
    }

    bool FriendlyFireAllowed(int shooterSlot)
    {
        if (shooterSlot < 0 || shooterSlot >= kMaxNetPlayers)
            return false;
        if (g.role == kVictim && shooterSlot == g.slot)
            return false;
        const bool live = g.role == kVictim && g.v.state == core::kGrabShield;
        const bool tail = g.ffUntil && ClockMs() < g.ffUntil;
        return live || tail;
    }

    void Reset()
    {
        if (!g_installed)
            return;
        g = Grab{};
        gCool.fill(0);
        gNextId = 1;
        g_ePrev = false;
        g_killEdge = engine::pad::MeleeEdgeState{};
        g_lastHp = -1.0f;
        g_wasDead = false;
        ResetIronFree();
    }

    bool Installed() noexcept
    {
        return g_installed;
    }

} // namespace gameplay::perks::bodyshield
