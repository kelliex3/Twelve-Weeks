// melee_drop.c transcribed to native engine conventions. Not runtime-verified.

#include "gameplay/melee/drop/melee-drop.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/net-session.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "engine/script/entity/object.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cstring>

namespace gameplay::melee_drop {

    namespace {
        struct Mown {
            uint64_t sid = 0, rx_ms = 0;
            int16_t dur = -1;
            uint64_t a_sid = 0, a_ms = 0;
            int16_t a_dur = -1;
            uint64_t forget_sid = 0, forget_ms = 0;
            int was_dead = 0, pend = 0;
            uint64_t died_t60 = 0, drop_h = 0, chk_t60 = 0;
            char drop_n[32] = {};
            uint64_t swept_t60 = 0;
            int hold = 0;
        } gMown[kMaxPeers];

        struct Pdur { uint64_t h = 0, base = 0, born = 0; int dur = 0; float pos[3] = {}; };
        Pdur gPdur[kPdurN];
        struct { uint64_t base = 0; int dur = 0; uint64_t until_ms = 0; } gWant{};
        struct { uint64_t base = 0; int dur = 0; } gLast{};
        int gPeerMelee[kMaxPeers];   // g_peer_melee (pool style)

        uint64_t NowMs() { const double m = engine::frame::NowMs(); return m > 0.0 ? static_cast<uint64_t>(m) : 0ull; }
        uint64_t T60() { return engine::frame::Count(); }

        bool FileOn(const char* f) { return engine::flag::Present(f); }
    }

    bool Off() { return FileOn("t2r-no-mown-drop.txt"); }
    bool DisHeldOnly() { return FileOn("t2r-dis-held-only.txt"); }

    // ---- melee durability / disarm class (ext t2r-ext.c MELEE_CLS / MELEE_TAB, ctxdown.c cd_dis_class) ----
    namespace {
        enum { MC_FIST, MC_1HBLUNT, MC_1HBLADE, MC_2HBLUNT, MC_MACHETE, MC_N };
        constexpr int kMeleePickupHealth = 5;   // MELEE_PICKUP_HEALTH
        constexpr int kMacheteHealth = 3;       // MELEE_MACHETE_HEALTH
        struct ClsRow { const char* n; int hits, dur; };
        constexpr ClsRow kMeleeCls[MC_N] = {
            { "fists", 6, 0 }, { "1h blunt", 5, 10 }, { "1h blade", 4, 4 }, { "2h blunt", 4, 5 }, { "machete", 3, 0 },
        };
        struct TabRow { const char* n; int c; int pickup; };
        constexpr TabRow kMeleeTab[] = {
            { "crowbar", MC_1HBLUNT, 1 }, { "short-pipe", MC_1HBLUNT, 1 }, { "pipe-wrench", MC_1HBLUNT, 1 },
            { "hammer-modern", MC_1HBLUNT, 1 }, { "hammer-scar", MC_1HBLUNT, 1 }, { "club-1h-police", MC_1HBLUNT, 1 }, { "club-1h-scar", MC_1HBLUNT, 1 },
            { "tomahawk", MC_1HBLADE, 1 }, { "hatchet-modern", MC_1HBLADE, 1 }, { "hatchet", MC_1HBLADE, 1 },
            { "two-by-four", MC_2HBLUNT, 1 }, { "baseball-bat", MC_2HBLUNT, 1 }, { "lead-pipe", MC_2HBLUNT, 1 },
            { "fireman-axe", MC_2HBLUNT, 1 },
            { "machete", MC_MACHETE, 1 }, { "machete-scar", MC_MACHETE, 1 },
        };
        int ClsDur(int c)
        {
            if (c == MC_1HBLADE && FileOn("t2r-blade-dur-old.txt")) return 8;
            return c == MC_MACHETE ? kMacheteHealth : c > MC_FIST && c < MC_N ? kMeleeCls[c].dur : 0;
        }
    } // namespace

