// The sidearm foley owner of clipfx (ext the sasfx replay): names, queue,
// replay, engine-process checks and the diagnostic ring.

#include "clipfx-sidearm.hpp"
#include "net/online/session/net-session.hpp"

#include "clipfx.hpp"
#include "clipfx-core.hpp"

#include "engine/core/data/utf16.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "net/match/player/net-player.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "engine/types/character.hpp"
#include "engine/types/spawn-info.hpp"
#include "engine/types/process.hpp"
#include "log.hpp"

#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::clipfx {
namespace {

        namespace core = engine::clipfx::core;

        using types::CharacterView;
        using types::GearConfig;
        using types::GearSet;
        using types::SfxParams;
        using types::kGearMax;

        // ---- sidearm foley state ---------------------------------------------

        struct SidearmEvent {
            std::atomic<int> ready{ 0 };
            int              kind = -1;
            int              own = 0;
            uint8_t*         obj = nullptr;
            uint64_t         handle = 0;
            uint64_t         joint = 0;
            uint32_t         id = 0;
        };
        SidearmEvent          g_queue[core::kQueueCap];
        std::atomic<uint32_t> g_queueW{ 0 };

        struct DiagEvent {
            std::atomic<int> ready{ 0 };
            int              kind = 0;   // 0 spawn culled, 1 play failed, 2 started
            uint32_t         code = 0;
            float            value = 0.0f;
            float            limit = 0.0f;
            char             name[72] = {};
        };
        DiagEvent             g_diag[core::kDiagCap];
        std::atomic<uint32_t> g_diagW{ 0 };

        struct ProcessCheck {
            uint64_t at = 0, handle = 0, joint = 0;
            uint32_t id = 0;
            int      kind = -1, own = 0;
        };
        ProcessCheck g_checks[8];

        core::ReplayLast g_replay[core::kReplaySlots] = {};

        char     g_sidearmNames[core::kSuffixNames][48] = {};
        uint64_t g_sidearmSid[core::kSuffixNames] = {};
        bool     g_sidearmReady = false;

        void InitSidearmNames() noexcept
        {
            if (g_sidearmReady)
                return;
            int n = 0;
            for (int h = 0; h < 2; ++h) {
                core::MakeSidearmName(g_sidearmNames[n++], 48, h, nullptr);
                for (const char* s : { "-military", "-jeans", "-leather" })
                    core::MakeSidearmName(g_sidearmNames[n++], 48, h + 2, s);
                for (const char* s : { "-cotton", "-wind", "-skin", "-parka", "-leather" })
                    core::MakeSidearmName(g_sidearmNames[n++], 48, h + 4, s);
            }
            for (int i = 0; i < static_cast<int>(core::kSuffixNames); ++i)
                g_sidearmSid[i] = SID(g_sidearmNames[i]);
            g_sidearmReady = true;
        }

        const char* KnownSidearmName(const engine::types::SpawnInfo* block, char* out,
                                     std::size_t cap) noexcept
        {
            if (!out || !cap)
                return nullptr;
            out[0] = 0;
            if (!block || !engine::ptr::Readable(block, sizeof *block))
                return nullptr;
            for (int i = 0; i < static_cast<int>(core::kSuffixNames); ++i)
                if (block->soundSid && block->soundSid == g_sidearmSid[i])
                    return g_sidearmNames[i];

            // The block's name text is a bounded byte field: walk it as UTF-8
            // code points through the shared engine::utf16 rules (multi-byte
            // names survive, control bytes end it, malformed input stops it).
            std::size_t n = 0, i = 0;
            while (i < sizeof block->name) {
                uint32_t cp = 0;
                const std::size_t used =
                    engine::utf16::Utf8Decode(block->name + i, sizeof block->name - i, cp);
                if (used == 0 || used > sizeof block->name - i) break;
                if (cp < 0x20 || cp == 0x7f || cp == engine::utf16::kReplacement) break;
                char b[4];
                const std::size_t l = engine::utf16::Utf8Encode(cp, b);
                if (l == 0 || n + l + 1 > cap) break;
                std::memcpy(out + n, b, l);
                n += l;
                i += used;
            }
            out[n] = 0;
            for (int i = 0; i < static_cast<int>(core::kSuffixNames); ++i)
                if (n >= 4 && !std::strcmp(out, g_sidearmNames[i]))
                    return g_sidearmNames[i];
            return nullptr;
        }


        // What a queued diagnostic event reports.
        enum DiagKind : int { kDiagCulled = 0, kDiagPlayFailed = 1, kDiagPlayStarted = 2 };

        void PushDiag(DiagKind kind, uint32_t code, float value, float limit,
                      const char* name) noexcept
        {
            if (!name)
                return;
            const uint32_t w = g_diagW.fetch_add(1, std::memory_order_relaxed) + 1;
            DiagEvent& e = g_diag[w & (core::kDiagCap - 1)];
            if (e.ready.load(std::memory_order_acquire))
                return;                                  // 32 in one frame: drop
            e.kind = kind;
            e.code = code;
            e.value = value;
            e.limit = limit;
            std::snprintf(e.name, sizeof e.name, "%s", name);
            e.ready.store(1, std::memory_order_release);
        }

