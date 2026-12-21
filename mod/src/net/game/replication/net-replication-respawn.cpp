#include "net-replication-internal.hpp"

namespace net::replication {
    void EnterElimSpectate()
    {
        auto& L = LocalState();
        if (L.elimSpec) return;
        L.respawnPending = false; // eliminated -> stop re-asking for a grant
        L.elimSpec = true;
        L.elimSpecTime = 0.0f;
        L.specTargetSlot = -1;
        L.specOrphan = 0.0f;
        L.specStuckLogged = false;
        s_specActive = false; // first follow frame snaps
        L.respawnTimer.Clear(); // no respawn to count down to
        L.respawnLastSec = -1;
        net::gui2::SetDeathBannerVisible(false); // no countdown -> no "respawning in N" banner
        net::ui::death_ui::NoteRespawn(false, 0.0f, true);
        net::ui::death_ui::NoteSpectate(-1, nullptr);
        TO1_LOG("[SPEC] out of lives -> teammate spectate\n");
    }

    void ExitElimSpectate()
    {
        auto& L = LocalState();
        if (!L.elimSpec) return;
        L.elimSpec = false;
        L.specTargetSlot = -1;
        L.specOrphan = 0.0f;
        s_specActive = false;
        net::ui::death_ui::NoteRespawn(false, 0.0f, false);
        net::ui::death_ui::NoteSpectate(-1, nullptr);
        // Camera is handed back by simply not calling SET_CAMERA_POSITION any more
        TO1_LOG("[SPEC] leaving teammate spectate\n");
    }

    // match clock broadcast




