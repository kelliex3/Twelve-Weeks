#pragma once

#include "engine/core/math.hpp"
#include <cmath>
#include <cstdint>

// Pure rules for the BODYSHIELD skill (tools/ext/bodyshield.h). No engine calls, no clock:
// every entry point takes the current time from the caller, so the two halves can be tested
// against each other offline.
//
// One grab is two state machines that share these rules and differ only in their role:
//   attacker (the shielder)  AttStep   the kill block, the aim shield, release on damage /
//                                      stop-aiming / hold timeout;
//   victim   (the grabbed)   VicPress*  the escape QTE judged on the victim's screen and the
//                                      F-mash meter of the aim shield.
// Times are milliseconds of each machine's own clock from the grab start. The victim's start
// is its arrival; the one-way latency is already skipped by the pair start, as the pin QTE does.

namespace gameplay::perks::bodyshield::core {

    inline constexpr int kLevels = 3;

    // LP cost per level: above every other skill level I except Jack of All Trades I
    // (5), and dearer per tier than any other skill.
    inline constexpr uint8_t kCost[kLevels] = { 4, 6, 8 };

    // ---- timings -------------------------------------------------------------------------
    inline constexpr int kQteOpenLoMs = 700;    // prompt opens at a uid-derived moment in [LO, HI]
    inline constexpr int kQteOpenHiMs = 1100;   // HI ~ SP's 1067 ms
    inline constexpr int kQteGraceMs = 30;      // same grace as the pin QTE
    inline constexpr int kQteBurnMs = 300;      // a press this early burns the QTE (anti-mash)
    inline constexpr int kNetMarginMs = 150;    // kill-block tail past the last pressable moment
    inline constexpr int kMashGapMs = 100;      // counted F presses capped at 1 / 100 ms
    inline constexpr int kMashBurst = 2;        // press credit kept (absorbs frame jitter)
    inline constexpr int kFfTailMs = 150;       // friendly fire survives this long after the shield
    inline constexpr float kReachM = 1.6f;      // grab start distance
    inline constexpr int kRegrabCoolMs = 8000;  // same shielder cannot regrab a freed victim before
    inline constexpr int kLostMs = 1000;        // end the grab after the other side's end is overdue
    inline constexpr int kResendN = 3;          // AIM / KILL / END copies
    inline constexpr int kResendAt[kResendN] = { 0, 100, 250 };

    // The ext's bs_resend_due: outbox holds `sent` copies, the first `since` ms ago.
    inline bool ResendDue(int sent, int since) noexcept
    {
        return sent >= 0 && sent < kResendN && since >= kResendAt[sent];
    }

    // ---- tier table ----------------------------------------------------------------------
    struct Tier {
        int qteZoneMs = 0;    // pressable length of the escape prompt (Iron Grip I: x1.5)
        int kbMs = 0;         // no choke / stab before this
        int holdMaxMs = 0;    // a grab neither aimed nor finished ends here
        int mashFastMs = 0;   // aim shield: free after this long at the mash cap
        int mashIdleMs = 0;   // aim shield: free after this long with no press (the wiggle)
    };

    inline int ClampLevel(int lv) noexcept
    {
        return lv < 1 ? 1 : lv > kLevels ? kLevels : lv;
    }

    inline Tier TierFor(int lv, int iron) noexcept
    {
        static const int kZone[kLevels] = { 450, 400, 350 };
        static const int kHold[kLevels] = { 6000, 7000, 8000 };
        static const int kFast[kLevels] = { 2500, 3000, 3500 };
        static const int kIdle[kLevels] = { 9250, 11100, 12950 }; // 9.25 s x FAST ratio

        Tier t;
        lv = ClampLevel(lv);
        t.qteZoneMs = kZone[lv - 1];
        if (iron >= 1)
            t.qteZoneMs = t.qteZoneMs * 3 / 2;
        t.kbMs = kQteOpenHiMs + t.qteZoneMs + kQteGraceMs + kNetMarginMs;
        t.holdMaxMs = kHold[lv - 1];
        t.mashFastMs = kFast[lv - 1];
        t.mashIdleMs = kIdle[lv - 1];
        return t;
    }

