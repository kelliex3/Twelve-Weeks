#include "net/match/flow/factionlook-core.hpp"
#include "engine/core/math.hpp"
#include "net/match/items/backpack-internal.hpp"

namespace net::match::backpack::bpdetail {


        bool PupOffDisabled() { return ::engine::flag::Present("t2r-no-puppet-bag-off.txt"); }
        bool RigidOptin()     { return ::engine::flag::Present("t2r-puppet-bag-rigid.txt"); }

        void PupPropKill(int s, int live)
        {
            if (g_bpp[s].prop && live) {
                const uint64_t o = g_bpp[s].prop;
                ENTITY::KILL_ENTITY(o);
            }
            g_bpp[s].prop = 0;
            g_bpp[s].floorOk = 0;
            g_bpp[s].pmode = 0;
            g_bpp[s].bpoffSt = 0;
            g_bpp[s].ready = 0;
        }

        // bag back on the puppet: the parts that were shown at the take-off, the prop gone
        void PupBagOn(int s, uint64_t h, int live, const char* why)
        {
            if (!g_bpp[s].off && !g_bpp[s].prop)
                return;
            uint8_t* dc = (live && h) ? ::engine::object::DrawControl(h) : nullptr;
            if (dc)
                for (int i = 0; i < ::engine::backpack_prop::PartCount() && i < kPartCap; i++)
                    if (g_bpp[s].wasVis[i])
                        ::engine::object::ShowMesh(dc, ::engine::backpack_prop::PartSid(i));
            PupPropKill(s, live);
            if (g_bpp[s].off)
                TO1_LOG("bp: slot %d puppet bag back on (%s) at t %.0f ms\n", s, why, Ms());
            g_bpp[s].off = 0;
            ::engine::armor_rig::SetPupBagOff(s, false);   // the armour rig re-asserts its copy / original pair from here
        }

        // ext BpPupRow / BpPropLookOf: the puppet look's pool row (FACTION_LOOKS /
        // FACTION_LOOKS_WINTER) and the per-look TAB prop look. The pool tables are ported
        // (engine/armor-rig), and PropLookOf now reads the ported per-look table
        // (engine::backpack_prop::LookProp / PropLookName). PupRow still needs g_flSpawnStr[s]
        // (the look string each puppet was last spawned with, set by the unported faction-look
        // spawn system), so it stays gated: no row -> the rigid prop falls back to the satchel
        // actor (mode 3).
        int PupRow(int s, int* pool, int* idx)
        {
            if (s < 0 || s >= kMaxNetPlayers)
                return 0;
            int team = -1;
            const int i = net::match::factionlook::core::ShownOf(
                net::match::factionlook::core::g_state, s, &team);
            if (i < 0 || team < 0)
                return 0;
            if (pool) *pool = team;
            if (idx) *idx = i;
            return 1;
        }

        const char* PropLookOf(int pool, int idx)
        {
            const char* lk = ::engine::armor_rig::FactionLook(pool, idx);
            if (!lk)
                return nullptr;
            const int i = ::engine::backpack_prop::LookProp(SID(lk));
            return i >= 0 ? ::engine::backpack_prop::PropLookName(i) : nullptr;
        }

