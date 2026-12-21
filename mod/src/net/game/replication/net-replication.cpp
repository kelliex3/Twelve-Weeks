#include "net-replication-internal.hpp"

namespace net::replication {

    net::match::Match& TheMatch() { return net::match::Get(); }
    net::match::LocalPlayerState& LocalState() { return net::match::Get().local; }


    LocalCapture& Local() { return g_local; }

    static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
    static void QuatSlerp(const float a[4], const float b[4], float t, float out[4])
    {
        float dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
        float bx = b[0], by = b[1], bz = b[2], bw = b[3];
        if (dot < 0.0f) { dot = -dot; bx = -bx; by = -by; bz = -bz; bw = -bw; }

        if (dot > 0.9995f) {                // nearly parallel: lerp
            out[0] = Lerp(a[0], bx, t);
            out[1] = Lerp(a[1], by, t);
            out[2] = Lerp(a[2], bz, t);
            out[3] = Lerp(a[3], bw, t);
        }
        else {
            float theta = acosf(dot);
            float sinTheta = sinf(theta);
            float wa = sinf((1.0f - t) * theta) / sinTheta;
            float wb = sinf(t * theta) / sinTheta;
            out[0] = wa * a[0] + wb * bx;
            out[1] = wa * a[1] + wb * by;
            out[2] = wa * a[2] + wb * bz;
            out[3] = wa * a[3] + wb * bw;
        }
        ::engine::math::QNormalize(out);
    }

    // runs every frame whether networked or not
    void AlwaysRun()
    {
        ENTITY::SEND_EVENT(SID("turn-off-flashlight"), SID("player"));
        DC::Call<"set-tension-mode">(4);
        DC::Call<"player-disable-full-body-hit-reactions">(0);
        //DC::Call<"set-player-infinite-ammo">(1);
        MENU2::DISABLE_PAUSE_MENU();
        DC::Call<"set-difficulty">(3);  // hard difficulty

        PADINPUT::DISABLE_COMMANDS(SID("dodge"), SID("evade-start"), SID("flashlight-toggle"), SID("quick-turn"));

        // Debug fly while dead breaks the death/respawn flow.
        if (PLAYER::IS_IN_STATE(SID("Death")))
            DC::Call<"disable-debug-fly">();
    }

    bool CaptureLocalState(PlayerNetState& out)
    {
        if (!ENTITY::DOES_EXIST(SID("player")))
            return false;

        memset(&out, 0, offsetof(PlayerNetState, eventBuf));

        Transform t = LOCATOR::GET_TRANSFORM(SID("player"));
        out.posX = t.Position.x; out.posY = t.Position.y; out.posZ = t.Position.z;
        out.rotX = t.Rotation.x; out.rotY = t.Rotation.y;
        out.rotZ = t.Rotation.z; out.rotW = t.Rotation.w;

        out.isAiming = PLAYER::IS_AIMING() ? 1 : 0;
        out.isProne = PLAYER::IS_PRONE() ? 1 : 0;
        out.isCrouched = PLAYER::IS_CROUCHED() ? 1 : 0;
        out.isSprinting = PADINPUT::JOYPAD_COMMAND_ACTIVE(SID("sprint-hold")) ? 1 : 0;
        out.isJumping = PLAYER::IS_IN_STATE(SID("Jump")) ? 1 : 0;
        out.inDebugFly = PLAYER::IS_IN_STATE(SID("DebugFly")) ? 1 : 0;
        out.inBackpack = PLAYER::IS_IN_STATE(SID("Inventory")) ? 1 : 0;
        out.isFiring = PLAYER::IS_FIRING() ? 1 : 0;
        out.isReloading = DC::Call<"player-is-reloading?">() ? 1 : 0;
        out.inMelee = MELEE::IN_ATTACK(SID("player")) ? 1 : 0;
        out.isMnk = INPUT_DEVICE::IS_MNK_PRIMARY() ? 1 : 0;

        uintptr_t local = NetPlayers::LocalPtr();
        out.weaponId = net::engine::GetPlayerWeaponId(local);
        out.weaponIk = (uint8_t)(net::engine::GetWeaponIkFade(local) * 255.0f + 0.5f);
        out.aimSideLeft = net::engine::IsAimSideSwapped(local) ? 1 : 0;
        out.meleeAction = net::engine::GetMeleeAction(local);
        out.shotCount = g_local.shotCount;
        out.health = ENTITY::GET_HEALTH(SID("player"));

        // for spectating
        if (uintptr_t camLoc = CAMERA::GET_CAMERA_LOCATOR()) {
            Vector3  cp = LOCATOR::GET_LOCATOR_POSITION(camLoc);
            Quaternion cr = LOCATOR::GET_LOCATOR_ROTATION(camLoc);
            out.camPosX = cp.x; out.camPosY = cp.y; out.camPosZ = cp.z;
            out.camRotX = cr.x; out.camRotY = cr.y; out.camRotZ = cr.z; out.camRotW = cr.w;
        }

        // the local player's resolved base clip + phase + spine pose.
        NetCaptureLocalAnim(out.animSpine);

        return true;
    }


