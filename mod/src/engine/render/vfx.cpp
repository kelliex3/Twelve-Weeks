// ported from tools/ext/t2r-ext.c's particle helpers

#include "engine/render/vfx.hpp"
#include "engine/core/exec/exe.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)

#include <windows.h>

#include <cstdio>
#include <cstring>

namespace engine::vfx {

    uint64_t SpawnParticlesAtJoint(StringId64 effect, uintptr_t process, StringId64 joint,
                                   uint64_t a3, uint64_t flags, StringId64 root,
                                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9)
    {
        return DC::Call<"spawn-particles-at-joint">(
            effect, process, joint, a3, flags, root, a6, a7, a8, a9);
    }

    uint64_t SpawnParticlesAtBoundFrame(StringId64 effect, uintptr_t boundFrame, uint64_t a2)
    {
        if (!effect || !boundFrame)
            return 0;
        return DC::Call<"spawn-particles-at-bound-frame">(effect, boundFrame, a2);
    }

    void KillParticles(uint64_t handle)
    {
        if (!handle)
            return;
        DC::Call<"kill-particles">(handle, 0);
    }

    void SetEffectAlpha(uint64_t handle, float alpha)
    {
        if (!handle)
            return;
        DC::Call<"set-effect-alpha">(handle, alpha);
    }

    // ---- GPU-compute particle entries (ext CFX_* / Cfx* / ArmorFxSpawn) ------------------

    namespace {


        // The short-lived "dressing" groups whose compute entry may be ended to make room.
        // ext CFX_DRESSING.
        const char* const kDressing[] = {
            "dcl-bullet-drip-spawner", "dcl-gore-drip-spawner",
            "dcl-bullet-gore-02-skin-ribbon",
            "dcl-bullet-gore-02-skin-ribbon-neck",
            "dcl-bullet-gore-02-skin-ribbon-shambler", "gore-cap-entry-wound",
            "gore-cap-entry-wound-bloater", "group-hit-meat-ribbon",
            "group-hit-meat-graze-player", "melee-blood-ribbon",
            "melee-blood-ribbon-dense", "el-blood-ribbon",
            "blood-ribbon-slash-sys",
            "blood-ribbon-splurt-sys", "blood-ribbon-stream-sys",
            "blood-ribbon-stream-eff", "blood-drip-screen-space",
            "gushing-blood", "auto-drips",
            "bm-dcl-blood-slice", "bm-dynamic-blood-slash", "bm-headshot-player",
            "bm-knife-wound-cloth", "bm-knife-wound-skin",
            "bm-blood-restore-knife",
            "bm-blood-restore-shot", "bm-arrow-left-shoulder-skin-eff",
            "bm-arrow-right-shoulder-skin-eff", "bm-ellie-head-right",
            "squib-brick-pistol", "squib-concrete-pistol", "squib-wood-pistol",
            "squib-wood-tommy-sniper", "squib-water-pistol",
            "squib-water-tommy-sniper",
            "pistol-muzzleflash-eff", "pistol-muzzleflash-player",
            "pistol-muzzleflash-silencer-bottle-player",
            "pistol-muzzleflash-silencer-can-player",
            "revolver-muzzleflash-player", "rifle-bolt-action-muzzleflash-player",
            "rifle-muzzleflash-player", "tracer-smoke-basic",
            "tracer-smoke-tommy"
        };

        // Compute groups only logged by name (never ended). ext CFX_KEEP.
        const char* const kKeep[] = {
            "blood-ribbon-pulse-eff", "blood-ribbon-splurt-eff",
            "dynamic-blood-box", "dynamic-water-box",
            "nav-water-dynamic-drips-back",
            "nav-water-dynamic-drips-head", "nav-water-dynamic-drips-shoulder",
            "auto-drips-water", "gushing-water", "lm-scent-trail",
            "rain-drip-screen-space", "rain-drip-screen-space-fg",
            "rain-drip-screen-space-fg-blood-pickup", "snow-sticky-compute",
            "spore-swirl-emitter", "glass-car-window-decal-gpu",
            "glass-shards-decal-dispatcher"
        };