        // the owner took the bag off: the prop first, then the worn parts go (no prop = no change)
        // go = 0: get the prop ready but keep the worn bag on; go = 1: the swap
        void PupBagOff(int s, uint64_t h, double now, int go)
        {
            static int bad, abad;
            uint8_t* dc = ::engine::object::DrawControl(h);
            if (!dc || bad >= 3)
                return;
            float hp[3], hq[4], lb[16];
            const bool haveLoc = ::engine::object::EntityWorld(h, lb);
            if (!haveLoc)
                return;
            int pool = 0, idx = 0;
            const int row = PupRow(s, &pool, &idx);
            const char* plook = row ? PropLookOf(pool, idx) : nullptr;
            uint64_t o = 0;
            int mode = 0;
            if (abad < 3) {
                if (!g_bpp[s].clip)
                    return;    // the craft clip has not started here yet
                if (g_bpp[s].prop) {
                    // the readied animated prop: probe whether the engine has started driving
                    // it (its lid joint moved) before we trust it; otherwise keep posing it on
                    // the body until the probe timeout, then give up and fall back.
                    o = g_bpp[s].prop;
                    float jp[3] = { g_bpp[s].lid0[0], g_bpp[s].lid0[1], g_bpp[s].lid0[2] }, jq[4];
                    uint64_t r = 0;
                    int moved = g_bpp[s].ready;
                    if (!moved && g_bpp[s].probeT > 0 && now - g_bpp[s].probeT >= 66.0
                        && ::engine::object::JointLocator(o, "lid_a", jp, jq)) {
                        const float d = ::engine::math::Abs(jp[0] - g_bpp[s].lid0[0])
                            + ::engine::math::Abs(jp[1] - g_bpp[s].lid0[1])
                            + ::engine::math::Abs(jp[2] - g_bpp[s].lid0[2]);
                        moved = d > 0.003f;
                        r = 1;
                        if (!moved)
                            g_bpp[s].probeT = 0;
                    }
                    if (!moved && g_bpp[s].probeT <= 0) {
                        r = ::engine::anim::AnimateFrom(o, PropClipName(s, kClipIntro, o), 0.0f, 0.5f);
                        if (r && r != ~0ULL && ::engine::object::JointLocator(o, "lid_a", jp, jq)) {
                            std::memcpy(g_bpp[s].lid0, jp, 12);
                            g_bpp[s].probeT = now;
                        }
                    }
                    if (!moved && g_bpp[s].path == 0 && now - g_bpp[s].tProof >= 700.0
                        && !::engine::flag::Present("t2r-no-puppet-bag-parent.txt")) {
                        g_bpp[s].path = PropParentPuppet(g_bpp[s].proc, h) ? 2 : 1;
                        g_bpp[s].probeT = 0;
                    }
                    if (moved && !go) {
                        g_bpp[s].ready = 1;
                        PropOnBody(o, lb);
                        return;
                    }
                    if (moved) {
                        g_bpp[s].ready = 0;
                        // the spawn-time process pointer is stale by now (SendMsg2's
                        // stale-process guard would drop the ShowObject), so re-resolve the
                        // live process from the prop's handle first; ShowObject (what
                        // EnterBackpack sends) is what makes the spawned-hidden prop visible.
                        auto* pp = reinterpret_cast<engine::types::Process*>(DcManager::LookupObject(o));
                        if (pp && ::engine::ptr::Readable(pp, sizeof *pp) && pp->objectHandle == o)
                            g_bpp[s].proc = reinterpret_cast<uint8_t*>(pp);
                        SendMsg(g_bpp[s].proc, kMsgShowObject);
                        mode = 1;
                        g_bpp[s].prop = 0;
                        g_bpp[s].probeT = 0;
                    } else if (now - g_bpp[s].tProof < 2000.0) {
                        PropOnBody(o, lb);
                        return;
                    } else {
                        ENTITY::KILL_ENTITY(o);
                        o = 0;
                        g_bpp[s].prop = 0;
                        g_bpp[s].probeT = 0;
                        abad++;
                    }
                } else {
                    uint8_t* proc = nullptr;
                    o = SpawnReal(lb, plook ? SID(plook) : 0, &proc);
                    if (o) {
                        PropUnparent(proc);
                        TO1_LOG("bp: slot %d real ProcessBackpack (art %s, parent cleared) spawned hidden: proc %p handle %llx\n",
                            s, plook ? plook : "backpack-abby", static_cast<void*>(proc),
                            static_cast<unsigned long long>(o));
                        g_bpp[s].prop = o;
                        g_bpp[s].proc = proc;
                        g_bpp[s].tProof = now;
                        g_bpp[s].probeT = 0;
                        g_bpp[s].pmode = 0;
                        g_bpp[s].path = 0;
                        PropOnBody(o, lb);
                        return;
                    } else {
                        TO1_LOG("bp: slot %d real ProcessBackpack spawn gave no object (try %d) - the bag stays on the back\n", s, ++abad);
                    }
                }
            }
            if (!mode && RigidOptin()) {   // opt-in only (night21 showed the rigid bag floating at hip height)
                if (!::engine::object::JointLocator(h, "r_hand_prop_attachment", hp, hq))
                    return;
                const char* art = row ? "mp-t2r-hb-unknown" : kSatActor;   // (per-look HB actor gated)
                o = SpawnProp(art);
                if (o)
                    mode = row ? 2 : 3;
                if (!o) {
                    TO1_LOG("bp: slot %d rigid bag prop %s failed (try %d)\n", s, art, ++bad);
                    return;
                }
            }
            if (!mode)
                return;    // nothing animated: the worn bag stays on the back (old behaviour)
            g_bpp[s].prop = o;
            g_bpp[s].pmode = mode;
            g_bpp[s].floorOk = 0;
            g_bpp[s].bpoffSt = 0;
            if (mode == 1) {
                PropOnBody(o, lb);
                const double el = now - g_bpp[s].t0;
                float ph = g_bpp[s].dur > 0
                    ? static_cast<float>(el / (g_bpp[s].dur * 1000.0)) : 0.0f;
                ph -= static_cast<float>(static_cast<int>(ph));
                if (ph > 0.98f)
                    ph = 0.98f;
                if (ph < 0)
                    ph = 0;
                PropClip(s, g_bpp[s].clip, ph, 0.0f);
            } else {
                hp[1] -= 0.45f;    // the bag hangs from the hand (origin = underside)
                PropPose(o, hp, lb);
            }
            for (int i = 0; i < ::engine::backpack_prop::PartCount() && i < kPartCap; i++) {
                const StringId64 sid = ::engine::backpack_prop::PartSid(i);
                const int ix = ::engine::object::MeshIndex(dc, sid);
                g_bpp[s].wasVis[i] = (ix >= 0 && !::engine::object::MeshHidden(dc, ix)) ? 1 : 0;
                if (ix >= 0)
                    ::engine::object::HideMesh(dc, sid);
            }
            g_bpp[s].off = 1;
            ::engine::armor_rig::SetPupBagOff(s, true);
            g_bpp[s].tHide = now;
            g_bpp[s].tOff = now;
            TO1_LOG("bp: slot %d puppet bag OFF at t %.0f ms - worn parts hidden, %s %llx\n",
                s, now,
                mode == 1 ? "animated bag (TAB prop look, clips in step)"
                          : mode == 2 ? "rigid per-look bag at the hand" : "satchel at the hand",
                static_cast<unsigned long long>(o));
        }

