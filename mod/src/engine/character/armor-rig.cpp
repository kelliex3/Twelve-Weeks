// ported from tools/ext/t2r-ext.c (the skinned-armour section: ArmorRigOn / DcLookExists /
// ArmorRigTwinIdx / ArmorRigTwinName / ArmorRigSwapField / ArmorRigMeshPresent / GvisDc / GvisRead /
// GvisSet / ArmorBodyAt / ArmorRigBody / ArmorRigFailed / ArmorRigApply / WtwinInit /
// ArmorWinterTwinRow / ArmorWinterWlfK / ArmorWinterTwinName)

#include "engine/character/armor-rig.hpp"
#include "armor-gvis.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/vtable.hpp"

#include "engine/character/backpack-prop.hpp"
#include "second-holster-data.hpp"
#include "net/ui/customize/customize-compose.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/script/script.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/entity/local-player.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/types/anim-layer.hpp"
#include "engine/types/draw-control.hpp"
#include "engine/types/weapon.hpp"

#include "log.hpp"

#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string_view>

namespace engine::armor_rig {

    int PistolHasSecond(int idx);   // defined below

    namespace {

        // ext AR_LOG (cap 200).
        int g_arLog;
        #define AR_LOG(...) do { if (g_arLog < 200) { g_arLog++; TO1_LOG(__VA_ARGS__); } } while (0)

        // ---- the look tables (ext ARMOR_RIG_*) --------------------------------------------

        const char* const kClash[kRigN] = {      // part hidden while the helmet shows (look2 mesh names)
            "scar-male-hoodup", "scar-male-hoodup", "scar-male-hoodup",
            "scar-male-hoodup", "scar-male-hoodup", "scar-male-hoodup",
            nullptr, "militia-male-hat-08", nullptr, nullptr, nullptr,
            "militia-male-hat-14",
            "scar-female-hoodup", "scar-female-hoodup",
            "militia-female-hat-13", nullptr,
        };

        const char* const kMesh[2]  = { "slaver-male-helmet-02", "slaver-vest-04-torso" };
        const char* const kMeshF[2] = { "slaver-fhelm1-rattler-helmet-02", "slaver-fvest1-01-torso" };

        // ext SCAR_BODY / WLF_BODY / SCAR_BODY_F / WLF_BODY_F (the pushed body copies).
        #define SCAR_BODY(j, head) \
            { "scar-male-" j "-jacket-torso", "scar-arm1-" j "-jacket-torso", 2 }, \
            { "scar-male-head-" head, "scar-arm1-head-" head, 1 }, \
            { "scar-male-hooddown", "scar-arm1-hooddown", 3 }, \
            { "scar-t2r-bp-rigged", "scar-t2r-bp-armour", 2 }
        #define WLF_BODY(n, bag, bagc) \
            { "militia-male-" n "-torso", "militia-arm1-" n "-torso", 2 }, \
            { "militia-male-head-" n, "militia-arm1-head-" n, 1 }, \
            { bag, bagc, 2 }, { nullptr, nullptr, 0 }
        #define SCAR_BODY_F(head) \
            { "scar-female-a-jacket-torso", "scar-farm01-a-jacket-torso", 2 }, \
            { "scar-female-head-" head, "scar-farm01-head-" head, 1 }, \
            { "scar-female-hooddown", "scar-farm01-hooddown", 3 }, \
            { "scar-female-backpack", "scar-farm01-backpack", 2 }
        #define WLF_BODY_F(n) \
            { "militia-female-" n "-torso", "militia-farm01-" n "-torso", 2 }, \
            { "militia-female-head-" n, "militia-farm01-head-" n, 1 }, \
            { "militia-female-backpack-" n, "militia-farm01-backpack-" n, 2 }, \
            { nullptr, nullptr, 0 }

