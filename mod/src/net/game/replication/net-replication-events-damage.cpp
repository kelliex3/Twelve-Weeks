// net-replication-events-damage.cpp - the armor-hit receive event (the damage
// domain of the net-replication registry split).

#include "engine/core/time/frame.hpp"
#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net-engine.hpp"
#include "net-replication.hpp"
#include "player-status.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/audio/hud/alertsting.hpp"
#include "net/audio/hud/crossbow-hud.hpp"
#include "net/audio/music/music-tier.hpp"
#include "net/audio/vox/downed-vox.hpp"
#include "net/audio/world/near-miss.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/presentation/bloodbuild.hpp"
#include "net/match/downed/downed-bridge.hpp"
#include "net/match/presentation/feel.hpp"
#include "net/match/flow/match.hpp"
#include "net/protocol/features/melee-bridge.hpp"

#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"

#include "gameplay/melee/hit/melee-feel.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/melee.hpp"
#include "gameplay/perks/bodyshield.hpp"

#include <cstring>

namespace net::replication::events {

    namespace {

        void EvtArmorHit(Ctx& c)
        {
            // peertrust armor_cap/wire: basic size/value sanity (full cap needs armor state owner).
            if (c.size >= 11) {
                float absorbed = 0.f, left = 0.f;
                std::memcpy(&absorbed, c.data + 3, 4);
                std::memcpy(&left, c.data + 7, 4);
                if (!net::peertrust::core::FOk(absorbed, 1e5f) || !net::peertrust::core::FOk(left, 1e5f)
                    || absorbed < 0.f || left < 0.f) {
                    if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
                } else if (absorbed > 100000.f || left > 100000.f) {
                    if (net::peertrust::Deny(net::peertrust::core::kArmorCap, c.senderSlot, c.ptNow)) return;
                }
            } else {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }
            net::match::melee_bridge::OnEvent(c.senderSlot, c.type, c.data, c.size);
        }

        void EvtTakeDamage(Ctx& c)
        {
            PlayerDamageEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            // peertrust wire: damage must be finite and in range (ext PTK_wire / dmg_range).
            if (!net::peertrust::core::FOk(evt.damage, 100000.0f) || evt.damage < 0.0f) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            } else if (evt.damage > 10000.0f) {
                if (net::peertrust::Deny(net::peertrust::core::kDmgRange, c.senderSlot, c.ptNow)) return;
            }
            uintptr_t local = NetPlayers::LocalPtr();
            uintptr_t attacker = c.sender->Ptr();

            // A body-shield attacker lets go on damage from anyone but the victim.
            gameplay::perks::bodyshield::OnDamage(static_cast<int>(c.senderSlot), evt.damage);
            // a hit from a third party breaks any paired move at once (ext psync_abort)
            net::anim::psync::NoteThirdPartyHit(static_cast<int>(c.senderSlot));

            if (gameplay::melee::CommittedToExecutor()) {
                TO1_LOG("[NET] %.1f damage from %s ignored -- a finisher owns this kill\n",
                    evt.damage, c.sender->name);
                return;
            }

            TO1_LOG("[NET] taking %.1f damage from %s\n", evt.damage, c.sender->name);

            // ext recv_hit_hook: g_hitByMs[g_lastHitSlot] is stamped BEFORE the audio block;
            // the immersion near-miss receiver uses it 250 ms later to cancel a whizz whose
            // shot actually connected. The alert sting reads the calm clock BEFORE the music
            // heat input marks this frame hot (AlertstingCombat then MusicEvent("we took a hit")).
            if (evt.damage > 0.0f && evt.damage < 100000.0f) {
                const uint64_t hitAt = ::engine::frame::Ms();
                net::audio::near_miss::NoteHitFrom(
                    static_cast<int>(c.senderSlot), hitAt);
                net::audio::alertsting::Combat("shot / hit out of the quiet");
                net::audio::music_tier::NoteEvent(3.0f, "we took a hit");

                // ext xb_hit (recv_hit_hook): a crossbow bolt that leaves us alive starts
                // the HUD impact / pulse loop and is broadcast as MSG_XBOLT. The HUD owner
                // is the sole owner here; the ext's bolt bleed gameplay stays absent.
                if (evt.weaponSid == SID("crossbow") && !evt.lethalClaim &&
                    net::player_status::LocalAlive() &&
                    !net::player_status::LocalDowned()) {
                    net::audio::crossbow_hud::NoteBolt(static_cast<int>(c.senderSlot), hitAt);
                    net::replication::SendCrossbowBolt(1, static_cast<int>(c.senderSlot), false);
                }
            }

