// Armour (helmet / vest) and its hit sync - ported from tools/ext/t2r-ext.c's
// armour section. See armor.hpp.

#include "armor.hpp"

#include "log.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/render/vfx.hpp"
#include "engine/script/ui/widget.hpp"
#include "net/protocol/features/hit-rel.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/presentation/bloodbuild-core.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "net/ui/notice/notify.hpp"
#include "sid/sid.hpp"

#include <cstring>

namespace gameplay::armor {

    namespace {

        inline constexpr int kArmorHitMs = 500;   // ARMOR_HIT_MS

        // MSG_ARMOR_HIT: [u8 victim][u8 piece][u8 broke][f32 absorbed][f32 left]
#pragma pack(push, 1)
        struct ArmorHitWire {
            uint8_t victim, piece, broke;
            float   absorbed, left;
        };
        // MSG_ARMOR: [f32 total][f32 helmet][f32 vest]
        struct ArmorWire { float total, helmet, vest; };
#pragma pack(pop)
        static_assert(sizeof(ArmorHitWire) == 11, "ARMOR_HIT wire");
        static_assert(sizeof(ArmorWire) == 12, "ARMOR wire");

        // One peer's armour, the ext's parallel g_peer_helm / g_peer_vest /
        // g_visor_broken gathered into one record.
        struct PeerArmor {
            float helm = 0.0f;
            float vest = 0.0f;
            int   visorBroken = 0;
        };
        struct State {
            float helm = 0.0f, vest = 0.0f;          // our pieces (ext g_helm / g_vest)
            PeerArmor peer[kMaxPeers];
            uint64_t lastWeapon = 0;                 // ext g_armor_hit_weapon
            uint64_t hitMs = 0;                     // ext g_armor_hit_ms
        } g;

        uint64_t Ms()
        {
            const double m = engine::frame::Ms();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        bool IsArrow(uint64_t w)
        {
            namespace bb = net::match::bloodbuild::core;
            const uint64_t b = bb::BaseWeapon(w);
            return b && (b == SID("bow-ellie") || b == SID("crossbow") || b == SID("bow-abby"));
        }

    } // namespace

    void Reset()
    {
        g = State{};
    }

    void SetLocal(float helm, float vest)
    {
        g.helm = helm > 0.01f ? helm : 0.0f;
        g.vest = vest > 0.01f ? vest : 0.0f;
    }
    float LocalHelm() { return g.helm; }
    float LocalVest() { return g.vest; }
    float PeerHelm(int slot) { return slot >= 0 && slot < kMaxPeers ? g.peer[slot].helm : 0.0f; }
    float PeerVest(int slot) { return slot >= 0 && slot < kMaxPeers ? g.peer[slot].vest : 0.0f; }

    float AbsorbPeer(uint32_t slot, int head, int leg, float dmg, uint64_t weapon)
    {
        // ext armor_absorb_peer: the armour on the victim soaks part of the blow.
        if (slot >= static_cast<uint32_t>(kMaxPeers) || !(dmg > 0.0f) || dmg >= 1000.0f) return dmg;
        if (leg && !head) return dmg;                              // legs bypass the armour (2013)
        if (NetPlayers::SlotIsFriendly(static_cast<int>(slot))) return dmg;
        g.lastWeapon = weapon;
        float* pc = head ? &g.peer[slot].helm : &g.peer[slot].vest;
        if (*pc <= 0.01f) return dmg;
        const bool arrowHead = head && IsArrow(weapon);
        if (arrowHead && g.peer[slot].visorBroken) {
            TO1_LOG("helmet bow: slot %u's face shield is already broken - arrow goes straight through (%.1f damage, helmet keeps %.1f points)", slot, static_cast<double>(dmg), static_cast<double>(*pc));
            return dmg;
        }
        float soak = dmg * kShare;
        if (soak > *pc) soak = *pc;
        // an arrow on a whole shield costs the helmet at most a tenth of its points
        if (arrowHead && soak > kHelmetPoints * 0.1f) soak = kHelmetPoints * 0.1f;
        float drain = soak;
        if (arrowHead) TO1_LOG("helmet bow: arrow on slot %u's whole face shield - the shield breaks, the helmet absorbs %.1f of %.1f", slot, static_cast<double>(soak), static_cast<double>(dmg));
        else if (IsArrow(weapon)) { const float hv = head ? *pc : kVestPoints * 0.5f; if (hv > drain) drain = hv; }
        *pc -= drain;
        if (*pc < 0.01f) *pc = 0.0f;
        const int piece = head ? kPieceHelmet : kPieceVest;
        const bool broke = *pc <= 0.0f;
        TO1_LOG("armour: slot %u %s absorbed %.1f of %.1f (%.1f left)%s", slot, head ? "helmet" : "vest",
            static_cast<double>(soak), static_cast<double>(dmg), static_cast<double>(*pc), broke ? " - BROKE" : "");
        HudHit(piece);
        {
            ArmorHitWire m{};
            m.victim = static_cast<uint8_t>(slot);
            m.piece = static_cast<uint8_t>(piece);
            m.broke = static_cast<uint8_t>(broke);
            m.absorbed = drain;   // what the pool lost (the victim subtracts it)
            m.left = *pc;
            net::match::hitrel::SendArmor(reinterpret_cast<const uint8_t*>(&m), sizeof m);
        }
        FxOn(static_cast<int>(slot), piece, broke);
        if (arrowHead) { TO1_LOG("helmet bow: the face shield stopped the arrow - no damage through"); return 0.0f; }
        return dmg - soak;
    }

