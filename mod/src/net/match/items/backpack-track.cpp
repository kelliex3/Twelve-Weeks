#include "net/match/items/backpack-internal.hpp"

namespace net::match::backpack::bpdetail {


        bool BptOff()   { return ::engine::flag::Present("t2r-no-bp-track.txt"); }
        bool BptRecOn() { return ::engine::flag::Present("t2r-bp-record.txt"); }


        // gap-tolerant read: between the nearest recorded samples around the clip time, held
        // at the first / last one outside them
        int BptGetT(const float (*tb)[3], const uint8_t* ok, double ms, float* out)
        {
            if (ms < 0)
                ms = 0;
            double f = ms / kBptDt;
            int i = static_cast<int>(f);
            if (i > kBptN - 1)
                i = kBptN - 1;
            int a = i, b = i + 1;
            while (a >= 0 && !ok[a])
                a--;
            while (b < kBptN && !ok[b])
                b++;
            if (a < 0 && b >= kBptN)
                return 0;
            if (a < 0) {
                std::memcpy(out, tb[b], 12);
                return 1;
            }
            if (b >= kBptN) {
                std::memcpy(out, tb[a], 12);
                return 1;
            }
            float t = static_cast<float>((f - a) / static_cast<double>(b - a));
            if (t < 0)
                t = 0;
            if (t > 1)
                t = 1;
            for (int k = 0; k < 3; k++)
                out[k] = tb[a][k] + (tb[b][k] - tb[a][k]) * t;
            return 1;
        }

        // usable = at least 16 samples (400 ms) and no hole over 200 ms between the first and last
        int BptComplete(const uint8_t* ok, int* nOut)
        {
            int n = 0, last = -1, gap = 0;
            for (int i = 0; i < kBptN; i++)
                if (ok[i]) {
                    if (last >= 0 && i - last > gap)
                        gap = i - last;
                    last = i;
                    n++;
                }
            if (nOut)
                *nOut = n;
            return n >= 16 && gap <= 8;
        }

        void BptrLoad()
        {
            int nf = 0, nh = 0;
            {   // private generated bp_track.h seeds (guarded, absent in a normal build)
                for (int k = 0; k < BPTR_H_N; k++)
                    if (BPTR_H[k].c >= 1 && BPTR_H[k].c < kBptNC && BPTR_H[k].i < kBptN
                        && core::ValidRootSample(BPTR_H[k].v)) {
                        std::memcpy(g_bptr[BPTR_H[k].c][BPTR_H[k].i], BPTR_H[k].v, 28);
                        g_bptrOk[BPTR_H[k].c][BPTR_H[k].i] = 1;
                        nh++;
                    }
                if (!kHaveBuiltInTrackSeeds)
                    TO1_LOG("bptrack: no built-in root seeds compiled - supply "
                            "TO1_BP_TRACK_DATA / bp_track_generated.hpp to add them\n");
            }
            FILE* f = ::engine::exe_side::Open(kBptrFile, "rb");
            if (f) {
                uint32_t mg = 0;
                static float tb[kBptNC][kBptN][7];
                static uint8_t okb[kBptNC][kBptN];
                int rows = 0;
                std::memset(okb, 0, sizeof okb);
                if (fread(&mg, 4, 1, f) == 1)
                    rows = mg == kBptrMagic2 ? kBptNC : mg == kBptrMagic ? 4 : 0;
                if (rows
                    && fread(okb, static_cast<size_t>(rows) * kBptN, 1, f) == 1
                    && fread(tb, static_cast<size_t>(rows) * kBptN * 28, 1, f) == 1)
                    for (int c = 1; c < rows; c++)
                        for (int i = 0; i < kBptN; i++)
                            if (okb[c][i] && core::ValidRootSample(tb[c][i])) {
                                std::memcpy(g_bptr[c][i], tb[c][i], 28);
                                g_bptrOk[c][i] = 1;
                                g_bptrDirty[c][i] = 1;
                                nf++;
                            }
                fclose(f);
            }
            TO1_LOG("bptrack: %d root samples from bp_track.h, %d from %s (own opens of earlier sessions, sent to the peers)\n",
                nh, nf, kBptrFile);
        }