    // The prompt's open moment for a grab uid: the same on both machines and not guessable
    // from one grab to the next.
    inline int QteOpenMs(uint32_t uid) noexcept
    {
        const uint32_t h = ::engine::math::XxFinalize32(uid * ::engine::math::kXxPrime32_1);
        return kQteOpenLoMs + static_cast<int>(h % static_cast<uint32_t>(
            kQteOpenHiMs - kQteOpenLoMs + 1));
    }

    // ---- the escape QTE ------------------------------------------------------------------
    enum Qte : int {
        kQteNone = 0,   // far before the prompt: ignored
        kQtePass = 1,
        kQteBurn = 2,   // pressed just before the prompt
        kQteLate = 3,   // pressed after the zone
    };

    inline Qte QteJudge(int rel, int openMs, int zoneMs) noexcept
    {
        if (rel < openMs - kQteBurnMs)
            return kQteNone;
        if (rel < openMs)
            return kQteBurn;
        if (rel <= openMs + zoneMs + kQteGraceMs)
            return kQtePass;
        return kQteLate;
    }

    // ---- the aim-shield mash meter -------------------------------------------------------
    // fill 0..1; a counted press adds MashPerPress, time adds 1 / mashIdlePerMs. Mashing at the
    // cap fills it in exactly mashFastMs.
    struct Mash {
        float fill = 0.0f;
        float credit = 1.0f;
        int64_t lastPress = -1;  // the last credit refill
        int presses = 0;
        int counted = 0;
    };

    inline float MashPerPress(const Tier& t) noexcept
    {
        const float presses = static_cast<float>(t.mashFastMs) / static_cast<float>(kMashGapMs);
        const float idlePart = static_cast<float>(t.mashFastMs) / static_cast<float>(t.mashIdleMs);
        return (1.0f - idlePart) / presses;
    }

    inline void MashReset(Mash& m) noexcept
    {
        m = Mash{};
    }

    // A press counts while there is credit. Credit refills 1 per kMashGapMs, kept up to
    // kMashBurst: over time at most 10 counted / s, and a press a frame early is not lost.
    inline bool MashPress(Mash& m, int64_t now, const Tier& t) noexcept
    {
        m.presses++;
        if (m.lastPress >= 0 && now > m.lastPress) {
            m.credit += static_cast<float>(now - m.lastPress) / static_cast<float>(kMashGapMs);
            if (m.credit > static_cast<float>(kMashBurst))
                m.credit = static_cast<float>(kMashBurst);
        }
        m.lastPress = now;
        if (m.credit < 0.999f)
            return false;
        m.credit -= 1.0f;
        m.counted++;
        m.fill += MashPerPress(t);
        return true;
    }

    // 1 = full: the victim is free.
    inline bool MashTick(Mash& m, int dtMs, const Tier& t) noexcept
    {
        if (dtMs > 0 && dtMs < 1000)
            m.fill += static_cast<float>(dtMs) / static_cast<float>(t.mashIdleMs);
        if (m.fill > 1.0f)
            m.fill = 1.0f;
        return m.fill >= 0.9999f;
    }

    // ---- the grab as both machines see it ------------------------------------------------
    enum Grab : int {
        kGrabNone = 0,
        kGrabHold = 1,
        kGrabShield = 2,
        kGrabKill = 3,
        kGrabEnd = 4,
    };

    // How a grab ended: the wire's reason byte; the end pair follows from it.
    enum End : int {
        kEndNone = 0,
        kEndQte = 1,        // victim: escape prompt hit
        kEndMash = 2,       // victim: mash meter full
        kEndIron = 3,       // victim: Iron Grip II free escape
        kEndStopAim = 4,    // attacker stopped aiming
        kEndDamage = 5,     // attacker took damage
        kEndTimeout = 6,    // hold ran out without aim / kill
        kEndKilled = 7,     // the choke / stab finished
        kEndShotDead = 8,   // the victim died as a shield
        kEndGone = 9,       // a body is gone / downed / dead elsewhere
    };