        const BodyPair kBody[kRigN][kBodyN] = {  // per ARMOR_RIG_BASES
            { SCAR_BODY("a", "13") }, { SCAR_BODY("b", "01") },
            { SCAR_BODY("a", "12") }, { SCAR_BODY("c", "06") },
            { SCAR_BODY("b", "09") }, { SCAR_BODY("a", "07") },
            { WLF_BODY("11", "militia-t2r-bp-rigged-11", "militia-t2r-bp-armour-11") },
            { WLF_BODY("08", "militia-male-backpack-08", "militia-arm1-backpack-08") },
            { WLF_BODY("12", "militia-t2r-bp-rigged-12", "militia-t2r-bp-armour-12") },
            { WLF_BODY("05", "militia-male-backpack-05", "militia-arm1-backpack-05") },
            { WLF_BODY("13", "militia-male-backpack-13", "militia-arm1-backpack-13") },
            { WLF_BODY("14", "militia-male-backpack-14", "militia-arm1-backpack-14") },
            { SCAR_BODY_F("11") }, { SCAR_BODY_F("09") },
            { WLF_BODY_F("13") }, { WLF_BODY_F("12") },
        };

        #undef SCAR_BODY
        #undef WLF_BODY
        #undef SCAR_BODY_F
        #undef WLF_BODY_F

        // The WLF winter looks wear other clothes than their base look: their own pushed copies
        // (ext ARMOR_WINTER_BODY), used instead of kBody[row] while the body wears that winter twin.
        #define WINTER_BODY(torso, tcopy, head, hcopy, bag, bagc) \
            { { torso, tcopy, 2 }, { head, hcopy, 1 }, { bag, bagc, 2 }, { nullptr, nullptr, 0 } }
        const BodyPair kWinterBody[8][kBodyN] = {   // WLF pool index k = 0..7
            WINTER_BODY("owen-t2r-winter-01", "owen-t2r-pushed-01",
                        "militia-male-head-07", "militia-arm1-head-07",
                        "militia-t2r-bp-rigged-11", "militia-t2r-bp-armour-11"),
            WINTER_BODY("manny-t2r-winter-01", "manny-t2r-pushed-01",
                        "militia-male-head-10", "militia-arm1-head-10",
                        "militia-male-backpack-08", "militia-arm1-backpack-08"),
            WINTER_BODY("jordan-t2r-winter-01", "jordan-t2r-pushed-01",
                        "militia-male-head-07", "militia-arm1-head-07",
                        "militia-t2r-bp-rigged-12", "militia-t2r-bp-armour-12"),
            WINTER_BODY("jackson-male-torso-02", "jackson-arm1-torso-02",
                        "militia-male-head-10", "militia-arm1-head-10",
                        "militia-male-backpack-05", "militia-arm1-backpack-05"),
            WINTER_BODY("jackson-male-torso-08", "jackson-arm1-torso-08",
                        "militia-male-head-07", "militia-arm1-head-07",
                        "militia-male-backpack-13", "militia-arm1-backpack-13"),
            WINTER_BODY("jackson-male-torso-04", "jackson-arm1-torso-04",
                        "militia-male-head-10", "militia-arm1-head-10",
                        "militia-male-backpack-14", "militia-arm1-backpack-14"),
            WINTER_BODY("jackson-female-torso-02", "jackson-farm01-torso-02",
                        "militia-female-head-08", "militia-farm01-head-08",
                        "militia-female-backpack-13", "militia-farm01-backpack-13"),
            WINTER_BODY("jackson-female-torso-02", "jackson-farm01-torso-02",
                        "militia-female-head-12", "militia-farm01-head-12",
                        "militia-female-backpack-12", "militia-farm01-backpack-12"),
        };
        #undef WINTER_BODY

        int MeshPresent(uint64_t chr, const char* mesh, int restore)
        {
            uint8_t* dc = engine::object::DrawControl(chr);
            if (!dc)
                return 0;
            const uint64_t sid = SID(mesh);
            const int mi = engine::object::MeshIndex(dc, sid);
            if (mi < 0)
                return 0;
            engine::object::HideMesh(dc, sid);
            const int present = engine::object::MeshHidden(dc, mi) ? 1 : 0;
            if (restore)
                engine::object::ShowMesh(dc, sid);
            return present;
        }

