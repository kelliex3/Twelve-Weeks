// Armour-rig look decision and twins (ext ArmorRigOn / ArmorRigTwinIdx /
// ArmorRigTwinName / WtwinInit / ArmorWinter*). Split from armor-rig.cpp: it owns
// the twin cache, not the per-body mesh apply.

#include "engine/character/armor-rig.hpp"

#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string_view>

namespace engine::armor_rig {

    namespace {

        // ext AR_LOG (cap 200).
        int g_arLog;
        #define AR_LOG(...) do { if (g_arLog < 200) { g_arLog++; TO1_LOG(__VA_ARGS__); } } while (0)

        // ---- decision / twins --------------------------------------------------------------

        int      g_armorRig = -1;             // -1 not decided yet, 0 off, 1 on
        uint64_t g_twin[kRigN];
        uint64_t g_nextTry;
        int      g_tries;

        int ArmorRigFileOff()
        {
            return engine::exe_side::Exists("t2r-no-armor-rig.txt") ? 1 : 0;
        }

        // ext WtwinInit: the winter looks' armoured twins answer as the row of the pool look they
        // replace.
        uint64_t g_wtwin[2][kFlN];
        int      g_wtwinRow[2][kFlN];
        int      g_wtwinDone;

        void WtwinInit();

        int WinterTwinRowRaw(uint64_t sid)
        {
            WtwinInit();
            for (int t = 0; t < 2; t++)
                for (int k = 0; k < kFlN; k++)
                    if (g_wtwin[t][k] && g_wtwin[t][k] == sid)
                        return g_wtwinRow[t][k];
            return -1;
        }

        int WinterWlfKRaw(uint64_t look)
        {
            WtwinInit();
            for (int k = 0; look && k < kFlN; k++)
                if (g_wtwin[1][k] && g_wtwin[1][k] == look)
                    return k;
            return -1;
        }

        int WinterTwinNameRaw(const char* look, char* out)
        {
            WtwinInit();
            for (int t = 0; t < 2; t++)
                for (int k = 0; k < kFlN; k++)
                    if (g_wtwin[t][k]
                        && std::strncmp(look, FactionWinter(t, k), 0x28) == 0) {
                        std::snprintf(out, 0x28, "%s%s", look, kSuffix);
                        return 1;
                    }
            return 0;
        }

        void WtwinInit()
        {
            if (g_wtwinDone)
                return;
            for (int t = 0; t < 2; t++)
                for (int k = 0; k < kFlN; k++) {
                    g_wtwin[t][k] = 0;
                    g_wtwinRow[t][k] = -1;
                    if (!FactionWinter(t, k) || !FactionLook(t, k))
                        continue;
                    for (int i = 0; i < kRigN; i++)
                        if (std::strcmp(FactionLook(t, k), Base(i)) == 0)
                            g_wtwinRow[t][k] = i;
                    char tw[64];
                    std::snprintf(tw, sizeof tw, "%s%s", FactionWinter(t, k), kSuffix);
                    if (g_wtwinRow[t][k] >= 0
                        && g_twin[g_wtwinRow[t][k]]
                        && LookExists(tw) == 1)
                        g_wtwin[t][k] = SID(tw);
                }
            g_wtwinDone = 1;
            AR_LOG("armor rig: winter armoured twins %s\n",
                (g_wtwin[1][0] || g_wtwin[0][0])
                    ? "loaded"
                    : "not in this build (winter looks wear no helmet / vest)");
        }

    } // namespace