        // ---- the particle compute-entry table --------------------------------------
        // kComputeEntries records of 0x240 bytes at manager + 0x5840.
        struct EntryHandle {
            uint8_t** slot;    // +0x00  the root object is *slot
            uint32_t  id;      // +0x08
            uint32_t  reserved;
        };
        static_assert(sizeof(EntryHandle) == 16);

        struct ComputeEntry {
            EntryHandle handle;         // +0x00  (also the 16-byte kill handle)
            uint8_t     reserved10[0x30 - 0x10];
            uint8_t     ownerPresent;   // +0x30
            uint8_t     reserved31[0x240 - 0x31];
        };
        static_assert(sizeof(ComputeEntry) == 0x240);
        static_assert(offsetof(ComputeEntry, ownerPresent) == 0x30);

        struct ComputeTable {
            uint8_t      reserved0000[0x5840];
            ComputeEntry entries[kComputeEntries];   // +0x5840
        };
        static_assert(offsetof(ComputeTable, entries) == 0x5840);

        // The entry's root object.
        struct EntryRoot {
            uint32_t id;              // +0x00
            uint8_t  reserved04[0x30 - 0x04];
            uint64_t groupName;       // +0x30
            uint8_t  reserved38[0x48 - 0x38];
            uint8_t* group;           // +0x48
        };
        static_assert(sizeof(EntryRoot) == 0x50);
        static_assert(offsetof(EntryRoot, groupName) == 0x30);
        static_assert(offsetof(EntryRoot, group) == 0x48);

        struct GroupObject {
            uint8_t  reserved00[8];
            uint64_t name;            // +0x08
        };
        static_assert(sizeof(GroupObject) == 0x10);

        const ComputeEntry& EntryAt(const uint8_t* m, int i)
        {
            return reinterpret_cast<const ComputeTable*>(m)->entries[i];
        }

        // The two self-pulsing blood streams.
        constexpr uint64_t kBloodRibbonPulseEff = SID("blood-ribbon-pulse-eff");
        constexpr uint64_t kBloodRibbonSplurtEff = SID("blood-ribbon-splurt-eff");

        const char* GroupName(uint64_t s)
        {
            for (const char* n : kDressing)
                if (SID(n) == s)
                    return n;
            for (const char* n : kKeep)
                if (SID(n) == s)
                    return n;
            return nullptr;
        }

        bool IsDressing(uint64_t s)
        {
            for (const char* n : kDressing)
                if (SID(n) == s)
                    return true;
            return false;
        }

        // Group name sid of entry i's owner (0 = entry free / owner gone / layout check failed).
        uint64_t Owner(const uint8_t* m, int i)
        {
            const ComputeEntry& e = EntryAt(m, i);
            if (!e.ownerPresent)
                return 0;
            uint8_t** slot = e.handle.slot;
            if (!slot || !e.handle.id || !engine::ptr::Readable(slot))
                return 0;
            const auto* root = reinterpret_cast<const EntryRoot*>(*slot);
            if (!root || !engine::ptr::Readable(root) || root->id != e.handle.id)
                return 0;
            const uint64_t s = root->groupName;
            const auto* grp = reinterpret_cast<const GroupObject*>(root->group);
            if (!grp || !engine::ptr::Readable(grp) || grp->name != s)
                return 0;
            return s;
        }

