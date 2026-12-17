// net-replication-events-misc.cpp - the remaining owner-forwarded receive
// events (crossbow, weather, shot-ray, custom look, interrogation) of the
// net-replication registry split.

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net-session.hpp"
#include "net/game/peertrust.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/weather.hpp"
#include "net/audio/hud/crossbow-hud.hpp"
#include "net/audio/hud/stun-cough.hpp"
#include "net/audio/hud/stun-tone.hpp"
#include "net/audio/music/music-tier.hpp"
#include "net/audio/world/near-miss.hpp"
#include "net/match/modes/interrogation/interrogation.hpp"
#include "net/ui/customize-compose.hpp"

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
                net::audio::crossbow_hud::NoteBolt(static_cast<int>(c.senderSlot), ::GetTickCount64());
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
                slot, ::GetTickCount64(), look && std::strstr(look, "female") != nullptr,
                static_cast<uint64_t>(c.sender->npcSid));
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
                sane = sane && std::isfinite(v) && std::fabs(v) <= 1.0e6f;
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
            }
        }

    } // namespace

    void RegisterMiscEvents()
    {
        Register(static_cast<uint8_t>(NEVT_XBOLT),       EvtXbolt,       "xbolt");
        Register(static_cast<uint8_t>(NEVT_WEATHER),     EvtWeather,     "weather");
        Register(static_cast<uint8_t>(NEVT_SHOTRAY),     EvtShotRay,     "shotray");
        Register(static_cast<uint8_t>(NEVT_CUSTOM_LOOK), EvtCustomLook,  "custom_look");
        Register(static_cast<uint8_t>(NEVT_INTERROGATE), EvtInterrogate, "interrogate");
        Register(static_cast<uint8_t>(NEVT_STUNNED),     EvtStunned,     "stunned");
        Register(static_cast<uint8_t>(NEVT_STUN_BURST),  EvtStunBurst,   "stun_burst");
    }

} // namespace net::replication::events
