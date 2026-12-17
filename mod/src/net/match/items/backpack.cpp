#include "net/match/items/backpack-internal.hpp"

namespace net::match::backpack {

    using namespace bpdetail;

    namespace bpdetail {


        void BpOwnSet(int phase, double now, const char* why)
        {
            if (phase == g_bpo.phase)
                return;
            if (phase == kPhaseOpen) {
                // latch the last idle sample: by the menu flag the engine may already be in its intro
                g_bpo.stance = core::ValidStance(g_bpo.stIdle) ? g_bpo.stIdle : core::kStand;
                g_bpo.stCandN = 0;
                g_bpo.stNext = now + 250.0;
                g_bpo.recLoopT0 = 0;
                g_bpo.recStop = g_bpo.phase == kPhaseClosing;
                if (g_bpo.recStop)
                    TO1_LOG("bptrack: own reopen mid-outro - this open records no track samples\n");
            }
            if (phase == kPhaseClosing) {
                // crouched during a standing open (the standing loop IS crouch-craft-idle):
                // the engine plays the crouch outro now, so record / send that stance's row
                const int closeStance = core::ClosingStance(g_bpo.stance, OwnStanceMeasure(nullptr));
                if (closeStance != g_bpo.stance) {
                    TO1_LOG("bp: own stance stand -> crouch at the close (crouched during a standing open) - the crouch outro plays\n");
                    g_bpo.stance = closeStance;
                }
            }
            TO1_LOG("bp: own phase %s -> %s at t %.0f ms (%s), stance %s\n",
                kPhaseName[g_bpo.phase & 3], kPhaseName[phase & 3], now, why,
                core::StanceName(g_bpo.stance));
            if (phase == kPhaseIdle
                && (g_bpo.phase == kPhaseClosing || g_bpo.phase == kPhaseAbort))
                BptOpenDone();
            g_bpo.phase = phase;
            g_bpo.tPhase = now;
            g_bpo.seq++;
            g_bpo.tChange = now;
            g_bpo.copies = 2;
            BpSend(now);
            g_bpo.nextSend = now + 100.0;
        }

        int OwnDead()
        {
            const uint64_t d = ENTITY::IS_DEAD(SID("player"));
            return d != static_cast<uint64_t>(-1) && (d & 0xff);
        }

