// The item / weapon name table and the carried-inventory line of dpadlog. The
// table turns the engine's SIDs into the names the log shows; the line is
// rebuilt every few frames and printed only when its FNV signature changes
// (sid.hpp's kFnvOffset64 / kFnvPrime64, the engine's own string-id hash).

#include "gameplay/diag/dpadlog.hpp"
#include "gameplay/diag/dpadlog-internal.hpp"

#include "engine/script/script.hpp"
#include "log.hpp"
#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace gameplay::dpadlog::detail {

    namespace {

        const char* const kItems[] = {
            "pipe-bomb", "brick", "molotov", "bottle", "health-kit", "tennis-ball", "stun-bomb",
            "smoke-bomb", "trap-bomb", "fire-trap", "gift", "shiv", "trap-mine", "melee-upgrade",
        };
        constexpr int kItemCount = static_cast<int>(sizeof kItems / sizeof *kItems);

        const char* const kWeapons[] = {
            "pistol-beretta", "pistol-glock", "pistol-revolver-taurus", "pistol-xcaliber",
            "pistol-cz75-enforcer", "pistol-el-diablo", "pistol-snubby", "shotgun-shorty",
            "rifle-remington-bolt", "rifle-vepr", "rifle-m14-semi", "rifle-burst", "rifle-mpx5",
            "rifle-assault-firefly", "rifle-galil", "rifle-frontier", "rifle-milsniper",
            "rifle-vintage", "shotgun-baserri-over-under", "shotgun-dragon",
            "shotgun-remington-pump", "shotgun-tactical", "bow-ellie", "bow-explosive",
            "crossbow", "flamethrower", "machete", "hatchet", "two-by-four", "baseball-bat",
            "fireman-axe", "pipe", "hammer", "crowbar", "switchblade", "dagger-scar-lev-player",
            "knife-survival-mel-player", "abby-unarmed", "ellie-unarmed",
        };
        constexpr int kWeaponCount = static_cast<int>(sizeof kWeapons / sizeof *kWeapons);

        // One carried line and the room each section leaves in it.
        constexpr int kCarriedLineCap   = 900;
        constexpr int kListedReserve    = 80;
        constexpr int kNamedReserve     = 40;
        constexpr int kMaxInventory     = 200;
        constexpr uint64_t kFirstSignature = 1;   // differs from any computed one

        // How the item id and quantity are folded into the signature.
        constexpr int kQtyShiftListed  = 48;
        constexpr int kQtyShiftByName  = 40;

    } // namespace

    const char* ItemName(uint64_t s)
    {
        if (!s || s == kNoAnswer)
            return "none";
        for (int i = 0; i < kItemCount; ++i)
            if (s == SID(kItems[i]))
                return kItems[i];
        for (int i = 0; i < kWeaponCount; ++i)
            if (s == SID(kWeapons[i]))
                return kWeapons[i];
        return nullptr;   // no craft / dc name owner here
    }

    void LogCarried(bool first)
    {
        static uint64_t lastSig = kFirstSignature;
        static int probed = 0, natN = 0, natAt = 0, natW = 0;
        char buf[kCarriedLineCap];
        int o = 0;
        uint64_t sig = kFnvOffset64;
        const uint64_t n = DcName("player-inventory-get-num-items");
        if (!probed)
            natN = n != kNoAnswer;
        const int cnt = n != kNoAnswer && n < kMaxInventory ? static_cast<int>(n) : 0;
        int listed = 0;
        for (int i = 0; i < cnt && o < static_cast<int>(sizeof buf) - kListedReserve; ++i) {
            const uint64_t ix = static_cast<uint64_t>(i);
            const uint64_t it = DcName("player-inventory-get-item-at-index", 1, ix);
            if (!probed && i == 0)
                natAt = it != kNoAnswer;
            if (!it || it == kNoAnswer)
                continue;
            const uint64_t q = InvQty(it);
            const uint64_t iw = DcName("player-inventory-is-item-weapon?", 1, it);
            if (!probed && i == 0)
                natW = iw != kNoAnswer;
            const char* nm = ItemName(it);
            o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s%s x%llu",
                nm ? nm : "?", iw != kNoAnswer && (iw & kAnswerBoolMask) ? "[w]" : "",
                static_cast<unsigned long long>(q));
            if (!nm)
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), "(%llx)",
                    static_cast<unsigned long long>(it));
            sig = (sig ^ it ^ (q << kQtyShiftListed)) * kFnvPrime64;
            listed++;
        }
        o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " | by name:");
        int nn = 0;
        for (int i = 0; i < kItemCount && o < static_cast<int>(sizeof buf) - kNamedReserve; ++i) {
            const uint64_t q = InvQty(SID(kItems[i]));
            if (q) {
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s x%llu", kItems[i],
                    static_cast<unsigned long long>(q));
                sig = (sig ^ SID(kItems[i]) ^ (q << kQtyShiftByName)) * kFnvPrime64;
                nn++;
            }
        }
        if (!nn)
            o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " none");
        o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " | weapons:");
        int nw = 0;
        for (int i = 0; i < kWeaponCount && o < static_cast<int>(sizeof buf) - kNamedReserve; ++i) {
            const uint64_t id = SID(kWeapons[i]);
            const uint64_t hw = DcName("has-weapon?", 1, id);
            if (hw != kNoAnswer && (hw & kAnswerBoolMask)) {
                o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " %s", kWeapons[i]);
                sig = (sig ^ id) * kFnvPrime64;
                nw++;
            }
        }
        if (!nw)
            o += std::snprintf(buf + o, sizeof buf - static_cast<size_t>(o), " none");
        if (!probed) {
            probed = 1;
            TO1_LOG("dpad: carried probe - player-inventory-get-num-items %s (%llx), -get-item-at-index %s, -is-item-weapon? %s; has-weapon? over %d guns / melee",
                natN ? "native" : "NOT a native", static_cast<unsigned long long>(n),
                cnt ? (natAt ? "native" : "NOT a native") : "(not asked: no items)",
                cnt ? (natW ? "native" : "NOT a native") : "-", kWeaponCount);
        }
        if (sig == lastSig)
            return;
        lastSig = sig;
        TO1_LOG("dpad: carried (inventory list, %d entries):%s%s", listed, buf, first ? " [first]" : "");
    }

} // namespace gameplay::dpadlog::detail
