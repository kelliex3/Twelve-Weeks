#include "net-replication-internal.hpp"

namespace net::replication::reset {
    void LocalRuntime()
    {
        memset(s_deathPending, 0, sizeof(s_deathPending));
        memset(s_deathAnimated, 0, sizeof(s_deathAnimated));
        memset(s_deathPendingAge, 0, sizeof(s_deathPendingAge));  // no latch survives a session
        auto& L = LocalState();
        L.respawnTimer.Clear();
        L.respawnLastSec = -1;
        L.wasDead = false;
        L.healProgress = 0.0f;
        L.healPeak = 0.0f;
        net::gui2::ClearMatch();
        s_matchSyncAccum = 0.0f;
        s_pingAccum = 0.0f;
        g_local = LocalCapture{};
    }

    void GameplayOwners()
    {
        gameplay::perks::Reset();
        gameplay::melee::Reset();
        gameplay::slowdown::Reset();
        net::vox::Reset();
        net::afk::Reset();
        net::jip::Reset();
        net::friends13::Reset();
        net::chat::Reset();
        ::engine::text_input::Reset();
    }

    void SessionOwners()
    {
        net::social::search_rows::Reset();
        net::ui::settext_hook::Reset();
        net::rank_badge::Reset();
        net::name_rim::Reset();
        net::match::kick::Reset();
        net::ui::kick_note::Reset();
        net::ui::launch_notice::ResetRuntime(); // keeps the once-per-run latch
        menu::loadseq::Reset();
        net::ui::killfeed::Reset();
        net::ui::prompt_anim::Reset();
        net::ui::prompt_producer::Reset();
        net::ui::radar_box::Reset();
        net::ui::sbteam::Reset();
        net::match::melee_bridge::Reset();
        net::match::melee_pullout_bridge::Reset();
        gameplay::perks::bodyshield::Reset();
        gameplay::dcounter::Reset();
        gameplay::melee_stagger::Reset();
        gameplay::melee_pace::Reset();
        gameplay::melee_hitfx::Reset();
        gameplay::melee_autodraw::Reset();
        gameplay::melee_beat::Reset();
        gameplay::melee_camcont::Reset();
        ::engine::free_camera::Reset();
        gameplay::melee_drop::Reset();
        gameplay::melee_duel_contact::Reset();
        gameplay::melee_duel_parry::Reset();
        gameplay::melee_duel_pin::Reset();
        gameplay::melee_duel_stance::Reset();
        gameplay::melee_duel_tl::Reset();
        gameplay::melee_duel_sptl::Reset();
        gameplay::melee_feel::Reset();
        gameplay::melee_npcwind::Reset();
        gameplay::melee_qte::Reset();
        gameplay::melee_seq::Reset();
        gameplay::melee_spcam::Reset();
        gameplay::meleeenv::Reset();
        gameplay::meleefov::Reset();
        gameplay::world_prompt::Reset();
        gameplay::motion::Reset();
        gameplay::melee_aimkeep::Reset();
        gameplay::mv3_anim::Reset();
        gameplay::mv3_glue::Reset();
        gameplay::dpadlog::Reset();
        gameplay::levelcull::Reset();
        gameplay::holster_trace::Reset();
        gameplay::fallprobe::Reset();
        gameplay::pairtest::Reset();
        gameplay::bot::Reset();
        gameplay::wpnbreak::Reset();
        gameplay::armor::Reset();
        net::anim::pairshift::Reset();
        net::anim::psync::Reset();
        net::match::downed_bridge::Reset();
        net::match::bloodbuild::Reset();
        net::anim::paired::hold::Reset(); // clears the deferred clear / held hp / limp latches
        net::match::exec_gore::Reset();  // drops the armed gun exec + latched weapon SID
        net::match::death_react::Reset();
        net::match::feel::Reset();
        net::match::joelmm::Reset();    // guarded Joel MM scan / cached pose slots
        net::match::mp_snow::Reset();   // guarded winter garment melt / apply state
        net::match::weather::Reset();   // host plan / ramp / bed / force file caches
        // Clear burst queues / burn observers / peer light and flame state before the
        // authoritative match clocks below; no owner reads a fresh clock at reset.
        net::match::containers::Reset();   // seed / taken rolls / pickup entities
        net::match::dragon2013::Reset();   // shooter burns / observer fx
        net::match::expbow2013::Reset();   // arrow trackers / burst filters
        net::match::explosives2013::Reset(); // blast queue / molotov fire fields
        net::match::flame2013::Reset();    // own flame / peer flames / hit clocks
        net::match::flashlight::Reset();   // local toggle / peers / puppets / patch latch
        net::gunlimit::Reset();        // gun limit: limits, daemon state, held notice
        net::helpcall::Reset();        // helpcall: marks, cooldowns, button latch
        net::interrogation::Reset();     // interrogation: reply latch, event queue, run latch
        net::interrogation_hud::Reset();   // interrogation HUD widget cache
        net::intwarp::Reset();        // intwarp: no session state
        net::report::Reset();         // REPORT PLAYER box + worker intent
        net::gift::Reset();
        gameplay::perks::skill_sync::Reset();
        net::netsmooth::bridge::ResetAll();
        net::match::dedicated::Reset();
        net::match::liveness::Reset();
        net::clan::Reset();
        net::clan::page::Reset();
        net::clan::pageui::Reset(); // to1/clan13 page owner session reset
        net::clan::mission::Reset();
        net::match::itemspots::Reset();
        net::match::lms::Reset();
        net::match::medkits::Reset();
        net::match::nrbox::Reset();
        net::match::placed_bomb::Reset();
        net::match::revive2013::Reset();
        net::match::hwid::Reset();
        net::rpcstate::Reset();
        net::match::supplybox::Reset();
        net::match::stockpickup::Reset();
        net::ui::privlobby::Reset();
        net::match::overtime::Reset();
        net::ui::modepick::Reset();
        net::clan::card::Reset();
        net::clan::end::Reset();
        net::clan::perk::Reset();
        net::ui::postmatch::Reset();
        net::ui::gearup13::Reset();   // GEAR UP page state / pending mid-match loadout
        net::ui::achieve::Reset();
        net::ui::pmunlock::Reset();   // match-start unlock grid / UNLOCKS stage
        net::ui::choose::Reset();
        net::ui::customize::Reset();
        net::ui::customize::challenges::Reset();
        net::ui::customize::compose::Reset();
        net::ui::customize::stage::Reset();
        net::ui::nrui::Reset();    // shared frame glides / cached layouts
        net::ui::match_flow::Reset();    // MAP VOTE page / 0xEA poll state
        menu::sendoff::Reset();    // shared-horn send-off birds / fades / voices
        menu::titlebg::Reset();    // title background camera / boot cover
        net::ui::death_ui::Reset();
        net::requeue::Reset();
        net::direct::Reset();
    }