    inline const char* EndName(int reason) noexcept
    {
        static const char* const kNames[] = {
            "none", "QTE", "MASH", "IRON GRIP", "STOP AIM", "DAMAGE",
            "TIMEOUT", "KILLED", "SHOT DEAD", "GONE",
        };
        return reason >= 0 && reason <= kEndGone ? kNames[reason] : "?";
    }

    inline bool EndEscapes(int reason) noexcept
    {
        return reason == kEndQte || reason == kEndMash || reason == kEndIron
            || reason == kEndStopAim || reason == kEndDamage || reason == kEndTimeout;
    }

    // ---- attacker ------------------------------------------------------------------------
    struct Attacker {
        int state = kGrabNone;
        int end = kEndNone;
        int lv = 1;
        int iron = 0;
        Tier tier;
        int kbMs = 0;       // max(own, the victim's ACC): Iron Grip can only lengthen it
        int aimed = 0;      // shield raised once: no choke / stab for the rest of the grab
        int shieldMs = 0;   // rel when the shield went up
    };

    enum AttAction : int {
        kANone = 0,
        kAShieldOn = 1,
        kAKill = 2,
        kARelease = 3,
    };

    inline void AttBegin(Attacker& a, int lv, int victimIron) noexcept
    {
        a = Attacker{};
        a.state = kGrabHold;
        a.end = kEndNone;
        a.lv = ClampLevel(lv);
        a.iron = victimIron;
        a.tier = TierFor(a.lv, victimIron);
        a.kbMs = a.tier.kbMs;
        a.aimed = 0;
        a.shieldMs = 0;
    }

    // The longest the shield can last: the victim's wiggle alone frees it by mashIdleMs on its
    // own screen (its AIM arrived one-way later). Past that + kLostMs its MASH END was lost.
    inline int AttShieldCapMs(const Attacker& a) noexcept
    {
        return a.tier.mashIdleMs + kLostMs;
    }

    inline void AttAcc(Attacker& a, int kbMs) noexcept
    {
        if (kbMs > a.kbMs && kbMs < 10000)
            a.kbMs = kbMs;
    }

    inline bool AttCanKill(const Attacker& a, int rel) noexcept
    {
        return a.state == kGrabHold && !a.aimed && rel >= a.kbMs;
    }

    // One frame: rel = ms since the grab start, aiming = the aim input, kill = the kill press
    // edge, hurt = we took damage this frame. A RELEASE sets a.end.
    inline AttAction AttStep(Attacker& a, int rel, bool aiming, bool kill, bool hurt) noexcept
    {
        switch (a.state) {
        case kGrabHold:
            if (hurt) { a.state = kGrabEnd; a.end = kEndDamage; return kARelease; }
            if (aiming) { a.state = kGrabShield; a.aimed = 1; a.shieldMs = rel; return kAShieldOn; }
            if (kill && AttCanKill(a, rel)) { a.state = kGrabKill; return kAKill; }
            if (rel >= a.tier.holdMaxMs) { a.state = kGrabEnd; a.end = kEndTimeout; return kARelease; }
            return kANone;
        case kGrabShield:   // once aiming, keep aiming: no stop, no choke, no stab
            if (hurt) { a.state = kGrabEnd; a.end = kEndDamage; return kARelease; }
            if (!aiming) { a.state = kGrabEnd; a.end = kEndStopAim; return kARelease; }
            if (rel - a.shieldMs >= AttShieldCapMs(a)) {
                a.state = kGrabEnd; a.end = kEndTimeout; return kARelease;   // the MASH END was lost
            }
            return kANone;
        case kGrabKill:     // damage before the kill moment breaks the finisher
            if (hurt) { a.state = kGrabEnd; a.end = kEndDamage; return kARelease; }
            return kANone;
        default:
            return kANone;
        }
    }

    // ---- victim --------------------------------------------------------------------------
    struct Victim {
        int state = kGrabNone;
        int end = kEndNone;
        Tier tier;
        int openMs = 0;       // prompt open (from the uid)
        Qte qte = kQteNone;   // result so far (NONE = still open)
        bool ironFree = false;
        Mash mash;
        int64_t lastMs = 0;   // last tick (the mash wiggle's dt)
    };

    enum VicResult : int {
        kVNone = 0,
        kVEscape = 1,
        kQVteFail = 2,
    };