        // ---- per-body state ----------------------------------------------------------------

        struct RigT {
            uint64_t key;
            int      shown, fail, clashSaved, probed;
            int      bodyOk[kBodyN];
            uint64_t refresh;
        };
        RigT g_rig[kBodies];
        int  g_rigWk[kBodies];          // per body: its WLF winter index k, else -1
        uint8_t g_pupOff[kSlots];       // ext g_bpPupOff (backpack.c)
        uint8_t g_hoodUp[kBodies];      // ext g_hoodUp (mpsnow.c)
        int  g_ownWant = -1, g_ownLook = -1;

    }

    // ========================================================================================

    const BodyPair* BodyAt(int idx, int look_i, int k)
    {
        if (k < 0 || k >= kBodyN)
            return nullptr;
        // A composed CUSTOMIZE body carries its own pushed / original pairs;
        // ext's cz_body_pair wins over the pool look's static table.
        if (idx >= 0) {
            const char* orig = net::ui::customize::compose::BodyPairOrig(idx, k);
            if (orig) {
                static BodyPair composed{};
                composed.orig = orig;
                composed.copy = net::ui::customize::compose::BodyPairCopy(idx, k);
                composed.mask = net::ui::customize::compose::BodyPairMask(idx, k);
                return &composed;
            }
            // ext cz_body_pair(): a composed body with no pushed pair at k
            // returns an empty pair, not the pool look's static table.
            if (net::ui::customize::compose::HasComposedBody(idx)) {
                static const BodyPair none{};
                return &none;
            }
        }
        if (idx >= 0 && idx < kBodies && g_rigWk[idx] >= 0)
            return &kWinterBody[g_rigWk[idx]][k];
        if (look_i < 0 || look_i >= kRigN)
            return nullptr;
        return &kBody[look_i][k];
    }

    int SwapField(char* fld, char saved[kLookFieldCap], const char* who, uint32_t slot)
    {
        if (!fld)
            return 0;
        char twin[kLookFieldCap];
        if (!TwinName(fld, twin))
            return 0;
        std::memcpy(saved, fld, kLookFieldCap);
        std::snprintf(fld, kLookFieldCap, "%s", twin);
        AR_LOG("armor rig: %s slot %u spawns as %s\n", who, slot, twin);
        return 1;
    }

    bool Failed(int idx, uint64_t key)
    {
        return idx >= 0 && idx < kBodies && g_rig[idx].key == key && g_rig[idx].fail >= 3;
    }

    void BodyApply(int idx, uint64_t chr, int look_i, int want, const int* ok)
    {
        for (int k = 0; k < kBodyN; k++) {
            const BodyPair* b = BodyAt(idx, look_i, k);
            if (!b || !b->orig || !ok[k])
                continue;
            const int on = (want & b->mask) != 0;
            if (((engine::backpack_prop::WornHidden() && chr == SID("player"))
                 || (idx >= 0 && idx < kSlots && g_pupOff[idx]))
                && (std::strstr(b->copy, "backpack") || std::strstr(b->copy, "bp-"))) {
                GvisSet(idx, chr, b->copy, 0, "the TAB backpack prop (worn bag off)");
                GvisSet(idx, chr, b->orig, 0, "the TAB backpack prop (worn bag off)");
                continue;
            }
            if (idx >= 0 && idx < kBodies && g_hoodUp[idx]
                && std::strstr(b->orig, "hooddown")) {   // winter hood up: neither hood-down part
                GvisSet(idx, chr, b->copy, 0, "armour rig (winter hood up: hood down copy off)");
                GvisSet(idx, chr, b->orig, 0, "armour rig (winter hood up: hood down off)");
                continue;
            }
            GvisSet(idx, chr, b->copy, on,
                on ? "armour rig (piece over it shows: pushed copy on)"
                   : "armour rig (piece over it off: pushed copy off)");
            GvisSet(idx, chr, b->orig, !on,
                on ? "armour rig (piece over it shows: original off)"
                   : "armour rig (piece over it off: original on)");
        }
    }