    int MeleeDurName(const char* n)
    {
        for (const TabRow& r : kMeleeTab)
            if (n && std::strcmp(r.n, n) == 0) return ClsDur(r.c);
        return kMeleePickupHealth;
    }
    bool MeleeDurW(uint64_t w)
    {
        for (const TabRow& r : kMeleeTab)
            if (SID(r.n) == w) return ClsDur(r.c) > 0;
        return false;
    }
    uint64_t BaseWeapon(uint64_t w);   // forward (defined below)
    namespace {
        constexpr DisMask MakeMask(bool oneH, bool hatchet, bool twoH)
        {
            DisMask m{};
            m.oneHBlunt = oneH ? 1 : 0;
            m.hatchet = hatchet ? 1 : 0;
            m.hatchetVarA = hatchet ? 1 : 0;   // the variants ride with the hatchet
            m.hatchetVarB = hatchet ? 1 : 0;
            m.twoHBlunt = twoH ? 1 : 0;
            return m;
        }
        constexpr DisMask kDis1HBlunt = MakeMask(true, false, false);
        constexpr DisMask kDisHatchet = MakeMask(false, true, false);
        constexpr DisMask kDis2HBlunt = MakeMask(false, false, true);

    } // namespace

    DisMask DisClass(uint64_t w, const char** nm)
    {
        // cd_dis_class: SP's defender weapon bits of a held melee item (0 = none / not a melee / the machete).
        const char* n = nullptr;
        if (nm) *nm = nullptr;
        if (!w || w == ~0ULL) return {};
        // melee_class_of(w, &n): use the native melee table
        int cls = -1;
        for (const TabRow& r : kMeleeTab)
            if (SID(r.n) == w) { cls = r.c; n = r.n; break; }
        if (cls < 0 || !n) {
            const uint64_t bw = BaseWeapon(w);
            n = nullptr;
            if (bw == w) return {};
            for (const TabRow& r : kMeleeTab)
                if (SID(r.n) == bw) { cls = r.c; n = r.n; break; }
            if (cls < 0 || !n) return {};
        }
        if (nm) *nm = n;
        struct DisRow { const char* n; DisMask m; };
        static const DisRow T[] = {
            { "crowbar", kDis1HBlunt }, { "short-pipe", kDis1HBlunt },
            { "pipe-wrench", kDis1HBlunt }, { "hammer-modern", kDis1HBlunt },
            { "hammer-scar", kDis1HBlunt }, { "club-1h-police", kDis1HBlunt },
            { "club-1h-scar", kDis1HBlunt },
            { "tomahawk", kDisHatchet },
            { "hatchet-modern", kDisHatchet },
            { "hatchet", kDisHatchet },
            { "lead-pipe", kDis2HBlunt }, { "two-by-four", kDis2HBlunt },
            { "baseball-bat", kDis2HBlunt }, { "fireman-axe", kDis2HBlunt },
        };
        for (const DisRow& r : T)
            if (std::strcmp(r.n, n) == 0) return r.m;
        return {};
    }

    // cd_dis_drop_style: the drop-pool style, probed in the ext's order.
    int DisDropStyle(DisMask m) noexcept
    {
        if (m.oneHBlunt) return 0;
        if (m.hatchet) return 1;
        if (m.twoHBlunt) return 2;
        return -1;
    }
    uint64_t BaseWeapon(uint64_t w) { return net::match::bloodbuild::core::BaseWeapon(w); }
    int MeleeTabCount() { return static_cast<int>(sizeof kMeleeTab / sizeof kMeleeTab[0]); }
    const char* MeleeTabName(int i) { return i >= 0 && i < MeleeTabCount() ? kMeleeTab[i].n : nullptr; }
    bool SendTramp(uint8_t type, const uint8_t* b, uint64_t n, uint8_t target)
    {
        net::session::SendEventRaw(type, b, static_cast<uint8_t>(n), target);
        return true;
    }
    uint64_t SpawnPickup(const float pos[3], const char* name, int count, const char*)
    {
        // `spawn-item-pickup count`. Native `DC::Call`. `name`.
        uint64_t n = SID(name);
        uint64_t posVec = MEMORY::ALLOC_VECTOR(Vector3{ pos[0], pos[1], pos[2] });
        uint64_t r = DC::Call<"spawn-item-pickup">(posVec, n, static_cast<uint64_t>(count));
        return r;
    }
    void DropPickup(const float pos[3], int count)
    {
        // ext drop_melee_pickup: spawn a melee weapon pickup at the body.
        // Native `DC::Call<"spawn-item-pickup">` via SpawnPickup.
        if (!pos) return;
        SpawnPickup(pos, "melee-pickup", count, "death drop");
    }
    uint64_t KillBodyLocator(int slot)
    {
        // native seam: `kill_body_locator` -> body position of a dead slot's puppet.
        // Query the net player's puppet handle, then its world position.
        if (slot < 0 || slot >= kMaxPeers) return 0;
        auto& np = NetPlayers::BySlot(slot);
        uint64_t h = static_cast<uint64_t>(np.npcSid);
        if (!h || h == ~0ULL) return 0;
        float out[8] = {};
        if (!engine::object::EntityWorld(static_cast<StringId64>(h), out)) return 0;
        uint64_t vec = MEMORY::ALLOC_VECTOR(Vector3{ out[0], out[1], out[2] });
        return vec;
    }

