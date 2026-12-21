#include "net/ui/gearup13-data.hpp"

namespace net::ui::gearup13 {

const char* SkillIcon(int id) noexcept
{
    const SkillInfo& s = kSkills[id > 0 && id < kSkillCount ? id : 0];
    static char path[kSkillCount][96];
    static bool built = false;
    if (!built) {
        built = true;
        for (int i = 1; i < kSkillCount; ++i)
            std::snprintf(path[i], sizeof path[i], "streaming/t2r/icons/skill-%s.png", kSkills[i].slug);
    }
    (void)s;
    return path[id > 0 && id < kSkillCount ? id : 0];
}
void InitDefs()
{
    static bool done = false;
    if (done) return;
    done = true;
    for (int i = 1; i < kSkillCount; ++i) {
        g_defs[i].nlv = kSkills[i].nlv;
        g_defs[i].avail = kSkills[i].avail;
        for (int k = 0; k < 3; ++k) g_defs[i].cost[k] = kSkills[i].cost[k];
    }
}
uintptr_t VmBase() noexcept
{
    HMODULE self = nullptr;
    if (::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
        | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&VmBase), &self) && self)
        return reinterpret_cast<uintptr_t>(self);
    if (HMODULE w = ::GetModuleHandleW(L"winmm.dll"))
        return reinterpret_cast<uintptr_t>(w);
    return reinterpret_cast<uintptr_t>(::GetModuleHandleW(nullptr));
}
uintptr_t Va(uintptr_t vma) noexcept { return VmBase() + (vma - kPreferredBase); }
uintptr_t TableVa(int ws) noexcept
{
    return Va(ws == 0 ? 0x1800A0DB0ULL : ws == 1 ? 0x1800A0E90ULL : 0x1800A0F40ULL);
}
size_t RowStride(int ws) noexcept { return ws == 2 ? 0x40 : 0x38; }
gameplay::weapons::Slot StaticSlot(int ws) noexcept
{
    return ws == 0 ? gameplay::weapons::Slot::Primary
        : ws == 1 ? gameplay::weapons::Slot::Secondary
        : gameplay::weapons::Slot::Purchasable;
}
int StaticCount(int ws) noexcept { return gameplay::weapons::Count(StaticSlot(ws)); }
bool TableCounts(uint32_t out[3]) noexcept
{
    const uintptr_t p = Va(0x1800A0DA4ULL);
    if (!engine::ptr::Readable(p, 12)) return false;
    const uint32_t* c = reinterpret_cast<const uint32_t*>(p);
    if (c[0] > 64 || c[1] > 64 || c[2] > 64) return false;
    for (int i = 0; i < 3; ++i) out[i] = c[i];
    return true;
}
int Count(int ws) noexcept
{
    uint32_t c[3] = {};
    return TableCounts(c) ? static_cast<int>(c[ws]) : StaticCount(ws);
}
const char* SafeStr(const void* p) noexcept
{
    if (!p) return nullptr;
    return engine::ptr::Readable(reinterpret_cast<uintptr_t>(p), 1)
        ? static_cast<const char*>(p) : nullptr;
}
int ClampedLp(int v) noexcept { return v >= 0 && v <= kLpTotal ? v : kLpTotal + 1; }
RowInfo Row(int ws, uint32_t row) noexcept
{
    const uintptr_t t = TableVa(ws);
    const size_t stride = RowStride(ws);
    if (row < static_cast<uint32_t>(Count(ws)) && engine::ptr::Readable(t + row * stride, stride)) {
        const uint8_t* r = reinterpret_cast<const uint8_t*>(t + row * stride);
        const char* name = SafeStr(*reinterpret_cast<void* const*>(r + 0x00));
        const char* icon = SafeStr(*reinterpret_cast<void* const*>(r + 0x08));
        const char* sid = SafeStr(*reinterpret_cast<void* const*>(r + 0x10));
        if (name || sid) {
            RowInfo v;
            v.name = name ? name : "";
            v.icon = icon ? icon : GU_EMPTY_ICON;
            v.sid = sid ? sid : "";
            v.lp = ClampedLp(*reinterpret_cast<const int*>(r + 0x18));
            v.desc = ws == 2 ? SafeStr(*reinterpret_cast<void* const*>(r + 0x30))
                : SafeStr(*reinterpret_cast<void* const*>(r + 0x28));
            if (!v.desc) v.desc = "";
            if (ws == 2) {
                v.start = *reinterpret_cast<const uint32_t*>(r + 0x1c);
                v.buy = *reinterpret_cast<const uint32_t*>(r + 0x20);
                v.ammoCost = *reinterpret_cast<const uint32_t*>(r + 0x24);
                v.ammoAmount = *reinterpret_cast<const uint32_t*>(r + 0x28);
            }
            v.live = true;
            return v;
        }
    }
    RowInfo v;
    if (static_cast<int>(row) >= StaticCount(ws)) return v;
    const gameplay::weapons::View w = gameplay::weapons::Get(StaticSlot(ws), static_cast<int>(row));
    v.name = w.name;
    v.icon = w.icon;
    v.sid = w.sid;
    v.desc = w.desc;
    v.lp = static_cast<int>(w.lpCost);
    v.start = w.startingAmmoAmount;
    v.buy = w.buyCost;
    v.ammoCost = w.ammoCost;
    v.ammoAmount = w.ammoAmount;
    return v;
}
bool HasRow(int ws, uint32_t row) noexcept
{
    if (row == kEmptyRow) return true;
    // A reduced live table still leaves the static rows selectable (Row() falls
    // back to them); do not invalidate a saved loadout just because it has no
    // live record this build.
    return row < static_cast<uint32_t>(Count(ws))
        || row < static_cast<uint32_t>(StaticCount(ws));
}
int FindRowSid(int ws, const char* sid) noexcept
{
    if (!sid || !*sid) return -1;
    const int n = Count(ws);
    for (int i = 0; i < n; ++i) {
        const RowInfo r = Row(ws, static_cast<uint32_t>(i));
        if (r.sid && (!std::strcmp(r.sid, sid) || !std::strcmp(r.sid, sid + 4))) return i;
    }
    return -1;
}
int FindRowSidLoose(int ws, const char* sid) noexcept
{
    if (!sid || !*sid) return -1;
    const int a = FindRowSid(ws, sid);
    if (a >= 0) return a;
    const char* dash = std::strstr(sid, "-supp");
    if (dash) {
        std::string base(sid, static_cast<size_t>(dash - sid));
        return FindRowSid(ws, base.c_str());
    }
    return -1;
}
int SuppRow(int ws, int row) noexcept
{
    if (row < 0) return -1;
    const RowInfo base = Row(ws, static_cast<uint32_t>(row));
    if (!base.sid || !*base.sid) return -1;
    char want[96];
    std::snprintf(want, sizeof want, "%s-supp", base.sid);
    const int n = Count(ws);
    for (int i = row + 1; i < n; ++i) {
        const RowInfo r = Row(ws, static_cast<uint32_t>(i));
        if (r.sid && !std::strcmp(r.sid, want)) return i;
    }
    return -1;
}
OptionSources Sources(int slot) noexcept
{
    OptionSources s;
    s.base[0] = std::min(Count(0), 40);
    s.base[1] = std::min(Count(1), 40);
    s.purch = std::min(Count(2), 40);
    s.large = Count(0) > 0 && engine::ptr::Readable(TableVa(0), 0x20);
    s.skillCount = kSkillCount;
    static int supp[2][40];
    static bool built = false;
    if (!built) {
        built = true;
        for (int ws = 0; ws < 2; ++ws)
            for (int i = 0; i < 40; ++i) supp[ws][i] = -1;
    }
    for (int ws = 0; ws < 2; ++ws)
        for (int i = 0; i < s.base[ws]; ++i)
            supp[ws][i] = SuppRow(ws, i);
    s.supp = (slot == GS_SMALL || slot == GS_LARGE) ? supp[SlotWeapon(slot)] : nullptr;
    return s;
}
void DefaultCustom(Loadout& l) noexcept
{
    l = Loadout{};
    l.w[0] = kEmptyRow; l.w[1] = 0; l.w[2] = kEmptyRow;
}
void ResolveClasses()
{
    if (g_classBuilt) return;
    g_classBuilt = true;
    for (int c = 0; c < kClassCount; ++c) {
        g_classResolved[c] = kClasses[c].lo;
        for (int s = 0; s < 3; ++s) {
            const int row = FindRowSidLoose(s, kClasses[c].w[s]);
            g_classResolved[c].w[s] = row >= 0 ? static_cast<uint32_t>(row) : (s == 1 ? 0u : kEmptyRow);
        }
    }
}
int SkillCost(int id, int lv) noexcept
{
    return id > 0 && id < kSkillCount && lv >= 1 && lv <= g_defs[id].nlv ? g_defs[id].cost[lv - 1] : 0;
}
bool SkillUnlocked(int id, int lv) noexcept
{
    return id > 0 && id < kSkillCount && lv >= 1 && lv <= g_defs[id].nlv
        && (g_defs[id].avail & (1u << (lv - 1))) != 0;
}
const char* SkillDescription(int id, int lv) noexcept
{
    if (id <= 0 || id >= kSkillCount || lv < 1 || lv > 3) return "";
    // The ext writes the engine's glyph tag into the 2013 description; the
    // locale table keeps the English source untouched for that one line.
    return kSkills[id].desc[lv - 1] ? kSkills[id].desc[lv - 1] : "";
}
void DefaultLevels()
{
    for (int id = 1; id < kSkillCount; ++id) {
        g_level[id] = 1;
        for (int lv = 1; lv <= g_defs[id].nlv; ++lv)
            if (g_defs[id].avail & (1u << (lv - 1))) { g_level[id] = lv; break; }
    }
}
int LoadoutCost(const Loadout& l) noexcept
{
    int cost = 0;
    for (int ws = 0; ws < 3; ++ws)
        if (l.w[ws] != kEmptyRow && l.w[ws] < static_cast<uint32_t>(Count(ws)))
            cost += ClampedLp(Row(ws, l.w[ws]).lp);
    cost += SkillSpend(l, l.s4, g_defs);
    return cost;
}
bool ValidLoadout(const Loadout& l) noexcept
{
    for (int ws = 0; ws < 3; ++ws)
        if (!HasRow(ws, l.w[ws])) return false;
    for (int k = 0; k < 3; ++k) {
        const uint64_t v = SkillNorm(l.k[k]);
        const int id = SkillId(v), lv = SkillLevel(v);
        if (id && !SkillUnlocked(id, lv)) return false;
    }
    const uint64_t s4v = SkillNorm(l.s4);
    const int s4 = SkillId(s4v), s4lv = SkillLevel(s4v);
    if (s4 && !SkillUnlocked(s4, s4lv)) return false;
    return LoadoutCost(l) <= kLpTotal;
}
void NamesLoad()
{
    if (g_store.namesLoaded) return;
    g_store.namesLoaded = true;
    FILE* f = engine::exe_side::Open("t2r-loadout-names.txt", "rb");
    if (!f) return;
    char line[256];
    for (int i = 0; i < kCustomMax && fgets(line, sizeof line, f); ++i) {
        for (char* c = line; *c; ++c) if (*c == '\r' || *c == '\n') { *c = 0; break; }
        NameClean(line, g_store.names[i], sizeof g_store.names[i], i);
    }
    fclose(f);
}
void NamesSave()
{
    FILE* f = engine::exe_side::Open("t2r-loadout-names.txt", "wb");
    if (!f) return;
    for (int i = 0; i < kCustomMax; ++i) {
        fputs(g_store.names[i], f);
        fputc('\n', f);
    }
    fclose(f);
    engine::exe_side::Forget("t2r-loadout-names.txt");
}
bool SetName(int slot, const char* name, const char* why)
{
    if (slot < 0 || slot >= kCustomMax) return false;
    NamesLoad();
    char clean[kNameBytes + 2] = {};
    NameClean(name, clean, sizeof clean, slot);
    if (!std::strcmp(clean, g_store.names[slot])) return false;
    TO1_LOG("gearup13: custom %d '%s' -> '%s' (%s)\n", slot + 1,
        g_store.names[slot][0] ? g_store.names[slot] : "(default)",
        clean[0] ? clean : "(default)", why);
    std::snprintf(g_store.names[slot], sizeof g_store.names[slot], "%s", clean);
    NamesSave();
    return true;
}
const char* LoadoutNameText(int idx, char* out, size_t cap)
{
    const int slot = SlotOfIndex(idx);
    if (slot >= 0) {
        NamesLoad();
        if (g_store.names[slot][0]) std::snprintf(out, cap, "%s", g_store.names[slot]);
        else std::snprintf(out, cap, "CUSTOM LOADOUT %d", slot + 1);
    } else {
        const int c = ClassOfIndex(idx);
        std::snprintf(out, cap, "%s", kClasses[c >= 0 && c < kClassCount ? c : 0].name);
    }
    return out;
}
void SkillsLoad()
{
    if (g_store.skillsLoaded) return;
    g_store.skillsLoaded = true;
    FILE* f = engine::exe_side::Open("t2r-skills.txt", "rb");
    if (!f) return;
    char tag[16] = {};
    if (fscanf(f, "%15s", tag) != 1 || std::strcmp(tag, "T2RSK1")) { fclose(f); return; }
    for (int i = 0; i < kCustomMax; ++i) {
        unsigned long long v = 0;
        if (fscanf(f, "%llx", &v) != 1) break;
        g_store.s4[i] = SkillNorm(static_cast<uint64_t>(v));
    }
    fclose(f);
}
void SkillsSave()
{
    FILE* f = engine::exe_side::Open("t2r-skills.txt", "wb");
    if (!f) return;
    fprintf(f, "T2RSK1\n");
    for (int i = 0; i < kCustomMax; ++i)
        fprintf(f, "%llx\n", static_cast<unsigned long long>(g_store.s4[i]));
    fclose(f);
    engine::exe_side::Forget("t2r-skills.txt");
}
void StoreLoad()
{
    InitDefs();
    ResolveClasses();
    DefaultLevels();
    if (g_store.loaded) return;
    g_store.loaded = true;
    for (int i = 0; i < kCustomMax; ++i) DefaultCustom(g_store.custom[i]);
    g_store.n = kCustom;
    g_store.active = 0;

    FILE* f = engine::exe_side::Open("t2r-loadout.txt", "rb");
    if (!f) return;
    char tag[16] = {};
    int act = 0;
    if (fscanf(f, "%15s %d", tag, &act) != 2) { fclose(f); return; }
    int ver = 0;
    if (std::sscanf(tag, "T2RLO%d", &ver) != 1 || ver < 1 || ver > 8) { fclose(f); return; }
    // The ext writes the base row counts and row presences so another build can
    // remap suppressed / purchasable rows. We cannot reconstruct base counts
    // without the private table descriptor: keep what the file says and write
    // it back unchanged instead of stamping our static counts over it.
    g_store.hdrBase[0] = static_cast<uint32_t>(Count(0));
    g_store.hdrBase[1] = static_cast<uint32_t>(Count(1));
    g_store.hdrDiablo = ver <= 2 ? 1 : 0;
    g_store.hdrFrontier = g_store.hdrBase[0] == 9 ? 1 : 0;
    if (ver >= 4) {
        unsigned b0 = 0, b1 = 0;
        if (fscanf(f, "%u %u", &b0, &b1) != 2 || b0 > 16 || b1 > 16) { fclose(f); return; }
        g_store.hdrBase[0] = b0; g_store.hdrBase[1] = b1;
    }
    if (ver >= 5 && fscanf(f, "%d", &g_store.hdrDiablo) != 1) g_store.hdrDiablo = 0;
    if (ver >= 7 && fscanf(f, "%d", &g_store.hdrFrontier) != 1) g_store.hdrFrontier = 0;
    const int nload = ver >= 2 ? kCustomMax : 1;
    if (ver < 2) act = 0;
    for (int i = 0; i < nload; ++i) {
        if (i == kCustom) {
            char mt[8] = {};
            int more = 0, moreActive = 0;
            if (fscanf(f, "%7s %d %d", mt, &more, &moreActive) != 3 || std::strcmp(mt, "MORE")) break;
            g_store.n = std::clamp(more, kCustom, kCustomMax);
            act = moreActive;
        }
        Loadout l;
        unsigned long long k0 = 0, k1 = 0, k2 = 0;
        if (fscanf(f, "%u %u %u %llx %llx %llx", &l.w[0], &l.w[1], &l.w[2], &k0, &k1, &k2) != 6) break;
        l.k[0] = SkillNorm(k0);
        l.k[1] = SkillNorm(k1);
        l.k[2] = SkillNorm(k2);
        if (l.w[1] == kEmptyRow) l.w[1] = 0;  // a secondary is mandatory
        if (ValidLoadout(l)) g_store.custom[i] = l;
    }
    fclose(f);
    SkillsLoad();
    if (SlotOfIndex(act) >= 0 || ClassOfIndex(act) >= 0) g_store.active = act;
    const int curSlot = SlotOfIndex(g_store.active);
    g_s4Current = curSlot >= 0 ? g_store.s4[curSlot]
        : (ClassOfIndex(g_store.active) >= 0 ? kClasses[ClassOfIndex(g_store.active)].s4 : 0);
}
void StoreSave()
{
    FILE* f = engine::exe_side::Open("t2r-loadout.txt", "wb");
    if (!f) return;
    fprintf(f, "T2RLO8 %d %u %u %d %d\n",
        g_store.active < kFirstExtra ? g_store.active : 0,
        g_store.hdrBase[0], g_store.hdrBase[1], g_store.hdrDiablo, g_store.hdrFrontier);
    for (int i = 0; i < g_store.n; ++i) {
        if (i == kCustom) fprintf(f, "MORE %d %d\n", g_store.n, g_store.active);
        fprintf(f, "%u %u %u %llx %llx %llx\n", g_store.custom[i].w[0], g_store.custom[i].w[1],
            g_store.custom[i].w[2], static_cast<unsigned long long>(g_store.custom[i].k[0]),
            static_cast<unsigned long long>(g_store.custom[i].k[1]),
            static_cast<unsigned long long>(g_store.custom[i].k[2]));
    }
    fclose(f);
    engine::exe_side::Forget("t2r-loadout.txt");
    SkillsSave();
}
const Loadout& SavedLoadout(int idx, uint64_t& s4)
{
    StoreLoad();
    const int slot = SlotOfIndex(idx);
    if (slot >= 0) { s4 = g_store.s4[slot]; return g_store.custom[slot]; }
    const int c = ClassOfIndex(idx);
    s4 = kClasses[c >= 0 && c < kClassCount ? c : 0].s4;
    return g_classResolved[c >= 0 && c < kClassCount ? c : 0];
}
Loadout Current() noexcept;
const Loadout& ListLoadout(int idx, Loadout& tmp, uint64_t& s4)
{
    if (idx == g_store.active && SlotOfIndex(idx) >= 0
        && postmatch::Lo() != postmatch::LoState::Match && !net::match::liveness::Live()) {
        tmp = Current();
        s4 = tmp.s4;
        return tmp;
    }
    return SavedLoadout(idx, s4);
}
Loadout Current() noexcept
{
    Loadout l;
    DefaultCustom(l);
    const int slot = SlotOfIndex(g_store.active);
    if (slot >= 0) {
        l = g_store.custom[slot];
        l.s4 = g_store.s4[slot];
    } else {
        l.s4 = g_s4Current;
    }
    return l;
}
bool WriteLobby(const Loadout& l, bool forced) noexcept
{
    if (!forced && !ValidLoadout(l)) return false;
    g_s4Current = l.s4;
    const int slot = SlotOfIndex(g_store.active);
    if (slot >= 0) { g_store.custom[slot] = l; g_store.s4[slot] = l.s4; SkillsSave(); }
    return true;
}
void SnapTake()
{
    g_snap = Snapshot{};
    const int slot = SlotOfIndex(g_store.active);
    if (slot < 0) return;
    const Loadout& c = g_store.custom[slot];
    std::memcpy(g_snap.w, c.w, sizeof g_snap.w);
    std::memcpy(g_snap.k, c.k, sizeof g_snap.k);
    g_snap.mask = c.k[0] | c.k[1] | c.k[2];
    g_snap.ok = true;
}
void SnapTick()
{
    if (g_pending && !net::match::Get().InLiveMatch()) {
        const int idx = g_pending - 1;
        uint64_t s4 = 0;
        const Loadout& l = SavedLoadout(idx, s4);
        Loadout copy = l; copy.s4 = s4;
        WriteLobby(copy, true);
        TO1_LOG("gearup13: pending change %d applied after the match\n", idx);
        g_pending = 0;
        g_snap.ok = false;
        postmatch::NoteLoadoutApplied();
        return;
    }
    if (!g_snap.ok || !g_pending) return;
    const int slot = SlotOfIndex(g_store.active);
    if (slot < 0) return;
    Loadout& c = g_store.custom[slot];
    if (std::memcmp(g_snap.w, c.w, 12) || std::memcmp(g_snap.k, c.k, 24)
        || g_snap.mask != (c.k[0] | c.k[1] | c.k[2])) {
        std::memcpy(c.w, g_snap.w, 12);
        std::memcpy(c.k, g_snap.k, 24);
    }
}

} // namespace net::ui::gearup13
