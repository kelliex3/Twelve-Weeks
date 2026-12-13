// mv3_fx.cpp - melee v3 presentation (port of tools/ext/mv3_fx.c).
//
// Every sim event (SWING / HIT / WHIFF / DODGE / DODGED / COUNTER / DOWN) becomes
// its sound / voice / camera cues at the event's frame, on every screen, and the
// record machine makes it rollback-safe: a resim that moves an event re-keys it
// (+-6 frames), one that drops it cancels the pending cues, one that brings it
// back never repeats what was already heard.
//
// Cue owners (the mod's melee modules):
//   swish / whoosh / dodge swish -> melee_dodge::MdgWhiffWhoosh
//   effort / counter / dodge / pain vox -> dm_say on the body
//   impact punch -> the duel's MhrPunchAt seam
//   attacker kick / victim jolt / counter concussion / whiff -> melee_feel + melee_hitfx
//   framing -> melee_spcam activity
//
// Opt-out t2r-no-mv3-fx.txt, t2r-mv3-fx-grace.txt "<ms>". Log "mv3fx:".
// Not runtime-verified.

#include "gameplay/melee/mv3/mv3-fx.hpp"

#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/exe_side.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "gameplay/melee/melee-dodge.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/melee/melee-feel.hpp"
#include "gameplay/melee/melee-hitfx.hpp"
#include "gameplay/melee/melee-spcam.hpp"
#include "gameplay/melee/mv3/mv3-glue.hpp"
#include "net/audio/vox-effort.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "net/match/net-player.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::mv3_fx {

    namespace {

        using namespace melee::mv3;

        enum CueKind : uint8_t { kSwish = 1, kEffort, kWhoosh, kImpact, kPain, kKickAtk, kKickVic, kWhiff, kDodgeVox, kDodgeSwish, kCtrVox };
        enum CueState : uint8_t { kPend = 0, kPlayed, kCancelled, kExpired, kFiltered };

        // Timing (the ext's numbers, named):
        // a move without hit data is assumed to hit 19 frames in (the 320 ms tell)
        constexpr int      kTellFrames      = 19;
        // a blow at / above this hp x10 is a downing / one-shot: the heavy takes
        constexpr int16_t  kDownHp10       = 1500;
        // a cue older than its stale window is dropped instead of played late
        constexpr int      kStaleSwishMs   = 100;
        constexpr int      kStaleVoxMs     = 120;
        constexpr int      kStaleCamMs     = 120;
        constexpr int      kStaleDodgeMs   = 150;
        constexpr uint32_t kRecLifeMs      = 2000;   // a finished record is reused after this
        constexpr uint32_t kCounterOpenMs  = 120;    // a counter event opens the window this long
        constexpr uint32_t kSummaryMs      = 5000;   // the stats line
        constexpr int      kGraceMaxMs     = 150;    // t2r-mv3-fx-grace.txt clamp
        constexpr uint32_t kVoxGapMs       = 300;
        constexpr uint32_t kPainGapMs      = 350;
        constexpr uint32_t kDodgeGapMs     = 600;
        constexpr uint32_t kKickGapMs      = 140;
        constexpr uint32_t kWhiffGapMs     = 300;
        constexpr uint64_t kNoHandle       = UINT64_MAX;

        const char* const kCueName[] = { "-", "swish", "effort", "whoosh", "impact", "pain", "attacker kick", "victim jolt", "whiff follow-through", "dodge grunt", "dodge swish", "counter grunt" };
        const char* const kEvName[] = { "SWING", "HIT", "WHIFF", "DODGE", "DODGED", "REACT", "COUNTER", "DOWN" };

        struct Cue { uint32_t at = 0; uint8_t kind = 0, st = 0, pred = 0; uint64_t h = 0; };
        struct Rec {
            uint8_t used = 0, tent = 0, dead = 0, type = 0, a = 0, b = 0, ctr = 0;
            int16_t move = -1, x = 0;
            uint32_t frame = 0, evMs = 0;
            Cue c[kCues];
        };
        struct State {
            Rec r[kRec];
            int next = 0, grace = kGrace, off = 0;
            uint64_t offAt = 0, cfgAt = 0;
            int rbPending = 0;
            uint32_t whiffMs[MV3_MAX_F] = {};
            uint64_t sumMs = 0;
            struct {
                int evNew = 0, evDedup = 0, evShift = 0, played = 0, pred = 0, cancelled = 0,
                    stopped = 0, left = 0, stale = 0, filtered = 0, rb = 0, rbMax = 0;
            } s;
        } g;

        // One clock for every cue time: the GetTickCount64 epoch Tick's nowMs
        // comes from (engine::frame::Ms), truncated to 32 bits for the records.
        // Mixing it with the QPC NowMs() would compare two different epochs.
        uint32_t NowMs()
        {
            return static_cast<uint32_t>(engine::frame::Ms());
        }

        bool Off()
        {
            const uint64_t now = NowMs();
            if (!g.offAt || now - g.offAt >= 120) {
                g.offAt = now ? now : 1;
                g.off = engine::flag::Present("t2r-no-mv3-fx.txt") ? 1 : 0;
            }
            return g.off != 0;
        }

        void Cfg()
        {
            const uint64_t now = NowMs();
            if (g.cfgAt && now - g.cfgAt < 2000) return;
            g.cfgAt = now ? now : 1;
            int gr = kGrace;
            std::FILE* f = engine::exe_side::Open("t2r-mv3-fx-grace.txt", "r");
            if (f) {
                int v = 0;
                if (std::fscanf(f, "%d", &v) == 1 && v >= 0 && v <= kGraceMaxMs) gr = v;
                std::fclose(f);
            }
            if (gr != g.grace) TO1_LOG("mv3fx: grace %d ms (a cue of a still-predicted event waits this long; t2r-mv3-fx-grace.txt)", gr);
            g.grace = gr;
        }

        uint32_t F2Ms(int frames) { return static_cast<uint32_t>((frames * 1000 + MV3_HZ / 2) / MV3_HZ); }
        const Mv3Move* MoveOf(int m) { return m >= 0 && m < MV3_MOVES_N ? &MV3_MOVES[m] : nullptr; }

        void CueAdd(Rec* r, int kind, uint32_t msAfter)
        {
            for (int i = 0; i < kCues; ++i)
                if (!r->c[i].kind) { r->c[i].kind = static_cast<uint8_t>(kind); r->c[i].at = r->evMs + msAfter; r->c[i].st = kPend; r->c[i].h = 0; return; }
        }

        Rec* Find(const Mv3Ev& e)
        {
            Rec* best = nullptr;
            int bd = kFuzz + 1;
            for (int i = 0; i < kRec; ++i) {
                Rec* r = &g.r[i];
                if (!r->used || r->type != e.type || r->a != e.a || r->move != e.move) continue;
                if (e.type != MV3_E_SWING && e.type != MV3_E_DODGE && r->b != e.b) continue;
                int d = static_cast<int>(r->frame) - static_cast<int>(e.frame);
                if (d < 0) d = -d;
                if (d < bd) { bd = d; best = r; }
            }
            return best;
        }

        bool HasDown(const Mv3Evbuf* ev, int victim)
        {
            for (int i = 0; ev && i < ev->n; ++i)
                if (ev->e[i].type == MV3_E_DOWN && ev->e[i].a == victim) return true;
            return false;
        }

        bool CounterOpen(int a, int b, uint32_t frame)
        {
            for (int i = 0; i < kRec; ++i) {
                const Rec* r = &g.r[i];
                if (r->used && r->type == MV3_E_COUNTER && r->a == a && r->b == b
                    && frame >= r->frame && frame - r->frame < kCounterOpenMs) return true;
            }
            return false;
        }

        void Schedule(Rec* r, const Mv3Evbuf* ev)
        {
            const Mv3Move* mv = MoveOf(r->move);
            const int hit0 = mv && mv->hit0_f ? mv->hit0_f : kTellFrames;
            const int li = mv3_glue::LocalIdx();
            switch (r->type) {
            case MV3_E_SWING: {
                int vf = hit0 - 10; if (vf < 3) vf = 3; if (vf > 20) vf = 20;
                int wf = hit0 - 5; if (wf < 4) wf = 4;
                CueAdd(r, kSwish, 40);
                CueAdd(r, kEffort, F2Ms(vf));
                CueAdd(r, kWhoosh, F2Ms(wf));
                break;
            }
            case MV3_E_HIT:
                r->ctr = ((mv && mv->kind == MV3_K_COUNTER) || CounterOpen(r->a, r->b, r->frame)) ? 1 : 0;
                CueAdd(r, kImpact, 0);
                if (!HasDown(ev, r->b)) CueAdd(r, kPain, F2Ms(2));
                if (r->a == li) CueAdd(r, kKickAtk, 0);
                if (r->b == li) CueAdd(r, kKickVic, 0);
                break;
            case MV3_E_WHIFF: if (r->a == li) CueAdd(r, kWhiff, 0); break;
            case MV3_E_DODGED: if (r->b == li) CueAdd(r, kWhiff, 0); break;
            case MV3_E_DODGE:
                CueAdd(r, kDodgeVox, F2Ms(9));
                CueAdd(r, kDodgeSwish, F2Ms(12));
                break;
            case MV3_E_COUNTER: CueAdd(r, kCtrVox, F2Ms(10)); break;
            case MV3_E_DOWN:
                for (int i = 0; i < kRec; ++i) {
                    Rec* h = &g.r[i];
                    if (!h->used || h->type != MV3_E_HIT || h->b != r->a) continue;
                    if (static_cast<int>(r->frame - h->frame) > 3 || static_cast<int>(h->frame - r->frame) > 3) continue;
                    for (int k = 0; k < kCues; ++k)
                        if (h->c[k].kind == kPain && h->c[k].st == kPend) { h->c[k].st = kFiltered; g.s.filtered++; }
                }
                break;
            default: break;   // REACT: the clip only
            }
        }

        void Play(Rec* r, Cue* c, int pred)
        {
            static int nl = 0;
            uint32_t whoA = MV3_NO_SLOT, whoB = MV3_NO_SLOT;
            const uint64_t ea = BodyOf(r->a, &whoA);
            const uint64_t eb = (r->type == MV3_E_HIT || r->type == MV3_E_COUNTER) ? BodyOf(r->b, &whoB) : 0;
            const uint8_t ws = WsetOf(r->a, r->move);
            const int li = mv3_glue::LocalIdx();
            const Mv3Move* mv = MoveOf(r->move);
            int str = mv ? (mv->strength > 2 ? 2 : mv->strength) : 1;
            if (r->x >= kDownHp10 || r->ctr) str = 2;   // a downing / one-shot or counter blow: the heavy takes
            const char* what = "";
            const char* on = "";
            bool ok = true;
            switch (c->kind) {
            case kSwish:
            case kWhoosh:
                ok = ea != 0;
                if (ok) WhiffWhoosh(ea, WeaponOf(r->a, ws), whoA == 255 ? -1 : static_cast<int>(whoA));
                what = "weapon whoosh"; on = "attacker";
                break;
            case kEffort:
            case kCtrVox: {
                static uint64_t lastVox = 0;
                const uint64_t now = NowMs();
                ok = ea != 0 && !(lastVox && now - lastVox < kVoxGapMs);
                what = (c->kind == kCtrVox || ws == MV3_WS_FIST) ? "vox-eff-gen-fight-give-med" : "vox-eff-gen-fight-give-wpn-med";
                on = "attacker";
                if (ok) { lastVox = now; Say(ea, what, net::audio::effort::core::Kind::kGive); }
                break;
            }
            case kImpact: {
                on = r->b == static_cast<uint8_t>(li) ? "us (victim)" : "the victim puppet";
                if (!eb) { ok = false; break; }
                c->h = PunchAt(eb, str, on);
                what = ws == MV3_WS_FIST ? "punch" : ws == MV3_WS_KNIFE ? "knife cut" : "weapon hit";
                if (c->h == 1) c->h = 0;   // (1 = a PCM wave: no handle)
                break;
            }
            case kPain: {
                static uint64_t lastPain = 0;
                const uint64_t now = NowMs();
                ok = eb != 0 && !(lastPain && now - lastPain < kPainGapMs)
                    && !engine::flag::Present("t2r-no-melee-pain-vox.txt");
                // SP traces: a blade cut -> -take-shrp; fists / blunt -> -take-face, the
                // heavy blow -> -take-lrg-blnt (melee_hitreact.c mhr_pain_say).
                static const char* const kSharp[3] = {
                    "vox-eff-gen-fight-take-sml-shrp", "vox-eff-gen-fight-take-med-shrp",
                    "vox-eff-gen-fight-take-med-shrp",
                };
                static const char* const kBlunt[3] = {
                    "vox-eff-gen-fight-take-face", "vox-eff-gen-fight-take-face",
                    "vox-eff-gen-fight-take-lrg-blnt",
                };
                const bool sharp = ws == MV3_WS_1HBLADE || ws == MV3_WS_KNIFE;
                const int s3 = str < 0 ? 0 : str > 2 ? 2 : str;
                what = sharp ? kSharp[s3] : kBlunt[s3];
                on = "victim";
                if (ok) { lastPain = now; Say(eb, what, net::audio::effort::core::Kind::kPain); }
                break;
            }
            case kKickAtk: {
                static uint64_t last = 0;
                static int flip = 0, nk = 0;
                const uint64_t now = NowMs();
                ok = r->a == static_cast<uint8_t>(li) && !(last && now - last < kKickGapMs);
                if (ok) {
                    last = now;
                    flip ^= 1;
                    const float amp = str >= 2 ? 1.6f : ws != MV3_WS_FIST ? 1.1f : 0.8f;
                    CameraKick(amp, flip ? 1.0f : -1.0f, 1.0f, (flip ? 0.4f : -0.4f) * amp);
                }
                what = "attacker kick"; on = "our camera";
                (void)nk;
                break;
            }
            case kKickVic: {
                on = "our camera";
                ok = r->b == static_cast<uint8_t>(li) && whoA < mv3_glue::kMaxPeers;
                if (!ok) break;
                const uint64_t w = WeaponOf(r->a, ws);
                const float dmg = r->x > 0 ? static_cast<float>(r->x) / 10.0f : 1.0f;
                float hb = engine::local_player::Health();
                if (hb < dmg + 1.0f) hb = dmg + 1.0f;
                VictimJolt(whoA, w, dmg, hb, hb - dmg);
                if (r->ctr) CounterConcussion(whoA, w);
                what = r->ctr ? "victim jolt + counter concussion" : "victim jolt + overlay";
                break;
            }
            case kWhiff: {
                const int att = r->type == MV3_E_DODGED ? r->b : r->a;
                const uint32_t t = NowMs();
                ok = att == li && att < MV3_MAX_F && t - g.whiffMs[att] > kWhiffGapMs;
                if (ok) { g.whiffMs[att] = t; WhiffFollow(); }
                what = "whiff follow-through"; on = "our camera";
                break;
            }
            case kDodgeVox: {
                static uint64_t last = 0;
                const uint64_t now = NowMs();
                ok = ea != 0 && !(last && now - last < kDodgeGapMs)
                    && !engine::flag::Present("t2r-no-dodge-vox.txt");
                what = "dodge grunt"; on = "dodger";
                if (ok) { last = now; Say(ea, "vox-eff-gen-fight-dodge", net::audio::effort::core::Kind::kGive); }
                break;
            }
            case kDodgeSwish:
                ok = ea != 0;
                if (ok) WhiffWhoosh(ea, WeaponOf(r->a, ws), whoA == 255 ? -1 : static_cast<int>(whoA));
                what = "dodge swish"; on = "dodger";
                break;
            default: break;
            }
            c->st = ok ? kPlayed : kFiltered;
            c->pred = static_cast<uint8_t>(pred);
            if (ok) { g.s.played++; if (pred) g.s.pred++; } else g.s.filtered++;
            if (nl++ < 400)
                TO1_LOG("mv3fx: f%u %s a%d b%d move %d: %s %s on %s, %+d ms from its moment%s",
                    r->frame, kEvName[r->type], r->a, r->b, r->move,
                    what[0] ? what : kCueName[c->kind], ok ? "played" : "skipped (body busy / gone / gated)",
                    on, static_cast<int>(NowMs() - c->at), pred ? " (still predicted)" : "");
        }

        void Cancel(Rec* r)
        {
            static int nl = 0;
            int dropped = 0, stopped = 0, left = 0;
            for (int k = 0; k < kCues; ++k) {
                Cue* c = &r->c[k];
                if (!c->kind) continue;
                if (c->st == kPend) { c->st = kCancelled; dropped++; }
                else if (c->st == kPlayed) { left++; }   // nothing the owners play is stoppable here
            }
            g.s.cancelled += dropped; g.s.stopped += stopped; g.s.left += left;
            if (nl++ < 120)
                TO1_LOG("mv3fx: f%u %s a%d b%d move %d vanished in the resim - %d cue(s) cancelled before playing, %d stopped, %d already heard (left)",
                    r->frame, kEvName[r->type], r->a, r->b, r->move, dropped, stopped, left);
            r->dead = 1; r->tent = 0;
        }

    } // namespace

    void Events(const melee::mv3::Mv3Evbuf* ev, int resim)
    {
        static int nl = 0;
        if (!ev || ev->n <= 0) return;
        if (Off()) return;
        Cfg();
        const uint32_t now = NowMs();
        for (int i = 0; i < ev->n && i < MV3_EV_MAX; ++i) {
            const Mv3Ev& e = ev->e[i];
            if (e.type > MV3_E_DOWN) continue;
            Rec* r = Find(e);
            if (r) {
                if (r->frame != e.frame) {
                    // the resim moved it: re-key, move the cues that have not played
                    uint32_t ms = mv3_glue::FrameMs(e.frame);
                    if (!ms) ms = now;
                    for (int k = 0; k < kCues; ++k)
                        if (r->c[k].kind && (r->c[k].st == kPend || r->c[k].st == kCancelled))
                            r->c[k].at += ms - r->evMs;
                    if (nl++ < 80)
                        TO1_LOG("mv3fx: f%u %s a%d b%d re-simulated to f%u - same event, cues moved %+d ms",
                            r->frame, kEvName[e.type], e.a, e.b, e.frame, static_cast<int>(ms - r->evMs));
                    r->frame = e.frame; r->evMs = ms; g.s.evShift++;
                } else g.s.evDedup++;
                if (r->dead) {
                    r->dead = 0;
                    for (int k = 0; k < kCues; ++k)
                        if (r->c[k].st == kCancelled) { r->c[k].st = kPend; g.s.cancelled--; }
                    if (nl++ < 80)
                        TO1_LOG("mv3fx: f%u %s a%d b%d is back in a resim - played cues not repeated",
                            r->frame, kEvName[e.type], e.a, e.b);
                }
                r->tent = 0; r->x = e.x;
                continue;
            }
            r = &g.r[g.next++ % kRec];
            *r = Rec{};
            r->used = 1; r->type = e.type; r->a = e.a; r->b = e.b; r->move = e.move; r->x = e.x; r->frame = e.frame;
            r->evMs = mv3_glue::FrameMs(e.frame);
            if (!r->evMs) r->evMs = now;
            Schedule(r, ev);
            g.s.evNew++;
            if (resim && nl++ < 80)
                TO1_LOG("mv3fx: f%u %s a%d b%d move %d is NEW in a resim (%d ms after its moment)",
                    e.frame, kEvName[e.type], e.a, e.b, e.move, static_cast<int>(now - r->evMs));
        }
    }

    void RolledBack(uint32_t toFrame)
    {
        const Mv3World* w = mv3_glue::World();
        const int depth = w && w->frame >= toFrame ? static_cast<int>(w->frame - toFrame) : 0;
        g.s.rb++;
        if (depth > g.s.rbMax) g.s.rbMax = depth;
        for (int i = 0; i < kRec; ++i)
            if (g.r[i].used && g.r[i].frame >= toFrame) g.r[i].tent = 1;
        g.rbPending = 1;
    }

    void Tick(uint64_t nowMs)
    {
        const uint32_t now = static_cast<uint32_t>(nowMs);
        Cfg();
        if (Off()) {
            if (g.next) { for (Rec& r : g.r) r = Rec{}; g.next = 0; }
            return;
        }
        const Mv3World* w = mv3_glue::World();
        const uint32_t cur = w ? w->frame : 0;
        const uint32_t conf = mv3_glue::Confirmed();

        // after a resim: the tentative records it did not emit again are gone
        if (g.rbPending) {
            g.rbPending = 0;
            for (int i = 0; i < kRec; ++i)
                if (g.r[i].used && g.r[i].tent && !g.r[i].dead && g.r[i].frame <= cur)
                    Cancel(&g.r[i]);
        }

        for (int i = 0; i < kRec; ++i) {
            Rec* r = &g.r[i];
            if (!r->used) continue;
            if (r->dead) { if (static_cast<int>(now - r->evMs) > static_cast<int>(kRecLifeMs)) r->used = 0; continue; }
            int pend = 0;
            const int pred = r->frame > conf;
            const int ripe = !pred || static_cast<int>(now - r->evMs) >= g.grace;
            for (int k = 0; k < kCues; ++k) {
                Cue* c = &r->c[k];
                if (!c->kind || c->st != kPend) continue;
                if (static_cast<int>(now - c->at) < 0 || !ripe) { pend = 1; continue; }
                int stale = kStale;   // impact / pain: a late blow is still a blow
                if (c->kind == kSwish || c->kind == kWhoosh) stale = kStaleSwishMs;
                else if (c->kind == kEffort || c->kind == kCtrVox) stale = kStaleVoxMs;
                else if (c->kind == kKickAtk || c->kind == kKickVic || c->kind == kWhiff) stale = kStaleCamMs;
                else if (c->kind == kDodgeVox || c->kind == kDodgeSwish) stale = kStaleDodgeMs;
                if (static_cast<int>(now - c->at) > stale) { c->st = kExpired; g.s.stale++; continue; }
                Play(r, c, pred);
            }
            if (!pend && static_cast<int>(now - r->evMs) > static_cast<int>(kRecLifeMs)) r->used = 0;
        }

        // SP melee framing while we fight in a bubble
        const int li = mv3_glue::LocalIdx();
        if (mv3_glue::NetActive() && w && li >= 0 && li < w->n && w->f[li].state != MV3_S_OUT)
            FramingEvent();

        if (!g.sumMs) g.sumMs = nowMs;
        if (nowMs - g.sumMs >= kSummaryMs) {
            g.sumMs = nowMs;
            if (g.s.evNew || g.s.rb) {
                static int nl = 0;
                if (nl++ < 400)
                    TO1_LOG("mv3fx: 5 s - events %d new, %d deduped, %d re-keyed; cues %d played (%d while predicted), %d cancelled, %d stopped, %d left playing, %d stale, %d skipped; rollbacks %d (deepest %d frames), grace %d ms",
                        g.s.evNew, g.s.evDedup, g.s.evShift, g.s.played, g.s.pred, g.s.cancelled, g.s.stopped,
                        g.s.left, g.s.stale, g.s.filtered, g.s.rb, g.s.rbMax, g.grace);
            }
            g.s = decltype(g.s){};
        }
    }

    void Reset()
    {
        for (Rec& r : g.r) r = Rec{};
        g.next = 0; g.rbPending = 0; g.sumMs = 0; g.cfgAt = 0; g.offAt = 0; g.off = 0;
        std::memset(g.whiffMs, 0, sizeof g.whiffMs);
        g.s = decltype(g.s){};
    }

    bool HitRecent(uint32_t who, uint32_t ms) noexcept
    {
        const uint32_t now = NowMs();
        for (int i = 0; i < kRec; ++i) {
            const Rec* r = &g.r[i];
            if (!r->used || r->dead || r->type != MV3_E_HIT || now - r->evMs > ms) continue;
            uint32_t wb = MV3_NO_SLOT;
            BodyOf(r->b, &wb);
            if (wb == who) return true;
        }
        return false;
    }

    // ---- native cue seams -----------------------------------------------
    uint64_t BodyOf(int idx, uint32_t* who) noexcept
    {
        if (who) *who = MV3_NO_SLOT;
        if (idx < 0 || idx >= MV3_MAX_F) return 0;
        if (idx == mv3_glue::LocalIdx()) return SID("player");
        const uint32_t sl = mv3_glue::SlotOfIdx(idx);
        if (sl >= mv3_glue::kMaxPeers) return 0;
        const uint64_t h = NetPlayers::BySlot(static_cast<int>(sl)).npcSid;
        if (!h || h == kNoHandle) return 0;
        if (who) *who = sl;
        return h;
    }

    uint8_t WsetOf(int idx, int move) noexcept
    {
        if (const Mv3Move* m = MoveOf(move)) return m->wset;
        const Mv3World* w = mv3_glue::World();
        return w && idx >= 0 && idx < w->n ? w->f[idx].wset : static_cast<uint8_t>(MV3_WS_FIST);
    }

    uint64_t WeaponOf(int idx, uint8_t wset) noexcept
    {
        uint64_t w = 0;
        if (idx == mv3_glue::LocalIdx()) w = engine::backpack_prop::CurrentWeapon();
        else {
            const uint32_t sl = mv3_glue::SlotOfIdx(idx);
            if (sl < mv3_glue::kMaxPeers) w = NetPlayers::BySlot(static_cast<int>(sl)).puppetWeapon;
        }
        if (w == kNoHandle) w = 0;
        namespace bb = net::match::bloodbuild::core;
        if (wset == MV3_WS_FIST) return SID("abby-unarmed");
        if (wset == MV3_WS_KNIFE) return w && bb::IsKnife(w) ? w : SID("knife-survival-mel-player");
        if (w && bb::MeleeClassOf(w) < 0 && bb::MeleeClassOf(bb::BaseWeapon(w)) >= 0) w = bb::BaseWeapon(w);
        return w;
    }

    void WhiffWhoosh(uint64_t ent, uint64_t weapon, int slot) noexcept
    {
        melee_dodge::MdgWhiffWhoosh(ent, weapon, slot);
    }
    // The ext's dm_say: the `say` native with [body][vox][2][0], the vox swapped
    // for a female speaker's own effort take. `vxe` is the effort kind
    // (VXE_GIVE / VXE_PAIN / ...), not a native argument.
    void Say(uint64_t ent, const char* vox, net::audio::effort::core::Kind vxe) noexcept
    {
        if (!ent || !vox) return;
        uint64_t sid = SID(vox);
        const uint64_t fem = net::audio::effort::EffortSid(ent, vxe);
        if (fem) sid = fem;
        DC::Call<"say">(ent, sid, 2, 0);
    }
    uint64_t PunchAt(uint64_t ent, int strength, const char* who) noexcept
    {
        if (!ent) return 0;
        melee_duel_parry::MhrPunchAt(ent, strength, who ? who : "mv3fx");
        return 0;   // the punch vox has no stoppable handle
    }
    void CameraKick(float amp, float roll, float pitch, float yaw) noexcept { melee_feel::MfkAdd(amp, roll, pitch, yaw); }
    void VictimJolt(uint32_t slot, uint64_t weapon, float dmg, float hpBefore, float hpAfter) noexcept
    {
        melee_feel::MfkVictimHit(slot, weapon, dmg, hpBefore, hpAfter);
    }
    void CounterConcussion(uint32_t slot, uint64_t weapon) noexcept { melee_hitfx::Counter(slot, weapon); }
    void WhiffFollow() { melee_feel::MfkWhiff(); }
    void FramingEvent() noexcept { melee_spcam::NoteMeleeActivity(); }

} // namespace gameplay::mv3_fx