        // ---- the open-offset / track replay (ext BpPupOpenOffset) -------------------------
        void PupOpenOffset(int s, uint64_t h, const float* loc, double now)
        {
            float c[16];
            std::memcpy(c, loc, sizeof c);
            {   // root track: prop root = body locator * owner's recorded root-relative locator
                const int cl = g_bpp[s].clip
                    ? core::BPT_C(g_bpp[s].cst & 3, g_bpp[s].clip & 3) : 0;
                double ems = now - g_bpp[s].t0;
                if (g_bpp[s].clip == kClipLoop && g_bpp[s].dur > 0)
                    ems = std::fmod(ems, g_bpp[s].dur * 1000.0);
                if (cl >= 1 && cl < kBptNC
                    && (g_bpp[s].rsrcClip != cl || g_bpp[s].rsrcT0 != g_bpp[s].t0)) {
                    BptLoadHeader();
                    int np = 0, nl = 0;
                    const int pk = BptComplete(g_bptrpOk[s][cl], &np);
                    const int lk = BptComplete(g_bptrOk[cl], &nl);
                    g_bpp[s].rsrc = BptOff() ? 0 : pk ? 1 : lk ? 2 : 0;
                    g_bpp[s].rsrcClip = cl;
                    g_bpp[s].rsrcT0 = g_bpp[s].t0;
                    static int nlog;
                    if (nlog < 60) {
                        nlog++;
                        TO1_LOG("bptrack: slot %d %s %s root source %s (owner's root track %d samples, own %d)\n",
                            s, core::StanceName(g_bpp[s].cst), kClipName[g_bpp[s].clip & 3],
                            g_bpp[s].rsrc == 1 ? "OWNER ROOT" : g_bpp[s].rsrc == 2 ? "own root" : "none - spinec track / follow",
                            np, nl);
                    }
                }
                float r7[7];
                int got = 0;
                if (cl >= 1 && cl < kBptNC && g_bpp[s].rsrc == 1)
                    got = BptrGetT(g_bptrp[s][cl], g_bptrpOk[s][cl], ems, r7);
                else if (cl >= 1 && cl < kBptNC && g_bpp[s].rsrc == 2)
                    got = BptrGetT(g_bptr[cl], g_bptrOk[cl], ems, r7);
                if (got) {
                    float pw[3], q[4];
                    Qrotv(loc + 4, r7, pw);
                    BpQmul(loc + 4, r7 + 3, q);
                    const float qn = ::engine::math::QuatLength(q);
                    if (qn > 0.5f) {
                        ::engine::math::QNormalize(q);
                        c[0] = loc[0] + pw[0];
                        c[1] = loc[1] + pw[1];
                        c[2] = loc[2] + pw[2];
                        c[3] = 1.0f;
                        for (int k = 0; k < 4; k++)
                            c[4 + k] = q[k];
                        PropOnBody(g_bpp[s].prop, c);
                        return;
                    }
                }
            }
            {   // replay of our own recorded open / close animation (bpt_*)
                float tr[3];
                double ems = now - g_bpp[s].t0;
                if (g_bpp[s].clip == kClipLoop && g_bpp[s].dur > 0)
                    ems = std::fmod(ems, g_bpp[s].dur * 1000.0);
                const int cl = g_bpp[s].clip
                    ? core::BPT_C(g_bpp[s].cst & 3, g_bpp[s].clip & 3) : 0;
                if (cl >= 1 && cl < kBptNC
                    && (g_bpp[s].tsrcClip != cl || g_bpp[s].tsrcT0 != g_bpp[s].t0)) {
                    BptLoadHeader();
                    int np = 0, nl = 0;
                    const int pk = BptComplete(g_bptpOk[s][cl], &np);
                    const int lk = BptComplete(g_bptOk[cl], &nl);
                    g_bpp[s].tsrc = BptOff() ? 0 : pk ? 1 : lk ? 2 : 0;
                    g_bpp[s].tsrcClip = cl;
                    g_bpp[s].tsrcT0 = g_bpp[s].t0;
                    static int nlog;
                    if (nlog < 60) {
                        nlog++;
                        TO1_LOG("bptrack: slot %d %s %s source %s (owner's track %d samples, own %d)\n",
                            s, core::StanceName(g_bpp[s].cst), kClipName[g_bpp[s].clip & 3],
                            g_bpp[s].tsrc == 1 ? "OWNER TRACK" : g_bpp[s].tsrc == 2 ? "own track" : "none - spinec follow",
                            np, nl);
                    }
                }
                int got = 0;
                if (cl >= 1 && cl < kBptNC && g_bpp[s].tsrc == 1)
                    got = BptGetT(g_bptp[s][cl], g_bptpOk[s][cl], ems, tr);
                else if (cl >= 1 && cl < kBptNC && g_bpp[s].tsrc == 2)
                    got = BptGet(cl, ems, tr);
                if (got) {
                    const float yw = 2.0f * std::atan2(loc[5], loc[7]);
                    const float cs = std::cos(yw), sn = std::sin(yw), pj[3] = { 0, 0, 0 }, pq[4] = { 0, 0, 0, 0 };
                    float w[3] = { loc[0] + tr[0] * cs + tr[2] * sn, loc[1] + tr[1],
                                   loc[2] - tr[0] * sn + tr[2] * cs };
                    if (g_bpp[s].lastProp == g_bpp[s].prop
                        && ::engine::object::JointLocator(g_bpp[s].prop, "spinec", const_cast<float*>(pj), const_cast<float*>(pq))) {
                        for (int k = 0; k < 3; k++)
                            c[k] = g_bpp[s].lastSet[k] + w[k] - pj[k];
                        const float dx = c[0] - loc[0], dy = c[1] - loc[1], dz = c[2] - loc[2];
                        const float dl = ::engine::math::Length3(dx, dy, dz);
                        if (dl > 1.0f)
                            for (int k = 0; k < 3; k++)
                                c[k] = loc[k] + (c[k] - loc[k]) / dl;
                    }
                    std::memcpy(g_bpp[s].lastSet, c, 12);
                    g_bpp[s].lastProp = g_bpp[s].prop;
                    PropOnBody(g_bpp[s].prop, c);
                    return;
                }
            }
            if (g_bpp[s].bpoffSt == 0 && g_bpp[s].clip) {
                PropOnBody(g_bpp[s].prop, loc);   // pose it uncorrected, then read the joints next tick
                g_bpp[s].bpoffSt = -1;
                return;
            }
            if (g_bpp[s].bpoffSt == -1) {
                float bp_[3], bq[4], pp[3], pq[4];
                const char* jn = "spinec";
                int ok = ::engine::object::JointLocator(h, jn, bp_, bq)
                    && ::engine::object::JointLocator(g_bpp[s].prop, jn, pp, pq);
                if (!ok) {
                    jn = "root";
                    ok = ::engine::object::JointLocator(h, jn, bp_, bq)
                        && ::engine::object::JointLocator(g_bpp[s].prop, jn, pp, pq);
                }
                if (ok) {
                    float d[3] = { bp_[0] - pp[0], bp_[1] - pp[1], bp_[2] - pp[2] };
                    const float L = ::engine::math::Length(d);
                    if (L > 0.15f) {
                        const float k = 0.15f / L;
                        d[0] *= k; d[1] *= k; d[2] *= k;
                    }
                    const float yw = 2.0f * std::atan2(loc[5], loc[7]);
                    const float cs = std::cos(yw), sn = std::sin(yw);
                    const float wx = loc[0] + d[0] - bp_[0], wz = loc[2] + d[2] - bp_[2];
                    g_bpp[s].bpoff[0] = wx * cs - wz * sn;
                    g_bpp[s].bpoff[2] = wx * sn + wz * cs;
                    g_bpp[s].bpoff[1] = d[1];
                    g_bpp[s].bpoffSt = ::engine::flag::Present("t2r-no-bp-offset-fix.txt") ? 2 : 1;
                } else {
                    g_bpp[s].bpoffSt = 2;
                }
            }
            if (g_bpp[s].bpoffSt == 1) {
                float bj[3], bq[4];
                if (::engine::object::JointLocator(h, "spinec", bj, bq)) {
                    const float yw = 2.0f * std::atan2(loc[5], loc[7]);
                    const float cs = std::cos(yw), sn = std::sin(yw);
                    float x = bj[0] + g_bpp[s].bpoff[0] * cs + g_bpp[s].bpoff[2] * sn;
                    float z = bj[2] - g_bpp[s].bpoff[0] * sn + g_bpp[s].bpoff[2] * cs;
                    const float dx = x - loc[0], dz = z - loc[2];
                    const float dl = ::engine::math::Len2(dx, dz);
                    if (dl > 0.6f) {
                        x = loc[0] + dx * 0.6f / dl;
                        z = loc[2] + dz * 0.6f / dl;
                    }
                    c[0] = x;
                    c[2] = z;
                }
                c[1] += g_bpp[s].bpoff[1];
            }
            PropOnBody(g_bpp[s].prop, c);
        }

