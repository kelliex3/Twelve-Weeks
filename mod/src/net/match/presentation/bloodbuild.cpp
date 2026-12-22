#include "engine/core/math.hpp"
#include "net/match/presentation/bloodbuild-internal.hpp"

namespace net::match::bloodbuild {

    using namespace detail;

    namespace detail {


        // ext MeleeBladeKills: defined near the end; used by BbPairTick above it.
        bool MeleeBladeKills(uint64_t weapon);

        // ---- small helpers ---------------------------------------------------------------
        double PsyncMs() { return ::net::anim::paired::Ms(); }

        float FrameMsC()
        {
            const float ms = engine::frame::DeltaMs();
            return ms < 5.0f ? 5.0f : ms > 50.0f ? 50.0f : ms;   // ext FrameMsC
        }

        uint8_t* BbMe() { return engine::backpack_prop::Me(); }

        bool LogCap(int& c, int n) { return c++ < n; }

        // ext: MatchSubstate() == 6. The mod maps "in game" to the level phases.
        bool InLevel()
        {
            const ::net::match::Phase p = ::net::match::Get().GetPhase();
            return p >= ::net::match::Phase::LoadingPlaceSpawn && p <= ::net::match::Phase::Live;
        }

        const char* BbName(int who)
        {
            static char b[4][24];
            static unsigned i;
            char* o = b[i++ & 3];
            if (who == kUs)
                return "ourselves";
            std::snprintf(o, 24, "slot %d", who);
            return o;
        }

        // BbHash / BbZone now live in the pure core (core::Hash / core::PickZone).

        uint64_t BbEnt(int who)
        {
            if (who == kUs)
                return SID("player");
            return who >= 0 && who < kMaxNetPlayers ? g_bb[who].h : 0;
        }

        int BbBodyOfEnt(uint64_t ent)
        {
            if (ent == SID("player"))
                return kUs;
            if (!ent)
                return -1;
            for (int s = 0; s < kMaxNetPlayers; s++)
                if (g_bb[s].h == ent)
                    return s;
            return -1;
        }

        // ext BbOff / BbNoDirt / BbNoShiv (CfxeFile: a 2 s cached sidecar test).
        bool BbOff()
        {
            static int c = -1;
            static uint64_t k;
            return engine::clipfx::File("t2r-no-blood-buildup.txt", &c, &k);
        }
        bool BbNoDirt()
        {
            static int c = -1;
            static uint64_t k;
            return engine::clipfx::File("t2r-no-blood-dirt.txt", &c, &k);
        }
        bool BbNoShiv()
        {
            static int c = -1;
            static uint64_t k;
            return engine::clipfx::File("t2r-no-shiv-blood.txt", &c, &k);
        }

        bool MeleeBladeKills(uint64_t weapon)
        {
            return MeleeRuleBlade(weapon) && !IntLive();
        }


    } // namespace detail