    void Apply(int idx, uint64_t chr, uint64_t key, int want, int look_i)
    {
        if (idx < 0 || idx >= kBodies)
            return;
        RigT* r = &g_rig[idx];
        g_rigWk[idx] = WinterWlfK(engine::object::Look(chr));   // winter twin: its own pushed clothes
        const char* const* mesh = look_i >= kRigMaleN ? kMeshF : kMesh;
        if (r->key != key) {
            std::memset(r, 0, sizeof *r);
            r->key = key;
            r->shown = -1;
        }
        if (idx == kUs) {
            g_ownWant = want;
            g_ownLook = look_i;
        }
        if (r->fail >= 3)
            return;
        if (!r->probed) {       // once per character: both parts must really be mesh instances on it
            r->probed = 1;
            const int ph = MeshPresent(chr, mesh[0], 0);
            const int pv = MeshPresent(chr, mesh[1], 0);
            if (!ph || !pv) {
                r->fail = 3;
                AR_LOG("armor rig: %s%d look %s%s has NO %s%s%s mesh instance (draw control) - rigid attach instead\n",
                    idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx,
                    look_i >= 0 ? Base(look_i) : "?", kSuffix,
                    ph ? "" : "helmet", (!ph && !pv) ? " + " : "", pv ? "" : "vest");
                return;
            }
            AR_LOG("armor rig: %s%d helmet + vest mesh instances present\n",
                idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx);
            if (look_i >= 0) {
                char miss[256] = "";
                for (int k = 0; k < kBodyN; k++) {      // pushed body copies (hidden at spawn anyway)
                    const BodyPair* b = BodyAt(idx, look_i, k);
                    if (!b || !b->orig)
                        continue;
                    r->bodyOk[k] = MeshPresent(chr, b->copy, 0);
                    if (!r->bodyOk[k])
                        std::snprintf(miss + std::strlen(miss),
                            sizeof miss - std::strlen(miss), " %s", b->copy);
                }
                AR_LOG("armor rig: %s%d body copies%s%s\n",
                    idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx,
                    *miss ? " MISSING (original kept):" : " all present", miss);
            }
        }
        if (look_i >= 0)
            BodyApply(idx, chr, look_i, want, r->bodyOk);
        for (int k = 0; k < 2; k++)
            GvisSet(idx, chr, mesh[k], (want >> k) & 1,
                k ? "armour rig (vest)" : "armour rig (helmet)");
        const char* clash = net::ui::customize::compose::BodyClash(
            idx, look_i >= 0 ? kClash[look_i] : nullptr);
        const int helm = want & 1, wasHelm = r->shown > 0 && (r->shown & 1);
        if (clash) {            // the hood / hat the helmet clashes with: hidden while the HELMET shows
            if (helm) {
                if (!wasHelm) {
                    uint8_t* dc = engine::object::DrawControl(chr);
                    const int mi = dc ? engine::object::MeshIndex(dc, SID(clash)) : -1;
                    r->clashSaved = (mi < 0) ? 1
                        : (engine::object::MeshHidden(dc, mi) ? 0 : 1);
                }
                GvisSet(idx, chr, clash, 0, "armour rig (helmet on: hood / hat off)");
            } else if (wasHelm)
                GvisSet(idx, chr, clash, r->clashSaved, "armour rig (helmet off: hood / hat restored)");
        }
        // A composed outfit's separate hair parts are hidden while the helmet
        // shows, then restored on every pass without it (ext cz_body_hair).
        // Only parts the outfit actually draws are listed, so no saved state.
        uint8_t* dc = engine::object::DrawControl(chr);
        for (int hk = 0; ; ++hk) {
            const char* hp = net::ui::customize::compose::BodyHair(idx, hk);
            if (!hp) break;
            if (helm) {
                GvisSet(idx, chr, hp, 0, "armour rig (helmet on: hair part off)");
                continue;
            }
            const int mi = dc ? engine::object::MeshIndex(dc, SID(hp)) : -1;
            if (mi >= 0 && engine::object::MeshHidden(dc, mi))
                GvisSet(idx, chr, hp, 1, "armour rig (no helmet: hair part on)");
        }
        // The crown hat's fitted head swaps with the stock head under the
        // helmet; never leave both off (ext cz_body_head_swap).
        const char* fit = nullptr;
        const char* stock = nullptr;
        if (net::ui::customize::compose::BodyHeadSwap(idx, &fit, &stock)) {
            if (helm) {
                GvisSet(idx, chr, stock, 1, "armour rig (helmet on: stock head on)");
                GvisSet(idx, chr, fit, 0, "armour rig (helmet on: hat-fitted head off)");
            } else if (dc) {
                const int mf = engine::object::MeshIndex(dc, SID(fit));
                const int ms = engine::object::MeshIndex(dc, SID(stock));
                if (mf >= 0 && engine::object::MeshHidden(dc, mf))
                    GvisSet(idx, chr, fit, 1, "armour rig (no helmet: hat-fitted head on)");
                if (ms >= 0 && !engine::object::MeshHidden(dc, ms))
                    GvisSet(idx, chr, stock, 0, "armour rig (no helmet: stock head off)");
            }
        }
        if (helm) {             // the helmet must report visible now, else (3 tries) -> rigid attach
            uint8_t* dc = engine::object::DrawControl(chr);
            const int mi = dc ? engine::object::MeshIndex(dc, SID(mesh[0])) : -1;
            const int vis = (mi < 0) ? 1 : (engine::object::MeshHidden(dc, mi) ? 0 : 1);
            if (!vis) {
                if (++r->fail >= 3) {
                    for (int k = 0; k < 2; k++)
                        GvisSet(idx, chr, mesh[k], 0, "armour rig (fail: hide)");
                    if (look_i >= 0)
                        BodyApply(idx, chr, look_i, 0, r->bodyOk);   // back to the original body
                    AR_LOG("armor rig: %s%d - helmet still not visible, rigid attach instead\n",
                        idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx);
                    return;
                }
            } else
                r->fail = 0;
        }
        if (want != r->shown)
            AR_LOG("armor rig: %s%d helmet %s, vest %s (look %s%s)%s\n",
                idx == kUs ? "own" : "slot ", idx == kUs ? 0 : idx,
                helm ? "SHOWN" : "hidden", (want & 2) ? "SHOWN" : "hidden",
                look_i >= 0 ? Base(look_i) : "?", kSuffix,
                (clash && helm != wasHelm)
                    ? (helm ? ", clash part hidden" : ", clash part restored") : "");
        r->shown = want;
        r->refresh = engine::frame::Count() + 60;
    }

