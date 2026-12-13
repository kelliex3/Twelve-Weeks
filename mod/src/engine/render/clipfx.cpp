// Native owner of tools/ext/clipfx.c: fire path, sidearm foley and the
// safetyhook FireEffect watch. Pure decisions live in clipfx-core.hpp.

#include "engine/render/clipfx.hpp"
#include "net/match/match.hpp"
#include "clipfx-hooks.hpp"
#include "clipfx-sidearm.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "engine/types/character.hpp"
#include "engine/types/process.hpp"
#include "engine/types/prop.hpp"
#include "engine/types/vtables.hpp"
#include "engine/core/vtable.hpp"
#include "loader/boot.hpp"
#include "net/audio/voipspike.hpp"
#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)

#include <windows.h>

#include <atomic>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <safetyhook.hpp>

namespace engine::clipfx {

    namespace {

        namespace core = engine::clipfx::core;

        using types::CharacterView;
        using types::GearConfig;
        using types::GearSet;
        using types::SfxParams;

        constexpr uintptr_t kFireRva = addresses::kClipfxFireEffect;    // EffectControl::FireEffect
        constexpr uintptr_t kSlotRva = addresses::kClipfxEffectControlVt;   // game EffectControl vtable +0x48
        constexpr uintptr_t kCtorRva = addresses::kClipfxEffectAnimInfoCtor;   // EffectAnimInfo ctor
        constexpr uintptr_t kDfltRva = addresses::kClipfxHandleEventDefault;   // HandleEvent default case
        constexpr uintptr_t kBaseRva = addresses::kClipfxBaseEffectInfo;   // Character base effect-info builder

        // ---- the engine objects this owner reads -----------------------------------
        // Modelled prefixes: sizeof is what we read, every field pinned by offsetof.

        // The effect-info block Fire builds and FireEffect consumes.
        struct EffectAnimInfo {
            std::uint64_t joint;          // +0x000
            std::uint8_t  reserved008[0x30 - 0x08];
            std::uint64_t type;           // +0x030
            std::uint8_t  reserved038[0x58 - 0x38];
            std::uint8_t* ownerHandle;     // +0x058
            std::uint8_t  reserved060[0x388 - 0x60];
            const Entry*  entry;          // +0x388
        };
        static_assert(offsetof(EffectAnimInfo, type) == 0x30);
        static_assert(offsetof(EffectAnimInfo, ownerHandle) == 0x58);
        static_assert(offsetof(EffectAnimInfo, entry) == 0x388);

        using Ctor = void(__fastcall*)(void*);
        using Builder = void(__fastcall*)(void*, void*, void*);

        bool EntryReadable(const Entry* e) noexcept
        {
            if (!e || !engine::ptr::Readable(reinterpret_cast<uintptr_t>(e), sizeof(Entry)))
                return false;
            if (!e->pairs)
                return false;
            const uint32_t n = e->n < core::kPairCap ? e->n : core::kPairCap;
            // n is clamped to kPairCap first; ReadableArray sizes by element type.
            return engine::ptr::ReadableArray(e->pairs, static_cast<std::size_t>(n));
        }

        std::atomic<int>   g_ok{ -1 };      // exe code verified (cached)
        std::atomic<int>   g_baseOk{ -1 };
        std::atomic<bool>  g_hookTried{ false };
        std::atomic<bool>  g_installed{ false };
        SafetyHookInline   g_fireHook;


        // sp_parity's census / drop callbacks only see events this owner fires.
        std::atomic<FireFilter> g_filter{ nullptr };
        std::atomic<FireSeen>   g_seen{ nullptr };

        // Engine watch: ring written on engine threads, read on the game frame.
        std::atomic<DWORD>    g_oursTid{ 0 };
        std::atomic<int>      g_watch{ 0 };
        std::atomic<uint64_t> g_watchSince{ 0 };
        std::atomic<uint64_t> g_ringSeq{ 0 };
        core::RingEntry       g_ring[core::kRingCap] = {};
        std::atomic<int>      g_verdict[2] = { { -1 }, { -1 } };

        bool OurThread() noexcept
        {
            return ::GetCurrentThreadId() == g_oursTid.load(std::memory_order_acquire);
        }

