// wpnbreak.c: melee weapon break like SP - sfx-<weapon>-hit-break at the break,
// Ellie's drop-broken-weapon gesture 0.41 s later, the item leaves the hand;
// puppets via MSG_WPNBREAK (t2r-no-break-sfx.txt). Log "wpnbreak:". Net.
//
// Wire (ext): MSG_WPNBREAK 0x9B = [u8 flags: bit0 break sound, bit1 gesture, bit2 two-handed]
// [u64 weapon sid] - 9 bytes, sent twice (a lost datagram = a silent break).
//
// Native limits: this checkout has no weapon-health read / write native, so the
// "last durability point" lend and the engine's own 0-read break cannot be judged
// here; a peer break is driven by the wire / the hit producer, and our own break
// is left to the engine's item removal (logged). The draw-control visibility byte
// of a puppet's broken item is not exposed natively either: the puppet side plays
// the gesture and logs the drop.

#include "wpnbreak.hpp"

#include "melee-drop.hpp"

#include "engine/flag.hpp"
#include "engine/frame.hpp"
#include "engine/script.hpp"
#include "engine/anim-prims.hpp"
#include "engine/backpack-prop.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/net-player.hpp"
#include "net/online/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::wpnbreak {

    namespace {

        inline bool Off() { return engine::flag::Present("t2r-no-break-sfx.txt"); }

        constexpr uint8_t kBroadcast = 0xFF;   // kBroadcastSlot

        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        // ext WB_DROP_MS / WB_DEFER_MAX_MS / WB_DROP_FB_MS
        constexpr int kWbDropMs = 340;
        constexpr int kWbDeferMaxMs = 4000;
        constexpr int kWbDropFbMs = 1500;

        // ext wb_gdelay: SP's 410 ms before the gesture, or 0 (default: the gesture starts at the
        // break, the drop frame follows at +340 ms).
        int GestureDelay()
        {
            return engine::flag::Present("t2r-wbreak-delay-old.txt") ? kGestureMs : 0;
        }

        struct Peer {
            uint64_t gestureMs = 0, ent = 0, w = 0;
            int      two = 0;
            uint64_t clip = 0, stopMs = 0;
            uint64_t fbMs = 0, keepMs = 0, keepW = 0;
            uint64_t rxMs = 0;
            int      rxN = 0;
        };
        struct Own {
            int      pend = 0;        // 1 gesture waiting, 2 drop scheduled
            uint64_t w = 0, t0Ms = 0, dropMs = 0;
            int      two = 0;
            uint64_t lastW = 0;
            uint64_t seen = 0;
            uint64_t swingAt = 0;     // last melee swing of ours (produced by NoteSwing)
            uint64_t busyMs = 0;      // last frame a pair / swing ran
        };
        Peer g_peer[kMaxPeers];
        Own  g_own;

        // ext wb_sfx: the weapon item's own sfx-<name>-hit-break event.
        const char* SfxOf(uint64_t w)
        {
            struct Row { const char* item; const char* ev; };
            static const Row T[] = {
                { "crowbar", "sfx-crowbar-one-hand-hit-break" }, { "lead-pipe", "sfx-lead-pipe-hit-break" }, { "short-pipe", "sfx-lead-pipe-hit-break" },
                { "pipe-wrench", "sfx-pipe-wrench-hit-break" }, { "hammer-modern", "sfx-hammer-hit-break" }, { "hammer-scar", "sfx-hammer-hit-break" },
                { "club-1h-police", "sfx-club-1h-police-hit-break" }, { "club-1h-scar", "sfx-club-1h-hit-break" }, { "two-by-four", "sfx-2x4-hit-break" },
                { "baseball-bat", "sfx-baseball-bat-hit-break" }, { "tomahawk", "sfx-hatchet-hit-break" }, { "hatchet-modern", "sfx-hatchet-hit-break" }, { "hatchet", "sfx-hatchet-hit-break" },
                { "fireman-axe", "sfx-two-hand-axe-hit-break" }, { "machete", "sfx-machete-hit-break" }, { "machete-scar", "sfx-machete-hit-break" },
            };
            for (const Row& r : T)
                if (SID(r.item) == w) return r.ev;
            return "sfx-hatchet-hit-break";
        }

        uint64_t HandEnt(uint32_t slot)
        {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }

        // ext esfx_play(ev, ent, "r_hand_prop"): the event at the body's right hand.
        uint64_t EsfxPlay(const char* ev, uint64_t ent, const char* joint)
        {
            if (!ev || !ent || ent == ~0ULL) return ~0ULL;
            return DC::Call<"play-sound-at-joint">(SID(ev), ent, SID(joint), 0, 0);
        }

        // ext wb_gesture: SP's drop-broken-weapon gesture on a body.
        int Gesture(uint64_t ent, int two, const char* who)
        {
            char g[80], c[80];
            std::snprintf(g, sizeof g, "ellie-%shblunt-drop-broken-weapon-gesture", two ? "2" : "1");
            std::snprintf(c, sizeof c, "ellie-%shblunt-drop-broken-weapon", two ? "2" : "1");
            const float lg = engine::anim::Len(static_cast<StringId64>(ent), g);
            const float lc = engine::anim::Len(static_cast<StringId64>(ent), c);
            if (!(lg > 0.2f || lc > 0.2f)) {
                TO1_LOG("wpnbreak: %s: %s clips not loaded here (gesture %.2f clip %.2f s) - sound only",
                    who, two ? "2h" : "1h", static_cast<double>(lg), static_cast<double>(lc));
                return 0;
            }
            const uint64_t pp = DC::Call<"alloc-gesture-play-params">();
            if (!pp || pp == ~0ULL) {
                TO1_LOG("wpnbreak: %s: alloc-gesture-play-params -> %llx - no gesture",
                    who, static_cast<unsigned long long>(pp));
                return 0;
            }
            const uint64_t r = DC::Call<"gesture_">(ent, SID(g), pp);
            TO1_LOG("wpnbreak: %s: gesture %s (clip %.2f s) -> %llx", who, g,
                static_cast<double>(lc), static_cast<unsigned long long>(r));
            // a puppet's gesture_ answers 0: play the full-body drop clip instead
            if ((!r || r == ~0ULL) && ent != static_cast<uint64_t>(SID("player")) && lc > 0.2f) {
                const uint64_t rr = engine::anim::AnimateFrom(static_cast<StringId64>(ent), c, 0.15f, 0.0f);
                TO1_LOG("wpnbreak: %s: gesture refused - SP clip %s (%.2f s) played on the body instead -> %llx",
                    who, c, static_cast<double>(lc), static_cast<unsigned long long>(rr));
                return rr && rr != ~0ULL ? 3 : 0;
            }
            return r && r != ~0ULL ? 1 : 2;
        }

    } // namespace

    bool On() noexcept { return !Off(); }

    void NoteSwing(uint64_t nowMs)
    {
        // our own melee swing (net-hooks): the break detector needs a contact stamp.
        g_own.swingAt = nowMs ? nowMs : 1;
    }

    void NoteBreak(uint32_t slot, uint64_t weapon, uint64_t nowMs)
    {
        if (!On() || slot >= kMaxPeers || !weapon)
            return;
        if (!nowMs) nowMs = ClockMs();
        // a peer's weapon broke (we saw it at the hit): play its break sfx on the puppet's hand
        // and schedule the drop gesture - the same path the wire takes.
        Peer& e = g_peer[slot];
        if (e.rxN == 1 && nowMs - e.rxMs < 150) return;   // dedupe with the wire copy
        e.rxMs = nowMs; e.rxN = 1;
        e.keepW = weapon;
        e.fbMs = nowMs + static_cast<uint64_t>(kWbDropFbMs);
        const uint64_t ent = HandEnt(slot);
        const uint64_t h = EsfxPlay(SfxOf(weapon), ent, "r_hand_prop");
        TO1_LOG("wpnbreak: slot%u weapon=%llx broke - %s at its hand -> %llx",
            slot, static_cast<unsigned long long>(weapon), SfxOf(weapon),
            static_cast<unsigned long long>(h));
    }

    void Recv(uint8_t sender, const uint8_t* data, uint8_t size)
    {
        // MSG_WPNBREAK 0x9B: [u8 flags][u64 weapon sid].
        if (!On() || !data || size < 9 || sender >= kMaxPeers || sender == net::session::MySlot())
            return;
        uint64_t w = 0;
        std::memcpy(&w, data + 1, 8);
        const int fl = data[0], two = (fl & 4) != 0;
        if (!w || w == ~0ULL) return;
        Peer& e = g_peer[sender];
        const uint64_t now = ClockMs();
        if (e.rxN == fl && now - e.rxMs < 150) return;   // the duplicate datagram
        e.rxMs = now; e.rxN = fl;
        if (fl & 1) {
            const uint64_t ent = HandEnt(sender);
            const uint64_t h = EsfxPlay(SfxOf(w), ent, "r_hand_prop");
            TO1_LOG("wpnbreak: slot%u's weapon broke - %s at its hand -> %llx",
                sender, SfxOf(w), static_cast<unsigned long long>(h));
            e.fbMs = now + static_cast<uint64_t>(kWbDropFbMs);
            e.keepW = w;
        }
        if (fl & 2) {   // the gesture message: the drop frame is scheduled from it
            e.fbMs = 0;
            e.keepW = w;
            const uint64_t ent = HandEnt(sender);
            if (!ent) return;
            const int gr = Gesture(ent, two, "puppet");
            if (gr) { e.gestureMs = now; e.ent = ent; e.w = w; e.two = two; }
            if (gr == 3) {
                char c[80];
                std::snprintf(c, sizeof c, "ellie-%shblunt-drop-broken-weapon", two ? "2" : "1");
                e.clip = SID(c);
                e.stopMs = now + static_cast<uint64_t>(engine::anim::Len(static_cast<StringId64>(ent), c) * 1000.0f) - 120;
            }
        }
    }

    void Tick(uint64_t nowMs)
    {
        if (Off())
            return;
        const uint64_t now = nowMs ? nowMs : ClockMs();

        // ---- puppets: the drop frame of their gesture ----
        for (uint32_t k = 0; k < kMaxPeers; ++k) {
            Peer& e = g_peer[k];
            if (e.gestureMs && now - e.gestureMs >= static_cast<uint64_t>(kWbDropMs)) {
                TO1_LOG("wpnbreak: slot%u drop frame: broken item %llx leaves the hand (visual only, no thrown prop)",
                    k, static_cast<unsigned long long>(e.w));
                e.gestureMs = 0;
                e.keepMs = now + 4000;
                e.fbMs = 0;
            }
            if (e.fbMs && now >= e.fbMs) {
                TO1_LOG("wpnbreak: slot%u: no drop-gesture message %d ms after the break sound",
                    k, kWbDropFbMs);
                e.fbMs = 0;
                e.keepMs = now + 4000;
            }
            if (e.keepMs && now >= e.keepMs) e.keepMs = 0;
            if (e.clip && e.stopMs && now >= e.stopMs) {
                TO1_LOG("wpnbreak: slot%u: the drop clip on the puppet ended", k);
                e.clip = 0;
            }
        }

        // ---- our own break detector ----
        // No weapon-health native exists in this checkout: a melee item leaving the hand right
        // after a swing of ours is treated as a break (the engine removes the item on the blow
        // that takes its last point).
        const uint64_t cw = [] {
            const uint64_t w = engine::backpack_prop::CurrentWeapon();
            return w == ~0ULL ? 0ull : w;
        }();
        if (cw != g_own.lastW) {
            if (g_own.lastW && gameplay::melee_drop::MeleeDurW(g_own.lastW)) {
                const bool contactNow = g_own.swingAt && now >= g_own.swingAt && now - g_own.swingAt < 45;
                if (contactNow && !g_own.pend) {
                    g_own.pend = 1; g_own.w = g_own.lastW;
                    g_own.t0Ms = now; g_own.dropMs = 0;
                    g_own.two = 0;
                    const uint64_t h = EsfxPlay(SfxOf(g_own.w), SID("player"), "r_hand_prop");
                    TO1_LOG("wpnbreak: weapon %llx left the hand right after a swing (%s) -> %llx; gesture in %d ms",
                        static_cast<unsigned long long>(g_own.w), SfxOf(g_own.w),
                        static_cast<unsigned long long>(h), GestureDelay());
                    SendBreak(0, g_own.w);
                } else if (!contactNow) {
                    TO1_LOG("wpnbreak: %llx left the hand with no contact of ours in the last 45 frames (a holster / swap) - no break",
                        static_cast<unsigned long long>(g_own.lastW));
                }
            }
            g_own.lastW = cw;
            g_own.seen = now;
        }

        // ---- our gesture / drop ----
        if (g_own.pend) {
            const bool busy = net::anim::paired::Active() || net::anim::psync::Active();
            if (busy) g_own.busyMs = now;
            if (now - g_own.t0Ms > static_cast<uint64_t>(kWbDeferMaxMs)) {
                TO1_LOG("wpnbreak: gesture dropped (a paired move kept us busy too long)");
                g_own.pend = 0;
            } else if (g_own.pend == 1 && now - g_own.t0Ms >= static_cast<uint64_t>(GestureDelay()) && !busy) {
                const int gr = Gesture(SID("player"), g_own.two, "own body");
                if (gr) SendBreak(2 | (g_own.two ? 4 : 0), g_own.w);
                g_own.dropMs = now;
                g_own.pend = 2;
            } else if (g_own.pend == 2 && now - g_own.dropMs >= static_cast<uint64_t>(kWbDropMs)) {
                TO1_LOG("wpnbreak: drop frame (SP event drop-broken-weapon): held broken item %llx",
                    static_cast<unsigned long long>(g_own.w));
                DropItem(0);
                g_own.pend = 0;
            }
        }
    }

    void Reset()
    {
        for (int i = 0; i < kMaxPeers; ++i)
            g_peer[i] = Peer{};
        g_own = Own{};
    }

    bool GesturePending(uint32_t slot) noexcept
    {
        return slot < kMaxPeers && (g_peer[slot].gestureMs != 0);
    }

    // ---- native seams (engine / audio / net) ---------------------------
    void PlayBreakSfx(uint64_t weapon) noexcept
    {
        EsfxPlay(SfxOf(weapon), SID("player"), "r_hand_prop");
    }
    void PlayDropGesture(uint32_t slot) noexcept
    {
        const uint64_t ent = slot < kMaxPeers ? HandEnt(slot) : 0;
        Gesture(ent ? ent : SID("player"), 0, ent ? "puppet" : "own body");
    }
    void DropItem(uint32_t slot) noexcept
    {
        // our own broken item: empty the hand (the fists are up at once)
        if (slot == 0 || slot == net::session::MySlot()) {
            const uint64_t r = DC::Call<"holster-player-weapon-instantly">(0, 0);
            TO1_LOG("wpnbreak: broken item out of our hand (holster-player-weapon-instantly -> %llx)",
                static_cast<unsigned long long>(r));
            return;
        }
        // a puppet's item: no native removal - logged only
        TO1_LOG("wpnbreak: slot%u broken item stays on the puppet (no native removal)", slot);
    }
    void SendBreak(uint32_t slot, uint64_t weapon) noexcept
    {
        // MSG_WPNBREAK wire: [u8 flags][u64 weapon sid], sent twice (broadcast).
        if (slot >= kMaxPeers) return;
        if (!weapon || weapon == ~0ULL) return;
        int two = 0;
        const int cls = gameplay::melee_drop::DisClass(weapon, nullptr);
        two = (cls == 0x10000000) ? 1 : 0;   // 2h disarm class bit
        uint8_t b[9];
        b[0] = static_cast<uint8_t>(1 | (two ? 4 : 0));
        std::memcpy(b + 1, &weapon, 8);
        for (int i = 0; i < 2; ++i)
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_WPNBREAK), b, 9, kBroadcast);
    }

} // namespace gameplay::wpnbreak
