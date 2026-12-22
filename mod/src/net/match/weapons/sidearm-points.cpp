// The attach-point resolver swap (ext pist_resolve's pistol / bag tables).
// A mid hook rewrites the requested SID before the original lookup runs.
//
// The knife-swing window and the in-place table re-patch are included. The
// re-patch keeps the ext's pristine-snapshot rule; its shared-table conflict
// check is the simple two-look test. The ext's spawn audit logging is not
// ported (diagnostics only), and the second-sidearm choice uses
// PistolHasSecond instead of the ext's per-slot bookkeeping.

#include "sidearm-points.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/memory/patch.hpp"
#include "engine/types/prop.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "log.hpp"
#include "sid/sid-name.hpp"
#include "sid/sid.hpp"

#include <safetyhook.hpp>

#include <cstdint>
#include <cstdio>

namespace net::match::weapons::sidearm_points {

    namespace {

        SafetyHookMid g_hook{};   // the mid hook keeps the original resolver
        bool g_tried = false;
        bool g_on = false;

        const engine::types::AttachEntry* Entries(const engine::types::AttachSystem* set,
                                                  std::uint32_t& n)
        {
            n = set ? set->count : 0;
            if (!set || !n || !set->entries || n > 256) return nullptr;
            return engine::ptr::ReadableArray(set->entries, n) ? set->entries : nullptr;
        }

        // The Seraphite per-gun back-holster points (scar_guns.h).
        struct GunPoint {
            std::uint64_t alias = 0, male = 0, female = 0;
            char aliasName[64]{}, maleName[64]{}, femaleName[64]{};
        };
        const GunPoint& Gun(int i)
        {
            static GunPoint t[5];
            static bool init = false;
            if (!init) {
                init = true;
                static const char* const kGuns[] = {
                    "pistol-cz75-enforcer", "pistol-cz75-enforcer-supp",
                    "pistol-el-diablo", "pistol-revolver-taurus", "pistol-xcaliber",
                };
                static const char* const kPre[] = { "t2r_ph_", "t2r_pbm_", "t2r_pbf_" };
                for (int g = 0; g < 5; ++g) {
                    std::snprintf(t[g].aliasName, sizeof t[g].aliasName, "%s%s", kPre[0], kGuns[g]);
                    std::snprintf(t[g].maleName, sizeof t[g].maleName, "%s%s", kPre[1], kGuns[g]);
                    std::snprintf(t[g].femaleName, sizeof t[g].femaleName, "%s%s", kPre[2], kGuns[g]);
                    t[g].alias  = SID(t[g].aliasName);
                    t[g].male   = SID(t[g].maleName);
                    t[g].female = SID(t[g].femaleName);
                }
            }
            return t[i];
        }

        int GunIndex(std::uint64_t sid)
        {
            for (int i = 0; i < 5; ++i)
                if (Gun(i).alias == sid) return i;
            return -1;
        }

        // The registration can lag the spawn by a few frames: fall back to the
        // local player's spawn look, like the ext's own-look hint.
        int LookOf(const void* sys)
        {
            int look = engine::armor_rig::PistolLookOf(sys);
            if (look >= 0) return look;
            const NetPlayer* me = NetPlayers::Local();
            return me && me->look[0] ? engine::armor_rig::PistolRow(SID(me->look)) : -1;
        }

        bool Has(const engine::types::AttachEntry* e, std::uint32_t n, std::uint64_t sid)
        {
            for (std::uint32_t k = 0; k < n; ++k)
                if (e[k].sid == sid) return true;
            return false;
        }