        void BptLoadHeader()
        {
            if (g_bptInit)
                return;
            g_bptInit = 1;
            int nh = 0;
            {   // private generated bp_track.h seeds (guarded, absent in a normal build)
                for (int k = 0; k < BPT_H_N; k++)
                    if (BPT_H[k].c >= 1 && BPT_H[k].c < kBptNC && BPT_H[k].i < kBptN) {
                        std::memcpy(g_bpt[BPT_H[k].c][BPT_H[k].i], BPT_H[k].v, 12);
                        g_bptOk[BPT_H[k].c][BPT_H[k].i] = 1;
                        nh++;
                    }
                if (!kHaveBuiltInTrackSeeds)
                    TO1_LOG("bptrack: no built-in seeds compiled (define TO1_BP_TRACK_DATA and "
                            "supply bp_track_generated.hpp) - live / file tracks only\n");
            }
            int nf = 0;
            FILE* f = ::engine::exe_side::Open(kBptFile, "rb");
            if (f) {
                uint32_t mg = 0;
                static float tb[kBptNC][kBptN][3];
                static uint8_t okb[kBptNC][kBptN];
                int rows = 0;
                std::memset(okb, 0, sizeof okb);
                if (fread(&mg, 4, 1, f) == 1)
                    rows = mg == kBptMagic2 ? kBptNC : mg == kBptMagic ? 4 : 0;
                if (rows
                    && fread(okb, static_cast<size_t>(rows) * kBptN, 1, f) == 1
                    && fread(tb, static_cast<size_t>(rows) * kBptN * 12, 1, f) == 1)
                    for (int c = 1; c < rows; c++)
                        for (int i = 0; i < kBptN; i++)
                            if (okb[c][i] && core::ValidSample(tb[c][i])) {
                                std::memcpy(g_bpt[c][i], tb[c][i], 12);
                                g_bptOk[c][i] = 1;
                                g_bptDirty[c][i] = 1;
                                nf++;
                            }
                fclose(f);
            }
            TO1_LOG("bptrack: %d recorded samples from bp_track.h, %d from %s (own opens of earlier sessions, sent to the peers)\n",
                nh, nf, kBptFile);
            BptrLoad();
        }

        void BptSave()
        {
            FILE* f = ::engine::exe_side::Open(kBptFile, "wb");
            if (!f) {
                TO1_LOG("bptrack: cannot write %s\n", kBptFile);
                return;
            }
            uint32_t mg = kBptMagic2;
            fwrite(&mg, 4, 1, f);
            fwrite(g_bptOk, sizeof g_bptOk, 1, f);
            fwrite(g_bpt, sizeof g_bpt, 1, f);
            fclose(f);
        }

        void BptrSave()
        {
            FILE* f = ::engine::exe_side::Open(kBptrFile, "wb");
            if (!f) {
                TO1_LOG("bptrack: cannot write %s\n", kBptrFile);
                return;
            }
            uint32_t mg = kBptrMagic2;
            fwrite(&mg, 4, 1, f);
            fwrite(g_bptrOk, sizeof g_bptrOk, 1, f);
            fwrite(g_bptr, sizeof g_bptr, 1, f);
            fclose(f);
        }

        int BptGet(int clip, double ms, float* out)
        {
            BptLoadHeader();
            if (!core::ValidChunkRow(clip))
                return 0;
            return BptGetT(g_bpt[clip], g_bptOk[clip], ms, out);
        }

