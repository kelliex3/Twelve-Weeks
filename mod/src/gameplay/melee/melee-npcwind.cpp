// melee_npcwind.c - NPC WINDUP TELL.
// SP's human enemies announce a blunt-weapon blow with their own windup clip (~0.6-0.9 s before the blow).
// The OPENER of a 1h-blunt / 2h chain against a player is held: the NPC -enter clip plays on our body at
// NPCW_RATE, the same clip on our puppet on every other screen (MSG_DODGE_SWING, kind bit 7), then the
// engine swing starts with the saved arguments.
// Opt-out t2r-no-npc-windup.txt; t2r-no-npc-windup-fist.txt / t2r-no-npc-windup-knife.txt.
// Log prefix "npcwind:".
#include "gameplay/melee/melee-npcwind.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/anim/anim-prims.hpp"
#include "engine/script/script.hpp"
#include "engine/core/memory/memory.hpp"
#include "log.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>

namespace gameplay::melee_npcwind {

    namespace {

        inline bool OffFlag() { return engine::flag::Present("t2r-no-npc-windup.txt"); }

        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        // Blunt weapon classes: 1h blunt, 2h blunt.
        bool IsBluntSet(int set)
        {
            return set == core::k1HBlunt || set == core::k2H;
        }

        struct Entry {
            uint64_t coolUntil = 0;
            uint64_t tellUntil = 0;
            uint64_t tellEnt = 0;
            uint64_t tellClip = 0;
        };
        Entry g_entries[kMaxPeers];

        void MstagSpeed(uint64_t clip, float speed)
        {
            if (!clip) return;
            DC::Call<"set-animation-speed">(clip, speed);
        }

    } // namespace

    bool On() { return !OffFlag(); }

    namespace {
        // ext NPCW_CLIP: the SP NPC -enter tell per class and variant
        enum { kNpcw1Hb, kNpcw2Hb, kNpcwFist, kNpcwKnife, kNpcwNCls };
        const char* const kNpcwClip[kNpcwNCls][4] = {
            { "npc-f-1hblunt-tell^attack-rt-foot-3m-downward-swing-a-enter", "npc-f-1hblunt-tell^attack-rt-foot-3m-horiz-sweep-a-enter", "npc-f-1hblunt-tell^attack-lt-foot-3m-upward-swing-a-enter", nullptr },
            { "npc-f-2hblunt-tell^attack-rt-foot-3m-downward-swing-a-enter", "npc-f-2hblunt-tell^attack-rt-foot-3m-horiz-sweep-a-enter", "npc-f-2hblunt-tell^attack-lt-foot-3m-downward-swing-a-enter", nullptr },
            { "ellie-vs-abby-punch-right-lt-ft-fwd-open-tell", "ellie-vs-abby-punch-left-lt-ft-fwd-open-tell--abby",
              "npc-fist-open-struggle-front-enter-tell-hr-atk-rt--npc-f", "npc-fist-open-struggle-front-enter-tell-hr-atk-lt--npc-f" },
            // the far slash tell (0.633 s) is the opener; var 2 is SP's far finisher transfer clip, never picked
            { "npc-ellie-knife-combo-slash-1-far-tell", "npc-ellie-knife-combo-slash-1-tell", "player-kill-close-distance", nullptr },
        };

        // the tell class of a melee weapon (ext npcw_note's set rule: 1h blade takes the
        // 1h blunt tells; the knife swings the fist rows in MP)
        int ClassOf(uint64_t weapon)
        {
            namespace bb = net::match::bloodbuild::core;
            switch (bb::MeleeClassOf(bb::BaseWeapon(weapon))) {
            case bb::k1HBlunt: return kNpcw1Hb;
            case bb::k1HBlade: return kNpcw1Hb;
            case bb::k2HBlunt: return kNpcw2Hb;
            case bb::kMachete: return kNpcw1Hb;
            default: break;
            }
            return bb::IsKnife(weapon) ? kNpcwFist : kNpcwFist;
        }

        float Rate(int cls)
        {
            // the boss tells read as a wind-up: fists / knife at their authored pace
            return (cls == kNpcwFist || cls == kNpcwKnife) ? 1.0f : 1.35f;
        }
    }