    namespace {

        // ext g_pist[]: per body, the attach table, look, kind and the two
        // overlay words (the table patch / resolver half is not ported).
        struct SidearmBody {
            void*    attach = nullptr;
            int      look = -1;
            int      kind = 0;
            bool     second = false;
            uint64_t overlay = 0;
            uint64_t holster[2]{};
        };
        SidearmBody g_sidearmBody[kBodies];

        // The ext PistIsSidearm cache: 32 weapon sids.
        struct SidearmCache { StringId64 sid; bool v; };
        SidearmCache g_sidearm[32];
        int          g_sidearmN = 0;

        // The rigid fallback: two attached meshes, per body.
        struct Rigid {
            uint64_t obj[2]{};
            int      had = 0;
        };
        Rigid g_rigid[kBodies];

        const char* const kRigidArt[2] = {
            "mp-t2r-helmet-grey-01", "mp-t2r-torso-armored-grey-01" };
        const char* const kRigidAp[2] = { "targHeadB", "targChest" };

        void ArmorTint(uint64_t obj, uint64_t chr, int variant, uint64_t pal)
        {
            if (variant <= 0 || !obj) return;
            switch (variant) {
            case 1: ENTITY::APPLY_LOOK_PALETTE(obj, pal); break;
            case 2: ENTITY::APPLY_LOOK_PALETTE(obj, pal, 0); break;
            case 3: ENTITY::APPLY_LOOK_PALETTE(chr, pal); break;
            case 4: ENTITY::APPLY_LOOK_PALETTE(chr, pal, 0); break;
            case 5: ENTITY::APPLY_LOOK_PALETTE(obj, pal, 1); break;
            case 6: ENTITY::APPLY_LOOK_PALETTE(chr, pal, 1); break;
            case 7: ENTITY::APPLY_LOOK_PALETTE(obj, pal, chr); break;
            default: break;
            }
        }