        // gap tolerant as BptGetT; the rotation is blended in the same hemisphere and renormalised
        int BptrGetT(const float (*tb)[7], const uint8_t* ok, double ms, float* out)
        {
            if (ms < 0)
                ms = 0;
            double f = ms / kBptDt;
            int i = static_cast<int>(f);
            if (i > kBptN - 1)
                i = kBptN - 1;
            int a = i, b = i + 1;
            while (a >= 0 && !ok[a])
                a--;
            while (b < kBptN && !ok[b])
                b++;
            if (a < 0 && b >= kBptN)
                return 0;
            if (a < 0) {
                std::memcpy(out, tb[b], 28);
                return 1;
            }
            if (b >= kBptN) {
                std::memcpy(out, tb[a], 28);
                return 1;
            }
            float t = static_cast<float>((f - a) / static_cast<double>(b - a));
            if (t < 0)
                t = 0;
            if (t > 1)
                t = 1;
            const float sg =
                tb[a][3] * tb[b][3] + tb[a][4] * tb[b][4] + tb[a][5] * tb[b][5] + tb[a][6] * tb[b][6] < 0
                    ? -1.0f : 1.0f;
            for (int k = 0; k < 3; k++)
                out[k] = tb[a][k] + (tb[b][k] - tb[a][k]) * t;
            float n = 0;
            for (int k = 3; k < 7; k++) {
                out[k] = tb[a][k] + (sg * tb[b][k] - tb[a][k]) * t;
                n += out[k] * out[k];
            }
            n = engine::math::QuatLength(out + 3);   // the quat part is 4 wide
            if (n < 1e-3f)
                return 0;
            for (int k = 3; k < 7; k++)
                out[k] /= n;
            return 1;
        }

        int BptrValid(const float* v)
        {
            return core::ValidRootSample(v) ? 1 : 0;
        }

        // ---- quaternion helpers (ext Qrotv / BpQmul) -------------------------------------
        void Qrotv(const float* q, const float* v, float* o)
        {
            ::engine::math::QRotate(q, v, o);
        }

        void BpQmul(const float* a, const float* b, float* o)
        {
            ::engine::math::QMul(a, b, o);
        }

        // ---- own sampling (ext BptOwnSample / BptrOwnSample) ------------------------------
        int BptrProcLoc(uint8_t* pr, float* l8)
        {
            if (!::engine::transform::ProcessWorld(reinterpret_cast<uintptr_t>(pr), l8))
                return 0;
            return core::ValidRootSample(l8) ? 1 : 0;
        }