    inline int VicHoldCapMs(const Victim& v) noexcept
    {
        return v.tier.holdMaxMs + kLostMs;
    }

    inline void VicBegin(Victim& v, uint32_t uid, int attLv, int iron, bool ironFree) noexcept
    {
        v = Victim{};
        v.state = kGrabHold;
        v.end = kEndNone;
        v.tier = TierFor(attLv, iron);
        v.openMs = QteOpenMs(uid);
        v.qte = kQteNone;
        v.ironFree = ironFree;
        MashReset(v.mash);
        v.lastMs = 0;
    }

    inline bool VicQteOpen(const Victim& v, int rel) noexcept
    {
        return v.state == kGrabHold && v.qte == kQteNone
            && rel >= v.openMs
            && rel <= v.openMs + v.tier.qteZoneMs + kQteGraceMs;
    }

    // The E press of the escape prompt (edge).
    inline VicResult VicPressE(Victim& v, int rel) noexcept
    {
        if (v.state != kGrabHold || v.qte != kQteNone)
            return kVNone;
        const Qte q = QteJudge(rel, v.openMs, v.tier.qteZoneMs);
        if (q == kQteNone)
            return kVNone;
        v.qte = q;
        if (q == kQtePass) {
            v.state = kGrabEnd;
            v.end = kEndQte;
            return kVEscape;
        }
        return kQVteFail;
    }

    // The F press of the shield mash (edge).
    inline void VicPressF(Victim& v, int rel) noexcept
    {
        if (v.state == kGrabShield)
            MashPress(v.mash, rel, v.tier);
    }

    // The attacker raised the shield (its AIM message): the mash starts now.
    inline void VicShield(Victim& v, int rel) noexcept
    {
        if (v.state == kGrabHold) {
            v.state = kGrabShield;
            MashReset(v.mash);
            v.lastMs = rel;
        }
    }

    // One frame.
    inline VicResult VicTick(Victim& v, int rel) noexcept
    {
        const int dt = static_cast<int>(rel - v.lastMs);
        v.lastMs = rel;
        if (v.state == kGrabHold) {
            if (v.qte == kQteNone && v.ironFree && rel >= v.openMs) {
                v.qte = kQtePass;
                v.state = kGrabEnd;
                v.end = kEndIron;
                return kVEscape;
            }
            if (v.qte == kQteNone && rel > v.openMs + v.tier.qteZoneMs + kQteGraceMs) {
                v.qte = kQteLate;
                return kQVteFail;
            }
            // The attacker's own hold timeout (or STOP AIM / DAMAGE END / AIM) never reached
            // us: break out ourselves. The attacker takes a victim's END as the victim's call.
            if (rel >= VicHoldCapMs(v)) {
                v.state = kGrabEnd;
                v.end = kEndTimeout;
                return kVEscape;
            }
            return kVNone;
        }
        if (v.state == kGrabShield && MashTick(v.mash, dt, v.tier)) {
            v.state = kGrabEnd;
            v.end = kEndMash;
            return kVEscape;
        }
        return kVNone;
    }

    // The attacker's KILL reached us: accepted only from a plain hold past the kill block
    // (our clock runs ~one-way behind the attacker's, so its press cannot arrive early).
    inline bool VicKillOk(const Victim& v, int rel) noexcept
    {
        return v.state == kGrabHold && v.qte != kQtePass
            && rel >= v.tier.kbMs - kNetMarginMs;
    }

    // ---- native wire ---------------------------------------------------------------------
    // The four ext ops keep their exact 8-byte body. `kOpStart` is a native extension used
    // because this mod has no psync START wire: ext clients drop an unknown op harmlessly.
    enum Op : uint8_t {
        kOpAcc = 1,
        kOpAim = 2,
        kOpEnd = 3,
        kOpKill = 4,
        kOpTest = 9,    // dev builds only
        kOpStart = 5,   // native only: the grab START (StartWire follows)
    };

#pragma pack(push, 1)
    struct Wire {
        uint8_t op;
        uint8_t reason;    // kOpAim: 1; kOpEnd: End; else 0
        uint16_t kbMs;     // kOpAcc: the victim's own kill block
        uint32_t uid;      // the grab's uid
    };