        void BpOwnTick(double now)
        {
            static int menuWas;
            const int live = net::player_status::MatchLive() ? 1 : 0;
            const int menu = live
                && (net::gui2::PlayerMenuActive() == 1 || net::gui2::BackpackOpen());
            const int gone = !live || net::player_status::LocalDowned() || OwnDead();
            if (g_bpo.seenEnter != ::engine::backpack_prop::EnterCount()) {
                g_bpo.seenEnter = ::engine::backpack_prop::EnterCount();
                if (g_bpo.phase == kPhaseOpen) {
                    const double d = ::engine::backpack_prop::EnterMs() - g_bpo.tPhase;
                    g_bpo.enterMs = d >= 0 && d < 60000 ? static_cast<uint16_t>(d) : 0xffff;
                }
            }
            if (g_bpo.seenLeave != ::engine::backpack_prop::LeaveCount()) {
                g_bpo.seenLeave = ::engine::backpack_prop::LeaveCount();
                if (g_bpo.phase == kPhaseClosing) {
                    const double d = ::engine::backpack_prop::LeaveMs() - g_bpo.tPhase;
                    g_bpo.leaveMs = d >= 0 && d < 60000 ? static_cast<uint16_t>(d) : 0xffff;
                }
            }
            if (gone) {
                if (g_bpo.phase == kPhaseOpen || g_bpo.phase == kPhaseClosing)
                    BpOwnSet(kPhaseAbort, now,
                        !live ? "match end / not in game" :
                        net::player_status::LocalDowned() ? "downed" : "dead");
                else if (g_bpo.phase == kPhaseAbort && now - g_bpo.tPhase > 1000.0)
                    BpOwnSet(kPhaseIdle, now, "abort sent");
            } else if (menu && !menuWas)
                BpOwnSet(kPhaseOpen, now, "menu opened = intro clip starts");
            else if (!menu && menuWas && g_bpo.phase == kPhaseOpen)
                BpOwnSet(kPhaseClosing, now, "menu closed = outro clip starts");
            else if (g_bpo.phase == kPhaseClosing
                && core::OutroOverdue(g_bpo.stance, now - g_bpo.tPhase,
                                      ::engine::backpack_prop::Hid() != 0))
                BpOwnSet(kPhaseIdle, now, "outro over");
            else if (g_bpo.phase == kPhaseAbort && now - g_bpo.tPhase > 1000.0)
                BpOwnSet(kPhaseIdle, now, "abort sent");
            menuWas = menu;
            {
                static int offWas;
                if ((::engine::backpack_prop::Hid() != 0) != offWas) {   // the bag swap moment
                    offWas = ::engine::backpack_prop::Hid() != 0;
                    BpSend(now);
                    g_bpo.tChange = now;
                    g_bpo.copies = 2;
                    g_bpo.nextSend = now + 100.0;
                }
            }
            if (live && !gone)
                BpOwnStanceTick(now);
            BptOwnSample(now);
            BptSendTick(now);
            if (now >= g_bpo.nextSend) {   // change copies at +100 / +300 ms, then the period
                BpSend(now);
                const double period =
                    g_bpo.phase == kPhaseOpen || g_bpo.phase == kPhaseClosing ? 500.0 : 3000.0;
                if (g_bpo.copies == 2) {
                    g_bpo.copies = 1;
                    g_bpo.nextSend = g_bpo.tChange + 300.0;
                } else {
                    g_bpo.copies = 0;
                    g_bpo.nextSend = now + period;
                }
            }
        }

