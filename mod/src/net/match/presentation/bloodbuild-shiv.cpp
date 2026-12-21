#include "net/match/presentation/bloodbuild-internal.hpp"

namespace net::match::bloodbuild::detail {
    // Throat-slash moves: the 2013 pairs, the finishers whose victim clip cuts the neck,
    // and the contextual takedowns with a neck slice (the clip's gush row = the cut).
    // *at = ms from the move's start.
    int BbThroatMove(double* at, double dflt)
    {
        *at = dflt;
        const ::net::anim::paired::State& ps = ::net::anim::paired::Get();
        const uint64_t mv = ps.move;
        if (ps.kind == ::net::anim::paired::kCtxdown) {
            const int np = ::gameplay::ctxdown::Count();
            for (int pr = 0; pr < np; pr++) {
                const char* nm = ::gameplay::ctxdown::At(pr).name;
                if (SID(nm) != mv)
                    continue;
                if (!std::strstr(nm, "neck-slice") && !std::strstr(nm, "neck-chop"))
                    return 0;
                const int ns = ::gameplay::ctxdown::At(pr).nseg;
                for (int k = 0; k < kCtxFxCount; k++) {   // the gush row = the moment of the cut
                    if (!kCtxFx[k].pair || std::strcmp(kCtxFx[k].pair, nm)
                        || kCtxFx[k].role != 1 || !kCtxFx[k].jn
                        || std::strcmp(kCtxFx[k].jn, "neck") || !kCtxFx[k].pn
                        || !std::strstr(kCtxFx[k].pn, "ribbon-pulse")
                        || kCtxFx[k].seg >= ns)
                        continue;
                    double st = 0;
                    for (int i = 0; i < kCtxFx[k].seg; i++)
                        st += ::gameplay::ctxdown::SegLen(pr, i) * 1000.0;
                    *at = st + kCtxFx[k].ms;
                    return 1;
                }
                return 1;
            }
            return 0;
        }
        const int m = ::gameplay::melee2013::ByMove(mv);
        if (m >= 0) {
            for (const char* t : kMxThroat)
                if (!std::strcmp(::gameplay::melee2013::At(m).name, t))
                    return 1;
            return 0;
        }
#ifdef T2R_DATA_CTX_FX
        for (size_t i = 0; i < sizeof FIN_ANIMS / sizeof FIN_ANIMS[0]; i++)
            if (FIN_ANIMS[i].move == mv) {
                for (const char* t : kFinThroat)
                    if (std::strstr(FIN_ANIMS[i].vic, t))
                        return 1;
                return 0;
            }
#endif
        return 0;
    }

    // the shiv kills whose blade goes through the NECK, with the contact time (ms).
    int BbShivNeck(double* at)
    {
        static const struct { const char* n; double ms; } kT[] = {
            { "shiv-stealth-back", 330.0 },
            { "fist-insta-shiv-stand-back", 1100.0 },
            { "shiv-ground-execution-right", 2200.0 },
        };
        const ::net::anim::paired::State& ps = ::net::anim::paired::Get();
        if (ps.kind != ::net::anim::paired::kMeleeExec)
            return 0;
        const int m = ::gameplay::melee2013::ByMove(ps.move);
        if (m < 0)
            return 0;
        for (const auto& t : kT)
            if (!std::strcmp(::gameplay::melee2013::At(m).name, t.n)) {
                *at = t.ms;
                return 1;
            }
        return 0;
    }

