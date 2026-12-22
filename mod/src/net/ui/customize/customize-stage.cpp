#include "engine/core/math.hpp"
#include "net/ui/customize/customize-stage-internal.hpp"

namespace net::ui::customize::stage {

        bool Sidecar(const char* name, int& cache)
        {
            if (cache < 0)
                cache = engine::exe_side::Exists(name) ? 1 : 0;
            return cache != 0;
        }


        const char* FacName(int fac)
        {
            return (fac & 1) ? "Seraphites" : "WLF";
        }


        bool Valid(uint64_t id)
        {
            return id != 0 && id != ~0ULL;
        }


        bool Alive(const Model& m)
        {
            const auto* p = reinterpret_cast<const engine::types::Process*>(m.proc);
            return m.proc != 0 && m.id != 0 && p
                && engine::ptr::Readable(&p->id, sizeof p->id);
        }


        uint64_t Frame() { return engine::frame::Count(); }


        bool Edge(int vk)
        {
            static std::array<bool, 256> held{};
            const bool down = engine::window::KeyDown(vk);
            const bool rose = down && !held[static_cast<size_t>(vk & 0xff)];
            held[static_cast<size_t>(vk & 0xff)] = down;
            return rose;
        }


        void Notify(const char* text, float secs)
        {
            net::notify::Push(net::notify::NTF_INFO, text, secs);
        }


        void Fade(float in, float hold, float out)
        {
            HUD::FADE_TO_BLACK(in, hold, out, 0.0f);
        }


        template <class F>
        void EachLine(const char* text, F fn)
        {
            if (!text) return;
            const char* p = text;
            while (*p) {
                const char* e = std::strchr(p, '\n');
                const size_t n = e ? static_cast<size_t>(e - p) : std::strlen(p);
                char line[256];
                const size_t cap = std::min(n, sizeof line - 1);
                std::memcpy(line, p, cap);
                line[cap] = 0;
                if (cap) fn(line);
                if (!e) break;
                p = e + 1;
            }
        }


        void MergeLayout(Layout& dst, const Layout& src)
        {
            if (src.scene < 1 || src.scene > kScenes) return;
            if (src.model[0]) {
                dst.scene = src.scene;
                dst.model[0] = true;
                dst.mv[0] = src.mv[0];
            }
            if (src.model[1]) {
                dst.scene = src.scene;
                dst.model[1] = true;
                dst.mv[1] = src.mv[1];
            }
            if (src.camera) {
                dst.scene = src.scene;
                dst.camera = true;
                dst.cv = src.cv;
            }
            for (int i = 0; i < 3; ++i)
                if (src.light[i]) {
                    dst.scene = src.scene;
                    dst.light[i] = true;
                    dst.lv[i] = src.lv[i];
                }
        }


        void ReadFile(uint64_t now)
        {
            if (now < g.fileAt) return;
            g.fileAt = now + kFilePollMs;

            FILE* f = engine::exe_side::Open("t2r-no-customize-stage.txt", "r");
            g.off = f != nullptr;
            if (f) std::fclose(f);

            if (!g.builtIn) {
                g.builtIn = true;
                EachLine(kShippedLayout, [](const char* line) {
                    ParseStageLine(line, g.tuning);
                    Layout tmp;
                    if (ParseLayoutLine(line, tmp)) {
                        const int sc = tmp.scene;
                        if (sc >= 1 && sc <= kScenes) MergeLayout(g.ab[sc], tmp);
                    }
                });
            }

            f = engine::exe_side::Open("t2r-cz-stage.txt", "r");
            if (!f) return;
            for (Layout& l : g.abFile) l = Layout{};
            char line[256];
            while (std::fgets(line, sizeof line, f)) {
                Layout tmp;
                if (ParseLayoutLine(line, tmp)) {
                    const int sc = tmp.scene;
                    if (sc >= 1 && sc <= kScenes) MergeLayout(g.abFile[sc], tmp);
                    continue;
                }
                ParseStageLine(line, g.tuning);
            }
            std::fclose(f);
            // A scene the file lays out completely wins over the compiled-in one.
            for (int sc = 1; sc <= kScenes; ++sc)
                if (g.abFile[sc].Complete(sc)) g.ab[sc] = g.abFile[sc];
        }


