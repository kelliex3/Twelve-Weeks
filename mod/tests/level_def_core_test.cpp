// Standalone harness for the LevelDefCollection layout:
//   g++ -std=c++20 -w -D__fastcall= -D__cdecl= -D__stdcall= -I mod/src
//       mod/tests/level_def_core_test.cpp -o /tmp/level_def_core_test && /tmp/level_def_core_test

#include "engine/types/level-def.hpp"

#include <cstdio>

namespace {

    using namespace engine::types;

    int fails = 0;
    void Check(bool ok, const char* what)
    {
        std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
        if (!ok) ++fails;
    }

} // namespace

int main()
{
    Check(sizeof(LevelDefEntry) == 0x18, "an entry is 0x18 bytes");
    Check(offsetof(LevelDefEntry, key) == 0x08 && offsetof(LevelDefEntry, def) == 0x10,
          "entry is hash / key / def");
    Check(sizeof(LevelDefTable) == 0x30, "the table header is 0x30 bytes");
    Check(offsetof(LevelDefTable, bitmap) == 0x08, "the occupancy bitmap is at +0x08");
    Check(offsetof(LevelDefTable, capacity) == 0x10, "the 64-bit capacity is at +0x10");
    Check(offsetof(LevelDefTable, bucketCount) == 0x18, "the bucket count is at +0x18");
    Check(offsetof(LevelDefTable, bitmapWords) == 0x20, "the bitmap words are at +0x20");
    Check(offsetof(LevelDefTable, capacity32) == 0x28, "the 32-bit capacity is at +0x28");
    Check(offsetof(LevelDefTable, count) == 0x2c, "the count is at +0x2c");
    Check(kLevelDefTableOffset == 0x5dd8, "the table sits at +0x5dd8 of the collection");
    Check(offsetof(LevelProcess, flag275) == 0x275, "the level flag is at +0x275");
    Check(offsetof(PackageProcess, level) == 0x9B0, "the package's level is at +0x9B0");
    Check(offsetof(Process, world) + offsetof(WorldTransform, background) == 0x130,
          "the level background is Process::world +0x30");

    LevelDefTable t{};
    t.capacity32 = 10912;
    t.count = 10854;
    Check(t.capacity32 == 10912 && t.count == 10854, "the capacity / count fields round-trip");

    if (fails) { std::printf("level def core: %d check(s) failed\n", fails); return 1; }
    std::printf("level def core: all checks passed\n");
    return 0;
}
