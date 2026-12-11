// The worn / held bag state of the TAB hand-off: part table, spinlock and the
// snapshot / hide / show swap (ext BpWornSnapshot / BpWornOff / BpWornOn).

#include "backpack-worn.hpp"

#include "engine/character/armor-rig.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/object.hpp"
#include "log.hpp"

#include <windows.h>

#include <cstring>

namespace engine::backpack_prop {

    namespace {

        // Every worn bag part of every pool look (originals, player-style rigged copies,
        // armour twins' pulled copies). The engine's enter / leave hide / show only the look's
        // ORIGINAL bag sid; the copies are ours to switch on the same call.
        const char* const kParts[] = {
            "scar-male-backpack", "scar-t2r-bp-rigged", "scar-t2r-bp-armour",
            "militia-male-backpack-05", "militia-male-backpack-08",
            "militia-male-backpack-11", "militia-male-backpack-12",
            "militia-male-backpack-13", "militia-male-backpack-14",
            "militia-t2r-bp-rigged-11", "militia-t2r-bp-rigged-12",
            "militia-t2r-bp-armour-11", "militia-t2r-bp-armour-12",
            "militia-arm1-backpack-05", "militia-arm1-backpack-08",
            "militia-arm1-backpack-13", "militia-arm1-backpack-14",
            "scar-female-backpack", "scar-farm01-backpack",
            "militia-female-backpack-12", "militia-female-backpack-13",
            "militia-farm01-backpack-12", "militia-farm01-backpack-13",
        };
        constexpr int kNparts = static_cast<int>(sizeof kParts / sizeof *kParts);

        uint64_t g_partSid[kNparts];
        uint8_t  g_present[kNparts];
        uint8_t  g_wasVis[kNparts];
        volatile int g_snapOk = 0;

        volatile int      g_hid = 0;          // our worn bag parts are held off (prop is out)
        volatile uint64_t g_hidGen = 0;       // our life at the hide: a new own life voids it
        volatile int      g_wornHidden = 0;   // the armour rig keeps the bag pair off

        volatile LONG     g_lock = 0;

        volatile uint32_t g_nEnter = 0, g_nLeave = 0;
        volatile double   g_tEnter = 0.0, g_tLeave = 0.0;
        volatile int      g_srcEnter = 0, g_srcLeave = 0;

        void Lock()
        {
            while (InterlockedCompareExchange(&g_lock, 1, 0))
                YieldProcessor();
        }

        void Unlock()
        {
            InterlockedExchange(&g_lock, 0);
        }

        StringId64 PartSidLocked(int i)
        {
            if (!g_partSid[i])
                g_partSid[i] = SID(kParts[i]);
            return g_partSid[i];
        }

    } // namespace

    int PartCount() { return kNparts; }

    StringId64 PartSid(int i)
    {
        if (i < 0 || i >= kNparts)
            return 0;
        return PartSidLocked(i);
    }

    bool Hid()          { return g_hid != 0; }
    bool WornHidden()   { return g_wornHidden != 0; }

    uint32_t EnterCount() { return g_nEnter; }
    uint32_t LeaveCount() { return g_nLeave; }
    double   EnterMs()    { return g_tEnter; }
    double   LeaveMs()    { return g_tLeave; }
    int      EnterSrc()   { return g_srcEnter; }
    int      LeaveSrc()   { return g_srcLeave; }

    bool HeldGenOk() { return g_hidGen == LifeId(); }

    void ClearHeld()
    {
        Lock();
        g_hid = 0;
        g_wornHidden = 0;
        Unlock();
    }