    bool Droppable(uint64_t w, const char** nm)
    {
        const char* n = nullptr;
        const bool ok = w && w != ~0ULL && DisDropStyle(DisClass(w, &n)) >= 0 && n;
        if (nm) *nm = ok ? n : nullptr;
        return ok;
    }

    uint64_t Peer(int s)
    {
        if (s < 0 || s >= kMaxPeers || !gMown[s].sid || !gMown[s].rx_ms ||
            NowMs() - gMown[s].rx_ms > kMownFreshMs)
            return 0;
        return gMown[s].sid;
    }
    int PeerDur(int s) { return Peer(s) ? gMown[s].dur : -1; }

    void Forget(int s, uint64_t w)
    {
        if (s < 0 || s >= kMaxPeers) return;
        const uint64_t b = w ? BaseWeapon(w) : 0;
        gMown[s].sid = gMown[s].a_sid = 0;
        gMown[s].forget_sid = b ? b : w;
        gMown[s].forget_ms = NowMs();
        if (gMown[s].pend == 1) gMown[s].pend = 0;
    }

    void PdurNote(uint64_t h, uint64_t item, int dur, const float pos[3], const char*)
    {
        if (!h || h == ~0ULL || !MeleeDurW(BaseWeapon(item) ? BaseWeapon(item) : item) || dur <= 0 || !pos) return;
        int k = -1;
        for (int i = 0; i < kPdurN && k < 0; ++i) if (!gPdur[i].h || T60() - gPdur[i].born > 18000) k = i;
        if (k < 0) { k = 0; for (int i = 1; i < kPdurN; ++i) if (gPdur[i].born < gPdur[k].born) k = i; }
        gPdur[k].h = h; gPdur[k].base = BaseWeapon(item) ? BaseWeapon(item) : item; gPdur[k].dur = dur; gPdur[k].born = T60();
        std::memcpy(gPdur[k].pos, pos, 12);
    }

    void PdurWant(uint64_t w, int dur, const char*)
    {
        if (!w || w == ~0ULL || dur <= 0) return;
        gWant.base = BaseWeapon(w) ? BaseWeapon(w) : w; gWant.dur = dur; gWant.until_ms = NowMs() + 4000;
    }

    int PdurPick(uint64_t w, char* why, size_t wl)
    {
        if (FileOn("t2r-no-pickup-dur.txt") || !w || w == ~0ULL) return 0;
        const uint64_t b = BaseWeapon(w) ? BaseWeapon(w) : w;
        if (gWant.base == b && NowMs() < gWant.until_ms) {
            int d = gWant.dur; gWant.base = 0;
            std::snprintf(why, wl, "the disarm hand-off"); return d;
        }
        int best = -1; float bd = 1e9f;
        for (int i = 0; i < kPdurN; ++i) {
            if (!gPdur[i].h || gPdur[i].base != b) continue;   // drops_alive seam omitted
            if (0 < bd) { bd = 0; best = i; }
        }
        if (best < 0) { std::snprintf(why, wl, "no ledger pickup of it gone near us"); return 0; }
        int d = gPdur[best].dur; gPdur[best].h = 0;
        std::snprintf(why, wl, "ledger pickup"); return d;
    }

    void SendTick()
    {
        static uint64_t lastSid = 0, lastMs = 0, lastChk = 0;
        static int16_t lastDur = -2; static uint8_t seq = 0;
        const uint64_t now = NowMs();
        if (now - lastChk < 250) return;
        lastChk = now;
        // dead / respawning: receivers keep what we carried alive
        if (!engine::local_player::Health() || engine::local_player::Health() <= 0.0f) return;
        // `mown_self` native seam; carried droppable melee + durability. Use 0/-1 placeholder.
        uint64_t w = 0; int16_t d = -1;
        if (w == lastSid && d == lastDur && now - lastMs < 2000) return;
        uint8_t m[12];
        m[0] = 1;
        std::memcpy(m + 1, &w, 8); std::memcpy(m + 9, &d, 2); m[11] = seq++;
        SendTramp(kMsgMown, m, sizeof m, 0xff);
        lastSid = w; lastDur = d; lastMs = now;
    }

