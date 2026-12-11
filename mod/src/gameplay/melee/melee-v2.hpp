#pragma once

// melee v2 (a recode of the melee system after a root problem in the layered
// design). tools/ext/melee_v2.c. ONE switch that retires the layers that fought
// over the body and the button:
//   - no turn-based exchange (mex / mseq / mqte): every swing is a free swing,
//   - windup keeps SP speed (no tell speed-up / x0.65 slow-down; swish + grunt),
//   - a blow always shows on the victim: no graze, no immune window, a blow mid
//     swing cancels our swing and plays the reaction (SP),
//   - a melee press during the cadence lock is never dropped while not hit
//     (fires when the lock ends).
// `t2r-melee-v1.txt` = the old layers back. Transcribed, unverified.
namespace gameplay::melee_v2 {

    // `mv2_on`: ON when `t2r-melee-v1.txt` is ABSENT. Re-read every 2 s.
    bool On();
    bool& OnRef();   // settable for the native seam

} // namespace gameplay::melee_v2
