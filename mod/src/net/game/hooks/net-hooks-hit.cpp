// net-hooks-hit.cpp - the shared local-hit report path and the death-blow
// exemption state (split from net-hooks.cpp; ext hit / killfeed owners).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net/match/flow/match.hpp"
#include "net/match/player/net-player.hpp"
#include "net-protocol.hpp"
#include "net-replication.hpp"

#include "engine/core/time/frame.hpp"
#include "engine/types/process.hpp"

#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/take/melee-seq.hpp"
#include "gameplay/perks/perk-registry.hpp"
#include "net/audio/music/music-tier.hpp"
#include "net/audio/vox/downed-vox.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/presentation/bloodbuild.hpp"
#include "net/protocol/features/melee-bridge.hpp"
#include "net/audio/exec/exec-sp.hpp"
#include "net/audio/exec/explus.hpp"
#include "net/match/downed/downed-state.hpp"

namespace net::hooks {

    using net::match::kForceKillDamage;

    namespace {

        uintptr_t g_deathBlowVictim = 0;
        uintptr_t g_deathBlowHealth = 0;

    }

    void SetDeathBlowVictim(uintptr_t victim)
    {
        g_deathBlowVictim = victim;
        g_deathBlowHealth = victim
            ? reinterpret_cast<uintptr_t>(
                  reinterpret_cast<::engine::types::PlayerBodyView*>(victim)->health)
            : 0;
    }

    namespace detail {

        bool DeathBlowVictimIs(uintptr_t victim) { return g_deathBlowVictim && victim == g_deathBlowVictim; }
        bool DeathBlowHealthIs(uintptr_t health) { return g_deathBlowHealth && health == g_deathBlowHealth; }

