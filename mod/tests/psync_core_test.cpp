// Standalone C++17 test for the psync wire layout + BoundFrame (psync.hpp).

#include "net/anim/psync.hpp"

#include <cstdio>

namespace ps = net::anim::psync;

namespace { int g_fails = 0; void Check(bool ok, const char* what) {
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what); if (!ok) ++g_fails; } }

int main()
{
    static_assert(sizeof(ps::Wire) == 84, "psync_wire 84 bytes");
    static_assert(sizeof(ps::BoundFrame) == 0x50, "BoundFrame 0x50");
    Check(ps::kOpStart == 1 && ps::kOpAbort == 2 && ps::kOpEnd == 3 &&
          ps::kOpPing == 4 && ps::kOpPong == 5 && ps::kOpAck == 6, "PS_OP_*");
    Check(ps::kGunExec == 1 && ps::kMeleeExec == 2 && ps::kFinisher == 3 &&
          ps::kTackle == 4 && ps::kRevive == 5 && ps::kCtxdown == 6 && ps::kBodyShield == 7,
          "PS_* kinds");
    Check(ps::kFLethal == 0x01 && ps::kFAnchorVic == 0x02, "PS_F_*");
    Check(ps::kPsEndAttOut == 0x41, "kPsEndAttOut");
    Check(ps::kAbEscaped == 8, "PS_AB_ESCAPED");
    Check(ps::AbortName(0)[0]=='n' && ps::AbortName(8)[0]=='e', "abort names");

    ps::BoundFrame bf{};
    const float ap[7] = { 1, 2, 3, 0.1f, 0.2f, 0.3f, 0.9f };
    ps::BfMake(bf, ap);
    Check(bf.magic[0] == ps::kBfMagic && bf.magic[1] == ps::kBfMagic, "BF magic 0x7fcccccc");
    Check(bf.binding == 0, "unbound world");
    Check(bf.parent[7] == 1.0f, "identity parent");
    Check(bf.local[0]==1 && bf.local[1]==2 && bf.local[2]==3 && bf.local[3]==1.0f, "local pos + w=1");
    Check(bf.local[4]==0.1f && bf.local[7]==0.9f, "local quat xyzw");

    // packed wire is contiguous; op/ver/kind/flags order
    ps::Wire w{};
    w.op = ps::kOpStart; w.ver = ps::kVer; w.kind = ps::kBodyShield; w.uid = 0xABCD;
    const unsigned char* b = reinterpret_cast<const unsigned char*>(&w);
    Check(b[0]==1 && b[1]==ps::kVer && b[2]==ps::kBodyShield, "packed header order");

    if (g_fails == 0) std::printf("psync: all pass\n");
    return g_fails ? 1 : 0;
}
