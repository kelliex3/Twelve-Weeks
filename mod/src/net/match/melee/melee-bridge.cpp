// ported integration seams for the pure melee cores (see melee-bridge.hpp)

#include "net/match/melee/melee-bridge.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/online/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/anim/psync.hpp"
#include "net/anim/paired.hpp"
#include "gameplay/melee/camera/melee-camcont.hpp"
#include "gameplay/melee/drop/melee-drop.hpp"
#include "gameplay/melee/duel/melee-beat.hpp"
#include "gameplay/melee/drop/melee-autodraw.hpp"
#include "gameplay/armor.hpp"
#include "gameplay/melee/hit/melee-hitfx.hpp"
#include "gameplay/melee/env/melee-npcwind.hpp"
#include "gameplay/diag/pairtest.hpp"
#include "gameplay/melee/env/melee-pace.hpp"
#include "gameplay/melee/env/melee-stagger.hpp"
#include "net/game/net-engine.hpp"
#include "net/game/net-replication.hpp"
#include "net/match/melee/hit-rel.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/melee/melee-pullout-bridge.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/audio/vox/vox-effort.hpp"
#include "sid/sid-name.hpp"
#include "gameplay/melee/dodge/melee-dodge.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-contact.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "gameplay/melee/dodge/dcounter-core.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-stance.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/hit/melee-hit-react.hpp"
#include "gameplay/melee/dodge/melee-qte.hpp"
#include "gameplay/melee/duel/melee-exchange.hpp"
#include "gameplay/melee/mv3/mv3-glue.hpp"
#include "gameplay/melee/env/melee-tell.hpp"
#include "gameplay/melee/take/wpnbreak.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace net::match::melee_bridge {

    namespace {

        uint64_t ClockMs()
        {
            const double ms = ::engine::frame::NowMs();
            return ms > 0.0 ? static_cast<uint64_t>(ms) : 0ull;
        }

        void Log(const char* text)
        {
            if (text)
                TO1_LOG("[melee-bridge] %s", text);
        }

        uint8_t LocalSlot8()
        {
            const int s = net::session::MySlot();
            return s < 0 ? 255u : static_cast<uint8_t>(s);
        }

        // Every reserved melee payload goes out through the same event channel the low opcodes
        // use; SendEventRaw also feeds net-direct's cross-path dedupe / low-latency copy.
        void Send(NetEventType type, const void* body, uint8_t len,
                  uint8_t dest = kBroadcastSlot)
        {
            net::session::SendEventRaw(static_cast<uint8_t>(type), body, len, dest);
        }

        // The reliable-hit payload is the mod's PlayerDamageEvent. Re-entering HandleNetEvent
        // with the plain opcode runs the full receive path (hit bookkeeping, stings, music
        // inputs, lethal claim and FireAttack) instead of duplicating it here. TAKEDAMAGE is
        // not one of the reserved opcodes, so this does not recurse into melee_bridge::OnEvent.
        void ApplyHitPayload(uint8_t from, const uint8_t hit[0x16])
        {
            if (from < kMaxNetPlayers)
                net::replication::HandleNetEvent(from, static_cast<uint8_t>(NEVT_TAKE_DAMAGE),
                                                 hit, 0x16);
        }

        // Puppet reaction clips are keyed by sid (the ext's MhrAnimate). anim::AnimateFrom only
        // takes a name, so write the same two-entry script array here and call animate_ directly.
        uint64_t AnimateSid(uint64_t entity, uint64_t sid, float blend, float phase)
        {
            if (!entity || !sid)
                return ~0ULL;
            const uint64_t arr = MEMORY::ALLOC_ARRAY(16, 2, 1);
            if (!arr || arr == ~0ULL || !::engine::ptr::Readable(static_cast<uintptr_t>(arr), 8))
                return ~0ULL;
            uint64_t* tab = *reinterpret_cast<uint64_t**>(static_cast<uintptr_t>(arr));
            if (!tab || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(tab), 16))
                return ~0ULL;
            uint8_t* e0 = reinterpret_cast<uint8_t*>(tab[0]);
            uint8_t* e1 = reinterpret_cast<uint8_t*>(tab[1]);
            if (!e0 || !e1
                || ::engine::anim::AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), e0, 16)
                || ::engine::anim::AllocEntryBad(reinterpret_cast<void*>(static_cast<uintptr_t>(arr)), e1, 16))
                return ~0ULL;
            const int32_t kBlend = 28, kPhase = 58;
            std::memcpy(e0, &kBlend, 4);
            std::memcpy(e0 + 8, &blend, 4);
            std::memcpy(e1, &kPhase, 4);
            std::memcpy(e1 + 8, &phase, 4);
            return DC::Call<"animate_">(entity, sid, arr);
        }

        uint64_t BodyOf(uint8_t slot)
        {
            if (slot == 255)
                return SID("player");
            if (slot >= kMaxNetPlayers)
                return 0;
            return NetPlayers::BySlot(slot).npcSid;
        }

        // The ext's MhrStop: stop-animating(entity, ANIM_LAYER, blend, sid, 0). A blend of
        // exactly 0 drops the layer state (the ext's crash note), so floor it at 0.10 s.
        void StopSid(uint64_t entity, uint64_t sid, float blendSec)
        {
            if (!entity || !sid)
                return;
            if (blendSec < 0.10f)
                blendSec = 0.10f;
            ANIMATION::STOP_ANIMATING(entity, 2u /* ANIM_LAYER */, blendSec, sid, 0u);
        }

        // ---- hitrel -----------------------------------------------------------------------
        // The reliable body is sent as NEVT_HIT_REL; the non-capable fallbacks reuse the mod's
        // plain event opcodes so a 4-slot mod client and an ext client stay interoperable.
        // Armour / molotov payload decoders are still gated (no native producer for either).
        class HitRelBridge final : public net::match::hitrel::Sink {
        public:
            uint64_t NowMs() override { return ClockMs(); }
            bool InMatch() override { return net::match::liveness::Live(); }
            bool PeerActive(uint8_t slot) override
            {
                return slot < kMaxNetPlayers && static_cast<int>(slot) != net::session::MySlot()
                    && NetPlayers::BySlot(slot).Exists();
            }
            uint8_t LocalSlot() override { return LocalSlot8(); }
            void SendWire(uint8_t dest, const uint8_t* msg, uint8_t len) override
            {
                Send(NEVT_HIT_REL, msg, len, dest);
            }
            void SendPlainHit(uint8_t dest, const uint8_t hit[0x16]) override
            {
                Send(NEVT_TAKE_DAMAGE, hit, 0x16, dest);
            }
            void SendPlainArmor(uint8_t dest, const uint8_t armor[11]) override
            {
                Send(NEVT_ARMOR_HIT, armor, 11, dest);
            }
            void SendPlainBurst(uint8_t, const uint8_t*, uint8_t) override {} // no molotov opcode
            void ApplyHit(uint8_t from, const uint8_t hit[0x16]) override
            {
                ApplyHitPayload(from, hit);
            }
            void ApplyArmor(uint8_t from, const uint8_t armor[11]) override
            {
                // the ext armour owner: pools, HUD / FX, the broadcast
                gameplay::armor::HitRecv(from, armor, 11);
            }
            void ApplyBurst(uint8_t, const uint8_t*, uint8_t) override {} // ext burst decoder not ported
            void Log(const char* text) override { melee_bridge::Log(text); }
        };

        // ---- dodge ------------------------------------------------------------------------
        // The three messages are the ext's exact bytes: 0x97 [u8 kind][u8 wcls1][u8 wcls2],
        // 0x99 [u8 immune|heavy][u8 dir][u64 clip sid LE], 0x98 empty. The pure core only tracks
        // the armed bit / immune bit / dir / sid, so the two class bytes stay 0 until a local
        // swing-class producer lands (peers read buf[0] only).
        class DodgeBridge final : public gameplay::melee_dodge::Sink {
        public:
            void SendSwing(uint8_t dest) override
            {
                const uint8_t body[3] = { 0, 0, 0 };
                Send(NEVT_DODGE_SWING, body, sizeof body, dest);
            }
            void SendPress(uint8_t dest, uint8_t immune, uint8_t dir, uint64_t clipSid) override
            {
                uint8_t body[10] = {};
                body[0] = immune;
                body[1] = dir;
                for (int i = 0; i < 8; ++i)
                    body[2 + i] = static_cast<uint8_t>(clipSid >> (8 * i));
                Send(NEVT_DODGE_PRESS, body, sizeof body, dest);
            }
            void SendResult(uint8_t dest) override
            {
                const uint8_t body[1] = { 0 };
                Send(NEVT_DODGE_RES, body, sizeof body, dest);
            }
            void SwingDodged(int slot) override
            {
                (void)slot;
                gameplay::melee_duel_sptl::DtailMiss("the victim told us our swing was dodged");
            }

            void ReplayBlow(const gameplay::melee_dodge::HeldBlow& blow) override
            {
                // Grace ended with no dodge: the held contact goes down the same engine damage
                // path a live hit uses, then the swing is resolved so its window closes.
                if (blow.slot < 0 || blow.slot >= kMaxNetPlayers || !blow.me || !blow.attacker)
                    return;
                net::engine::FireAttack(blow.me, blow.attacker, blow.weapon, blow.ammo,
                                        blow.damage);
                gameplay::melee_dodge::NoteSwingLanded(blow.slot, ClockMs());
            }
            void Log(const char* text) override { melee_bridge::Log(text); }
        };

        // ---- hit reactions -----------------------------------------------------------------
        // Is that reaction clip resident here? (ext mdg_clip_len(sid) > 0.2 s)
        bool PoolClipLoaded(uint64_t sid)
        {
            const char* n = sid ? ::engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
            return n && ::engine::anim::Len(SID("player"), n) > 0.2f;
        }

        class HitReactBridge final : public gameplay::melee_hit_react::Sink {
        public:
            uint64_t NowMs() override { return ClockMs(); }
            // The SP clip table (melee_hitreact_rm.h) is private / unported, so we cannot pick a
            // reaction of our own. A peer's 0x9A still carries a real clip sid, which the receive
            // path below animates on its puppet.
            bool PickClip(const gameplay::melee_hit_react::Blow& blow, int strength,
                          bool twoHanded, uint64_t avoidSid, uint64_t* sidOut,
                          uint16_t* cutMsOut, int* strengthOut) override
            {
                if (!sidOut || !cutMsOut || !strengthOut)
                    return false;
                // the announced swing's angle, from the pair's swing clip name
                // (the ext's g_mdg.sw[slot].cls); the hand is not carried yet.
                int ang = gameplay::melee_dodge::LastSwingClass();   // the announced swing, -1 none
                int hand = gameplay::melee_dodge::LastSwingHand();    // measured hand only, -1 unknown
                if (ang < 0) {
                    // no live announce: the pair's swing clip name still names the angle
                    const int r = gameplay::melee_duel::RowOf(net::anim::paired::Get().move);
                    const char* sw = r >= 0 ? gameplay::melee_duel::RowSwingName(r) : nullptr;
                    if (sw && std::strstr(sw, "horizontal")) ang = 0;
                    else if (sw && std::strstr(sw, "downward")) ang = 1;
                    else if (sw && std::strstr(sw, "upward")) ang = 2;
                }
                static uint32_t roll;
                int used = strength;
                const int k = gameplay::melee_hit_react::PickPoolClip(
                    blow.dir, strength, twoHanded ? 1 : 0, ang, hand, avoidSid, roll++,
                    &PoolClipLoaded, &used);
                if (k < 0)
                    return false;
                *sidOut = gameplay::melee_hit_react::PoolSidOf(k);
                if (!*sidOut)
                    return false;
                *cutMsOut = gameplay::melee_hit_react::kCutMs[std::clamp(used, 0, 2)];
                *strengthOut = used;
                return true;
            }
            // ext mdg_clip_len(sid) always asks the player's body for the clip length;
            // the core's ExitMsOf then applies the ext exit rule.
            float ClipLenMs(uint64_t sid) override
            {
                const char* n = sid ? ::engine::sid::Name(static_cast<StringId64>(sid)) : nullptr;
                return n ? ::engine::anim::Len(SID("player"), n) * 1000.0f : 0.0f;
            }
            void PlayLocalReaction(uint64_t sid, uint16_t, int) override
            {
                AnimateSid(SID("player"), sid, 0.10f, 0.0f);
            }
            void StopLocalReaction(uint64_t sid, float blendSec) override
            {
                StopSid(SID("player"), sid, blendSec);
            }
            void PlayPuppetReaction(uint8_t slot, uint64_t sid, uint16_t, uint64_t) override
            {
                const uint64_t body = BodyOf(slot);
                if (body)
                    AnimateSid(body, sid, 0.10f, 0.0f);
            }
            void StopPuppetReaction(uint8_t slot, uint64_t sid, float blendSec) override
            {
                const uint64_t body = BodyOf(slot);
                if (body)
                    StopSid(body, sid, blendSec);
            }
            void PainSound(uint8_t slot, int strength, bool sharp) override
            {
                static const char* const SH[3] = {
                    "vox-eff-gen-fight-take-sml-shrp", "vox-eff-gen-fight-take-med-shrp",
                    "vox-eff-gen-fight-take-med-shrp" };
                static const char* const BL[3] = {
                    "vox-eff-gen-fight-take-face", "vox-eff-gen-fight-take-face",
                    "vox-eff-gen-fight-take-lrg-blnt" };
                const uint64_t body = BodyOf(slot);
                static uint64_t last[kMaxNetPlayers] = {};
                const int i = slot < kMaxNetPlayers ? slot : 0;
                const uint64_t now = ClockMs();
                if (!body || ::engine::flag::Present("t2r-no-melee-pain-vox.txt")
                    || (last[i] && now - last[i] < 350))
                    return;
                last[i] = now;
                const int s = std::clamp(strength, 0, 2);
                net::audio::effort::SayEffort(body, sharp ? SH[s] : BL[s],
                                              net::audio::effort::core::Kind::kPain);
            }
            void Punch(uint8_t slot, int strength) override
            {
                // ext mhr_punch_at: the SP punch event on the victim's head joint. A head that
                // took a punch in the last 1.5 s alternates to the breaker variant (one event
                // instance per emitter swallows the next blow inside its tail).
                const uint64_t body = BodyOf(slot);
                if (!body) return;
                static uint64_t lastEnt = 0, lastMs = 0;
                static int alt = 0;
                const uint64_t now = ClockMs();
                const char* pn = strength >= 2 ? "sfx-unarmed-finisher-face-skin" : "sfx-unarmed-hit-face-skin";
                if (strength < 2 && body == lastEnt && now - lastMs < 1500) { alt ^= 1; if (alt) pn = "sfx-unarmed-breaker-face-skin"; }
                else alt = 0;
                lastEnt = body; lastMs = now;
                AUDIO::PLAY_SOUND_AT_JOINT(SID(pn), body, SID("headb"), 0, 0);
            }
            void HitFxConfirm(uint8_t) override {}  // blade / blunt FX confirm needs the contact FX
            bool PredBlocked(uint8_t slot) override
            {
                // the peer's down / paired-move state forbids a predicted reaction
                if (slot >= kMaxNetPlayers) return true;
                if (NetPlayers::BySlot(slot).dead) return true;
                if (net::match::downed::PeerState(slot) != net::match::downed::kStateUp) return true;
                if (net::anim::psync::BusySlot(slot)) return true;
                if (gameplay::melee_dodge::SlotImmune(slot, ClockMs())) return true;   // its dodge is known
                return false;
            }
            float RttMs(uint8_t slot) override
            {
                if (slot >= kMaxNetPlayers)
                    return 0.0f;
                const int ms = NetPlayers::BySlot(slot).PingMs();
                return ms > 0 ? static_cast<float>(ms) : 0.0f;
            }
            void SendWire(const uint8_t body[gameplay::melee_hit_react::kMessageSize]) override
            {
                Send(NEVT_HITREACT2, body, gameplay::melee_hit_react::kMessageSize);
            }
            void Log(const char* text) override { melee_bridge::Log(text); }
        };

        // ---- exchange ----------------------------------------------------------------------
        class ExchangeBridge final : public gameplay::melee_exchange::Sink {
        public:
            uint64_t NowMs() override { return ClockMs(); }
            uint8_t LocalSlot() override { return LocalSlot8(); }
            float OnewayMs(uint8_t slot) override
            {
                if (slot >= kMaxNetPlayers)
                    return 0.0f;
                const int rtt = NetPlayers::BySlot(slot).PingMs();
                return rtt > 0 ? static_cast<float>(rtt) * 0.5f : 0.0f;
            }
            uint16_t TellTc(int wcls, uint16_t authored) override
            {
                return gameplay::melee_tell::Tc(wcls, authored);
            }
            // MQF_QTE while a QTE runs (the forced bit is not tracked by the core).
            static bool AnyQte()
            {
                for (uint32_t s = 0; s < gameplay::melee_qte::kMaxPeers; ++s)
                    if (gameplay::melee_qte::Active(s)) return true;
                return false;
            }
            uint16_t QteFlags() override { return AnyQte() ? 1 : 0; }
            uint16_t QtePressOffset() override { return 0; }   // the core does not expose the press offset
            uint8_t QteCap() override { return AnyQte() ? 1 : 0; }
            bool PredBlocked(uint8_t slot) override
            {
                if (slot >= kMaxNetPlayers) return true;
                if (NetPlayers::BySlot(slot).dead) return true;
                if (net::match::downed::PeerState(slot) != net::match::downed::kStateUp) return true;
                if (net::anim::psync::BusySlot(slot)) return true;
                if (gameplay::melee_dodge::SlotImmune(slot, ClockMs())) return true;   // its dodge is known
                return false;
            }
            void Send(uint8_t dest, const uint8_t* body, uint8_t len) override
            {
                melee_bridge::Send(NEVT_MEX, body, len, dest);
            }
            void Log(const char* text) override { melee_bridge::Log(text); }
            void PlayFreeSwing() override { ::engine::pad::Press("melee-attack", 40); }
            void FireSwing() override { ::engine::pad::Press("melee-attack", 40); }
            void ReplayHit(uint8_t) override {} // the engine-held contact replay needs the contact hook
            void PlayMiss() override {}         // the attacker's stumble / momentum needs that hook too
            void BeginQte(uint8_t) override {}  // QTE system not ported
            void EndQte() override {}
        };

        // melee-dodge's window narrowing: the exchange / duel cores are pure and already feed
        // their window ends from their own wire / lifecycle state. The geometry callback reads
        // the peer puppet's net pose and our own body (no raw engine memory).
        int ExchangeWindowEnd(int slot, uint64_t* end)
        {
            return gameplay::melee_exchange::WindowEnd(static_cast<uint8_t>(slot), end);
        }

        int DuelWindowEnd(int slot, uint64_t nowMs, uint64_t swingMs, uint64_t* end)
        {
            return gameplay::melee_duel::WindowEnd(slot, nowMs, swingMs, end);
        }

        // MdgGeomOk's producer: the peer puppet's net pose vs our own body.
        bool DodgeGeometry(int slot, uint64_t nowMs, bool loose, float* dist)
        {
            if (slot < 0 || slot >= kMaxNetPlayers) return false;
            const NetPlayer& p = NetPlayers::BySlot(slot);
            if (!p.IsActiveRemote() || !p.npcSid || p.dead) return false;
            const Transform pt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(p.npcSid));
            const Transform mt = LOCATOR::GET_TRANSFORM(SID("player"));
            if (!std::isfinite(pt.Position.x) || !std::isfinite(mt.Position.x)) return false;
            gameplay::melee_dodge::Pose self;
            self.pos[0] = mt.Position.x; self.pos[1] = mt.Position.y; self.pos[2] = mt.Position.z;
            self.rot[0] = mt.Rotation.x; self.rot[1] = mt.Rotation.y; self.rot[2] = mt.Rotation.z; self.rot[3] = mt.Rotation.w;
            gameplay::melee_dodge::Pose peer;
            peer.pos[0] = pt.Position.x; peer.pos[1] = pt.Position.y; peer.pos[2] = pt.Position.z;
            peer.rot[0] = pt.Rotation.x; peer.rot[1] = pt.Rotation.y; peer.rot[2] = pt.Rotation.z; peer.rot[3] = pt.Rotation.w;
            return gameplay::melee_dodge::GeometryOk(self, peer,
                gameplay::melee_dodge::SwingMs(slot), nowMs, loose, dist);
        }

        // A START began our victim half: the pair fields come from the row and
        // the halves start here, so the timeline only drives later segments.
        void OnVictimStart(uint64_t move)
        {
            const int cd = gameplay::melee_duel_parry::CdPairOfMove(move);
            if (cd < 0) return;
            const auto& p = gameplay::ctxdown::At(cd);
            net::anim::paired::SetSegments(p.nseg);
            for (int i = 0; i < p.nseg && i < 8; ++i) {
                net::anim::paired::SetSegClip(i, SID(p.seg[i].att), SID(p.seg[i].vic));
                net::anim::paired::SetSegSpd(i, p.seg[i].spd);
                net::anim::paired::SetSegCut(i, p.seg[i].cut);
            }
            net::anim::paired::SetCurSeg(0);
            // the start glide eases with the smoothstep; the attacker's hit-stop is
            // the victim lag capped at 50 ms (ext ahold, unless opted out)
            for (int i = 0; i < p.nseg && i < 8; ++i)
                net::anim::paired::SetSegLen(i, gameplay::ctxdown::SegLen(cd, i));
            net::anim::paired::SetDrive(0.0f, false);
            net::anim::paired::SetAhold(::engine::flag::Present("t2r-duel-no-hitstop.txt")
                ? 0.0f : std::fmin(net::anim::paired::Get().vlag, 0.05f));
            net::anim::paired::NoteAholdArmed();
            net::anim::paired::SetVholdSeg(p.nseg > 1 && gameplay::dcounter::core::Seg0Hold(p.kind, p.nseg));
            net::anim::paired::SetVlag(gameplay::ctxdown::VicLagOf(p));
            if (p.nseg > 0)
                net::anim::paired::SetHalfSids(SID(p.seg[0].att), SID(p.seg[0].vic));
            net::anim::paired::ComputeVictimHold();
            // ext: a finisher intro on a late screen plays from phase 0 at a catch-up rate.
            if (gameplay::ctxdown::MfIntroOf(p)) {
                const float finSeg0 = gameplay::ctxdown::SegLen(cd, 0) * 1000.0f;
                const auto& ps = net::anim::paired::Get();
                if (finSeg0 > 0.0f && static_cast<float>(ps.sentMs) < finSeg0 - 1.0f) {
                    const float skip = static_cast<float>(ps.skipMs);
                    const float finLate = skip < finSeg0 - 50.0f ? skip : finSeg0 - 50.0f;
                    net::anim::paired::SetILate(finLate);
                    const float r = finLate >= 10.0f ? finSeg0 / (finSeg0 - finLate) : 1.0f;
                    net::anim::paired::SetIRate(r > 1.35f ? 1.35f : r > 1.0f ? r : 0.0f);
                }
            }
            net::anim::paired::ApplySegSpeed();
            net::anim::paired::StartHalves();
        }

        bool g_installed = false;

        // The installed sinks live at namespace scope so the local-producer entry points below
        // can reuse them (they are stateless adapters, same objects Install() registers).
        HitRelBridge    s_hitrel;
        DodgeBridge     s_dodge;
        HitReactBridge  s_hitreact;
        ExchangeBridge  s_exchange;

    } // namespace

    void Install()
    {
        if constexpr (!kEnabled)
            return;
        if (g_installed)
            return;

        gameplay::melee_dodge::WindowOverrides windows;
        windows.exchange = &ExchangeWindowEnd;
        windows.duel = &DuelWindowEnd;
        windows.geometry = &DodgeGeometry;
        net::match::hitrel::SetSink(&s_hitrel);
        gameplay::melee_dodge::SetSink(&s_dodge);
        gameplay::melee_dodge::SetWindowOverrides(windows);
        gameplay::melee_hit_react::SetSink(&s_hitreact);
        {
            net::anim::psync::Callbacks cb;
            cb.victimStart = &OnVictimStart;
            net::anim::psync::SetCallbacks(cb);
        }
        gameplay::melee_exchange::SetSink(&s_exchange);
        g_installed = true;
        melee_bridge::Log("melee sinks installed (wire/hit/dodge live; clip table/QTE/MV3/PSYNC gated)");
    }

    void OnLocalMeleeSwing()
    {
        if (!g_installed)
            return;
        // Announce our swing on the ext's 0x97 byte so peers open their dodge window. This is
        // in addition to the mod's NEVT_PLAYER_MELEE_ATTACK (which still drives the melee
        // animation); the two are different wires and neither renumbers a low event.
        s_dodge.SendSwing(kBroadcastSlot);
    }

    void OnLocalHit(uint8_t victimSlot, const uint8_t damage[0x16])
    {
        if (!damage)
            return;
        if (!g_installed) {
            // Boot ordering / dormant gate: keep the plain send the hook used before this bridge.
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_TAKE_DAMAGE),
                                       damage, 0x16, victimSlot);
            return;
        }
        if (victimSlot >= kMaxNetPlayers)
            return;
        uint8_t hit[0x16];
        std::memcpy(hit, damage, sizeof hit);
        net::match::hitrel::SendHit(hit, sizeof hit, victimSlot);

        // DUEL PIN: our duel blow landing on the partner may start a PIN when a wall is
        // behind the victim (the wall probe is async; melee_duel_pin::Tick reads it).
        if (gameplay::melee_duel::Active() && gameplay::melee_duel::State().slot == static_cast<int>(victimSlot)) {
            const uint64_t vh = NetPlayers::BySlot(victimSlot).npcSid;
            if (vh) {
                const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(vh));
                const Transform mt = LOCATOR::GET_TRANSFORM(SID("player"));
                if (std::isfinite(vt.Position.x) && std::isfinite(mt.Position.x)) {
                    const float vl[3] = { vt.Position.x, vt.Position.y, vt.Position.z };
                    const float me[3] = { mt.Position.x, mt.Position.y, mt.Position.z };
                    const uint64_t wpn = net::engine::GetPlayerWeaponId(NetPlayers::LocalPtr());
                    namespace bb = net::match::bloodbuild::core;
                    int set = 0;
                    switch (bb::MeleeClassOf(bb::BaseWeapon(wpn))) {
                    case bb::k1HBlunt: set = 1; break;
                    case bb::k1HBlade: set = 2; break;
                    case bb::k2HBlunt: set = 3; break;
                    case bb::kMachete: set = 2; break;
                    default: set = bb::IsKnife(wpn) ? 4 : 0; break;
                    }
                    gameplay::melee_duel_pin::Contact(ClockMs(), set, victimSlot, vh, vl, me);
                }
            }
        }
    }

    void Tick()
    {
        if (!g_installed)
            return;
        const uint64_t now = ClockMs();

        // The raw dodge bit is the local press producer (ext mdg_start). The engine still plays
        // its own dodge on the same bit; the core mirrors it, opens the peer-swing window and
        // sends 0x99. clipSid is 0: the contextual clip table is not ported (the ext's ps49
        // buffered-press path sends the same immune/dir pair with a zero clip).
        static bool s_dodgeHeld = false;
        const bool held = net::session::IsRunning() && net::match::liveness::Live()
                       && ::engine::pad::DodgeHeld();
        if (held && !s_dodgeHeld)
            gameplay::melee_dodge::Press(now, gameplay::melee_dodge::kFront, 0);
        s_dodgeHeld = held;

        net::match::hitrel::Tick();
        gameplay::armor::Tick();
        gameplay::melee_dodge::Tick(now);
        {
            // the placed locator of the pair's attacker body (ext att_last):
            // the timeline's filter for a puppet, our own body's locator for us
            const auto& ps = net::anim::paired::Get();
            float l8[8];
            if (ps.role) {
                if (ps.att == net::session::MySlot()) {
                    const Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
                    if (std::isfinite(t.Position.x)) {
                        l8[0] = t.Position.x; l8[1] = t.Position.y; l8[2] = t.Position.z; l8[3] = 1.0f;
                        l8[4] = t.Rotation.x; l8[5] = t.Rotation.y;
                        l8[6] = t.Rotation.z; l8[7] = t.Rotation.w;
                        net::anim::paired::SetAttLast(l8);
                    }
                } else if (ps.att >= 0 && gameplay::melee_duel_tl::PlacedLocator(ps.att, l8)) {
                    net::anim::paired::SetAttLast(l8);
                }
            }
        }
        // a duel -hit pair's victim half runs at MDU_REACT_RATE
        net::anim::paired::SetVRate(
            gameplay::melee_duel::RowOf(net::anim::paired::Get().move) >= 0
                ? gameplay::melee_duel::kReactRate : 0.0f);
        gameplay::melee_dodge::HeldTick(now, net::match::liveness::Live());
        gameplay::melee_hit_react::Tick();
        gameplay::melee_hit_react::WpTick(ClockMs());
        gameplay::melee_exchange::Tick(now, false);
    }

    void OnEvent(uint8_t sender, uint8_t type, const uint8_t* data, uint8_t size)
    {
        if (!g_installed || !data)
            return;
        const uint64_t now = ClockMs();
        switch (static_cast<NetEventType>(type)) {
        case NEVT_HIT_REL:
            net::match::hitrel::Receive(sender, data, size);
            break;
        case NEVT_DODGE_SWING:
            // a tell (buf[0] bit 7) is the NPC windup, not a swing announce
            if (gameplay::melee_npcwind::RecvTell(sender, data, size))
                break;
            gameplay::melee_dodge::RecvSwing(sender, now, data, size);
            // v5-mdraw TRIGGER 1: a peer's swing reached us - the victim's own client
            // draws the melee weapon it carries (ext melee_duel.c mdu_recv -> mad_note).
            gameplay::melee_autodraw::Note(static_cast<int>(sender), "a duel swing arrived");
            break;
        case NEVT_DODGE_PRESS:
            gameplay::melee_dodge::RecvPress(sender, now, data, size);
            break;
        case NEVT_DODGE_RES:
            gameplay::melee_dodge::RecvResult(sender, now, data, size);
            break;
        case NEVT_HITREACT2:
            gameplay::melee_hit_react::Receive(sender, data, size);
            break;
        case NEVT_MEX: {
            // melee_beat family-5 ops BQO_* (15..17) on MSG_MEX (beat::Recv is
            // always fed, matching the pre-bridge behaviour).
            gameplay::melee_beat::Recv(sender, data, size);
            // The ext multiplexes into MSG_MEX family 5: duel-parry CLAIM (6),
            // duel-pin ops (7..10), pull-out QTE (11..14). Everything else is the
            // exchange window.
            if (size >= 2 && data[0] == 5) {
                const uint8_t op = data[1];
                if (op <= 5) {
                    // duel ops: LATE 0, ENGAGE 1, SWING 2, END 3, BREAK 4, PLAIN 5
                    if (!gameplay::melee_duel::Recv(sender, data, size))
                        gameplay::melee_exchange::Receive(sender, data, size);
                }
                else if (op == 6)
                    gameplay::melee_duel_parry::Recv(sender, static_cast<int>(op), data, size);
                else if (op >= 7 && op <= 10)
                    gameplay::melee_duel_pin::Recv(sender, data, size);
                else if (op >= 11 && op <= 14)
                    net::match::melee_pullout_bridge::OnEvent(sender, data, size);
                else
                    gameplay::melee_exchange::Receive(sender, data, size);
            } else {
                gameplay::melee_exchange::Receive(sender, data, size);
            }
            break;
        }
        case NEVT_ARMOR_HIT:
            // MSG_ARMOR_HIT 0x4A: [u8 victim][u8 piece][u8 broke][f32 absorbed][f32 left]
            gameplay::armor::HitRecv(sender, data, size);
            break;
        case NEVT_ARMOR:
            // MSG_ARMOR 0x42: [f32 total][f32 helmet][f32 vest]
            gameplay::armor::ArmorRecv(sender, data, size);
            break;
        case NEVT_PAIRTEST:   // MSG_PAIRTEST: the dev paired-move test harness
            gameplay::pairtest::Recv(sender, data, size);
            break;
        case NEVT_MV3:
            // MSG_MV3: the rollback netcore's own packets (inputs / snapshots / control).
            // mv3-glue owns the netcore instance and its Mv3nIo callbacks.
            gameplay::mv3_glue::Recv(sender, data, size);
            break;
        case NEVT_MOWN:
            gameplay::melee_drop::Recv(sender, data, size);
            break;
        case NEVT_WPNBREAK:
            gameplay::wpnbreak::Recv(sender, data, size);
            break;
        case NEVT_PSYNC:
            // ext MSG_PSYNC 0x4B: full paired-move wire lifecycle.
            net::anim::psync::Recv(sender, data, size);
            break;
        default:
            break;
        }
    }

    void Reset()
    {
        if (!g_installed)
            return;
        net::match::hitrel::Reset(true);
        gameplay::melee_dodge::Reset();
        gameplay::melee_duel::Reset();
        gameplay::melee_tell::Reset();
        gameplay::melee_hit_react::Reset();
        gameplay::melee_exchange::OnLeftMatch();
        net::match::melee_pullout_bridge::Reset();
        net::anim::psync::Reset();
        gameplay::melee_stagger::Reset();
        gameplay::melee_pace::Reset();
        gameplay::melee_hitfx::Reset();
        gameplay::melee_autodraw::Reset();
        gameplay::melee_beat::Reset();
        gameplay::melee_camcont::Reset();
        gameplay::melee_drop::Reset();
        gameplay::melee_duel_contact::Reset();
        gameplay::melee_duel_parry::Reset();
        gameplay::melee_duel_pin::Reset();
        gameplay::melee_duel_stance::Reset();
        gameplay::melee_duel_tl::Reset();
    }

    bool Installed() noexcept { return g_installed; }

} // namespace net::match::melee_bridge