        bool PlayerLoc(Vector3& out)
        {
            float packed[8] = {};
            if (!engine::transform::ProcessWorld(engine::local_player::Ptr(), packed)) return false;
            out = Vector3{packed[0], packed[1], packed[2]};
            return ::engine::math::IsFinite(out.x) && ::engine::math::IsFinite(out.y) && ::engine::math::IsFinite(out.z);
        }


        bool SpotFor(int sc, Spot& out)
        {
            if (sc < 1 || sc > kScenes) return false;
            if (g.ab[sc].Complete(sc)) {
                out = Spot{g.ab[sc].mv[0].pos, g.ab[sc].cv.yaw};
                return true;
            }
            if (g.tuning.spot[sc].yaw < 900.0f) {
                out = g.tuning.spot[sc];
                return true;
            }
            // The hidden menu player's spot, read ONCE per scene per visit. The
            // ext's MS_POSE view directions are used to recover the scene yaw.
            if (g.lspotScene != sc) {
                Vector3 here;
                if (!PlayerLoc(here)) return false;
                static const float pose[2][6] = {
                    {-26.72f, -5.21f, 1036.27f, -44.42f, -1.07f, 1027.95f},
                    {272.87f, 18.17f, 52.01f, 253.20f, 19.26f, 48.56f}};
                const float* d = pose[sc - 1];
                const float fx = d[3] - d[0], fz = d[5] - d[2];
                if (fx * fx + fz * fz < 1e-6f) return false;
                g.lspot = Spot{here, std::atan2(fx, fz) / kRad};
                g.lspotScene = sc;
            }
            out = g.lspot;
            return true;
        }


        void Derive(int sc)
        {
            Spot spot;
            SpotFor(sc, spot);
            const bool abs = g.ab[sc].Complete(sc);
            Vector3 cam, front, back;
            if (abs) {
                cam = g.ab[sc].cv.pos;
                front = g.ab[sc].mv[0].pos;
                g.camYawDeg = g.ab[sc].cv.yaw;
                g.derived.pitch = g.ab[sc].cv.pitch;
                g.derived.fov = g.ab[sc].cv.fov;
                g.derived.frontRest = g.ab[sc].mv[0].yaw * kRad;
                if (g.ab[sc].model[1]) {
                    back = g.ab[sc].mv[1].pos;
                    g.derived.backRest = g.ab[sc].mv[1].yaw * kRad;
                } else {
                    // Only the front model was laid out: keep the absolute
                    // camera / front place, derive the back one from the spot.
                    Vector3 spotCam, spotFront;
                    LayoutFromSpot(spot, spotCam, spotFront, back);
                    g.derived.backRest = FaceYaw(&back.x, &cam.x);
                }
            } else {
                LayoutFromSpot(spot, cam, front, back);
                g.camYawDeg = spot.yaw;
                g.derived.pitch = g.tuning.pitch;
                g.derived.fov = g.tuning.fov;
                g.derived.frontRest = FaceYaw(&front.x, &cam.x);
                g.derived.backRest = FaceYaw(&back.x, &cam.x);
            }
            g.derived.cam = cam;
            g.derived.front = front;
            g.derived.back = back;
            g.derived.yaw = spot.yaw * kRad;
            g.derived.valid = true;
        }


