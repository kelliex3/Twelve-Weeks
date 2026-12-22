#include "engine/core/math.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/world/raycast.hpp"
#include "net/match/melee/melee-pullout-bridge-internal.hpp"

namespace net::match::melee_pullout_bridge::detail {


        bool PeerValid(int slot);  // defined with the target-selection helpers below

        bool LocalFree()
        {
            return engine::local_player::Health() > 0.0f &&
                    !downed::IsDown() &&
                    gameplay::melee_exchange::CurrentRole() == gameplay::melee_exchange::kIdle &&
                    !gameplay::melee_duel::Active() &&
                    !gameplay::melee::CommittedToExecutor() &&
                    !(net::anim::paired::Active() &&
                     net::anim::paired::Get().kind != net::anim::paired::kCtxdown) &&
                    !PLAYER::IS_PRONE() &&
                    !PLAYER::IS_CROUCHED();
        }

        bool PeerValid(int slot)
        {
            if (slot < 0 || slot >= kMaxNetPlayers ||
                static_cast<int>(net::session::MySlot()) == slot)
                return false;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            return p.IsActiveRemote() && p.spawned && !p.dead && !p.dying &&
                    p.npcSid && !p.EngineOwned() &&
                    downed::PeerState(static_cast<uint8_t>(slot)) != downed::kStateDown;
        }

        // The pull-out sting's DOF call needs a LIVE puppet handle: the ext
        // crashed when force-camera-dof-focus was handed a StringId whose
        // process had already gone. Validate the same object route the engine
        // uses (ENTITY::DOES_EXIST + LookupObject) at the grab edge; the owner
        // re-validates every DOF frame in case the puppet respawns mid-drag.
        uint64_t VerifiedPuppetHandle(int slot)
        {
            if (!PeerValid(slot))
                return 0;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            const auto sid = static_cast<StringId64>(p.npcSid);
            return ENTITY::DOES_EXIST(sid) && DcManager::LookupObject(sid)
                 ? static_cast<uint64_t>(p.npcSid) : 0;
        }

        // COVER detour (ext pul_cover_tick): a prone victim under a vehicle /
        // low roof is accepted from any bearing. One async upward ray per
        // prone puppet near us, answered a frame later and kept 1.5 s.
        struct CoverProbe {
            uint64_t job = 0, kickMs = 0, tsMs = 0;
            bool     covered = false, valid = false;
        };
        CoverProbe gCover[kMaxNetPlayers];

        bool CoverOff()
        {
            return engine::flag::Present("t2r-pullout-cover-off.txt", 120);
        }
        bool Covered(int slot, uint64_t now)
        {
            if (slot < 0 || slot >= kMaxNetPlayers || CoverOff()) return false;
            const CoverProbe& c = gCover[slot];
            return c.valid && c.covered && now - c.tsMs < 1500;
        }
        void CoverTick(int slot, const NetPlayer& p, uint64_t now)
        {
            if (slot < 0 || slot >= kMaxNetPlayers || CoverOff()) return;
            CoverProbe& c = gCover[slot];
            if (c.job) {
                const float t = engine::raycast::RayT(c.job);
                c.job = 0;
                if (t >= 0.0f) {
                    c.covered = t < 1.0f;
                    c.valid = true;
                    c.tsMs = now;
                }
            }
            if (!c.job && now - c.kickMs >= 170) {
                c.kickMs = now;
                const float from[3] = { p.stateNew.posX, p.stateNew.posY + 0.15f,
                                       p.stateNew.posZ };
                const float to[3] = { from[0], from[1] + 1.45f, from[2] };
                c.job = engine::raycast::KickWorldRay(
                    Vector3{from[0], from[1], from[2]},
                    Vector3{to[0], to[1], to[2]},
                    engine::raycast::kMaskStaticWorld, 0);
            }
        }