        void RingAdd(uint64_t name, const uint8_t* obj) noexcept
        {
            const uint64_t seq = g_ringSeq.load(std::memory_order_relaxed) + 1;
            core::RingEntry& r = g_ring[core::RingIndex(seq)];
            r.t60 = 0;                       // publication: no torn reads on the frame thread
            r.name = name;
            r.obj = obj;
            r.t60 = engine::frame::T60() ? engine::frame::T60() : 1;
            g_ringSeq.store(seq, std::memory_order_release);
        }

        uint64_t RingSeq() noexcept { return g_ringSeq.load(std::memory_order_acquire); }

        // ---- persistent entry caches (Reset clears them) ----------------------

        struct JointCache {
            const Entry* src = nullptr;
            uint64_t     fb = 0;
            Entry        e{};
            uint64_t     pairs[core::kPairCap][2] = {};
        };
        JointCache g_jointCache[core::kSelfCache];
        int        g_jointN = 0;
        uint64_t   g_jointLogged[16] = {};
        int        g_jointLoggedN = 0;

        struct SelfCache {
            const Entry* src = nullptr;
            Entry        e{};
            uint64_t     pairs[core::kPairCap][2] = {};
        };
        SelfCache g_selfCache[core::kSelfCache];
        int       g_selfN = 0;

        core::ReplayLast g_replay[core::kReplaySlots] = {};

        // Our own FireEffect calls are tagged; the watch must only record the
        // engine's dispatch. Called before the trampoline, like ext's hook.
        void* FireEffectWatch(void* ec, void* out, uint8_t* infoRaw)
        {
            if (!g_fireHook || !infoRaw)
                return g_fireHook ? g_fireHook.fastcall<void*>(ec, out, infoRaw) : nullptr;
            const auto* info = reinterpret_cast<const EffectAnimInfo*>(infoRaw);
            const bool ours = OurThread();
            const uint64_t type = engine::ptr::Readable(&info->type) ? info->type : 0;
            const Entry* e = engine::ptr::Readable(&info->entry) ? info->entry : nullptr;
            uint64_t name = 0;
            int kind = -1;
            if (EntryReadable(e))
                name = core::EntryName(e);
            if (!ours && out)
                kind = core::SasfxKind(type, name);
            if (!ours && g_watch.load(std::memory_order_acquire)
                && type == core::kType && EntryReadable(e)) {
                uint8_t* owner = ObjectFromHandle(info->ownerHandle);
                RingAdd(name, owner);
            }
            void* result = g_fireHook.fastcall<void*>(ec, out, info);
            if (kind >= 0 && !ours) {
                uint8_t* owner = ObjectFromHandle(info->ownerHandle);
                const bool own = owner && owner == reinterpret_cast<uint8_t*>(
                    engine::local_player::Ptr());
                sidearm::Queue(kind, owner, own, out, info->joint);
            }
            return result;
        }

        bool SlotAccepted(uint64_t slot, uint8_t* exe) noexcept
        {
            if (slot == reinterpret_cast<uintptr_t>(exe + kFireRva))
                return true;
            return g_installed.load(std::memory_order_acquire)
                && slot == reinterpret_cast<uintptr_t>(&FireEffectWatch);
        }

        // ---- event gates / variants ------------------------------------------

        // The ext's particle names start with "bm-"; only their SIDs reach this
        // owner, so the known SP blood-mask set is hashed once here.
        bool IsBloodMask(uint64_t sid) noexcept
        {
            static const uint64_t masks[] = {
                SID("bm-arrow-left-shoulder-skin-eff"), SID("bm-arrow-right-shoulder-skin-eff"),
                SID("bm-blood-clear-eff"), SID("bm-blood-restore-knife"),
                SID("bm-blood-restore-shot"), SID("bm-blood-splatter-body"),
                SID("bm-bloody-hand"), SID("bm-dcl-blood-slice"),
                SID("bm-dynamic-blood-slash"), SID("bm-ellie-head-right"),
                SID("bm-ellie-melee-mouth"), SID("bm-ellie-melee-nose"),
                SID("bm-face"), SID("bm-headshot-player"),
                SID("bm-knife-wound-cloth"), SID("bm-knife-wound-skin")
            };
            for (uint64_t m : masks)
                if (sid && sid == m)
                    return true;
            return false;
        }