        void WantItems(int fac, int sex, uint8_t* out, uint64_t now)
        {
            std::memcpy(out, GetProfile().it[fac][sex].data(), CZ_NCAT);
            const int cat = EditingCategory();
            if (!PageUp() || EditingFaction() != fac || cat == CZ_SEX
                || cat < 0 || cat >= CZ_NCAT) return;
            const int foc = FocusedKey(fac, sex, cat);
            if (foc != g.pvFoc[fac]) {
                g.pvFoc[fac] = foc;
                g.pvAt[fac] = now;
            }
            if (foc < 0) return;
            const ::net::ui::customize::core::cz_item_t* item =
                ::net::ui::customize::core::Item(fac, sex, cat, foc);
            if (!item || item->tier > 1 || now - g.pvAt[fac] < kPreviewHoldMs) return;
            if (::net::ui::customize::core::ConflictCat(
                    fac, sex, GetProfile().it[fac][sex].data(), cat, foc) >= 0) return;
            out[cat] = static_cast<uint8_t>(foc);
        }


        const char* PoseName(int i)
        {
            const int n = static_cast<int>(std::size(kPoseClips));
            return i < n ? kPoseClips[i] : g.browser.extra[i - n];
        }


        void PoseExtra()
        {
            g.browser.nextra = 0;
            FILE* f = engine::exe_side::Open("t2r-cz-poses.txt", "r");
            if (!f) return;
            char line[128];
            while (g.browser.nextra < 48 && std::fgets(line, sizeof line, f)) {
                char word[48];
                if (std::sscanf(line, " %47s", word) == 1 && word[0] != '#')
                    std::snprintf(g.browser.extra[g.browser.nextra++], 48, "%s", word);
            }
            std::fclose(f);
        }


        void AppendSaved(const char* text)
        {
            FILE* f = engine::exe_side::Open("t2r-cz-stage-saved.txt", "a");
            if (!f) return;
            std::fputs(text, f);
            std::fclose(f);
        }


        void PoseBrowse(engine::menu_input::PadButtonBits pressed, uint64_t now)
        {
            const int dir = Edge(engine::window::kNext) || pressed.right ? 1
                : Edge(engine::window::kPrior) || pressed.left ? -1 : 0;
            const bool other = Edge(engine::window::kHome) || pressed.x;
            const bool save = Edge(engine::window::kEnd) || pressed.y;
            if (other) g.browser.sel = !g.browser.sel;
            Model& m = g.m[g.browser.sel & 1];
            if (!Alive(m)) {
                if (dir || save) Notify("POSE BROWSER: that model is not spawned", 3.0f);
                return;
            }
            const int sx = m.sex == 1 ? 1 : 0;
            const int n = static_cast<int>(std::size(kPoseClips)) + g.browser.nextra;
            if (dir) {
                int i = g.browser.idx[g.browser.sel & 1];
                if (i < 0)
                    for (int k = 0; k < n; ++k)
                        if (std::strcmp(PoseName(k), m.clip) == 0) {
                            i = k;
                            break;
                        }
                int found = -1;
                float len = 0.0f;
                for (int step = 1; step <= n; ++step) {
                    const int base = i < 0 ? (dir > 0 ? -1 : 0) : i;
                    const int k = (base + dir * step + n * 4) % n;
                    const float l = engine::anim::Len(m.id, PoseName(k));
                    if (l > 0.0f) {
                        found = k;
                        len = l;
                        break;
                    }
                }
                if (found < 0) {
                    Notify("POSE BROWSER: no candidate clip is loaded for this body", 4.0f);
                    return;
                }
                int playable = 0, position = 0;
                for (int k = 0; k < n; ++k)
                    if (engine::anim::Len(m.id, PoseName(k)) > 0.0f) {
                        ++playable;
                        if (k <= found) ++position;
                    }
                g.browser.idx[g.browser.sel & 1] = found;
                std::snprintf(m.clip, sizeof m.clip, "%s", PoseName(found));
                m.clipLen = len;
                m.clipTried = 1;
                m.tPose = 0;
                std::snprintf(g.browser.pick[sx], sizeof g.browser.pick[0], "%s", m.clip);
                Place(m, m.pos, m.yaw, now);
                char text[200];
                std::snprintf(text, sizeof text, "%s POSE %d / %d: %s (%.1f s)",
                             FacName(m.fac), position, playable, m.clip, len);
                Notify(text, 6.0f);
            }
            if (save) {
                char text[192];
                std::snprintf(text, sizeof text, "# pose browser: %s model\npose %d %s\n",
                             FacName(m.fac), sx, m.clip[0] ? m.clip : "-");
                AppendSaved(text);
                char msg[160];
                std::snprintf(msg, sizeof msg, "SAVED: pose %d %s (t2r-cz-stage-saved.txt)",
                             sx, m.clip[0] ? m.clip : "-");
                Notify(msg, 4.0f);
            }
        }