    // Spectate




    int TeamOf(const NetPlayer& p)
    {
        return net::match::Get().TeamOf(p.netSlot);
    }




    // Hard ceiling on holding a ragdoll back for an animated death, in case the owner stops
    // reporting the move without ever clearing it. Matches the finisher's own max hold.


    // This death is a paired melee animation that has not finished. Hold the body: the puppet
    // stays alive and replicating so the anim stream plays the move out, exactly as the victim
    // sees it, instead of collapsing the instant the kill is confirmed.



    // Is this puppet mid-finisher rather than mid-collapse?
    //
    // The victim's own attribution sets the death weapon to the finisher move they are playing
    // (net-replication seeds firstLethalWeapon = playedMove). So a death whose weapon MATCHES
    // the move the victim is STILL reporting in their per-frame state is a paired animation in
    // progress. An ordinary death carries a gun SID, which never matches -- so someone shot
    // mid-punch still ragdolls immediately, as they should.
    //
    // No new event and no protocol change: inMelee and meleeAction are already in every state
    // packet, and inMelee is the same `character-in-melee-attack?` the victim's own half uses
    // to decide the move is over. It therefore goes false on exactly the right frame.
    bool DeathIsAnimated(const NetPlayer& p, uint64_t weaponSid)
    {
        return p.hasState && p.State().inMelee != 0 &&
            weaponSid != 0 && p.State().meleeAction == weaponSid;
    }

    void NoteRespawn(int netSlot)
    {
        if (netSlot < 0 || netSlot >= kMaxNetPlayers) return;
        s_deathPending[netSlot] = false;  // a stale latch must never kill a fresh puppet
        s_deathAnimated[netSlot] = false;
        s_deathPendingAge[netSlot] = 0.0f;
        // A fresh life clears the ext's g_stun_pup_at[s] / bolt-in state; neither a
        // peer's cough cadence nor a stuck bolt may survive the respawn.
        net::audio::stun_cough::ClearPeer(netSlot);
        TheMatch().slotState[netSlot].respawnGrace = kRespawnGraceSeconds;
    }

    // ext xb_send (MSG_XBOLT): [state][shoulder][shooter][pull]. The victim owns the
    // state; a new hit sends keep-alive (state 1), the bolt leaving sends state 0 with
    // pull set only when it came out through a pull / heal.
    void SendCrossbowBolt(uint8_t state, int shooter, bool pulledOut)
    {
        CrossbowBoltEvent bolt{};
        bolt.state  = state;
        bolt.shoulder = 1;         // ext's default g_xb.side (right shoulder)
        bolt.shooter = shooter >= 0 && shooter < kMaxNetPlayers
                         ? static_cast<uint8_t>(shooter) : 0xFFu;
        bolt.pull   = pulledOut ? 1u : 0u;
        net::session::SendEvent(NEVT_XBOLT, bolt);
    }

    void TickAliveGrace(float dt)
    {
        for (auto& s : TheMatch().slotState)
            if (s.respawnGrace > 0.0f) s.respawnGrace = fmaxf(0.0f, s.respawnGrace - dt);
    }