        uint32_t JointIndex(const Entry* e) noexcept
        {
            if (!EntryReadable(e))
                return ~0u;
            const uint32_t n = e->n < core::kPairCap ? e->n : core::kPairCap;
            for (uint32_t i = 0; i < n; ++i)
                if (e->pairs[i][0] == core::kJoint)
                    return i;
            return ~0u;
        }

        // The joint's world position reads finite (ext CfxeJointSidOk); missing /
        // unreadable counts as NOT finite, so a bad joint is swapped / skipped.
        bool JointReadsFinite(uint64_t ent, uint64_t jsid)
        {
            const uintptr_t loc = LOCATOR::GET_JOINT_LOCATOR(ent, jsid);
            if (!loc || loc == ~static_cast<uintptr_t>(0)
                || !engine::ptr::Readable(loc, 16))
                return false;
            const uintptr_t p = LOCATOR::GET_LOCATOR_POSITION_PTR(loc);
            if (!p || p == ~static_cast<uintptr_t>(0)
                || !engine::ptr::Readable(p, 12))
                return false;
            float t[3];
            std::memcpy(t, reinterpret_cast<const void*>(p), sizeof t);
            return core::PositionFinite(t);
        }

        const Entry* SafeJoint(uint64_t ent, const Entry* e)
        {
            if (!e || !e->pairs)
                return e;
            const uint32_t ji = JointIndex(e);
            if (ji == ~0u)
                return e;
            const uint64_t j = e->pairs[ji][1];
            if (JointReadsFinite(ent, j))
                return e;

            static const char* const fallback[] = { "r_wrist", "neck", "spineb", "pelvis" };
            uint64_t fb = 0;
            for (const char* name : fallback) {
                const uint64_t c = SID(name);
                if (c != j && JointReadsFinite(ent, c)) { fb = c; break; }
            }
            const core::JointChoice choice = core::ChooseJoint(false, fb != 0);
            bool seen = false;
            for (int i = 0; i < g_jointLoggedN; ++i)
                if (g_jointLogged[i] == j) { seen = true; break; }
            if (!seen && g_jointLoggedN < 16) {
                g_jointLogged[g_jointLoggedN++] = j;
                TO1_LOG("[CLIPFX] joint %016llx of an event on a body reads non-finite - %s\n",
                    static_cast<unsigned long long>(j),
                    choice == core::JointChoice::Replace
                        ? "fired on the nearest finite joint instead"
                        : "event skipped (no finite joint)");
            }
            if (choice == core::JointChoice::Skip || !EntryReadable(e))
                return nullptr;

            for (int i = 0; i < g_jointN; ++i)
                if (g_jointCache[i].src == e && g_jointCache[i].fb == fb)
                    return &g_jointCache[i].e;
            if (g_jointN >= static_cast<int>(core::kSelfCache))
                return nullptr;
            JointCache& slot = g_jointCache[g_jointN];
            uint32_t n = core::WithoutPair(e, 0, slot.pairs); // copy all, then patch joint
            if (!n)
                return nullptr;
            slot.pairs[ji][1] = fb;
            slot.src = e;
            slot.fb = fb;
            slot.e = core::WithPairs(*e, slot.pairs, n);
            return &slot.e;
        }

        // For a puppet the SP clip's "actor player" splatter must land on that
        // body, not at our feet: keep a persistent entry without the actor pair.
        const Entry* SelfVariant(const Entry* e)
        {
            if (!e || !core::HasActorPlayer(e) || !EntryReadable(e))
                return e;
            for (int i = 0; i < g_selfN; ++i)
                if (g_selfCache[i].src == e)
                    return &g_selfCache[i].e;
            if (g_selfN >= static_cast<int>(core::kSelfCache))
                return e;
            SelfCache& slot = g_selfCache[g_selfN];
            const uint32_t n = core::WithoutPair(e, core::kActor, slot.pairs);
            if (!n)
                return e;
            slot.src = e;
            slot.e = core::WithPairs(*e, slot.pairs, n);
            return &slot.e;
        }