        void LogEntries(const uint8_t* m, const char* what)
        {
            uint64_t sid[kComputeEntries];
            int cnt[kComputeEntries], ng = 0, gone = 0;
            for (int i = 0; i < kComputeEntries; i++) {
                if (!EntryAt(m, i).ownerPresent)
                    continue;
                const uint64_t s = Owner(m, i);
                if (!s) { gone++; continue; }
                int k = 0;
                while (k < ng && sid[k] != s)
                    k++;
                if (k == ng) { sid[ng] = s; cnt[ng++] = 0; }
                cnt[k]++;
            }
            char buf[900] = "";
            for (int k = 0; k < ng; k++) {
                const char* nm = GroupName(sid[k]);
                char one[96];
                if (nm)
                    snprintf(one, sizeof one, " %s x%d%s", nm, cnt[k],
                        IsDressing(sid[k]) ? "" : " (kept)");
                else
                    snprintf(one, sizeof one, " %016llx x%d",
                        static_cast<unsigned long long>(sid[k]), cnt[k]);
                strncat(buf, one, sizeof buf - strlen(buf) - 1);
            }
            TO1_LOG("[VFX] particle compute entries: %s - %d/%d in use:%s%s\n", what,
                Used(m), kComputeEntries, ng ? buf : " (no live owner read)",
                gone ? " + owner gone / unreadable" : "");
        }

        // A stream spawn that did not happen: SP's slash ribbon + drop burst at the same joint.
        void Fallback(uint64_t particle, uint64_t chr, const char* joint, const char* why)
        {
            static int nl;
            const uint64_t r = SpawnRaw(SID("blood-ribbon-slash-eff"), chr, joint);
            SpawnRaw(SID("blood-drops-burst-eff"), chr, joint);
            if (nl < 20) {
                nl++;
                TO1_LOG("[VFX] blood stream %s at %s: %s - slash ribbon + drops instead -> %llx\n",
                    particle == kBloodRibbonPulseEff ? "blood-ribbon-pulse-eff" : "blood-ribbon-splurt-eff",
                    joint, why, static_cast<unsigned long long>(r));
            }
        }

        // stream spawns waiting for the entry an ended dressing effect gives back
        struct PendingStream {
            uint64_t particle, chr, until;
            const char* joint;
        };
        PendingStream g_q[4];

    }

    bool Stream(uint64_t particle)
    {
        return particle == kBloodRibbonPulseEff
            || particle == kBloodRibbonSplurtEff;
    }

    uint8_t* Rtmgr()
    {
        static int ok = -1;
        uint8_t* exe = engine::exe::Bytes();
        if (ok < 0) {
            const uintptr_t base = reinterpret_cast<uintptr_t>(exe);
            ok = (engine::scan::Pinned(Patterns::VfxRtmgrLeaInuse, base + addresses::kVfxLeaInuse)
                  && engine::scan::Pinned(Patterns::VfxRtmgrCmpN, base + addresses::kVfxCmpN)
                  && engine::scan::Pinned(Patterns::VfxKillPrologue, base + addresses::kVfxKillPro)
                  && engine::scan::Pinned(Patterns::VfxCallCreateComputeEntry, base + addresses::kVfxCallCce)) ? 1 : 0;
            if (!ok)
                TO1_LOG("[VFX] particle compute entries: exe code differs - table not read, "
                    "streams keep the slash-ribbon fallback\n");
        }
        return ok ? exe + addresses::kVfxKillFn : nullptr;
    }

    int Used(const uint8_t* m)
    {
        if (!m)
            return 0;
        int n = 0;
        for (int i = 0; i < kComputeEntries; i++)
            n += EntryAt(m, i).ownerPresent != 0;
        return n;
    }

    bool MakeRoom(uint8_t* m)
    {
        if (!m)
            return false;
        using KillFn = void(__fastcall*)(void*, const void*, char);
        uint8_t* exe = engine::exe::Bytes();
        for (int i = kComputeEntries - 1; i >= 0; i--) {
            const uint64_t s = Owner(m, i);
            if (!s || !IsDressing(s))
                continue;
            uint8_t h[16];
            std::memcpy(h, &EntryAt(m, i).handle, sizeof h);   // the entry's kill handle
            reinterpret_cast<KillFn>(exe + addresses::kVfxKillPro)(exe + addresses::kVfxGetMgr, h, 1);
            TO1_LOG("[VFX] particle compute entries: ended %s (entry %d) to free an entry for "
                "the blood stream\n", GroupName(s), i);
            return true;
        }
        return false;
    }