        void QueueSidearm(int kind, uint8_t* obj, bool own, const void* out,
                          uint64_t joint) noexcept
        {
            // The watch only queues engine dispatches (it checks !OurThread first).
            if (!obj || kind < 0 || kind >= core::kSidearmKindCount)
                return;
            const uint32_t w = g_queueW.fetch_add(1, std::memory_order_relaxed) + 1;
            SidearmEvent& e = g_queue[w & (core::kQueueCap - 1)];
            if (e.ready.load(std::memory_order_acquire))
                return;                                  // 16 in one frame: drop
            e.obj = obj;
            e.own = own ? 1 : 0;
            e.kind = kind;
            e.joint = joint;
            e.handle = out ? engine::ptr::Load<uint64_t>(static_cast<const uint8_t*>(out)) : 0;
            e.id = out ? engine::ptr::Load<uint32_t>(static_cast<const uint8_t*>(out) + 8) : 0;
            e.ready.store(1, std::memory_order_release);
        }

        // FireEffect's worn gear suffix: highest priority config wins, type 3
        // (worn bag) and empty strings skipped (ext SasfxSuffix).
        const char* GearSuffix(const uint8_t* obj, bool upper) noexcept
        {
            const auto* chr = reinterpret_cast<const CharacterView*>(obj);
            if (!chr || !engine::ptr::Readable(&chr->gear))
                return nullptr;
            const GearSet* ec = chr->gear;
            if (!ec || !engine::ptr::Readable(ec))
                return nullptr;
            const uint32_t n = ec->count;
            if (n > kGearMax)
                return nullptr;
            int best = INT32_MIN;
            const char* found = nullptr;
            for (uint32_t i = 0; i < n; ++i) {
                if (ec->types[i] == 3)   // the worn bag has no rustle name
                    continue;
                const GearConfig* cfg = ec->configs[i];
                if (!cfg || !engine::ptr::Readable(cfg))
                    continue;
                const char* s = upper ? cfg->nameUpper : cfg->nameLower;
                if (!s || !engine::ptr::Readable(s, 1) || !*s)
                    continue;
                if (cfg->priority > best) { best = cfg->priority; found = s; }
            }
            return found;
        }

        uint64_t EntityOf(const uint8_t* obj, bool own, int& slot) noexcept
        {
            slot = -1;
            if (own)
                return SID("player");
            const uint8_t me = ::net::session::MySlot();
            for (int s = 0; s < kMaxNetPlayers; ++s) {
                if (s == me)
                    continue;
                const uint64_t h = NetPlayers::BySlot(s).npcSid;
                if (h && ObjOf(h) == obj) { slot = s; return h; }
            }
            return 0;
        }

        struct ProcInfo {
            float    gain = 0.0f;
            float    pos[3] = { 0.0f, 0.0f, 0.0f };
            uint32_t mode = 0, voice = 0;
            bool     started = false, playing = false;
        };

        bool ProcLive(uint64_t handle, uint32_t id, ProcInfo& pi) noexcept
        {
            const auto* slot = reinterpret_cast<const types::HandleSlot*>(handle);
            if (!slot || !id || !engine::ptr::Readable(slot))
                return false;
            const auto* o = reinterpret_cast<const SfxParams*>(slot->process);
            if (!o || !engine::ptr::Readable(o) || o->id != id)
                return false;
            pi.gain = o->gain;
            pi.mode = o->mode;
            pi.voice = o->voice;
            pi.started = o->flags.bits.started != 0;
            std::memcpy(pi.pos, o->position, sizeof pi.pos);
            using GetMgr = void*(__fastcall*)(int, int);
            using IsPlaying = uint8_t(__fastcall*)(void*, uint32_t);
            void* mgr = engine::exe::Function<GetMgr>(addresses::kClipfxOptionsTable)(0xb, 0);
            pi.playing = mgr && pi.voice
                ? engine::exe::Function<IsPlaying>(addresses::kClipfxVoicePlaying)(mgr, pi.voice) != 0 : false;
            return true;
        }

        bool ReplayEnabled() noexcept
        {
            static int cache = -1;
            static uint64_t at = 0;
            return File("t2r-sidearm-sfx-replay.txt", &cache, &at);
        }

