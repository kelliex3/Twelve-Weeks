// net-replication-events-owners.cpp - the receive events that only forward to
// their native owner (a first domain of the net-replication registry split).

#include "net-replication-events.hpp"

#include "glass.hpp"
#include "kill-feed.hpp"
#include "net/ui/kill-feed-icons.hpp"
#include "net-protocol.hpp"
#include "net/game/peertrust.hpp"
#include "net/match/items/backpack.hpp"
#include "net/match/items/containers.hpp"
#include "net/match/presentation/death-react.hpp"
#include "net/match/weapons/dragon2013.hpp"
#include "net/match/weapons/expbow2013.hpp"
#include "net/match/weapons/explosives2013.hpp"
#include "net/match/presentation/feel.hpp"
#include "net/match/weapons/flame2013.hpp"
#include "net/match/presentation/flashlight.hpp"
#include "gameplay/perks/skill-sync.hpp"
#include "net/audio/vox/voice.hpp"
#include "net/match/downed/helpcall.hpp"
#include "net/ui/scopeglint.hpp"
#include "gameplay/perks/bodyshield.hpp"

namespace net::replication::events {

    namespace {

        void EvtVoice(Ctx& c)
        {
            // reliable local fallback for voice; the direct path is netdirect kind 4.
            net::voice::ReceiveEvent(c.senderSlot, c.data, c.size);
        }

        void EvtScopeGlint(Ctx& c)
        {
            net::scopeglint::OnEvent(c.senderSlot, c.data, c.size);
        }

        void EvtGlass(Ctx& c)
        {
            net::glass::OnEvent(c.senderSlot, c.data, c.size);
        }

        void EvtBackpack(Ctx& c)
        {
            net::match::backpack::OnEvent(c.senderSlot, c.data, c.size);
        }

        // ext MSG_SK_SYNC 0x50: peer skill rows / effective Agility. Pinned to
        // the ext's byte, so an ext client keeps its own feed during cutover.
        void EvtSkills(Ctx& c)
        {
            gameplay::perks::skill_sync::OnEvent(c.senderSlot, c.type, c.data, c.size);
        }

        // ext MSG_BS 0x5C: a body-shield grab's ACC / AIM / END / KILL and the
        // native kOpStart. The owner validates the uid and both participants.
        void EvtBodyShield(Ctx& c)
        {
            gameplay::perks::bodyshield::OnEvent(c.senderSlot, c.data, c.size);
        }

        // ext MSG_DEATHREACT 0x72 / MSG_HITREACT 0x73: the native sole owners. Both
        // validate their own 5-byte / 2-byte bodies and yield while the ext is loaded,
        // so an ext client's announcement is still consumed by its own hook in cutover.
        void EvtDeathReact(Ctx& c)
        {
            // peertrust wire: fixed 5-byte body
            if (c.size < 5) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }
            net::match::death_react::Handle(c.senderSlot, c.data, c.size);
        }

        void EvtHitReact(Ctx& c)
        {
            // peertrust wire: fixed 2-byte body
            if (c.size < 2) {
                if (net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow)) return;
            }
            net::match::feel::Handle(c.senderSlot, c.data, c.size);
        }

        // ext MSG_KFWEAPON 0x94: [u8 victimSlot][u64 LE weapon][u8 1 = down].
        // Broadcast by the victim; a peer waiting on a down / kill row fills it in
        // (validated inside OnPeerWeapon, including data[0] == senderSlot).
        void EvtKfWeapon(Ctx& c)
        {
            net::ui::killfeed::OnPeerWeapon(c.senderSlot, c.data, c.size);
        }

        // pins are shared with the ext transport, so no payload is coerced here.
        void EvtCloot(Ctx& c)
        {
            net::match::containers::OnEvent(c.senderSlot, c.data, c.size);
        }

        void EvtExpbowBurst(Ctx& c) { net::match::expbow2013::OnEvent(c.senderSlot, c.data, c.size); }
        void EvtFlame(Ctx& c)      { net::match::flame2013::OnEvent(c.senderSlot, c.data, c.size); }
        void EvtBlastRes(Ctx& c)   { net::match::explosives2013::OnEvent(c.senderSlot, c.data, c.size); }
        void EvtDragon(Ctx& c)     { net::match::dragon2013::OnEvent(c.senderSlot, c.data, c.size); }
        void EvtFlash(Ctx& c)      { net::match::flashlight::OnEvent(c.senderSlot, c.data, c.size); }
        // ext NEVT_HELPCALL 0x9D: [u8 kind 1 ping / 2 help][u8 downed slot] --
        // the downed-teammate ping / call feature. Native owner yields to ext.
        void EvtHelpCall(Ctx& c)   { net::helpcall::OnEvent(c.senderSlot, c.data, c.size); }

    } // namespace

    void RegisterOwnerEvents()
    {
        Register(static_cast<uint8_t>(NEVT_VOICE),        EvtVoice,       "voice");
        Register(static_cast<uint8_t>(NEVT_SCOPE_GLINT),  EvtScopeGlint,  "scopeglint");
        Register(static_cast<uint8_t>(NEVT_GLASS),        EvtGlass,       "glass");
        Register(static_cast<uint8_t>(NEVT_BACKPACK),     EvtBackpack,    "backpack");
        Register(static_cast<uint8_t>(NEVT_SKILLS),       EvtSkills,      "skills");
        Register(static_cast<uint8_t>(NEVT_BS),           EvtBodyShield,  "bodyshield");
        Register(static_cast<uint8_t>(NEVT_DEATHREACT),   EvtDeathReact,  "deathreact");
        Register(static_cast<uint8_t>(NEVT_HITREACT),     EvtHitReact,    "hitreact");
        Register(static_cast<uint8_t>(NEVT_KFWEAPON),     EvtKfWeapon,    "kfweapon");
        Register(static_cast<uint8_t>(NEVT_CLOOT),        EvtCloot,       "cloot");
        Register(static_cast<uint8_t>(NEVT_EXPBOW_BURST), EvtExpbowBurst, "expbow_burst");
        Register(static_cast<uint8_t>(NEVT_FLAME),        EvtFlame,       "flame");
        Register(static_cast<uint8_t>(NEVT_BLASTRES),     EvtBlastRes,    "blastres");
        Register(static_cast<uint8_t>(NEVT_DRAGON),       EvtDragon,      "dragon");
        Register(static_cast<uint8_t>(NEVT_FLASH),        EvtFlash,       "flash");
        Register(static_cast<uint8_t>(NEVT_HELPCALL),     EvtHelpCall,    "helpcall");
    }

} // namespace net::replication::events
