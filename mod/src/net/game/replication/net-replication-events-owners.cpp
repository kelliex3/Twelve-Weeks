// net-replication-events-owners.cpp - the receive events that only forward to
// their native owner (a first domain of the net-replication registry split).

#include "engine/core/time/frame.hpp"
#include "net-replication-events.hpp"

#include "net/protocol/glass.hpp"
#include "kill-feed.hpp"
#include "net/ui/killfeed/kill-feed-icons.hpp"
#include "net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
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
#include "net/ui/hud/scopeglint.hpp"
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

        // ext MSG_PSTOW 0x6A: the sender's loadout guns (kept per slot, latest sequence).
        PstowMsg g_pstow[kMaxNetPlayers] = {};
        uint8_t  g_pstowSeq[kMaxNetPlayers] = {};

        void EvtPstow(Ctx& c)
        {
            if (c.size < sizeof(PstowMsg)) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            PstowMsg m{};
            std::memcpy(&m, c.data, sizeof m);
            if (g_pstowSeq[c.senderSlot] && static_cast<int8_t>(m.seq - g_pstowSeq[c.senderSlot]) <= 0)
                return;                     // an older copy
            g_pstowSeq[c.senderSlot] = m.seq;
            g_pstow[c.senderSlot] = m;
        }

        // ext MSG_UPGSYNC 0x96: the sender's weapon upgrades (on change, every
        // 3 s and on a resync), kept per slot.
        inline constexpr int kUpgMax = 8;
        struct UpgSlot { uint8_t n = 0; UpgRow row[kUpgMax] = {}; uint64_t ms = 0; };
        UpgSlot g_upg[kMaxNetPlayers] = {};

        void EvtUpgSync(Ctx& c)
        {
            if (c.size < sizeof(UpgSyncHeader)) return;
            if (c.senderSlot < 0 || c.senderSlot >= kMaxNetPlayers) return;
            UpgSyncHeader h{};
            std::memcpy(&h, c.data, sizeof h);
            if (h.ver != 1) return;
            const int avail = (static_cast<int>(c.size) - 2) / static_cast<int>(sizeof(UpgRow));
            int n = h.n < avail ? h.n : avail;
            if (n > kUpgMax) n = kUpgMax;
            UpgSlot& s = g_upg[c.senderSlot];
            s.n = static_cast<uint8_t>(n);
            for (int i = 0; i < n; ++i) {
                std::memcpy(&s.row[i], c.data + 2 + i * sizeof(UpgRow), sizeof(UpgRow));
                if (s.row[i].level < 1 || s.row[i].level > 2) s.row[i].level = 1;
            }
            s.ms = ::engine::frame::Ms();
        }

    void RegisterOwnerEvents()
    {
        Register(static_cast<uint8_t>(NEVT_UPGSYNC), EvtUpgSync, "upg_sync");
        Register(static_cast<uint8_t>(NEVT_PSTOW), EvtPstow, "pstow");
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