        // owner: the prop root relative to the body locator:
        //   p = conj(qb) (p_prop - p_body), q = conj(qb) q_prop
        void BptrOwnSample(uint8_t* pr, const float* loc, int clip, int i)
        {
            float l8[8];
            if (!BptrProcLoc(pr, l8)) {
                static int nb;
                if (nb++ < 3)
                    TO1_LOG("bptrack: own prop root locator unreadable (proc %p)\n", static_cast<void*>(pr));
                return;
            }
            const float cq[4] = { -loc[4], -loc[5], -loc[6], loc[7] };
            const float d[3] = { l8[0] - loc[0], l8[1] - loc[1], l8[2] - loc[2] };
            float v[7];
            Qrotv(cq, d, v);
            BpQmul(cq, l8 + 4, v + 3);
            if (!BptrValid(v))
                return;
            std::memcpy(g_bptr[clip][i], v, 28);
            g_bptrOk[clip][i] = 1;
            g_bptrDirty[clip][i] = 1;
            g_bptrOpenN[clip]++;
            g_bptrLive++;
            static int nl;
            if (nl < 8 && (i % 10) == 0) {
                nl++;
                TO1_LOG("bptrack: own prop root clip %d idx %d rel pos %.3f %.3f %.3f quat %.3f %.3f %.3f %.3f\n",
                    clip, i, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
            }
        }

        void BptOpenDone();

        void BptrOpenDone()
        {
            int n[kBptNC] = { 0 };
            const int b = core::BPT_C(g_bpo.stance, 0);
            for (int c = 1; c < kBptNC; c++) {
                BptComplete(g_bptrOk[c], &n[c]);
                for (int i = 0; i < kBptN; i++)
                    if (g_bptrOk[c][i])
                        g_bptrDirty[c][i] = 1;
            }
            TO1_LOG("bptrack: own %s open root samples intro %d / loop %d / outro %d (%s root track now %d / %d / %d), saved to %s\n",
                core::StanceName(g_bpo.stance),
                g_bptrOpenN[b + 1], g_bptrOpenN[b + 2], g_bptrOpenN[b + 3],
                core::StanceName(g_bpo.stance), n[b + 1], n[b + 2], n[b + 3], kBptrFile);
            std::memset(g_bptrOpenN, 0, sizeof g_bptrOpenN);
            if (g_bptrLive)
                BptrSave();
        }

        // own close: log what this open recorded, save it, resend the whole track
        void BptOpenDone()
        {
            BptLoadHeader();
            int n[kBptNC] = { 0 };
            const int b = core::BPT_C(g_bpo.stance, 0);
            for (int c = 1; c < kBptNC; c++) {
                BptComplete(g_bptOk[c], &n[c]);
                for (int i = 0; i < kBptN; i++)
                    if (g_bptOk[c][i])
                        g_bptDirty[c][i] = 1;
            }
            TO1_LOG("bptrack: own %s open recorded intro %d / loop %d / outro %d samples (%s track now %d / %d / %d), saved to %s, resending to the peers\n",
                core::StanceName(g_bpo.stance),
                g_bptOpenN[b + 1], g_bptOpenN[b + 2], g_bptOpenN[b + 3],
                core::StanceName(g_bpo.stance), n[b + 1], n[b + 2], n[b + 3], kBptFile);
            std::memset(g_bptOpenN, 0, sizeof g_bptOpenN);
            if (g_bptLive)
                BptSave();
            BptrOpenDone();
        }

        // ---- own stance / snapshot (ext BpOwnStanceMeasure / bpt_snap_take / bpt_rec_abort)
        int OwnStanceMeasure(unsigned* raw)
        {
            // supine before prone: a supine body may answer player-is-prone? too. The
            // natives return ~0ULL when missing; only their low byte is the answer.
            const uint64_t pr = PLAYER::IS_PRONE();
            const uint64_t su = DC::Call<"player-is-supine?">();
            const uint64_t cr = PLAYER::IS_CROUCHED();
            const unsigned r =
                  (pr != static_cast<uint64_t>(-1) && (pr & 0xff) ? core::kRawProne : 0u)
                | (su != static_cast<uint64_t>(-1) && (su & 0xff) ? core::kRawSupine : 0u)
                | (cr != static_cast<uint64_t>(-1) && (cr & 0xff) ? core::kRawCrouch : 0u);
            if (raw)
                *raw = r;
            return core::MeasureStance(r);
        }

        void BpSend(double now);

        void BptSnapTake(int row, double tPhase)
        {
            if (row == g_bptSnapRow && tPhase == g_bptSnapT)
                return;
            g_bptSnapRow = row;
            g_bptSnapT = tPhase;
            std::memcpy(g_bptSnap, g_bpt[row], sizeof g_bptSnap);
            std::memcpy(g_bptSnapOk, g_bptOk[row], sizeof g_bptSnapOk);
            std::memcpy(g_bptrSnap, g_bptr[row], sizeof g_bptrSnap);
            std::memcpy(g_bptrSnapOk, g_bptrOk[row], sizeof g_bptrSnapOk);
        }

        void BptRecAbort(const char* why, double now)
        {
            if (g_bpo.recStop)
                return;
            g_bpo.recStop = 1;
            const int row = g_bptSnapRow;
            const int n = row >= 1 && row < kBptNC ? g_bptOpenN[row] : 0;
            if (n > 0) {
                std::memcpy(g_bpt[row], g_bptSnap, sizeof g_bptSnap);
                std::memcpy(g_bptOk[row], g_bptSnapOk, sizeof g_bptSnapOk);
                std::memcpy(g_bptr[row], g_bptrSnap, sizeof g_bptrSnap);
                std::memcpy(g_bptrOk[row], g_bptrSnapOk, sizeof g_bptrSnapOk);
                for (int i = 0; i < kBptN; i++) {
                    g_bptDirty[row][i] = g_bptOk[row][i];
                    g_bptrDirty[row][i] = g_bptrOk[row][i];
                }
                g_bptOpenN[row] = 0;
                g_bptrOpenN[row] = 0;
            }
            TO1_LOG("bptrack: own recording paused (%s, %s %.0f ms in): %d samples of track row %d dropped (the row is back to before this open)\n",
                why, kPhaseName[g_bpo.phase & 3], now - g_bpo.tPhase, n, row);
        }

        void BpOwnStanceTick(double now)
        {
            if (now < g_bpo.stNext)
                return;
            unsigned raw = 0;
            const int st = OwnStanceMeasure(&raw);
            const int prevStance = g_bpo.stance;
            const core::FollowOutcome outcome = core::FollowStep(
                g_bpo.phase, now, st, g_bpo.stance, g_bpo.stIdle,
                g_bpo.stCand, g_bpo.stCandN, g_bpo.stNext);
            if (outcome == core::FollowOutcome::kIdleSample)
                return;
            // A body read off the latched stance pauses the recorder and drops that clip's
            // samples (A/B: the crouch outro root rose 0.7 m and the puppets replayed it).
            // The standing loop's own crouch read is not a stance change.
            if (st != g_bpo.stance && !(g_bpo.stance == core::kStand && st == core::kCrouch)
                && !g_bpo.recStop && g_bpo.phase != kPhaseIdle) {
                char w[96];
                std::snprintf(w, sizeof w, "own stance read %s while %s (latched %s)",
                    core::StanceName(st), kPhaseName[g_bpo.phase & 3],
                    core::StanceName(g_bpo.stance & 3));
                BptRecAbort(w, now);
            }
            {
                static int lastRaw = -1, nl;
                if (raw != static_cast<unsigned>(lastRaw) && nl < 200) {
                    nl++;
                    TO1_LOG("bp: own stance read %s (prone %d supine %d crouched %d) while %s %.0f ms in, latched %s\n",
                        core::StanceName(st), raw & core::kRawProne ? 1 : 0,
                        raw & core::kRawSupine ? 1 : 0, raw & core::kRawCrouch ? 1 : 0,
                        kPhaseName[g_bpo.phase & 3], now - g_bpo.tPhase,
                        core::StanceName(prevStance & 3));
                }
                lastRaw = static_cast<int>(raw);
            }
            if (outcome != core::FollowOutcome::kConfirmed)
                return;
            TO1_LOG("bp: own stance %s -> %s while open (%.0f ms in) - sent to the puppets now\n",
                core::StanceName(prevStance), core::StanceName(st), now - g_bpo.tPhase);
            g_bpo.recLoopT0 = now;
            g_bpo.recStop = 0;
            TO1_LOG("bptrack: own recorder switches to the %s loop row (clock from now, as the puppets' loop switch)\n",
                core::StanceName(st));
            BpSend(now);
            g_bpo.tChange = now;
            g_bpo.copies = 2;
            g_bpo.nextSend = now + 100.0;
        }

        // ---- own phase (ext BpSend / BpOwnSet) -------------------------------------------
        void BpSend(double now)
        {
            core::BpMsg m{};
            m.ver = kVer;
            m.phase = static_cast<uint8_t>(g_bpo.phase);
            m.bagoff = static_cast<uint8_t>(::engine::backpack_prop::Hid() != 0);
            m.seq = g_bpo.seq;
            const double el = now - g_bpo.tPhase;
            m.el_ms = el > 0 ? static_cast<uint32_t>(el) : 0;
            m.enter_ms = g_bpo.enterMs;
            m.leave_ms = g_bpo.leaveMs;
            m.stance = static_cast<uint8_t>(g_bpo.stance & 3);
            uint8_t b[core::BP_MSG_LEN];
            core::Encode(m, b);
            net::session::SendEventRaw(kMsgBackpack, b, static_cast<uint8_t>(core::BP_MSG_LEN));
        }

        void BptOwnSample(double now)
        {
            if ((g_bpo.phase != kPhaseOpen && g_bpo.phase != kPhaseClosing)
                || !::engine::backpack_prop::Hid() || BptOff() || g_bpo.recStop)
                return;
            const ::engine::backpack_prop::State bs = ::engine::backpack_prop::Query();
            if (!bs.ctrl || bs.vis != 1
                || !::engine::ptr::Readable(reinterpret_cast<uintptr_t>(bs.ctrl) + 0x198, 8))
                return;
            uint8_t* hh = *reinterpret_cast<uint8_t**>(bs.ctrl + 0x198);
            uint8_t* pr = (hh && ::engine::ptr::Readable(reinterpret_cast<uintptr_t>(hh), 16))
                ? *reinterpret_cast<uint8_t**>(hh + 8) : nullptr;
            const uint64_t ph = (pr && ::engine::ptr::Readable(reinterpret_cast<uintptr_t>(pr), 0xd0))
                ? *reinterpret_cast<uint64_t*>(pr + 0xc0) : 0;
            if (!ph)
                return;
            const double el = now - g_bpo.tPhase;
            const core::OwnClipChoice choice = core::ChooseOwnClip(
                g_bpo.phase, el, g_bpo.stance, g_bpo.recLoopT0, now);
            const int clip = core::BPT_C(g_bpo.stance, choice.clip);
            const double ms = choice.ms;
            float lb[16];
            const float* loc = ::engine::object::LocalPlayerWorld(lb) ? lb : nullptr;
            float pj[3], pq[4];
            if (!loc || !::engine::object::JointLocator(SID("player"), "spinec", pj, pq))
                return;
            const float yw = ::engine::math::YawFromQuat(loc + 4);
            const float cs = std::cos(yw), sn = std::sin(yw);
            const float dx = pj[0] - loc[0], dz = pj[2] - loc[2];
            const float r[3] = { dx * cs - dz * sn, pj[1] - loc[1], dx * sn + dz * cs };
            if (!core::ValidSample(r))
                return;
            const int i = static_cast<int>(ms / kBptDt + 0.5);
            if (i < 0 || i >= kBptN)
                return;
            BptLoadHeader();
            BptSnapTake(clip, g_bpo.tPhase);
            std::memcpy(g_bpt[clip][i], r, 12);
            g_bptOk[clip][i] = 1;
            g_bptLive++;
            g_bptDirty[clip][i] = 1;
            g_bptOpenN[clip]++;
            BptrOwnSample(pr, loc, clip, i);
            if (BptRecOn()) {
                static int nl;
                if (nl < 400) {
                    nl++;
                    TO1_LOG("bptrack: %s clip %d idx %d rel %.4f %.4f %.4f\n",
                        core::StanceName(g_bpo.stance & 3), clip, i, r[0], r[1], r[2]);
                }
            }
        }

        int BptrSendOne()
        {
            for (int c = 1; c < kBptNC; c++) {
                int i0 = 0;
                while (i0 < kBptN && !g_bptrDirty[c][i0])
                    i0++;
                if (i0 >= kBptN)
                    continue;
                core::BptrChunk b{};
                b.hdr.ver = kBptrVer;
                b.hdr.row = static_cast<uint8_t>(c);
                b.hdr.first = static_cast<uint16_t>(i0);
                int n = 0;
                for (int i = i0; i < kBptN && n < kBptrChunk; i++, n++) {
                    core::BptrRow& e = b.rows[n];
                    e.ok = g_bptrOk[c][i];
                    if (e.ok) {
                        for (int k = 0; k < 3; k++)
                            e.pos[k] = static_cast<int16_t>(std::lrintf(g_bptr[c][i][k] * 1000.0f));
                        for (int k = 0; k < 4; k++)
                            e.rot[k] = static_cast<int16_t>(std::lrintf(g_bptr[c][i][k + 3] * 32767.0f));
                    }
                    g_bptrDirty[c][i] = 0;
                }
                b.hdr.n = static_cast<uint8_t>(n);
                net::session::SendEventRaw(kMsgBackpack, reinterpret_cast<const uint8_t*>(&b),
                    static_cast<uint8_t>(sizeof(core::ChunkHeader) + static_cast<size_t>(n) * sizeof(core::BptrRow)));
                return 1;
            }
            return 0;
        }

        // MSG_BACKPACK track chunk: [u8 0x54][u8 clip][u16 first idx][u8 n][u8 0] then
        // n x {u8 has, i16 x, i16 y, i16 z} (mm, body yaw frame).
        void BptSendTick(double now)
        {
            static double next;
            static int alt;
            if (now < next || !net::player_status::MatchLive())
                return;
            if ((alt++ & 1) && BptrSendOne()) {
                next = now + 50.0;
                return;
            }
            for (int c = 1; c < kBptNC; c++) {
                int i0 = 0;
                while (i0 < kBptN && !g_bptDirty[c][i0])
                    i0++;
                if (i0 >= kBptN)
                    continue;
                core::BptChunk b{};
                b.hdr.ver = kBptVer;
                b.hdr.row = static_cast<uint8_t>(c);
                b.hdr.first = static_cast<uint16_t>(i0);
                int n = 0;
                for (int i = i0; i < kBptN && n < kBptChunk; i++, n++) {
                    core::BptRow& e = b.rows[n];
                    e.ok = g_bptOk[c][i];
                    if (e.ok)
                        for (int k = 0; k < 3; k++)
                            e.q[k] = static_cast<int16_t>(std::lrintf(g_bpt[c][i][k] * 1000.0f));
                    g_bptDirty[c][i] = 0;
                }
                b.hdr.n = static_cast<uint8_t>(n);
                net::session::SendEventRaw(kMsgBackpack, reinterpret_cast<const uint8_t*>(&b),
                    static_cast<uint8_t>(sizeof(core::ChunkHeader) + static_cast<size_t>(n) * sizeof(core::BptRow)));
                next = now + 50.0;
                return;
            }
            if (BptrSendOne())
                next = now + 50.0;
        }

        void BptNetRecv(int s, const uint8_t* b, uint64_t len)
        {
            const unsigned first = static_cast<unsigned>(b[2]) | (static_cast<unsigned>(b[3]) << 8);
            const unsigned n = b[4];
            if (!core::ValidChunk(b[1], first, n, static_cast<std::size_t>(len), core::kBptStride))
                return;
            const int c = b[1], i0 = static_cast<int>(first);
            for (unsigned j = 0; j < n; j++) {
                const uint8_t* e = b + core::kChunkHeaderLen + j * core::kBptStride;
                int16_t q[3];
                std::memcpy(q, e + 1, 6);
                if (!e[0])
                    continue;    // a hole in the owner's track: keep what we had there
                g_bptpOk[s][c][i0 + static_cast<int>(j)] = 1;
                for (int k = 0; k < 3; k++)
                    g_bptp[s][c][i0 + static_cast<int>(j)][k] = q[k] / 1000.0f;
            }
            if (!g_bptNrx[s]++ || g_bptNrx[s] % 50 == 0) {
                int nn;
                BptComplete(g_bptpOk[s][c], &nn);
                TO1_LOG("bptrack: slot %d track chunk %d (row %d idx %d+%u, that row now %d samples)\n",
                    s, g_bptNrx[s], c, i0, n, nn);
            }
        }

        void BptrNetRecv(int s, const uint8_t* b, uint64_t len)
        {
            const unsigned first = static_cast<unsigned>(b[2]) | (static_cast<unsigned>(b[3]) << 8);
            const unsigned n = b[4];
            if (!core::ValidChunk(b[1], first, n, static_cast<std::size_t>(len), core::kBptrStride))
                return;
            const int c = b[1], i0 = static_cast<int>(first);
            for (unsigned j = 0; j < n; j++) {
                const uint8_t* e = b + core::kChunkHeaderLen + j * core::kBptrStride;
                int16_t q[7];
                std::memcpy(q, e + 1, 14);
                if (!e[0])
                    continue;
                float v[7];
                for (int k = 0; k < 3; k++)
                    v[k] = q[k] / 1000.0f;
                for (int k = 3; k < 7; k++)
                    v[k] = q[k] / 32767.0f;
                if (!BptrValid(v))
                    continue;
                std::memcpy(g_bptrp[s][c][i0 + static_cast<int>(j)], v, 28);
                g_bptrpOk[s][c][i0 + static_cast<int>(j)] = 1;
            }
            if (!g_bptrNrx[s]++ || g_bptrNrx[s] % 50 == 0) {
                int nn;
                BptComplete(g_bptrpOk[s][c], &nn);
                TO1_LOG("bptrack: slot %d root chunk %d (row %d idx %d+%u, that row now %d samples)\n",
                    s, g_bptrNrx[s], c, i0, n, nn);
            }
        }

} // namespace net::match::backpack::bpdetail
