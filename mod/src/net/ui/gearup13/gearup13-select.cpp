#include "net/ui/gearup13/gearup13-data.hpp"

namespace net::ui::gearup13 {

bool NativeOn() noexcept
{
    return engine::flag::Absent("t2r-no-gearup13.txt");
}
bool LauncherOn() noexcept { return true; }
int64_t LjNowMs() noexcept
{
    FILETIME ft;
    ::GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u;
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return static_cast<int64_t>(u.QuadPart / 10000ULL) - 11644473600000LL;
}
bool LjRead(const char* name, char* buf, size_t cap, size_t& out) noexcept
{
    if (!buf || cap < 2) return false;
    engine::exe_side::Forget(name);
    FILE* f = engine::exe_side::Open(name, "rb");
    if (!f) return false;
    const size_t n = std::fread(buf, 1, cap - 1, f);
    const bool big = std::fgetc(f) != EOF;
    std::fclose(f);
    if (big) return false;
    buf[n] = 0;
    out = n;
    return true;
}
void LjStateLoad()
{
    if (g_ljLoaded) return;
    g_ljLoaded = true;
    char buf[kLauncherFileMax + 1];
    size_t n = 0;
    if (!LjRead(kLjGameFile, buf, kLauncherFileMax, n)) return;
    // JsonNumberAfterKey also reads the raw key from a PT80 file cut after
    // "custom":[ -- that file does not parse, but its applied rev still counts.
    g_ljApplied = AppliedLauncherRev(std::string_view(buf, n));
}
void UserEdit()
{
    if (!LauncherOn()) return;      // the loaded ext owns its own rev state
    LjStateLoad();
    char buf[kLauncherFileMax + 1];
    size_t n = 0;
    if (!LjRead(kLjLauncherFile, buf, kLauncherFileMax, n)) return;
    const int64_t rev = LauncherFileRev(std::string_view(buf, n));
    if (!SupersedeLauncher(g_ljApplied, rev)) return;
    g_ljApplied = rev;
    TO1_LOG("gearup13: in-game edit after launcher rev %lld - the launcher file is dropped\n",
        static_cast<long long>(rev));
}
DWORD WINAPI LjWriteWorker(LPVOID u)
{
    LjWrite* w = static_cast<LjWrite*>(u);
    FILE* f = w->txt ? std::fopen(w->tmp, "wb") : nullptr;
    bool ok = false;
    if (f) {
        const size_t n = std::fwrite(w->txt, 1, w->len, f);
        std::fclose(f);
        ok = n == w->len && ::MoveFileExA(w->tmp, w->path,
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (!ok) ::DeleteFileA(w->tmp);
    }
    if (ok) {
        engine::exe_side::Forget(kLjGameFile);
        TO1_LOG("gearup13: t2r-loadout.json written (%d custom loadouts, active %s %d)\n",
            g_store.n, w->cls ? "class" : "custom", w->idx + 1);
    }
    if (w->txt) std::free(w->txt);
    std::free(w);
    ::InterlockedExchange(&g_ljWrBusy, 0);
    return 0;
}
void LjExport(bool force)
{
    if (!LauncherOn()) return;
    char body[kLauncherBodyMax];
    LauncherExportRow rows[kCustomMax] = {};
    StoreLoad();
    for (int i = 0; i < g_store.n && i < kCustomMax; ++i) {
        Loadout l = g_store.custom[i];
        l.s4 = g_store.s4[i];
        rows[i].small.id = l.w[1] == kEmptyRow ? nullptr : Row(1, l.w[1]).sid;
        rows[i].large.id = l.w[0] == kEmptyRow ? nullptr : Row(0, l.w[0]).sid;
        rows[i].purch.id = l.w[2] == kEmptyRow ? nullptr : Row(2, l.w[2]).sid;
        for (int j = 0; j < 4; ++j) rows[i].skill[j] = j < 3 ? l.k[j] : l.s4;
        rows[i].lp = LoadoutCost(l);
        rows[i].name = g_store.names[i];
    }
    LauncherActiveRef active;
    const int slot = SlotOfIndex(g_store.active);
    active.custom = slot >= 0;
    active.index = active.custom ? slot
        : std::clamp(ClassOfIndex(g_store.active), 0, kClassCount - 1);
    const size_t nbody = BuildLauncherBody(body, sizeof body, rows, g_store.n, active, g_defs);
    if (nbody >= sizeof body) return;   // oversized body writes nothing
    body[nbody] = 0;
    if (!force && g_ljLast == body) return;
    if (::InterlockedCompareExchange(&g_ljWrBusy, 1, 0)) {
        g_ljLast.clear();         // a write is in flight: the next tick retries
        return;
    }
    g_ljLast.assign(body, nbody);
    char full[kLauncherFileCap];
    const size_t nfull = BuildLauncherFile(full, sizeof full, LjNowMs(), g_ljApplied, body);
    if (nfull >= sizeof full) {
        ::InterlockedExchange(&g_ljWrBusy, 0);
        g_ljLast.clear();
        return;
    }
    LjWrite* w = static_cast<LjWrite*>(std::calloc(1, sizeof *w));
    if (w) w->txt = static_cast<char*>(std::malloc(nfull + 1));
    if (!w || !w->txt) {
        if (w) std::free(w);
        ::InterlockedExchange(&g_ljWrBusy, 0);
        g_ljLast.clear();
        return;
    }
    std::memcpy(w->txt, full, nfull + 1);
    w->len = nfull;
    w->cls = !active.custom;
    w->idx = active.index;
    if (!engine::exe_side::FullPath(kLjGameFile, w->path, static_cast<int>(sizeof w->path))
        || std::snprintf(w->tmp, sizeof w->tmp, "%s.tmp", w->path) >= static_cast<int>(sizeof w->tmp)) {
        std::free(w->txt);
        std::free(w);
        ::InterlockedExchange(&g_ljWrBusy, 0);
        g_ljLast.clear();
        return;
    }
    const HANDLE th = ::CreateThread(nullptr, 0, LjWriteWorker, w, 0, nullptr);
    if (th) ::CloseHandle(th);
    else {
        std::free(w->txt);
        std::free(w);
        ::InterlockedExchange(&g_ljWrBusy, 0);
        g_ljLast.clear();
    }
}
int LjRow(int ws, const LauncherWeaponPick& pick) noexcept
{
    if (pick.choice == LauncherWeaponChoice::None) return static_cast<int>(kEmptyRow);
    if (pick.choice != LauncherWeaponChoice::Spec) return -1;
    if (ws == 2 && LauncherIsNotForSale(pick)) return static_cast<int>(kEmptyRow);
    const int n = std::max(Count(ws), StaticCount(ws));
    for (int i = 0; i < n; ++i) {
        const RowInfo r = Row(ws, static_cast<uint32_t>(i));
        if (r.sid && *r.sid && !std::strcmp(r.sid, pick.spec)) return i;
    }
    return -1;
}
bool LjImport()
{
    char path[MAX_PATH];
    if (!engine::exe_side::FullPath(kLjLauncherFile, path, static_cast<int>(sizeof path)))
        return false;
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!::GetFileAttributesExA(path, GetFileExInfoStandard, &a)) return false;
    const uint64_t stamp = (static_cast<uint64_t>(a.ftLastWriteTime.dwHighDateTime) << 32)
        | static_cast<uint32_t>(a.ftLastWriteTime.dwLowDateTime);
    if (!LauncherStampChanged(g_ljSeen, stamp, a.nFileSizeLow)) return false;
    const bool inMatch = net::match::liveness::Live();
    if (!LauncherGateOpen(g.up, inMatch, g_pending != 0, g_snap.ok)) return false;
    LauncherNoteStamp(g_ljSeen, stamp, a.nFileSizeLow);

    StoreLoad();
    LjStateLoad();
    char buf[kLauncherFileMax + 1];
    size_t n = 0;
    if (!LjRead(kLjLauncherFile, buf, kLauncherFileMax, n)) {
        TO1_LOG("gearup13: t2r-loadout-launcher.json unreadable (or over 16 KB)\n");
        return false;
    }
    static JsonDoc doc;
    if (!doc.Parse(buf, n)) {
        TO1_LOG("gearup13: t2r-loadout-launcher.json is not a loadout file, ignored\n");
        return false;
    }
    const int rv = doc.Get(doc.Root(), "rev"), cu = doc.Get(doc.Root(), "custom");
    if (doc.Type(rv) != JsonType::Number || doc.Type(cu) != JsonType::Array) {
        TO1_LOG("gearup13: t2r-loadout-launcher.json is not a loadout file, ignored\n");
        return false;
    }
    const int64_t rev = JsonInt(doc, rv);
    if (!SupersedeLauncher(g_ljApplied, rev)) return false;

    int fixed = 0;
    const int hadN = g_store.n;
    for (int i = 0; i < kCustomMax; ++i) {
        const int row = doc.At(cu, i);
        if (i >= g_store.n) {
            if (doc.Type(row) != JsonType::Object) break;
            DefaultCustom(g_store.custom[i]);
            g_store.s4[i] = 0;
            SetName(i, "", "launcher create");
            g_store.n = i + 1;
            TO1_LOG("gearup13: custom %d created by the launcher\n", i + 1);
        }
        if (doc.Type(row) != JsonType::Object) {
            ++fixed;
            continue;
        }
        const Loadout old = g_store.custom[i];
        const uint64_t old4 = g_store.s4[i];
        Loadout next = old;
        uint64_t s4 = old4;
        uint64_t skill[4] = { old.k[0], old.k[1], old.k[2], old4 };

        // The name is applied before validity and is never rolled back: an
        // over-13-LP row keeps its old weapons and skills but keeps its name.
        const std::string_view name = doc.Text(doc.Get(row, "name"));
        if (!name.empty()) {
            char clean[sizeof g_store.names[i]];
            std::snprintf(clean, sizeof clean, "%.*s",
                static_cast<int>(std::min(name.size(), sizeof clean - 1)), name.data());
            SetName(i, clean, "launcher");
        }
        const int pickSmall = LjRow(1, LauncherWeaponPickFromJson(
            doc, doc.Get(row, "small"), false));
        const int pickLarge = LjRow(0, LauncherWeaponPickFromJson(
            doc, doc.Get(row, "large"), true));
        const int pickPurch = LjRow(2, LauncherWeaponPickFromJson(
            doc, doc.Get(row, "purch"), true));
        if (pickSmall >= 0) next.w[1] = static_cast<uint32_t>(pickSmall);
        if (pickLarge >= 0) next.w[0] = static_cast<uint32_t>(pickLarge);
        if (pickPurch >= 0) next.w[2] = static_cast<uint32_t>(pickPurch);

        uint32_t used = 0;
        const int skills = doc.Get(row, "skills");
        for (int j = 0; j < 4; ++j) {
            const LauncherSkillPick p = LauncherSkillPickFromJson(
                doc, doc.At(skills, j), used, g_defs);
            if (p.choice == LauncherSkillChoice::Clear) skill[j] = 0;
            else if (p.choice == LauncherSkillChoice::Value) skill[j] = SkillValue(p.id, p.lv);
        }
        for (int j = 0; j < 3; ++j) next.k[j] = skill[j];
        s4 = skill[3];
        next.s4 = s4;
        if (!ValidLoadout(next)) {
            TO1_LOG("gearup13: launcher custom %d is %d LP or invalid, kept as it was\n",
                i + 1, LoadoutCost(next));
            g_store.custom[i] = old;
            g_store.s4[i] = old4;
            ++fixed;
        } else {
            g_store.custom[i] = next;
            g_store.s4[i] = s4;
        }
    }

    g_ljApplied = rev;
    const LauncherActivePick pick = LauncherActiveFromJson(doc, g_store.n, kClassCount);
    if (pick.valid) {
        const int want = pick.custom ? IndexOfSlot(pick.index) : kCustom + pick.index;
        if (net::gunlimit::PickRefused(want)) {
            // the daemon refused this pick: keep the current loadout; PickRefused
            // already raised the buzz + notice.
            TO1_LOG("gearup13: launcher pick %d refused by the gun limit\n", want);
        } else {
            g_store.active = want;
        }
    } else ++fixed;
    StoreSave();
    if (inMatch) {
        g_pending = g_store.active + 1;
        SnapTake();
        net::notify::Push(net::notify::NTF_LOADOUT,
            "Loadout updated - applies on your next life", 2.5f);
    } else {
        uint64_t s4 = 0;
        const Loadout& saved = SavedLoadout(g_store.active, s4);
        Loadout copy = saved;
        copy.s4 = s4;
        WriteLobby(copy, false);
    }
    LjExport(true);
    TO1_LOG("gearup13: launcher rev %lld applied (%d custom loadouts, %d created, "
        "%d slots fixed)%s\n", static_cast<long long>(rev), g_store.n, g_store.n - hadN,
        fixed, inMatch ? " mid-match - pending to the next spawn" : "");
    return true;
}
void LjTick(uint64_t now)
{
    if (!LauncherOn()) return;
    if (g_ljTickAt && now - g_ljTickAt < 500) return;
    g_ljTickAt = now;
    const bool force = g_ljFirst;
    g_ljFirst = false;
    if (!LjImport()) LjExport(force);
}

} // namespace net::ui::gearup13
