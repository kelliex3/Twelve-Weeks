#pragma once

// Pure core of the Dragon's Buckshot burn port (tools/ext/dragon2013.c).
// No engine / Windows headers: standalone C++17 testable from
// mod/tests/dragon2013_core_test.cpp.
//
// The owner opens the two sidecar files, parses t2r-dragon.txt and hands the
// numbers to ApplyConfigValues. Everything below is state and byte-level logic
// only: no file IO, no engine calls, no tick-count globals.

#include "engine/core/math.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace net::match::dragon2013::core {

    inline constexpr uint8_t kMsgDragon = 0xB7;
    inline constexpr const char* kAmmo = "ammo-dragon-fire";
    inline constexpr float kDmg = 10.0f;
    inline constexpr float kTick = 0.5f;
    inline constexpr float kDur = 2.0f;
    inline constexpr const char* kNoBurn = "t2r-no-dragon-burn.txt";
    inline constexpr const char* kConfig = "t2r-dragon.txt";
    inline constexpr std::size_t kHitPacketLen = 22;
    inline constexpr float kDamageLimit = 100000.0f;

    namespace detail {

        inline bool LittleEndian() noexcept
        {
            const uint16_t one = 1;
            return *reinterpret_cast<const uint8_t*>(&one) == 1;
        }

        inline uint32_t Swap32(uint32_t v) noexcept
        {
            return ::engine::math::ByteSwap32(v);
        }

        inline uint64_t Swap64(uint64_t v) noexcept
        {
            return ::engine::math::ByteSwap64(v);
        }

        // The ONE little-endian typed read / write: the field's own type is the
        // only argument (engine::math owns the byte swap).
        template <typename T>
        inline void StoreLe(uint8_t* out, T v) noexcept
        {
            if constexpr (sizeof(T) == 8) {
                if (!LittleEndian()) v = static_cast<T>(Swap64(static_cast<uint64_t>(v)));
            } else if constexpr (sizeof(T) == 4) {
                if (!LittleEndian()) v = static_cast<T>(Swap32(static_cast<uint32_t>(v)));
            }
            std::memcpy(out, &v, sizeof v);
        }

        template <typename T>
        inline T LoadLe(const uint8_t* in) noexcept
        {
            T v{};
            std::memcpy(&v, in, sizeof v);
            if constexpr (sizeof(T) == 8) {
                if (!LittleEndian()) v = static_cast<T>(Swap64(static_cast<uint64_t>(v)));
            } else if constexpr (sizeof(T) == 4) {
                if (!LittleEndian()) v = static_cast<T>(Swap32(static_cast<uint32_t>(v)));
            }
            return v;
        }

        // The fixed-width names stay as thin forwarders.
        inline void StoreLe32(uint8_t* out, uint32_t v) noexcept { StoreLe(out, v); }
        inline void StoreLe64(uint8_t* out, uint64_t v) noexcept { StoreLe(out, v); }
        inline uint32_t LoadLe32(const uint8_t* in) noexcept { return LoadLe<uint32_t>(in); }
        inline uint64_t LoadLe64(const uint8_t* in) noexcept { return LoadLe<uint64_t>(in); }

    }   // namespace detail

    // ---- config (owner parses the file; no fscanf in the core) ----------------------------
    inline bool ValidConfig(float dmg, float tick, float dur) noexcept
    {
        return dmg >= 0.0f && dmg < 200.0f
            && tick >= 0.1f && tick <= 5.0f
            && dur >= 0.0f && dur <= 20.0f;
    }

    struct Config {
        float dmg = kDmg;
        float tick = kTick;
        float dur = kDur;
    };

    inline bool ApplyConfigValues(float d, float t, float u, Config& cfg) noexcept
    {
        if (!ValidConfig(d, t, u))
            return false;
        cfg.dmg = d;
        cfg.tick = t;
        cfg.dur = u;
        return true;
    }

    inline bool DragonGun(uint64_t weapon, uint64_t dragonSid) noexcept
    {
        return weapon != 0 && weapon == dragonSid;
    }

    inline uint64_t TickMs(const Config& cfg) noexcept
    {
        return cfg.tick > 0.0f ? static_cast<uint64_t>(cfg.tick * 1000.0f) : 0;
    }

    inline uint64_t DurMs(const Config& cfg) noexcept
    {
        return cfg.dur > 0.0f ? static_cast<uint64_t>(cfg.dur * 1000.0f) : 0;
    }

    // ---- MSG_DRAGON wire: [u8 victim][u8 tenths] ------------------------------------------
    struct Wire {
        uint8_t victim = 0;
        uint8_t tenths = 0;
    };

    inline uint8_t SecsToTenths(float secs) noexcept
    {
        if (!(secs > 0.0f))
            return 0;
        const double t = std::round(static_cast<double>(secs) * 10.0);
        if (t <= 0.0)
            return 0;
        return static_cast<uint8_t>(t > 250.0 ? 250.0 : t);
    }

    inline float TenthsToSecs(uint8_t tenths) noexcept
    {
        return static_cast<float>(tenths) / 10.0f;
    }

    inline Wire MakeWire(uint8_t victim, float secs) noexcept
    {
        return Wire{ victim, SecsToTenths(secs) };
    }

    inline void EncodeWire(Wire& wire, uint8_t* out) noexcept
    {
        out[0] = wire.victim;
        out[1] = wire.tenths;
    }

    inline bool DecodeWire(const uint8_t* data, std::size_t len, Wire& out) noexcept
    {
        if (!data || len < 2 || data[0] > 7 || data[1] > 250)
            return false;
        out.victim = data[0];
        out.tenths = data[1];
        return true;
    }

    // ---- burn tick hit packet: [u64 weapon][u64 ammo][f32 damage][u8 0][u8 0] --------------
    // The wire struct itself (little-endian on the wire).