        // every frame while off: animated = on the puppet's locator; rigid = hand (intro / outro)
        // or floor (loop); the hidden parts re-asserted every 200 ms
        void PupBagTick(int s, uint64_t h, double now)
        {
            float hp[3], hq[4], lb[16];
            const bool haveLoc = ::engine::object::EntityWorld(h, lb);
            if (!haveLoc)
                return;
            if (g_bpp[s].pmode == 1) {
                PupOpenOffset(s, h, lb, now);
            } else if (g_bpp[s].clip == kClipLoop) {
                if (!g_bpp[s].floorOk) {
                    if (!::engine::object::JointLocator(h, "r_hand_prop_attachment", hp, hq))
                        return;
                    g_bpp[s].floorPos[0] = hp[0];
                    g_bpp[s].floorPos[2] = hp[2];
                    g_bpp[s].floorPos[1] = lb[1] + 0.004f;
                    g_bpp[s].floorOk = 1;
                }
                PropPose(g_bpp[s].prop, g_bpp[s].floorPos, lb);
            } else {
                g_bpp[s].floorOk = 0;
                if (::engine::object::JointLocator(h, "r_hand_prop_attachment", hp, hq)) {
                    hp[1] -= 0.45f;
                    PropPose(g_bpp[s].prop, hp, lb);
                }
            }
            if (now - g_bpp[s].tHide > 200.0) {
                g_bpp[s].tHide = now;
                uint8_t* dc = ::engine::object::DrawControl(h);
                if (dc)
                    for (int i = 0; i < ::engine::backpack_prop::PartCount() && i < kPartCap; i++) {
                        const StringId64 sid = ::engine::backpack_prop::PartSid(i);
                        const int ix = ::engine::object::MeshIndex(dc, sid);
                        if (ix >= 0 && !::engine::object::MeshHidden(dc, ix))
                            ::engine::object::HideMesh(dc, sid);
                    }
            }
        }