    void Tick()
    {
        static bool registered;
        if (!registered) {
            registered = true;
            // ext paired.c's psync_abort calls BbCancelPair; here it is registered instead.
            ::net::anim::paired::SetAbortHandler(BbCancelPair);
        }
        static int announced;
        if (!engine::frame::Count())
            return;
        if (BbOff()) {
            BbPin(0);
            if (g_bbInit) {
                std::memset(g_bb, 0, sizeof g_bb);
                std::memset(g_bbQ, 0, sizeof g_bbQ);
            }
            return;
        }
        const bool inMatch = InLevel();
        BbPin(inMatch ? 1 : 0);
        if (!inMatch) {
            std::memset(g_bb, 0, sizeof g_bb);
            std::memset(g_bbQ, 0, sizeof g_bbQ);
            g_bbUidSeen = 0;
            return;
        }
        BbInit();
        if (!g_bbNfx)
            return;
        if (!announced) {
            announced = 1;
            TO1_LOG("[BLOOD] build-up on (hits, executions, kills nearby, downed crawl; "
                "new life = clean; t2r-no-blood-buildup.txt = off)\n");
        }
        // ourselves: local health every 3rd frame, the life token, the downed state.
        {
            float lb[8];
            const float* ml = ::engine::object::LocalPlayerWorld(lb) ? lb : nullptr;
            static float hp = -1.0f;
            if (engine::frame::Count() % 3 == 0)
                hp = engine::local_player::Health();
            // ext: g_downed ? (g_downDying || g_uc4DyingUntil ? 2 : 1) : 0. The two dying
            // latches live in the ported downed core; without a death-clip producer they stay
            // clear, so this reads 1 while down until that feature is cut over.
            const int st = ::net::player_status::LocalDownState();
            if (ml)
                BbBodyTick(kUs, st, 0, hp, ml, SID("player"),
                    static_cast<uint32_t>(engine::backpack_prop::LifeId()));
        }
        for (int sl = 0; sl < kMaxNetPlayers; sl++) {
            NetPlayer& p = NetPlayers::BySlot(sl);
            if (!p.IsActiveRemote()) {
                if (g_bb[sl].seen)
                    g_bb[sl] = BbBody{};
                continue;
            }
            const uint64_t h = p.npcSid;
            if (!h)
                continue;
            float np[8] = {};
            np[0] = p.State().posX;
            np[1] = p.State().posY;
            np[2] = p.State().posZ;
            if (np[0] != np[0] || np[2] != np[2]
                || ::engine::math::Abs(np[0]) > 1e5f || ::engine::math::Abs(np[2]) > 1e5f)
                continue;
            const int dead = p.dead ? 1 : 0;
            // ext: g_peerDowned[sl] == 1 ? 1 : == 2 ? 2 : 0 -- the wire already carries the
            // distinction, so this is faithful whenever the downed bridge feeds peer events.
            const int st = ::net::player_status::PuppetDownState(sl);
            const float hp = (!dead && engine::frame::Count() % 3 == static_cast<uint64_t>(sl % 3))
                ? ENTITY::GET_HEALTH(h)
                : (g_bb[sl].hpOk ? g_bb[sl].hp : -1.0f);
            BbBodyTick(sl, st, dead, hp, np, h, 0);
        }
        BbPairTick();
        GxbTick();
        // due effects, at most 2 per frame.
        const double now = PsyncMs();
        int done = 0;
        for (int i = 0; i < kQueue && done < 2; i++) {
            if (!g_bbQ[i].kind || g_bbQ[i].due > now)
                continue;
            const BbPend p = g_bbQ[i];
            g_bbQ[i].kind = 0;
            if (p.who != kUs && !g_bb[p.who].h)
                continue;
            BbDo(&p);
            done++;
        }
    }

    // ext bb_melee_kind(w, dmg) (-1 / 0 / 1) is pure and lives in the core as
    // core::MeleeKind. The unported melee hooks still hand us the already
    // classified `blade` flag, so no weapon/damage decision remains here.
    void NoteMeleeBlow(int who, bool blade)
    {
        if (who >= 0 && who <= kMaxNetPlayers) {
            g_bbMeleeAt[who] = engine::frame::Ms();
            g_bbMeleeBlade[who] = blade ? 1 : 0;
        }
    }

    int IgSlam(uint64_t ent, int second)
    {
        return BbIgSlam(ent, second);
    }

    void GunWound(int who, int zone)
    {
        GxbWound(who, zone);
    }

    void GunPool(uint64_t ent, int who, double delayMs)
    {
        GxbPool(ent, who, delayMs);
    }

    void Reset()
    {
        BbPin(0);
        std::memset(g_bb, 0, sizeof g_bb);
        std::memset(g_bbQ, 0, sizeof g_bbQ);
        std::memset(g_bbMeleeAt, 0, sizeof g_bbMeleeAt);
        std::memset(g_bbMeleeBlade, 0, sizeof g_bbMeleeBlade);
        g_bbUidSeen = 0;
        g_bbUidWait = 0;
    }

}   // namespace net::match::bloodbuild
