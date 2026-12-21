// net-hooks-melee.cpp - melee attack / damage / target / dispatch hooks
// (split from net-hooks.cpp; ext's melee owners).

#include "log.hpp"            // TO1_LOG must precede net-common.hpp -> engine/script.hpp
#include "net-hooks-internal.hpp"

#include "net-engine.hpp"
#include "net/match/player/net-player.hpp"
#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"

#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/types/attack-info.hpp"
#include "engine/types/melee.hpp"
#include "engine/types/process.hpp"

#include "gameplay/perks/bodyshield.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-sptl.hpp"
#include "gameplay/melee/duel/melee-duel.hpp"
#include "gameplay/melee/env/melee-npcwind.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "gameplay/melee/melee.hpp"
#include "gameplay/melee/take/melee-seq.hpp"
#include "net/protocol/features/wpnbreak.hpp"
#include "net/protocol/features/melee-bridge.hpp"

#include <bit>
#include <cmath>

namespace net::hooks {

    namespace {

        using ::engine::types::AttackInfo;
        using ::engine::types::MeleeController;
        using ::engine::types::MeleeEvent;
        using ::engine::types::MeleeEventData;
        using ::engine::types::MeleeSearch;
        using ::engine::types::MeleeSnapshot;
        using ::engine::types::Process;

        SafetyHookInline g_hkTryAttack;
        char __fastcall hk_TryAttack(
            uintptr_t controller, void* dirVec, void* posVec, void* scalar,
            void* cmdReq, uint64_t sid, uintptr_t processAction, char* outBool,
            char a9, uintptr_t attackList, char a11, uintptr_t moveUniqueId)
        {
            uintptr_t player = controller
                ? reinterpret_cast<uintptr_t>(reinterpret_cast<MeleeController*>(controller)->player) : 0;
            uintptr_t local = NetPlayers::LocalPtr();

            if (player && player == local && net::session::IsRunning()) {
                if (gameplay::melee::BeingExecuted() || PLAYER::IS_IN_STATE(SID("Death")))
                    return 0;
            }

            alignas(16) float lockDir[4] = {};
            alignas(16) float lockStick[4] = {};
            alignas(16) float lockMag[4] = {};
            if (dirVec && player && player == local && net::session::IsRunning()) {
                memcpy(lockDir, dirVec, sizeof(lockDir));
                if (posVec) memcpy(lockStick, posVec, sizeof(lockStick));
                if (scalar) memcpy(lockMag, scalar, sizeof(lockMag));

                if (gameplay::melee::LockOnAttack(player, lockDir, lockStick, lockMag)) {
                    dirVec = lockDir;
                    posVec = lockStick;
                    scalar = lockMag;
                }
            }

            char result = g_hkTryAttack.fastcall<char>(
                controller, dirVec, posVec, scalar, cmdReq, sid,
                processAction, outBool, a9, attackList, a11, moveUniqueId);

            if (result && player && player == local && net::session::IsRunning()) {
                if (StringId64 action = MELEE::GET_CURRENT_MELEE_ACTION(SID("player"))) {
                    net::session::SendEventSid(NEVT_PLAYER_MELEE_ATTACK, action);
                    // Also announce the swing on the ext's 0x97 byte so peers open their dodge
                    // window. Separate wire, does not renumber the mod's own animation event.
                    net::match::melee_bridge::OnLocalMeleeSwing();
                    // ---- local producers for the duel features ----
                    {
                        const uint32_t mySlot = static_cast<uint32_t>(net::session::MySlot());
                        const uint64_t now = static_cast<uint64_t>(::engine::frame::Ms());
                        const int row = gameplay::melee_duel::RowOf(action);
                        // DUEL: our swing engages the nearest enemy and announces ENGAGE + SWING.
                        if (row >= 0)
                            gameplay::melee_duel::NoteLocalSwing(mySlot, row, now);
                        // DUEL SP TIMELINE: our swing starts the attacker half.
                        gameplay::melee_duel_sptl::NoteSwingStart(row, 1.0f);
                        gameplay::melee_duel_sptl::NoteExchangeHalf(mySlot, now, true);
                        // DUEL PARRY: our swing start is a claim candidate.
                        if (row >= 0)
                            gameplay::melee_duel_parry::NoteSwing(mySlot, row, 0, now);
                        // DUEL PIN: an early press before the QTE window burns it.
                        gameplay::melee_duel_pin::EarlyPress(now);
                        // NPC windup tell on our blunt opener.
                        gameplay::melee_npcwind::NoteSwingStart(mySlot, action);
                        // WPNBREAK: our swing start is the break detector's contact stamp.
                        gameplay::wpnbreak::NoteSwing(now);
                    }
                    TO1_LOG("[NET] melee action %llx broadcast\n",
                        static_cast<unsigned long long>(action));
                }
            }
            return result;
        }