    uint64_t SpawnRaw(uint64_t particle, uint64_t chr, const char* joint)
    {
        static const char* const kSafe[] = { "spineb", "pelvis", "root" };
        if (!joint)
            return 0;
        if (!engine::object::JointFinite(chr, SID(joint))) {
            const char* alt = nullptr;
            for (int k = 0; k < 3 && !alt; k++)
                if (strcmp(joint, kSafe[k]) && engine::object::JointFinite(chr, SID(kSafe[k])))
                    alt = kSafe[k];
            static int nlj;
            if (nlj < 24) {
                nlj++;
                TO1_LOG("[VFX] particle spawn: particle %016llx joint '%s' of %016llx reads "
                    "non-finite - %s\n", static_cast<unsigned long long>(particle), joint,
                    static_cast<unsigned long long>(chr), alt ? alt : "spawn skipped");
            }
            if (!alt)
                return 0;
            joint = alt;
        }
        const uintptr_t loc = LOCATOR::GET_JOINT_LOCATOR(chr, SID(joint));
        uint64_t r = 0;
        if (loc && loc != ~static_cast<uintptr_t>(0)) {
            r = DC::Call<"spawn-particles-at-bound-frame">(particle, static_cast<uint64_t>(loc),
                SID("none"));
        }
        if (!r || r == ~0ULL) {
            r = DC::Call<"spawn-particles-at-joint">(particle, chr, SID(joint), 0ull, 2ull,
                SID("root"), 2ull, 0ull, 2ull, 0ull);
        }
        return r;
    }

    uint64_t ArmorFxSpawn(uint64_t particle, uint64_t chr, const char* joint)
    {
        const uint64_t r = SpawnRaw(particle, chr, joint);
        if ((r && r != ~0ULL) || !Stream(particle))
            return r;
        static int nl;
        uint8_t* m = Rtmgr();
        if (!m) {
            Fallback(particle, chr, joint, "compute table not readable");
            return 0;
        }
        if (Used(m) < kComputeEntries) {
            if (nl < 12) {
                nl++;
                LogEntries(m, "stream spawn failed with free entries (not the compute budget: "
                    "missing group / root overflow?)");
            }
            Fallback(particle, chr, joint, "spawn failed with compute entries free");
            return 0;
        }
        if (nl < 12) {
            nl++;
            LogEntries(m, "stream spawn failed: compute-entry table full (CreateComputeEntry "
                "141b448e0 -> -1)");
        }
        int q = 0;
        while (q < 4 && g_q[q].particle)
            q++;
        if (q == 4 || !MakeRoom(m)) {
            Fallback(particle, chr, joint,
                q == 4 ? "retry queue full" : "table full of kept effects - nothing ended");
            return 0;
        }
        g_q[q].particle = particle;
        g_q[q].chr = chr;
        g_q[q].joint = joint;
        g_q[q].until = engine::frame::T60() + 15;   // 0.25 s
        return 1;   // queued (spawns on a following frame): not a failure for the caller
    }

    void RetryTick()
    {
        static int nl;
        for (int q = 0; q < 4; q++) {
            if (!g_q[q].particle)
                continue;
            const uint64_t p = g_q[q].particle, c = g_q[q].chr;
            const char* j = g_q[q].joint;
            const uint64_t r = SpawnRaw(p, c, j);
            if (r && r != ~0ULL) {
                g_q[q].particle = 0;
                if (nl < 20) {
                    nl++;
                    TO1_LOG("[VFX] blood stream %s at %s spawned after the entry came back -> %llx\n",
                        p == kBloodRibbonPulseEff ? "blood-ribbon-pulse-eff" : "blood-ribbon-splurt-eff",
                        j, static_cast<unsigned long long>(r));
                }
            } else if (engine::frame::T60() >= g_q[q].until) {
                g_q[q].particle = 0;
                if (uint8_t* m = Rtmgr())
                    LogEntries(m, "stream still not spawned 0.25 s after ending a holder");
                Fallback(p, c, j, "no compute entry came back");
            }
        }
    }

}
