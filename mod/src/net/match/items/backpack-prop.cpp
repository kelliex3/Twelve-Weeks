#include "net/match/items/backpack-internal.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"

namespace net::match::backpack::bpdetail {


        uint64_t PuppetHandle(int slot)
        {
            if (slot < 0 || slot >= kMaxNetPlayers)
                return 0;
            return NetPlayers::BySlot(slot).npcSid;
        }

        float OnewayMs(int slot)
        {
            const int ping = (slot >= 0 && slot < kMaxNetPlayers) ? NetPlayers::BySlot(slot).PingMs() : -1;
            return ping > 0 ? static_cast<float>(ping) * 0.5f : kDefaultOnewayMs;
        }

        // ---- the prop's clip names (ext BpPropClipName) -----------------------------------
        const char* PropClipName(int s, int clip, uint64_t prop)
        {
            static char cache[kMaxNetPlayers][core::kStanceN][4][96];
            clip &= 3;
            if (!clip)
                return nullptr;
            const int st = g_bpp[s].cst & 3;
            if (cache[s][st][clip][0])
                return cache[s][st][clip];
            const char* list[8];
            int n = 0;
            static char own[96];
            // The prop's own clip is "<body clip>--backpack"; the -lg- body clips have no
            // --backpack twin, so their prop clip is the plain stance one below.
            if (clip == (g_bpp[s].clip & 3) && g_bpp[s].name
                && std::strlen(g_bpp[s].name) < 80
                && std::strstr(g_bpp[s].name, "-lg-") == nullptr) {
                snprintf(own, sizeof own, "%s--backpack", g_bpp[s].name);
                list[n++] = own;
            }
            const char* fs = kPropClipsFs[st][clip];
            if (!n || std::strcmp(own, fs) != 0)
                list[n++] = fs;
            for (int i = 0; i < 4 && kPropClipsFb[clip][i]; i++)
                if (std::strcmp(kPropClipsFb[clip][i], fs) != 0)
                    list[n++] = kPropClipsFb[clip][i];
            const char* pick = nullptr;
            for (int i = 0; i < n; i++) {
                const float L = ::engine::anim::Len(prop, list[i]);
                TO1_LOG("bp: slot %d prop clip candidate %s: duration %.2f s%s\n",
                    s, list[i], L, L > 0 ? " - USED" : "");
                if (L > 0) {
                    pick = list[i];
                    break;
                }
            }
            if (!pick) {
                pick = list[0];
                TO1_LOG("bp: slot %d no prop clip candidate has a duration - trying %s anyway\n", s, pick);
            }
            snprintf(cache[s][st][clip], sizeof cache[s][st][clip], "%s", pick);
            TO1_LOG("bp: slot %d %s prop clip for the %s %s: %s\n",
                s, core::StanceName(st), core::StanceName(st), kClipName[clip],
                cache[s][st][clip]);
            return cache[s][st][clip];
        }

        // prop clip in step with the puppet's craft clip `clip` at phase ph
        void PropClip(int s, int clip, float ph, float blend)
        {
            if (g_bpp[s].pmode != 1 || !g_bpp[s].prop || !(clip & 3))
                return;
            const char* nm = PropClipName(s, clip, g_bpp[s].prop);
            const uint64_t r = ::engine::anim::AnimateFrom(g_bpp[s].prop, nm, blend, ph);
            static int nl;
            if (nl < 40) {
                nl++;
                TO1_LOG("bp: slot %d bag prop %s from phase %.2f blend %.2f -> %llx\n",
                    s, nm, ph, blend, static_cast<unsigned long long>(r));
            }
        }