    bool On()
    {
        if (g_armorRig >= 0)
            return g_armorRig != 0;
        if (ArmorRigFileOff()) {
            g_armorRig = 0;
            AR_LOG("armor rig: OFF (t2r-no-armor-rig.txt) - rigid attach\n");
            return false;
        }
        const uint64_t now = engine::frame::Ms();
        if (now < g_nextTry)
            return false;
        g_nextTry = now + 2000;
        const int base = LookExists(Base(0));      // checks the lookup itself
        if (base < 0) {
            g_armorRig = 0;
            AR_LOG("armor rig: OFF (look2 lookup prologue mismatch) - rigid attach\n");
            return false;
        }
        if (!base) {            // looks not resolvable yet: keep trying, rigid attach meanwhile
            if (!(g_tries++ % 30))
                AR_LOG("armor rig: base look %s not found yet (try %d) - retrying, rigid attach meanwhile\n",
                    Base(0), g_tries);
            return false;
        }
        int ok = 1;
        for (int i = 0; i < kRigN; i++) {
            char tw[64];
            std::snprintf(tw, sizeof tw, "%s%s", Base(i), kSuffix);
            g_twin[i] = SID(tw);
            if (LookExists(tw) != 1) {
                if (i >= kRigMaleN) {       // the female twins are optional
                    g_twin[i] = 0;
                    AR_LOG("armor rig: female armoured look %s is not loaded - that look keeps the rigid attach\n", tw);
                } else {
                    AR_LOG("armor rig: armoured look %s is not loaded\n", tw);
                    ok = 0;
                }
            }
        }
        g_armorRig = ok;
        AR_LOG(ok
            ? "armor rig: on (%d armoured looks loaded; helmet + vest are skinned look parts)\n"
            : "armor rig: OFF (this build has no armoured looks) - rigid attach\n", kRigN);
        return ok != 0;
    }

    int TwinIdx(uint64_t look)
    {
        if (g_armorRig != 1 || !look)
            return -1;
        if (const int composed = net::ui::customize::compose::RowOfLook(look, 0);
            composed >= 0)
            return composed;
        for (int i = 0; i < kRigN; i++)
            if (g_twin[i] == look)
                return i;
        return WinterTwinRowRaw(look);
    }

    int TwinName(const char* look, char* out)
    {
        if (!look || !*look || !On())
            return 0;
        const std::string_view v(look, strnlen(look, kLookFieldCap));
        if (v.size() >= kLookFieldCap)
            return 0;
        const std::string_view suffix(kSuffix);
        if (v.size() > suffix.size() && v.ends_with(suffix)) {
            std::memcpy(out, v.data(), v.size() + 1);
            return 1;
        }
        for (int i = 0; i < kRigN; i++)
            if (g_twin[i] && v == Base(i)) {
                std::snprintf(out, kLookFieldCap, "%s%s", look, kSuffix);
                return 1;
            }
        return WinterTwinNameRaw(look, out);
    }

    int PistolRow(uint64_t look) noexcept
    {
        if (!look) return -1;
        const int t = TwinIdx(look);
        if (t >= 0) return t < kRigN ? t : -1;
        for (int i = 0; i < kRigN; ++i)
            if (SID(Base(i)) == look) return i;
        // A winter look answers as the row of the pool look it replaces.
        for (int f = 0; f < 2; ++f)
            for (int k = 0; k < kFlN; ++k) {
                const char* wn = FactionWinter(f, k);
                if (!wn || !FactionLook(f, k)) continue;
                char withSuffix[0x40];
                std::snprintf(withSuffix, sizeof withSuffix, "%s%s", wn, kSuffix);
                if (SID(wn) != look && SID(withSuffix) != look) continue;
                for (int i = 0; i < kRigN; ++i)
                    if (!std::strcmp(FactionLook(f, k), Base(i))) return i;
            }
        return -1;
    }

    int PistolRole(int look) noexcept
    {
        return look == 6 || look == 8 || look == 14 ? 0
            : (look <= 5 || look == 12 || look == 13) ? 1 : 2;
    }

    int WinterWlfK(uint64_t look)
    {
        return WinterWlfKRaw(look);
    }

    int WinterTwinRow(uint64_t look)
    {
        return WinterTwinRowRaw(look);
    }

} // namespace engine::armor_rig
