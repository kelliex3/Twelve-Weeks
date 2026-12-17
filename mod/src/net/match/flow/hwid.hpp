#pragma once

#include <cstdint>

// Native `hwid.c`: HWID report to the server (bans by hardware id) over the clan
// short connection. `hwid::Get` base hashes; this sends op 0xB2 [token][ver1][mask]
// [12B per present bit: first 12 bytes of SHA-256("T2R-HWID1" tag data)]; reply
// 0xB3 "ok=1". 3 tries, slow backoff, one gather per session. MACs left out.
namespace net::match::hwid {

    void Reset();
    void Tick(uint64_t now);      // `hwid_report_tick`
    bool Done(); int Tries();

} // namespace net::match::hwid