        bool FilterEvent(const FireFilter& filter, const FireSeen& seen,
                         const EffectAnimInfo* info, const Entry* fallback) noexcept
        {
            if (!filter && !seen)
                return false;
            FireInfoView view;
            view.raw = reinterpret_cast<uint8_t*>(const_cast<EffectAnimInfo*>(info));
            if (info && engine::ptr::Readable(&info->type))
                view.type = info->type;
            if (info && engine::ptr::Readable(&info->ownerHandle))
                view.owner = info->ownerHandle;
            if (info && engine::ptr::Readable(&info->entry))
                view.entry = info->entry;
            else
                view.entry = fallback;
            if (seen)
                seen(view);
            return filter && filter(view);
        }

        // ---- sidearm helpers --------------------------------------------------

    } // namespace

    bool File(const char* name, int* cache, uint64_t* chk)
    {
        if (!name || !cache || !chk)
            return false;
        const uint64_t now = ::engine::frame::Ms();
        if (*cache < 0 || now - *chk > core::kSidecarMs) {
            *chk = now;
            *cache = engine::exe_side::Exists(name) ? 1 : 0;
        }
        return *cache != 0;
    }

    bool Off()
    {
        static int cache = -1;
        static uint64_t at = 0;
        return File("t2r-clipfx-off.txt", &cache, &at);
    }

    bool NoAttMasks()
    {
        static int cache = -1;
        static uint64_t at = 0;
        return File("t2r-clipfx-no-att-masks.txt", &cache, &at);
    }

    uint8_t* ObjOf(uint64_t ent)
    {
        if (!ent)
            return nullptr;
        if (ent == SID("player"))
            return reinterpret_cast<uint8_t*>(engine::local_player::Ptr());
        return reinterpret_cast<uint8_t*>(
            static_cast<uintptr_t>(DcManager::LookupObject(ent)));
    }

    bool Check()
    {
        const int cached = g_ok.load(std::memory_order_acquire);
        if (cached >= 0)
            return cached != 0;
        uint8_t* exe = engine::exe::Bytes();
        if (!exe)
            return false;
        const uint64_t slot = engine::ptr::Load<uint64_t>(exe + kSlotRva);
        const uintptr_t at = reinterpret_cast<uintptr_t>(exe);
        const bool ok =
            engine::scan::Pinned(Patterns::ClipfxEffectAnimInfoCtor, at + kCtorRva)
            && (g_installed.load(std::memory_order_acquire)
                || engine::scan::Pinned(Patterns::ClipfxFireEffect, at + kFireRva))
            && engine::scan::Pinned(Patterns::ClipfxHandleEventDefault, at + kDfltRva)
            && SlotAccepted(slot, exe);
        g_ok.store(ok ? 1 : 0, std::memory_order_release);
        if (!ok)
            TO1_LOG("[CLIPFX] exe code / FireEffect slot differs (ctor / FireEffect / "
                "event handler) - clip events fall back to spawn-particles-at-joint\n");
        return ok;
    }

    void Install()
    {
        if (g_hookTried.exchange(true, std::memory_order_acq_rel))
            return;
        if (boot::ExtLoaded()) {                 // legacy ext owns the FireEffect slot
            g_hookTried.store(false, std::memory_order_release);
            return;
        }
        InstallSfxJointFallback();               // independent SfxProcess position-update gate
        InstallCullLogger();                     // engine spawn-cull logger -> voipspike cull tap
        uint8_t* exe = engine::exe::Bytes();
        g_ok.store(-1, std::memory_order_release);
        if (!exe || !Check()
            || !engine::scan::Pinned(Patterns::ClipfxFireEffect,
                    reinterpret_cast<uintptr_t>(exe) + kFireRva)) {
            TO1_LOG("[CLIPFX] FireEffect prologue differs - engine watch not installed\n");
            return;
        }
        try {
            g_fireHook = safetyhook::create_inline(exe + kFireRva,
                reinterpret_cast<void*>(&FireEffectWatch));
        } catch (...) {
            TO1_LOG("[CLIPFX] FireEffect inline hook threw - engine watch not installed\n");
            return;
        }
        if (!g_fireHook) {
            TO1_LOG("[CLIPFX] FireEffect inline hook failed - engine watch not installed\n");
            return;
        }
        g_installed.store(true, std::memory_order_release);
        g_ok.store(1, std::memory_order_release);
        TO1_LOG("[CLIPFX] FireEffect watched at exe+%llx (safetyhook inline; no vtable "
            "patch) - engine part-effects recorded, our events tagged\n",
            static_cast<unsigned long long>(kFireRva));
    }

