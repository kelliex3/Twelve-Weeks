#include "net/match/melee/melee-pullout-bridge-internal.hpp"

namespace net::match::melee_pullout_bridge::detail {


        bool PickDragClips(uint64_t attEnt, uint64_t vicEnt, bool& ellie) noexcept
        {
            for (int i = 0; i < 2; ++i)
                if (engine::anim::Len(attEnt, kDragClips[i].att) > 0.0f &&
                    engine::anim::Len(vicEnt, kDragClips[i].vic) > 0.0f) {
                    ellie = i != 0;
                    return true;
                }
            return false;
        }

        void PlayPair(const PairClips& clips, float blend)
        {
            if (gPair.slot < 0 || gPair.slot >= kMaxNetPlayers)
                return;
            const uint64_t npc = NetPlayers::BySlot(gPair.slot).npcSid;
            const uint64_t attEnt = gPair.role == 1 ? SID("player") : npc;
            const uint64_t vicEnt = gPair.role == 1 ? npc : SID("player");
            engine::anim::AnimateFrom(attEnt, clips.att, blend, 0.0f);
            engine::anim::AnimateFrom(vicEnt, clips.vic, blend, 0.0f);
        }

        void StartPair(int role, int slot, uint8_t id, uint64_t uid, float vicYaw)
        {
            if (!NativeOwner() || !PeerValid(slot))
                return;
            const uint64_t npc = NetPlayers::BySlot(slot).npcSid;
            const uint64_t attEnt = role == 1 ? SID("player") : npc;
            const uint64_t vicEnt = role == 1 ? npc : SID("player");
            bool ellie = false;
            if (!PickDragClips(attEnt, vicEnt, ellie))
                return;         // clips absent on this build: no fake pair
            gPair = Pair{};
            gPair.on = true;
            gPair.role = role;
            gPair.slot = slot;
            gPair.id = id;
            gPair.uid = uid;
            gPair.ellie = ellie;
            gPair.vicYaw = vicYaw;
            PlayPair(kDragClips[ellie ? 1 : 0], 0.5f);
            const int attSlot = role == 1 ? static_cast<int>(net::session::MySlot()) : slot;
            const int vicSlot = role == 1 ? slot : static_cast<int>(net::session::MySlot());
            if (role == 1)
                net::anim::paired::BeginPulloutAttacker(
                    attSlot, vicSlot, npc, uid, SID(kDragMove[ellie ? 1 : 0]));
            else
                net::anim::paired::BeginPulloutVictim(
                    attSlot, vicSlot, npc, uid, SID(kDragMove[ellie ? 1 : 0]));
        }

        void SwapPair(bool counter)
        {
            if (!gPair.on)
                return;
            const int i = gPair.ellie ? 1 : 0;
            PlayPair(counter ? kOkClips[i] : kFailClips[i], 0.3f);
            gPair.outcome = true;
            gPair.uid++;
            const int attSlot = gPair.role == 1
                ? static_cast<int>(net::session::MySlot()) : gPair.slot;
            const int vicSlot = gPair.role == 1
                ? gPair.slot : static_cast<int>(net::session::MySlot());
            const uint64_t npc = NetPlayers::BySlot(gPair.slot).npcSid;
            const char* move = counter ? kOkMove[i] : kFailMove[i];
            if (gPair.role == 1)
                net::anim::paired::BeginPulloutAttacker(
                    attSlot, vicSlot, npc, gPair.uid, SID(move));
            else
                net::anim::paired::BeginPulloutVictim(
                    attSlot, vicSlot, npc, gPair.uid, SID(move));
        }

        void StopPair(bool aborted)
        {
            if (!gPair.on)
                return;
            if (net::anim::paired::Get().kind == net::anim::paired::kCtxdown)
                net::anim::paired::End(aborted);
            gPair = Pair{};
        }

        void TickPairPlacement()
        {
            if (!gPair.on)
                return;
            if (!NativeOwner() || !PeerValid(gPair.slot) ||
                engine::local_player::Health() <= 0.0f || downed::IsDown()) {
                StopPair(true);
                return;
            }

            float root[3];
            float yaw = gPair.vicYaw;
            if (gPair.role == 2) {
                const Transform me = LOCATOR::GET_TRANSFORM(SID("player"));
                root[0] = me.Position.x;
                root[1] = me.Position.y;
                root[2] = me.Position.z;
                yaw = YawFromQuat(me.Rotation);
            }
            else {
                const NetPlayer& p = NetPlayers::BySlot(gPair.slot);
                root[0] = p.stateNew.posX;
                root[1] = p.stateNew.posY;
                root[2] = p.stateNew.posZ;
            }
            const core::PairPose pose = core::PulloutPairPose(root, yaw);
            const Quaternion facing{
                0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
            const Vector3 attPos{ pose.attPos[0], pose.attPos[1], pose.attPos[2] };
            const Vector3 vicPos{ pose.vicPos[0], pose.vicPos[1], pose.vicPos[2] };
            const uintptr_t npc = NetPlayers::BySlot(gPair.slot).npcSid;

            if (gPair.role == 1) {
                LOCATOR::SET_OBJECT_LOCATOR(
                    SID("player"), MEMORY::ALLOC_BOUND_FRAME(attPos, facing));
                net::hooks::PuppetTeleportScope allow;
                NPC::TELEPORT_TO(
                    npc, MEMORY::ALLOC_BOUND_FRAME(vicPos, facing));
            }
            else {
                LOCATOR::SET_OBJECT_LOCATOR(
                    SID("player"), MEMORY::ALLOC_BOUND_FRAME(vicPos, facing));
                net::hooks::PuppetTeleportScope allow;
                NPC::TELEPORT_TO(
                    npc, MEMORY::ALLOC_BOUND_FRAME(attPos, facing));
            }
        }

} // namespace net::match::melee_pullout_bridge::detail