        // Nearest standing enemy inside the ext's 2.5 m / 55 deg behind cone.
        int FindTarget()
        {
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const uint64_t now = ClockMs();
            int best = -1;
            float bestDist = core::kRange * core::kRange;
            for (const NetPlayer& p : NetPlayers::Remotes()) {
                const int slot = p.netSlot;
                if (!PeerValid(slot) || NetPlayers::SlotIsFriendly(slot) ||
                    !core::CooldownReady(now, gCool[slot]))
                    continue;
                CoverTick(slot, p, now);
                const bool cov = Covered(slot, now);
                const float dx = p.stateNew.posX - me.Position.x;
                const float dz = p.stateNew.posZ - me.Position.z;
                const float dy = (p.stateNew.posY + core::kProneHead) -
                                 (me.Position.y + 1.0f);
                float d2 = dx * dx + dy * dy + dz * dz;
                if (cov) {
                    // the root sits deep under the vehicle: nearest of root / head
                    const float hx = p.stateNew.posX - me.Position.x;
                    const float hy = p.stateNew.posY - (me.Position.y + 1.0f);
                    const float hz = p.stateNew.posZ - me.Position.z;
                    const float dHead = hx * hx + hy * hy + hz * hz;
                    if (dHead < d2) d2 = dHead;
                }
                if (!::engine::math::IsFinite(d2) || d2 >= bestDist)
                    continue;
                const float yaw = YawFromState(p.stateNew);
                const float backX = -std::sin(yaw), backZ = -std::cos(yaw);
                if (!cov && !core::BehindCone(me.Position.x, me.Position.z,
                                     p.stateNew.posX, p.stateNew.posZ,
                                     backX, backZ, false))
                    continue;
                PollLos(slot, true);
                if (!LosClear(slot))
                    continue;
                bestDist = d2;
                best = slot;
            }
            return best;
        }

        void ClearVictim(bool notify)
        {
            if (!gVic.on && !gVic.decided)
                return;
            const int peer = gVic.slot;
            const uint8_t id = gVic.id;
            net::audio::pullout_sting::OnTick(ClockMs(), false, false, true);
            gVic = Victim{};  // the supine watch outlives this QTE linger
            PollLos(peer, false);
            if (gSp.role == 2)
                StopSpCam();
            if (gPair.role == 2)
                StopPair(false);
            if (notify && peer >= 0 && peer < kMaxNetPlayers)
                SendMex(static_cast<uint8_t>(peer), core::kEnd, id, nullptr, 0);
        }

        void EndAttack(const char* why, bool notify)
        {
            if (gAtt.st == AttState::kIdle)
                return;
            const int slot = gAtt.slot;
            const uint8_t id = gAtt.id;
            const uint64_t now = ClockMs();
            const bool fail = gAtt.verdict != 1;
            if (notify && slot >= 0 && slot < kMaxNetPlayers)
                SendMex(static_cast<uint8_t>(slot), core::kEnd, id, nullptr, 0);
            if (slot >= 0 && slot < kMaxNetPlayers)
                gCool[slot] = now + (fail ? core::kCoolFailMs : core::kCoolOkMs);
            if (why)
                TO1_LOG("[pullout-bridge] END (%s) slot=%d verdict=%u", why, slot, gAtt.verdict);
            gAtt = Attacker{};
            PollLos(slot, false);
            if (gSp.role == 1)
                StopSpCam();
            if (gPair.role == 1)
                StopPair(false);
        }

        void BeginAttack(const uint64_t now, int slot)
        {
            gAtt = Attacker{};
            gAtt.st = AttState::kIntro;
            gAtt.slot = slot;
            gAtt.id = ++gNextId;
            gAtt.started = now;
            gAtt.introEnd = now + kIntroMs;
            gAtt.vicYaw = YawFromState(NetPlayers::BySlot(slot).stateNew);
            const uint16_t yawQ = QuantYaw(gAtt.vicYaw);
            const core::IntroByte bits = core::IntroBits(false, 0, false, false, 0);
#pragma pack(push, 1)
            struct IntroPayload { uint8_t bits, yawLo, yawHi; } ip{};
#pragma pack(pop)
            ip.bits = bits.raw;
            ip.yawLo = static_cast<uint8_t>(yawQ);
            ip.yawHi = static_cast<uint8_t>(yawQ >> 8);
            SendMex(static_cast<uint8_t>(slot), core::kIntro, gAtt.id,
                    reinterpret_cast<const uint8_t*>(&ip), sizeof ip);
            TO1_LOG("[pullout-bridge] INTRO to slot=%d id=%u", slot, gAtt.id);
        }