        void PupStop(int s, float blend, const char* why)
        {
            // (no PsyncStop here: the mod's anim replication owns the puppet body stop -- the
            // ext stopped its own psync clip, which we do not play.)
            (void)blend;
            if (g_bpp[s].clip)
                TO1_LOG("bp: slot %d puppet %s stopped (%s) at t %.0f ms\n",
                    s, kClipName[g_bpp[s].clip & 3], why, Ms());
            g_bpp[s].clip = kClipNone;
            g_bpp[s].name = nullptr;
        }

        // first clip of stance st / clip the puppet's tables know (0 = none), length in *dur
        const char* ClipFind(uint64_t h, int st, int clip, float* dur)
        {
            *dur = 0;
            for (int i = 0; i < 4 && kClips[st & 3][clip & 3][i]; i++)
                if ((*dur = ::engine::anim::Len(h, kClips[st & 3][clip & 3][i])) > 0)
                    return kClips[st & 3][clip & 3][i];
            *dur = 0;
            return nullptr;
        }

        // the stance the puppet plays for the owner's stance: that one when this body knows
        // its intro (probed once per body), else the standing set
        int PupStance(int s, uint64_t h)
        {
            const int st = g_bpp[s].stance & 3;
            if (st == core::kStand)
                return st;
            if (g_bpp[s].stH != h) {
                g_bpp[s].stH = h;
                std::memset(g_bpp[s].stOk, -1, sizeof g_bpp[s].stOk);
            }
            if (g_bpp[s].stOk[st] < 0) {
                float d = 0;
                const char* nm = ClipFind(h, st, kClipIntro, &d);
                g_bpp[s].stOk[st] = nm != nullptr ? 1 : 0;
                TO1_LOG("bp: slot %d puppet %llx %s craft set: %s\n",
                    s, static_cast<unsigned long long>(h), core::StanceName(st),
                    nm != nullptr ? nm : "NOT KNOWN - the standing set plays");
            }
            return g_bpp[s].stOk[st] ? st : core::kStand;
        }