            auto& L = net::match::Get().local;
            L.lastDamagerSlot = static_cast<int>(c.senderSlot);
            L.lastDamageWeapon = evt.weaponSid;
            L.lastDamageHead = evt.headshot != 0;
            L.lastDamageAt = NowSec();

            // ext incoming-gun-hit path: a live head pellet marks our own body for
            // the headshot gargle; a body pellet unmarks it. The damage window
            // mirrors the ext's guarded 0 < dmg < 200 check.
            if (evt.damage > 0.0f && evt.damage < 200.0f) {
                const uint64_t self = SID("player");
                if (evt.headshot)
                    net::audio::downed_vox::MarkHeadshot(self);
                else
                    net::audio::downed_vox::UnmarkHeadshot(self);
            }

            if (evt.lethalClaim && L.firstLethalSlot < 0) {
                L.firstLethalSlot = static_cast<int>(c.senderSlot);
                L.firstLethalWeapon = evt.weaponSid;
                L.firstLethalHead = evt.headshot != 0;
                TO1_LOG("[NET] lethal claim from %s (slot%u) — they get the kill\n",
                    c.sender->name, c.senderSlot);
            }

            // ext recv_hit_hook notes a melee blow on the victim's screen BEFORE the
            // engine damage / down cut. bloodbuild uses it to place a wound where SP's
            // blunt / fist clips stamp their victim. `feel` repeats this note on its
            // accepted hit path; the same timestamp twice in one frame is idempotent.
            {
                const int kind = net::match::bloodbuild::core::MeleeKind(
                    evt.weaponSid, evt.damage);
                if (kind >= 0)
                    net::match::bloodbuild::NoteMeleeBlow(
                        static_cast<int>(kMaxNetPlayers), kind != 0);
            }

            // Native downed cutover: a would-kill hit becomes a 50 hp down, a lethal hit
            // while down only feeds the existing Death-edge path, and pool hits are
            // absorbed by the downed core. Everything else keeps the original hit path.
            const auto damageDecision = net::match::downed_bridge::NoteLocalDamage(
                c.senderSlot, evt.weaponSid, evt.damage, evt.lethalClaim != 0);
            float applyDamage = damageDecision.applyDamage;
            if (applyDamage <= 0.0f)
                applyDamage = 0.0f;

            const float hpBefore = ::engine::local_player::Health();
            if (applyDamage > 0.0f)
                net::engine::FireAttack(local, attacker, evt.weaponSid,
                                        evt.weaponAmmoSid, applyDamage);
            float hpAfter = ::engine::local_player::Health();
            // The engine normally answers synchronously; fall back to the predicted
            // post-hit value if this build's health read lags the damage call.
            if (!(hpAfter > 0.0f) || hpAfter >= hpBefore)
                hpAfter = hpBefore - applyDamage;
            if (damageDecision.outcome ==
                net::match::downed_bridge::DamageOutcome::kDowned)
                net::match::downed_bridge::CommitDownPool();

            // Victim side of the hit-reaction core: with no private clip table PickClip fails,
            // so this records the graze / no-reaction bookkeeping and sends the landed/pain
            // notice rather than a clip reaction.
            {
                gameplay::melee_hit_react::Blow blow;
                blow.cls = evt.weaponSid ? gameplay::melee_hit_react::kOneHanded
                                         : gameplay::melee_hit_react::kFist;
                blow.damage = evt.damage;
                blow.sharp = net::match::bloodbuild::MhfxClass(evt.weaponSid)
                    == net::match::bloodbuild::kMhfxBlade;   // blade rule
                blow.fistSfx = !evt.weaponSid;
                blow.weapon = evt.weaponSid;
                gameplay::melee_hit_react::OnBlowTaken(static_cast<int>(c.senderSlot), blow,
                                                        gameplay::melee_hit_react::VictimGates{});
            }

            // ext feel.c hrx_victim_hit: the victim owns the visual-only reaction and
            // the additive clip is chosen on the tick from its own locator / stance.
            // A downing blow returns before that call in the ext, so do not feed one.
            if (damageDecision.outcome !=
                net::match::downed_bridge::DamageOutcome::kDowned) {
                net::match::feel::NoteVictimHit(c.senderSlot, evt.weaponSid, evt.damage,
                                                hpBefore, hpAfter);
            }
            return;
        }

    } // namespace

    void RegisterDamageEvents()
    {
        Register(static_cast<uint8_t>(NEVT_ARMOR_HIT), EvtArmorHit, "armor_hit");
        Register(static_cast<uint8_t>(NEVT_TAKE_DAMAGE), EvtTakeDamage, "take_damage");
    }

} // namespace net::replication::events
