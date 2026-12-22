// ported from tools/ext/immersion.c (NEAR MISS: MSG_SHOTRAY send/recv + ImmNmTick whizz).
// All rules live in near-miss-core.hpp; engine / audio / net seams stay here.

#include "engine/core/math.hpp"
#include "net/audio/world/near-miss.hpp"

#include "net/audio/world/near-miss-pcm.hpp"

#include "net/audio/hud/alertsting.hpp"

#include "boot.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/audio/pcm.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/vtable.hpp"
#include "engine/types/process.hpp"
#include "engine/types/process.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/render/camera/render-camera.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"

#include "net/base/net-common.hpp"
#include "net/game/session/player-status.hpp"
#include "net/match/flow/match.hpp"
#include "net/match/player/net-player.hpp"
#include "net/online/session/net-session.hpp"

#include <windows.h>

#include <cmath>
#include <cstdint>

namespace net::audio::near_miss {

    namespace {

        bool LegacyInside()
        {
            return engine::flag::Present("t2r-los-inside-ps38.txt", 120);
        }

        namespace core = net::audio::near_miss::core;
        namespace sink = net::audio::near_miss::pcm;

        core::State g;

        bool SenderOn() noexcept
        {
            return engine::flag::Absent("t2r-no-shotray.txt");
        }

        bool ReceiverOn() noexcept
        {
            return engine::flag::Absent("t2r-no-near-miss.txt");
        }

        // ext SfxSpatial's listener: final render camera first, then the reticle pair,
        // then our own body at eye height (never drop a sound just for lack of a camera).
        bool Listener(float cp[3], float cd[3]) noexcept
        {
            if (engine::render_camera::Get(cp, cd))
                return true;
            Vector3 p;
            if (engine::raycast::CameraPosition(p)) {
                cp[0] = p.x; cp[1] = p.y; cp[2] = p.z;
                cd[0] = cd[1] = cd[2] = 0.0f;
                const Vector3* d = CAMERA::GET_DIR_THROUGH_RETICLE();
                if (d && ::engine::math::IsFinite(d->x) && ::engine::math::IsFinite(d->z)) {
                    cd[0] = d->x; cd[1] = d->y; cd[2] = d->z;
                }
                return true;
            }
            float w[8] = {};
            if (!engine::object::LocalPlayerWorld(w)
                || !::engine::math::IsFinite(w[0] + w[1] + w[2]))
                return false;
            cp[0] = w[0]; cp[1] = w[1] + core::kLosEyeUpM; cp[2] = w[2];
            cd[0] = cd[1] = cd[2] = 0.0f;
            return true;
        }

        uint64_t KickRay(const float from[3], const float to[3]) noexcept
        {
            return engine::raycast::KickWorldRay(
                Vector3(from[0], from[1], from[2]),
                Vector3(to[0], to[1], to[2]),
                engine::raycast::kMaskStaticWorld, SID("player"));
        }

        float RayT(uint64_t job) noexcept { return engine::raycast::RayT(job); }

        // ---- ext's shot source: clip-decrement poll + raw aim helper -------------------

        constexpr uintptr_t kOffAimHelper = 0x3278;   // player -> PlayerAimController
        constexpr size_t    kPlayerBytes  = 0x5530;
        // the ammo natives' opaque identifier for the held ammo record
        using AmmoToken = uint64_t;
        // the held-weapon frame the ammo natives read (its only modelled fact is
        // the uses-ammo vtable slot; no field is read by offset)
        constexpr size_t    kWeaponFrameBytes = 0xB30;
        constexpr size_t    kAimBytes     = 0x40;
        constexpr uintptr_t kMinAimObj    = 0x10000;

        bool LogCapped(int& n, int cap) noexcept
        {
            return n < cap ? (++n, true) : false;
        }


        // ext base_weapon(): "<base>-supp" clones map back to their base, and Dragon's
        // Buckshot maps to the Double Barrel. SID() computes the same FNV-1a at compile time.

