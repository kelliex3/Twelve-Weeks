// net-replication-events-misc.cpp - the remaining owner-forwarded receive
// events (crossbow, weather, shot-ray, custom look, interrogation) of the
// net-replication registry split.

#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/flow/factionlook-core.hpp"
#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/weather.hpp"
#include "net/audio/hud/crossbow-hud.hpp"
#include "net/audio/hud/stun-cough.hpp"
#include "net/audio/hud/stun-tone.hpp"
#include "gameplay/melee/dodge/stun-lock.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/entity/object.hpp"
#include "net/anim/paired.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/audio/music/music-tier.hpp"
#include "net/audio/world/near-miss.hpp"
#include "net/match/modes/interrogation/interrogation.hpp"
#include "net/ui/customize/customize-compose.hpp"

#include "engine/script/script.hpp"

#include <cmath>
#include <cstring>

namespace net::replication::events {

    namespace {

        // ext MSG_XBOLT 0x6E: the victim's bolt-in / bolt-out state.
        void EvtXbolt(Ctx& c)
        {
            CrossbowBoltEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            if (evt.state > 2) {
                net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow);
                return;
            }
            // peertrust xbolt_award (LOG default): a "bleed out" (state==2) / start claim is
            // rate-limited. Deny() is authoritative (DROP => reject, LOG => log+accept).
            if (evt.state == 2 || evt.state == 1) {
                static uint64_t last[net::peertrust::core::kSlots]{};
                if (c.senderSlot < net::peertrust::core::kSlots) {
                    const uint64_t win = (evt.state == 2) ? 8000ull : 3000ull;
                    if (last[c.senderSlot] && c.ptNow - last[c.senderSlot] < win) {
                        if (net::peertrust::Deny(net::peertrust::core::kXboltAward, c.senderSlot, c.ptNow)) return;
                    }
                    last[c.senderSlot] = c.ptNow ? c.ptNow : 1;
                }
            }
            if (c.senderSlot != net::session::MySlot())
                return;
            if (evt.state == 1)
                net::audio::crossbow_hud::NoteBolt(static_cast<int>(c.senderSlot), ::engine::frame::Ms());
            else if (evt.state == 0)
                net::audio::crossbow_hud::NoteClear(evt.pull != 0);
        }

        // ext MSG_WEATHER 0xAC: the host's current storm strength. The raw pod is
        // handed to the weather owner, which validates version / length and decodes
        // it with the same core rules the standalone test covers.
        void EvtWeather(Ctx& c)
        {
            if (!net::peertrust::core::HostOk(c.senderSlot, 0,
                    net::session::IsHost() ? 1 : 2, static_cast<uint32_t>(net::session::MySlot()))) {
                if (net::peertrust::Deny(net::peertrust::core::kHostOnly, c.senderSlot, c.ptNow)) return;
            }
            net::match::weather::OnWire(static_cast<int>(c.senderSlot), c.data, c.size);
        }

        // ext MSG_SHOTRAY 0xAF: the line the sender's shot flew, consumed by our near-miss
        // whizz receiver. Its geometry / gate is entirely in net/audio/near-miss.*.
        void EvtShotRay(Ctx& c)
        {
            ShotRayEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            net::audio::near_miss::OnShotRay(static_cast<int>(c.senderSlot), evt);
        }

        // ext MSG_CUSTOM_LOOK 0x59: the sender's outfit, cached by slot until
        // its next spawn. The 18-byte body and opcode are unchanged; the
        // compose owner rejects bad payloads and stale slot names.
        void EvtCustomLook(Ctx& c)
        {
            net::ui::customize::compose::NotePeer(static_cast<int>(c.senderSlot),
                                                 c.data, c.size, c.sender->name);
        }