    void Recv(uint32_t slot, const uint8_t* b, uint64_t len)
    {
        if (slot >= kMaxPeers || !b || len < 11 || b[0] != 1) return;
        uint64_t w; int16_t d;
        std::memcpy(&w, b + 1, 8); std::memcpy(&d, b + 9, 2);
        if (w && !Droppable(w, nullptr)) w = 0;
        if (w && gMown[slot].forget_sid == w && NowMs() - gMown[slot].forget_ms < 5000) return;
        gMown[slot].sid = w; gMown[slot].dur = d; gMown[slot].rx_ms = NowMs();
    }

    void Tick()
    {
        static bool inMatch = false;
        if (!net::match::liveness::Live()) { if (inMatch) { Reset(); inMatch = false; } return; }
        inMatch = true;
        SendTick();
        const uint32_t me = static_cast<uint32_t>(net::session::MySlot());
        const uint64_t now = NowMs();
        const bool sweepOff = FileOn("t2r-mown-no-sweep-wait.txt");
        for (uint32_t s = 0; s < kMaxPeers; ++s) {
            if (s == me) continue;
            if (!NetPlayers::BySlot(static_cast<int>(s)).active) continue;   // no puppet this frame
            int dead = !NetPlayers::BySlot(static_cast<int>(s)).spawned ||
                       NetPlayers::BySlot(static_cast<int>(s)).dead;
            if (!dead && gMown[s].rx_ms && now - gMown[s].rx_ms < kMownFreshMs) {
                gMown[s].a_sid = gMown[s].sid; gMown[s].a_dur = gMown[s].dur; gMown[s].a_ms = now;
            }
            if (dead && !gMown[s].was_dead) {
                gMown[s].died_t60 = T60(); gMown[s].pend = 0; gMown[s].hold = 0;
                const char* n = nullptr;
                if (!Off() && gMown[s].a_sid && now - gMown[s].a_ms < 60000 && Droppable(gMown[s].a_sid, &n)) {
                    gMown[s].pend = 1; std::snprintf(gMown[s].drop_n, sizeof gMown[s].drop_n, "%s", n);
                } else if (gPeerMelee[s] >= 0 && (Off() || !gMown[s].a_ms)) {
                    gMown[s].pend = 2;
                }
            }
            gMown[s].was_dead = dead;
            if (!dead) { gMown[s].pend = 0; gMown[s].hold = 0; continue; }
            if (gMown[s].pend) {
                const uint64_t age = T60() - gMown[s].died_t60;
                const bool busy = net::anim::paired::Active() || net::anim::psync::BusySlot(static_cast<int>(s));
                if (age < kMownDropDelay || (busy && age < kMownDropMax)) continue;
                // v5-mown2: post-death sweep. t2r-mown-no-sweep-wait.txt = old.
                if (gMown[s].pend == 1 && !sweepOff && gMown[s].swept_t60 < gMown[s].died_t60 && age < 480) continue;
                const uint64_t posLoc = KillBodyLocator(static_cast<int>(s));
                if (!posLoc) { if (age < kMownDropMax + 60) continue; gMown[s].pend = 0; continue; }
                float p[3] = {0,0,0};
                if (gMown[s].pend == 1) {
                    int full = MeleeDurName(gMown[s].drop_n);
                    int d = gMown[s].a_dur > 0 ? gMown[s].a_dur : full;
                    if (full > 0 && d > full) d = full;
                    gMown[s].drop_h = SpawnPickup(p, gMown[s].drop_n, d, "death drop");
                    gMown[s].chk_t60 = T60() + 120; gMown[s].hold = 1;
                } else if (gPeerMelee[s] >= 0) DropPickup(p, gPeerMelee[s]);
                gPeerMelee[s] = -1; gMown[s].pend = 0; gMown[s].a_sid = 0;
            }
            if (gMown[s].chk_t60 && T60() >= gMown[s].chk_t60) gMown[s].chk_t60 = 0;
        }
    }

    void Reset()
    {
        for (auto& m : gMown) m = Mown{};
        for (auto& p : gPdur) p = Pdur{};
        gWant = {}; gLast = {};
        for (int i = 0; i < kMaxPeers; ++i) gPeerMelee[i] = -1;
    }

} // namespace gameplay::melee_drop
