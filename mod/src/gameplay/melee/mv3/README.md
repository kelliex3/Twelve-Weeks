# melee/mv3

Melee v3: the deterministic melee sim, its rollback netcode, and the engine
glue that drives them. Ported from the ext's `mv3*.c` / `mv3*.h` amalgamation.

## Layers

| File | Origin | Rule |
|---|---|---|
| `types.hpp` | `tools/ext/mv3.h` | **Contract.** Names, layout and constants are pinned to the shared spec and the generated move table (`tools/mv3`). Do not rename or re-layout. |
| `sim.cpp` | `tools/ext/mv3_moves.h` (generated) + `mv3_sim.c` | **Contract.** The generated table uses internal linkage, so it stays in one TU. The hand-written sim below it follows the ext. |
| `net-core.hpp` | `tools/ext/mv3_net_core.h` | **Contract.** Header-only bubble session + rollback, organized as an umbrella over ordered parts (`net-core-types/sync/link/recv/tick.hpp`) - include only the umbrella. Its byte offsets are the wire format, now named (`InputWire`, `JoinWire`, ...). |
| `mv3-glue.{hpp,cpp}` | `tools/ext/mv3_glue.c` | **Mod-owned.** Engine / net seams, the `Mv3nIo` callbacks, bubble decisions. |
| `mv3-fx.{hpp,cpp}` | `tools/ext/mv3_fx.c` | **Mod-owned.** Presentation: every sim event becomes sound / voice / camera cues, rollback-safe. |
| `mv3-anim.{hpp,cpp}` | `tools/ext/mv3_anim.c` | **Mod-owned.** The live animation layer (clip + phase + root motion). The per-body puppet hold needs psync's channel suspension, which this tree does not expose yet. |

## Conventions

- **Contract files keep the ext's C style.** `Mv3In`, `MV3_*` macros and
  `Mv3SimInit` are shared with the generated table and the spec; they are not
  renamed for taste. The only change from the ext is the `melee::mv3`
  namespace.
- **Mod-owned files use the mod's C++ style.** `k`-prefixed constants, typed
  views (`engine/types/*.hpp`) instead of offsets, `engine::ptr` for pointer
  checks, `engine::frame::Ms()` for the wall clock.
- **Two clocks, never mixed:** `engine::frame::Ms()` (engine::frame::Ms) for
  presentation / bubble decisions, QPC microseconds (`engine::frame::NowMs()`
  × 1000) for the netcode's frame / RTT clock. The reference splits them the
  same way (`mv3n_qpc_us`).
- **Private generated headers are never committed.** The move table is in
  `sim.cpp`; key tables elsewhere gate on `__has_include`.