        // ==================================================================================
        //  Own-side per-frame poll (ext FeatureBackpackProp, the parts that are not hooks)
        // ==================================================================================
        void OwnPoll(double now, bool inMatch)
        {
            static int menuWas;
            static double tMenuOpen;
            static int fbHid;
            static double tFbLast;   // ext t_fb_last: last frame the menu was up (src=3 fallback tail)
            if (!inMatch) {
                // level gone: the bodies die with it
                ::engine::backpack_prop::ClearHeld();
                fbHid = 0;
                return;
            }
            uint8_t* me = ::engine::backpack_prop::Me();
            auto* ctrl = reinterpret_cast<engine::types::BackpackAnimCtrl*>(
                ::engine::backpack_prop::CtrlOwn());
            const int menu = (net::gui2::PlayerMenuActive() == 1) || net::gui2::BackpackOpen();
            if (menu != menuWas) {
                if (menu)
                    tMenuOpen = now;
                TO1_LOG("bp: own menu %s t %.0f ms; ctrl %p active %d, bag %s\n",
                    menu ? "OPEN" : "CLOSE", now, static_cast<void*>(ctrl),
                    ctrl ? static_cast<int>(ctrl->active) : -1,
                    ::engine::backpack_prop::Hid() ? "off (prop out)" : "on the back");
                menuWas = menu;
            }
            // SP: opening the backpack on the move stops the player. While our menu is open in
            // a live match, up, and the engine bag is active (or still in the 1.2 s stow /
            // intro window, or t2r-bp-hold-old.txt is present), run the same per-frame natives
            // the execution / intro locks use; the stick reads as released and locomotion plays
            // its own stop under the craft intro. Closing the menu gives the stick back at once
            // (the natives are one-frame). t2r-bp-menu-move.txt restores the old MP behaviour.
            // LocalDowned() reads the ported core (dormant by default), so this "up" gate
            // becomes faithful when the downed bridge is enabled.
            {
                static int logged;
                const bool oldMp = ::engine::flag::Present("t2r-bp-menu-move.txt", 180);
                if (!menu)
                    logged = 0;
                else if (!oldMp
                    && net::player_status::MatchLive()
                    && !net::player_status::LocalDowned()
                    && me
                    && ((ctrl && ctrl->active) || now - tMenuOpen < 1200.0
                        || ::engine::exe_side::Exists("t2r-bp-hold-old.txt"))) {
                    DC::Call<"player-disable-move-stick">();
                    DC::Call<"player-disable-jump">();
                    DC::Call<"player-disable-roll">();
                    if (!logged) {
                        logged = 1;
                        // The ext also logs BpOwnSpeed(); the mod has no momentum reader, so log
                        // the menu state instead.
                        TO1_LOG("bp: own menu open %.0f ms (bag active %d) - move stick / jump / "
                                "roll off while it stays open (SP: the backpack stops the "
                                "player)\n", now - tMenuOpen,
                            ctrl ? static_cast<int>(ctrl->active) : -1);
                    }
                }
            }
            ::engine::backpack_prop::RunPendingLeave(menu != 0);
            {   // ps57 recovery (ext): the put-away refused a frame before "menu OPEN ... active 0",
                // never an ENTER, the menu could not be closed. The menu is up, the engine's bag did
                // not come up 300 ms after the open and a refusal of ours came right before it:
                // holster the weapon now with our own instant holster (our call passes every gate),
                // once per open. t2r-bp-hold-old.txt = off. The refusal-frame PRODUCER (the holster
                // fix / sreq gate) is not ported, so this stays inert until it lands.
                static double doneOpen = -1.0;
                const uint64_t refuse = ::engine::backpack_prop::RefuseFrame();
                const uint64_t frame = ::engine::frame::Count();
                if (menu && ctrl && !ctrl->active && doneOpen != tMenuOpen
                    && now - tMenuOpen > 300.0 && refuse && frame >= refuse
                    && frame - refuse < 120
                    && ::engine::backpack_prop::CurrentWeapon()
                    && !::engine::exe_side::Exists("t2r-bp-hold-old.txt")) {
                    doneOpen = tMenuOpen;
                    const uint64_t held = ::engine::backpack_prop::CurrentWeapon();
                    const uint64_t r = PLAYER::HOLSTER_WEAPON_INSTANTLY(0, 0);
                    TO1_LOG("bp: ps57 menu open %.0f ms with no bag and our put-away refusal %llu frames ago - instant holster of %llx -> %llx (held now %llx)\n",
                        now - tMenuOpen, static_cast<unsigned long long>(frame - refuse),
                        static_cast<unsigned long long>(held),
                        static_cast<unsigned long long>(r),
                        static_cast<unsigned long long>(::engine::backpack_prop::CurrentWeapon()));
                }
            }
            if (::engine::backpack_prop::Hid() && !::engine::backpack_prop::HeldGenOk()) {
                // our new life (new body) voids the held state
                ::engine::backpack_prop::ClearHeld();
                fbHid = 0;
                ::engine::backpack_prop::ReapplyRig();
                TO1_LOG("bp: own new body while the bag was off - held state dropped, rig pair re-applied\n");
            }
            if (ctrl) {
                const bool active = ctrl->active != 0;
                if (active && !::engine::backpack_prop::Hid())
                    ::engine::backpack_prop::WornOff(me, 2);
                else if (!active && ::engine::backpack_prop::Hid())
                    ::engine::backpack_prop::WornOn(me, 2);
                fbHid = 0;
            } else if (me && ::engine::backpack_prop::LookProp(
                           ::engine::backpack_prop::PlayerLook(me)) >= 0) {
                // ext src=3 fallback: with no controller reachable, the per-look TAB-prop
                // table (ported BpTables / BpLookProp) still tells us this look has a bag.
                // Hide the worn bag while the menu is up (or for 1.5 s after it closes) so
                // the menu never shows the worn bag over the craft prop. src 3 is the
                // fallback's enter/leave reason (ext BpWornOff/BpWornOn(me, 3)).
                if (menu)
                    tFbLast = now;
                const bool want = menu || (fbHid && now - tFbLast < 1500.0);
                if (want && !::engine::backpack_prop::Hid()) {
                    ::engine::backpack_prop::WornOff(me, 3);
                    fbHid = 1;
                } else if (!want && ::engine::backpack_prop::Hid() && fbHid) {
                    ::engine::backpack_prop::WornOn(me, 3);
                    fbHid = 0;
                }
            }
            if (::engine::backpack_prop::Hid() && me)
                ::engine::backpack_prop::HideWornNow(me);
        }

    } // namespace bpdetail