        void DrainSidearm(uint64_t t60)
        {
            InitSidearmNames();
            const bool replay = ReplayEnabled();
            for (uint32_t i = 0; i < core::kQueueCap; ++i) {
                SidearmEvent& e = g_queue[i];
                if (!e.ready.exchange(0, std::memory_order_acq_rel))
                    continue;
                const bool own = e.own != 0;
                if (e.handle && e.id) {
                    for (ProcessCheck& c : g_checks)
                        if (!c.at) {
                            c.at = t60 + 6;             // ~100 ms later (ext)
                            c.handle = e.handle;
                            c.id = e.id;
                            c.kind = e.kind;
                            c.own = own;
                            c.joint = e.joint;
                            break;
                        }
                }
                if (!replay || (!own && (e.handle || e.id))
                    || e.kind < 0 || e.kind >= core::kSidearmKindCount)
                    continue;
                if (!core::ShouldReplay(g_replay, replay, own, e.handle, e.id,
                                        e.kind, e.obj, t60))
                    continue;
                int slot = -1;
                const uint64_t ent = EntityOf(e.obj, own, slot);
                if (!ent)
                    continue;
                char name[96];
                const char* joint = "r_wrist";
                if (e.kind < 2) {
                    core::MakeSidearmName(name, sizeof name, e.kind, nullptr);
                } else {
                    const bool upper = e.kind >= 4;
                    core::MakeSidearmName(name, sizeof name, e.kind,
                        core::SuffixFor(GearSuffix(e.obj, upper), upper));
                    if (!upper)
                        joint = "r_upper_leg";
                }
                const uint64_t r = AUDIO::PLAY_SOUND_AT_JOINT(
                    SID(name), ent, SID(joint), 0, 0);
                (void)r;
                static int logged;
                if (logged++ < 40)
                    TO1_LOG("[CLIPFX] sidearm sfx: replay %s on %s at %s -> %llx "
                        "(engine handle %llx/%x)\n", name,
                        own ? "our own player" : "another body", joint,
                        static_cast<unsigned long long>(r),
                        static_cast<unsigned long long>(e.handle), e.id);
            }
        }

        void CheckProcesses(uint64_t t60)
        {
            for (ProcessCheck& c : g_checks) {
                if (!c.at || t60 < c.at)
                    continue;
                c.at = 0;
                ProcInfo pi;
                const bool live = ProcLive(c.handle, c.id, pi);
                const char* nm = c.kind >= 0 && c.kind < core::kSidearmKindCount
                    ? core::SidearmBase(c.kind) : "sound";
                (void)nm;
                if (!live) {
                    PushDiag(kDiagCulled, core::kCullOwnerGone, 0.0f, 0.0f, nm);
                    continue;
                }
                static int logged;
                if (logged++ < 32)
                    TO1_LOG("[CLIPFX] sidearm sfx: %s on %s 100 ms later: %s, "
                        "mode %u%s, started %d, voice %x %s, at (%.2f %.2f %.2f), gain %g\n",
                        nm, c.own ? "our own player" : "another body",
                        pi.started ? "live" : "gone", pi.mode,
                        pi.mode == 1 && c.joint ? " (joint missing: plays at the body)" : "",
                        pi.started ? 1 : 0, pi.voice, pi.playing ? "playing" : "NOT playing",
                        pi.pos[0], pi.pos[1], pi.pos[2], pi.gain);
            }
        }

        void DrainDiag()
        {
            for (uint32_t i = 0; i < core::kDiagCap; ++i) {
                DiagEvent& e = g_diag[i];
                if (!e.ready.exchange(0, std::memory_order_acq_rel))
                    continue;
                if (e.kind == kDiagCulled)
                    TO1_LOG("[CLIPFX] sfx spawn culled: %s - code %u %s: %.2f / %.2f\n",
                        e.name, e.code, core::CullReason(e.code), e.value, e.limit);
                else if (e.kind == kDiagPlayFailed)
                    TO1_LOG("[CLIPFX] sfx play failed: %s - PlaySfx result %u\n", e.name, e.code);
                else
                    TO1_LOG("[CLIPFX] sfx play started: %s - voice %x\n", e.name, e.code);
            }
        }



} // namespace

namespace sidearm {

    void Queue(int kind, uint8_t* obj, bool own, const void* out, uint64_t joint) noexcept
    {
        QueueSidearm(kind, obj, own, out, joint);
    }

    void Tick(uint64_t t60)
    {
        DrainSidearm(t60);
        CheckProcesses(t60);
        DrainDiag();
    }

    void Reset()
    {
        for (SidearmEvent& e : g_queue) {
            e.ready.store(0, std::memory_order_release);
            e.kind = -1; e.own = 0; e.obj = nullptr;
            e.handle = e.joint = 0; e.id = 0;
        }
        g_queueW.store(0, std::memory_order_release);
        for (DiagEvent& e : g_diag) {
            e.ready.store(0, std::memory_order_release);
            e.kind = 0; e.code = 0; e.value = e.limit = 0.0f; e.name[0] = 0;
        }
        g_diagW.store(0, std::memory_order_release);
        for (ProcessCheck& c : g_checks)
            c = {};
        for (core::ReplayLast& r : g_replay)
            r = {};
    }

} // namespace sidearm
} // namespace engine::clipfx