        float HalfToFloat(uint16_t h)
        {
            const uint32_t sign = static_cast<uint32_t>(h & 0x8000) << 16;
            const uint32_t exp = (h >> 10) & 0x1F;
            const uint32_t mant = h & 0x3FF;
            if (exp == 0) {
                if (mant == 0) return std::bit_cast<float>(sign);
                float v = static_cast<float>(mant) * (1.0f / 1024.0f) * 5.9604645e-8f * 1024.0f;
                return (sign ? -v : v);
            }
            if (exp == 31) return std::bit_cast<float>(sign | 0x7F800000u | (mant << 13));
            return std::bit_cast<float>(sign | ((exp + 112) << 23) | (mant << 13));
        }

        uint16_t FloatToHalf(float f)
        {
            const uint32_t bits = std::bit_cast<uint32_t>(f);
            const uint32_t sign = (bits >> 16) & 0x8000;
            const int32_t  exp = static_cast<int32_t>((bits >> 23) & 0xFF) - 127 + 15;
            const uint32_t mant = bits & 0x7FFFFF;
            if (exp <= 0) return static_cast<uint16_t>(sign);
            if (exp >= 31) return static_cast<uint16_t>(sign | 0x7BFF);
            return static_cast<uint16_t>(sign | (static_cast<uint32_t>(exp) << 10) | (mant >> 13));
        }

        SafetyHookInline g_hkMeleeDamageRadius;
        void __fastcall hk_MeleeDamageTargetInRadius(uintptr_t action, uintptr_t meleeEvent, uintptr_t target, float radius, float height)
        {
            using namespace gameplay::melee::tuning;

            bool ours = false;
            if (kSubstituteMeleeTarget && action && meleeEvent && net::session::IsConnected()) {
                const uintptr_t local = NetPlayers::LocalPtr();
                ours = local && gameplay::melee::CurrentMeleeActionOf(local) == action;
                if (ours && !target)
                    target = gameplay::melee::SubstituteMeleeTarget(local);
            }

            if (!ours || !target) {
                g_hkMeleeDamageRadius.fastcall<void>(action, meleeEvent, target, radius, height);
                return;
            }

            uint16_t* pRadius = nullptr;
            uint16_t* pHeight = nullptr;
            uint16_t  savedRadius = 0;
            uint16_t  savedHeight = 0;
            auto* ev = reinterpret_cast<MeleeEvent*>(meleeEvent);
            if (MeleeEventData* data = reinterpret_cast<MeleeEventData*>(ev->data)) {
                pRadius = &data->radius;
                pHeight = &data->height;
                savedRadius = *pRadius;
                savedHeight = *pHeight;
                if (kMeleeEventRadiusScale != 1.0f)
                    *pRadius = FloatToHalf(HalfToFloat(savedRadius) * kMeleeEventRadiusScale);
                if (kMeleeEventHeightScale != 1.0f)
                    *pHeight = FloatToHalf(HalfToFloat(savedHeight) * kMeleeEventHeightScale);
                TO1_LOG("[MELEE] damage window: radius %.2f -> %.2f height %.2f -> %.2f\n",
                    HalfToFloat(savedRadius), HalfToFloat(*pRadius),
                    HalfToFloat(savedHeight), HalfToFloat(*pHeight));
            }

            g_hkMeleeDamageRadius.fastcall<void>(action, meleeEvent, target, radius, height);

            if (pRadius) *pRadius = savedRadius;
            if (pHeight) *pHeight = savedHeight;
        }

