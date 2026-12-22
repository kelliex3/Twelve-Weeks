// Armour (helmet / vest) and its hit sync - ported from tools/ext/t2r-ext.c's
// armour section. See armor.hpp.

#include "armor.hpp"

#include "log.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/character/armor-rig.hpp"
#include "net/match/weapons/sidearm-points.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/render/vfx.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/config/flag.hpp"
#include "net/match/presentation/mp-snow-core.hpp"
#include "net/online/net-config.hpp"
#include "engine/script/ui/widget.hpp"
#include "net/protocol/features/hit-rel.hpp"
#include "net/match/flow/match-liveness.hpp"
#include "net/match/flow/match.hpp"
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

    namespace {

        // The coat switch: both set-mesh-visible workers must be the pinned ones.
        bool ArmorCoatOn()
        {
            static const bool ok = [] {
                const uintptr_t base = engine::exe::GameModule();
                return base
                    && engine::scan::Pinned(Patterns::DrawControlHideMesh,
                           base + engine::addresses::kDrawControlHideMesh)
                    && engine::scan::Pinned(Patterns::DrawControlShowMesh,
                           base + engine::addresses::kDrawControlShowMesh);
            }();
            return ok;
        }

        // Per body: the two coat props' process ids and what we hid.
        struct CoatState {
            uint32_t id[2]{};
            uint8_t  hid[2]{};
            int8_t   shown = -1;
            uint8_t  warned = 0;
        };
        CoatState g_coat[engine::armor_rig::kBodies];

        // ext ArmorCoatApply: the torso is a separate coat process; show the one
        // that matches the vest mask and hide the other (never a frame without a
        // coat: show first, then hide).
        void CoatApply(int idx, StringId64 who, int look, int want)
        {
            namespace rig = engine::armor_rig;
            if (idx < 0 || idx >= rig::kBodies || !who || look < 0 || look >= rig::kRigN)
                return;
            const char* orig = rig::CoatName(look);
            if (!orig) return;
            CoatState& c = g_coat[idx];
            const bool on = ArmorCoatOn();
            if (!on && !c.hid[0] && !c.hid[1]) return;
            const int disp = rig::CoatSetDisp(static_cast<uintptr_t>(who));
            if (disp < 0) return;
            char cp[64];
            if (!rig::CoatCopyName(orig, cp, sizeof cp)) return;
            const char* nm[2] = { orig, cp };
            rig::CoatProp p[2]{};
            int f[2]{};
            for (int k = 0; k < 2; ++k) {
                f[k] = rig::CoatFind(static_cast<uintptr_t>(who), disp, nm[k], &p[k]);
                if (f[k] == 1 && p[k].id != c.id[k]) {
                    c.id[k] = p[k].id;
                    c.hid[k] = 0;
                    c.shown = -1;
                }
            }
            if (!on) {                      // switched off: show what we hid
                for (int k = 0; k < 2; ++k)
                    if (c.hid[k] && f[k] == 1) rig::CoatMeshSet(p[k], true);
                c.hid[0] = c.hid[1] = 0;
                c.shown = -1;
                return;
            }
            if (f[0] != 1 || f[1] != 1) {
                const uint8_t w = static_cast<uint8_t>((f[0] + 1) * 3 + f[1] + 2);
                if (c.warned != w) {
                    c.warned = w;
                    TO1_LOG("armour coat: %s%d look %s: original %s %s, copy %s %s",
                        idx == rig::kUs ? "own" : "slot ", idx == rig::kUs ? 0 : idx,
                        rig::Base(look), orig, f[0] == 1 ? "present" : f[0] < 0
                            ? "listed but no live process yet" : "NOT in the prop set",
                        cp, f[1] == 1 ? "present" : f[1] < 0
                            ? "listed but no live process yet"
                            : "NOT in the prop set (build without the coat copies?)");
                }
                return;
            }
            c.warned = 0;
            const int copy = (want & 2) ? 1 : 0, sh = copy, hd = !copy;
            int nv = 0;
            int mm = rig::CoatMeshState(p[sh].dc, p[sh].sid, &nv);
            if (!mm) mm = rig::CoatMeshState(p[sh].dc, 0, &nv);
            if (nv < mm) rig::CoatMeshSet(p[sh], true);
            c.hid[sh] = 0;
            nv = 0;
            mm = rig::CoatMeshState(p[hd].dc, p[hd].sid, &nv);
            if (!mm) mm = rig::CoatMeshState(p[hd].dc, 0, &nv);
            if (nv > 0) rig::CoatMeshSet(p[hd], false);
            c.hid[hd] = 1;
            c.shown = static_cast<int8_t>(copy);
        }

    } // namespace

    // ext PistHolsterPart: the look's own holster part. The second-sidearm
    // holster table is empty in this build, so that branch has nothing to show.
    void HolsterApply(StringId64 who, int look, bool second)
    {
        if (look < 0 || look >= engine::armor_rig::kRigN) return;
        uint8_t* dc = engine::object::DrawControl(who);
        if (!dc) return;
        // The ext installs its attach-point resolver, so g_pist_on is 1 there;
        // mode 2 is the t2r-pistol-point.txt opt-in, the scar holster has its
        // own opt-out.
        const bool resolverOn = true;
        const bool mode2 = engine::flag::Present("t2r-pistol-point.txt", 120);
        const bool scarOff = engine::flag::Present("t2r-no-scar-holster.txt", 120);
        const int role = engine::armor_rig::PistolRole(look);
        if (role == 0) return;   // own thigh holster: left to the engine
        if (role == 1) {        // Seraphite back holster
            if (!resolverOn || scarOff)
                engine::object::HideMesh(dc,
                    SID(look >= 12 ? "scar-t2r-bholster-f01" : "scar-t2r-bholster-m01"));
            return;
        }
        engine::object::SetMeshVisible(dc,          // the added thigh holster
            SID(look >= 12 ? "militia-female-d-holster" : "militia-male-d-holster"),
            !resolverOn || !mode2);
        // The second sidearm's own holster part (second_holster.h), shown only
        // while that sidearm is owned.
        if (const uint64_t part = engine::armor_rig::SecondHolsterPart(look); part)
            engine::object::SetMeshVisible(dc, part, second);
    }

    // The skinned-armour driver: mask = bit 0 helmet, bit 1 vest.
    void VisualTick()
    {
        namespace rig = engine::armor_rig;
        if (!rig::On()) return;

        int mask[rig::kBodies]{};
        mask[rig::kUs] = (g.helm > 0.0f ? 1 : 0) | (g.vest > 0.0f ? 2 : 0);
        for (int s = 0; s < rig::kSlots; ++s)
            mask[s] = (g.peer[s].helm > 0.0f ? 1 : 0) | (g.peer[s].vest > 0.0f ? 2 : 0);

        static int  lastMask[rig::kBodies]{};
        static bool wasLive = false;
        bool changed = false;
        for (int i = 0; i < rig::kBodies; ++i)
            if (mask[i] != lastMask[i]) changed = true;
        std::memcpy(lastMask, mask, sizeof lastMask);

        const bool live = net::match::liveness::Live();
        if (!live) {
            if (wasLive) rig::Reset();   // objects die with the level
            wasLive = false;
            return;
        }
        wasLive = true;
        if (!changed && engine::frame::Count() % 10) return;

        const auto pass = [&](int idx, StringId64 who) {
            const uint64_t lookSid = engine::object::Look(who);
            const int look = rig::TwinIdx(lookSid);
            const int prow = rig::PistolRow(lookSid);   // the twin or the base / winter look
            if (prow >= 0) {
                HolsterApply(who, prow, rig::PistolSecond(idx));
                rig::PistolNote(idx, who, prow);
                net::match::weapons::sidearm_points::PatchTable(
                    idx, rig::PistolAttachOf(idx), prow);
            }
            const bool skinned = look >= 0 && !rig::Failed(idx, who);
            if (skinned) {
                CoatApply(idx, who, look, mask[idx]);   // the coat switches with the vest mask
                rig::Apply(idx, who, who, mask[idx], look);
            }
            // The rigid pair is the fallback (no twin / rig failed); a live
            // skinned body strips it.
            rig::RigidMask(idx, who, idx == rig::kUs, skinned ? 0 : mask[idx]);
        };
        pass(rig::kUs, SID("player"));
        for (int s = 0; s < rig::kSlots; ++s) {
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (!p.spawned || !p.npcSid || p.EngineOwned()) continue;
            pass(s, p.npcSid);
        }
    }

    // Winter Seraphites: both hood parts already exist on every scar- look; the
    // up one is hidden at spawn. The helmet clash stays hidden while it shows.
    void HoodTick()
    {
        namespace rig = engine::armor_rig;
        if (engine::frame::Count() % 10) return;

        const auto clearAll = [] {
            for (int i = 0; i < rig::kBodies; ++i) rig::SetHoodUp(i, false);
        };
        const auto& m = net::match::Get();
        const bool winter = m.MapIndex() >= 0
            && net::match::mp_snow::core::WinterMap(net::config::Map(m.MapIndex()).name);
        if (engine::flag::Present("t2r-no-winter-looks.txt", 120)
            || !net::match::liveness::Live() || !rig::FactionLooksOn() || !winter) {
            clearAll();
            return;
        }

        const auto hood = [](int idx, StringId64 who, const char* look, bool helm) {
            if (!look || std::strncmp(look, "scar-", 5) != 0) {
                rig::SetHoodUp(idx, false);
                return;
            }
            rig::SetHoodUp(idx, true);   // before the hide: a rig pass between must see it
            const char* fem = std::strncmp(look, "scar-female", 11) == 0
                ? "scar-female" : "scar-male";
            char up[40], down[40];
            std::snprintf(up, sizeof up, "%s-hoodup", fem);
            std::snprintf(down, sizeof down, "%s-hooddown", fem);
            uint8_t* dc = engine::object::DrawControl(who);
            if (!dc) return;
            engine::object::HideMesh(dc, SID(down));
            if (helm) engine::object::HideMesh(dc, SID(up));
            else      engine::object::ShowMesh(dc, SID(up));
        };

        const NetPlayer* me = NetPlayers::Local();
        hood(rig::kUs, SID("player"), me ? me->look : nullptr, g.helm > 0.0f);
        for (int s = 0; s < rig::kSlots; ++s) {
            const NetPlayer& p = NetPlayers::BySlot(s);
            if (!p.spawned || !p.npcSid) {
                rig::SetHoodUp(s, false);
                continue;
            }
            hood(s, p.npcSid, p.look, g.peer[s].helm > 0.0f);
        }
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