    void HideWornNow(uint8_t* me)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc)
            return;
        for (int i = 0; i < kNparts; i++)
            if (g_present[i])
                engine::object::HideMesh(dc, PartSidLocked(i));
    }

    void WornSnapshot(uint8_t* me)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        g_snapOk = 0;
        if (!dc)
            return;
        for (int i = 0; i < kNparts; i++) {
            const int idx = engine::object::MeshIndex(dc, PartSidLocked(i));
            g_present[i] = idx >= 0 ? 1 : 0;
            g_wasVis[i] = (idx >= 0 && !engine::object::MeshHidden(dc, idx)) ? 1 : 0;
        }
        g_snapOk = 1;
    }

    void WornOff(uint8_t* me, int src)
    {
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc || g_hid)
            return;
        if (src != 1) {
            WornSnapshot(me);
            g_snapOk = 0;   // the poll runs after the engine's enter: its own sid is hidden
        }
        for (int i = 0; i < kNparts; i++)
            if (g_present[i])
                engine::object::HideMesh(dc, g_partSid[i]);
        g_hidGen = LifeId();
        g_hid = 1;
        g_wornHidden = 1;
        g_tEnter = engine::frame::NowMs();
        g_srcEnter = src;
        g_nEnter = g_nEnter + 1;
    }

    void WornOn(uint8_t* me, int src)
    {
        if (!g_hid)
            return;
        g_hid = 0;
        g_wornHidden = 0;
        uint8_t* dc = engine::object::DrawControlOfProc(reinterpret_cast<uintptr_t>(me));
        if (!dc)
            return;
        uint8_t want[kNparts];
        for (int i = 0; i < kNparts; i++)
            want[i] = (g_present[i] && g_wasVis[i]) ? 1 : 0;
        // The armour rig's pushed / original pair wins where it is live: a copy bought in the
        // menu shows after the leave, not the part that was on at the enter (ext BpWornOn).
        const int li = armor_rig::OwnLook();
        const int rig = li >= 0 && li < armor_rig::kRigN
            && armor_rig::OwnProbed() && armor_rig::OwnFail() < 3;
        if (rig)
            for (int k = 0; k < armor_rig::kBodyN; k++) {
                const armor_rig::BodyPair* b = armor_rig::BodyAt(armor_rig::kUs, li, k);
                if (!b || !b->orig || !armor_rig::OwnBodyOk(k))
                    continue;
                const int on = (armor_rig::OwnWant() & b->mask) != 0;
                for (int i = 0; i < kNparts; i++) {
                    if (!g_present[i])
                        continue;
                    if (std::strcmp(kParts[i], b->copy) == 0)
                        want[i] = static_cast<uint8_t>(on);
                    else if (std::strcmp(kParts[i], b->orig) == 0)
                        want[i] = static_cast<uint8_t>(!on);
                }
            }
        for (int i = 0; i < kNparts; i++) {
            if (!g_present[i])
                continue;
            if (want[i])
                engine::object::ShowMesh(dc, g_partSid[i]);
            else if (rig || g_snapOk)
                engine::object::HideMesh(dc, g_partSid[i]);   // the engine's leave shows the original even when the twin's copy is worn
            // (no snapshot and no rig: what was on is unknown for the engine's own sid -- its
            // leave already showed it, left as is)
        }
        g_tLeave = engine::frame::NowMs();
        g_srcLeave = src;
        g_nLeave = g_nLeave + 1;
    }

    void ReapplyRig()
    {
        // ext BpReapplyRig: re-apply the armour rig's pushed / original pair of every body part
        // of our own twin from its last mask. A no-op while the rig is unprobed (the armour-visual
        // driver is not ported, so this stays inert).
        const int li = armor_rig::OwnLook();
        if (li < 0 || li >= armor_rig::kRigN || !armor_rig::OwnProbed()
            || armor_rig::OwnFail() >= 3)
            return;
        armor_rig::BodyApply(armor_rig::kUs, SID("player"), li, armor_rig::OwnWant(),
            armor_rig::OwnBodyOkArr());
    }

    namespace worn {

        void SnapshotIfNeeded(uint8_t* me)
        {
            Lock();
            if (!g_hid)
                WornSnapshot(me);
            Unlock();
        }

        void Hide(uint8_t* me)
        {
            Lock();
            WornOff(me, 1);
            Unlock();
        }

        void Show(uint8_t* me)
        {
            Lock();
            WornOn(me, 1);
            Unlock();
        }

        void Reset()
        {
            Lock();
            g_hid = 0;
            g_hidGen = 0;
            g_wornHidden = 0;
            g_snapOk = 0;
            for (int i = 0; i < kNparts; i++) {
                g_present[i] = 0;
                g_wasVis[i] = 0;
            }
            g_nEnter = 0;
            g_nLeave = 0;
            g_tEnter = 0.0;
            g_tLeave = 0.0;
            g_srcEnter = 0;
            g_srcLeave = 0;
            Unlock();
        }

    } // namespace worn

} // namespace engine::backpack_prop
