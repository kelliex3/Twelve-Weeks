// Standalone harness for the native BODYSHIELD rules (tools/ext/bodyshield.h):
//   g++ -std=c++17 -Wall -Wextra -Werror -pedantic -I mod/src
//       mod/tests/bodyshield_core_test.cpp -o /tmp/opencode/bodyshield_core_test
//   /tmp/opencode/bodyshield_core_test
//
// Covers the tier table, the uid-derived prompt moment, the escape QTE, the aim-shield mash
// meter, the attacker / victim state machines, the end classes and the resend outbox.

#include "gameplay/bodyshield-core.hpp"
#include "sid/sid.hpp"

#include <cstdio>

namespace {

    using namespace gameplay::bodyshield::core;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }

    // Mash at a steady rate (presses per second; 0 = none) from the shield start: ms until
    // free, or -1 after 30 s.
    int MashTime(int lv, int iron, int hz)
    {
        Victim v;
        VicBegin(v, 7, lv, iron, false);
        VicShield(v, 0);
        int next = hz ? 0 : (1 << 30);
        for (int t = 0; t <= 30000; t += 1) {
            if (t >= next) {
                VicPressF(v, t);
                next += 1000 / hz;
            }
            if (t % 16 == 0 && VicTick(v, t) == kVEscape)
                return t;
        }
        return -1;
    }

    void TierTests()
    {
        Check(kCost[0] == 4 && kCost[1] == 6 && kCost[2] == 8, "cost 4 / 6 / 8 LP");
        for (int lv = 1; lv <= kLevels; ++lv) {
            const Tier t = TierFor(lv, 0);
            const Tier ti = TierFor(lv, 1);
            Check(t.kbMs == kQteOpenHiMs + t.qteZoneMs + kQteGraceMs + kNetMarginMs,
                  "kill block covers the latest prompt + zone + grace + margin");
            Check(ti.qteZoneMs == t.qteZoneMs * 3 / 2 && ti.kbMs > t.kbMs,
                  "Iron Grip I: zone x1.5 and the kill block follows");
            Check(t.kbMs < t.holdMaxMs, "the kill block ends before the hold runs out");
            Check(t.mashFastMs < t.mashIdleMs, "mashing beats waiting");
            if (lv > 1) {
                const Tier prev = TierFor(lv - 1, 0);
                Check(t.mashFastMs > prev.mashFastMs && t.mashIdleMs > prev.mashIdleMs
                          && t.holdMaxMs > prev.holdMaxMs,
                      "longer per level");
            }
        }
        Check(TierFor(0, 0).mashFastMs == 2500 && TierFor(9, 0).mashFastMs == 3500,
              "level clamps to 1..3");
    }

    void PromptTests()
    {
        int lo = 99999;
        int hi = 0;
        bool same = true;
        for (uint32_t u = 0; u < 5000; ++u) {
            const int open = QteOpenMs(u * 977u + 3u);
            if (open < lo) lo = open;
            if (open > hi) hi = open;
            if (open != QteOpenMs(u * 977u + 3u)) same = false;
        }
        Check(lo >= kQteOpenLoMs && hi <= kQteOpenHiMs && hi - lo > 300,
              "open moment in [700, 1100] and spread across uids");
        Check(same, "deterministic per uid");
        Check(QteOpenMs(0x01000001u) != QteOpenMs(0x01000002u)
                  || QteOpenMs(0x01000002u) != QteOpenMs(0x01000003u),
              "consecutive grabs differ");
    }

    void QteTests()
    {
        Check(QteJudge(100, 800, 450) == kQteNone, "far before: ignored");
        Check(QteJudge(600, 800, 450) == kQteBurn, "just before the prompt: burns");
        Check(QteJudge(800, 800, 450) == kQtePass && QteJudge(1280, 800, 450) == kQtePass,
              "zone + grace pass");
        Check(QteJudge(1281, 800, 450) == kQteLate, "after: late");
    }

    void VictimTests()
    {
        const uint32_t uid = 0x02000005u;
        Victim v;
        VicBegin(v, uid, 1, 0, false);
        const int open = v.openMs;
        Check(VicPressE(v, open - 500) == kVNone && v.qte == kQteNone,
              "an early stray press is ignored");
        Check(!VicQteOpen(v, open - 1) && VicQteOpen(v, open), "prompt shows at the open moment");
        Check(VicPressE(v, open + 200) == kVEscape && v.end == kEndQte && v.state == kGrabEnd,
              "press in the zone escapes");
        Check(VicPressE(v, open + 250) == kVNone, "nothing after the end");

        VicBegin(v, uid, 1, 0, false);
        Check(VicPressE(v, open - 100) == kQVteFail && v.qte == kQteBurn,
              "mash before the prompt burns it");
        Check(VicPressE(v, open + 10) == kVNone && v.state == kGrabHold,
              "no second try after a burn");
        Check(!VicKillOk(v, v.tier.kbMs - kNetMarginMs - 1) && VicKillOk(v, v.tier.kbMs),
              "kill accepted only past the kill block");

        VicBegin(v, uid, 1, 0, false);
        VicResult r = kVNone;
        for (int t = 0; t < 3000 && r == kVNone; t += 16)
            r = VicTick(v, t);
        Check(r == kQVteFail && v.qte == kQteLate, "no press: late");

        VicBegin(v, uid, 1, 2, true);
        r = kVNone;
        int at = -1;
        for (int t = 0; t < 3000 && r == kVNone; t += 16) {
            r = VicTick(v, t);
            at = t;
        }
        Check(r == kVEscape && v.end == kEndIron && at >= open && at < open + 16,
              "Iron Grip II passes at the open moment");

        VicBegin(v, uid, 1, 0, false);
        VicPressE(v, open + 10);
        Check(!VicKillOk(v, 5000), "an escaped victim refuses the kill");
    }

    void MashTests()
    {
        const int fast = MashTime(1, 0, 10);
        const int turbo = MashTime(1, 0, 40);
        const int tap = MashTime(1, 0, 3);
        const int none = MashTime(1, 0, 0);
        Check(fast >= 2450 && fast <= 2550, "10 presses/s frees in ~2.5 s");
        Check(turbo >= 2450, "40 presses/s is capped");
        Check(tap > 4000 && tap < 6500, "3 presses/s takes longer");
        const int f12 = MashTime(1, 0, 12);
        const int f15 = MashTime(1, 0, 15);
        Check(f12 >= 2400 && f12 <= 2600 && f15 >= 2400 && f15 <= 2600,
              "faster than the cap is never slower: 12 / 15 presses/s free in ~2.5 s");

        // 10 presses/s with frame jitter (alternating 85 / 115 ms): no press lost to the cap.
        Victim v;
        VicBegin(v, 7, 1, 0, false);
        VicShield(v, 0);
        int t = 0;
        int k = 0;
        int jitterAt = -1;
        for (int ms = 0; ms <= 10000 && jitterAt < 0; ++ms) {
            if (ms == t) {
                VicPressF(v, ms);
                t += (k++ & 1) ? 115 : 85;
            }
            if (ms % 16 == 0 && VicTick(v, ms) == kVEscape)
                jitterAt = ms;
        }
        Check(jitterAt >= 2400 && jitterAt <= 2650, "jittered 10 presses/s frees in ~2.5 s");
        Check(none >= 9200 && none <= 9300, "no press: 9.25 s wiggle");

        const int f2 = MashTime(2, 0, 10);
        const int f3 = MashTime(3, 0, 10);
        Check(f2 >= 2950 && f2 <= 3050 && f3 >= 3450 && f3 <= 3550,
              "levels II / III: 3.0 / 3.5 s");

        Victim early;
        VicBegin(early, 1, 1, 0, false);
        VicPressF(early, 10);
        Check(early.mash.presses == 0, "F before the shield does nothing");
    }

    void AttackerTests()
    {
        Attacker a;
        AttBegin(a, 1, 0);
        Check(AttStep(a, 500, false, true, false) == kANone && a.state == kGrabHold,
              "kill press inside the kill block is ignored");
        Check(AttStep(a, a.kbMs, false, true, false) == kAKill && a.state == kGrabKill,
              "kill after the block");
        Check(AttStep(a, a.kbMs + 100, false, false, true) == kARelease && a.end == kEndDamage,
              "damage during the finisher breaks it");

        AttBegin(a, 1, 0);
        AttAcc(a, a.kbMs + 300);
        Check(AttStep(a, a.tier.kbMs + 10, false, true, false) == kANone,
              "the victim's longer kill block (Iron Grip) wins");
        AttAcc(a, 50000);
        Check(a.kbMs < 10000, "an absurd ACC is ignored");

        AttBegin(a, 2, 0);
        Check(AttStep(a, 200, true, false, false) == kAShieldOn && a.state == kGrabShield,
              "aim raises the shield (even in the kill block)");
        Check(AttStep(a, 5000, true, true, false) == kANone && a.state == kGrabShield,
              "no choke / stab while shielding");
        Check(AttStep(a, 200 + a.tier.holdMaxMs + 500, true, false, false) == kANone,
              "the shield has no plain-hold timeout (the mash ends it)");
        Check(AttStep(a, 9000, false, false, false) == kARelease && a.end == kEndStopAim,
              "stop aiming: the victim breaks out");

        AttBegin(a, 1, 0);
        AttStep(a, 200, true, false, false);
        Check(AttStep(a, 200 + a.tier.mashIdleMs + kLostMs - 1, true, false, false) == kANone,
              "shield held up to the wiggle time + the lost-message margin");
        Check(AttStep(a, 200 + a.tier.mashIdleMs + kLostMs, true, false, false) == kARelease
                  && a.end == kEndTimeout,
              "the victim's MASH END lost: the attacker lets go itself");
        for (int lv = 1; lv <= kLevels; ++lv) {
            Attacker b;
            AttBegin(b, lv, 0);
            Check(AttShieldCapMs(b) - b.tier.mashIdleMs >= 5 * 190,
                  "shield cap leaves >= 5 x the 190 ms ping kick limit");
        }

        AttBegin(a, 1, 0);
        AttStep(a, 100, true, false, false);
        Check(AttStep(a, 116, true, false, true) == kARelease && a.end == kEndDamage,
              "damage while shielding: let go at once");
        AttBegin(a, 1, 0);
        Check(AttStep(a, 300, false, false, true) == kARelease && a.end == kEndDamage,
              "damage in a plain hold lets go too");
        AttBegin(a, 1, 0);
        Check(AttStep(a, a.tier.holdMaxMs - 1, false, false, false) == kANone
                  && AttStep(a, a.tier.holdMaxMs, false, false, false) == kARelease
                  && a.end == kEndTimeout,
              "hold timeout");
        Check(EndEscapes(kEndStopAim) && EndEscapes(kEndMash) && !EndEscapes(kEndKilled)
                  && !EndEscapes(kEndShotDead),
              "end classes");
        Check(EndName(kEndStopAim)[0] == 'S' && EndName(99)[0] == '?', "end names");
    }

    void LostEndTests()
    {
        Victim v;
        VicBegin(v, 0x03000001u, 1, 0, false);
        VicResult r = kVNone;
        int at = -1;
        for (int t = 0; t < 20000 && r != kVEscape; t += 16) {
            r = VicTick(v, t);
            at = t;
        }
        Check(r == kVEscape && v.end == kEndTimeout && at >= v.tier.holdMaxMs + kLostMs
                  && at < v.tier.holdMaxMs + kLostMs + 16,
              "hold cap: breaks out itself at hold max + 1000 ms");
        Check(EndEscapes(kEndTimeout), "a timeout counts as an escape (re-grab cooldown)");

        VicBegin(v, 0x03000001u, 1, 0, false);
        VicShield(v, 1000);
        r = kVNone;
        at = -1;
        for (int t = 1000; t < 30000 && r != kVEscape; t += 16) {
            r = VicTick(v, t);
            at = t;
        }
        Check(r == kVEscape && v.end == kEndMash,
              "a shield never hits the hold cap: the wiggle frees it");

        VicBegin(v, 0x03000001u, 1, 0, false);
        VicShield(v, 500);
        VicPressF(v, 600);
        VicPressF(v, 700);
        const float fill = v.mash.fill;
        VicShield(v, 800);
        Check(v.mash.fill == fill && v.mash.counted == 2,
              "a re-sent AIM does not reset the mash meter");
    }

    void WireTests()
    {
        const uint64_t move = MoveWord(2, kSetAbby, kDirRight);
        Check(MoveOk(move) && MoveLevel(move) == 2 && MoveSet(move) == kSetAbby
                  && MoveDir(move) == kDirRight,
              "move word round-trips level / set / dir");
        Check(!MoveOk(0) && !MoveOk(MoveWord(1, 2, 0)), "bad set is refused");

        Check(KillWeapon(kSetEllie) == SID("switchblade"),
              "Ellie's finisher is the switchblade");
        Check(KillWeapon(kSetAbby) == SID("abby-unarmed"),
              "Abby's finisher is unarmed");

        const char* att[3] = {};
        const char* vic[3] = {};
        float spd[3] = {};
        float cut[3] = {};
        Check(ChainOf(move, att, vic, spd, cut, 3), "chain resolves");
        Check(att[0] && vic[0] && att[1] && vic[1] && att[2] && vic[2],
              "every chain slot has both halves");
        Check(att[0] == Clips(kSetAbby).enter[kDirRight][0] && vic[2] == Clips(kSetAbby).escape[1],
              "the chain is enter / hold / escape of the move's set and dir");
        Check(sizeof(Wire) == 8 && sizeof(StartWire) == 10, "wire bodies stay 8 / 10 bytes");
        Check(ResendDue(0, 0) && !ResendDue(0, -1) && !ResendDue(kResendN, 99999)
                  && ResendDue(2, kResendAt[2]) && !ResendDue(2, kResendAt[2] - 1),
              "the outbox sends at 0 / 100 / 250 ms then stops");
    }

} // namespace

int main()
{
    TierTests();
    PromptTests();
    QteTests();
    VictimTests();
    MashTests();
    AttackerTests();
    LostEndTests();
    WireTests();
    std::printf(fails ? "%d FAILED\n" : "bodyshield: all pass\n", fails);
    return fails != 0;
}