    void AudioOwners()
    {
        net::audio::music_tier::Reset();
        net::audio::music_sight::Reset();
        ::engine::render_camera::Reset();
        ::engine::clipfx::Reset();    // keeps the installed watch, clears its verdict / replay state
        ::engine::down_cam::Reset();   // clears the authored camera hold / blend
        net::audio::near_miss::Reset();
        net::audio::immersion::Reset(); // breath / screen / heart / tinnitus / muffle state
        net::audio::alertsting::Reset(); // alert-sting quiet / gap / delayed-play clocks
        net::audio::stun_tone::Reset();
        net::audio::crossbow_hud::Reset();
        net::audio::stun_cough::Reset();
        net::audio::downed_vox::Reset();
        net::audio::exec_beg::Reset();
        net::audio::exec_sp::Reset();
        net::audio::intvox::Reset();
        net::audio::intfoley::Reset();
        net::audio::pmsfx::Reset();
        net::audio::explus::Reset();
        net::audio::footsteps::Reset();
        net::audio::sp_parity::Reset();
        net::audio::voipspike::Reset();
        net::audio::vintage::Reset();
        net::audio::voxchar::Reset();
        net::audio::effort::Reset();
        net::audio::bomb_roll::Reset();
        net::audio::death_theme::Reset();
        net::audio::downed_music::Reset();
        net::audio::music_hold::Reset();
        net::audio::exec_music::Reset();
        net::audio::shivsting::Reset();
        net::audio::xcam_bridge::Reset();
        gameplay::stun_lock::Reset();
    }

    void MatchAuthority()
    {
        kListenModeDurability = 1.0f;

        net::patch::FlushMaterialPatchQueue();

        auto& L = LocalState();
        L.killerSlot = -1;
        s_specActive = false;
        L.elimSpec = false;
        L.elimSpecTime = 0.0f;
        L.specTargetSlot = -1;
        L.specOrphan = 0.0f;
        L.specStuckLogged = false;
        s_blueElimFor = 0.0f;
        s_redElimFor = 0.0f;
        for (auto& s : TheMatch().slotState) s.respawnGrace = 0.0f;

        L.respawnPending = false;
        L.respawnPendingSec = 0.0f;
        for (auto& s : TheMatch().slotState) s.grantCooldown = 0.0f;
        for (auto& s : TheMatch().slotState) s.dead = false;

        L.firstLethalSlot = -1;
        L.firstLethalWeapon = 0;
        L.firstLethalHead = false;
        L.lastDamagerSlot = -1;
        L.lastDamageWeapon = 0;
        L.lastDamageHead = false;
        L.lastDamageAt = -1000.0f;
        TheMatch().nowSec = 0.0f;
    }

} // namespace net::replication::reset
