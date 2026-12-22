// ported integration seams for the pure melee cores (see melee-bridge.hpp)

#include "net/match/weapons/explosives2013.hpp"
#include "engine/core/math.hpp"
#include "net/protocol/features/melee-bridge.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/input/pad/pad.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/protocol/features/psync.hpp"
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
#include "net/game/session/net-engine.hpp"
#include "net/game/replication/net-replication.hpp"
#include "net/protocol/features/hit-rel.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/presentation/bloodbuild.hpp"
#include "net/audio/bladesfx.hpp"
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
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/dodge/melee-qte.hpp"
#include "gameplay/melee/duel/melee-exchange.hpp"
#include "gameplay/melee/env/melee-pace.hpp"
#include "gameplay/melee/mv3/mv3-glue.hpp"
#include "gameplay/melee/env/melee-tell.hpp"
#include "net/protocol/features/wpnbreak.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace net::match::melee_bridge {

    namespace {

        uint64_t ClockMs()
        {
            const double ms = ::engine::frame::Ms();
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

        // Puppet reaction clips are keyed by sid (the ext's MhrAnimate): the engine's
        // own animate_ seam, which fills the blend-in / phase parameter array.
        uint64_t AnimateSid(uint64_t entity, uint64_t sid, float blend, float phase)
        {
            if (!entity || !sid)
                return ~0ULL;
            return ::engine::anim::AnimateFromSid(entity, sid, blend, phase);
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
            uint64_t Ms() override { return ClockMs(); }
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
            void SendPlainBurst(uint8_t dest, const uint8_t* buf, uint8_t len) override
            {
                if (!buf || len < sizeof(BombBurstMsg)) return;
                Send(NEVT_BOMB_BURST, buf, len, dest);
            }
            void ApplyHit(uint8_t from, const uint8_t hit[0x16]) override
            {
                ApplyHitPayload(from, hit);
            }
            void ApplyArmor(uint8_t from, const uint8_t armor[11]) override
            {
                // the ext armour owner: pools, HUD / FX, the broadcast
                gameplay::armor::HitRecv(from, armor, 11);
            }
            void ApplyBurst(uint8_t from, const uint8_t* buf, uint8_t len) override
            {
                if (!buf || len < sizeof(BombBurstMsg)) return;
                BombBurstMsg m{};
                std::memcpy(&m, buf, sizeof m);
                net::match::explosives2013::NoteRemoteBurst(from, m.pos, m.projectileSid);
            }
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
            uint64_t Ms() override { return ClockMs(); }
            // The reaction pool is in gameplay/melee-hit-react.cpp (PickPoolClip); a peer's
            // 0x9A still carries a real clip sid, which the receive path animates on its
            // puppet.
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
            // The deferred blade / blunt cut: recorded when the reaction is predicted,
            // played when the victim's HITREACT2 confirms the blow landed (ext bfx_defer /
            // bfx_confirm).
            struct BfxPend { uint8_t slot = 0xff; uint64_t ent = 0, ms = 0; bool sharp = false; };
            BfxPend g_bfx;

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
                if (slot < kMaxNetPlayers)
                    g_bfx = BfxPend{ slot, body, now ? now : 1, sharp };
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
            void HitFxConfirm(uint8_t slot) override
            {
                if (g_bfx.slot != slot || !g_bfx.ms) return;
                const uint64_t now = ClockMs();
                const uint64_t ent = BodyOf(slot);
                if (now - g_bfx.ms >= 900 || ent != g_bfx.ent) { g_bfx = BfxPend{}; return; }
                if (g_bfx.sharp)
                    net::audio::bladesfx::CuePlay(BC_M_TORSO,
                        net::audio::bladesfx::Master(), ent, nullptr,
                        "blade fx confirmed");
                net::match::bloodbuild::NoteMeleeBlow(static_cast<int>(slot),
                    g_bfx.sharp);
                TO1_LOG("[MELEE] hit fx confirmed on slot %u (%s) %llu ms after the contact\n",
                    slot, g_bfx.sharp ? "blade" : "blunt",
                    static_cast<unsigned long long>(now - g_bfx.ms));
                g_bfx = BfxPend{};
            }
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
            uint64_t Ms() override { return ClockMs(); }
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
            void ReplayHit(uint8_t) override
            {
                if (m_heldSlot < 0) return;
                const uint64_t now = ClockMs();
                if (!m_heldAt || now - m_heldAt > 2000) { ClearHeld(); return; }
                net::match::hitrel::SendHit(m_heldHit, sizeof m_heldHit,
                    static_cast<uint8_t>(m_heldSlot));
                TO1_LOG("[MELEE] held contact replayed on slot %d %llu ms after the contact\n",
                    m_heldSlot, static_cast<unsigned long long>(now - m_heldAt));
                ClearHeld();
            }
            void PlayMiss() override
            {
                // ext mdg_attacker_missed: the dodged blow costs the attacker
                // its recovery window (the stumble / momentum rule).
                gameplay::melee_pace::NoteDodged();
            }
            void BeginQte(uint8_t role, uint8_t slot) override
            {
                using namespace gameplay::melee_qte;
                Begin(slot, role == gameplay::melee_exchange::kAttacker
                    ? Kind::kCombo : Kind::kDodge);
            }
            int      m_heldSlot = -1;
            uint64_t m_heldAt = 0;
            uint8_t  m_heldHit[0x16]{};

            void EndQte(uint8_t slot) override
            {
                gameplay::melee_qte::HidePrompt(slot);
                ClearHeld();
            }

            // The engine-held contact: OnLocalHit hands it here and ReplayHit
            // sends it once the victim's verdict says HIT (ext mex hold / release).
            void NoteHeld(uint8_t slot, const uint8_t hit[0x16])
            {
                m_heldSlot = slot;
                m_heldAt = ClockMs();
                std::memcpy(m_heldHit, hit, sizeof m_heldHit);
            }
            void ClearHeld() { m_heldSlot = -1; m_heldAt = 0; }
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
            if (!::engine::math::IsFinite(pt.Position.x) || !::engine::math::IsFinite(mt.Position.x)) return false;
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
        // A running exchange as attacker holds our contact until the victim's
        // verdict (HIT replays it through ReplayHit, DODGED plays the miss).
        if (gameplay::melee_exchange::CurrentRole() == gameplay::melee_exchange::kAttacker
            && gameplay::melee_exchange::Contact(ClockMs(), victimSlot,
                   static_cast<uint8_t>(gameplay::melee_exchange::CurrentBlow()), false)) {
            s_exchange.NoteHeld(victimSlot, hit);
            return;
        }
        net::match::hitrel::SendHit(hit, sizeof hit, victimSlot);

        // DUEL PIN: our duel blow landing on the partner may start a PIN when a wall is
        // behind the victim (the wall probe is async; melee_duel_pin::Tick reads it).
        if (gameplay::melee_duel::Active() && gameplay::melee_duel::State().slot == static_cast<int>(victimSlot)) {
            const uint64_t vh = NetPlayers::BySlot(victimSlot).npcSid;
            if (vh) {
                const Transform vt = LOCATOR::GET_TRANSFORM(static_cast<StringId64>(vh));
                const Transform mt = LOCATOR::GET_TRANSFORM(SID("player"));
                if (::engine::math::IsFinite(vt.Position.x) && ::engine::math::IsFinite(mt.Position.x)) {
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
                    if (::engine::math::IsFinite(t.Position.x)) {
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

    // ---- the net-event feature registry ------------------------------------------------
    // One entry per handled wire type. The dispatcher below walks the table, so a new
    // message is one row + its handler.
    namespace {

        using EventArgs = struct { uint8_t sender; const uint8_t* data; uint8_t size; uint64_t now; };

        struct EventEntry {
            NetEventType type;
            void (*fn)(const EventArgs&);
        };

        void OnHitRel(const EventArgs& a)    { net::match::hitrel::Receive(a.sender, a.data, a.size); }
        void OnDodgeSwing(const EventArgs& a)
        {
            // a tell (buf[0] bit 7) is the NPC windup, not a swing announce
            if (gameplay::melee_npcwind::RecvTell(a.sender, a.data, a.size))
                return;
            gameplay::melee_dodge::RecvSwing(a.sender, a.now, a.data, a.size);
            // v5-mdraw TRIGGER 1: a peer's swing reached us - the victim's own client
            // draws the melee weapon it carries (ext melee_duel.c mdu_recv -> mad_note).
            gameplay::melee_autodraw::Note(static_cast<int>(a.sender), "a duel swing arrived");
        }
        void OnDodgePress(const EventArgs& a) { gameplay::melee_dodge::RecvPress(a.sender, a.now, a.data, a.size); }
        void OnDodgeRes(const EventArgs& a)   { gameplay::melee_dodge::RecvResult(a.sender, a.now, a.data, a.size); }
        void OnHitReact(const EventArgs& a)   { gameplay::melee_hit_react::Receive(a.sender, a.data, a.size); }

        // MSG_MEX: melee_beat family-5 ops BQO_* (15..17) are always fed; the family-5
        // header then routes duel / parry / pin / pull-out / exchange.
        void OnMex(const EventArgs& a)
        {
            gameplay::melee_beat::Recv(a.sender, a.data, a.size);
            if (a.size < sizeof(wire::MexHeader)
                || reinterpret_cast<const wire::MexHeader*>(a.data)->family != wire::kMexFamily) {
                gameplay::melee_exchange::Receive(a.sender, a.data, a.size);
                return;
            }
            const auto op = static_cast<wire::MexOp>(
                reinterpret_cast<const wire::MexHeader*>(a.data)->op);
            if (op <= wire::kDuelPlain) {
                if (!gameplay::melee_duel::Recv(a.sender, a.data, a.size))
                    gameplay::melee_exchange::Receive(a.sender, a.data, a.size);
            } else if (op == wire::kParryClaim) {
                gameplay::melee_duel_parry::Recv(a.sender, static_cast<int>(op), a.data, a.size);
            } else if (op >= wire::kPinFirst && op <= wire::kPinLast) {
                gameplay::melee_duel_pin::Recv(a.sender, a.data, a.size);
            } else if (op >= wire::kPulloutFirst && op <= wire::kPulloutLast) {
                net::match::melee_pullout_bridge::OnEvent(a.sender, a.data, a.size);
            } else {
                gameplay::melee_exchange::Receive(a.sender, a.data, a.size);
            }
        }

        void OnArmorHit(const EventArgs& a) { gameplay::armor::HitRecv(a.sender, a.data, a.size); }
        // ext FinisherEndRecv: abort the attacker's melee on its puppet.
        void OnFinisherEnd(const EventArgs& a)
        {
            const uint64_t puppet = NetPlayers::BySlot(a.sender).npcSid;
            if (puppet)
                (void)MELEE::ABORT_ACTION(puppet);
        }
        void OnArmor(const EventArgs& a)    { gameplay::armor::ArmorRecv(a.sender, a.data, a.size); }
        void OnPairTest(const EventArgs& a) { gameplay::pairtest::Recv(a.sender, a.data, a.size); }
        void OnMv3(const EventArgs& a)      { gameplay::mv3_glue::Recv(a.sender, a.data, a.size); }
        void OnMown(const EventArgs& a)     { gameplay::melee_drop::Recv(a.sender, a.data, a.size); }
        void OnWpnBreak(const EventArgs& a) { gameplay::wpnbreak::Recv(a.sender, a.data, a.size); }
        void OnPsync(const EventArgs& a)    { net::anim::psync::Recv(a.sender, a.data, a.size); }

        constexpr EventEntry kEventTable[] = {
            { NEVT_HIT_REL,      &OnHitRel },
            { NEVT_DODGE_SWING,  &OnDodgeSwing },
            { NEVT_DODGE_PRESS,  &OnDodgePress },
            { NEVT_DODGE_RES,    &OnDodgeRes },
            { NEVT_HITREACT2,    &OnHitReact },
            { NEVT_MEX,          &OnMex },
            { NEVT_ARMOR_HIT,    &OnArmorHit },
            { NEVT_FINISHER_END, &OnFinisherEnd },
            { NEVT_ARMOR,        &OnArmor },
            { NEVT_PAIRTEST,     &OnPairTest },
            { NEVT_MV3,          &OnMv3 },
            { NEVT_MOWN,         &OnMown },
            { NEVT_WPNBREAK,     &OnWpnBreak },
            { NEVT_PSYNC,        &OnPsync },
        };

    } // namespace

    void OnEvent(uint8_t sender, uint8_t type, const uint8_t* data, uint8_t size)
    {
        if (!g_installed || !data)
            return;
        const EventArgs a{ sender, data, size, ClockMs() };
        for (const EventEntry& e : kEventTable)
            if (static_cast<uint8_t>(e.type) == type) {
                e.fn(a);
                return;
            }
        // Nothing in the table owns it: say so once per type (a newer peer's
        // event should be visible, not silently dropped).
        static int s_unknownN = 0;
        static uint8_t s_unknown[64]{};
        if (type < sizeof s_unknown && !s_unknown[type] && s_unknownN < 20) {
            s_unknown[type] = 1;
            ++s_unknownN;
            TO1_LOG("[MELEE] unhandled event type 0x%02x from slot %u (%u bytes)\n",
                type, sender, size);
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