    struct StartWire {
        uint8_t op;        // kOpStart
        uint8_t level;     // the attacker's BODYSHIELD level
        uint8_t set;       // ClipSet (0 Ellie, 1 Abby)
        uint8_t dir;       // kDirBack / Left / Right
        uint32_t uid;
        uint16_t skipMs;   // one-way skip into the move
    };
#pragma pack(pop)

    static_assert(sizeof(Wire) == 8, "Wire layout");
    static_assert(sizeof(StartWire) == 10, "StartWire layout");

    // ---- move word -----------------------------------------------------------------------
    // The move word psync carries for a grab, as one bitfield over the packed
    // value: [tag u8][reserved][level u4][set u4][dir u4].
    enum Dir : int { kDirBack = 0, kDirLeft = 1, kDirRight = 2 };
    enum Set : int { kSetEllie = 0, kSetAbby = 1 };

    inline constexpr uint8_t kMoveTagByte = 0xB5;

    union MoveWordBits {
        uint64_t raw;
        struct {
            uint64_t dir   : 4;   // Dir
            uint64_t set   : 4;   // Set
            uint64_t level : 4;   // 1..3
            uint64_t rest  : 44;
            uint64_t tag   : 8;   // kMoveTagByte
        };
        static constexpr MoveWordBits From(uint64_t m) noexcept
        {
            MoveWordBits w{};
            w.raw = m;
            return w;
        }
    };
    static_assert(sizeof(MoveWordBits) == 8, "move word");

    inline uint64_t MoveWord(int lv, int set, int dir) noexcept
    {
        MoveWordBits w{};
        w.tag = kMoveTagByte;
        w.level = static_cast<uint64_t>(lv & 0xf);
        w.set = static_cast<uint64_t>(set & 0xf);
        w.dir = static_cast<uint64_t>(dir & 0xf);
        return w.raw;
    }

    inline bool MoveOk(uint64_t m) noexcept
    {
        const MoveWordBits w = MoveWordBits::From(m);
        return w.tag == kMoveTagByte
            && w.set <= static_cast<uint64_t>(kSetAbby)
            && w.dir <= static_cast<uint64_t>(kDirRight);
    }

    inline int MoveLevel(uint64_t m) noexcept { return ClampLevel(static_cast<int>(MoveWordBits::From(m).level)); }
    inline int MoveSet(uint64_t m) noexcept { return static_cast<int>(MoveWordBits::From(m).set); }
    inline int MoveDir(uint64_t m) noexcept { return static_cast<int>(MoveWordBits::From(m).dir); }

    // ---- clips ---------------------------------------------------------------------------
    // All from the SP melee DC player-meatshield-* sets. A grab is refused when any of these is
    // not resident, so a broken pair is never played.
    struct ClipSet {
        const char* enter[3][2];   // [dir][att, vic]
        const char* hold[2];
        const char* holdAim[2];
        const char* escape[2];
        const char* kill[2];
        float killS;               // the finisher's damage-character moment
        const char* killAbort[2];
        const char* dies[2];
        uint64_t killWeapon;
        const char* killWord;      // the attacker's prompt
    };