        void Off(const char* why, bool fade, uint64_t now)
        {
            if (!g.active) return;
            PlayerGuardOff();
            for (int f = 0; f < 2; ++f) {
                Retire(g.m[f], now);
                if (g.nx[f].tSpawn) Retire(g.nx[f], now);
                g.nx[f] = Model{};
            }
            LightsOff();
            g.lspotScene = 0;
            g.plChk = 0;
            g.active = false;
            g.camReady = false;
            g.drag = false;
            if (g.fc.on) SetFreecam(false, g.derived.cam, g.camYawDeg, "stage off");
            if (fade) Fade(0.0f, 0.12f, 0.35f);
            (void)why;
        }


    void Install(void* gameModule)
    {
        gModule = reinterpret_cast<uintptr_t>(gameModule);
    }

    void KillDrain() { KillDrainImpl(); }

    void Tick(uint64_t now, bool pageUp, int editFac, int currentSide)
    {
        if (g.fcShield > 0) --g.fcShield;
        g.yieldOff = false;
        EnsureCompactionHook();

        GraveTick(now);
        ReadFile(now);

        const int sc = SceneFor(currentSide, editFac);
        g.scene = sc;
        if (!pageUp || g.off || !SceneForFactionIsValid(sc)) {
            Off(!pageUp ? "page left" : g.off ? "t2r-no-customize-stage.txt" : "no faction scene",
                !(pageUp && !g.off), now);
            return;
        }
        Spot spot;
        if (!SpotFor(sc, spot)) {
            Off("no stage spot", true, now);
            return;
        }
        Derive(sc);

        if (!g.active) {
            g.active = true;
            g.openAt = now;
            g.camReady = false;
            g.poseState = 0;
            g.posePaksAt = 0;
            g.pvFoc[0] = g.pvFoc[1] = -1;
            g.pvAt[0] = g.pvAt[1] = 0;
            g.front = editFac & 1;
            g.swapT0 = 0;
            g.userYaw = 0.0f;
            g.drag = false;
            g.zFov = g.zDp = g.zDy = g.zMy = 0.0f;
            g.zMs = 0;
            LightLoad();
            const uint64_t showAt = customize::ShowAt();
            if (!(showAt > now)) Fade(0.18f, 0.25f, 0.45f);
        }
        const uint64_t showAt = customize::ShowAt();
        const uint64_t cutDelay = showAt > now ? 0 : kCamReadyMs;
        if (!g.camReady && now - g.openAt >= cutDelay) {
            g.camReady = true;
            Spawn(g.m[g.front], g.front, g.derived.front,
                 g.derived.frontRest, now);
            Spawn(g.m[!g.front], !g.front, g.derived.back,
                 g.derived.backRest, now);
        }
        if (!g.camReady) return;

        PlayerGuard(now);
        float pose[6] = {g.derived.cam.x, g.derived.cam.y, g.derived.cam.z,
                         g.camYawDeg, g.derived.pitch, g.derived.fov};
        if (!FreecamTick(sc, g.derived.cam, g.derived.yaw / kRad, pose, now))
            ApplyZoom(pose, g.derived.front, g.derived.cam, now);
        WriteCamera(pose);

        // An outfit edit respawns that faction's model in its new look. The
        // replacement waits 40 m above its place until it is posed, then takes
        // the place and the standing model goes to the pool.
        for (int f = 0; f < 2; ++f) {
            Model& m = g.m[f];
            Model& nx = g.nx[f];
            const int sex = Sex(f) < CZ_NSEX ? Sex(f) : 0;
            uint8_t want[CZ_NCAT] = {};
            WantItems(f, sex, want, now);
            const Model& cur = nx.tSpawn ? nx : m;
            const bool changed = cur.sex != sex || std::memcmp(cur.it, want, CZ_NCAT) != 0;
            if (m.tSpawn && !g.swapT0 && !nx.tSpawn && Alive(m) && changed
                && PoolTake(f, sex, want, nx)) {
                // a waiting model wears this exact outfit: bring it back down
            } else if (m.tSpawn && !g.swapT0 && !nx.tSpawn
                && CanSpawn(now, g.spawnMs, KillPending(), Frame() - g.killFrame)
                && GraveRoom()
                && (!Alive(m) || now - m.tSpawn >= kMinLifeMs) && changed) {
                const Vector3 p = m.pos;
                const float y = m.yaw;
                if (!Alive(m)) {
                    Retire(m, now);
                    SpawnIt(m, f, f, sex, want, p, y, now);
                } else {
                    nx = Model{};
                    const Vector3 hidden{m.pos.x, m.pos.y + kHideY, m.pos.z};
                    SpawnIt(nx, m.slot == f ? 2 + f : f, f, sex, want, hidden, m.yaw, now);
                    if (!nx.id) {
                        nx = Model{};
                        std::memcpy(m.it, want, CZ_NCAT);
                        m.sex = static_cast<int>(sex);
                    }
                }
            }
            if (nx.tSpawn) {
                if (!Alive(nx)) {
                    if (now - nx.tSpawn > 3000) nx = Model{};
                } else {
                    NPC::SET_SCRIPT_MODE(nx.id, 2, 1);
                    DC::Call<"npc-disable-perception">(nx.id);
                    DC::Call<"npc-request-dont-attack">(nx.id);
                    DC::Call<"npc-disable-character-collider">(nx.id);
                    Unarm(nx, now);
                    FaceSet(nx, now);
                    Clean(nx, now);
                    if (!nx.clipTried && now - nx.tSpawn > 60) PosePick(nx);
                    if (nx.clipTried) Place(nx, nx.pos, nx.yaw, now);
                    if (nx.clipTried
                        && (now - nx.tSpawn > 1200
                            || (now - nx.tSpawn > 150
                                && (!nx.clip[0]
                                    || (nx.tPose && now - nx.tPose > 60))))) {
                        const Vector3 p = m.pos;
                        const float y = m.yaw;
                        Retire(m, now);
                        m = nx;
                        nx = Model{};
                        m.passive = false;
                        Place(m, p, y, now);
                    }
                }
            }
            Passive(m, now, g.derived.cam);
            if (Alive(m) && !m.clipTried && now - m.tSpawn > kPoseDelayMs) PosePick(m);
        }
        if (g.m[0].tSpawn && g.m[1].tSpawn) {
            PoseData(sc, now);
            PosePaks(now);
        }

        // SWITCH FACTION: both walk one circle around their midpoint, clockwise
        // seen from above, while they keep facing the camera.
        if (editFac != g.front && !g.swapT0) {
            g.swapT0 = now;
            Model& incoming = g.m[!g.front];
            if (g.tuning.swapMode && Alive(incoming)) {
                char was[48];
                std::snprintf(was, sizeof was, "%s", incoming.clip);
                incoming.clipTried = 0;
                PosePick(incoming);
                if (incoming.clip[0] && std::strcmp(was, incoming.clip) != 0) {
                    PosePlay(incoming, incoming.pos, incoming.yaw,
                             static_cast<float>(kRiseMs) / 1000.0f);
                    incoming.tPose = now;
                }
            }
        }
        if (g.swapT0) {
            const uint64_t elapsed = now - g.swapT0;
            g.swap = SwapPositions(g.derived.front, g.derived.back, elapsed,
                                 g.tuning.swapMs, g.tuning.swapDir,
                                 g.tuning.swapMode);
            if (elapsed >= static_cast<uint64_t>(g.tuning.swapMs)) {
                g.front = !g.front;
                g.swapT0 = 0;
                g.userYaw = 0.0f;
                if (g.tuning.swapMode) {
                    for (int f = 0; f < 2; ++f) {
                        Model& m = g.m[f];
                        char was[48];
                        std::snprintf(was, sizeof was, "%s", m.clip);
                        m.clipTried = 0;
                        PosePick(m);
                        if (std::strcmp(was, m.clip) != 0) {
                            m.tPose = 0;
                            m.blendNext = kSwapBlendSecs;
                        }
                    }
                }
            } else {
                const uint64_t rise = g.tuning.swapMode ? kRiseMs : 0;
                Place(g.m[g.front], g.swap.front,
                     FaceYaw(&g.swap.front.x, &g.derived.cam.x), now);
                if (elapsed > rise)
                    Place(g.m[!g.front], g.swap.back,
                         FaceYaw(&g.swap.back.x, &g.derived.cam.x), now);
                Lights(sc, g.derived.cam, g.derived.front, g.derived.back);
                return;
            }
        }

        // Rotate the front model: drag with the left button over its hit area,
        // or the pad triggers. The freecam owns its own look keys.
        float cx = 0.0f, cy = 0.0f;
        const bool lb = !g.fc.on && engine::window::CursorCanvas(&cx, &cy)
            && engine::window::KeyDown(engine::window::kLButton);
        if (lb) {
            if (!g.drag && FrontHovered()) {
                g.drag = true;
                g.dragX = cx;
            } else if (g.drag) {
                g.userYaw += (cx - g.dragX) * 0.25f;
                g.dragX = cx;
            }
        } else {
            g.drag = false;
        }
        if (!g.fc.on) {
            float lt = 0.0f, rt = 0.0f;
            if (engine::menu_input::Triggers(lt, rt))
                g.userYaw += (rt - lt) * 3.0f;
        }
        g.userYaw = WrapDegrees(g.userYaw);
        const float frontYaw = g.derived.frontRest
            + (g.userYaw + g.zMy) * kRad;
        Place(g.m[g.front], g.derived.front, frontYaw, now);
        Place(g.m[!g.front], g.derived.back, g.derived.backRest, now);
        Lights(sc, g.derived.cam, g.derived.front, g.derived.back);
    }

