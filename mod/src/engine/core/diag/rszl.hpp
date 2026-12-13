#pragma once

// RSZL: the interior-zone lighting keys the Supermarket's zone symbols set that
// the RSZ tracker does not list (from rszl.c).
//
// The key table is the private generated `rszl_keys.h` (183 keys of the 13
// replayed region symbols, with their outdoor / indoor values). Gated with
// `__has_include`: without the table the module is inert.
//
// Once every 250 ms in a match it logs the keys whose live value changed
// ("RSZL") and every 20 s the live value with its outdoor / indoor expectation
// ("RSZLFULL"). Opt-out t2r-no-rszl.txt; release builds also need t2r-rsdiag.txt.
namespace engine::rszl {

    void Tick(bool inMatch);
    void Reset();

} // namespace engine::rszl
