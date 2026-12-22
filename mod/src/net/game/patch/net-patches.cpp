#include "net-patches.hpp"
#include "net-protocol.hpp"
#include "net-debug.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/types/material.hpp"
#include "engine/types/process.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <safetyhook.hpp>
#include "engine/core/memory/memory.hpp"

uintptr_t g_base = reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));

namespace {

    // A byte patch at a GAME RVA.
    struct Patch {
        uintptr_t           rva;
        const uint8_t*      bytes;
        size_t              n;
    };

    void ApplyPatch(uintptr_t base, const Patch& p)
    {
        DWORD old; uint8_t* at = reinterpret_cast<uint8_t*>(base + p.rva);
        VirtualProtect(at, p.n, PAGE_EXECUTE_READWRITE, &old);
        memcpy(at, p.bytes, p.n);
        VirtualProtect(at, p.n, old, &old);
    }

} // namespace

void Patch8(uintptr_t base, uint32_t rva, uint8_t val)
{
    DWORD old; uint8_t* p = reinterpret_cast<uint8_t*>(base + rva);
    VirtualProtect(p, 1, PAGE_EXECUTE_READWRITE, &old);
    *p = val;
    VirtualProtect(p, 1, old, &old);
}

namespace net::patch {
    namespace {

        using ::engine::types::ProcessList;
        using ::engine::types::ProcessListNode;

        SafetyHookInline g_hkProcLink, g_hkProcUnlink; // not needed anymore, no longer using players as puppets
        ProcessListNode* g_singletonNode = nullptr;

        __int64 __fastcall hk_ProcLink(__int64 a1, __int64 a2) {
            auto* node = reinterpret_cast<ProcessListNode*>(a2);
            if (node == g_singletonNode && node->process != 0)
                return a1 + static_cast<__int64>(offsetof(ProcessList, head));
            return g_hkProcLink.call<__int64>(a1, a2);
        }

        __int64 __fastcall hk_ProcUnlink(__int64 a1, __int64 a2) {
            auto* node = reinterpret_cast<ProcessListNode*>(a2);
            if (node == g_singletonNode && node->process == 0)
                return 0;
            return g_hkProcUnlink.call<__int64>(a1, a2);
        }

        void GuardProcessListLinks(uintptr_t base) {
            g_singletonNode = reinterpret_cast<ProcessListNode*>(
                base + ::engine::addresses::kPatchProcListSingleton);   // off_14380A398
            g_hkProcLink   = safetyhook::create_inline(
                reinterpret_cast<void*>(base + ::engine::addresses::kPatchProcLink),
                reinterpret_cast<void*>(hk_ProcLink));
            g_hkProcUnlink = safetyhook::create_inline(
                reinterpret_cast<void*>(base + ::engine::addresses::kPatchProcUnlink),
                reinterpret_cast<void*>(hk_ProcUnlink));
        }
    }
}

SafetyHookInline g_hkWidgetFirstChild;
__int64 __fastcall hk_WidgetFirstChild(__int64 a1)
{
    if (!a1) return 0;
    return g_hkWidgetFirstChild.call<__int64>(a1);
}

SafetyHookMid g_hkHudRootGuard;
static void hk_HudRootGuard(SafetyHookContext& ctx)
{
    if (ctx.rax == 0)
        ctx.rip = g_base + ::engine::addresses::kPatchHudRootSkip;
}

SafetyHookInline g_hkRestoreStats;

static char hk_RestoreStats(void* statsState, unsigned int resetType) {
    return 1;   // apply nothing
}

static SafetyHookInline g_hkApplySaveData;
static __int64 __fastcall hk_ApplySaveData(uintptr_t a1, uintptr_t a2, int* a3, unsigned int a4) {
    return 0;   // nothing applied
}

static SafetyHookInline g_hkDrawItem;   // sub_14129D890
static __int64 __fastcall hk_DrawItem(uintptr_t* a1, char a2, uintptr_t a3, uintptr_t a4) {
    if (!a1 || !*a1) return 0;          // null drawable -> skip it
    return g_hkDrawItem.unsafe_fastcall<__int64>(a1, a2, a3, a4);
}

// AddMaterialToQueue fix

namespace net::patch {
    namespace {

        using ::engine::types::MaterialDefEntry;
        using ::engine::types::MaterialRingNode;