        void PropPose(uint64_t o, const float* pos, const float* loc8)
        {
            const float yaw = ::engine::math::YawFromQuat(loc8 + 4);
            const float q[4] = { 0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
            ::engine::object::SetLocator(o, pos, q);
        }

        void PropOnBody(uint64_t o, const float* loc8)
        {
            ::engine::object::SetLocator(o, loc8, loc8 + 4);
        }

        uint64_t SpawnProp(const char* art)
        {
            const uint64_t o = ENTITY::SPAWN_OBJECT(SID(art), SID("SimpleAttachable"));
            return (o && o != ~0ULL) ? o : 0;
        }

        // The hooked call's stack slot: the art id at +0x198.
        struct PickStack {
            uint8_t  reserved000[0x198];
            uint64_t art;              // +0x198
        };
        static_assert(offsetof(PickStack, art) == 0x198);

        void PickHook(SafetyHookContext& ctx)
        {
            // ext BpPick(player, art, ctrl): rcx = [r14+0x118], rdx = [rsp+0x198], r8 = r14.
            if (!ctx.r14
                || !::engine::ptr::Readable(
                    ctx.r14 + offsetof(engine::types::BackpackAnimCtrl, owner),
                    sizeof(engine::types::BackpackAnimCtrl::owner)))
                return;
            auto* stack = reinterpret_cast<PickStack*>(ctx.rsp);
            if (!::engine::ptr::Readable(stack, sizeof *stack))
                return;
            auto* ctrl = reinterpret_cast<engine::types::BackpackAnimCtrl*>(ctx.r14);
            stack->art = BpPick(reinterpret_cast<uint8_t*>(ctrl->owner), stack->art,
                                reinterpret_cast<uint8_t*>(ctx.r14));
        }

        void InstallPickHook()
        {
            if (g_pickState)
                return;
            g_pickState = -1;   // assume failure until proven otherwise
            HMODULE exe = GetModuleHandleW(nullptr);
            if (!exe)
                return;
            // The pinned RVA when its pattern still matches, else the unique match.
            uintptr_t site = 0;
            {
                auto* pinned = reinterpret_cast<uint8_t*>(exe) + engine::addresses::kBackpackPickSite;
                if (engine::scan::Pinned(Patterns::PlayerBackpackAnimCtrl_PickSite,
                                         reinterpret_cast<uintptr_t>(pinned)))
                    site = reinterpret_cast<uintptr_t>(pinned);
                else
                    site = reinterpret_cast<uintptr_t>(engine::scan::Unique(
                        Patterns::PlayerBackpackAnimCtrl_PickSite));
            }
            if (!site) {
                TO1_LOG("bp: backpack prop pick site not found - engine prop spawn off\n");
                return;
            }
            g_pickHook = safetyhook::create_mid(reinterpret_cast<void*>(site + 16), PickHook);
            if (!g_pickHook) {
                TO1_LOG("bp: backpack prop pick hook failed - engine prop spawn off\n");
                return;
            }
            g_pickState = 1;
            TO1_LOG("bp: backpack prop pick hook installed (rva 0x%llX)\n",
                static_cast<unsigned long long>(site - reinterpret_cast<uintptr_t>(exe)));
        }

        bool PickReady()
        {
            InstallPickHook();
            return g_pickState == 1;
        }

        // ext BpSpawnReal: run the engine's own prop spawn on a copy of our controller with the
        // puppet's locator. Returns the prop handle (0 = none) and hands back its process.
        uint64_t SpawnReal(const float* loc8, uint64_t art, uint8_t** procOut)
        {
            if (!PickReady())
                return 0;
            uint8_t* me = ::engine::backpack_prop::Me();
            uint8_t* c = me ? ::engine::backpack_prop::CtrlOf(me) : nullptr;
            if (!c || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(c), 0x1f0))
                return 0;
            alignas(32) static uint8_t cc[0x300];
            std::memcpy(cc, c, 0x1f0);
            auto* ccv = reinterpret_cast<engine::types::BackpackAnimCtrl*>(cc);
            ccv->handleSlot = nullptr;
            ccv->handleId = 0;
            // the ext wrote the single bag-off byte; keep the other three intact
            reinterpret_cast<uint8_t*>(&ccv->active)[0] = 1;
            alignas(32) float lc[8];
            std::memcpy(lc, loc8, 32);
            g_spawnArt = art ? art : SID("backpack-abby");
            using Fn = void(__fastcall*)(void*, const float*);
            reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kBackpackSpawnProp)(cc, lc);
            g_spawnArt = 0;
            auto* slot = reinterpret_cast<engine::types::HandleSlot*>(ccv->handleSlot);
            if (!slot || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(slot), sizeof(engine::types::HandleSlot)))
                return 0;
            auto* proc = slot->process;
            if (!proc || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), 0xd0)
                || proc->id != ccv->handleId)
                return 0;
            if (procOut)
                *procOut = reinterpret_cast<uint8_t*>(proc);
            return proc->objectHandle;
        }

        // ext BpSendMsg2: send a process event, dropping it when the cached process is stale
        // (its handle slot no longer points back at it -- the crash the ext saw at exe+1573557).
        // The 16-byte event target the process event sender takes: the handle
        // slot + the process id.
        struct EventTarget {
            engine::types::HandleSlot* handleSlot;
            uint32_t  id;
            uint32_t  pad;
        };

        void SendMsg2(uint8_t* proc, uint64_t msg, void* arg)
        {
            auto* pr = reinterpret_cast<engine::types::Process*>(proc);
            if (!proc || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), 0xd0))
                return;
            auto* slot = reinterpret_cast<engine::types::HandleSlot*>(pr->handleSlot);
            if (!slot || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(slot), sizeof(engine::types::HandleSlot))
                || slot->process != pr
                || !pr->id) {
                static int nl;
                if (nl < 20) {
                    nl++;
                    TO1_LOG("bp: event %llx to a stale prop process %p dropped (slot %p)\n",
                        static_cast<unsigned long long>(msg),
                        static_cast<void*>(proc), static_cast<void*>(slot));
                }
                return;
            }
            alignas(16) uint8_t z[6][16] = {};
            alignas(16) uint8_t out[0x40] = {};
            EventTarget tgt{ pr->handleSlot, pr->id, 0 };
            using Fn = void*(__fastcall*)(void*, void*, uint64_t, void*, void*, void*, void*, void*);
            reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kProcessEventSender)(
                out, z[0], msg, &tgt, arg ? arg : z[1], z[2], z[3], z[4]);
        }

        // ext BpSendMsg: the no-argument form.
        void SendMsg(uint8_t* proc, uint64_t msg)
        {
            SendMsg2(proc, msg, nullptr);
        }

        // ext BpPropUnparent: the spawn parents the prop to our player; re-send set-parent with
        // a null handle so the prop's per-frame update never reads our backpack state.
        void PropUnparent(uint8_t* proc)
        {
            alignas(16) uint8_t nul[16] = {};
            alignas(16) uint8_t arg[0x20] = {};
            using Fn = void*(__fastcall*)(void*, void*);
            reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kSetParentMsgBuilder)(arg, nul);
            SendMsg2(proc, kMsgSetParent, arg);
        }

        // ext BpPropParentPuppet: the same set-parent message with the puppet as the target, so
        // the prop's state graph is driven by the puppet's clip column.
        int PropParentPuppet(uint8_t* proc, uint64_t puppetH)
        {
            if (!proc || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(proc), 0xd0))
                return 0;
            auto* pp = puppetH
                ? reinterpret_cast<engine::types::Process*>(DcManager::LookupObject(puppetH)) : nullptr;
            if (!pp || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(pp), 0xa0))
                return 0;
            alignas(16) uint8_t arg[0x20] = {};
            EventTarget tgt{ pp->handleSlot, pp->id, 0 };
            using Fn = void*(__fastcall*)(void*, void*);
            reinterpret_cast<Fn>(engine::exe::GameModule() + engine::addresses::kSetParentMsgBuilder)(arg, &tgt);
            SendMsg2(proc, kMsgSetParent, arg);
            return 1;
        }

} // namespace net::match::backpack::bpdetail