        // ext PistMap's first half: the sidearm holster names this look really has.
        std::uint64_t MapSidearm(const engine::types::AttachEntry* e, std::uint32_t n,
                                 std::uint64_t sid, const void* sys)
        {
            const std::uint64_t gunHolster = SID("gun_holster");
            const std::uint64_t thighReq   = SID("thigh_pistol_holster");
            const std::uint64_t slotTwo    = SID("targPistolSlotTwo");
            const std::uint64_t second     = SID("t2r_pistol_second");
            const int gi = GunIndex(sid);
            const bool first = sid == gunHolster || sid == thighReq || sid == slotTwo || gi >= 0;
            const bool sec = sid == second;
            if (!first && !sec) return sid;

            const int look = LookOf(sys);
            if (look < 0) return sid;
            const bool female = look >= 12;
            const std::uint64_t thigh = female ? SID("t2r_pt_f") : SID("t2r_pt_m");

            char nm[24];
            if (sec) {
                const std::uint64_t sp = engine::armor_rig::SecondHolsterPoint(look);
                if (sp && Has(e, n, sp)) return sp;    // second_holster.h's own point
                std::snprintf(nm, sizeof nm, "t2r_pw2_%d", look);
                const std::uint64_t own2 = SID(nm);
                if (Has(e, n, own2)) return own2;
                return Has(e, n, thigh) ? thigh : sid;
            }

            std::snprintf(nm, sizeof nm, "t2r_pw_%d", look);
            const std::uint64_t own = SID(nm);
            const int role = engine::armor_rig::PistolRole(look);
            if (role == 1) {                       // Seraphite: the back holster
                if (gi >= 0) {
                    const GunPoint& gp = Gun(gi);
                    const std::uint64_t p = female ? gp.female : gp.male;
                    if (Has(e, n, p)) return p;
                }
                if (Has(e, n, own)) return own;
                const std::uint64_t back = female ? SID("t2r_pb_f") : SID("t2r_pb_m");
                return Has(e, n, back) ? back : sid;
            }
            if (role == 0)                          // own thigh pouch
                return Has(e, n, thigh) ? thigh : sid;
            return Has(e, n, own) ? own : sid;       // added holster
        }

        // The worn-bag stow points (ext BsMap).
        std::uint64_t MapBag(const engine::types::AttachEntry* e, std::uint32_t n,
                             std::uint64_t sid)
        {
            struct Row { const char* asked; const char* point; };
            static constexpr Row kRows[] = {
                { "targLongGunSlotOne", "t2r_fc_g1" },
                { "targLongGunSlotTwo", "t2r_fc_g2" },
                { "machete_holster",    "t2r_fc_m"  },
            };
            for (const Row& r : kRows)
                if (sid == SID(r.asked)) {
                    const std::uint64_t p = SID(r.point);
                    if (Has(e, n, p)) return p;
                }
            return sid;
        }

        // ---- in-place table re-patch (ext PistPatchTable) ----------------------------
        inline constexpr int kSrc = 4 + 5;   // gun_holster, thigh, slotTwo, second + 5 gun aliases

        std::uint64_t SourceSid(int k)
        {
            switch (k) {
            case 0: return SID("gun_holster");
            case 1: return SID("thigh_pistol_holster");
            case 2: return SID("targPistolSlotTwo");
            case 3: return SID("t2r_pistol_second");
            default: return Gun(k - 4).alias;
            }
        }

        engine::types::AttachEntry* EntryOf(engine::types::AttachEntry* e, std::uint32_t n,
                                            std::uint64_t sid)
        {
            for (std::uint32_t k = 0; k < n; ++k)
                if (e[k].sid == sid) return e + k;
            return nullptr;
        }

        struct PatchState {
            const void* sys = nullptr;
            bool  have = false;
            std::uint8_t orig[kSrc][0x40]{};
            std::uint8_t last[kSrc][0x40]{};
            bool  present[kSrc]{};
        };
        PatchState g_patch[engine::armor_rig::kBodies];

        // ext PistSpawnLog: one line per new table / look.
        struct SpawnLog {
            const void* sys = nullptr;
            int look = -1;
        };
        SpawnLog g_spawnLog[engine::armor_rig::kBodies];
        int g_spawnN = 0;

        void LogTable(int idx, const engine::types::AttachEntry* e, std::uint32_t n,
                      const void* sys, int look)
        {
            if (idx < 0 || idx >= engine::armor_rig::kBodies || g_spawnN >= 160) return;
            SpawnLog& l = g_spawnLog[idx];
            if (l.sys == sys && l.look == look) return;
            l = SpawnLog{ sys, look };
            ++g_spawnN;
            char line[1200];
            int at = std::snprintf(line, sizeof line,
                "pistol point: spawn - slot %d look %d (%s, %s), table %p (%u entries):",
                idx, look, engine::armor_rig::Base(look),
                engine::armor_rig::PistolRole(look) == 1 ? "Seraphite" : "WLF",
                sys, n);
            for (int k = 0; k < kSrc && at > 0 && at < static_cast<int>(sizeof line) - 80; ++k) {
                const auto* se = EntryOf(const_cast<engine::types::AttachEntry*>(e), n, SourceSid(k));
                if (!se) continue;
                const std::uint64_t want =
                    MapBag(e, n, MapSidearm(e, n, SourceSid(k), sys));
                const char* sn = engine::sid::Name(SourceSid(k));
                const char* wn = engine::sid::Name(want);
                at += std::snprintf(line + at, sizeof line - at, " %s -> %s%s",
                    sn ? sn : "?", wn ? wn : "?",
                    want == SourceSid(k) ? "" : " (swapped)");
            }
            TO1_LOG("%s\n", line);
        }