        // start `clip` on the puppet at clip time ct (ms); 0 = nothing playable. The body clip
        // itself is replayed by net/anim; here we only resolve the clip name / length (the clip
        // clock) and drive the prop.
        int PupPlay(int s, uint64_t h, int clip, double ct, float blend, double now)
        {
            const char* nm = nullptr;
            float dur = 0;
            int st = PupStance(s, h);
            nm = ClipFind(h, st, clip, &dur);
            if (!nm && st != core::kStand) {
                st = core::kStand;
                nm = ClipFind(h, st, clip, &dur);
            }
            if (!nm) {
                if (!g_bpp[s].warnedNone++)
                    TO1_LOG("bp: slot %d puppet %llx knows no %s %s craft clip (%s / %s) - no backpack anim on it\n",
                        s, static_cast<unsigned long long>(h), core::StanceName(st), kClipName[clip],
                        kClips[st][clip][0] != nullptr ? kClips[st][clip][0] : "?",
                        kClips[st][clip][1] != nullptr ? kClips[st][clip][1] : "?");
                return 0;
            }
            if (ct < 0)
                ct = 0;
            float ph = static_cast<float>(ct / (dur * 1000.0));
            if (clip == kClipLoop)
                ph -= static_cast<float>(static_cast<int>(ph));
            if (ph > 0.98f)
                ph = 0.98f;
            g_bpp[s].clip = clip;
            g_bpp[s].cst = st;   // before PropClipName: the prop clip is this stance's
            g_bpp[s].name = nm;
            g_bpp[s].dur = dur;
            g_bpp[s].h = h;
            g_bpp[s].t0 = now - static_cast<double>(ph) * dur * 1000.0;
            if (g_bpp[s].pmode == 1)
                PropClip(s, clip, ph, blend);
            TO1_LOG("bp: slot %d puppet %s %s %s (%.2f s) from %.0f ms (phase %.2f), blend %.2f, at t %.0f ms; worn bag stays on the puppet (owner stance %s)\n",
                s, core::StanceName(st), kClipName[clip], nm, dur,
                static_cast<double>(ph) * dur * 1000.0, ph, blend, now,
                core::StanceName(g_bpp[s].stance));
            return 1;
        }