        void StartOutcome(const uint64_t now)
        {
            gAtt.st = AttState::kOut;
            gAtt.outAt = now;
            gAtt.outEnd = now + core::kOutMs;
            gAtt.blowAt = now + core::kBlowMs;
            gAtt.blowDone = false;
            SwapPair(gAtt.verdict == 1);
            TO1_LOG("[pullout-bridge] OUTCOME slot=%d %s", gAtt.slot,
                    gAtt.verdict == 1 ? "countered" : "downed");
        }

        void TickAttacker(const uint64_t now, bool trigger)
        {
            if (gAtt.st == AttState::kIdle) {
                if (!trigger || gVic.on || gVic.decided || !LocalFree())
                    return;
                const int slot = FindTarget();
                if (slot >= 0)
                    BeginAttack(now, slot);
                return;
            }

            const int slot = gAtt.slot;
            if (!PeerValid(slot) || !LocalFree()) {
                EndAttack("the victim is gone / we are busy", true);
                return;
            }

            switch (gAtt.st) {
            case AttState::kIntro:
                if (now >= gAtt.introEnd) {
                    gAtt.st = AttState::kDrag;
                    gAtt.dragEnd = now + core::kDragMs;
                    StartPair(1, slot, gAtt.id,
                             (static_cast<uint64_t>(net::session::MySlot()) << 24) | gAtt.id,
                             gAtt.vicYaw);
                    TO1_LOG("[pullout-bridge] DRAG slot=%d hand-off in %u ms",
                            slot, core::kDragMs);
                }
                break;
            case AttState::kDrag:
                if (!gAtt.camSent && now >= gAtt.started + core::kCameraMs) {
                    const uint8_t cam = static_cast<uint8_t>(core::kSpCamIndex);
                    SendMex(static_cast<uint8_t>(slot), core::kCamera, gAtt.id, &cam, 1);
                    BeginSpCam(1, gAtt.started);
                    gAtt.camSent = true;
                }
                if (now >= gAtt.dragEnd) {
                    gAtt.st = AttState::kWaitRes;
                    gAtt.resAt = now;
                }
                break;
            case AttState::kWaitRes:
                if (gAtt.verdict || now - gAtt.resAt >= core::kResultWaitMs)
                    StartOutcome(now);
                break;
            case AttState::kOut:
                if (!gAtt.blowDone && gAtt.verdict != 1 && now >= gAtt.blowAt) {
                    gAtt.blowDone = true;
                    const NetPlayer& p = NetPlayers::BySlot(slot);
                    const float netHp = p.stateNew.health;
                    SendDamage(static_cast<uint8_t>(slot),
                                core::FailDamage(netHp), true);
                }
                if (now >= gAtt.outEnd)
                    EndAttack(gAtt.verdict == 1 ? "countered" : "the victim was downed", true);
                break;
            case AttState::kIdle:
                break;
            }
        }

        void FeedPrompt()
        {
            if (!gVic.on && !gVic.decided) {
                net::ui::prompt_producer::NotePullout(-1, false, 0, 0);
                return;
            }
            net::ui::prompt_producer::NotePullout(
                gVic.slot, gVic.on, gVic.w.open, gVic.end);
        }