        // ext MSG_INTERROGATE 0x60: [u8 victim][u8 state][u8 killer/team] -- the
        // 2013 Interrogation peer wire (start / done / stopped / dial tick /
        // unlock interrupted).
        void EvtInterrogate(Ctx& c)
        {
            // peertrust wire: [victim][state][extra] min 2 bytes.
            if (c.size < 2) { if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return; }
            if (c.data[0] >= kMaxNetPlayers) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }
            // peertrust int_near (LOG): interrogator (sender) should be near the victim.
            {
                int have = 0; float dx = 0, dy = 0, dz = 0;
                NetPlayer& sp = NetPlayers::BySlot(c.senderSlot);
                const uint8_t victim = c.data[0];
                Vector3 vpos{};
                bool haveV = false;
                if (victim == net::session::MySlot()) {
                    const uintptr_t loc = LOCATOR::GET_LOCATOR(SID("player"));
                    if (loc) { vpos = LOCATOR::GET_LOCATOR_POSITION(loc); haveV = true; }
                } else {
                    NetPlayer& vp = NetPlayers::BySlot(victim);
                    if (vp.spawned && vp.npcSid && ENTITY::DOES_EXIST(vp.npcSid) && !vp.dead) {
                        const Transform t = LOCATOR::GET_TRANSFORM(vp.npcSid); vpos = t.Position; haveV = true;
                    }
                }
                if (haveV && sp.spawned && sp.npcSid && ENTITY::DOES_EXIST(sp.npcSid) && !sp.dead) {
                    const Transform st = LOCATOR::GET_TRANSFORM(sp.npcSid);
                    dx = st.Position.x - vpos.x; dy = st.Position.y - vpos.y; dz = st.Position.z - vpos.z; have = 1;
                }
                if (!net::peertrust::core::Within(have, dx, dy, dz, 4.0f, 3.0f)) {
                    if (net::peertrust::Deny(net::peertrust::core::kIntNear, c.senderSlot, c.ptNow)) return;
                }
            }
            net::interrogation::OnEvent(c.senderSlot, c.data, c.size);
        }

        void EvtStunned(Ctx& c)
        {
            StunnedEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            const int slot = static_cast<int>(c.senderSlot);
            net::audio::music_tier::SetPeerStunned(slot, true);
            const char* look = c.sender->LookOrDefault();
            // Pass the puppet SID (ext pe+0x60) and no replicated root: the cough owner
            // resolves the live entity's world position, as ext's pcm_play_at did.
            net::audio::stun_cough::NotePeerStun(
                slot, ::engine::frame::Ms(), look && std::strstr(look, "female") != nullptr,
                static_cast<uint64_t>(c.sender->npcSid));
        }

        // Where a point sits around a character: 0 front, 1 behind, 2 left, 3 right
        // (ext DirAround).
        int DirAround(const float* loc, const float* pt)
        {
            const float qx = loc[4], qy = loc[5], qz = loc[6], qw = loc[7];
            const float fx = 2 * (qx * qz + qw * qy), fz = 1 - 2 * (qx * qx + qy * qy);
            const float dx = pt[0] - loc[0], dz = pt[2] - loc[2];
            const float fwd = fx * dx + fz * dz, side = fz * dx - fx * dz;
            const float a = ::engine::math::Abs(side);
            return fwd >= a ? 0 : -fwd >= a ? 1 : side > 0 ? 2 : 3;
        }

        // ext MSG_STUN_BURST 0x4F: the thrower's own burst point, sent ~0.1 s before the
        // stun is judged. The ext's thrower-side audio starts from the engine explode (at
        // this point); the native owner reads the same finite 12-byte prefix and applies
        // the 2013 radius. A current build's trailing [u64 sid] is ignored.
        void EvtStunBurst(Ctx& c)
        {
            StunBurstEvent evt;
            if (!ReadPod(c.data, c.size, evt)) return;
            bool sane = true;
            for (float v : evt.pos)
                sane = sane && ::engine::math::IsFinite(v)
                    && ::engine::math::Abs(v) <= 1.0e6f;
            if (!sane) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            } else {
                // peertrust burst_rate (LOG): cap stun-burst messages per sender.
                static uint32_t s_n[net::peertrust::core::kSlots]{};
                static uint64_t s_win[net::peertrust::core::kSlots]{};
                if (c.senderSlot < net::peertrust::core::kSlots) {
                    uint64_t& win = s_win[c.senderSlot]; uint32_t& n = s_n[c.senderSlot];
                    if (c.ptNow < win || c.ptNow - win >= 1000) { win = c.ptNow; n = 0; }
                    n++;
                    if (n > 6) { // >6 bursts/sec is abusive
                        if (net::peertrust::Deny(net::peertrust::core::kBurstRate, c.senderSlot, c.ptNow)) return;
                    }
                }
                // peertrust burst_near (LOG): burst origin must be near the sender puppet.
                {
                    int have = 0; float dx=0,dy=0,dz=0;
                    NetPlayer& sp = NetPlayers::BySlot(c.senderSlot);
                    if (sp.spawned && sp.npcSid && ENTITY::DOES_EXIST(sp.npcSid) && !sp.dead) {
                        const Transform t = LOCATOR::GET_TRANSFORM(sp.npcSid);
                        dx = evt.pos[0]-t.Position.x; dy = evt.pos[1]-t.Position.y; dz = evt.pos[2]-t.Position.z;
                        have = 1;
                    }
                    if (!net::peertrust::core::Within(have, dx,dy,dz, 12.0f, 6.0f)) {
                        if (net::peertrust::Deny(net::peertrust::core::kBurstNear, c.senderSlot, c.ptNow)) return;
                    }
                }
                net::audio::stun_tone::Burst(static_cast<int>(c.senderSlot), evt.pos, 4.25f);

                // The stun producer (ext stun_local + MSG_STUNNED): the burst
                // reaches us -> start the local stun lock and tell the peers.
                const uint64_t nowMs = ::engine::frame::Ms();
                float lb[16]{};
                if (engine::object::LocalPlayerWorld(lb)
                    && !net::match::downed::IsDown()
                    && engine::local_player::Health() > 0.0f
                    && !net::anim::paired::Active()) {
                    constexpr float kStunRadius = 4.25f;   // the 2013 stun-bomb radius
                    if (::engine::math::SqDistance(evt.pos, lb)
                        <= kStunRadius * kStunRadius) {
                        const int dir = DirAround(lb, evt.pos);
                        gameplay::stun_lock::Stun(nowMs, static_cast<int>(c.senderSlot));
                        const StunnedEvent out{ static_cast<uint8_t>(1 + dir) };
                        net::session::SendEvent(NEVT_STUNNED, out, 0);
                        TO1_LOG("[stun] stunned by slot %u - NEVT_STUNNED dir %d sent\n",
                            c.senderSlot, dir);
                    }
                }
            }
        }

    } // namespace

        // ext MSG_FACTION_LOOK 0x58: a peer's faction look state (applied).

        void EvtFactionLook(Ctx& c)
        {
            if (c.size < sizeof(FactionLookMsg)) return;
            FactionLookMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            // the match-boundary epoch (ext FlTrackState), then the message
            (void)net::match::factionlook::core::MatchState(net::match::factionlook::core::g_state,
                static_cast<uint8_t>(net::match::Get().GetPhase()));
            if (!net::match::factionlook::core::Recv(net::match::factionlook::core::g_state, c.senderSlot, m))
                return;     // stale / reordered copy
            TO1_LOG("[FACTIONLOOK] slot %u team %u cur %u next %u seq %u\n",
                static_cast<unsigned>(c.senderSlot), static_cast<unsigned>(m.team),
                static_cast<unsigned>(m.cur), static_cast<unsigned>(m.next),
                static_cast<unsigned>(m.seq));
        }

        // ext MSG_BOMB_BURST 0x6B: the sender's nail bomb burst at a point.
        uint64_t g_bombBurstMs = 0;
        float    g_bombBurstPos[3] = {};
        uint64_t g_bombBurstSid = 0;

        void EvtBombBurst(Ctx& c)
        {
            if (c.size < sizeof(BombBurstMsg)) return;
            BombBurstMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (!(m.pos[0] == m.pos[0]) || !(m.pos[1] == m.pos[1]) || !(m.pos[2] == m.pos[2]))
                return;                     // NaN point
            g_bombBurstMs = ::engine::frame::Ms();
            std::memcpy(g_bombBurstPos, m.pos, sizeof g_bombBurstPos);
            g_bombBurstSid = m.projectileSid;
        }

        // ext MSG_HITFX 0x6D: the victim reports that our throwable hit them -
        // the hit marker, rate-limited to one per sender per 400 ms.
        uint64_t g_hitFxLast[kMaxNetPlayers] = {};
        uint8_t  g_hitFxKind = 0;

        void EvtHitFx(Ctx& c)
        {
            if (c.size < sizeof(HitFxMsg)) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            HitFxMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (m.kind < 1 || m.kind > 3) return;
            const uint64_t now = ::engine::frame::Ms();
            if (now - g_hitFxLast[c.senderSlot] < 400) return;
            g_hitFxLast[c.senderSlot] = now;
            g_hitFxKind = m.kind;      // the hit marker colour/weapon by kind
        }

        // ext MSG_STUN_REST 0x7C: the sender's stun / smoke bomb rests at a
        // spot - our copy of it is moved there so its burst matches.
        struct StunRest { uint64_t sid = 0; float pos[3] = {}; uint64_t ms = 0; };
        StunRest g_stunRest;

        void EvtStunRest(Ctx& c)
        {
            if (::engine::flag::Present("t2r-no-stun-rest-sync.txt")) return;
            if (c.size < sizeof(StunRestMsg)) return;
            StunRestMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (!(m.pos[0] == m.pos[0]) || !(m.pos[1] == m.pos[1]) || !(m.pos[2] == m.pos[2]))
                return;                    // NaN point
            g_stunRest.sid = m.sid;
            std::memcpy(g_stunRest.pos, m.pos, sizeof g_stunRest.pos);
            g_stunRest.ms = ::engine::frame::Ms();
        }

        // ext MSG_BOMB_TRACK 0x7D: the sender's live bomb position / velocity,
        // so the receivers' copy follows the thrower's physics.
        struct BombTrack { uint64_t sid = 0; float pos[3] = {}; float vel[3] = {}; uint64_t ms = 0; };
        BombTrack g_bombTrack[8] = {};
        int       g_bombTrackNext = 0;

        void EvtBombTrack(Ctx& c)
        {
            if (c.size < sizeof(BombTrackMsg)) return;
            BombTrackMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            for (int i = 0; i < 3; ++i)
                if (!(m.pos[i] == m.pos[i]) || !(m.vel[i] == m.vel[i])) return;   // NaN
            // the newest row per sid
            BombTrack* row = nullptr;
            for (BombTrack& r : g_bombTrack)
                if (r.sid == m.sid) { row = &r; break; }
            if (!row) { row = &g_bombTrack[g_bombTrackNext]; g_bombTrackNext = (g_bombTrackNext+1) & 7; }
            row->sid = m.sid;
            std::memcpy(row->pos, m.pos, sizeof row->pos);
            std::memcpy(row->vel, m.vel, sizeof row->vel);
            row->ms = ::engine::frame::Ms();
        }

        // ext MSG_BOXOPEN 0x95: the sender's supply-box reach gesture
        // (1 = start, 0 = cancelled; the stance picks the reach).
        struct BoxOpenState { uint8_t on = 0, stance = 0; uint64_t ms = 0; };
        BoxOpenState g_boxOpen[kMaxNetPlayers] = {};

        void EvtBoxOpen(Ctx& c)
        {
            if (c.size < 1) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            BoxOpenMsg m{};
            std::memcpy(&m, c.data, c.size < sizeof m ? c.size : sizeof m);
            g_boxOpen[c.senderSlot] = { m.on, m.stance, ::engine::frame::Ms() };
        }

    void RegisterMiscEvents()
    {
        Register(static_cast<uint8_t>(NEVT_BOXOPEN), EvtBoxOpen, "box_open");
        Register(static_cast<uint8_t>(NEVT_BOMB_TRACK), EvtBombTrack, "bomb_track");
        Register(static_cast<uint8_t>(NEVT_STUN_REST), EvtStunRest, "stun_rest");
        Register(static_cast<uint8_t>(NEVT_HITFX), EvtHitFx, "hit_fx");
        Register(static_cast<uint8_t>(NEVT_BOMB_BURST), EvtBombBurst, "bomb_burst");
        Register(static_cast<uint8_t>(NEVT_FACTION_LOOK), EvtFactionLook, "faction_look");

        Register(static_cast<uint8_t>(NEVT_XBOLT),       EvtXbolt,       "xbolt");
        Register(static_cast<uint8_t>(NEVT_WEATHER),     EvtWeather,     "weather");
        Register(static_cast<uint8_t>(NEVT_SHOTRAY),     EvtShotRay,     "shotray");
        Register(static_cast<uint8_t>(NEVT_CUSTOM_LOOK), EvtCustomLook,  "custom_look");
        Register(static_cast<uint8_t>(NEVT_INTERROGATE), EvtInterrogate, "interrogate");
        Register(static_cast<uint8_t>(NEVT_STUNNED),     EvtStunned,     "stunned");
        Register(static_cast<uint8_t>(NEVT_STUN_BURST),  EvtStunBurst,   "stun_burst");
    }

} // namespace net::replication::events