    inline const ClipSet& Clips(int set) noexcept
    {
        static const ClipSet kSets[2] = {
            {
                {
                    { "ellie-meatshield-enter-bkwd", "npc-meatshield-enter-bkwd" },
                    { "ellie-meatshield-enter-lt", "npc-meatshield-enter-lt" },
                    { "ellie-meatshield-enter-rt", "npc-meatshield-enter-rt" },
                },
                { "ellie-meatshield-struggle", "npc-meatshield-struggle" },
                { "ellie-meatshield-struggle-aim", "npc-meatshield-struggle-aim" },
                { "ellie-meatshield-pistol-npc-escapes--ellie",
                  "ellie-meatshield-pistol-npc-escapes--npc-f" },
                { "ellie-meatshield-knife-kill-loud-neck-slit--ellie",
                  "ellie-meatshield-knife-kill-loud-neck-slit--npc-f" },
                29.0f / 30.0f,
                { "ellie-meatshield-knife-stealth-kill-neck-jab-early-1--ellie",
                  "ellie-meatshield-knife-stealth-kill-neck-jab-early-1--npc-f" },
                { "ellie-meatshield-pistol-npc-dies-aiming--ellie",
                  "ellie-meatshield-pistol-npc-dies-aiming--npc-f" },
                0, "STAB",
            },
            {
                {
                    { "abby-meatshield-enter-bkwd--abby", "abby-meatshield-enter-bkwd--npc-f" },
                    { "abby-meatshield-enter-lt--abby", "abby-meatshield-enter-lt--npc-f" },
                    { "abby-meatshield-enter-rt--abby", "abby-meatshield-enter-rt--npc-f" },
                },
                { "abby-meatshield-struggle--abby", "abby-meatshield-struggle--npc-f" },
                { "abby-meatshield-struggle-aim--abby", "abby-meatshield-struggle-aim--npc-f" },
                { "abby-meatshield-pistol-npc-escapes--abby",
                  "abby-meatshield-pistol-npc-escapes--npc-f" },
                { "abby-meatshield-stealth-kill-gun-grab--abby",
                  "abby-meatshield-stealth-kill-gun-grab--npc-f" },
                167.0f / 30.0f,
                { "abby-meatshield-stealth-kill-gun-grab-abort--abby",
                  "abby-meatshield-stealth-kill-gun-grab-abort--npc-f" },
                { "ellie-meatshield-pistol-npc-dies-aiming--ellie",
                  "ellie-meatshield-pistol-npc-dies-aiming--npc-f" },
                0, "CHOKE",
            },
        };
        return kSets[set == kSetAbby ? kSetAbby : kSetEllie];
    }

    // The kill weapon is data, not a wire value: switchblade for Ellie, unarmed for Abby.
    inline uint64_t KillWeapon(int set) noexcept
    {
        // SID("switchblade") / SID("abby-unarmed") are FNV-1a 64 of the same names; keep the
        // pure header free of the SID header by spelling the two constants out.
        return set == kSetEllie ? 0xc7774a1b137f27cdull : 0x6ac05fba9c921900ull;
    }

    // Chain of the START: enter(dir), hold, escape. `att` / `vic` receive 3 clip names.
    inline bool ChainOf(uint64_t move, const char** att, const char** vic,
                        float* spd, float* cut, int max) noexcept
    {
        if (max < 3 || !MoveOk(move) || !att || !vic || !spd || !cut)
            return false;
        const ClipSet& s = Clips(MoveSet(move));
        const int dir = MoveDir(move);
        const char* const atts[3] = { s.enter[dir][0], s.hold[0], s.escape[0] };
        const char* const vics[3] = { s.enter[dir][1], s.hold[1], s.escape[1] };
        for (int i = 0; i < 3; ++i) {
            att[i] = atts[i];
            vic[i] = vics[i];
            spd[i] = 1.0f;
            cut[i] = 0.0f;
        }
        return true;
    }

    // ---- deterministic pair placement ----------------------------------------------------
    // The authored psync ap channels are not in this checkout either, so both screens
    // agree on a root pair: the shielder holds the victim in front of itself along its
    // own facing yaw. The clips published by the chain pose the two halves; this only
    // places the roots.
    struct PairPlace {
        float attPos[3] = { 0.0f, 0.0f, 0.0f };
        float vicPos[3] = { 0.0f, 0.0f, 0.0f };
        float yaw = 0.0f;
    };

    inline PairPlace PairFor(const float attRoot[3], float yaw, float gap = 0.55f) noexcept
    {
        PairPlace out;
        if (!attRoot || !::engine::math::IsFinite(attRoot[0] + attRoot[1] + attRoot[2] + yaw))
            return out;
        out.attPos[0] = attRoot[0];
        out.attPos[1] = attRoot[1];
        out.attPos[2] = attRoot[2];
        out.vicPos[0] = attRoot[0] + std::sin(yaw) * gap;
        out.vicPos[1] = attRoot[1];
        out.vicPos[2] = attRoot[2] + std::cos(yaw) * gap;
        out.yaw = yaw;
        return out;
    }

} // namespace gameplay::perks::bodyshield::core