        void Hook(SafetyHookContext& ctx)
        {
            if (!g_on) return;
            const auto* set = reinterpret_cast<const engine::types::AttachSystem*>(ctx.rcx);
            std::uint32_t n = 0;
            const auto* e = Entries(set, n);
            if (!e) return;

            // The in-place updater (0x141afa670) rewrites entries by index; it
            // must get the engine's own answer, exactly as the ext's check does.
            const std::uint64_t ra =
                engine::ptr::Load<std::uint64_t>(reinterpret_cast<const void*>(ctx.rsp));
            if (ra == engine::exe::GameModule() + engine::addresses::kAttachUpdaterLookupReturn)
                return;

            std::uint64_t asked = ctx.r8;

            // Knife swing: the held sidearm's put-away on targSpine answers
            // with its holster point for the swing + 1 s (ext's window).
            const std::uint64_t targSpine = SID("targSpine");
            static std::uint64_t parkSid = 0, parkUntil = 0;
            static const void*   parkSys = nullptr;
            const std::uint64_t  frame = engine::frame::Count();
            if (asked == targSpine
                && set == engine::armor_rig::PistolAttachOf(engine::armor_rig::kUs)) {
                const std::uint64_t held = engine::backpack_prop::CurrentWeapon();
                if (held && held != ~std::uint64_t{0}
                    && net::match::bloodbuild::core::IsKnife(held)
                    && MELEE::IN_ATTACK(SID("player"))) {
                    parkSid = engine::armor_rig::PistolSecond(engine::armor_rig::kUs)
                        ? SID("t2r_pistol_second") : SID("thigh_pistol_holster");
                    parkUntil = frame + 60;
                    parkSys = set;
                }
                if (parkSid && parkSys == set && frame < parkUntil)
                    asked = parkSid;
            }

            const std::uint64_t mapped = MapBag(e, n, MapSidearm(e, n, asked, set));
            if (mapped != ctx.r8)
                ctx.r8 = mapped;
        }

    } // namespace

    const char* PointName(std::uint64_t sid)
    {
        for (int g = 0; g < 5; ++g) {
            const GunPoint& t = Gun(g);
            if (sid == t.alias)  return t.aliasName;
            if (sid == t.male)   return t.maleName;
            if (sid == t.female) return t.femaleName;
        }
        static char buf[64];
        for (int look = 0; look < engine::armor_rig::kRigN; ++look) {
            if (sid == engine::armor_rig::SecondHolsterPoint(look)) {
                std::snprintf(buf, sizeof buf, "%s", engine::armor_rig::SecondHolsterPointName(look));
                return buf;
            }
            if (sid == engine::armor_rig::SecondHolsterPart(look)) {
                std::snprintf(buf, sizeof buf, "%s", engine::armor_rig::SecondHolsterPartName(look));
                return buf;
            }
            std::snprintf(buf, sizeof buf, "t2r_pw_%d", look);
            if (SID(buf) == sid) return buf;
            std::snprintf(buf, sizeof buf, "t2r_pw2_%d", look);
            if (SID(buf) == sid) return buf;
        }
        return nullptr;
    }