        // bring the puppet to what the owner's phase / clip time says (late joiner, lost packets)
        void PupSync(int s, uint64_t h, double now)
        {
            const double ct = g_bpp[s].ctRx + (now - g_bpp[s].rxMs);
            const int ph = g_bpp[s].phase;
            if (ph == kPhaseOpen) {
                // owner changed stance mid-open (crouch <-> prone): an intro plays out, then
                // the loop of the new stance (same moment the owner's recorder switches rows)
                if (g_bpp[s].clip == kClipLoop && g_bpp[s].cst != PupStance(s, h)) {
                    TO1_LOG("bp: slot %d owner stance %s while the %s loop plays - switching loops\n",
                        s, core::StanceName(g_bpp[s].stance), core::StanceName(g_bpp[s].cst));
                    PupPlay(s, h, kClipLoop, 0, kPropBlend, now);
                    return;
                }
                if (g_bpp[s].clip == kClipIntro || g_bpp[s].clip == kClipLoop)
                    return;
                if (g_bpp[s].clip == kClipOutro) {
                    PupPlay(s, h, kClipIntro, 0, kPropBlend, now);
                    return;   // reopened mid-outro
                }
                float di = 0;
                ClipFind(h, PupStance(s, h), kClipIntro, &di);
                if (di > 0 && ct >= di * 1000.0 - 150.0)
                    PupPlay(s, h, kClipLoop, ct - di * 1000.0, kPropBlend, now);
                else
                    PupPlay(s, h, kClipIntro, ct, kPropBlend, now);
            } else if (ph == kPhaseClosing) {
                if (g_bpp[s].clip == kClipOutro)
                    return;
                float d = 0;
                ClipFind(h, PupStance(s, h), kClipOutro, &d);
                if (g_bpp[s].clip == kClipNone && (d <= 0 || ct >= d * 1000.0 - 250.0))
                    return;   // the outro is already over on the owner
                PupPlay(s, h, kClipOutro, ct, 0.2f, now);
            } else if (ph == kPhaseAbort) {
                PupStop(s, 0.2f, "owner aborted (death / down / match end)");
            } else if (ph == kPhaseIdle
                && (g_bpp[s].clip == kClipIntro || g_bpp[s].clip == kClipLoop)) {
                PupPlay(s, h, kClipOutro, 0, 0.2f, now);
            }
        }