        constexpr int kRingMaxNodes  = 64;      // walk bound; real rings are tiny
        constexpr uint32_t kRingMaxParams = 256; // sub_14184C910's reflection copy cap

        SafetyHookMid g_hkMatRing;
        long          g_dRingSevered = 0;

        static bool RingNodeSane(const MaterialRingNode* node, const MaterialDefEntry* defEntry)
        {
            const uintptr_t at = reinterpret_cast<uintptr_t>(node);
            if (!node || (at & 15u)) return false;                  // ring nodes are 16-B aligned
            if (at < 0x10000ull || at > 0x7FFFFFFFFFFFull) return false;
            __try {
                if (node->defEntry != defEntry) return false;
                if (node->paramCount > kRingMaxParams) return false;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
            return true;
        }

        static bool RingIsSane(MaterialRingNode* head, const MaterialDefEntry* defEntry)
        {
            MaterialRingNode* n = head;
            for (int i = 0; i < kRingMaxNodes; ++i) {
                if (!RingNodeSane(n, defEntry)) return false;
                MaterialRingNode* next = nullptr;
                __try { next = n->next; }
                __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
                if (next == head) return true;                        // closed the circle cleanly
                n = next;
            }
            return false;                                             // unterminated -> corrupt
        }

        void hk_MatRingGuard(SafetyHookContext& ctx)
        {
            const uintptr_t defEntry = ctx.r15 + ctx.r14 * 8;
            auto* def = reinterpret_cast<MaterialDefEntry*>(defEntry);
            MaterialRingNode* head = nullptr;
            __try { head = def->ring; }
            __except (EXCEPTION_EXECUTE_HANDLER) { return; }
            if (!head) return;                                        // nothing to walk anyway

            if (!RingIsSane(head, def)) {
                // Sever it. Leaving it linked means every later call re-walks the same dead ring,
                // so this both stops the crash and stops it recurring for this table.
                __try { def->ring = nullptr; }
                __except (EXCEPTION_EXECUTE_HANDLER) { return; }
                if ((++g_dRingSevered % 32) == 1)
                    TO1_LOG("[MATRING] severed a dangling material-param ring (%ld total)\n",
                            g_dRingSevered);
            }
        }
    }
}

namespace net::patch {
    namespace {

        using ::engine::types::MaterialPatchQueue;

        MaterialPatchQueue* g_matQueue = nullptr;
        SafetyHookInline g_hkMatDrain;
        int              g_matPeak = 0;

        void* hk_MatDrain(uintptr_t frameParams)
        {
            if (g_matQueue) {
                const int n = static_cast<int>(g_matQueue->count);
                if (n > g_matPeak) {
                    g_matPeak = n;
                    if (n >= 256)
                        TO1_LOG("[MATQ] material-patch queue high-water %d/512\n", n);
                }
            }
            return g_hkMatDrain.unsafe_fastcall<void*>(frameParams);
        }

        void ClampMaterialPatchQueue(uintptr_t base)
        {
            static constexpr uint8_t kSite1[] = { 0x41, 0xBA, 0xFF, 0x01, 0x00, 0x00, 0xEB, 0x7D };
            static constexpr uint8_t kSite2[] = { 0xB9, 0xFF, 0x01, 0x00, 0x00, 0xEB, 0x7E, 0x90 };

            ApplyPatch(base, { ::engine::addresses::kPatchMatAddAssert, kSite1, sizeof(kSite1) });
            ApplyPatch(base, { ::engine::addresses::kPatchMatTblAssert, kSite2, sizeof(kSite2) });

            g_matQueue = reinterpret_cast<MaterialPatchQueue*>(
                base + ::engine::addresses::kPatchMatPatchCount);   // g_numMaterialPatches
            g_hkMatDrain = safetyhook::create_inline(
                reinterpret_cast<void*>(base + ::engine::addresses::kPatchMatDrain), hk_MatDrain);

            TO1_LOG("net-patch: material-patch queue clamped (AddMaterialToQueue assert).\n");
        }
    }

    void FlushMaterialPatchQueue()
    {
        if (g_matQueue && g_matQueue->count) {
            TO1_LOG("[MATQ] flushing %u stale material patches on teardown\n",
                    g_matQueue->count);
            g_matQueue->count = 0;
        }
        g_matPeak = 0;
    }
}

namespace {