#pragma pack(push, 1)
    struct HitPacket {
        uint64_t weapon = 0;
        uint64_t ammo = 0;
        float    damage = 0.0f;
        uint8_t  pad[2] = {};
    };
#pragma pack(pop)
    static_assert(sizeof(HitPacket) == kHitPacketLen, "hit packet");

    inline void BuildHitPacket(uint64_t weapon, uint64_t ammo, float damage,
                               uint8_t out[kHitPacketLen]) noexcept
    {
        HitPacket p;
        p.weapon = detail::LittleEndian() ? weapon : detail::Swap64(weapon);
        p.ammo   = detail::LittleEndian() ? ammo : detail::Swap64(ammo);
        uint32_t bits = 0;
        std::memcpy(&bits, &damage, sizeof bits);
        bits = detail::LittleEndian() ? bits : detail::Swap32(bits);
        std::memcpy(&p.damage, &bits, sizeof bits);
        std::memcpy(out, &p, sizeof p);
    }

    inline bool DecodeHitPacket(const uint8_t* in, std::size_t len, HitPacket& out) noexcept
    {
        if (!in || len < kHitPacketLen)
            return false;
        HitPacket p;
        std::memcpy(&p, in, sizeof p);
        uint32_t bits = 0;
        std::memcpy(&bits, &p.damage, sizeof bits);
        bits = detail::LittleEndian() ? bits : detail::Swap32(bits);
        float damage = 0.0f;
        std::memcpy(&damage, &bits, sizeof damage);
        if (!::engine::math::IsFinite(damage) || damage < 0.0f || damage > kDamageLimit)
            return false;
        out.weapon = detail::LittleEndian() ? p.weapon : detail::Swap64(p.weapon);
        out.ammo   = detail::LittleEndian() ? p.ammo : detail::Swap64(p.ammo);
        out.damage = damage;
        return true;
    }

    inline bool DecodeHitPacket(const uint8_t* in, std::size_t len,
                                uint64_t& weapon, uint64_t& ammo, float& damage) noexcept
    {
        HitPacket p;
        if (!DecodeHitPacket(in, len, p))
            return false;
        weapon = p.weapon;
        ammo = p.ammo;
        damage = p.damage;
        return true;
    }

    inline bool DecodeHitPacket(const uint8_t* in, uint64_t& weapon,
                                uint64_t& ammo, float& damage) noexcept
    {
        return DecodeHitPacket(in, kHitPacketLen, weapon, ammo, damage);
    }

    // ---- shooter side: our burns on other slots ------------------------------------------
    struct Burn {
        uint64_t until_ms = 0;
        uint64_t next_ms = 0;
        uint64_t h = 0;
        int ticks = 0;
        float total = 0.0f;
    };

    // A shell hit ignites / refreshes; a refresh never stacks ticks or damage.
    // Returns true only for a fresh burn.
    inline bool Ignite(Burn& burn, uint64_t now, uint64_t handle, const Config& cfg) noexcept
    {
        if (!handle || !(cfg.dur > 0.0f) || !(cfg.dmg > 0.0f))
            return false;
        const bool fresh = burn.until_ms == 0;
        if (fresh) {
            burn = Burn{};
            burn.next_ms = now + TickMs(cfg);
        }
        burn.h = handle;
        burn.until_ms = now + DurMs(cfg);
        return fresh;
    }

    inline bool TickDue(Burn& burn, uint64_t now, const Config& cfg) noexcept
    {
        if (!burn.until_ms || !(cfg.tick > 0.0f)
            || now >= burn.until_ms || now < burn.next_ms)
            return false;
        burn.next_ms = now + TickMs(cfg);
        return true;
    }

    inline void Stop(Burn& burn) noexcept
    {
        burn = Burn{};
    }

    // Mirror of dragon_tick's stop list: leave / off, body changed or gone, dead,
    // grace, downed (the execution stays theirs), burnt out.
    inline bool ShouldStop(uint64_t now, const Burn& burn, bool inMatch, bool enabled,
                           uint64_t handle, bool handleGone, bool downed,
                           bool deadOrGrace) noexcept
    {
        if (!burn.until_ms)
            return false;
        if (!inMatch || !enabled)
            return true;
        if (!handle || handle != burn.h || handleGone || deadOrGrace || downed)
            return true;
        return now >= burn.until_ms;
    }

    // ---- observer side: what burns on our screen ------------------------------------------
    struct Visible {
        uint64_t until_ms = 0;
        uint64_t h = 0;
        bool lit = false;
    };

    inline bool Burning(const Visible& vis, uint64_t now) noexcept
    {
        return vis.until_ms != 0 && now < vis.until_ms;
    }

    inline void Hide(Visible& vis) noexcept
    {
        vis = Visible{};
    }

    // Same handle refreshes the timer; a new handle resets the previous fx state.
    inline void Show(Visible& vis, uint64_t now, uint64_t handle, float secs) noexcept
    {
        if (!handle || !(secs > 0.0f)) {
            Hide(vis);
            return;
        }
        const uint64_t until = now + static_cast<uint64_t>(secs * 1000.0f);
        if (vis.until_ms && vis.h == handle) {
            vis.until_ms = until;
            return;
        }
        Hide(vis);
        vis.h = handle;
        vis.until_ms = until;
    }

}   // namespace net::match::dragon2013::core
