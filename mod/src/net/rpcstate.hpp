#pragma once

#include <cstdint>

// Native `rpcstate.c`: in-game Discord Rich Presence state file for launcher.
// Writes `t2r-rpc-state.txt` (`v=1`, `key=value`, `st=...`, `map`, `mode`, `lv`,
// `elv`, `in`, `ein`, `inn`, `box`, `ebox`, `dn`, `x`, `clan`, `wk`, `day`, `sv`,
// `t0`, `np`, `npmax`, `win`, `moden`). Atomic tmp+rename, 1 s compose, 10 s
// heartbeat, `t2r-no-rpc.txt` removes. No Discord socket; no raw VA.
namespace net::rpcstate {

    void Reset(); void Tick(uint64_t now); bool Off();

} // namespace net::rpcstate