    // one queued effect on a body (the engine event path for the masks, a group spawn for
    // the dirt / wipe).
    void BbDo(const BbPend* p)
    {
        static int nl;
        static uint64_t mudFail;
        const uint64_t ent = BbEnt(p->who);
        if (!ent)
            return;
        if (p->kind == kBkMud || p->kind == kBkClear) {
            const char* nm = p->kind == kBkMud ? "nav-prone-mud-mask" : "bm-blood-clear-eff";
            const uint64_t r = engine::vfx::ArmorFxSpawn(SID(nm), ent, "root");
            const int ok = (r && r != ~0ULL) ? 1 : 0;
            if (ok)
                g_bbFired++;
            else
                g_bbFailed++;
            if (nl < 60 || (!ok && mudFail++ < 4)) {
                nl++;
                TO1_LOG("[BLOOD] %s on %s -> %llx%s\n", nm, BbName(p->who),
                    static_cast<unsigned long long>(r), ok ? "" : " (not spawned)");
            }
            return;
        }
        if (p->kind == kBkSpurt) {
            const BbFx* s = &g_bbSp[p->zone];
            if (!s->ok || engine::clipfx::Off() || !engine::clipfx::Check())
                return;
            uint8_t* so = engine::clipfx::ObjOf(ent);
            if (!so) {
                TO1_LOG("[BLOOD] shiv blood: %s %s at %.0f ms on %s -> body not found\n",
                    p->tag, s->nm, p->at, BbName(p->who));
                return;
            }
            if (engine::vfx::Stream(SID(s->nm))) {   // GPU-compute stream: needs a free entry
                uint8_t* m = engine::vfx::Rtmgr();
                if (m && engine::vfx::Used(m) >= engine::vfx::kComputeEntries
                    && p->tries < 8) {
                    if (p->tries == 0)
                        engine::vfx::MakeRoom(m);
                    for (int i = 0; i < kQueue; i++)
                        if (!g_bbQ[i].kind) {
                            g_bbQ[i] = *p;
                            g_bbQ[i].tries++;
                            g_bbQ[i].due = PsyncMs() + 20.0;
                            break;
                        }
                    return;
                }
            }
            const uint64_t r = engine::clipfx::Fire(so, s->clip, &s->e, so == BbMe());
            if (r)
                g_bbFired++;
            else
                g_bbFailed++;
            TO1_LOG("[BLOOD] shiv blood: %s %s at %.0f ms on %s -> %s %llx\n", p->tag,
                s->nm, p->at, BbName(p->who), r ? "engine event path" : "FAILED",
                static_cast<unsigned long long>(r));
            return;
        }
        const BbFx* f =
            p->kind == kBkThroat ? &g_bbThroat :
            p->kind == kBkWound ? &g_bbW[p->zone] :
            p->kind == kBkBody ? &g_bbBody :
            p->kind == kBkMouth ? &g_bbMouth : &g_bbHand;
        // a wound from a blunt / fist MELEE blow (within 1.2 s) is stamped where SP's blunt
        // and fist clips stamp their victim - the head, never a torso knife cut.
        // t2r-blood-melee-cuts.txt = old.
        if (p->kind == kBkWound && p->who >= 0 && p->who < kBodies
            && g_bbMeleeAt[p->who]
            && engine::frame::Ms() - g_bbMeleeAt[p->who] < 1200
            && !g_bbMeleeBlade[p->who]
            && !engine::exe_side::Exists("t2r-blood-melee-cuts.txt")) {
            const int v = p->zone % 3;
            const BbFx* h = (v == 1 && g_bbFace.ok) ? &g_bbFace
                : (v == 2 && g_bbNose.ok) ? &g_bbNose : &g_bbW[0];
            if (h->ok)
                f = h;
        }
        if (!f->ok || engine::clipfx::Off() || !engine::clipfx::Check())
            return;
        uint8_t* obj = engine::clipfx::ObjOf(ent);
        if (!obj) {
            if (nl < 60) {
                nl++;
                TO1_LOG("[BLOOD] %s on %s: body not found\n", f->nm, BbName(p->who));
            }
            return;
        }
        const uint64_t r = engine::clipfx::Fire(obj, f->clip, &f->e, obj == BbMe());
        if (r)
            g_bbFired++;
        else
            g_bbFailed++;
        if (p->kind == kBkThroat)
            TO1_LOG("[BLOOD] throat slash mask %s at %s on %s -> engine event path %llx\n",
                f->nm, f->jn, BbName(p->who), static_cast<unsigned long long>(r));
        else if (nl < 60) {
            nl++;
            TO1_LOG("[BLOOD] mask %s at %s on %s (blood %.0f dirt %.0f, wounds %d) -> "
                "engine event path %llx\n", f->nm, f->jn[0] ? f->jn : "(body)",
                BbName(p->who), static_cast<double>(g_bb[p->who].blood),
                static_cast<double>(g_bb[p->who].dirt), g_bb[p->who].wounds,
                static_cast<unsigned long long>(r));
        }
    }

} // namespace net::match::bloodbuild::detail