    void HitRecv(uint32_t from, const uint8_t* buf, uint64_t len)
    {
        // ext armor_hit_recv: everyone gets the shooter's ArmorHitWire.
        ArmorHitWire m{};
        if (!buf || len < sizeof m) return;
        std::memcpy(&m, buf, sizeof m);
        if (m.victim >= kMaxPeers || m.piece > 1) return;
        const uint32_t victim = m.victim;
        const int me = net::session::MySlot();
        if (from < static_cast<uint32_t>(kMaxPeers) && victim < static_cast<uint32_t>(kMaxPeers) && victim != from &&
            (static_cast<int>(victim) == me ? NetPlayers::SlotIsFriendly(static_cast<int>(from))
                                           : NetPlayers::SlotIsFriendly(static_cast<int>(from)) == NetPlayers::SlotIsFriendly(static_cast<int>(victim)))) {
            TO1_LOG("armour: hit on slot %u by its teammate slot %u ignored", victim, from);
            return;
        }
        const int piece = m.piece;
        const bool broke = m.broke != 0;
        float soak = m.absorbed, left = m.left;
        if (!(soak >= 0.0f && soak < 1000.0f)) soak = 0.0f;
        if (!(left >= 0.0f && left < 1000.0f)) left = 0.0f;
        {
            const float cap = piece ? kVestPoints : kHelmetPoints;
            if (soak > cap) soak = cap;
            if (left > cap) left = cap;
        }
        if (static_cast<int>(victim) != me) {
            float* pc = piece ? &g.peer[victim].vest : &g.peer[victim].helm;
            *pc = broke ? 0.0f : left;
            FxOn(static_cast<int>(victim), piece, broke);
            return;
        }
        const float was = piece ? g.vest : g.helm;
        const float now = broke ? 0.0f : was - soak;
        if (piece) SetLocal(g.helm, now);
        else SetLocal(now, g.vest);
        TO1_LOG("armour: slot %u hit our %s - absorbed %.1f, %.1f -> %.1f%s", from, piece ? "vest" : "helmet",
            static_cast<double>(soak), static_cast<double>(was), static_cast<double>(now),
            was > 0.0f && now <= 0.0f ? " - BROKE" : "");
        if (was <= 0.0f) return;
        HudHit(piece);
        if (now <= 0.0f) {
            if (piece) BrokeBanner();
            else TO1_LOG("armour: helmet broke (2013: no break sound)");
        }
        FxOn(static_cast<int>(me), piece, now <= 0.0f);
        Broadcast();
    }

    void ArmorRecv(uint32_t from, const uint8_t* buf, uint64_t len)
    {
        // ext MSG_ARMOR; old senders only the total.
        if (!buf || len < sizeof(float) || from >= static_cast<uint32_t>(kMaxPeers)) return;
        ArmorWire w{};
        std::memcpy(&w, buf, len < sizeof w ? sizeof(float) : sizeof w);
        float total = w.total, helm = w.helmet, vest = w.vest;
        if (!(helm >= 0.0f && helm < 1000.0f)) helm = 0.0f;
        if (!(vest >= 0.0f && vest < 1000.0f)) vest = 0.0f;
        if (len >= sizeof w && helm + vest > 0.01f) { g.peer[from].helm = helm; g.peer[from].vest = vest; }
        else { g.peer[from].helm = total > 0.0f ? total : 0.0f; g.peer[from].vest = 0.0f; }
    }

    void Tick()
    {
        // the armorHit icon shows for ARMOR_HIT_MS after a hit
        static int vis = -1;
        const bool want = g.hitMs && Ms() - g.hitMs < static_cast<uint64_t>(kArmorHitMs);
        if (vis >= 0 && want == (vis == 1)) return;
        uint64_t row = engine::widget::Page("armorHit.armorHitRow");
        if (!row) row = engine::widget::Hud("hudMenuStack.to1/currency-hud.armorHit.armorHitRow");
        if (!row) { vis = want ? 1 : 0; return; }   // an older widget pak: no icon
        engine::widget::Visible(row, want);
        vis = want ? 1 : 0;
    }

    // ---- native seams ----------------------------------------------------------------
    void HudHit(int piece) noexcept
    {
        g.hitMs = Ms();
        TO1_LOG("armour: hud hit %s", piece ? "vest" : "helmet");
    }
    void FxOn(int slot, int piece, bool broke) noexcept
    {
        const uint64_t body = slot == net::session::MySlot() ? SID("player")
            : (slot >= 0 && slot < kMaxPeers ? NetPlayers::BySlot(slot).npcSid : 0);
        if (!body) return;
        const char* joint = piece ? "spined" : "headb";
#ifdef TO1_ARMOR_FX
        // the private SP armour spark / shard effect ids (armor_fx.h - not in this repo)
        const uint64_t fx = SID(broke ? TO1_ARMOR_FX_BREAK : TO1_ARMOR_FX_HIT);
        engine::vfx::ArmorFxSpawn(fx, body, joint);
#else
        TO1_LOG("armour: fx slot %d %s%s at %s (sparks gated: define TO1_ARMOR_FX with the effect ids)", slot,
            piece ? "vest" : "helmet", broke ? " (broke)" : "", joint);
#endif
    }
    void BrokeBanner() noexcept
    {
        // the 2013 vest break banner; the private break wave stays a residual
        net::notify::Push(net::notify::NTF_WARN, "YOUR ARMOR BROKE", 3.0f);
        TO1_LOG("armour: broke (banner)");
    }
    void Broadcast() noexcept
    {
        // our full armour state to every peer
        const ArmorWire w{ g.helm + g.vest, g.helm, g.vest };
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_ARMOR),
            reinterpret_cast<const uint8_t*>(&w), sizeof w, 0xFF);
    }

} // namespace gameplay::armor