        SafetyHookInline g_hkStealthAvail;
        void __fastcall hk_StealthAvail(uintptr_t meleeControl, uint8_t* out,
            uintptr_t npc, uint64_t* a4, int a5)
        {
            g_hkStealthAvail.fastcall<void>(meleeControl, out, npc, a4, a5);

            if (!out || !npc) return;
            if (!detail::RemoteByPtr(npc)) return;

            out[16] = 0;
        }

        NetPlayer* RemoteByNpcSid(uint64_t sid)
        {
            if (!sid) return nullptr;
            for (NetPlayer& p : NetPlayers::Remotes())
                if (p.npcSid == sid) return &p;
            return nullptr;
        }

        SafetyHookInline g_hkMeleeTargetFilter;
        char __fastcall hk_MeleeTargetFilter(uintptr_t snapshot, uintptr_t player, void* a3, float a4,
            uint32_t* a5, uint32_t a6, uintptr_t a7, uint32_t* a8, uintptr_t a9, uint32_t* a10,
            uint64_t a11, uint32_t a12)
        {
            if (snapshot > 0x10000) {
                const uint64_t sid = reinterpret_cast<MeleeSnapshot*>(snapshot)->sid;
                if (RemoteByNpcSid(sid) && !gameplay::melee::MeleeTargetExempt(sid))
                    return 0;
            }

            return g_hkMeleeTargetFilter.fastcall<char>(snapshot, player, a3, a4, a5, a6, a7, a8,
                a9, a10, a11, a12);
        }

        SafetyHookInline g_hkFindMeleeMove;
        bool __fastcall hk_FindMeleeMove(uintptr_t searchPtr, uintptr_t start)
        {
            if (searchPtr) {
                auto* search = reinterpret_cast<MeleeSearch*>(searchPtr);
                using SetFn = uintptr_t(__fastcall*)(uintptr_t);
                static const auto getAttackerSet =
                    ::engine::exe::Function<SetFn>(::engine::addresses::kMeleeSearchAttackerSet);
                static const auto getProcess =
                    ::engine::exe::Function<SetFn>(::engine::addresses::kMeleeSearchProcess);
                const uintptr_t attacker = getAttackerSet(reinterpret_cast<uintptr_t>(search->charSets));
                if (attacker && !getProcess(attacker)) {
                    const char* context = search->debugContext;
                    TO1_LOG("[MELEE] FindMeleeMove denied: attacker set has no live process (%s)\n",
                        context ? context : "?");
                    return false;
                }
            }
            return g_hkFindMeleeMove.fastcall<bool>(searchPtr, start);
        }

        SafetyHookInline g_hkMeleeEventScript;
        char __fastcall hk_MeleeEventScript(uintptr_t action, uint32_t a2, uintptr_t evt, float a4)
        {
            if (action) {
                using GetAttackerFn = uintptr_t(__fastcall*)(uintptr_t);
                const auto getAttacker =
                    ::engine::exe::Function<GetAttackerFn>(::engine::addresses::kMeleeEventAttacker);
                const uintptr_t attacker = getAttacker(action);
                if (NetPlayer* atk = attacker ? detail::RemoteByPtr(attacker) : nullptr) {
                    if (!atk->EngineOwned()) {
                        static bool logged = false;
                        if (!logged) {
                            logged = true;
                            TO1_LOG("[MELEE] melee-event script denied: attacker is a puppet\n");
                        }
                        return 0;
                    }
                }
            }

            return g_hkMeleeEventScript.fastcall<char>(action, a2, evt, a4);
        }

