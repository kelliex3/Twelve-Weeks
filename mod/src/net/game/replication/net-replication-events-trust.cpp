// net-replication-events-trust.cpp - the peertrust-only handlers: ext message
// kinds the mod has no native owner for. Each enforces its peertrust kind
// (wire/shape/distance/rate) then drops, mirroring the ext's receive-side trust
// model. Part of the net-replication registry split.

#include "net-replication-events.hpp"

#include "net-protocol.hpp"
#include "net/game/session/peertrust.hpp"
#include "net/match/player/net-player.hpp"

#include "engine/core/weapon-def.hpp"
#include "engine/script/script.hpp"

#include <cstdint>
#include <cstring>

namespace net::replication::events {

    namespace {

        // ---- wire (ext payloads) -------------------------------------------------------
#pragma pack(push, 1)
        struct MsgFinPos {              // 0x46: [f32 pos3][f32 quat4]
            float pos[3];
            float rot[4];
        };
        struct MsgPstowHeader {         // 0x6A: [u8 n] then n u64 def ids
            uint8_t n;
        };
        struct MsgPstowIds {
            uint64_t sid[16];           // the ext caps a loadout list
        };
        struct MsgGoreSync {            // 0x74: [u8 headshot][u64 weapon]
            uint8_t  headshot;
            uint64_t weapon;
        };
        struct MsgIntroGuard {          // 0x8D: [u8 on]
            uint8_t on;
        };
#pragma pack(pop)

        static_assert(sizeof(MsgFinPos) == 28, "MsgFinPos layout");
        static_assert(sizeof(MsgPstowHeader) == 1, "MsgPstowHeader layout");
        static_assert(sizeof(MsgGoreSync) == 9, "MsgGoreSync layout");
        static_assert(sizeof(MsgIntroGuard) == 1, "MsgIntroGuard layout");

        void EvtFinPos(Ctx& c)
        {
            MsgFinPos m{};
            if (c.size < sizeof m) { net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow); return; }
            std::memcpy(&m, c.data, sizeof m);

            if (!net::peertrust::core::V3Ok(m.pos, 1e5f) || !net::peertrust::core::QuatOk(m.rot)) {
                net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow);
                return;
            }
            // finpos_near (LOG): must be within reach of the local player.
            int have = 0; float dx = 0, dy = 0, dz = 0;
            const uintptr_t loc = LOCATOR::GET_LOCATOR(SID("player"));
            if (loc) {
                const Vector3 mep = LOCATOR::GET_LOCATOR_POSITION(loc);
                dx = m.pos[0] - mep.x; dy = m.pos[1] - mep.y; dz = m.pos[2] - mep.z; have = 1;
            }
            if (!net::peertrust::core::Within(have, dx, dy, dz, 12.0f, 6.0f)) {
                if (net::peertrust::Deny(net::peertrust::core::kFinposNear, c.senderSlot, c.ptNow)) return;
            }
            // no native finpos owner; dropped after the trust check
        }

        void EvtPstow(Ctx& c)
        {
            MsgPstowHeader h{};
            if (c.size < sizeof h) { net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow); return; }
            std::memcpy(&h, c.data, sizeof h);
            if (h.n > 16
                || c.size < sizeof h + static_cast<size_t>(h.n) * sizeof(uint64_t)) {
                net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow);
                return;
            }
            MsgPstowIds ids{};
            std::memcpy(&ids, c.data + sizeof h, static_cast<size_t>(h.n) * sizeof(uint64_t));
            // pstow_def (DROP default): ext resolves the weapon def and rejects when
            // null/unreadable (0x160 bytes). Matches PtDeny(PTK_pstow_def).
            for (uint8_t i = 0; i < h.n; ++i) {
                const uint64_t sid = ids.sid[i];
                if (sid == 0) continue;   // empty slot (ext skips)
                if (!::engine::weapon_def::Exists(sid)) {
                    // bad/missing def: Deny() authoritative (DROP => reject; LOG => accept)
                    if (net::peertrust::Deny(net::peertrust::core::kPstowDef, c.senderSlot, c.ptNow)) return;
                }
            }
        }

        void EvtGoreSync(Ctx& c)
        {
            MsgGoreSync m{};
            if (c.size < sizeof m) { net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow); return; }
            std::memcpy(&m, c.data, sizeof m);
            // gore_enemy (LOG default): a gore-sync from a friendly sender is suspicious.
            // Deny() is authoritative: DROP => reject; LOG => log and accept (no native
            // owner to apply, so accept falls through to drop); OFF/master-off => accept.
            if (NetPlayers::SlotIsFriendly(static_cast<int>(c.senderSlot))) {
                if (net::peertrust::Deny(net::peertrust::core::kGoreEnemy, c.senderSlot, c.ptNow)) return;
            }
            // no native gore_sync owner in mod
        }

        void EvtIntroGuard(Ctx& c)
        {
            MsgIntroGuard m{};
            if (c.size < sizeof m) { net::peertrust::Deny(net::peertrust::core::kWire, c.senderSlot, c.ptNow); return; }
            std::memcpy(&m, c.data, sizeof m);
            // intro_budget (LOG): cap guard announcements per sender per 60s window (ext: 4 / 60s).
            static uint32_t s_n[net::peertrust::core::kSlots]{};
            static uint64_t s_win[net::peertrust::core::kSlots]{};
            if (c.senderSlot < net::peertrust::core::kSlots) {
                uint64_t& win = s_win[c.senderSlot]; uint32_t& n = s_n[c.senderSlot];
                if (c.ptNow < win || c.ptNow - win >= 60000) { win = c.ptNow; n = 0; }
                n++;
                if (n > 4) { net::peertrust::Deny(net::peertrust::core::kIntroBudget, c.senderSlot, c.ptNow); return; }
            }
        }

    } // namespace

    void RegisterPeerTrustEvents()
    {
        Register(0x46, EvtFinPos,    "finpos");
        Register(0x6A, EvtPstow,     "pstow");
        Register(0x74, EvtGoreSync,  "gore_sync");
        Register(0x8D, EvtIntroGuard,"intro_guard");
    }

} // namespace net::replication::events