        void ArmorWear(StringId64 chr, bool hero, uint64_t obj[2])
        {
            static int variant = -1;
            static char palname[64] = "mp-ellie-01-palette";
            if (variant < 0) {
                variant = 0;
                if (FILE* tf = ::engine::exe_side::Open("t2r-armor-palette.txt", "r")) {
                    int v = 0;
                    char nm[64]{};
                    const int n = std::fscanf(tf, "%d %63s", &v, nm);
                    std::fclose(tf);
                    if (n >= 1) variant = v;
                    if (n >= 2) std::snprintf(palname, sizeof palname, "%s", nm);
                }
            }
            for (int k = 0; k < 2; ++k) {
                obj[k] = ENTITY::SPAWN_OBJECT(SID(kRigidArt[k]), SID("SimpleAttachable"));
                if (!obj[k]) continue;
                if (hero) ENTITY::SET_INSTANCE_FLAG_HERO(obj[k], 1);
                ENTITY::ATTACH(obj[k], chr, SID(kRigidAp[k]));
                ArmorTint(obj[k], chr, variant, SID(palname));
            }
        }

        void ArmorStrip(uint64_t obj[2])
        {
            for (int k = 0; k < 2; ++k)
                if (obj[k]) {
                    ENTITY::KILL_ENTITY(obj[k]);
                    obj[k] = 0;
                }
        }

    } // namespace

    void PistolNote(int idx, StringId64 who, int look)
    {
        if (idx < 0 || idx >= kBodies || look < 0 || look >= kRigN) return;
        const uintptr_t proc = idx == kUs
            ? engine::local_player::Ptr()
            : engine::object::ProcessOf(who);
        if (!proc || !engine::ptr::Readable(proc, sizeof(::engine::types::Player))) return;
        const auto* pl = reinterpret_cast<const ::engine::types::Player*>(proc);
        SidearmBody& b = g_sidearmBody[idx];
        b.attach = pl->attachTable;
        b.look = look;
        b.kind = PistolRole(look) == 1 ? 1 : 2;   // WLF bodies too: their second sidearm draws from the back
        b.second = PistolHasSecond(idx) != 0;     // cached per registration

        // The overlay state the ext stores for its resolver diagnostics.
        if (const auto* pa = reinterpret_cast<const ::engine::types::ProcessAnim*>(pl);
            pa && engine::ptr::Readable(pa, sizeof *pa) && pa->anim
            && engine::ptr::Readable(pa->anim, sizeof *pa->anim)
            && pa->anim->holder && engine::ptr::Readable(pa->anim->holder, 8))
            b.overlay = pa->anim->holder[0];
        if (const auto* ik = reinterpret_cast<const ::engine::types::PlayerIkView*>(pl)->ikController;
            ik && engine::ptr::Readable(ik, sizeof *ik))
            for (int k = 0; k < 2; ++k)
                b.holster[k] = ik->holsterHolder[k]
                    && engine::ptr::Readable(ik->holsterHolder[k], 8)
                    ? ik->holsterHolder[k][0] : 0;

        // The newest owner of a table wins: an older slot's entry is a dead body's.
        for (int i = 0; i < kBodies; ++i)
            if (i != idx && g_sidearmBody[i].attach == b.attach)
                g_sidearmBody[i].attach = nullptr;
    }