        bool ReportLocalHitOnPuppet(NetPlayer& puppet, uint64_t weapon, uint64_t ammo, float damage, bool headshot)
        {
            const float ownerHp = puppet.State().health;
            const HealthLedger::HitPrediction hit =
                puppet.ledger.OnDamageDealt(damage, ownerHp, net::replication::NowSec());
            const bool predictedLethal = hit.lethal;

            TO1_LOG("[NET] hit \"%s\" with %llx for %.1f (pred %d -> %d, they report %d)%s%s\n",
                puppet.name, static_cast<unsigned long long>(weapon), damage,
                static_cast<int>(hit.beforeHp), static_cast<int>(hit.afterHp),
                static_cast<int>(ownerHp),
                headshot ? " HEADSHOT" : "", predictedLethal ? " KILL?" : "");

            // ext bloodbuild bb_melee_note on the ATTACKER's screen (directhit / hitsend):
            // guns / bombs / knives classify as -1 and are ignored; fists / blunt / blade
            // stamp where the victim's later wound is placed. The victim's own screen is
            // fed from NEVT_TAKE_DAMAGE in net-replication.cpp.
            {
                const int kind = net::match::bloodbuild::core::MeleeKind(weapon, damage);
                if (kind >= 0)
                    net::match::bloodbuild::NoteMeleeBlow(
                        static_cast<int>(puppet.netSlot), kind != 0);
            }

            // ext hs_mark / hs_unmark on the victim of our shot: a head pellet arms the
            // gargle, a later body pellet cancels it. The owner keys by npcSid and yields
            // while the ext is loaded, so this never doubles an ext death vocal.
            if (puppet.npcSid) {
                if (headshot)
                    net::audio::downed_vox::MarkHeadshot(puppet.npcSid);
                else
                    net::audio::downed_vox::UnmarkHeadshot(puppet.npcSid);
            }

            PlayerDamageEvent dmg{ weapon, ammo,
                                   predictedLethal ? kForceKillDamage : damage,
                                   static_cast<uint8_t>(predictedLethal ? 1 : 0),
                                   static_cast<uint8_t>(headshot ? 1 : 0) };
            // Route through hitrel: capable peers get the reliable 0x6C copy, others the plain
            // PlayerDamageEvent. The bridge falls back to that plain send if it is not installed.
            net::match::melee_bridge::OnLocalHit(static_cast<uint8_t>(puppet.netSlot),
                                                 reinterpret_cast<const uint8_t*>(&dmg));
            // ---- local producers for the duel / melee features on a landed blow ----
            {
                const uint32_t vicSlot = static_cast<uint32_t>(puppet.netSlot);
                const uint64_t now = static_cast<uint64_t>(::engine::frame::Ms());
                // DUEL SP TIMELINE: impact cue on the visible impact.
                gameplay::melee_duel_sptl::NoteImpact(vicSlot, now);
                // DUEL PIN: a QTE press on the defender side.
                gameplay::melee_duel_pin::QtePress(now);
                // MELEE SEQUENCE: a landed blow plays the synced hit pair.
                gameplay::melee_seq::NoteLand(vicSlot, weapon, now);
            }

            // Attacker side of the hit-reaction lock. The private clip table is not ported, so
            // PickClip cannot pick a reaction here; this still arms the swing lock / pain bits.
            {
                gameplay::melee_hit_react::Blow blow;
                blow.cls = weapon ? gameplay::melee_hit_react::kOneHanded
                                  : gameplay::melee_hit_react::kFist;
                blow.damage = damage;
                blow.sharp = net::match::bloodbuild::MhfxClass(weapon)
                    == net::match::bloodbuild::kMhfxBlade;   // melee_hitfx's blade rule
                blow.fistSfx = !weapon;
                blow.weapon = weapon;
                gameplay::melee_hit_react::OnBlowDealt(puppet.netSlot, blow, false, false);
            }

            // ---- exec foley producers on the landed blow ----
            if (damage > 0.0f && damage < 100000.0f) {
                // EXEC-SP contact labels: the unarmed execution's blow. ContactFor
                // filters by the active pair name, so a mismatched label is a no-op.
                if (!weapon) {
                    using L = net::audio::exec_sp::core::ContactLabel;
                    net::audio::exec_sp::Contact(headshot
                        ? (predictedLethal ? L::kHitFistFaceFinisher : L::kHitFistFace)
                        : L::kGutKick);
                }
                // explus downed-melee contact: the victim is already down (ext dm_snd_tick
                // kind 2 = contact, cls 0 kick / 1 weapon).
                if (net::match::downed::PeerState(static_cast<uint8_t>(puppet.netSlot))
                        != net::match::downed::kStateUp)
                    net::audio::explus::DownedCue(2, weapon ? 1 : 0,
                        SID("player"), static_cast<uint64_t>(puppet.npcSid));
            }

            // ext HitTickHook: a damaging hit we land is a music input ("we hit an enemy", 3.0).
            // This is our outgoing counterpart to the "we took a hit" input on the receive side.
            if (damage > 0.0f && damage < 100000.0f)
                net::audio::music_tier::NoteEvent(3.0f, "we hit an enemy");

            gameplay::HitContext hitCtx;
            hitCtx.victimSlot = puppet.netSlot;
            hitCtx.weaponSid = weapon;
            hitCtx.headshot = headshot;
            hitCtx.lethal = predictedLethal;
            gameplay::perks::NotifyDealHit(hitCtx);
            return predictedLethal;
        }

    } // namespace detail

    void ReportWithheldMeleeKill(int netSlot, uint64_t weapon, float damage)
    {
        if (netSlot < 0 || netSlot >= kMaxNetPlayers) return;
        NetPlayer& puppet = NetPlayers::BySlot(netSlot);
        if (!puppet.IsActiveRemote() || !puppet.hasState) return;

        if (puppet.dead || net::match::Get().slotState[netSlot].dead) return;

        detail::ReportLocalHitOnPuppet(puppet, weapon, 0, damage, false);
    }

} // namespace net::hooks
