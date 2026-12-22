#include "engine/core/math.hpp"
#include "net/ui/customize/customize-stage-internal.hpp"

namespace net::ui::customize::stage {
    void SpawnAs(Model& m, int slot, int fac, const char* look,
                 const Vector3& pos, float yaw, uint64_t now)
    {
        static char name[32][32], looks[32][0x28];
        static unsigned seq = 0;
        const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(
            pos,
            Quaternion(0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f)));
        if (!bf || bf == ~0ULL) return;
        const unsigned k = seq++ % 32;
        std::snprintf(name[k], sizeof name[k], "t2r-cz-stage-%d-%u", slot, seq);
        std::snprintf(looks[k], sizeof looks[k], "%s", look);
        const uint64_t proc = DC::Call<"c-spawn-npc-debug">(
            bf, reinterpret_cast<uint64_t>(name[k]), reinterpret_cast<uint64_t>(looks[k]),
            ToStringId64(g.tuning.cls[fac]), ToStringId64(g.tuning.arch[fac]),
            0ULL, 0ULL, 0ULL);
        uint64_t id = 0;
        const auto* pp = reinterpret_cast<const engine::types::Process*>(proc);
        if (Valid(proc) && pp && engine::ptr::Readable(&pp->id, sizeof pp->id))
            id = DC::Call<"get-process-user-id">(proc);
        std::snprintf(m.look, sizeof m.look, "%s", look);
        m.slot = slot;
        m.tSpawn = now;
        m.passive = false;
        m.pos = pos;
        m.yaw = yaw;
        m.clip[0] = 0;
        m.clipTried = 0;
        m.tPose = 0;
        m.clipLen = 0.0f;
        m.blendNext = 0.0f;
        m.unarmed = 0;
        m.tFace = m.tClean = m.tEyes = 0;
        m.eyesOn = false;
        g.spawnMs = m.tSpawn;
        if (!Valid(id)) {
            m.proc = m.id = 0;
            return;
        }
        m.proc = proc;
        m.id = id;
    }


    void SpawnIt(Model& m, int slot, int fac, int sex, const uint8_t* it,
                 const Vector3& pos, float yaw, uint64_t now)
    {
        char look[0x28] = "";
        m.fac = fac;
        m.sex = sex;
        std::memcpy(m.it, it, CZ_NCAT);
        m.look[0] = 0;
        m.tSpawn = now;
        g.spawnMs = now;
        if (g.tuning.look[fac][0])
            std::snprintf(look, sizeof look, "%s", g.tuning.look[fac]);
        else if (!compose::SpawnLookItems(engine::armor_rig::kUs, fac, sex, it, look))
            return;
        SpawnAs(m, slot, fac, look, pos, yaw, now);
    }


    void Spawn(Model& m, int fac, const Vector3& pos, float yaw, uint64_t now)
    {
        const int sex = Sex(fac) < CZ_NSEX ? Sex(fac) : 0;
        uint8_t it[CZ_NCAT] = {};
        WantItems(fac, sex, it, now);
        SpawnIt(m, fac, fac, sex, it, pos, yaw, now);
    }


    int SlotOf(const Model& m)
    {
        bool front = (m.fac & 1) == g.front;
        if (g.swapT0) front = !front;
        return front ? 0 : 1;
    }


    const char* SlotClip(const Model& m)
    {
        if (g.scene < 1 || g.scene > kScenes) return "";
        return g.tuning.spose[g.scene][SlotOf(m)];
    }


    float ActorLoaded(const char* actor)
    {
        const StringId64 sid = ToStringId64(actor);
        uint64_t r = DC::Call<"is-actor-loaded?">(sid);
        if (r == ~0ULL) r = DC::Call<"is-actor-loaded">(sid);
        return static_cast<float>(r & 0xff);
    }


    void PoseData(int sc, uint64_t now)
    {
        if (g.poseState == 0) {
            static const char* const actors[] = {
                "rogue-mode-poses", "anim-gen-crowds", "crow-t2",
                "base-male-skel", "base-female-skel"};
            char text[400] = "";
            size_t o = 0;
            for (int i = 0; i < 5; ++i)
                o += static_cast<size_t>(std::snprintf(
                    text + o, sizeof text - o, "%s%s %.2f", i ? ", " : "",
                    actors[i], ActorLoaded(actors[i])));
            const StringId64 level = ToStringId64(sc == 1 ? "to1-menu-wlf" : "to1-menu-ser");
            (void)LEVEL::IS_LOADED(level);
            if (ActorLoaded("rogue-mode-poses") > 0.0f) {
                g.poseState = 3;
                return;
            }
            const uint64_t r = DC::Call<"load-actor">(ToStringId64("rogue-mode-poses"));
            g.poseState = r == ~0ULL ? 4 : 1;
            g.poseT0 = now;
            g.poseAt = now + 500;
            return;
        }
        if (g.poseState != 1 || now < g.poseAt) return;
        g.poseAt = now + 500;
        bool ok = ActorLoaded("rogue-mode-poses") > 0.0f;
        for (int f = 0; f < 2 && !ok; ++f)
            if (Alive(g.m[f]))
                ok = engine::anim::Len(g.m[f].id,
                         g.tuning.pose[g.m[f].sex == 1 ? 1 : 0][0]) > 0.0f;
        if (ok) {
            g.poseState = 2;
            for (int f = 0; f < 2; ++f) {
                g.m[f].clipTried = 0;
                g.m[f].tPose = 0;
            }
        } else if (now - g.poseT0 > 10000) {
            g.poseState = 4;
        }
    }


    void PosePaks(uint64_t now)
    {
        if (now < g.posePaksAt || now - g.openAt > 15000 || g.swapT0) return;
        g.posePaksAt = now + 500;
        for (int f = 0; f < 2; ++f) {
            Model& m = g.m[f];
            const char* sp = Alive(m) && m.clipTried ? SlotClip(m) : "";
            if (sp[0] && std::strcmp(m.clip, sp) != 0
                && !g.browser.pick[m.sex == 1 ? 1 : 0][0]
                && engine::anim::Len(m.id, sp) > 0.0f) {
                m.clipTried = 0;
                m.tPose = 0;
            }
        }
    }


    void PosePick(Model& m)
    {
        if (m.clipTried || !Alive(m)) return;
        m.clipTried = 1;
        m.apo = PoseOffset{};
        const int sx = m.sex == 1 ? 1 : 0;
        if (g.browser.pick[sx][0]) {
            const float len = engine::anim::Len(m.id, g.browser.pick[sx]);
            if (len > 0.0f) {
                std::snprintf(m.clip, sizeof m.clip, "%s", g.browser.pick[sx]);
                m.clipLen = len;
                return;
            }
        }
        const char* sp = SlotClip(m);
        if (sp[0]) {
            const float len = engine::anim::Len(m.id, sp);
            if (len > 0.0f) {
                std::snprintf(m.clip, sizeof m.clip, "%s", sp);
                m.clipLen = len;
                const int slot = SlotOf(m);
                if (g.scene >= 1 && g.scene <= kScenes)
                    m.apo = g.tuning.sapo[g.scene][slot];
                return;
            }
        }
        const char* fp = g.tuning.fpose[m.fac & 1][sx];
        if (fp[0]) {
            const float len = engine::anim::Len(m.id, fp);
            if (len > 0.0f) {
                std::snprintf(m.clip, sizeof m.clip, "%s", fp);
                m.clipLen = len;
                return;
            }
        }
        for (int k = 0; k < 4 && g.tuning.pose[sx][k][0]; ++k) {
            const float len = engine::anim::Len(m.id, g.tuning.pose[sx][k]);
            if (len > 0.0f) {
                std::snprintf(m.clip, sizeof m.clip, "%s", g.tuning.pose[sx][k]);
                m.clipLen = len;
                return;
            }
        }
        m.clip[0] = 0;
        m.clipLen = 0.0f;
    }


    void PosePlay(Model& m, const Vector3& pos, float yaw, float blend)
    {
        float ap7[7] = {};
        ApReference7(pos, yaw, m.apo, g.tuning.poseYaw * kRad, ap7);
        engine::anim::AnimateAt(m.id, m.clip, blend, ap7);
    }


    void Place(Model& m, const Vector3& pos, float yaw, uint64_t now)
    {
        if (!Alive(m)) return;
        const bool same =
            ::engine::math::Abs(pos.x - m.pos.x) + ::engine::math::Abs(pos.y - m.pos.y)
                + ::engine::math::Abs(pos.z - m.pos.z) < 0.002f
            && ::engine::math::Abs(yaw - m.yaw) < 0.002f;
        if (m.clip[0]) {
            const bool lng = m.clipLen > 2.0f;
            const uint64_t hold = lng
                ? static_cast<uint64_t>(m.clipLen * 1000.0f) - 50 : 2000;
            if (same && m.tPose && now - m.tPose < hold) return;
            const float blend = m.tPose && !(lng && same)
                ? 0.0f : (m.blendNext > 0.0f ? m.blendNext : 0.2f);
            PosePlay(m, pos, yaw, blend);
            m.blendNext = 0.0f;
            m.tPose = now;
            m.pos = pos;
            m.yaw = yaw;
            return;
        }
        if (same) return;
        const uint64_t bf = MEMORY::ALLOC_BOUND_FRAME(
            pos,
            Quaternion(0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f)));
        if (!bf || bf == ~0ULL) return;
        DC::Call<"npc-teleport">(m.id, bf);
        m.pos = pos;
        m.yaw = yaw;
    }


    void Unarm(Model& m, uint64_t now)
    {
        if (m.unarmed || !Alive(m) || now - m.tSpawn < kUnarmMs) return;
        NPC::DESTROY_WEAPON(m.id, 0ULL);
        m.unarmed = 1;
    }


    void FaceSet(Model& m, uint64_t now)
    {
        if (!g.tuning.face[0] || g.tuning.face[0] == '-' || !Alive(m)
            || now - m.tSpawn < 150
            || (m.tFace && now - m.tFace < kFaceEveryMs)) return;
        const float secs = kFaceSecs;
        const float fade = m.tFace ? 0.0f : 0.1f;
        const float weight = 1.0f;
        NPC::SET_EMOTION(m.id, ToStringId64(g.tuning.face),
                                    secs, fade, weight);
        m.tFace = now;
    }


    void Clean(Model& m, uint64_t now)
    {
        if (!Alive(m) || (m.tClean && now - m.tClean < kCleanEveryMs)) return;
        DC::Call<"set-character-mud-mask-value">(m.id, 0.0f);
        DC::Call<"set-character-wet-mask-value">(m.id, 0.0f);
        m.tClean = now;
    }


    void Eyes(Model& m, const Vector3& cam, uint64_t now)
    {
        if (!g.tuning.eyes || !Alive(m) || now - m.tSpawn < kEyesDelayMs
            || (m.tEyes && now - m.tEyes < kEyesEveryMs)) return;
        m.tEyes = now;
        float d = WrapRadians(std::atan2(cam.x - m.pos.x, cam.z - m.pos.z) - m.yaw);
        const bool want = ::engine::math::Abs(d) < kEyesDeg * kRad;
        if (want) {
            const uint64_t pt = MEMORY::ALLOC_POINT(cam.x, cam.y, cam.z, 0.0f);
            if (Valid(pt)) DC::Call<"npc-look-at-point">(m.id, pt, kEyesSecs);
        } else if (m.eyesOn) {
            NPC::CLEAR_LOOK_AT(m.id);
        }
        m.eyesOn = want;
    }


    void Passive(Model& m, uint64_t now, const Vector3& cam)
    {
        Unarm(m, now);
        FaceSet(m, now);
        Clean(m, now);
        Eyes(m, cam, now);
        if (!Alive(m) || (now - m.tSpawn >= 1500 && Frame() % 60 != 0)) return;
        NPC::SET_SCRIPT_MODE(m.id, 2, 1);
        DC::Call<"npc-disable-perception">(m.id);
        DC::Call<"npc-request-dont-attack">(m.id);
        if (!m.clip[0]) DC::Call<"npc-stop">(m.id);
        if (!m.passive) {
            DC::Call<"npc-disable-character-collider">(m.id);
            m.passive = true;
        }
    }


    void PlayerGuard(uint64_t now)
    {
        float here[3] = {};
        if (!PlayerLoc(here)) return;
        if (!g.plChk) {
            std::memcpy(&g.pl0, here, sizeof g.pl0);
            g.plChk = now + 1000;
            g.plMoved = false;
        }
        uint64_t best = 0;
        float bd = 1e9f;
        for (int f = 0; f < 2; ++f) {
            if (!Alive(g.m[f])) continue;
            const float dx = g.m[f].pos.x - here[0], dz = g.m[f].pos.z - here[2];
            const float d = dx * dx + dz * dz;
            if (d < bd) {
                bd = d;
                best = g.m[f].id;
            }
        }
        if (best) {
            DC::Call<"player-ignore-object-collision">(best);
            g.ignore = best;
        }
        if (now >= g.plChk) {
            g.plChk = now + 1000;
            const float dx = here[0] - g.pl0.x, dy = here[1] - g.pl0.y;
            const float dz = here[2] - g.pl0.z;
            if (!g.plMoved && dx * dx + dy * dy + dz * dz > 0.09f) g.plMoved = true;
        }
    }


    void PlayerGuardOff()
    {
        if (!g.ignore) return;
        DC::Call<"player-ignore-object-collision">(0ULL);
        g.ignore = 0;
    }

} // namespace net::ui::customize::stage