    int PistolLookOf(const void* attachTable)
    {
        if (!attachTable) return -1;
        for (int i = 0; i < kBodies; ++i)
            if (g_sidearmBody[i].attach == attachTable)
                return g_sidearmBody[i].look;
        return -1;
    }

    namespace {
        // The generated second-holster tables, resolved once at first use.
        struct SecondHolster {
            uint64_t point[kRigN]{}, part[kRigN]{};
        };
        const SecondHolster& SecondTables()
        {
            static const SecondHolster t = [] {
                SecondHolster o;
                for (int i = 0; i < kRigN && i < T2R_SECOND_HOLSTER_N; ++i) {
                    if (SECOND_HOLSTER_POINT[i][0]) o.point[i] = SID(SECOND_HOLSTER_POINT[i]);
                    if (SECOND_HOLSTER_PART[i][0]) o.part[i]  = SID(SECOND_HOLSTER_PART[i]);
                }
                return o;
            }();
            return t;
        }
    }

    uint64_t SecondHolsterPoint(int look)
    {
        return look >= 0 && look < kRigN ? SecondTables().point[look] : 0;
    }

    uint64_t SecondHolsterPart(int look)
    {
        return look >= 0 && look < kRigN ? SecondTables().part[look] : 0;
    }

    const char* SecondHolsterPointName(int look)
    {
        return look >= 0 && look < kRigN && look < T2R_SECOND_HOLSTER_N
            && SECOND_HOLSTER_POINT[look][0] ? SECOND_HOLSTER_POINT[look] : nullptr;
    }

    const char* SecondHolsterPartName(int look)
    {
        return look >= 0 && look < kRigN && look < T2R_SECOND_HOLSTER_N
            && SECOND_HOLSTER_PART[look][0] ? SECOND_HOLSTER_PART[look] : nullptr;
    }

    const void* PistolAttachOf(int idx)
    {
        return idx >= 0 && idx < kBodies ? g_sidearmBody[idx].attach : nullptr;
    }

    int PistolLookAt(int idx)
    {
        return idx >= 0 && idx < kBodies ? g_sidearmBody[idx].look : -1;
    }

    bool PistolSecond(int idx)
    {
        return idx >= 0 && idx < kBodies && g_sidearmBody[idx].second;
    }

    bool PistolIsSidearm(StringId64 sid)
    {
        for (int i = 0; i < g_sidearmN; ++i)
            if (g_sidearm[i].sid == sid) return g_sidearm[i].v;
        const auto lookup = ::engine::exe::Function<
            ::engine::types::WeaponDef*(__fastcall*)(StringId64)>(
                ::engine::addresses::kWeaponDefLookup);
        const auto* def = lookup ? lookup(sid) : nullptr;
        bool v = false;
        if (def && ::engine::ptr::Readable(def, sizeof *def) && def->set
            && ::engine::ptr::Readable(def->set, sizeof *def->set))
            v = def->set->pointName == SID("s_pistol-holster") && def->set->point != nullptr;
        if (g_sidearmN < 32) g_sidearm[g_sidearmN++] = { sid, v };
        return v;
    }