        void OnIntro(uint8_t sender, const uint8_t* body, uint8_t size)
        {
            if (size < 5 || gVic.on || gVic.decided)
                return;
            const int local = net::session::MySlot();
            if (local < 0 || sender >= kMaxNetPlayers ||
                sender == static_cast<uint8_t>(local) ||
                downed::IsDown() || engine::local_player::Health() <= 0.0f)
                return;
            const core::Bits bits = reinterpret_cast<const MexBody*>(body)->IntroBits();
            // Pounce / variant-a and grapple paths have no native pair/placement
            // bridge: accepting their window would fake a sequence we cannot play.
            if (bits.pounce || bits.grapple || bits.variant != 0)
                return;
            const uint64_t now = ClockMs();
            gVic = Victim{};
            gVic.on = true;
            gVic.slot = sender;
            gVic.id = reinterpret_cast<const MexBody*>(body)->id;
            gVic.started = now;
            gVic.end = now + core::kDragMs;
            gVic.shownAt = now;
            gVic.w = core::CounterWindow(gVic.end, gVic.shownAt);
            gVic.vicYaw = size >= 7
                ? DequantYaw(reinterpret_cast<const MexBody*>(body)->U16())
                : YawFromQuat(LOCATOR::GET_TRANSFORM(SID("player")).Rotation);
            StartPair(2, gVic.slot, gVic.id,
                     (static_cast<uint64_t>(sender) << 24) | gVic.id,
                     gVic.vicYaw);
            net::audio::pullout_sting::OnGrab(
                now, gVic.slot, VerifiedPuppetHandle(gVic.slot));
            TO1_LOG("[pullout-bridge] INTRO from slot=%u id=%u window %llu..%llu",
                    sender, gVic.id,
                    static_cast<unsigned long long>(gVic.w.open),
                    static_cast<unsigned long long>(gVic.w.close));
        }

        void OnResult(uint8_t sender, const uint8_t* body, uint8_t size)
        {
            if (gAtt.st == AttState::kIdle || gAtt.slot < 0 ||
                gAtt.slot != static_cast<int>(sender))
                return;
            const auto* m = reinterpret_cast<const MexBody*>(body);
            if (size < 5 || m->id != gAtt.id)
                return;
            gAtt.verdict = m->ResultOk() ? 1 : 2;
            TO1_LOG("[pullout-bridge] RES from slot=%u ok=%u rel=%u",
                    sender, m->ResultOk() ? 1u : 0u,
                    size >= 7 ? static_cast<unsigned>(m->U16()) : 0u);
        }

        void TickVictim(const uint64_t now, bool press)
        {
            if (!gVic.on && !gVic.decided)
                return;
            const int slot = gVic.slot;
            if ((gVic.on && !PeerValid(slot)) || downed::IsDown() ||
                engine::local_player::Health() <= 0.0f) {
                if (gVic.on) {
                    SendResult(static_cast<uint8_t>(slot), gVic.id, false,
                                static_cast<uint16_t>(gVic.press.relMs));
                }
                CancelSupine();
                ClearVictim(false);
                return;
            }

            if (gVic.on) {
                const core::PressResult r = core::Step(
                    now, gVic.w, press, now >= gVic.w.close, gVic.press);
                if (r == core::PressResult::kBurn) {
                    TO1_LOG("[pullout-bridge] counter pressed too early (burnt)");
                }
                else if (r == core::PressResult::kCounter ||
                         r == core::PressResult::kFail) {
                    const bool ok = r == core::PressResult::kCounter;
                    SendResult(static_cast<uint8_t>(slot), gVic.id, ok,
                                gVic.press.relMs);
                    gVic.on = false;
                    gVic.decided = true;
                    gVic.counter = ok;
                    gVic.outEnd = now + core::kOutMs;
                    gVic.counterHitAt = ok ? now + core::kBlowMs : 0;
                    SwapPair(ok);
                    if (ok)
                        BeginSupine(slot);
                    net::audio::pullout_sting::OnVerdict(now, ok);
                    // No victim-side fail-blow timestamp is replicated: use the
                    // bridge's authored kBlowMs (the attacker applies damage then).
                    net::audio::pullout_sting::OnOutcome(
                        now, ok, static_cast<float>(core::kBlowMs) / 1000.0f);
                    TO1_LOG("[pullout-bridge] RES %s slot=%d rel=%u",
                            ok ? "COUNTER" : "FAIL", slot, gVic.press.relMs);
                }
            }

            if (gVic.counter && !gVic.hitDone && gVic.counterHitAt &&
                now >= gVic.counterHitAt) {
                gVic.hitDone = true;
                SendDamage(static_cast<uint8_t>(slot), core::kCounterDamage, false);
            }
            if (gVic.decided && now >= gVic.outEnd)
                ClearVictim(false);
        }


} // namespace net::match::melee_pullout_bridge::detail
