// bot-commands-dump.cpp: DEV test bot - the diagnostic / dump commands
// (posedump / bpstance / cmdcount).
#include "gameplay/dev/bot-commands-internal.hpp"

#include <cstdio>
#include <cstring>

#include "engine/script/script.hpp"
#include "engine/script/entity/object.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/script/entity/joints.hpp"
#include "sid/sid.hpp"

namespace gameplay::bot::cmd {

    int Dump(const Ctx& c)
    {
        if (std::strcmp(c.cmd, "posedump") == 0) {
            // "posedump <tag>" = our body's joint world pos + quat (get-joint-locator) and the held weapon -> t2r-pose-<tag>.json
            char tag[64] = "";
            if (std::sscanf(c.args, "%63s", tag) != 1 || !tag[0]) {
                std::snprintf(c.why, c.wn, "need a tag");
                return -1;
            }
            if (!BotReady()) return c.el > 15000 ? (std::snprintf(c.why, c.wn, "not in a live match"), -1) : 0;
            char fn[96];
            std::snprintf(fn, sizeof fn, "t2r-pose-%s.json", tag);
            FILE* f = std::fopen(fn, "w");
            if (!f) {
                std::snprintf(c.why, c.wn, "cannot write %s", fn);
                return -1;
            }
            const uint64_t wid = engine::backpack_prop::CurrentWeapon();
            uint64_t none = 0;
            const uint64_t aimRaw = PLAYER::IS_AIMING(0, &none);
            const bool aiming = aimRaw != ~0ULL && (aimRaw & 0xff);
            std::fprintf(f, "{"tag": "%s", "weapon_id": "%016llx", "aiming": %d, "joint_format": "x y z qx qy qz qw (world)",\n", tag,
                static_cast<unsigned long long>(wid), aiming ? 1 : 0);
            float lb[16];
            const float* pl = LOCATOR::GET_TRANSFORM(SID("player")).Position.x ? nullptr : nullptr;
            (void)pl;
            const Transform lt = LOCATOR::GET_TRANSFORM(SID("player"));
            std::fprintf(f, " "locator": [%.5f, %.5f, %.5f, %.6f, %.6f, %.6f, %.6f],\n",
                lt.Position.x, lt.Position.y, lt.Position.z, lt.Rotation.x, lt.Rotation.y, lt.Rotation.z, lt.Rotation.w);
            std::fprintf(f, " "joints": {");
            static const char* const PJ[] = { "root","pelvis","spinea","spineb","spinec","spined","neck","heada","headb","jaw","l_clavicle","r_clavicle",
                "l_shoulder","r_shoulder","l_elbow","r_elbow","l_wrist","r_wrist","l_palm","r_palm","l_hand_prop","r_hand_prop","l_hand_prop_attachment",
                "r_hand_prop_attachment","spine_prop","spine_prop_attachment","r_upper_leg","l_upper_leg","r_knee","l_knee","r_ankle","l_ankle","r_ball","l_ball",
                "r_toe","l_toe","r_heel","l_heel","l_thumba","r_thumba","l_thumbb","r_thumbb","l_thumbc","r_thumbc","l_index_meta","r_index_meta","l_indexa",
                "r_indexa","l_indexb","r_indexb","l_indexc","r_indexc","l_middle_meta","r_middle_meta","l_middlea","r_middlea","l_middleb","r_middleb","l_middlec",
                "r_middlec","l_ring_meta","r_ring_meta","l_ringa","r_ringa","l_ringb","r_ringb","l_ringc","r_ringc","l_pinky_meta","r_pinky_meta","l_pinkya",
                "r_pinkya","l_pinkyb","r_pinkyb","l_pinkyc","r_pinkyc","l_eyeball","r_eyeball" };
            int nj = 0;
            for (const char* jn : PJ) {
                float jp[3] = { 0, 0, 0 };
                const bool ok = engine::joints::Position(SID("player"), jn, jp);
                if (!ok) continue;
                if (nj++) std::fprintf(f, ",");
                std::fprintf(f, "\n  "%s": {"pos": [%.5f, %.5f, %.5f], "pos_ok": %d}", jn, jp[0], jp[1], jp[2], ok ? 1 : 0);
            }
            std::fprintf(f, "\n },\n "weapon": {"process": "%016llx"}\n }}\n", static_cast<unsigned long long>(wid));
            std::fclose(f);
            std::snprintf(c.why, c.wn, "posedump %s: %d joints, weapon %016llx, aiming %d", tag, nj, static_cast<unsigned long long>(wid), aiming ? 1 : 0);
            return 1;
        }
        if (std::strcmp(c.cmd, "bpstance") == 0) {
            const uint64_t pr = PLAYER::IS_PRONE(), su = DC::Call<"player-is-supine?">(), cr = PLAYER::IS_CROUCHED();
            std::snprintf(c.why, c.wn, "prone %d supine %d crouched %d",
                pr != ~0ULL && (pr & 0xff), su != ~0ULL && (su & 0xff), cr != ~0ULL && (cr & 0xff));
            return 1;
        }
        if (std::strcmp(c.cmd, "cmdcount") == 0) {
            char nm[40] = "aim";
            int ms = 1000;
            std::sscanf(c.args, "%39s %d", nm, &ms);
            if (g.ph == 0) {
                g.ph = 1;
                g.i0 = 0;
                g.i1 = 0;
            }
            g.i1++;
            if (PADINPUT::JOYPAD_COMMAND_ACTIVE(SID(nm))) g.i0++;
            if (c.el < static_cast<uint64_t>(ms)) return 0;
            std::snprintf(c.why, c.wn, "%s active in %d of %d frames", nm, g.i0, g.i1);
            return 1;
        }
        return kUnhandled;
    }

} // namespace gameplay::bot::cmd
