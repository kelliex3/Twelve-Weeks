// melee_stagger.c transcribed to native engine conventions. Not runtime-verified.

#include "gameplay/melee/melee-stagger.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "sid/sid.hpp"

#include "gameplay/melee/melee-duel.hpp"
#include "gameplay/melee/melee-hit-react.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_stagger {

    namespace {
        struct State {
            uint64_t start = 0, until = 0, immune_until = 0, last_blow = 0;
            uint32_t slot = 0;
            bool on = false;
            int blows = 0;
            bool react = false;
        } g;

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        bool Off() { return engine::flag::Present("t2r-no-melee-hitstun.txt"); }

        // `dc_call(joypad-disable-all-commands-except, ...)`.
        void DisableExcept(std::initializer_list<uint64_t> keep)
        {
            uint64_t ex[8];
            int n = 0;
            for (uint64_t k : keep) if (n < 8) ex[n++] = k;
            DC::Call<"joypad-disable-all-commands-except">(static_cast<uint64_t>(n), reinterpret_cast<uint64_t>(ex));
        }
    }

    bool On() noexcept { return g.on; }

    int WeaponClass(uint64_t w)
    {
        // native melee table (bloodbuild-core): >=0 = a melee weapon's class, -1 otherwise.
        namespace bb = net::match::bloodbuild::core;
        int c = bb::MeleeClassOf(w);
        if (c == bb::kNotMelee) c = bb::MeleeClassOf(bb::BaseWeapon(w));
        return c;
    }

    bool IsBlow(uint64_t w)
    {
        if (!w || BaseWeaponIsGun(BaseWeapon(w))) return false;
        if (w == kExplosion || w == kMolotov || w == kPipeBomb) return false;
        return true;
    }

    bool Teammate(uint32_t slot)
    {
        return slot < kMaxNetPlayers && NetPlayers::SlotIsFriendly(static_cast<int>(slot));
    }
    bool HrxBusyOwn() { return gameplay::melee_hit_react::ReactionActive(); }   // feel.c / melee_hit_react seam
    bool MduPlainStr(int slot) { return gameplay::melee_duel::PlainStr(slot) >= 0; } // melee_duel seam
    bool Mv2On() { return !engine::flag::Present("t2r-melee-v1.txt"); } // melee_v2
    bool MhrRunning() { return gameplay::melee_hit_react::ReactionActive(); }   // melee_hit_react::ReactionActive seam
    uint64_t BaseWeapon(uint64_t w) { return net::match::bloodbuild::core::BaseWeapon(w); }   // native weapon table
    bool BaseWeaponIsGun(uint64_t w) { return net::match::bloodbuild::core::IsGun(net::match::bloodbuild::core::BaseWeapon(w)); }

    void Note(uint32_t slot, uint64_t w, float dmg, float hpBefore, float hpAfter)
    {
        if (!net::match::liveness::Live() || !(dmg > 0.0f) || dmg >= 150.0f ||
            slot >= kMaxNetPlayers || !IsBlow(w))
            return;
        // the pain grunt's blade / blunt variant (melee_hitreact)
        if (!(hpAfter > 0.0f) || hpBefore - hpAfter < 0.5f) {
            // dead / downed by it, or nothing taken
            return;
        }
        if (Off()) return;

        const uint64_t now = NowMs();
        const char* skip = nullptr;
        if (Teammate(slot)) skip = "teammate";
        else if (HrxBusyOwn() || net::anim::paired::Active() || net::anim::psync::Active() ||
                 net::match::downed::IsDown()) skip = "busy (downed / stun / execution / paired move / finisher / revive / backpack)";
        const bool dplain = MduPlainStr(static_cast<int>(slot));
        if (!skip) {
            if (!Mv2On() && !dplain && !g.on && now < g.immune_until)
                skip = "immune window after the last stagger";
        }
        if (!skip) {
            // attacker within reach (a thrown brick / bottle is not a melee blow)
            const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
            const uint64_t ah = slot < kMaxNetPlayers ? NetPlayers::BySlot(static_cast<int>(slot)).npcSid : 0;
            const Transform al = ah ? LOCATOR::GET_TRANSFORM(static_cast<StringId64>(ah)) : Transform{};
            if (std::isfinite(me.Position.x) && std::isfinite(al.Position.x)) {
                const float dx = al.Position.x - me.Position.x, dz = al.Position.z - me.Position.z;
                if (dx * dx + dz * dz > kReachM * kReachM) skip = "attacker too far for a melee blow";
            }
        }

        const int cls = WeaponClass(w);
        uint64_t ms = cls >= 0 ? static_cast<uint64_t>(kWpnMs) : static_cast<uint64_t>(kFistMs);

        // the SP hit reaction owner (melee_hit_react): its cut is the command lock
        auto startReact = [&]() -> bool {
            gameplay::melee_hit_react::Blow blow;
            blow.weapon = w;
            blow.damage = dmg;
            blow.cls = cls >= 0 ? gameplay::melee_hit_react::kOneHanded : gameplay::melee_hit_react::kFist;
            gameplay::melee_hit_react::VictimGates vg;
            vg.crouched = PLAYER::IS_CROUCHED() != 0;
            vg.plainDuelBlow = dplain;
            const bool r = gameplay::melee_hit_react::OnBlowTaken(static_cast<int>(slot), blow, vg);
            if (r) {
                bool two = false;
                const auto str = gameplay::melee_hit_react::DeriveStrength(blow.cls, dmg, &two);
                ms = gameplay::melee_hit_react::kCutMs[static_cast<int>(str)];
            }
            return r;
        };

        if (skip) {
            TO1_LOG("meleestun: blow from slot %u (weapon %llx, dmg %.0f) - no stagger: %s",
                slot, static_cast<unsigned long long>(w), dmg, skip);
            gameplay::melee_hit_react::NoteNoReaction(
                skip && std::strstr(skip, "immune") ? 3 : 1, false);
            return;
        }

        // melee v2: a blow after the reaction's impact part plays a new reaction;
        // the lock is only extended (capped).
        const bool v2re = g.on && ((Mv2On() && !MhrRunning()) || dplain);
        if (v2re) {
            if (!startReact()) gameplay::melee_hit_react::NoteNoReaction(2, false);
        }
        if (!v2re && g.on && g.react) {
            gameplay::melee_hit_react::NoteNoReaction(2, false);   // not restarted during the SP hit reaction
            return;
        }

        if (!g.on) {
            g.react = startReact();
            if (!g.react) gameplay::melee_hit_react::NoteNoReaction(2, false);
            g.start = now;
            g.until = now + ms;
            g.blows = 0;
            g.on = true;
        } else {
            uint64_t u = now + ms;
            if (u > g.start + static_cast<uint64_t>(kMaxMs)) u = g.start + kMaxMs;
            if (u > g.until) g.until = u;
        }
        g.slot = slot;
        g.blows++;
        g.last_blow = now;

        TO1_LOG("meleestun: STAGGER by slot %u (weapon %llx, dmg %.0f, hp %.0f -> %.0f) blow #%d, "
                "%llu ms since the last blow, aim / fire / melee off until +%llu ms (cap %d ms from the first blow)",
            slot, static_cast<unsigned long long>(w), dmg, hpBefore, hpAfter, g.blows,
            static_cast<unsigned long long>(g.last_blow ? now - g.last_blow : 0),
            static_cast<unsigned long long>(g.until - now), kMaxMs);
    }

    void Tick(bool inMatch, bool downed, bool dying, float localHp,
              bool stunned, bool executed, bool pairedOwn, bool victimActive,
              bool finisherGuard)
    {
        if (!g.on) return;
        const uint64_t now = NowMs();
        const char* end = nullptr;
        if (!inMatch) end = "left the match state";
        else if (downed || dying || localHp <= 0.0f) end = "downed / dying";
        else if (stunned || executed || pairedOwn || victimActive || finisherGuard)
            end = "a stun / execution / paired move took the body";
        else if (g.react && !MhrRunning() && now > g.start + 40) end = "SP reaction over";
        else if (now >= g.until || Off()) end = "time up";

        if (end) {
            g.on = false;
            g.react = false;
            g.immune_until = now + kImmuneMs;
            TO1_LOG("meleestun: stagger over after %llu ms, %d blow(s) (%s)%s",
                static_cast<unsigned long long>(now - g.start), g.blows, end,
                (std::strcmp(end, "time up") == 0 || std::strcmp(end, "SP reaction over") == 0)
                    ? " - controls back, no new stagger for 0.9 s" : "");
            return;
        }

        // Punching limits the victim but does not take away their gun: only the
        // first kHardMs after each blow is camera+move only; after it aim/fire
        // come back (melee / sprint / reload / throw / crafting stay locked).
        // t2r-melee-stun-gunlock.txt = old (no gun for whole stagger).
        if (!engine::flag::Present("t2r-melee-stun-gunlock.txt") &&
            g.last_blow && now - g.last_blow >= static_cast<uint64_t>(kHardMs)) {
            DisableExcept({ SID("camera"), SID("move"), SID("aim"), SID("aim-hold"),
                            SID("fire"), SID("fire-press"), SID("fire-weapon") });
            return;
        }
        DisableExcept({ SID("camera"), SID("move") });
    }

    void Reset() { g = State{}; }

    void Stagger(uint32_t slot, uint64_t ms)
    {
        // ext dc_finish: the counter's victim gets the command lock after the hand-off.
        const uint64_t now = NowMs();
        g.on = true;
        g.react = false;
        g.start = now;
        g.until = now + ms;
        g.blows = 0;
        g.slot = slot;
        g.last_blow = now;
    }

} // namespace gameplay::melee_stagger