    uint32_t Ms()
    {
        using namespace std::chrono;
        return static_cast<uint32_t>(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
    }

    void TickPing(float dt)
    {
        s_pingAccum += dt;
        if (s_pingAccum < kPingInterval) return;
        s_pingAccum -= kPingInterval;
        uint16_t hostPing = NetPlayer::kPingUnknown;
        if (!net::session::IsHost()) {
            const int p = NetPlayers::BySlot(0).PingMs();
            if (p >= 0) hostPing = static_cast<uint16_t>(p);
        }
        const PingEvent ping{ Ms(), hostPing, 0 };
        net::session::SendEvent(NEVT_PING, ping);
    }

    void StartRespawnCountdown()
    {
        auto& L = LocalState();
        L.respawnTimer.Start(kRespawnSeconds);
        L.respawnLastSec = L.respawnTimer.Ceil();
        net::gui2::SetDeathBannerVisible(true);
        net::ui::death_ui::NoteRespawn(true, kRespawnSeconds, false);
        TO1_LOG("[NET] death detected — respawning in %.0fs\n", kRespawnSeconds);
    }

    void ApplyRespawnGrant(int slot, uint64_t spawnerSid, int absTeam);

    int LivesForSlot(int slot)
    {
        if (slot < 0 || slot >= kMaxNetPlayers) return -1;
        NetPlayer& pl = NetPlayers::BySlot(slot);
        const int t = TeamOf(pl);
        if (t != 0 && t != 1) return -1;
        return TheMatch().LivesForTeam(t);
    }

    // ---------------------------------------------------------------------------
    // RESPAWN SPAWN-POINT PICKER (host only)
    //
    // Score every spawn point by its distance to the NEAREST living enemy of the player who is
    // respawning, then pick at random from the three that score highest. Furthest-from-danger,
    // with enough randomness that it is not predictable.
    //
    // Why nearest-enemy and not, say, average: a spawn 100 m from three enemies but 4 m from a
    // fourth is a death sentence, and an average would hide that. The minimum is the only measure
    // that reflects how bad the worst case is.
    //
    // Why top THREE and not the single best: always taking the maximum makes spawns deterministic,
    // so a player who dies twice in the same place comes back in the same place twice, and the
    // enemy learns it immediately. Three keeps it safe but unguessable.
    //
    // Teammates are deliberately ignored - spawning near a teammate is good, and including them
    // would push you away from your own side.
    //
    // Runs on the host, which is the only machine holding every player: remotes as NPC puppets
    // (npcSid) and itself as SID("player"). Any locator we cannot resolve is skipped rather than
    // guessed, and if NOTHING resolves this degrades to a uniform random pick.
    // ---------------------------------------------------------------------------
    constexpr int kSpawnCandidates = 3;  // pick at random from the best N

    // How many "to1-spawn-point-N" spawners this map has. Matchmaker provides this on connect to MP.
    int NumSpawnPoints()
    {
        return net::match::Get().SpawnCount();
    }

    int PickRespawnPoint(int forSlot)
    {
        std::mt19937 rng{ std::random_device{}() };

        const int myTeam = (forSlot >= 0 && forSlot < kMaxNetPlayers)
            ? TeamOf(NetPlayers::BySlot(forSlot)) : -1;

        // Gather the enemy locators once, rather than re-resolving them per spawn point.
        uintptr_t enemyLoc[kMaxNetPlayers];
        int    enemyCount = 0;
        if (myTeam == 0 || myTeam == 1) {
            auto consider = [&](NetPlayer& p) {
                if (enemyCount >= kMaxNetPlayers) return;
                if (!p.active || p.netSlot == forSlot) return;
                const int t = TeamOf(p);
                if (t != 0 && t != 1) return;   // unknown side: cannot call them an enemy
                if (t == myTeam) return;      // teammates do not push us away
                if (!IsAlive(p)) return;      // a corpse is not a threat

                const uint64_t sid = p.IsLocal() ? SID("player") : p.npcSid;
                if (!sid) return;
                const uintptr_t loc = LOCATOR::GET_LOCATOR(sid);
                if (!loc) return;
                enemyLoc[enemyCount++] = loc;
                };
            if (NetPlayer* me = NetPlayers::Local()) consider(*me);
            for (NetPlayer& r : NetPlayers::Remotes()) consider(r);
        }

        const int numPoints = NumSpawnPoints();

        // No enemies to avoid
        if (enemyCount == 0) {
            std::uniform_int_distribution<int> any(1, numPoints);
            return any(rng);
        }

        // Score = distance to the nearest enemy. Higher is safer.
        float best[kSpawnCandidates] = { -1.0f, -1.0f, -1.0f };
        int  bestIdx[kSpawnCandidates] = { 0, 0, 0 };
        int  scored = 0;

        for (int i = 1; i <= numPoints; ++i) {
            char sname[48];
            sprintf_s(sname, "to1-spawn-point-%d", i);
            const uintptr_t sloc = LOCATOR::GET_SPAWNER_LOCATOR(SID(sname));
            if (!sloc) continue;          // spawner missing from this map - skip it

            float nearest = 3.4e38f;
            for (int e = 0; e < enemyCount; ++e) {
                const float d = LOCATOR::GET_LOCATOR_DISTANCE(sloc, enemyLoc[e]);
                if (!(d >= 0.0f)) continue;    // NaN-safe: a bad reading must not win
                if (d < nearest) nearest = d;
            }
            if (nearest > 3.3e38f) continue;    // no usable distance for this point

            ++scored;
            // Insertion into a 3-slot descending top-list.
            for (int k = 0; k < kSpawnCandidates; ++k) {
                if (nearest <= best[k]) continue;
                for (int j = kSpawnCandidates - 1; j > k; --j) {
                    best[j] = best[j - 1]; bestIdx[j] = bestIdx[j - 1];
                }
                best[k] = nearest; bestIdx[k] = i;
                break;
            }
        }

        if (scored == 0) {             // nothing resolved -> old behaviour
            std::uniform_int_distribution<int> any(1, numPoints);
            return any(rng);
        }

        const int pool = (scored < kSpawnCandidates) ? scored : kSpawnCandidates;
        std::uniform_int_distribution<int> pick(0, pool - 1);
        const int chosen = pick(rng);
        TO1_LOG("[SPAWN] slot%d respawn: %d enemies, top%d = {%d:%.1fm, %d:%.1fm, %d:%.1fm} -> %d\n",
            forSlot, enemyCount, pool,
            bestIdx[0], best[0], bestIdx[1], best[1], bestIdx[2], best[2], bestIdx[chosen]);
        return bestIdx[chosen];
    }

    // HOST ONLY. The single decision point for "may this player come back?". Checks that side's
    // pool, picks the spawn point so every machine agrees where they reappear, and broadcasts the
    // grant. Applies it locally too, since we never receive our own broadcast.
    void HostGrantRespawn(int slot)
    {
        if (!net::session::IsHost()) return;
        if (slot < 0 || slot >= kMaxNetPlayers) return;

        if (TheMatch().slotState[slot].grantCooldown > 0.0f) {
            TO1_LOG("[NET] respawn re-request from slot%d ignored (grant already in flight)\n", slot);
            return;
        }

        // Not dead in our view -> we already granted this death (the flag clears on grant), or we
        // never saw the death at all. Either way a life must NOT be spent. Re-broadcast the grant
        // WITHOUT charge so a requester whose copy genuinely expired still gets unstuck - the
        // receivers' own dead-gate makes the duplicate free for everyone who already applied it.
        if (!TheMatch().slotState[slot].dead) {
            char rname[48];
            sprintf_s(rname, "to1-spawn-point-%d", PickRespawnPoint(slot));
            const int rt = TheMatch().TeamOf(slot);
            RespawnGrantEvent rg{ SID(rname), static_cast<uint8_t>(slot),
                                    static_cast<uint8_t>((rt == 1) ? 1 : 0) };
            TheMatch().slotState[slot].grantCooldown = kGrantCooldownSec;
            net::session::SendEvent(NEVT_RESPAWN_GRANT, rg);
            TO1_LOG("[NET] respawn RE-ISSUED (no charge) for slot%d - not marked dead here\n", slot);
            ApplyRespawnGrant(slot, rg.spawnerSid, rt);
            return;
        }

        const int lives = LivesForSlot(slot);
        if (lives < 0) {
            TO1_LOG("[NET] respawn for slot%d deferred: team unresolved\n", slot);
            return;
        }
        if (lives <= 0) {
            TO1_LOG("[NET] respawn DENIED for slot%d (lives=%d)\n", slot, lives);
            return;
        }

        char spawnerName[48];
        sprintf_s(spawnerName, "to1-spawn-point-%d", PickRespawnPoint(slot));

        const int gt = TheMatch().TeamOf(slot);
        RespawnGrantEvent g{ SID(spawnerName), static_cast<uint8_t>(slot),
                                static_cast<uint8_t>((gt == 1) ? 1 : 0) };
        TheMatch().slotState[slot].grantCooldown = kGrantCooldownSec;
        net::session::SendEvent(NEVT_RESPAWN_GRANT, g);
        TO1_LOG("[NET] respawn GRANTED slot%d at %s (lives were %d)\n", slot, spawnerName, lives);
        ApplyRespawnGrant(slot, g.spawnerSid, g.team); // the host never receives its own broadcast
    }

    // Request host respawn. The host will check the pool and, if a life is available, broadcast a grant to all
    void RequestRespawn()
    {
        const int mySlot = net::session::MySlot();
        if (mySlot < 0) return;
        LocalState().respawnPending = true;
        LocalState().respawnPendingSec = 0.0f;
        if (net::session::IsHost()) { HostGrantRespawn(mySlot); return; }
        net::session::SendEvent(NEVT_RESPAWN_REQUEST, 0);  // the host is always slot 0
        TO1_LOG("[NET] respawn requested from host\n");
    }

    void DoRespawn(uint64_t spawnerSid)
    {
        LocalState().firstLethalSlot = -1;
        LocalState().lastDamagerSlot = -1;
        LocalState().lastDamageAt = -1000.0f;

        uint64_t loc = LOCATOR::GET_SPAWNER_LOCATOR(spawnerSid);
        Vector3 pos = LOCATOR::GET_LOCATOR_POSITION(loc);
        Quaternion rot = LOCATOR::GET_LOCATOR_ROTATION(loc);

        NetClearRemoteAnimAll(/*dropLastGood=*/false);
        for (NetPlayer& rp : NetPlayers::Remotes()) {
            if (!rp.spawned || !rp.hasState) continue;
            // A corpse stays a corpse: our own respawn is not their respawn.
            if (rp.dead) continue;
            const PlayerNetState& rs = rp.State();
            if (!AllFinite(&rs.posX, 3) || !IsUnitQuat(&rs.rotX)) continue;

            rp.Reanchor(Vector3{ rs.posX, rs.posY, rs.posZ },
                Quaternion{ rs.rotX, rs.rotY, rs.rotZ, rs.rotW });
        }

        NetPlayers::RespawnLocal(pos, rot);

        // Stop spectating: we're alive again. We deliberately do NOT restore the camera
        // ourselves -- simply ceasing to call SET_CAMERA_POSITION hands it back to the engine,
        // which returns it to the normal player cam on its own.
        LocalState().killerSlot = -1;
        s_specActive = false;
        ExitElimSpectate();
        NoteRespawn(net::session::MySlot());
        net::ui::death_ui::NoteRespawn(false, 0.0f, false);
        net::ui::death_ui::NoteSpectate(-1, nullptr);
        net::gui2::SetDeathBannerVisible(false);

        gameplay::perks::NotifySpawn(true);
    }

    void ApplyRespawnGrant(int slot, uint64_t spawnerSid, int absTeam)
    {
        if (slot < 0 || slot >= kMaxNetPlayers) return;

        if (TheMatch().slotState[slot].dead) {
            TheMatch().slotState[slot].dead = false;
            TheMatch().DecrementLivesForTeam(absTeam);
        }
        else {
            TO1_LOG("[NET] grant for slot%d without a recorded death - respawning WITHOUT charge\n", slot);
        }

        if (slot == net::session::MySlot()) {
            auto& L = LocalState();
            net::audio::crossbow_hud::NoteClear(false); // a new life cannot keep a bolt
            if (L.respawnPending || L.respawnTimer.Running()) {
                L.respawnTimer.Clear();
                L.respawnLastSec = -1;
                L.respawnPending = false; // granted: stop the re-ask timer
                DoRespawn(spawnerSid);
            }
            return;
        }

        NetPlayer& sender = NetPlayers::BySlot(slot);
        uint64_t  loc = LOCATOR::GET_SPAWNER_LOCATOR(spawnerSid);
        Vector3  pos = LOCATOR::GET_LOCATOR_POSITION(loc);
        Quaternion rot = LOCATOR::GET_LOCATOR_ROTATION(loc);
        TO1_LOG("[NET] %s respawning\n", sender.name);
        NoteRespawn(slot);
        NetClearRemoteAnim(slot);
        sender.Respawn(pos, rot);
    }

    void PlaceLocalAtSpawn(int spawnIndex)
    {
        const net::matchmaking::MatchInfo* mi = net::matchmaking::GetMatch();
        const int myTeam = mi ? static_cast<int>(mi->yourTeam) : -1;
        const int mySlot = mi ? static_cast<int>(mi->yourSlot) : -1;

        int teamIndex = -1;
        if (mi && (myTeam == 0 || myTeam == 1) && mySlot >= 0) {
            int n = 0;
            for (uint8_t i = 0; i < mi->playerCount && i < MM_MAX_SLOTS; ++i) {
                if (static_cast<int>(mi->roster[i].team) != myTeam) continue;
                if (static_cast<int>(mi->roster[i].slot) < mySlot) ++n;
            }
            teamIndex = n + 1; // 1 based
        }

        char name[64];
        if (teamIndex > 0) {
            sprintf_s(name, "to1-t%d-intro-spawn-point-%d", myTeam, teamIndex);
        }
        else if (spawnIndex > 0) {
            sprintf_s(name, "to1-spawn-point-%d", spawnIndex);
            TO1_LOG("[SPAWN] team spawn unresolved (team=%d slot=%d) — falling back to %s\n",
                myTeam, mySlot, name);
        }
        else {
            TO1_LOG("[SPAWN] no spawn available (team=%d slot=%d) — leaving player in place\n",
                myTeam, mySlot);
            return;
        }

        uint64_t  loc = LOCATOR::GET_SPAWNER_LOCATOR(SID(name));
        Vector3  pos = LOCATOR::GET_LOCATOR_POSITION(loc);
        Quaternion rot = LOCATOR::GET_LOCATOR_ROTATION(loc);

        NetPlayers::RespawnLocal(pos, rot);

        TO1_LOG("[SPAWN] placed local player at %s (team %d, #%d on that team)\n",
            name, myTeam, teamIndex);

        gameplay::perks::NotifySpawn(false);
    }

    void UpdateRespawnPending(float dt)
    {
        for (auto& s : TheMatch().slotState)
            if (s.grantCooldown > 0.0f) s.grantCooldown -= dt;

        auto& L = LocalState();
        if (!L.respawnPending) return;
        L.respawnPendingSec += dt;
        if (L.respawnPendingSec < kGrantTimeoutSec) return;

        L.respawnPendingSec = 0.0f;
        if (TheMatch().BlueLives() > 0) {
            TO1_LOG("[NET] no respawn grant in %.0fs — re-asking\n", kGrantTimeoutSec);
            RequestRespawn();
        }
        else {
            TO1_LOG("[NET] respawn denied (side out of lives) — entering elimination spectate\n");
            L.respawnPending = false;
            EnterElimSpectate();
        }
    }

    void UpdateRespawnCountdown(float dt)
    {
        auto& L = LocalState();
        if (!L.respawnTimer.Running()) return;

        bool expired = L.respawnTimer.Tick(dt);

        int sec = L.respawnTimer.Ceil();
        net::gui2::SetDeathBannerRespawn(sec);
        net::ui::death_ui::NoteRespawn(true, L.respawnTimer.Remaining(),
            TheMatch().BlueLives() <= 0);
        if (sec != L.respawnLastSec && sec > 0) {
            //AUDIO::PLAY_SOUND(SID("sfx-ui-acc-sonar-npc-infected-menu"));
            //AUDIO::PLAY_SOUND(SID("sfx-rl-round-timer-tick-negative"));
            AUDIO::PLAY_SOUND(SID("sfx-rl-round-timer-tick-positive"));
            //AUDIO::PLAY_SOUND(SID("sfx-rl-round-timer-tick"));
            //AUDIO::PLAY_SOUND(SID("sfx-rl-round-timer-end"));
            L.respawnLastSec = sec;
        }
        if (expired && !net::gui2::ScoreboardShowing()) {  // no respawn once the end-of-match scoreboard is up
            if (TheMatch().BlueLives() > 0) {
                AUDIO::PLAY_SOUND(SID("sfx-rl-round-timer-tick-small"));
                RequestRespawn();
                L.respawnTimer.Stop();
            }
            else {
                // Our team spent its last life while we were waiting: this countdown is VOID.
                EnterElimSpectate();
            }
        }
    }

    Quaternion NLerpQuat(const Quaternion& a, const Quaternion& b, float t)
    {
        // Take the shortest arc: q and -q are the same rotation, so flip b if it's on the
        // far side, otherwise the camera can spin the long way round on a big view change.
        const float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
        const float s = (d < 0.0f) ? -1.0f : 1.0f;
        const float x = a.x + (b.x * s - a.x) * t;
        const float y = a.y + (b.y * s - a.y) * t;
        const float z = a.z + (b.z * s - a.z) * t;
        const float w = a.w + (b.w * s - a.w) * t;
        float q[4] = { x, y, z, w };
        if (::engine::math::QuatLength(q) < 1e-6f) return b;   // degenerate -> just take the target
        ::engine::math::QNormalize(q);
        return Quaternion{ q[0], q[1], q[2], q[3] };
    }

    bool SpectateTargetValid(int slot)
    {
        if (slot < 0 || slot >= kMaxNetPlayers) return false;
        NetPlayer& p = NetPlayers::BySlot(slot);
        if (!p.active || p.IsLocal()) return false;
        const int myTeam = net::matchmaking::MyTeam();
        if (myTeam < 0 || TeamOf(p) != myTeam) return false;
        if (!IsAlive(p)) return false;
        const PlayerNetState& s = p.State();
        return AllFinite(&s.camPosX, 3) && IsUnitQuat(&s.camRotX);
    }

    // Random alive teammate, excluding the one we just lost so we don't re-pick a corpse on the
    // same frame. -1 = nobody left, which (at 0 lives) is exactly when the match should be ending.
    int PickSpectateTarget(int exclude)
    {
        int cand[kMaxNetPlayers];
        int n = 0;
        for (NetPlayer& p : NetPlayers::Remotes()) {
            if (p.netSlot == exclude) continue;
            if (SpectateTargetValid(p.netSlot)) cand[n++] = p.netSlot;
        }
        if (n == 0) return -1;
        std::mt19937 rng{ std::random_device{}() };
        return cand[std::uniform_int_distribution<int>(0, n - 1)(rng)];
    }

    // Drive our camera from one slot's replicated camera pose for a single frame. The first frame
    // SNAPS -- smoothing onto a target across the map would visibly fly the camera through the
    // level. After that it follows exponentially, which also smooths their ~30-60 Hz packet
    // arrivals into per-frame motion. Returns false when that slot has nothing usable this frame;
    // the caller decides whether to hold the last pose or release the camera.
    bool DriveCameraFromSlot(int slot, float dt)
    {
        if (slot < 0 || slot >= kMaxNetPlayers) return false;
        NetPlayer& p = NetPlayers::BySlot(slot);
        if (!p.hasState) return false;
        const PlayerNetState& s = p.State();
        if (!AllFinite(&s.camPosX, 3) || !IsUnitQuat(&s.camRotX)) return false;

        const Vector3  tgtPos{ s.camPosX, s.camPosY, s.camPosZ };
        const Quaternion tgtRot{ s.camRotX, s.camRotY, s.camRotZ, s.camRotW };

        if (!s_specActive) {
            s_specPos = tgtPos; s_specRot = tgtRot; s_specActive = true;
        }
        else {
            const float a = 1.0f - expf(-dt * kSpectateSmoothing);
            s_specPos.x += (tgtPos.x - s_specPos.x) * a;
            s_specPos.y += (tgtPos.y - s_specPos.y) * a;
            s_specPos.z += (tgtPos.z - s_specPos.z) * a;
            s_specRot = NLerpQuat(s_specRot, tgtRot, a);
        }
        CAMERA::SET_CAMERA_POSITION(s_specPos, s_specRot);
        return true;
    }

    void UpdateSpectateCamera(float dt)
    {
        auto& L = LocalState();

        // Feed the death UI's native spectate offer / switch prompt with the same
        // alive-teammate set the camera owner uses (ext DuMates).
        {
            int slots[kMaxNetPlayers];
            int n = 0;
            for (const NetPlayer& p : NetPlayers::Remotes())
                if (SpectateTargetValid(p.netSlot) && n < kMaxNetPlayers)
                    slots[n++] = p.netSlot;
            net::ui::death_ui::NoteSpectateOptions(slots, n);
        }

        if (net::gui2::ScoreboardShowing()) {
            ExitElimSpectate();
            s_specActive = false;
            net::ui::death_ui::NoteSpectate(-1, nullptr);
            return;
        }

        // out of lives, follow teammates until the match ends
        if (L.elimSpec) {
            L.elimSpecTime += dt;

            if (!L.specStuckLogged && L.elimSpecTime > kSpecStuckWarnSecs) {
                L.specStuckLogged = true;
                TO1_LOG("[SPEC] %.0fs of out-of-lives spectate with no MATCH_OVER — "
                    "the host's elimination test never fired\n", L.elimSpecTime);
            }
            if (L.elimSpecTime < kElimDeathCamSeconds)
                return;

            if (!SpectateTargetValid(L.specTargetSlot)) {  // none yet, or they died / dropped
                const int next = PickSpectateTarget(L.specTargetSlot);
                if (next >= 0) {
                    L.specTargetSlot = next;
                    s_specActive = false;  // new target -> snap
                    L.specOrphan = 0.0f;
                    net::ui::death_ui::NoteSpectate(next,
                        NetPlayers::BySlot(next).name);
                    TO1_LOG("[SPEC] following slot %d (%s)\n", next, NetPlayers::BySlot(next).name);
                }
                else {
                    L.specTargetSlot = -1;
                    net::ui::death_ui::NoteSpectate(-1, nullptr);
                    L.specOrphan += dt;
                    if (s_specActive && L.specOrphan < kSpecOrphanHold)
                        CAMERA::SET_CAMERA_POSITION(s_specPos, s_specRot);
                    else
                        s_specActive = false;
                    return;
                }
            }

            if (!DriveCameraFromSlot(L.specTargetSlot, dt) && s_specActive)
                CAMERA::SET_CAMERA_POSITION(s_specPos, s_specRot);
            return;
        }

        // lives remain -> own death cam for 3s, then spectate killer
        if (!L.respawnTimer.Running()) {                 // alive -> engine owns the camera
            net::ui::death_ui::NoteSpectate(-1, nullptr);
            return;
        }
        if (L.respawnTimer.Remaining() > kSpectateAtSeconds) {      // still on our own death cam
            net::ui::death_ui::NoteSpectate(-1, nullptr);
            return;
        }
        if (L.killerSlot < 0 || L.killerSlot >= kMaxNetPlayers) return;  // environmental / unknown killer
        net::ui::death_ui::NoteSpectate(L.killerSlot,
            NetPlayers::BySlot(L.killerSlot).name);
        if (!DriveCameraFromSlot(L.killerSlot, dt) && s_specActive)
            CAMERA::SET_CAMERA_POSITION(s_specPos, s_specRot);      // packet gap -> hold
    }

} // namespace net::replication