        SafetyHookInline g_hkAttackDispatch;
        __int64 __fastcall hk_AttackDispatch(uintptr_t attackInfoPtr, uintptr_t victim)
        {
            if (detail::DeathBlowVictimIs(victim))
                return g_hkAttackDispatch.fastcall<__int64>(attackInfoPtr, victim);

            if (attackInfoPtr && victim && net::session::IsConnected()) {
                auto* ai = reinterpret_cast<AttackInfo*>(attackInfoPtr);
                if (ai->kind == gameplay::melee::tuning::kAttackKindMelee) {
                    const uintptr_t local = NetPlayers::LocalPtr();
                    const uintptr_t attacker = detail::AttackerFromAttackInfo(attackInfoPtr);

                    const float realDamage = ai->damage;

                    NetPlayer* victimPuppet = detail::RemoteByPtr(victim);
                    if (victimPuppet && victimPuppet->EngineReleasing())
                        victimPuppet = nullptr;   // released: the move own damage must land
                    if (NetPlayer* puppet = victimPuppet) {
                        TO1_LOG("[MELEE] swing landed on puppet \"%s\" (attacker=%llx local=%llx engineDmg=%.1f)\n",
                            puppet->name, static_cast<unsigned long long>(attacker),
                            static_cast<unsigned long long>(local), realDamage);

                        if (local && attacker == local) {
                            if (NetPlayers::SlotIsFriendly(puppet->netSlot) &&
                                !gameplay::perks::bodyshield::FriendlyFireAllowed(puppet->netSlot))
                                return 0;

                            // The finisher deals its own (instantly lethal) damage as it plays.
                            // Reporting that as an ordinary hit would kill the victim mid-animation,
                            // so swallow every hit the execution itself lands. The kill comes back
                            // as the victim's own confirmed death once their half of the move ends.
                            if (gameplay::melee::ExecutionTargetSlot() == puppet->netSlot) {
                                TO1_LOG("[MELEE] execution damage on \"%s\" swallowed (%.1f)\n",
                                    puppet->name, realDamage);
                            }
                            else {
                                uint64_t weapon = net::engine::GetPlayerWeaponId(local);
                                if (!weapon) weapon = ai->weapon;

                                const bool engineFinisher =
                                    realDamage > gameplay::melee::tuning::kMeleeDamageMax;

                                float damage;
                                if (engineFinisher) {
                                    const float ownerHp = puppet->State().health;
                                    damage = (ownerHp > 0.0f && ownerHp < 1.0e6f) ? ownerHp : 100.0f;
                                }
                                else {
                                    damage = gameplay::melee::ResolveMeleeDamage(realDamage);
                                }

                                const bool wouldBeLethal = engineFinisher ||
                                    puppet->ledger.WouldBeLethal(damage, puppet->State().health);

                                if (wouldBeLethal) {
                                    const bool claimed =
                                        gameplay::melee::QueueExecution(*puppet, weapon, damage);
                                    if (!claimed) {
                                        TO1_LOG("[MELEE] lethal swing on \"%s\" dropped -- no claim available\n",
                                            puppet->name);
                                    }
                                    gameplay::melee::PlayLocalHitFeedback(*puppet, true);
                                }
                                else {
                                    const bool lethal =
                                        detail::ReportLocalHitOnPuppet(*puppet, weapon, 0, damage, false);
                                    gameplay::melee::PlayLocalHitFeedback(*puppet, lethal);
                                }
                            }
                        }

                        if (gameplay::melee::tuning::kSuppressLocalPuppetMeleeDamage)
                            ai->damage = 0.0f;
                        const __int64 r = g_hkAttackDispatch.fastcall<__int64>(attackInfoPtr, victim);
                        ai->damage = realDamage;
                        return r;
                    }

                    if (NetPlayer* atk = (local && victim == local && attacker != local)
                        ? detail::RemoteByPtr(attacker) : nullptr) {
                        if (gameplay::melee::BeingExecutedBy(atk->netSlot)) {
                            TO1_LOG("[MELEE] finisher damage from slot%d allowed through (%.1f)\n",
                                atk->netSlot, realDamage);
                        }
                        else {
                            TO1_LOG("[MELEE] replayed swing landed on us (engineDmg=%.1f)%s\n", realDamage,
                                gameplay::melee::tuning::kSuppressReplayedSwingDamage ? " -> suppressed" : "");
                            if (gameplay::melee::tuning::kSuppressReplayedSwingDamage)
                                return 0;
                        }
                    }
                }
            }
            return g_hkAttackDispatch.fastcall<__int64>(attackInfoPtr, victim);
        }

    } // namespace