    void PatchTable(int idx, const void* attachTable, int look)
    {
        if (!g_on || idx < 0 || idx >= engine::armor_rig::kBodies || !attachTable
            || look < 0 || engine::flag::Present("t2r-no-pistol-patch.txt", 120))
            return;
        // One table, two looks: no single answer.
        for (int i = 0; i < engine::armor_rig::kBodies; ++i)
            if (i != idx && engine::armor_rig::PistolAttachOf(i) == attachTable
                && engine::armor_rig::PistolLookAt(i) != look)
                return;

        auto* set = reinterpret_cast<engine::types::AttachSystem*>(
            const_cast<void*>(attachTable));
        std::uint32_t n = 0;
        auto* e = const_cast<engine::types::AttachEntry*>(Entries(set, n));
        if (!e) return;

        LogTable(idx, e, n, attachTable, look);

        PatchState& st = g_patch[idx];
        if (st.sys != attachTable) { st = PatchState{}; st.sys = attachTable; }
        for (int k = 0; k < kSrc; ++k) {
            auto* se = EntryOf(e, n, SourceSid(k));
            st.present[k] = se != nullptr;
            if (!se) continue;
            if (!st.have) {
                std::memcpy(st.orig[k], se, 0x40);
                std::memcpy(st.last[k], se, 0x40);
            } else if (std::memcmp(se, st.orig[k], 0x40)
                       && std::memcmp(se, st.last[k], 0x40)) {
                st.have = false;   // the table was rebuilt: re-snapshot
                break;
            }
        }
        if (!st.have) {
            for (int k = 0; k < kSrc; ++k) {
                auto* se = EntryOf(e, n, SourceSid(k));
                if (se) {
                    std::memcpy(st.orig[k], se, 0x40);
                    std::memcpy(st.last[k], se, 0x40);
                } else {
                    std::memset(st.orig[k], 0, 0x40);
                    std::memset(st.last[k], 0, 0x40);
                }
            }
            st.have = true;
        }

        for (int k = 0; k < kSrc; ++k) {
            auto* se = EntryOf(e, n, SourceSid(k));
            if (!se) continue;
            const std::uint64_t want = MapBag(e, n, MapSidearm(e, n, SourceSid(k), attachTable));
            std::uint8_t out[0x40];
            std::memcpy(out, st.orig[k], 0x40);          // the pristine entry
            if (want != SourceSid(k)) {
                auto* te = EntryOf(e, n, want);
                if (!te) continue;
                int tk = -1;
                for (int j = 0; j < kSrc; ++j)
                    if (SourceSid(j) == want) tk = j;    // use the target's pristine entry
                std::memcpy(out, tk >= 0 ? st.orig[tk] : reinterpret_cast<std::uint8_t*>(te), 0x40);
                std::memcpy(out + 0x20, st.orig[k] + 0x20, 8);   // keep the sid
            }
            if (std::memcmp(se, out, 0x40) == 0) continue;
            if (engine::patch::WriteData(se, out, 0x40)) {
                std::memcpy(st.last[k], out, 0x40);
                TO1_LOG("pistol point: slot %d look %d: entry %d %s\n", idx, look, k,
                    want != SourceSid(k) ? "now the locator of its swapped point" : "restored");
            }
        }
    }

    bool Install()
    {
        if (g_tried) return g_on;
        g_tried = true;
        if (engine::flag::Present("t2r-no-pistol-point.txt", 120)) {
            TO1_LOG("pistol point: off (t2r-no-pistol-point.txt)\n");
            return false;
        }
        const std::uintptr_t resolver =
            engine::exe::GameModule() + engine::addresses::kAttachPointResolve;
        // No prologue bytes are known for this leaf; validate the two call
        // sites the ext checks instead.
        if (!engine::ptr::Executable(resolver, 16)
            || !engine::scan::Rel32Targets(
                   engine::exe::GameModule() + engine::addresses::kAttachUpdaterLookupCall,
                   0, resolver)
            || !engine::scan::Rel32Targets(
                   engine::exe::GameModule() + engine::addresses::kAttachUpdaterWriterCall,
                   0, engine::exe::GameModule() + engine::addresses::kAttachEntryWriter)) {
            TO1_LOG("pistol point: attach resolver call sites differ - not hooked\n");
            return false;
        }
        const auto hook = safetyhook::create_mid(reinterpret_cast<void*>(resolver), Hook);
        if (!hook) {
            TO1_LOG("pistol point: mid hook failed\n");
            return false;
        }
        g_hook = hook;   // keep it alive for the process lifetime
        g_on = true;
        TO1_LOG("pistol point: attach-point resolver hooked (SID rewrite, no asm thunk)\n");
        return true;
    }

} // namespace net::match::weapons::sidearm_points