    // -------------------------------------------------------------------------------------

    void Tick()
    {
        const double now = NowMs();
        const bool inLevel = InLevel();
        ::engine::backpack_prop::Install();
        InstallPickHook();   // ext InstallBackpackPropHook (first FeatureBackpackProp call)
        ::engine::backpack_prop::SetInMatch(inLevel);
        OwnPoll(now, inLevel);
        BpOwnTick(now);
        PupTick(now);
    }

    void OnEvent(uint8_t senderSlot, const uint8_t* data, uint8_t size)
    {
        if (senderSlot >= kMaxNetPlayers || !data)
            return;
        if (size >= 6 && data[0] == kBptVer) {
            if (senderSlot != static_cast<uint8_t>(net::session::MySlot()))
                BptNetRecv(senderSlot, data, size);
            return;
        }
        if (size >= 6 && data[0] == kBptrVer) {
            if (senderSlot != static_cast<uint8_t>(net::session::MySlot()))
                BptrNetRecv(senderSlot, data, size);
            return;
        }
        core::BpMsg m{};
        if (!core::Decode(data, size, m))
            return;
        if (senderSlot == static_cast<uint8_t>(net::session::MySlot()))
            return;
        const double now = NowMs();
        const int s = senderSlot;
        const int changed = m.phase != g_bpp[s].phase || m.seq != g_bpp[s].seq;
        const float ow = OnewayMs(s);
        g_bpp[s].rxMs = now;
        g_bpp[s].ctRx = static_cast<double>(m.el_ms) + ow;
        if (m.stance != static_cast<uint8_t>(g_bpp[s].stance)) {
            TO1_LOG("bp: slot %d rx owner stance %s -> %s (phase %s, %u ms in)\n",
                s, core::StanceName(g_bpp[s].stance), core::StanceName(m.stance),
                kPhaseName[m.phase], m.el_ms);
            g_bpp[s].stance = m.stance;
        }
        if (changed)
            TO1_LOG("bp: slot %d rx phase %s (seq %u, %u ms into it, one-way ~%.0f ms, owner bag %s, swap at enter %d / leave %d ms, stance %s) at t %.0f ms; puppet %s\n",
                s, kPhaseName[m.phase], static_cast<unsigned>(m.seq), m.el_ms, ow,
                m.bagoff ? "off" : "on",
                m.enter_ms == 0xffff ? -1 : static_cast<int>(m.enter_ms),
                m.leave_ms == 0xffff ? -1 : static_cast<int>(m.leave_ms),
                core::StanceName(m.stance), now, kClipName[g_bpp[s].clip & 3]);
        g_bpp[s].phase = m.phase;
        g_bpp[s].seq = m.seq;
        g_bpp[s].wantOff = m.bagoff != 0;
        if (m.enter_ms != 0xffff && m.enter_ms > 0 && m.enter_ms < 1500)
            g_bpp[s].enterPred = m.enter_ms;
    }

    void Reset()
    {
        for (int s = 0; s < kMaxNetPlayers; s++) {
            g_bpp[s] = PupState{};
            for (int c = 0; c < kBptNC; c++) {
                std::memset(g_bptpOk[s][c], 0, kBptN);
                std::memset(g_bptrpOk[s][c], 0, kBptN);
            }
            g_bptNrx[s] = 0;
            g_bptrNrx[s] = 0;
        }
        g_bpo = OwnState{};
        ::engine::armor_rig::Reset();   // the rig's per-body state dies with the level (ext armor visual)
    }

    // ext bp_own_phase_now(): our own phase is not idle (open / closing / abort).
    bool OwnPhaseNow()
    {
        return g_bpo.phase != kPhaseIdle;
    }

}