        constexpr StringId64 SidSupp(const char* base) noexcept
        {
            StringId64 h = kFnvOffset64;
            for (const char* p = base; *p; ++p)
                h = kFnvPrime64 * (h ^ static_cast<unsigned char>(*p));
            const char suffix[] = "-supp";
            for (const char* p = suffix; *p; ++p)
                h = kFnvPrime64 * (h ^ static_cast<unsigned char>(*p));
            return h;
        }

        struct ClonePair { StringId64 clone, base; };

        uint64_t BaseWeapon(uint64_t wid) noexcept
        {
            // The clone table is built from the same base names as ext CLONED_BASE[].
            static const ClonePair clones[] = {
                { SidSupp("rifle-vepr"),                 SID("rifle-vepr") },
                { SidSupp("rifle-remington-bolt"),       SID("rifle-remington-bolt") },
                { SidSupp("pistol-beretta"),              SID("pistol-beretta") },
                { SidSupp("pistol-glock"),                SID("pistol-glock") },
                { SidSupp("rifle-mpx5"),                  SID("rifle-mpx5") },
                { SidSupp("rifle-m14-semi"),              SID("rifle-m14-semi") },
                { SidSupp("pistol-cz75-enforcer"),        SID("pistol-cz75-enforcer") },
                { SidSupp("shotgun-tactical"),            SID("shotgun-tactical") },
                { SidSupp("rifle-burst"),                 SID("rifle-burst") },
                { SidSupp("rifle-frontier"),              SID("rifle-frontier") },
            };
            for (const ClonePair& c : clones)
                if (wid == c.clone) return c.base;
            if (wid == SID("shotgun-dragon"))
                return SID("shotgun-baserri-over-under");
            return wid;
        }

        bool BaseWeaponIsGun(uint64_t wid) noexcept
        {
            // ext base_weapon_is_gun()'s G[] verbatim; the five macro ids are the ext's
            // ASSAULT_ID / EXPBOW_ID / FLAME_ID / VINTAGE_ID / LAUNCHER_ID strings.
            static constexpr StringId64 kGuns[] = {
                SID("rifle-vepr"), SID("rifle-remington-bolt"), SID("rifle-mpx5"),
                SID("rifle-m14-semi"), SID("rifle-burst"), SID("shotgun-remington-pump"),
                SID("shotgun-baserri-over-under"), SID("shotgun-tactical"), SID("bow-ellie"),
                SID("crossbow"), SID("pistol-beretta"), SID("pistol-glock"),
                SID("pistol-revolver-taurus"), SID("pistol-cz75-enforcer"), SID("rifle-galil"),
                SID("pistol-xcaliber"), SID("pistol-el-diablo"), SID("shotgun-shorty"),
                SID("rifle-frontier"), SID("rifle-milsniper"), SID("pistol-snubby"),
                SID("rifle-assault-firefly-ellie-player"), SID("bow-explosive"),
                SID("flamethrower"), SID("rifle-vintage"), SID("t2r-launcher"),
            };
            const uint64_t b = BaseWeapon(wid);
            for (StringId64 g : kGuns)
                if (g == b) return true;
            return false;
        }

        // ext held_weapon()/player_weapon(): character vtable +0xD38, with the controller
        // fallback (Player::itemController -> exe+0xBDC1F0) the ext uses for the local player.
        uint8_t* HeldWeapon(uint8_t* chr) noexcept
        {
            using FnHeld = uint8_t* (*)(void*);
            const auto fn = engine::vtable::Function<FnHeld>(chr, engine::vtable_slots::character::kHeldWeapon);
            return fn ? fn(chr) : nullptr;
        }