    bool IsAlive(const NetPlayer& p)
    {
        if (!p.active) return false; // empty roster slot / left the match

        bool alive;
        if (p.IsLocal()) {
            alive = !NetPlayers::LocalPtr() || !PLAYER::IS_IN_STATE(SID("Death"));
        }
        else {
            if (!p.hasState) return true;
            if (p.SecondsSinceLastPacket(net::session::Now()) > kAliveStaleSeconds)
                return true;
            const float hp = p.State().health;
            alive = !(hp <= 0.0f);
        }

        const bool slotOk = (p.netSlot >= 0 && p.netSlot < kMaxNetPlayers);
        if (alive) {
            if (slotOk) TheMatch().slotState[p.netSlot].respawnGrace = 0.0f;
            return true;
        }
        return slotOk && TheMatch().slotState[p.netSlot].respawnGrace > 0.0f;
    }

    // ===========================================================================
    // OUT-OF-LIVES SPECTATE
    // ===========================================================================

    float NowSec() { return TheMatch().NowSec(); }

    // SPAWNABLES

    void UpdateHealVox(bool dead)
    {
        auto& L = LocalState();

        if (dead) { L.healProgress = 0.0f; L.healPeak = 0.0f; return; }

        const float p = PLAYER::GET_HEAL_PROGRESS();

        if (p > 0.0f) {            // still healing
            if (p > L.healPeak) L.healPeak = p;
            L.healProgress = p;
            return;
        }

        if (L.healProgress > 0.0f) {     // falling edge -- heal just ended
            TO1_LOG("[vox] heal ended, peak=%.2f (fires at >= %.2f)\n",
                L.healPeak, kHealDoneFrac);
            if (L.healPeak >= kHealDoneFrac)
                net::vox::PlayForLocal(net::vox::Scenario::HealFinish);
            L.healPeak = 0.0f;
        }
        L.healProgress = 0.0f;
    }

    void Tick()
    {
        const float dt = tick::Begin();
        for (const steps::TickStep& step : steps::TickSteps())
            step.fn(dt);
    }

    auto listGetAt = GameFn<uintptr_t(__fastcall*)(uintptr_t, int)>(0x1E236A0);
    auto asWeapon = GameFn<uintptr_t(__fastcall*)(uintptr_t)>(0x1160970);
    auto isFirearm = GameFn<uintptr_t(__fastcall*)(uintptr_t)>(0x11619F0);

    template <typename T>
    static bool ReadPod(const uint8_t* data, uint8_t size, T& out)
    {
        if (size < sizeof(T)) return false;
        memcpy(&out, data, sizeof(T));
        return true;
    }

    void HandleNetEvent(uint8_t senderSlot, uint8_t type, const uint8_t* data, uint8_t size)
    {
        ::engine::perf::CostScope cost(::engine::perf::kCostRecv);
        ::engine::perf::NoteRxPkt();  // the one-way detector's rx total
        // peertrust gate: slot / length / per-type rate (ext t2r-ext.c, receive path).
        const uint64_t ptNow = ::engine::frame::Ms();
        if (senderSlot >= kMaxNetPlayers) {
            net::peertrust::Deny(net::peertrust::core::kGateSlot, senderSlot, ptNow);
            return;
        }
        if (static_cast<unsigned>(size) > 255u) {
            if (net::peertrust::Deny(net::peertrust::core::kGateLen, senderSlot, ptNow)) return;
        }
        if (net::peertrust::RateDeny(senderSlot, type, ptNow)) return;
        NetPlayer& sender = NetPlayers::BySlot(senderSlot);

        // Feature-registry dispatch (net-replication-registration.cpp): every
        // event type is owned by a domain TU registered there.
        {
            events::Ctx ec{ senderSlot, type, data, size, ptNow, &sender };
            if (events::Dispatch(ec)) return;
        }

        // placed bomb MSG_MINE 0x62 (not a NetEventType).
        if (type == net::match::placed_bomb::core::kMsgMine) { net::match::placed_bomb::OnEvent(senderSlot, data, size); return; }

        // medkits MSG_MEDKIT 0x67 (not a NetEventType).
        if (type == net::match::medkits::core::kMsgMedkit) { net::match::medkits::OnEvent(senderSlot, data, size); return; }

        // itemspots MSG_ISPOT 0x68 (not a NetEventType).
        if (type == net::match::itemspots::core::kMsgIspot) {
            net::match::itemspots::OnEvent(senderSlot, data, size);
            return;
        }

    }

    void ResetRuntime()
    {
        for (const steps::ResetStep& step : steps::ResetSteps())
            step.fn();
    }

}