    void Tick()
    {
        Install();
        if (boot::ExtLoaded())
            return;
        // native stand-in for engine substates 3..7: matchmaking, loading or live.
        const auto& mt = net::match::Get();
        if (!mt.InLiveMatch() && mt.lobbyPhase < 0)
            return;
        const uint64_t t60 = engine::frame::T60();
        sidearm::Tick(t60);
    }

    void Reset()
    {
        g_ringSeq.store(0, std::memory_order_release);
        for (core::RingEntry& r : g_ring)
            r = {};
        g_watch.store(0, std::memory_order_release);
        g_watchSince.store(0, std::memory_order_release);
        for (auto& v : g_verdict)
            v.store(-1, std::memory_order_release);
        sidearm::Reset();
        g_jointN = g_jointLoggedN = g_selfN = 0;
        for (auto& c : g_jointCache) c = {};
        for (uint64_t& j : g_jointLogged) j = 0;
        for (auto& c : g_selfCache) c = {};
        g_ok.store(-1, std::memory_order_release);
        g_baseOk.store(-1, std::memory_order_release);
        // Deliberately keep g_fireHook / g_installed / g_hookTried: the hooks stay.
    }

    void Watch(uint64_t sinceT60) noexcept
    {
        g_watchSince.store(sinceT60, std::memory_order_release);
        for (auto& v : g_verdict)
            v.store(-1, std::memory_order_release);
        g_watch.store(1, std::memory_order_release);
    }

    void WatchOff() noexcept { g_watch.store(0, std::memory_order_release); }

    int Verdict(bool own) noexcept
    {
        return g_verdict[own ? 0 : 1].load(std::memory_order_acquire);
    }

    bool EngineHad(uint64_t name, const uint8_t* obj, uint64_t since) noexcept
    {
        const uint64_t seq = RingSeq();
        if (!seq)
            return false;
        return core::HadSince(g_ring, name, obj, since, true);
    }

    int ResolveVerdict(bool own, uint64_t name, const uint8_t* obj,
                       double elapsedMs) noexcept
    {
        const int idx = own ? 0 : 1;
        const int v = g_verdict[idx].load(std::memory_order_acquire);
        const uint64_t since = g_watchSince.load(std::memory_order_acquire);
        const uint64_t seq = RingSeq();
        const bool same = seq != 0 && core::HadSince(g_ring, name, obj, since, true);
        const bool any = seq != 0 && core::HadSince(g_ring, 0, obj, since, false);
        const core::Verdict answer = core::Decide(v, elapsedMs, same, any);
        if (answer == core::Verdict::Engine)
            g_verdict[idx].store(1, std::memory_order_release);
        else if (answer == core::Verdict::Silent)
            g_verdict[idx].store(0, std::memory_order_release);
        return static_cast<int>(answer);
    }

    void SetFireFilter(FireFilter fn) noexcept
    {
        g_filter.store(fn, std::memory_order_release);
    }

    void SetFireSeen(FireSeen fn) noexcept
    {
        g_seen.store(fn, std::memory_order_release);
    }

    uint8_t* ObjectFromHandle(const uint8_t* handle) noexcept
    {
        const auto* ref = reinterpret_cast<const types::ProcessRef*>(handle);
        if (!ref || !engine::ptr::Readable(ref) || !ref->table || !ref->id)
            return nullptr;
        const auto* slot = reinterpret_cast<const types::HandleSlot*>(ref->table);
        if (!engine::ptr::Readable(slot))
            return nullptr;
        types::Process* obj = slot->process;
        if (!obj || !engine::ptr::Readable(&obj->id) || obj->id != ref->id)
            return nullptr;
        return reinterpret_cast<uint8_t*>(obj);
    }