        void PupTick(double now)
        {
            const int live = net::player_status::MatchLive() ? 1 : 0;
            const int me = net::session::MySlot();
            for (int s = 0; s < kMaxNetPlayers; s++) {
                if (s == me)
                    continue;
                if (!g_bpp[s].clip && g_bpp[s].phase == kPhaseIdle && !g_bpp[s].off && !g_bpp[s].prop)
                    continue;
                const uint64_t h = live ? PuppetHandle(s) : 0;
                if ((g_bpp[s].clip || g_bpp[s].off) && g_bpp[s].h && g_bpp[s].h != h) {
                    TO1_LOG("bp: slot %d puppet changed %llx -> %llx mid %s - state cleared\n",
                        s, static_cast<unsigned long long>(g_bpp[s].h),
                        static_cast<unsigned long long>(h), kClipName[g_bpp[s].clip & 3]);
                    g_bpp[s].clip = kClipNone;
                    g_bpp[s].name = nullptr;
                    g_bpp[s].phase = kPhaseIdle;
                    PupPropKill(s, live);
                    g_bpp[s].off = 0;
                    ::engine::armor_rig::SetPupBagOff(s, false);
                    g_bpp[s].wantOff = 0;
                    continue;
                }
                if (!h) {
                    g_bpp[s].phase = kPhaseIdle;
                    PupPropKill(s, live);
                    g_bpp[s].off = 0;
                    ::engine::armor_rig::SetPupBagOff(s, false);
                    g_bpp[s].wantOff = 0;
                    continue;
                }
                // A puppet in a paired move (execution / pull-out) plays no craft clip: the pair
                // owns its body.
                const char* clr =
                    !live ? "match end"
                    : net::player_status::PuppetDowned(s) ? "downed"
                    : net::player_status::PuppetDeadHere(s) ? "dead"
                    : gameplay::melee::PuppetFrozenForExecution(s) ? "in a paired move"
                    : nullptr;
                if (clr) {
                    PupStop(s, 0.2f, clr);
                    PupBagOn(s, h, live, clr);
                    g_bpp[s].phase = kPhaseIdle;
                    g_bpp[s].wantOff = 0;
                    continue;
                }
                if ((g_bpp[s].phase == kPhaseOpen || g_bpp[s].phase == kPhaseClosing)
                    && now - g_bpp[s].rxMs > kPupStaleMs) {
                    TO1_LOG("bp: slot %d no backpack message for %.0f ms while %s - taken as closed\n",
                        s, now - g_bpp[s].rxMs, kPhaseName[g_bpp[s].phase]);
                    g_bpp[s].phase = kPhaseIdle;
                    g_bpp[s].wantOff = 0;
                }
                PupSync(s, h, now);
                if (!PupOffDisabled()) {
                    if (g_bpp[s].enterPred <= 0)
                        g_bpp[s].enterPred = kDefaultEnterMs;
                    const int early = g_bpp[s].phase == kPhaseOpen && g_bpp[s].clip == kClipIntro;
                    const int go = g_bpp[s].wantOff
                        || (early && now - g_bpp[s].t0 >= g_bpp[s].enterPred);
                    if ((g_bpp[s].wantOff || early) && !g_bpp[s].off)
                        PupBagOff(s, h, now, go);
                    else if (!g_bpp[s].off && g_bpp[s].prop && !g_bpp[s].wantOff) {
                        TO1_LOG("bp: slot %d readied prop not used (no swap in the intro) - removed\n", s);
                        PupPropKill(s, live);
                    } else if (!g_bpp[s].wantOff && g_bpp[s].off
                        && !(g_bpp[s].phase == kPhaseOpen && now - g_bpp[s].tOff < 800.0))
                        PupBagOn(s, h, live, "owner's bag back on");
                    if (g_bpp[s].off && g_bpp[s].prop)
                        PupBagTick(s, h, now);
                }
                if (!g_bpp[s].clip)
                    continue;
                const double el = now - g_bpp[s].t0, len = g_bpp[s].dur * 1000.0;
                if (g_bpp[s].clip == kClipIntro && el >= len - 150.0) {
                    if (g_bpp[s].phase == kPhaseOpen)
                        PupPlay(s, h, kClipLoop, 0, 0.2f, now);
                } else if (g_bpp[s].clip == kClipLoop && el >= len - 150.0) {
                    PupPlay(s, h, kClipLoop, 0, 0.15f, now);
                } else if (g_bpp[s].clip == kClipOutro && el >= len - 250.0) {
                    PupStop(s, 0.25f, "outro done");
                    if (g_bpp[s].phase == kPhaseClosing)
                        g_bpp[s].phase = kPhaseIdle;
                }
            }
        }

} // namespace net::match::backpack::bpdetail