    int PistolHasSecond(int idx)
    {
        if (idx < 0 || idx >= kBodies) return 0;
        uint8_t* me = nullptr;
        if (idx == kUs) {
            me = ::engine::backpack_prop::Me();
        } else {
            const NetPlayer& p = NetPlayers::BySlot(idx);
            if (p.spawned && p.npcSid)
                me = reinterpret_cast<uint8_t*>(::engine::object::ProcessOf(p.npcSid));
        }
        if (!me) return 0;
        const auto* pl = reinterpret_cast<const ::engine::types::Player*>(me);
        const auto* inv = pl->inventory;
        if (!inv || !::engine::ptr::Readable(inv, sizeof *inv) || !inv->vtable) return 0;
        using ListFn = const ::engine::types::InventoryList*(__fastcall*)(void*);
        const auto listFn = ::engine::vtable::FunctionOf<ListFn>(inv->vtable, 0x1d0);
        if (!listFn) return 0;
        const auto* list = listFn(const_cast<::engine::types::Inventory*>(inv));
        if (!list || !::engine::ptr::Readable(list, sizeof *list) || list->count > 64
            || (list->count && !::engine::ptr::ReadableArray(list->entries, list->count)))
            return 0;
        const auto isWeapon = ::engine::exe::Function<int(__fastcall*)(void*)>(
            ::engine::addresses::kWeaponIsWeapon);
        const auto wtype = ::engine::exe::Function<int(__fastcall*)(void*)>(
            ::engine::addresses::kWeaponType);
        if (!isWeapon || !wtype) return 0;
        StringId64 seen[8]{};
        int ns = 0;
        for (uint32_t i = 0; i < list->count && ns < 8; ++i) {
            const auto& e = list->entries[i];
            const auto* hp = e.handle;
            if (!hp || !e.id || !::engine::ptr::Readable(hp, sizeof *hp)) continue;
            auto* w = hp->process;
            if (!w || !::engine::ptr::Readable(&w->id, sizeof w->id) || w->id != e.id)
                continue;
            const auto* wv = reinterpret_cast<const ::engine::types::WeaponView*>(w);
            if (!::engine::ptr::Readable(wv, sizeof *wv) || !isWeapon(w)) continue;
            const int ty = wtype(w);
            const StringId64 sid = wv->artDefSid;   // +0x840
            if (ty < 1 || ty > 5 || !sid || !PistolIsSidearm(sid)) continue;
            bool dup = false;
            for (int k = 0; k < ns; ++k) if (seen[k] == sid) dup = true;
            if (!dup) seen[ns++] = sid;
        }
        return ns >= 2 ? 1 : 0;
    }

    int RigidMask(int idx, StringId64 chr, bool hero, int mask)
    {
        if (idx < 0 || idx >= kBodies || !chr) return 0;
        Rigid& s = g_rigid[idx];
        int made = 0;
        if (mask && ((!s.obj[0] && !s.obj[1]) || (mask & ~s.had))) {
            ArmorStrip(s.obj);
            ArmorWear(chr, hero, s.obj);
            made = 1;
        }
        s.had = mask;
        for (int k = 0; k < 2; ++k)
            if (!((mask >> k) & 1) && s.obj[k]) {
                ENTITY::KILL_ENTITY(s.obj[k]);
                s.obj[k] = 0;
            }
        return made;
    }

    void RigidReset()
    {
        for (auto& r : g_rigid) r = Rigid{};
    }

    int  OwnLook()        { return g_ownLook; }
    int  OwnWant()        { return g_ownWant; }
    bool OwnProbed()      { return g_rig[kUs].probed != 0; }
    int  OwnFail()        { return g_rig[kUs].fail; }
    bool OwnBodyOk(int k) { return (k >= 0 && k < kBodyN) ? g_rig[kUs].bodyOk[k] != 0 : false; }
    const int* OwnBodyOkArr() { return g_rig[kUs].bodyOk; }

    void SetPupBagOff(int idx, bool off)
    {
        if (idx >= 0 && idx < kSlots)
            g_pupOff[idx] = off ? 1 : 0;
    }

    bool PupBagOff(int idx)
    {
        return (idx >= 0 && idx < kSlots) ? g_pupOff[idx] != 0 : false;
    }

    void SetHoodUp(int idx, bool up)
    {
        if (idx >= 0 && idx < kBodies)
            g_hoodUp[idx] = up ? 1 : 0;
    }

    bool HoodUp(int idx)
    {
        return (idx >= 0 && idx < kBodies) ? g_hoodUp[idx] != 0 : false;
    }

    void Reset()
    {
        std::memset(g_rig, 0, sizeof g_rig);
        RigidReset();
        for (int i = 0; i < kBodies; i++)
            g_rigWk[i] = -1;
        std::memset(g_pupOff, 0, sizeof g_pupOff);
        std::memset(g_hoodUp, 0, sizeof g_hoodUp);
        g_ownWant = -1;
        g_ownLook = -1;
        GvisReset();
    }

}