    uint64_t Fire(uint8_t* obj, uint64_t clip, const Entry* e, bool ownBuilder)
    {
        return Fire(obj, clip, e, ownBuilder, false);
    }

    uint64_t Fire(uint8_t* obj, uint64_t clip, const Entry* e, bool ownBuilder,
                  bool attackerRole)
    {
        if (!obj || !e || !Check())
            return 0;
        uint8_t* exe = engine::exe::Bytes();
        const uint8_t* me = reinterpret_cast<const uint8_t*>(engine::local_player::Ptr());

        const uint64_t name = core::EntryName(e);
        // SP's screen blood is a full-screen attacker effect: never on a puppet.
        if (name == core::kScreenBlood && obj != me)
            return 0;
        // MP attackers wear NPC looks; their bm-* UVs are Abby's / Ellie's layout.
        if (attackerRole && NoAttMasks() && IsBloodMask(name))
            return 0;

        int baseOk = g_baseOk.load(std::memory_order_acquire);
        if (baseOk < 0) {
            baseOk = engine::scan::Pinned(Patterns::ClipfxBaseEffectInfo,
                reinterpret_cast<uintptr_t>(exe) + kBaseRva) ? 1 : 0;
            g_baseOk.store(baseOk, std::memory_order_release);
            if (!baseOk)
                TO1_LOG("[CLIPFX] base effect-info builder 0x141b0c160 differs - "
                    "puppets use their own builder\n");
        }

        const auto* chr = reinterpret_cast<const CharacterView*>(obj);
        if (!chr || !engine::ptr::Readable(chr))
            return 0;

        const bool own = obj == me;
        if (own) {
            e = SafeJoint(SID("player"), e);
            if (!e)
                return 0;
        } else {
            if (chr->ownerEntity) {
                e = SafeJoint(chr->ownerEntity, e);
                if (!e)
                    return 0;
            }
            if (core::HasActorPlayer(e))
                e = SelfVariant(e);
        }

        uint8_t* ec = reinterpret_cast<uint8_t*>(chr->gear);
        void* const builderEntry = engine::vtable::Slot(
            obj, vtable_slots::character::kEffectInfoBuilder);
        if (!ec || !builderEntry)
            return 0;
        const uint64_t builderVa = reinterpret_cast<uintptr_t>(builderEntry);
        if (!engine::exe::InImage(builderVa))
            return 0;
        void* builder = (ownBuilder || !baseOk)
            ? builderEntry : engine::exe::At(kBaseRva);

        void* const fireEntry = engine::vtable::Slot(ec, vtable_slots::effect_control::kFireEffect);
        if (!fireEntry)
            return 0;
        const uint64_t fireVa = reinterpret_cast<uintptr_t>(fireEntry);
        // The ext's out-of-exe vtable hook is refused by Check(); an installed
        // native inline hook leaves the slot at the original FireEffect RVA.
        if (!SlotAccepted(fireVa, exe))
            return 0;

        alignas(32) static EffectAnimInfo info;
        struct Msg {
            uint64_t anim;
            const Entry* ev;
            uint64_t aux;
            uint8_t mirror;
            uint8_t pad[7];
        } msg = { clip, e, 0, 0, { 0 } };
        uint64_t out[2] = { 0, 0 };
        std::memset(&info, 0, 0x3b0);

        // Tag the thread around the call so FireEffectWatch never records our
        // own events as engine dispatches (ext g_cfxe_ours_tid).
        const DWORD previousTid = g_oursTid.load(std::memory_order_relaxed);
        g_oursTid.store(::GetCurrentThreadId(), std::memory_order_release);
        reinterpret_cast<Ctor>(exe + kCtorRva)(&info);
        reinterpret_cast<Builder>(builder)(obj, &msg, &info);

        if (FilterEvent(g_filter.load(std::memory_order_acquire),
                        g_seen.load(std::memory_order_acquire), &info, e)) {
            std::memset(out, 0, sizeof out);
        } else {
            using FireFn = void*(__fastcall*)(void*, void*, void*);
            reinterpret_cast<FireFn>(fireEntry)(ec, out, &info);
        }
        g_oursTid.store(previousTid, std::memory_order_release);
        return out[0] ? out[0] : 1;
    }

} // namespace engine::clipfx
