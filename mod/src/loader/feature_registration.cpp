// feature_registration.cpp - where every per-frame feature owner is wired to
// engine::feature. boot.cpp runs the phases; this file says what is in them.
//
// Ordering inside a phase is registration order and mirrors the ext's tick
// order, so an owner that must run first registers first.
//
// Adding a feature: include its header and add one Register() line (or an
// Install() line for a one-time hook). No boot.cpp edit is needed.

#include "net/audio/world/p1-regions.hpp"
#include "net/audio/world/xcam.hpp"
#include "net/match/presentation/sprint-meter.hpp"
#include "net/match/weapons/holster-fix.hpp"
#include "net/match/weapons/sidearm-points.hpp"
#include "engine/core/feature_registry.hpp"

#include "engine/engine.hpp"
#include "gameplay/gameplay.hpp"
#include "net/net.hpp"
#include "menu/loadseq.hpp"
#include "menu/net-menu.hpp"
#include "menu/sendoff.hpp"
#include "menu/titlebg.hpp"

namespace boot::feature_reg {

    namespace {

        using engine::feature::Phase;

        template <typename Fn>
        void Add(Phase phase, Fn&& fn, const char* name)
        {
            engine::feature::Register(phase, static_cast<Fn&&>(fn), name);
        }

    }