    void Reset()
    {
        const uint64_t now = engine::frame::Ms();
        Off("reset", false, now);
        // Reset is a level-reload safety path: do the removals now, never
        // re-queue them into a queue we are about to clear.
        for (int i = 0; i < kGraveN; ++i) {
            if (g.grave[i].id) KillEntity(g.grave[i].id);
            g.grave[i] = Grave{};
        }
        for (int i = 0; i < kKillQ; ++i) {
            if (g.killQ[i]) KillEntity(g.killQ[i]);
            g.killQ[i] = 0;
            g.killAsked[i] = 0;
        }
        for (Model& m : g.m) m = Model{};
        for (Model& nx : g.nx) nx = Model{};
        g.swapT0 = 0;
        g.skipUntil = 0;
        g.fcShield = 0;
        g.fc.on = false;
        g.scene = 0;
        g.derived = core::Derived{};
        g.swap = SwapFrame{};
    }

    bool Active() { return g.active; }
    bool FreecamActive() { return g.fc.on || g.fcShield > 0; }
    bool Off() { return g.off; }

    const Tuning& TuningState() { return g.tuning; }
    const LightSettings& Lights() { return g.lights; }
    const Layout& SceneLayout(int scene)
    {
        return scene >= 1 && scene <= kScenes ? g.ab[scene] : g.ab[0];
    }
    const core::Derived& Derived() { return g.derived; }
    const SwapFrame& Swap() { return g.swap; }
    uint64_t ModelId(int f)
    {
        return f >= 0 && f < 2 ? g.m[f].id : 0;
    }

    int FrontFaction() { return g.front; }

} // namespace net::ui::customize::stage