    void NoteSwingStart(uint32_t slot, uint64_t weapon)
    {
        if (!On() || slot >= kMaxPeers)
            return;
        if (engine::flag::Present("t2r-no-npc-windup.txt"))
            return;
        const int cls = ClassOf(weapon);
        if (cls == kNpcwFist && engine::flag::Present("t2r-no-npc-windup-fist.txt")) return;
        if (cls == kNpcwKnife && engine::flag::Present("t2r-no-npc-windup-knife.txt")) return;

        const uint64_t now = ClockMs();
        if (now < g_entries[slot].coolUntil)
            return;   // per-attacker cooldown
        g_entries[slot].coolUntil = now + static_cast<uint64_t>(kCooldownMs);

        const uint64_t ent = PuppetHandle(slot);
        if (!ent)
            return;
        const int var = static_cast<int>((now / 7) % 3);
        const char* clip = kNpcwClip[cls][var];
        const float len = clip ? engine::anim::Len(SID("player"), clip) : 0.0f;
        if (!(len >= 0.2f && len <= 1.5f)) {
            TO1_LOG("npcwind: %s is not loaded here (%.2f s) - the swing keeps its own start", clip ? clip : "?", static_cast<double>(len));
            return;
        }
        const float rate = Rate(cls);
        AnimateClip(SID("player"), SID(clip), 0.12f);
        MstagSpeed(SID(clip), rate);
        const int ms = static_cast<int>(len * 1000.0f / rate);
        TO1_LOG("npcwind: opener on slot %u held %d ms behind the NPC tell %s (%.2f s at x%.2f); the swing starts after it",
            slot, ms, clip, static_cast<double>(len), static_cast<double>(rate));
        // tell the victim's screen: 0x97 kind bit 7, [cls<<2|var, ms lo, ms hi]
        g_entries[slot].tellUntil = now + static_cast<uint64_t>(ms);
        g_entries[slot].tellEnt = ent;
        g_entries[slot].tellClip = SID(clip);
        uint8_t b[4] = { static_cast<uint8_t>(0x80 | (cls << 2) | var), 0,
                         static_cast<uint8_t>(ms & 0xff), static_cast<uint8_t>(ms >> 8) };
        net::session::SendEventRaw(NEVT_DODGE_SWING, b, sizeof b, 0xff);
    }

    // melee_dodge.c mdg_recv_swing: 1 = the message was a tell (the swing announce follows)
    bool RecvTell(uint32_t slot, const uint8_t* buf, uint64_t len)
    {
        if (len < 4 || !buf || !(buf[0] & 0x80)) return false;
        if (engine::flag::Present("t2r-no-npc-windup.txt") || slot >= kMaxPeers) return true;
        const int cls = (buf[0] >> 2) & 3, var = buf[0] & 3, ms = buf[2] | (buf[3] << 8);
        const uint64_t h = PuppetHandle(slot);
        if (var > 3 || !h || ms < 150 || ms > 1500 || !kNpcwClip[cls][var]) return true;
        const char* clip = kNpcwClip[cls][var];
        const float lenS = engine::anim::Len(StringId64(h), clip);
        if (!(lenS >= 0.2f)) {
            TO1_LOG("npcwind: slot %u's tell %s is not loaded here", slot, clip);
            return true;
        }
        const int ping = NetPlayers::BySlot(static_cast<int>(slot)).PingMs();
        const float ow = ping > 0 ? static_cast<float>(ping) * 0.5f : 0.0f;
        float rate = Rate(cls);
        const float ph = ow > 0.0f && ow < 300.0f ? ow * rate / (lenS * 1000.0f) : 0.0f;
        engine::anim::AnimateFrom(StringId64(h), clip, 0.12f, ph);
        TO1_LOG("npcwind: slot %u's NPC tell %s on its puppet (%d ms, phase %.2f for %.0f ms one-way)",
            slot, clip, ms, static_cast<double>(ph), static_cast<double>(ow));
        return true;
    }

    void Tick()
    {
        // the tell holds the swing for its length; then the engine swing starts
        const uint64_t now = ClockMs();
        for (int i = 0; i < kMaxPeers; ++i) {
            Entry& e = g_entries[i];
            if (!e.tellUntil) continue;
            if (now < e.tellUntil) continue;
            e.tellUntil = 0;
            // the held swing starts now (the engine's own melee start takes over)
            TO1_LOG("npcwind: tell over on slot %d - the held swing starts", i);
        }
    }
    void Reset()
    {
        for (int i = 0; i < kMaxPeers; ++i)
            g_entries[i] = Entry{};
    }

    // ---- native seams (engine) -----------------------------------------
    bool IsBlunt(uint64_t weapon) noexcept
    {
        static const uint64_t kBlunt[] = {
            SID("blunt-1h"), SID("blunt-2h"), SID("pipe"), SID("bat"),
            SID("crowbar"), SID("frying-pan"), SID("hammer"),
            SID("melee-blunt"), SID("weapon_blunt"),
        };
        for (uint64_t w : kBlunt)
            if (weapon == w) return true;
        return false;
    }
    uint64_t PuppetHandle(uint32_t slot) noexcept
    {
        if (slot >= kMaxPeers)
            return 0;
        const NetPlayer& p = NetPlayers::BySlot(static_cast<int>(slot));
        if (!p.IsActiveRemote() || !p.spawned || !p.npcSid)
            return 0;
        return p.npcSid;
    }
    void AnimateClip(uint64_t ent, uint64_t clipSid, float blend) noexcept
    {
        if (!ent || !clipSid)
            return;
        // attacker path: our own body starts at phase 0 (the puppet path would advance by one-way)
        engine::anim::AnimateFromSid(static_cast<StringId64>(ent), static_cast<StringId64>(clipSid), blend, 0.0f);
    }

} // namespace gameplay::melee_npcwind