    using ::engine::types::OwnerTail;
    using ::engine::types::OwnerVTable;

    SafetyHookMid g_hkOwnerVCall;
    long g_dDeadOwner = 0;

    bool OwnerIsLive(uintptr_t obj)
    {
        if (!obj || (obj & 7u)) return false;
        __try {
            const auto* vt = *reinterpret_cast<OwnerVTable* const*>(obj);
            const uintptr_t vptr = reinterpret_cast<uintptr_t>(vt);
            if (vptr & 7u) return false;
            if (vptr <= g_base || vptr >= g_base + ::engine::addresses::kPatchImageEnd) return false;

            const uintptr_t fn = vt->slot30;
            if (fn == g_base + ::engine::addresses::kPatchPurecall) return false;
            if (fn < g_base + ::engine::addresses::kPatchTextBegin) return false;
            if (fn >= g_base + ::engine::addresses::kPatchTextEnd)  return false;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
        return true;
    }

    void hk_OwnerVCallGuard(SafetyHookContext& ctx)
    {
        if (OwnerIsLive(ctx.r15)) return;
        ctx.rip = g_base + ::engine::addresses::kPatchOwnerNull;
    }

    SafetyHookInline g_hkPurecall;
    SafetyHookMid g_hkOwnerTail;

    static uintptr_t hk_Purecall()
    {
        return 0;
    }

    void hk_OwnerTailGuard(SafetyHookContext& ctx)
    {
        if (OwnerIsLive(ctx.r15)) return;
        __try { reinterpret_cast<OwnerTail*>(ctx.rsi)->field98 = 0; }
        __except (EXCEPTION_EXECUTE_HANDLER) {}
        ctx.rip = g_base + ::engine::addresses::kPatchOwnerTailEnd;
    }

} // namespace

extern "C" void NetPatch() {
    using namespace net::patch;

    GuardProcessListLinks(g_base);
    ClampMaterialPatchQueue(g_base); // AddMaterialToQueue assert on leaving a match (see the block above)
    g_hkMatRing = safetyhook::create_mid(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchMatRingLoad), hk_MatRingGuard);

    g_hkWidgetFirstChild = safetyhook::create_inline(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchWidgetFirstChild),
        reinterpret_cast<void*>(hk_WidgetFirstChild)); // untested. HUD2::Root is momentarily returning null causing the crash, this should fix it. ------ no longer needed since using NPCs as clients
    g_hkHudRootGuard = safetyhook::create_mid(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchHudRootSite), hk_HudRootGuard);

    // Increase level defs (pak68.txt)
    Utility::memory::StaticMemoryMapPatch(MemoryMapId::ALLOCATION_LEVEL_DEFS, 4608000ull + 4ull * 1024 * 1024);
    Utility::memory::StaticMemoryMapPatch(MemoryMapId::ALLOCATION_APP_CPU_UNACCOUNTED, 7557120ull - 4ull * 1024 * 1024);
    TO1_LOG("net-patch: Increased ALLOCATION_LEVEL_DEFS, ALLOCATION_APP_CPU_UNACCOUNTED.\n"); // for pak68.txt level defs


    g_hkRestoreStats = safetyhook::create_inline(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchRestoreStats),
        reinterpret_cast<void*>(hk_RestoreStats));
    TO1_LOG("net-patch: Stats hook installed.\n"); // stops player from being applied data from save game

    // another crash fix
    g_hkDrawItem = safetyhook::create_inline(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchDrawItem), hk_DrawItem);

    // block save files
    g_hkApplySaveData = safetyhook::create_inline(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchApplySaveData), hk_ApplySaveData);


    // gui2 crash fix
    g_hkOwnerVCall = safetyhook::create_mid(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchOwnerVCall), hk_OwnerVCallGuard);
    g_hkOwnerTail  = safetyhook::create_mid(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchOwnerTail), hk_OwnerTailGuard);
    g_hkPurecall = safetyhook::create_inline(
        reinterpret_cast<void*>(g_base + ::engine::addresses::kPatchPurecall), reinterpret_cast<void*>(hk_Purecall));
    TO1_LOG("net-patch: gui2 crash fixes applied.\n");

    TO1_LOG("Successfully initialised tlou-ii-mp.\n");
}
