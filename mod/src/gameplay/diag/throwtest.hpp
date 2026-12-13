#pragma once

#include <cstdint>

// throwtest.c: automated throwable test harness (dev only). A reads
// t2r-throwtest.txt and throws real pipe / nail bombs, molotovs, stun / smoke
// bombs or places a bomb near the target player B; nothing runs without the
// command file and no player is ever moved.
//
// This module is split by concern: throwtest.cpp (the harness state machine,
// the 8-direction probe and the public data API), throwtest-file.cpp (the job
// file poll / parser), throwtest-target.cpp (the target side and the verdict
// lines) and throwtest-throw.cpp (the real throw / placed-bomb commit through
// the engine's own spawn / velocity / send wrappers).
namespace gameplay::throwtest {

    enum Kind : int { kNail = 1, kMolo, kStun, kSmoke, kPlaced };
    inline constexpr int kMaxJob = 64;

    struct Job {
        int kind = 0, mode = 0, slot = -1, downedOk = 0;
        float dist = 0.0f, from = 6.0f;
        int waitS = 9;
        char text[80] = {};
    };

    const char* KindName(int k) noexcept;   // nail / molotov / stun / smoke / placed
    uint64_t    KindSid(int k) noexcept;    // the thrown item id

    int Load();                            // read + delete t2r-throwtest.txt
    int JobCount() noexcept;
    const Job* JobAt(int i) noexcept;
    int SlotDefault() noexcept;

    // The target's feet (its puppet locator); 0 = not available.
    int TargetPos(uint32_t slot, float out[3]) noexcept;
    int PickSlot(const Job* j) noexcept;
    // Direction i (45 deg steps) around the base angle.
    void SetBaseAng(int deg) noexcept;
    void Dir(int i, float* dx, float* dz) noexcept;

    // Place a bomb at `pos` for a "placed" job (the real placed-bomb owner).
    bool Place(const Job& j, int idx, const float pos[3], int ang) noexcept;
    // Spawn the real throwable at `T` and set its ballistic velocity (the engine's
    // own spawn / velocity wrappers, as the ext calls them).
    bool Throw(const Job& j, int idx, const float T[3], float dx, float dz, int ang) noexcept;

    // ---- target-side verdicts (the explosives / damage owner calls these on B) ----
    // Logged only on the target instance (t2r-throwtest-target.txt), in the ext's
    // line shapes. The ext's private throwtest_log.h is reimplemented here natively,
    // so no private header is required to build or read these lines.
    void VerdictBurst(int kind, int slot, const float pos[3], const float feet[3],
                      float dist, float reach, float scale) noexcept;
    void VerdictFriendly(int kind, int slot) noexcept;
    void VerdictNoteProbes(int reached, int best, float ratio) noexcept;
    void VerdictNoteDmg(float dmg) noexcept;
    void VerdictResult(int kind, int slot, const float pos[3], const float feet[3],
                       float hpBefore, float hpAfter, float vestBefore, float vestAfter) noexcept;
    void VerdictCopy(const float pos[3], const float burst[3]) noexcept;
    void VerdictStunned() noexcept;
    void VerdictFire(int ticks, float total, float secs) noexcept;

    void Tick(uint64_t nowMs);
    void Reset();

} // namespace gameplay::throwtest