    void EnsureStealthDenyHook()
    {
        static bool tried = false;
        if (tried || g_hkStealthAvail) return;

        const uintptr_t player = NetPlayers::LocalPtr();
        if (!player) return;
        auto* ctrl = reinterpret_cast<MeleeController*>(
            reinterpret_cast<::engine::types::Player*>(player)->meleeController);
        if (!ctrl || !ctrl->vtable) return;
        void* fn = reinterpret_cast<void*>(ctrl->vtable->stealthAvail);
        if (!fn) return;

        tried = true;
        g_hkStealthAvail = safetyhook::create_inline(fn, reinterpret_cast<void*>(hk_StealthAvail));
        TO1_LOG("[MELEE] stealth-availability hook at %p -> %s\n", fn,
            g_hkStealthAvail ? "installed" : "FAILED");
    }

    void InstallMeleeHooks()
    {
        g_hkTryAttack = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookTryAttack),
            reinterpret_cast<void*>(hk_TryAttack));
        g_hkMeleeTargetFilter = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookMeleeTargetFilter),
            reinterpret_cast<void*>(hk_MeleeTargetFilter));
        g_hkMeleeEventScript = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookMeleeEventScript),
            reinterpret_cast<void*>(hk_MeleeEventScript));
        g_hkFindMeleeMove = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kHookFindMeleeMove),
            reinterpret_cast<void*>(hk_FindMeleeMove));
        if (!g_hkFindMeleeMove)
            TO1_LOG("[HOOKS][BUG] FindMeleeMove hook install FAILED\n");

        g_hkAttackDispatch = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kAttackInfoFire),
            reinterpret_cast<void*>(hk_AttackDispatch));
        g_hkMeleeDamageRadius = safetyhook::create_inline(
            ::engine::exe::At(::engine::addresses::kMeleeDamageTargetInRadius),
            reinterpret_cast<void*>(hk_MeleeDamageTargetInRadius));

        if (!g_hkTryAttack || !g_hkMeleeTargetFilter || !g_hkMeleeEventScript ||
            !g_hkAttackDispatch || !g_hkMeleeDamageRadius)
            TO1_LOG("[HOOKS][BUG] melee hook install FAILED: tryAtk=%d filter=%d evtScript=%d dispatch=%d dmgRadius=%d\n",
                g_hkTryAttack ? 1 : 0, g_hkMeleeTargetFilter ? 1 : 0, g_hkMeleeEventScript ? 1 : 0,
                g_hkAttackDispatch ? 1 : 0, g_hkMeleeDamageRadius ? 1 : 0);
    }

    void RemoveMeleeHooks()
    {
        g_hkTryAttack.reset();
        g_hkAttackDispatch.reset();
        g_hkMeleeDamageRadius.reset();
        g_hkMeleeTargetFilter.reset();
        g_hkMeleeEventScript.reset();
        g_hkFindMeleeMove.reset();
    }

} // namespace net::hooks