    void RegisterPreNet()
    {
        // ---- installs (idempotent owners, run where they always ran) ----
        Add(Phase::kPreNet, net::audio::xcam::InstallCameraFilter, "xcam_camera_filter");
        Add(Phase::kPreNet, net::match::weapons::holster_fix::Install, "holster_fix_install");
        Add(Phase::kPreNet, net::match::weapons::sidearm_points::Install, "sidearm_points_install");
        Add(Phase::kHudAndStun, net::match::weapons::holster_fix::Tick, "holster_debt_redraw");
        Add(Phase::kPreNet, net::match::melee_bridge::Install, "melee_bridge_install");
        Add(Phase::kPreNet, engine::edge_probe::Install, "edge_probe");
        Add(Phase::kPreNet, gameplay::fallprobe::Install, "fallprobe");
        Add(Phase::kPreNet, gameplay::settings_probe::Install, "settings_probe");
        Add(Phase::kPreNet, gameplay::sub_diag::Install, "sub_diag");
        Add(Phase::kPreNet, engine::crashguard::Install, "crashguard");
        Add(Phase::kPreNet, net::audio::music_hold_bridge::Init, "music_hold_bridge");
        Add(Phase::kPreNet, net::audio::xcam_bridge::Init, "xcam_bridge");
        Add(Phase::kPreNet, net::audio::music_sight::Install, "music_sight_install");
        Add(Phase::kPreNet, net::match::downed_bridge::Install, "downed_bridge_install");
        Add(Phase::kPreNet, net::anim::pairshift::Install, "pairshift_install");
        Add(Phase::kPreNet, net::match::melee_pullout_bridge::Install, "pullout_install");
        Add(Phase::kPreNet, gameplay::perks::bodyshield::Install, "bodyshield_install");
        Add(Phase::kPreNet, gameplay::dcounter::Install, "dcounter_install");
        Add(Phase::kPreNet, net::gift::Install, "gift_install");
        Add(Phase::kPreNet, net::audio::bomb_roll::Install, "bomb_roll_install");
        Add(Phase::kPreNet, [] (uint64_t) {
            static bool done = false;
            if (done) return;
            done = true;
            net::match::kick::InstallNoticeHooks();       // native g_kickMs: notice kick dedupe
            net::ui::kick_note::InstallNoticeHooks();      // the kick box takes over the toast line
            net::friends13::InstallNoticeHooks();          // route kind 'p' notice lines to friends13
        }, "notice_hooks");

        // ---- melee layer ----
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_bridge"));
            net::match::melee_bridge::Tick();
        }, "melee_bridge");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_autodraw"));
            gameplay::melee_autodraw::Tick();
        }, "melee_autodraw");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_stagger"));
            gameplay::melee_stagger::Tick(net::match::liveness::Live(), net::match::downed::IsDown(),
                false, engine::local_player::Health(), false, false,
                net::anim::paired::Active() || net::anim::psync::Active(), false, false);
        }, "melee_stagger");
        Add(Phase::kPreNet, [] (uint64_t now) {
            // a paired move / psync / down / match end is a HARD reset of the cadence lock;
            // brief busy states (stun, kick, early finisher) only pause it.
            engine::perf::Scope sc(engine::perf::PfReg("melee_pace"));
            gameplay::melee_pace::Tick(now, false, false,
                net::anim::paired::Active() || net::anim::psync::Active()
                || net::match::downed::IsDown() || !net::match::liveness::Live());
        }, "melee_pace");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_hitfx"));
            gameplay::melee_hitfx::Tick(net::match::liveness::Live(), false);
        }, "melee_hitfx");
        Add(Phase::kPreNet, [] (uint64_t now) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_beat"));
            gameplay::melee_beat::Tick(now);
        }, "melee_beat");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_drop"));
            gameplay::melee_drop::Tick();
        }, "melee_drop");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_contact"));
            gameplay::melee_duel_contact::Tick();
        }, "melee_duel_contact");
        Add(Phase::kPreNet, [] (uint64_t now) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_parry"));
            gameplay::melee_duel_parry::Tick(now);
        }, "melee_duel_parry");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_pin"));
            gameplay::melee_duel_pin::Tick();
        }, "melee_duel_pin");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_stance"));
            gameplay::melee_duel_stance::Tick();
        }, "melee_duel_stance");
        Add(Phase::kPreNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_tl"));
            gameplay::melee_duel_tl::Tick();
        }, "melee_duel_tl");
        Add(Phase::kPreNet, [] (uint64_t now) {
            engine::perf::Scope sc(engine::perf::PfReg("melee_duel_sptl"));
            gameplay::melee_duel_sptl::Tick(now);
        }, "melee_duel_sptl");
        Add(Phase::kPreNet, [] (uint64_t) { gameplay::melee_feel::Tick(1.0f / 60.0f); }, "melee_feel");
        Add(Phase::kPreNet, gameplay::melee_npcwind::Tick, "melee_npcwind");
        Add(Phase::kPreNet, gameplay::melee_qte::Tick, "melee_qte");
        Add(Phase::kPreNet, gameplay::melee_seq::Tick, "melee_seq");
        Add(Phase::kPreNet, [] (uint64_t) { engine::free_camera::Tick(1.0f / 60.0f); }, "free_camera");
        Add(Phase::kPreNet, [] (uint64_t) {
            // melee camera framing: the duel partner's puppet (or the running pair's two bodies)
            uint64_t att = 0, vic = 0;
            if (gameplay::melee_duel::Active() && gameplay::melee_duel::State().slot >= 0) {
                att = SID("player");
                vic = NetPlayers::BySlot(gameplay::melee_duel::State().slot).npcSid;
            } else if (net::anim::paired::Active()) {
                att = net::anim::paired::Get().entAtt;
                vic = net::anim::paired::Get().entVic;
            }
            if (att && vic) gameplay::melee_spcam::Apply(att, vic, 1.0f / 60.0f);
        }, "melee_spcam");
        Add(Phase::kPreNet, gameplay::meleeenv::Tick, "meleeenv");
        Add(Phase::kPreNet, [] (uint64_t) {
            const bool meleeActive = net::anim::paired::Active() || net::anim::psync::Active();
            gameplay::meleefov::Apply(meleeActive, false, 1.0f / 60.0f);
        }, "meleefov");
        Add(Phase::kPreNet, gameplay::world_prompt::Tick, "world_prompt");
        Add(Phase::kPreNet, [] (uint64_t) { gameplay::motion::Tick(1.0f / 60.0f); }, "motion");
        Add(Phase::kPreNet, gameplay::melee_aimkeep::Tick, "melee_aimkeep");
        Add(Phase::kPreNet, gameplay::mv3_anim::Tick, "mv3_anim");
        Add(Phase::kPreNet, [] (uint64_t now) {
            engine::perf::Scope sc(engine::perf::PfReg("mv3_glue"));
            gameplay::mv3_glue::Tick(now);
        }, "mv3_glue");

        // ---- diagnostics / dev owners ----
        Add(Phase::kPreNet, net::anti_cheat::Tick, "anti_cheat");
        Add(Phase::kPreNet, gameplay::fallprobe::Tick, "fallprobe_tick");
        Add(Phase::kPreNet, gameplay::dpadlog::Tick, "dpadlog");
        Add(Phase::kPreNet, [] (uint64_t) { gameplay::levelcull::Tick(net::match::liveness::Live()); }, "levelcull");
        Add(Phase::kPreNet, engine::ldcwatch::Tick, "ldcwatch");
        Add(Phase::kPreNet, gameplay::holster_trace::Tick, "holster_trace");
        Add(Phase::kPreNet, engine::loadheap::Tick, "loadheap");
        Add(Phase::kPreNet, engine::memmap::Tick, "memmap");
        Add(Phase::kPreNet, engine::mem_probe::Tick, "mem_probe");
        Add(Phase::kPreNet, engine::rsdiag::Tick, "rsdiag");
        Add(Phase::kPreNet, [] (uint64_t) { engine::rsz::Tick(net::match::liveness::Live()); }, "rsz");
        Add(Phase::kPreNet, [] (uint64_t) { engine::rszl::Tick(net::match::liveness::Live()); }, "rszl");
        Add(Phase::kPreNet, [] (uint64_t) { engine::rsdump::Tick(net::match::liveness::Live()); }, "rsdump");
        Add(Phase::kPreNet, [] (uint64_t) { engine::rslog::Tick(net::match::liveness::Live()); }, "rslog");
        Add(Phase::kPreNet, [] (uint64_t) { gameplay::p1_fire_flicker::Tick(net::match::liveness::Live()); }, "p1_fire_flicker");
        Add(Phase::kPreNet, gameplay::settings_probe::Tick, "settings_probe_tick");
        Add(Phase::kPreNet, gameplay::pairtest::Tick, "pairtest");
        Add(Phase::kPreNet, gameplay::sub_diag::Tick, "sub_diag_tick");
        Add(Phase::kPreNet, gameplay::throwtest::Tick, "throwtest");
        Add(Phase::kPreNet, gameplay::visdiag::Tick, "visdiag");
        Add(Phase::kPreNet, gameplay::uidump::Tick, "uidump");
        Add(Phase::kPreNet, engine::crashguard::Tick, "crashguard_tick");
        Add(Phase::kPreNet, gameplay::bot::Tick, "bot");
        Add(Phase::kPreNet, gameplay::wpnbreak::Tick, "wpnbreak");
        Add(Phase::kPreNet, engine::pad::Tick, "pad");

        // ---- shared match state and the paired-move owners ----
        Add(Phase::kPreNet, net::ui::prompt_anim::Tick, "prompt_anim");
        Add(Phase::kPreNet, net::match::liveness::Tick, "liveness");
        Add(Phase::kPreNet, net::clan::mission::Tick, "clan_mission");
        Add(Phase::kPreNet, net::ui::pmunlock::Tick, "pmunlock");
        Add(Phase::kPreNet, net::match::downed_bridge::Tick, "downed_bridge");
        Add(Phase::kPreNet, [] (uint64_t) { net::anim::pairshift::Tick(engine::frame::Count()); }, "pairshift_tick");
        Add(Phase::kPreNet, net::anim::psync::Tick, "psync");
        Add(Phase::kPreNet, net::match::melee_pullout_bridge::Tick, "pullout");
        Add(Phase::kPreNet, gameplay::dcounter::Tick, "dcounter");
        Add(Phase::kPreNet, net::gift::Tick, "gift");
        Add(Phase::kPreNet, [] (uint64_t now) {
            net::match::joelmm::Tick(now, engine::frame::Count());
        }, "joelmm");
        Add(Phase::kPreNet, [] (uint64_t now) {
            net::match::mp_snow::Tick(now, engine::frame::Count());
        }, "mp_snow");
    }

    void RegisterNet()
    {
        // after NetTick: owners that need the session state settled
        Add(Phase::kNet, engine::text_input::Install, "text_input_install");
        Add(Phase::kNet, net::ui::settext_hook::Install, "settext_hook_install");
        Add(Phase::kNet, engine::clipfx::Install, "clipfx_install");
        Add(Phase::kNet, engine::down_cam::Install, "down_cam_install");
        Add(Phase::kNet, net::match::death_react::Install, "death_react_install");
        Add(Phase::kNet, net::match::feel::Install, "feel_install");
        Add(Phase::kNet, net::match::flame2013::Install, "flame2013_install");
        Add(Phase::kNet, net::match::flashlight::Install, "flashlight_install");
        Add(Phase::kNet, net::anim::paired::hold::Install, "paired_hold_install");
        Add(Phase::kNet, gameplay::perks::skill_sync::Tick, "skill_sync");
        Add(Phase::kNet, [] (uint64_t) {
            engine::perf::Scope sc(engine::perf::PfReg("pullout::PostNetTick"));
            net::match::melee_pullout_bridge::PostNetTick();
        }, "pullout_post_net");
        Add(Phase::kNet, gameplay::perks::bodyshield::PostNetTick, "bodyshield_post_net");
        Add(Phase::kNet, net::audio::xcam_bridge::Tick, "xcam_bridge_tick");
    }

    void RegisterHudAndStun()
    {
        // Native menu / HUD owners. Each yields while the legacy ext is loaded so
        // the ext cannot push the same page or sample the same click twice.
        Add(Phase::kHudAndStun, net::audio::xcam::CameraTick, "xcam_camera_tick");
        Add(Phase::kHudAndStun, gameplay::armor::VisualTick, "armor_visual");
        Add(Phase::kHudAndStun, gameplay::armor::HoodTick, "armor_hood");
        Add(Phase::kHudAndStun, net::ui::launch_notice::Tick, "launch_notice");
        Add(Phase::kHudAndStun, net::ui::kick_note::Tick, "kick_note");
        Add(Phase::kHudAndStun, menu::loadseq::Tick, "loadseq");
        Add(Phase::kHudAndStun, net::ui::death_ui::Tick, "death_ui");
        Add(Phase::kHudAndStun, [] (uint64_t now) {
            net::audio::death_theme::Tick(now, net::ui::death_ui::Phase(), net::ui::death_ui::Final());
        }, "death_theme");
        Add(Phase::kHudAndStun, net::ui::killfeed::Tick, "killfeed");
        Add(Phase::kHudAndStun, net::ui::sbteam::Tick, "sbteam");
        Add(Phase::kHudAndStun, net::direct::Tick, "direct");
        Add(Phase::kHudAndStun, net::voice::Tick, "voice");
        Add(Phase::kHudAndStun, net::notice::Tick, "notice");
        Add(Phase::kHudAndStun, net::scopeglint::Tick, "scopeglint");
        Add(Phase::kHudAndStun, net::notify::Tick, "notify");
        Add(Phase::kHudAndStun, net::denynote::Tick, "denynote");
        Add(Phase::kHudAndStun, net::glass::Tick, "glass");
        Add(Phase::kHudAndStun, net::audio::music_sight::Tick, "music_sight");
        Add(Phase::kHudAndStun, net::audio::music_tier::Tick, "music_tier");
        Add(Phase::kHudAndStun, [] (uint64_t now) {
            gameplay::stun_lock::Tick(now, net::player_status::MatchLive());
        }, "stun_lock");
    }

    void RegisterAudio()
    {
        Add(Phase::kAudio, net::audio::sp_parity::Tick, "sp_parity");
        Add(Phase::kAudio, net::audio::voipspike::Tick, "voipspike");
        Add(Phase::kAudio, net::audio::voxchar::Tick, "voxchar");
        Add(Phase::kAudio, net::audio::lipsync::Tick, "lipsync");
        Add(Phase::kAudio, net::audio::vintage::Tick, "vintage");
        Add(Phase::kAudio, net::audio::shivsting::Tick, "shivsting");
        Add(Phase::kAudio, net::audio::near_miss::Tick, "near_miss");
        Add(Phase::kAudio, net::audio::immersion::Tick, "immersion");
        Add(Phase::kAudio, net::audio::p1_regions::Tick, "p1_regions");
        Add(Phase::kAudio, net::audio::alertsting::Tick, "alertsting");
        Add(Phase::kAudio, net::audio::stun_tone::Tick, "stun_tone");
        Add(Phase::kAudio, net::audio::bomb_roll::Tick, "bomb_roll");
        Add(Phase::kAudio, net::audio::crossbow_hud::Tick, "crossbow_hud");
        Add(Phase::kAudio, net::audio::stun_cough::Tick, "stun_cough");
        Add(Phase::kAudio, net::audio::downed_vox::Tick, "downed_vox");
        Add(Phase::kAudio, net::audio::exec_beg::Tick, "exec_beg");
        Add(Phase::kAudio, net::audio::exec_sp::Tick, "exec_sp");
        Add(Phase::kAudio, [] (uint64_t now) {
            net::audio::exec_music::Tick(now, net::player_status::MatchLive());
        }, "exec_music");
        Add(Phase::kAudio, net::audio::intvox::Tick, "intvox");
        Add(Phase::kAudio, net::audio::intfoley::Tick, "intfoley");
        Add(Phase::kAudio, net::audio::explus::Tick, "explus");
        Add(Phase::kAudio, net::audio::footsteps::Tick, "footsteps");
        Add(Phase::kAudio, net::audio::downed_music::Tick, "downed_music");
        Add(Phase::kAudio, net::audio::bladesfx::PendingTick, "bladesfx");
    }

    void RegisterSession()
    {
        Add(Phase::kSession, net::afk::Tick, "afk");
        Add(Phase::kSession, net::jip::Tick, "jip");
        Add(Phase::kSession, net::friends13::Tick, "friends13");
        Add(Phase::kSession, net::chat::Tick, "chat");
        Add(Phase::kSession, net::social::search_rows::Tick, "search_rows");
        Add(Phase::kSession, net::rank_badge::Tick, "rank_badge");
        Add(Phase::kSession, net::name_rim::Tick, "name_rim");
        Add(Phase::kSession, net::clan::Tick, "clan");
        Add(Phase::kSession, net::clan::page::Tick, "clan_page");
        Add(Phase::kSession, net::clan::pageui::Tick, "clan_pageui");
        Add(Phase::kSession, net::clan::perk::Tick, "clan_perk");
        Add(Phase::kSession, net::clan::card::Tick, "clan_card");
        Add(Phase::kSession, net::ui::postmatch::Tick, "postmatch");
        Add(Phase::kSession, net::ui::achieve::Tick, "achieve");
        Add(Phase::kSession, net::ui::choose::Tick, "choose");
        Add(Phase::kSession, net::clan::end::Tick, "clan_end");
        Add(Phase::kSession, [] (uint64_t now) {
            // The stage samples the settled page state first so its freecam can
            // suppress this frame's CUSTOMIZE / CHALLENGES input (ext czs_tick order).
            net::ui::customize::stage::Tick(now,
                net::ui::customize::Active() || net::ui::customize::challenges::Active(),
                net::ui::customize::EditingFaction(), net::ui::customize::CurrentSide());
        }, "customize_stage");
        Add(Phase::kSession, net::ui::customize::Tick, "customize");
        Add(Phase::kSession, net::ui::customize::challenges::Tick, "customize_challenges");
        Add(Phase::kSession, net::ui::customize::compose::Tick, "customize_compose");
        Add(Phase::kSession, net::ui::gearup13::Tick, "gearup13");
        Add(Phase::kSession, net::ui::match_flow::Tick, "match-flow");
        Add(Phase::kSession, menu::sendoff::Tick, "sendoff");
        Add(Phase::kSession, menu::titlebg::Tick, "titlebg");
        Add(Phase::kSession, net::ui::nrui::Tick, "nrui");
        Add(Phase::kSession, net::interrogation::Tick, "interrogation");
        Add(Phase::kSession, net::requeue::Tick, "requeue");
        Add(Phase::kSession, net::anim::paired::hold::Tick, "paired_hold");
        Add(Phase::kSession, net::match::exec_gore::Tick, "exec_gore");
        Add(Phase::kSession, net::match::backpack::Tick, "backpack");
        Add(Phase::kSession, net::match::bloodbuild::Tick, "bloodbuild");
        Add(Phase::kSession, engine::clipfx::Tick, "clipfx");
        Add(Phase::kSession, engine::down_cam::Tick, "down_cam");
        Add(Phase::kSession, net::match::death_react::Tick, "death_react");
        Add(Phase::kSession, net::match::feel::Tick, "feel");
        Add(Phase::kSession, net::match::weather::Tick, "weather");
        Add(Phase::kSession, net::match::containers::Tick, "containers");
        Add(Phase::kSession, net::match::dragon2013::Tick, "dragon2013");
        Add(Phase::kSession, net::match::expbow2013::Tick, "expbow2013");
        Add(Phase::kSession, net::match::explosives2013::Tick, "explosives2013");
        Add(Phase::kSession, net::match::flame2013::Tick, "flame2013");
        Add(Phase::kSession, net::match::flashlight::Tick, "flashlight");
        Add(Phase::kSession, net::gunlimit::Tick, "gunlimit");
        Add(Phase::kSession, net::helpcall::Tick, "helpcall");
        Add(Phase::kSession, net::report::Tick, "report");
        Add(Phase::kSession, engine::keybind::Tick, "keybind");
        Add(Phase::kSession, engine::padinject::Tick, "padinject");
        Add(Phase::kSession, net::match::nametag::Tick, "nametag");
        Add(Phase::kSession, net::match::itemspots::Tick, "itemspots");
        Add(Phase::kSession, net::match::lms::Tick, "lms");
        Add(Phase::kSession, net::match::medkits::Tick, "medkits");
        Add(Phase::kSession, net::match::sprint_meter::Tick, "sprint_meter");
        Add(Phase::kSession, net::match::nrbox::Tick, "nrbox");
        Add(Phase::kSession, net::match::placed_bomb::Tick, "placed_bomb");
        Add(Phase::kSession, net::match::revive2013::Tick, "revive2013");
        Add(Phase::kSession, net::match::hwid::Tick, "hwid");
        Add(Phase::kSession, net::rpcstate::Tick, "rpcstate");
        Add(Phase::kSession, net::match::supplybox::Tick, "supplybox");
        Add(Phase::kSession, net::match::stockpickup::Tick, "stockpickup");
        Add(Phase::kSession, net::ui::privlobby::Tick, "privlobby");
        Add(Phase::kSession, net::match::overtime::Tick, "overtime");
        Add(Phase::kSession, net::ui::modepick::Tick, "modepick");
    }

    void RegisterLate()
    {
        Add(Phase::kLate, engine::vfx::RetryTick, "vfx_retry");
        Add(Phase::kLate, engine::pcm::VoicesUpdate, "pcm_voices");
#ifdef TO1_DEBUG
        Add(Phase::kLate, engine::debugdraw::Tick, "debugdraw");
#endif
        Add(Phase::kLate, gameplay::barrelcheck::Tick, "barrel_check");
    }

} // namespace boot::feature_reg