        uint8_t* PlayerWeapon(uint8_t* player) noexcept
        {
            if (!player || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(player),
                    sizeof(engine::types::Player)))
                return nullptr;
            uint8_t* ctrl = reinterpret_cast<uint8_t*>(
                reinterpret_cast<engine::types::Player*>(player)->itemController);
            if (!ctrl || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(ctrl), 8))
                return nullptr;
            return engine::exe::Function<uint8_t* (*)(void*)>(engine::addresses::kNearMissWeaponCtrl)(ctrl);
        }

        // ext cant_gun_empty()'s raw ammo read (uses-ammo? vfunc +0xBF8, exe+0x1185160 /
        // +0x1185EC0 / +0x1185EA0). Returns -1 when the held gun cannot be read.
        void ReadClipRaw(uint8_t* player, int& clip, int& reserve) noexcept
        {
            clip = reserve = -1;
            uint8_t* w = HeldWeapon(player);
            if (!w) w = PlayerWeapon(player);
            if (!w) return;
            // the held-weapon frame (its vtable gates the ammo read)
            auto* fw = reinterpret_cast<engine::types::WeaponFrame*>(
                engine::exe::Function<uint8_t* (*)(void*)>(engine::addresses::kNearMissHeldFrame)(w));
            if (!fw || !engine::ptr::Readable(fw, sizeof *fw)) return;
            const auto usesAmmo = engine::vtable::Function<int (*)(void*)>(
                fw, engine::vtable_slots::character::kUsesAmmo);
            if (!usesAmmo || (usesAmmo(fw) & 0xff) <= 0) return;
            AmmoToken ammo = 0;
            engine::exe::Function<uint64_t* (*)(void*, uint64_t*)>(engine::addresses::kNearMissAmmoOf)(fw, &ammo);
            void* inv = engine::exe::Function<void* (*)(void*)>(engine::addresses::kNearMissInventory)(player);
            reserve = engine::exe::Function<int (*)(void*, uint64_t, void*)>(engine::addresses::kNearMissReserve)(fw, ammo, inv);
            clip = engine::exe::Function<int (*)(void*, uint64_t)>(engine::addresses::kNearMissClip)(fw, ammo);
        }

        int HeldClipRounds() noexcept
        {
            // ext VMA(0x180050390)() is the local player object (g_base + 0x50390).
            uint8_t* me = engine::exe::Function<uint8_t* (*)()>(engine::addresses::kPlayerProcess)();
            int clip = -1, reserve = -1;
            if (!me || !engine::ptr::Readable(reinterpret_cast<const engine::types::Player*>(me),
                    sizeof(engine::types::Player)))
                return -1;
            const auto* pl = reinterpret_cast<const engine::types::Player*>(me);
            if (!pl->itemController
                || !engine::ptr::Readable(pl->itemController, 0x30))
                return -1;
            ReadClipRaw(me, clip, reserve);
            (void)reserve;
            if (clip >= 0) return clip;

            // ext's DC fallbacks: first plausible 0..500 wins, same call order.
            constexpr uint64_t kInvalid = ~0ULL;
            const uint64_t wid = engine::backpack_prop::CurrentWeapon();
            const uint64_t r1 = (wid && wid != kInvalid)
                ? PLAYER::WEAPON_AMMO_IN_CLIP(wid) : kInvalid;
            const uint64_t r0 = (r1 == kInvalid || static_cast<uint32_t>(r1) > 500u)
                ? PLAYER::WEAPON_AMMO_IN_CLIP() : kInvalid;
            const uint64_t r2 = DC::Call<"get-weapon-ammo-in-clip">(wid);
            if (r1 != kInvalid && static_cast<uint32_t>(r1) <= 500u)
                clip = static_cast<int>(static_cast<uint32_t>(r1));
            else if (r0 != kInvalid && static_cast<uint32_t>(r0) <= 500u)
                clip = static_cast<int>(static_cast<uint32_t>(r0));
            else if (r2 != kInvalid && static_cast<uint32_t>(r2) <= 500u)
                clip = static_cast<int>(static_cast<uint32_t>(r2));
            return clip;
        }

        int      s_prevClip = -1;
        uint64_t s_prevWeapon = 0;
        uint64_t s_lastFire = 0;
        int      s_nBad = 0, s_nSent = 0;

        void SendShotray(uint64_t now, uint64_t weapon, int clip)
        {
            // Only used by the debug build's capped log; keep release builds warning-clean.
            (void)weapon;
            (void)clip;
            if (!core::SendReady(g, now)) return;

            // ext exe+0xDABEA0 / +0xC72440: the aim helper the bow arc uses. Sending stays
            // here; no raw hook ever calls SendEvent.
            uint8_t* pl = engine::exe::Function<uint8_t* (*)()>(engine::addresses::kNearMissAimHelper)();
            if (!pl || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(pl), kPlayerBytes))
                return;
            uint8_t* aimo = *reinterpret_cast<uint8_t**>(pl + kOffAimHelper);
            if (!aimo || (reinterpret_cast<uintptr_t>(aimo) & 7)
                || reinterpret_cast<uintptr_t>(aimo) < kMinAimObj
                || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(aimo), kAimBytes)
                || *reinterpret_cast<uint8_t**>(aimo) != pl) {
                if (LogCapped(s_nBad, 4))
                    TO1_LOG("[NEARMISS] shotray: no aim helper (player+0x3278) - line not sent\n");
                return;
            }
            alignas(16) float out[12] = {};
            engine::exe::Function<void (*)(void*, void*)>(engine::addresses::kNearMissAimSolve)(aimo, out);
            const Vector3 orgv{ out[4], out[5], out[6] };
            const Vector3 dirv{ out[8], out[9], out[10] };
            if (!core::AimRayValid(orgv, dirv)) {
                if (LogCapped(s_nBad, 4))
                    TO1_LOG("[NEARMISS] shotray: camera ray invalid - line not sent\n");
                return;
            }
            Vector3 d, o;
            const float inv = 1.0f / ::engine::math::Length(&dirv.x);
            d = dirv * inv;
            o = orgv;
            float w[8] = {};
            if (engine::object::LocalPlayerWorld(w)
                && ::engine::math::IsFinite(w[0] + w[1] + w[2])) {
                const Vector3 chest{ w[0], w[1] + core::kHeadUpM, w[2] };
                core::SlideOriginToChest(o, d, chest);
            }
            if (!core::ShotValid(o, d)) {
                if (LogCapped(s_nBad, 4))
                    TO1_LOG("[NEARMISS] shotray: slid origin invalid - line not sent\n");
                return;
            }

            ShotRayEvent evt{};
            evt.reserved = 0;
            evt.origin[0] = o.x; evt.origin[1] = o.y; evt.origin[2] = o.z;
            evt.dir[0] = core::QuantDir(d.x); evt.dir[1] = core::QuantDir(d.y); evt.dir[2] = core::QuantDir(d.z);
            evt.lenM = 0;          // unknown hit distance: the receiver uses 120 m
            net::session::SendEvent(NEVT_SHOTRAY, evt);
            core::NoteSent(g, now);
            if (LogCapped(s_nSent, 16))
                TO1_LOG("[NEARMISS] shotray: sent - weapon %llx clip %d, "
                        "origin (%.1f %.1f %.1f) dir (%.2f %.2f %.2f)\n",
                        static_cast<unsigned long long>(weapon), clip,
                        static_cast<double>(o.x), static_cast<double>(o.y),
                        static_cast<double>(o.z), static_cast<double>(d.x),
                        static_cast<double>(d.y), static_cast<double>(d.z));
        }

        void TickSender(uint64_t now, bool live)
        {
            if (!live || !SenderOn()) {
                s_prevClip = -1;
                return;
            }
            const uint64_t weapon = engine::backpack_prop::CurrentWeapon();
            if (!weapon || weapon == ~0ULL || !BaseWeaponIsGun(weapon)) {
                s_prevClip = -1;
                return;
            }
            const uint64_t fr = PLAYER::IS_FIRING();
            if (fr != ~0ULL && (fr & 0xff))
                s_lastFire = now;
            const int clip = HeldClipRounds();
            if (clip < 0) {
                s_prevClip = -1;
                return;
            }
            const bool shot = core::ClipDecrementShot(s_prevClip, weapon, s_prevWeapon,
                                                      clip, s_lastFire, now);
            s_prevClip = clip;
            s_prevWeapon = weapon;
            if (shot)
                SendShotray(now, weapon, clip);
        }

        void WarmLos(const float ourRoot[3], uint64_t t60, uint64_t frame)
        {
            const ::net::match::Match& m = ::net::match::Get();
            for (int s = 0; s < kMaxNetPlayers; ++s) {
                const NetPlayer& p = m.players[s];
                if (!p.active || !p.hasState || p.IsLocal()
                    || NetPlayers::SlotIsFriendly(s))
                    continue;
                const uint64_t handle = static_cast<uint64_t>(p.npcSid);
                if (!handle) continue;
                float tw[8] = {};
                if (!engine::object::EntityWorld(p.npcSid, tw)
                    || !::engine::math::IsFinite(tw[0] + tw[1] + tw[2]))
                    continue;                   // ext skips a missing locator
                const float target[3] = { tw[0], tw[1], tw[2] };
                const float dx = target[0] - ourRoot[0], dz = target[2] - ourRoot[2];
                if (engine::math::Len2(dx, dz) > core::kLosRange * core::kLosRange)
                    continue;
                core::LosGate(g, handle, t60, frame, ourRoot, target, KickRay, RayT, LegacyInside());
            }
        }

    } // namespace

    void OnLocalShot()
    {
        // Deprecated compatibility shim: ext does not use a shot hook. The true producer
        // is Tick()'s clip-decrement poll (TickSender), so this intentionally does nothing
        // until the caller in net-hooks.cpp is removed.
    }

    void OnShotRay(int slot, const ShotRayEvent& evt)
    {
        if (slot < 0 || slot >= kMaxNetPlayers)
            return;
        const float o[3] = { evt.origin[0], evt.origin[1], evt.origin[2] };
        const float d[3] = { core::DequantDir(evt.dir[0]),
                             core::DequantDir(evt.dir[1]),
                             core::DequantDir(evt.dir[2]) };
        if (!core::ShotValid(o, d))
            return;
        const float inv = 1.0f / ::engine::math::Length(d);
        const float unit[3] = { d[0] * inv, d[1] * inv, d[2] * inv };
        const float len = evt.lenM ? static_cast<float>(evt.lenM) : core::kMaxLen;
        core::StoreShot(g, static_cast<uint32_t>(slot), engine::frame::Ms(), o, unit, len);
    }

    void NoteHitFrom(int slot, uint64_t nowMs) noexcept
    {
        core::NoteHit(g, slot, nowMs);
    }

    void Tick()
    {
        const uint64_t now = engine::frame::Ms();
        const bool live = net::player_status::MatchLive();
        TickSender(now, live);                     // ext imm_sray_send_tick; independent of ReceiverOn

        if (!live || !ReceiverOn()) {
            core::DropPending(g, core::RingEnd(g));
            return;
        }
        const uint64_t t60 = engine::frame::T60();
        const uint64_t frame = engine::frame::Count();
        const uint32_t end = core::RingEnd(g);

        // Whizzes that waited out the hit check. A hit from that slot within 250 ms of the
        // line means that shot connected, so no whizz. The alert sting fires regardless of
        // whether the private PCM wave was available (ext behaviour).
        for (int i = 0; i < g.nPending;) {
            const core::Pending& p = g.pending[i];
            if (now < p.due) {
                ++i;
                continue;
            }
            if (core::ReadyToWhizz(g, now, p.slot, p.shot)) {
                float gain = 0.0f, pan = 0.0f, gl = 0.0f, gr = 0.0f;
                int wave = -1;
                bool played = false;
                if constexpr (sink::kHave) {
                    gain = core::WhizzGain(p.lat, p.along);
                    Vector3 lp, ld;
                    if (Listener(&lp.x, &ld.x))
                        pan = core::PanOf(p.cp, lp, ld);
                    else
                        pan = (core::NextRand(g.rng, now) & 1u) ? 0.7f : -0.7f;
                    wave = core::PickWave(g.rng, now, sink::kCount);
                    core::PanLr(gain, pan, gl, gr);
                    engine::pcm::Voice v;
                    played = sink::Play(wave, gl, gr, v);
                }
                core::NoteWhizz(g, now, played);
                net::audio::alertsting::Combat("near miss out of the quiet");
                TO1_LOG("[NEARMISS] slot %d, passed %.2f m at %.1f m, pan %+.2f gain %.2f "
                        "wave %d -> %s\n", p.slot, static_cast<double>(p.lat),
                        static_cast<double>(p.along), static_cast<double>(pan),
                        static_cast<double>(gain), wave,
                        !sink::kHave ? "data not built (TO1_BULLET_BY_PCM off)"
                                     : played ? "playing" : "mixer full");
            } else {
                TO1_LOG("[NEARMISS] slot %d dropped - hit within 250 ms or whizz cooldown\n",
                        g.pending[i].slot);
            }
            g.pending[i] = g.pending[--g.nPending];
        }

        float w[8] = {};
        const bool mpOk = engine::object::LocalPlayerWorld(w)
                       && ::engine::math::IsFinite(w[0] + w[1] + w[2]);
        if (!mpOk) {
            core::AdvanceSeen(g, end);
            return;
        }
        const Vector3 ourRoot{ w[0], w[1], w[2] };
        const Vector3 head{ w[0], w[1] + core::kHeadUpM, w[2] };

        if (core::WarmReady(g, now)) {
            WarmLos(&ourRoot.x, t60, frame);    // ext warms the nearby verdicts every 300 ms
            core::NoteWarmed(g, now);
        }

        // New replicated shot lines. Iterate the ring by sequence, tolerating wraps / gaps.
        core::RewindSeen(g, end);
        const ::net::match::Match& m = ::net::match::Get();
        const NetPlayer* local = NetPlayers::Local();
        const int localSlot = local ? local->netSlot : -1;
        for (uint32_t q = g.seen + 1; q - 1 != end; ++q) {
            if (!core::RingLive(g, q))
                continue;
            const core::ShotRecord& r = core::At(g, q);
            const uint32_t slot = r.slot;
            if (slot >= static_cast<uint32_t>(kMaxNetPlayers)
                || static_cast<int>(slot) == localSlot)
                continue;
            const NetPlayer& p = m.players[slot];
            if (!p.active || p.IsLocal() || NetPlayers::SlotIsFriendly(static_cast<int>(slot)))
                continue;
            if (!core::QueueReady(g, now, r, true))
                continue;
            const Vector3 o{ r.o[0], r.o[1], r.o[2] };
            const Vector3 d{ r.d[0], r.d[1], r.d[2] };
            const core::ClosestApproach a = core::ClosestPointOnSegment(o, d, r.len, head);
            if (!core::ShotIsNear(a, core::kMinAlong, core::kMaxLat))
                continue;
            // LOS is cached by the puppet handle (ext peer+0x60), not by the net slot.
            const uint64_t handle = static_cast<uint64_t>(p.npcSid);
            if (handle) {
                float tw[8] = {};
                if (engine::object::EntityWorld(p.npcSid, tw)
                    && ::engine::math::IsFinite(tw[0] + tw[1] + tw[2])) {
                    const Vector3 target{ tw[0], tw[1], tw[2] };
                    if (!core::LosGate(g, handle, t60, frame, &ourRoot.x, &target.x, KickRay, RayT, LegacyInside()))
                        continue;               // a wall between shooter and us
                }
            }                   // ext skips the LOS veto when the shooter has no live locator
            core::Queue(g, r, a, now);
        }
        core::AdvanceSeen(g, end);
    }

    void Reset()
    {
        core::Reset(g);
    }

} // namespace net::audio::near_miss
