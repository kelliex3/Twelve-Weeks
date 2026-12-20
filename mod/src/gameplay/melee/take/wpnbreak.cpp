// wpnbreak.c: melee weapon break like SP - sfx-<weapon>-hit-break at the break,
// Ellie's drop-broken-weapon gesture 0.41 s later, the item leaves the hand;
// puppets via MSG_WPNBREAK (t2r-no-break-sfx.txt). Log "wpnbreak:". Net.
//
// Wire (ext): MSG_WPNBREAK 0x9B = [u8 flags: bit0 break sound, bit1 gesture,
// bit2 two-handed][u64 weapon sid] - 9 bytes, sent twice (a lost datagram =
// a silent break).
//
// Native seams: weapon-health read / write, holster / inventory removal,
// draw-control visibility byte, and the gesture player are all real engine
// seams; nothing is a void stub here.

#include "net/protocol/features/wpnbreak.hpp"

#include "gameplay/melee/drop/melee-drop.hpp"
#include "gameplay/melee/env/melee-stagger.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"

#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/types/prop.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "engine/script/entity/local-player.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace gameplay::wpnbreak {


    namespace {

        inline bool Off() { return engine::flag::Present("t2r-no-break-sfx.txt"); }

        constexpr uint8_t kBroadcast = 0xFF;   // kBroadcastSlot

        uint64_t ClockMs()
        {
            const double m = engine::frame::Ms();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        // ext WB_GESTURE_DELAY_MS / WB_DROP_MS / WB_DEFER_MAX_MS / WB_DROP_FB_MS
        constexpr int kWbGestureDelayMs = 410;   // SP: break sound -> gesture
        constexpr int kWbDropMs = 340;           // gesture start -> drop event
        constexpr int kWbDeferMaxMs = 4000;      // a paired move too long defers the gesture
        constexpr int kWbDropFbMs = 1500;        // no gesture message -> hide anyway
        constexpr float kHoldOffS = 1.0e6f;      // *player-auto-holster-time* while held
        constexpr float kPlausibleMaxS = 1.0e5f;  // a sane original value

        // ext wb_gdelay: SP's 410 ms before the gesture, or 0 (default: the gesture
        // starts at the break, the drop frame follows at +340 ms).
        int GestureDelay()
        {
            return engine::flag::Present("t2r-wbreak-delay-old.txt") ? kWbGestureDelayMs : 0;
        }

        // ext MC_MACHETE: machetes never break.
        constexpr int kClassMachete = 4;   // bloodbuild-core kMachete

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

        // ext melee_dur_w: does this item have a durability ledger?
        bool HasDurability(uint64_t w)
        {
            return gameplay::melee_drop::MeleeDurW(w);
        }

        // ext base_weapon / melee_class_of
        uint64_t BaseWeaponOf(uint64_t w)
        {
            return net::match::bloodbuild::core::BaseWeapon(w);
        }
        int ClassOf(uint64_t w)
        {
            return net::match::bloodbuild::core::MeleeClassOf(w);
        }

        uint64_t HandEnt(uint32_t slot)
        {
            if (slot >= kMaxPeers) return 0;
            return NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        }

        // weapon-health read / write seams (ext SID_GET_WEAPON_HEALTH2 /
        // SID_SET_WEAPON_HEALTH2)
        int64_t WeaponHealth2Get() noexcept
        {
            const uint64_t r = DC::Call<"get-weapon-health2">();
            return std::bit_cast<int64_t>(r);
        }
        void WeaponHealth2Set(int64_t hp) noexcept
        {
            uint64_t z = static_cast<uint64_t>(hp);
            DC::Call<"set-weapon-health2">(z);
        }

        // ext esfx_play(ev, ent, "r_hand_prop"): the event at the body's right hand.
        uint64_t EsfxPlay(const char* ev, uint64_t ent, const char* joint)
        {
            if (!ev || !ent || ent == ~0ULL) return ~0ULL;
            return AUDIO::PLAY_SOUND_AT_JOINT(SID(ev), ent, SID(joint), 0, 0);
        }

        // ext wb_gesture: SP's drop-broken-weapon gesture on a body.
        int Gesture(uint64_t ent, int two, const char* who)
        {
            char g[80], c[80], b[80];
            std::snprintf(g, sizeof g, "ellie-%shblunt-drop-broken-weapon-gesture", two ? "2" : "1");
            std::snprintf(c, sizeof c, "ellie-%shblunt-drop-broken-weapon", two ? "2" : "1");
            std::snprintf(b, sizeof b, "ellie-%shblunt-drop-broken-weapon--base", two ? "2" : "1");
            const float lg = engine::anim::Len(static_cast<StringId64>(ent), g);
            const float lc = engine::anim::Len(static_cast<StringId64>(ent), c);
            const float lb = engine::anim::Len(static_cast<StringId64>(ent), b);
            if (!(lg > 0.2f || lc > 0.2f || lb > 0.2f)) {
                TO1_LOG("wpnbreak: %s: %s clips not loaded here (gesture %.2f clip %.2f base %.2f s) - sound only",
                    who, two ? "2h" : "1h", static_cast<double>(lg), static_cast<double>(lc), static_cast<double>(lb));
                return 0;
            }
            const uint64_t r = ANIMATION::GESTURE(ent, SID(g));
            // v5-pinfix3 4: a puppet's gesture_ answers 0: play the full-body drop clip instead
            if ((!r || r == ~0ULL) && ent != static_cast<uint64_t>(SID("player")) && lc > 0.2f) {
                const uint64_t rr = melee_duel_parry::MhrAnimate(ent, SID(c), 0.0f, 0.15f);
                TO1_LOG("wpnbreak: %s: gesture refused - SP clip %s (%.2f s) played on the body instead -> %llx",
                    who, c, static_cast<double>(lc), static_cast<unsigned long long>(rr));
                return rr && rr != ~0ULL ? 3 : 0;
            }
            TO1_LOG("wpnbreak: %s: gesture %s (clip %.2f s) -> %llx", who, g,
                static_cast<double>(lc), static_cast<unsigned long long>(r));
            return r && r != ~0ULL ? 1 : 2;
        }

        uint64_t PstSidOf(uint64_t w) noexcept;

        // ext wb_hide: hide the broken item via the draw-control visibility byte.
        int HideItem(uint64_t w, uint64_t item)
        {
            if (!w) return 0;
            // ext pst_sid_of: the held item id, then hide it via its draw control
            const uint64_t sid = BaseWeaponOf(PstSidOf(w));
            if (!melee_drop::MeleeDurW(sid) || (item && sid != BaseWeaponOf(item))) return 0;
            const auto view = engine::draw_control::Open(static_cast<std::uintptr_t>(w));
            if (!view || !engine::ptr::Writable(reinterpret_cast<uintptr_t>(&view.dc->visible0), 1)) return 0;
            view.dc->visible0 = 0;
            return 1;
        }
        uint64_t PstSidOf(uint64_t w) noexcept
        {
            if (!w) return 0;
            const auto* ip = reinterpret_cast<const engine::types::ItemProcess*>(w);
            return engine::ptr::Readable(&ip->sid, sizeof ip->sid) ? ip->sid : 0;
        }

        // =====================================================================
        // ext g_wb state (file scope)
        // =====================================================================
        struct Peer {
            uint64_t gestureMs = 0, ent = 0, w = 0;
            int      two = 0;
            uint64_t clip = 0, stopMs = 0;
            uint64_t fbMs = 0, keepMs = 0, keepW = 0;
            uint64_t rxMs = 0;
            int      rxN = 0;
        };
        struct Own {
            enum class Pend : int { kNone = 0, kGesture, kDrop };
            Pend     pend = Pend::kNone;   // gesture waiting / drop scheduled
            uint64_t w = 0, t0Ms = 0, dropMs = 0;
            int      two = 0;
            uint64_t lastW = 0;
            int64_t  lasthp = -1;
            uint64_t seen = 0;
            uint64_t swingAt = 0;     // last melee swing of ours (produced by NoteSwing)
            uint64_t busyMs = 0;      // last frame a pair / swing ran
            int      zero = 0;        // the break was called at the HIT with 1 point held
            uint64_t zeroW = 0;       // the weapon whose last point went
            int      gtries = 0;      // gesture retries after a refusal
            int      lend = 0;        // 1 point lent for g_own.lendW
            uint64_t lendT60 = 0, lendW = 0;
            bool     unarmExec = false;
            uint64_t unarmWeapon = 0;
        };
        Peer g_peer[kMaxPeers];
        Own  g_own;

        // ext g_keep_melee / g_last_melee (not yet natively tracked here)
        uint64_t g_keepMelee = 0;
        uint64_t g_lastMelee = 0;

        // ext ps43 auto-equip state
        struct Nae {
            int latch = 0, raised = 0, nolook = 0;
            uint64_t life = 0, chkT60 = 0, seenF = 0;
            float orig = 0.0f;
            int nseen = 0;
        } g_nae;

        void NaeTick(uint64_t nowMs)
        {
            const int off = engine::flag::Present("t2r-auto-equip-old.txt") != 0;
            const bool live = net::match::liveness::Live() && !net::match::downed::IsDown()
                && engine::local_player::Health() > 0.0f;
            const int duel = net::anim::paired::Active() && net::anim::paired::Get().att >= 0;
            const int want = !off && live && (duel || g_nae.latch);
            if (want == g_nae.raised && !(want && nowMs - g_nae.chkT60 >= 1000)) return;
            g_nae.chkT60 = nowMs;
            // *player-auto-holster-time* raised to kHoldOffS while the rule holds.
            // The symbol and module ids are FNV names, checked against the ext's
            // raw constants at build time (a typo cannot slip in).
            constexpr uint64_t kAutoHolsterSym = SID("*player-auto-holster-time*");
            constexpr uint64_t kAnimPlayerMod  = SID("anim-player");
            static_assert(kAutoHolsterSym == 0x706de0030a8ae6e6ULL, "auto-holster symbol id");
            static_assert(kAnimPlayerMod == 0xc2a30e7d296fcc26ULL, "anim-player module id");
            using FnLook = float* (*)(uint64_t sym, uint64_t mod, float* def);
            const FnLook look = engine::exe::Function<FnLook>(engine::addresses::kScriptManagerLookupSymbol);
            if (!engine::scan::Pinned(Patterns::ScriptManager_LookupSymbol,
                    engine::exe::GameModule() + engine::addresses::kScriptManagerLookupSymbol)) {
                if (!g_nae.nolook++)
                    TO1_LOG("auto-equip: script symbol lookup prologue differs - not called (ps43)");
                g_nae.raised = 0; return;
            }
            float* p = look(kAutoHolsterSym, kAnimPlayerMod, nullptr);
            if (!p) {
                if (!g_nae.nolook++) {
                    TO1_LOG("auto-equip: tunable *player-auto-holster-time* (anim-player) not found / not writable - the engine's auto-equip is NOT held off (ps43)");
                }
                g_nae.raised = 0; return;
            }
            static int nl;
            if (want) {
                if (*p != kHoldOffS) {
                    if (*p > 0.0f && *p < kPlausibleMaxS) g_nae.orig = *p;
                    const float was = *p; *p = kHoldOffS;
                    (void)was;   // logged only
                    if (nl++ < 200)
                        TO1_LOG("auto-equip: engine auto-equip of a firearm held off - %s (tunable *player-auto-holster-time* %.2f s -> %.0f s at %p; held %llx) (ps43)",
                            duel ? "a duel is engaged" : "melee weapon broke: fists until the player's own draw",
                            static_cast<double>(was), static_cast<double>(kHoldOffS), static_cast<void*>(p),
                            static_cast<unsigned long long>(engine::backpack_prop::CurrentWeapon()));
                }
                g_nae.raised = 1;
            } else {
                if (*p == kHoldOffS && g_nae.orig > 0.0f) {
                    *p = g_nae.orig;
                    if (nl++ < 200)
                        TO1_LOG("auto-equip: engine auto-equip allowed again (tunable back to %.2f s; %d engine draw requests seen so far, last frame %llu) (ps43)",
                            static_cast<double>(g_nae.orig), g_nae.nseen,
                            static_cast<unsigned long long>(g_nae.seenF));
                }
                g_nae.raised = 0;
            }
        }

        void NaeBreakLatch(uint64_t w, uint64_t heldNow)
        {
            if (engine::flag::Present("t2r-auto-equip-old.txt")) return;
            if (heldNow && heldNow != ~0ULL) return;   // something else is in the hand already
            g_nae.latch = 1;
            g_nae.life = net::match::liveness::Live() ? 1 : 0;
            TO1_LOG("auto-equip: melee weapon %llx broke with nothing else in the hand - the engine's auto-equip of a firearm is held off until the player draws something himself or this life ends (ps43)",
                static_cast<unsigned long long>(w));
        }

    } // namespace

    bool On() noexcept { return !Off(); }

    void NoteSwing(uint64_t nowMs)
    {
        // our own melee swing (net-hooks): the break detector's contact stamp.
        g_own.swingAt = nowMs ? nowMs : 1;
    }

    void BreakWeapon(uint64_t w, const char* why)
    {
        if (Off() || !net::match::liveness::Live() || g_own.pend != Own::Pend::kNone) return;
        int two = 0; ClassOf(BaseWeaponOf(w));   // two-handed from the class table
        const char* ev = SfxOf(w);
        uint64_t h = EsfxPlay(ev, SID("player"), "r_hand_prop");
        TO1_LOG("wpnbreak: weapon %llx broke (%s) - %s at r_hand_prop -> %llx%s; gesture in %d ms (after any paired move)",
            static_cast<unsigned long long>(w), why, ev, static_cast<unsigned long long>(h),
            h ? "" : " (refused - bank not loaded?)", GestureDelay());
        SendBreak(0, BreakFlags{ .raw = static_cast<uint8_t>(1u | (two ? 4u : 0u)) }, w);
        g_own.pend = Own::Pend::kGesture; g_own.w = w; g_own.two = two; g_own.t0Ms = ClockMs(); g_own.dropMs = 0;
        g_own.zero = 1; g_own.zeroW = w; g_own.gtries = 0;
    }

    void ZeroPoint(const char* why)
    {
        if (!g_own.zero) return;
        g_own.zero = 0;
        const uint64_t cw = engine::backpack_prop::CurrentWeapon();
        if (cw != g_own.zeroW) {
            TO1_LOG("wpnbreak: %s - %llx is not in the hand any more (held %llx) - health left",
                why, static_cast<unsigned long long>(g_own.zeroW),
                static_cast<unsigned long long>(cw));
            return;
        }
        const int64_t hp = WeaponHealth2Get();
        WeaponHealth2Set(0);
        g_own.lastW = 0;   // no second break from the 0 read
        TO1_LOG("wpnbreak: %s - weapon %llx health %lld -> 0: the item leaves the hand",
            why, static_cast<unsigned long long>(g_own.zeroW),
            hp == ~0ULL ? -1 : hp);
    }

    void TakeOut(uint64_t w, const char* why)
    {
        if (!w || w == ~0ULL) return;
        uint64_t none = 0, cw = engine::backpack_prop::CurrentWeapon(), r0 = ~0ULL;
        int held = cw != ~0ULL && cw && BaseWeaponOf(cw) == BaseWeaponOf(w);
        if (held) {
            uint64_t z[2] = { 0, 0 };
            r0 = PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
        }
        uint64_t cw2 = engine::backpack_prop::CurrentWeapon();
        uint64_t has = PLAYER::HAS_WEAPON(w);
        uint64_t r1 = ~0ULL;
        if (DC::AnswerTrue(has)) r1 = ENTITY::REMOVE_WEAPON(w);
        uint64_t has2 = PLAYER::HAS_WEAPON(w);
        uint64_t hm = DC::Call<"has-melee-weapon?">();
        (void)g_keepMelee; (void)g_lastMelee;   // forget kept / last melee (no native keeper here yet)
        TO1_LOG("wpnbreak: %s - broken %llx out of the hand (%s: holster-player-weapon-instantly %llx, held %llx -> %llx) and the inventory (has-weapon? %llx -> remove-player-weapon %llx -> has-weapon? %llx%s); any melee item left %llx - the fists are up",
            why, static_cast<unsigned long long>(w), held ? "it was held" : "not in the hand",
            static_cast<unsigned long long>(r0), static_cast<unsigned long long>(cw),
            static_cast<unsigned long long>(cw2), static_cast<unsigned long long>(has),
            static_cast<unsigned long long>(r1), static_cast<unsigned long long>(has2),
            DC::AnswerTrue(has2) ? " - REFUSED: the 0-point item stays in the inventory" : "",
            static_cast<unsigned long long>(hm));
        NaeBreakLatch(w, cw2);   // ps43 L2: no engine auto-equip of the sidearm after the break
    }

    // durability lending (ext g_wb.lend): a swing on the last durability
    // point lends 1 so the engine's contact cannot remove the weapon first;
    // the contact plays it back at 1 or refunds if the hit was on a downed player.
    void SwingStart(uint64_t w, int64_t hp)
    {
        if (g_own.lend && g_own.lendW == w) return;
        if (Off() || hp != 1 || !w || ClassOf(w) == kClassMachete || g_own.pend != Own::Pend::kNone ||
            (melee_duel::State().on && melee_duel::State().slot >= 0)) return;
        const uint64_t two = 2;
        WeaponHealth2Set(static_cast<int64_t>(two));
        g_own.lend = 1; g_own.lendT60 = static_cast<uint64_t>(net::anim::paired::Get().t0Ms);
        g_own.lendW = w;
        TO1_LOG("wpnbreak: swing on the last durability point of %llx - 1 point lent (the break plays at the contact, the item leaves at the gesture's drop)",
            static_cast<unsigned long long>(w));
    }

    int Pending() noexcept { return g_own.pend != Own::Pend::kNone; }      // melee_duel.c: presses wait while the gesture / drop is pending
    int HoldLastPoint() noexcept { return g_own.pend != Own::Pend::kNone && g_own.zero; } // melee_duel.c: the break owns the last point now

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
        BreakWire m{};
        std::memcpy(&m, data, sizeof m);
        const uint64_t w = m.weapon;
        const BreakFlags fl{ .raw = m.flags };
        const bool two = fl.twoHanded != 0;
        if (!w || w == ~0ULL) return;
        if (ClassOf(w) < 0) return;   // not one of our melee items
        Peer& e = g_peer[sender];
        const uint64_t now = ClockMs();
        const uint64_t ent = HandEnt(sender);
        if (e.rxN == fl.raw && now - e.rxMs < 150) return;   // the duplicate datagram
        e.rxMs = now; e.rxN = fl.raw;
        if (fl.broke) {
            const uint64_t h = EsfxPlay(SfxOf(w), ent, "r_hand_prop");
            TO1_LOG("wpnbreak: slot%u's weapon broke - %s at its hand -> %llx",
                sender, SfxOf(w), static_cast<unsigned long long>(h));
            e.fbMs = now + static_cast<uint64_t>(kWbDropFbMs);
            e.keepW = w;
        }
        if (fl.gesture) {   // the gesture message: the drop frame is scheduled from it
            e.fbMs = 0; e.keepW = w;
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
                int ok = HideItem(e.w, e.w);
                (void)ok;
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
        const uint64_t cw = [] {
            const uint64_t w = engine::backpack_prop::CurrentWeapon();
            return w == ~0ULL ? 0ull : w;
        }();
        const int class_cw = cw ? ClassOf(cw) : -1;
        const bool held_melee = cw && class_cw >= 0 && class_cw != kClassMachete && HasDurability(cw);
        if (held_melee) {
            const int64_t hp = WeaponHealth2Get();
            if (cw != g_own.lastW) { g_own.lastW = cw; g_own.lasthp = -1; }
            if (hp >= 0 && hp < 1000) {
                if (hp == 0 && g_own.lasthp > 0 && g_own.pend == Own::Pend::kNone)
                    BreakWeapon(cw, "durability read 0 in hand");
                g_own.lasthp = hp; g_own.seen = now;
            }
        } else if (g_own.lastW) {
            // the item left the hand: a break if its last durability was the
            // final point and a swing / paired move ran just now (a plain swap
            // keeps >= 1 hp and no swing).
            int contact_now = g_own.swingAt && now >= g_own.swingAt && now - g_own.swingAt < 45;
            int our_holster = g_own.unarmExec && g_own.unarmWeapon == g_own.lastW;
            if (g_own.lasthp >= 0 && g_own.lasthp <= 1 && now - g_own.seen < 30 &&
                g_own.busyMs && now - g_own.busyMs < 180 && engine::local_player::Health() > 0.0f && g_own.pend == Own::Pend::kNone) {
                if (contact_now && !our_holster)
                    BreakWeapon(g_own.lastW, "last durability point, item gone from the hand right after a swing");
                else {
                    static int nl;
                    if (nl++ < 20)
                        TO1_LOG("wpnbreak: %llx (1 point) left the hand %s - no break, the point stays",
                            static_cast<unsigned long long>(g_own.lastW),
                            our_holster ? "for our unarmed execution / interrogation (put away, back at its end)"
                                        : "with no contact of ours in the last 45 frames (a holster / swap)");
                }
            }
            if (now - g_own.seen >= 30 || g_own.lasthp == 0) g_own.lastW = 0;
        }

        // ---- our gesture / drop ----
        if (g_own.pend != Own::Pend::kNone) {
            const bool busy = net::anim::paired::Active() || net::anim::psync::Active();
            if (busy) g_own.busyMs = now;
            if (now - g_own.t0Ms > static_cast<uint64_t>(kWbDeferMaxMs)) {
                TO1_LOG("wpnbreak: gesture dropped (a paired move kept us busy too long)");
                g_own.pend = Own::Pend::kNone;
                ZeroPoint("no gesture");
                if (!net::match::downed::IsDown() && engine::local_player::Health() > 0.0f)
                    TakeOut(g_own.w, "no gesture");
            } else if (g_own.pend == Own::Pend::kGesture && now - g_own.t0Ms >= static_cast<uint64_t>(GestureDelay()) && !busy) {
                const int gr = Gesture(SID("player"), g_own.two, "own body");
                if (gr == 2 && g_own.zero && g_own.gtries++ < 6) return;   // asked again next frame
                if (gr) SendBreak(0, BreakFlags{ .raw = static_cast<uint8_t>(2u | (g_own.two ? 4u : 0u)) }, g_own.w);
                g_own.dropMs = now;
                g_own.pend = Own::Pend::kDrop;
            } else if (g_own.pend == Own::Pend::kDrop && now - g_own.dropMs >= static_cast<uint64_t>(kWbDropMs)) {
                ZeroPoint("drop frame");
                HideOwn();
                TakeOut(g_own.w, "drop frame");
                SendBreak(0, BreakFlags{ .raw = static_cast<uint8_t>(2u | (g_own.two ? 4u : 0u)) }, g_own.w);
                g_own.pend = Own::Pend::kNone;
            }
        }

        // ---- auto-equip hold-off (ext ps43) ----
        NaeTick(now);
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
            const uint64_t r = PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
            TO1_LOG("wpnbreak: broken item out of our hand (holster-player-weapon-instantly -> %llx)",
                static_cast<unsigned long long>(r));
            return;
        }
        // a puppet's item: the hide is the visual drop; no engine prop-drop native known
        TO1_LOG("wpnbreak: slot%u broken item stays on the puppet (hide only, no thrown prop)", slot);
    }
    void SendBreak(uint32_t slot, BreakFlags flags, uint64_t weapon) noexcept
    {
        // MSG_WPNBREAK wire, sent twice (broadcast).
        if (slot >= kMaxPeers) return;
        if (!weapon || weapon == ~0ULL) return;
        const BreakWire m{ .flags = flags.raw, .weapon = weapon };
        for (int i = 0; i < 2; ++i)
            net::session::SendEventRaw(static_cast<uint8_t>(NEVT_WPNBREAK),
                reinterpret_cast<const uint8_t*>(&m), sizeof m, kBroadcast);
    }

    void HideOwn() noexcept
    {
        // hide our own broken item via the draw-control visibility byte
        const uint64_t cw = engine::backpack_prop::CurrentWeapon();
        if (!cw) return;
        HideItem(cw, cw);
    }

} // namespace gameplay::wpnbreak
