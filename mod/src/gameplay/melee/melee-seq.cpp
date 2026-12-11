// melee_seq.cpp - MELEE SEQUENCE (port of tools/ext/melee_seq.c).
// A landed blow of a melee exchange plays TLOU2's own synced-hit pair (psync,
// PS_CTXDOWN, CD_PAIRS kind-6 "ms-*" rows) instead of a free flinch. Both bodies
// are placed around one apReference and cut at a short hand-off (fists 650 ms /
// weapons 750 ms, t2r-mseq-tune.txt), with a 2.5 s anti-chain cooldown after a
// sequence that actually played a pair.
//
// This is the ext-shaped state machine adapted to the mod's seams. The mod has
// no melee_exchange owner wired here, so callers pass a StartCtx (slot/blow/style
// /anchor/uid) and the exchange/beat gating the ext read from g_mex; we never
// invent exchange state. Gates use real psync/paired/downed/teammate/cooldown
// checks. No silent void-stub: every path either starts the pair, refuses with a
// logged reason, or defers (pending request / path gate).
//
// Opt-out: t2r-no-melee-seq.txt. Tune: t2r-mseq-tune.txt "<fist ms> <weapon ms>".
#include "gameplay/melee/melee-seq.hpp"

#include "gameplay/melee/ctxdown.hpp"
#include "gameplay/melee/melee-duel-parry.hpp"
#include "gameplay/melee/melee-hit-react.hpp"
#include "gameplay/melee/melee-pace.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "log.hpp"
#include "net/anim/paired.hpp"
#include "net/anim/psync.hpp"
#include "net/match/downed-state.hpp"
#include "net/match/match-liveness.hpp"
#include "net/match/net-player.hpp"
#include "net/match/bloodbuild-core.hpp"
#include "sid/sid.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace gameplay::melee_seq {

    namespace {

        inline bool OffFlag() { return engine::flag::Present("t2r-no-melee-seq.txt"); }

        uint64_t NowMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        struct State {
            bool     on = false;
            int      role = 0;        // 1 attacker, 2 victim
            uint32_t slot = 0;
            int      row = -1;
            int      blow = 0;
            bool     finalBlow = false;
            uint32_t uid = 0;         // psync uid (live pair)
            uint16_t usedUid = 0;     // exchange uid for cooldown commit
            uint64_t t0Ms = 0;
            uint64_t endMs = 0;
            float    endS = 0.0f;

            // pending launch (resolved one frame later, like ext req/req_f)
            bool     req = false;
            StartCtx reqCtx{};
            uint64_t reqMs = 0;
            uint64_t reqFrame = 0;

            // combo press buffer
            uint64_t bufAt = 0;
            uint64_t overAt = 0;

            float    lastDmg = 0.0f;
            uint64_t coolUntil[kMaxPeers] = {};

            // config
            int      hand[2] = {650, 750};
            uint64_t cfgAt = 0;
            bool     cfgLogged = false;
            bool     off = false;
            int      nPairs = 0;
            int      nRefused = 0;
            int      nBroken = 0;
            int      nLog = 0;
        };

        // file-scope state (single instance).
        State g;

        int FistHandMs()  { return g.hand[0]; }
        int WpnHandMs()   { return g.hand[1]; }

        void Cfg(uint64_t now)
        {
            if (g.cfgAt && now - g.cfgAt < 2000) return;
            g.cfgAt = now ? now : 1;
            const bool o = OffFlag();
            if (o != g.off || !g.cfgLogged) {
                g.cfgLogged = true;
                TO1_LOG("mseq: %s", o
                    ? "OFF (t2r-no-melee-seq.txt) - landed blows play the plain hit reaction"
                    : "on (a landed blow of a melee exchange plays TLOU2's synced hit pair; dodge window before each follow-up blow; 2.5 s anti-chain cooldown)");
            }
            g.off = o;
            std::FILE* f = std::fopen("t2r-mseq-tune.txt", "r");
            if (f) {
                int v[2] = {0, 0};
                if (std::fscanf(f, "%d %d", &v[0], &v[1]) >= 2
                    && v[0] >= 400 && v[0] <= 1500
                    && v[1] >= 400 && v[1] <= 1500) {
                    g.hand[0] = v[0]; g.hand[1] = v[1];
                }
                std::fclose(f);
            }
        }

        bool FiniteAp(const float ap[7])
        {
            for (int i = 0; i < 7; ++i) if (!std::isfinite(ap[i])) return false;
            const float n = ap[3]*ap[3] + ap[4]*ap[4] + ap[5]*ap[5] + ap[6]*ap[6];
            return n > 0.25f && n < 4.0f;
        }

        float HandOffS(int row)
        {
            if (row < 0 || row >= gameplay::ctxdown::Count()) return FistHandMs() / 1000.0f;
            const auto& p = gameplay::ctxdown::At(row);
            return ((p.style == -1 ? FistHandMs() : WpnHandMs())) / 1000.0f;
        }

        int RowBlow(int row)
        {
            if (row < 0 || row >= gameplay::ctxdown::Count()) return 0;
            const char* n = gameplay::ctxdown::At(row).name;
            if (!n) return 0;
            const std::size_t l = std::strlen(n);
            return (l && n[l - 1] >= '1' && n[l - 1] <= '3') ? (n[l - 1] - '0') : 0;
        }

        void Finish(const char* why, uint64_t now)
        {
            if (!g.on) return;
            const char* name = (g.row >= 0 && g.row < gameplay::ctxdown::Count())
                ? gameplay::ctxdown::At(g.row).name : "?";
            TO1_LOG("mseq: u%04x blow %d pair %s over (%s) after %llu ms, role %s",
                static_cast<unsigned>(g.usedUid), g.blow, name, why ? why : "?",
                static_cast<unsigned long long>(now - g.t0Ms),
                g.role == 1 ? "attacker" : "hit player");
            g.on = false;
            g.overAt = now;
            // hand control back: the victim's reaction lock is released (ext
            // g_melee_lock_from = 0; the pace victim deadline is the same hold here).
            if (g.role == 2)
                melee_pace::NoteVictim(0);
            // ext also calls mq_pair_end(now) (the QTE's next beat opens now) and
            // mex_note_pair_end(slot, 500): melee_qte / melee_exchange expose no such
            // entry from the pure core, so the caller owns the beat.
        }

        bool LocalBusy() noexcept
        {
            return net::match::downed::IsDown() || net::anim::paired::Active();
        }

        bool SlotBusy(uint32_t slot) noexcept
        {
            if (slot >= kMaxPeers) return true;
            if (NetPlayers::BySlot(static_cast<int>(slot)).dead) return true;
            if (NetPlayers::SlotIsFriendly(static_cast<int>(slot))) return true;
            return net::anim::psync::BusySlot(static_cast<int>(slot));
        }

    } // namespace

    bool On() { Cfg(NowMs()); return !g.off; }

    bool MoveIsSeq(uint64_t move) noexcept
    {
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
            const auto& p = gameplay::ctxdown::At(i);
            if (p.kind != 6 || !p.name) continue;
            // fnv64 of the row name (same hash the engine/psync uses for move ids)
            uint64_t h = 14695981039346656037ull;
            for (const char* s = p.name; *s; ++s) { h ^= static_cast<unsigned char>(*s); h *= 1099511628211ull; }
            if (h == move) return true;
        }
        return false;
    }

    int RowFor(int style, int blow) noexcept
    {
        for (int i = 0; i < gameplay::ctxdown::Count(); ++i) {
            const auto& p = gameplay::ctxdown::At(i);
            if (p.kind != 6) continue;
            if (RowBlow(i) != blow) continue;
            if (!gameplay::ctxdown::StyleOk(style, p.style)) continue;
            // cd_pair_loaded: the row's clips are loaded here (real clip-cache probe).
            if (!melee_duel_parry::CdPairLoaded(i)) continue;
            return i;
        }
        return -1;
    }

    float EndSForRow(int row) noexcept
    {
        return HandOffS(row);
    }

    void NoteContact(float dmg) { g.lastDmg = dmg; }

    bool Cooling(uint32_t slot, uint64_t nowMs) noexcept
    {
        return slot < kMaxPeers && nowMs < g.coolUntil[slot];
    }

    bool CanSwing(uint32_t slot) noexcept
    {
        const uint64_t now = NowMs();
        if (slot >= kMaxPeers) return false;
        if (OffFlag()) return false;
        if (!net::match::liveness::Live()) return false;
        if (LocalBusy()) return false;
        if (g.on || g.req) return false;
        if (Cooling(slot, now)) return false;
        if (SlotBusy(slot)) return false;
        return true;
    }

    bool TryStart(const StartCtx& ctx, uint64_t nowMs)
    {
        Cfg(nowMs);
        const char* why = nullptr;
        if (g.off) why = "switched off";
        else if (g.on) why = "a pair is running";
        else if (g.req) why = "a request is pending";
        else if (LocalBusy()) why = "we are busy / down / in another paired move";
        else if (ctx.slot >= kMaxPeers) why = "bad slot";
        else if (SlotBusy(ctx.slot)) why = "target busy / down / teammate / in a paired move";
        else if (ctx.blow < 1 || ctx.blow > 3) why = "bad blow";
        if (why) {
            TO1_LOG("mseq: u%04x blow %d landed - no pair (%s)",
                static_cast<unsigned>(ctx.uid), ctx.blow, why);
            return false;
        }

        // Downing-blow guard (ext): a blow that would down the victim is not scripted.
        if (ctx.targetHp > 0.0f && ctx.contactDmg > 0.0f
            && ctx.targetHp - ctx.contactDmg <= 1.0f) {
            TO1_LOG("mseq: u%04x blow %d - no pair: blow downs the target (hp-dmg<=1)",
                static_cast<unsigned>(ctx.uid), ctx.blow);
            return false;
        }

        g.req = true;
        g.reqCtx = ctx;
        g.reqMs = nowMs;
        g.reqFrame = engine::frame::Count();
        g.bufAt = 0;
        TO1_LOG("mseq: u%04x blow %d LANDED on slot %u (dmg %.0f) - asking for its synced pair next frame%s",
            static_cast<unsigned>(ctx.uid), ctx.blow, ctx.slot, static_cast<double>(ctx.contactDmg),
            ctx.finalBlow ? " (last blow: the exchange ends with it)" : "");
        return true;
    }

    // the CD row style of a held weapon (ext cd_cur_style): -1 fists, 0 1h blunt,
    // 1 1h blade, 2 2h, 3 a female life's knife.
    static int StyleOf(uint64_t weapon)
    {
        namespace bb = net::match::bloodbuild::core;
        if (!weapon || weapon == ~0ULL || weapon == SID("abby-unarmed")) return -1;
        if (bb::IsKnife(weapon)) return 3;
        switch (bb::MeleeClassOf(bb::BaseWeapon(weapon))) {
        case bb::k1HBlunt: return 0;
        case bb::k1HBlade: return 1;
        case bb::k2HBlunt: return 2;
        case bb::kMachete: return 1;
        default: break;
        }
        return -1;   // a gun in hand: the bash is a fist-set swing
    }

    bool NoteLand(uint32_t slot, uint64_t weapon, uint64_t nowMs)
    {
        // Entry from the hit paths (feel / net-hooks): they know the blow's weapon
        // but not the exchange uid / beat. The anchor is solved in Attempt from the
        // two bodies, exactly like the ext's dc_anchor.
        StartCtx ctx{};
        ctx.slot = slot;
        ctx.blow = 1;
        ctx.style = StyleOf(weapon);
        ctx.hasAp = false;
        ctx.contactDmg = g.lastDmg;
        return TryStart(ctx, nowMs);
    }

    static int Attempt(uint64_t nowMs)
    {
        // 0 = no pair, 1 = launched, 2 = try again next frame
        StartCtx c = g.reqCtx;
        const char* no = nullptr;
        if (!net::match::liveness::Live()) no = "left the match";
        else if (LocalBusy()) no = "we are busy / down / in another paired move";
        else if (c.slot >= kMaxPeers || SlotBusy(c.slot)) no = "target gone / down / busy / teammate";
        else if (c.style == -2) no = "held weapon unknown / upgraded";
        if (!no) {
            // downing guard re-check with latest known damage
            if (c.targetHp > 0.0f && c.contactDmg > 0.0f && c.targetHp - c.contactDmg <= 1.0f)
                no = "blow downs the target (hp-dmg<=1): normal Melee Down takes it";
        }
        int row = -1;
        if (!no) { row = RowFor(c.style, c.blow); if (row < 0) no = "no pair loaded for this weapon set/blow"; }
        if (no) {
            TO1_LOG("mseq: u%04x blow %d - no pair: %s (style %d)",
                static_cast<unsigned>(c.uid), c.blow, no, c.style);
            return 0;
        }
        // placement: the victim half where the victim stands, the pair turned so
        // the authored attacker spot points at us (ext dc_anchor / dcounter's solution).
        if (!c.hasAp) {
            const NetPlayer& np = NetPlayers::BySlot(static_cast<int>(c.slot));
            const uint64_t h = np.npcSid;
            float vl8[8], me8[8], ap[7] = {0,0,0,0,0,0,1}, sa[3] = {0,0,0}, da = 0.0f;
            if (h && melee_duel_parry::PuppetLocator(h, vl8) && melee_duel_parry::MyLoc(me8)
                && melee_duel_parry::CdAnchorAt(row, h, vl8, me8, 0.0f, ap, &da, sa)) {
                if (da > 0.5f) {
                    // a gap: the pair moves toward us by 40 % of it (the hit player
                    // steps into the blow, our slide shrinks) - ext msq_attempt
                    const float gx = me8[0] - sa[0], gz = me8[2] - sa[2];
                    const float gl = std::sqrt(gx * gx + gz * gz);
                    const float st = std::min(0.45f, 0.4f * gl);
                    if (gl > 0.01f) {
                        ap[0] += gx / gl * st; ap[2] += gz / gl * st; da -= st;
                        TO1_LOG("mseq: u%04x gap to the authored attacker spot - the pair moves %.2f m toward us (slide left %.2f m)",
                            static_cast<unsigned>(c.uid), static_cast<double>(st), static_cast<double>(da));
                    }
                }
                if (da > kFitMaxM) {
                    TO1_LOG("mseq: u%04x blow %d - %s: our body is %.2f m from the authored attacker spot (max %.2f) - no pair",
                        static_cast<unsigned>(c.uid), c.blow, gameplay::ctxdown::At(row).name,
                        static_cast<double>(da), static_cast<double>(kFitMaxM));
                    return 0;
                }
                for (int i = 0; i < 7; ++i) c.ap[i] = ap[i];
                c.hasAp = true;
            }
        }
        if (!c.hasAp || !FiniteAp(c.ap)) {
            // The bodies or the row's align data were unreadable: refuse rather than
            // fabricate a placement (ext logs "no anchor").
            TO1_LOG("mseq: u%04x blow %d - %s: no anchor (bodies on top of each other / unreadable clips)",
                static_cast<unsigned>(c.uid), c.blow, gameplay::ctxdown::At(row).name);
            return 0;
        }

        const float endS = HandOffS(row);
        const auto& p = gameplay::ctxdown::At(row);
        const char* attClip = p.nseg > 0 ? p.seg[0].att : p.name;
        const char* vicClip = p.nseg > 0 ? p.seg[0].vic : p.name;
        uint64_t moveHash = 14695981039346656037ull;
        for (const char* s = p.name; s && *s; ++s) { moveHash ^= static_cast<unsigned char>(*s); moveHash *= 1099511628211ull; }

        // our swing is cancelled at the contact: the pair's attacker half continues it
        const uint64_t cr = melee_duel_parry::CancelMeleeAction();
        TO1_LOG("mseq: u%04x our swing cancelled for %s (-> %llx)",
            static_cast<unsigned>(c.uid), p.name, static_cast<unsigned long long>(cr));
        if (!net::anim::psync::Start(static_cast<int>(net::anim::psync::kCtxdown),
                c.slot, attClip, vicClip, c.ap, endS, 0,
                net::anim::psync::kPairMelee, 0, moveHash)) {
            TO1_LOG("mseq: u%04x psync refused %s - the exchange goes on without a pair",
                static_cast<unsigned>(c.uid), p.name);
            return 0;
        }
        melee_duel_parry::CdHandsBegin(row);
        melee_duel_parry::FinposBegin(1, static_cast<int>(c.slot), 0,
            melee_duel_parry::S60(static_cast<int>(endS * 1000.0f)) + 60, "melee sequence, attacker");

        g.on = true;
        g.role = 1;
        g.slot = c.slot;
        g.row = row;
        g.blow = c.blow;
        g.finalBlow = c.finalBlow;
        g.uid = net::anim::psync::Uid();
        g.usedUid = c.uid;
        g.endS = endS;
        g.t0Ms = nowMs;
        g.endMs = nowMs + static_cast<uint64_t>(endS * 1000.0f);
        g.nPairs++;
        g.bufAt = 0;
        TO1_LOG("mseq: u%04x START blow %d %s on slot %u: %s on us, %s on them, from the contact, hand-off at %.2f s%s",
            static_cast<unsigned>(g.usedUid), g.blow, p.name, c.slot,
            attClip, vicClip, static_cast<double>(endS),
            g.finalBlow ? "; last blow: END at the hand-off" : "");
        return 1;
    }

    void Tick(uint64_t nowMs)
    {
        Cfg(nowMs);

        if (g.req) {
            // drop if match is gone; otherwise resolve one frame after the hit.
            if (!net::match::liveness::Live()) {
                g.req = false;
            } else if (engine::frame::Count() > g.reqFrame) {
                const int r = Attempt(nowMs);
                if (r == 2 && (engine::frame::Count() - g.reqFrame) < static_cast<uint64_t>(kReqFrames))
                    return; // keep waiting for path gate
                if (r == 2)
                    TO1_LOG("mseq: u%04x blow %d - the path gate never answered - no pair",
                        static_cast<unsigned>(g.reqCtx.uid), g.reqCtx.blow);
                const bool wasFinal = g.reqCtx.finalBlow;
                g.req = false;
                // ext: final blow with no pair ends the exchange; mod has no mex owner
                // here, so we just log (caller owns exchange end).
                if (r != 1 && wasFinal)
                    TO1_LOG("mseq: u%04x blow 3 landed (no pair) - caller should end exchange",
                        static_cast<unsigned>(g.reqCtx.uid));
            }
        }

        if (!g.on) return;
        if (!net::match::liveness::Live()) { Finish("left the match", nowMs); return; }

        // Pair finished when psync no longer owns our uid/kind.
        const bool psyncOurs = net::anim::psync::Active()
            && net::anim::psync::Uid() == g.uid
            && net::anim::psync::Kind() == static_cast<int>(net::anim::psync::kCtxdown);
        if (!psyncOurs) {
            Finish("psync over", nowMs);
            return;
        }

        // keep end estimate moving (clip may run slightly differently than wall clock)
        if (g.endMs < nowMs) g.endMs = nowMs;
    }

    void Break(const char* why, bool normalEnd)
    {
        g.req = false;
        g.bufAt = 0;
        if (!g.on) return;
        const int left = LeftMs(NowMs());
        if (normalEnd && left < 400) {
            TO1_LOG("mseq: u%04x exchange ended (%s) with %d ms of the pair left - it plays out",
                static_cast<unsigned>(g.usedUid), why ? why : "?", left);
            return;
        }
        const bool mine = net::anim::psync::Active() && net::anim::psync::Uid() == g.uid;
        TO1_LOG("mseq: u%04x BROKEN (%s) at %llu ms into the pair - both halves blend out now%s",
            static_cast<unsigned>(g.usedUid), why ? why : "?",
            static_cast<unsigned long long>(NowMs() - g.t0Ms), mine ? "" : " (psync was already gone)");
        g.nBroken++;
        if (mine) net::anim::psync::Abort("melee sequence broken", true, net::anim::psync::kAbThirdParty);
        Finish("broken", NowMs());
    }

    void Ended(uint32_t slot, uint16_t uid, uint64_t nowMs)
    {
        if (slot >= kMaxPeers || g.usedUid != uid || !uid) return;
        g.coolUntil[slot] = nowMs + static_cast<uint64_t>(kAntiChainMs);
        TO1_LOG("mseq: u%04x END - slot %u cannot be locked into another exchange for %d ms (no chaining)",
            static_cast<unsigned>(uid), slot, kAntiChainMs);
    }

    bool ComboPress(bool pressEdge, uint64_t nowMs)
    {
        // ext msq_combo_press: buffered during req/pair, released after hand-off.
        if (g.req) {
            if (pressEdge) { g.req = false; TO1_LOG("mseq: u%04x combo press before the pair started - no pair, the blow starts now", static_cast<unsigned>(g.reqCtx.uid)); }
            return pressEdge;
        }
        if (g.on) {
            if (pressEdge && !g.bufAt) {
                g.bufAt = nowMs;
                TO1_LOG("mseq: u%04x combo press buffered (%d ms before the hand-off)",
                    static_cast<unsigned>(g.usedUid), LeftMs(nowMs));
            }
            return false;
        }
        if (!pressEdge && g.bufAt && g.overAt && nowMs >= g.overAt + static_cast<uint64_t>(kBufGuardMs)) {
            const uint64_t b = g.bufAt;
            g.bufAt = 0;
            if (nowMs - b <= static_cast<uint64_t>(kBufMaxMs)) {
                TO1_LOG("mseq: u%04x buffered combo press released at the hand-off (pressed %llu ms ago)",
                    static_cast<unsigned>(g.usedUid), static_cast<unsigned long long>(nowMs - b));
                return true;
            }
        }
        if (pressEdge) g.bufAt = 0;
        return pressEdge;
    }

    bool VictimBegin(uint32_t attackerSlot, float endS, int row,
                     bool inExchangeWithAttacker, bool beatAllows, uint64_t nowMs,
                     int skipFrames)
    {
        Cfg(nowMs);
        const char* no = nullptr;
        if (g.off) no = "switched off";
        else if (attackerSlot >= kMaxPeers || !std::isfinite(endS) || endS < 0.5f || endS > 3.0f) no = "bad start";
        else if (!inExchangeWithAttacker || !beatAllows) no = "not in an exchange with that attacker / beat does not allow";
        else if (Cooling(attackerSlot, nowMs)) no = "less than 2.5 s since the last sequence with it (no chaining)";
        else if (net::match::downed::IsDown()) no = "we are down / dying (blow downed us: normal Melee Down)";
        else if (g.on || net::anim::paired::Active()) no = "already in a paired move";
        if (no) {
            const char* name = (row >= 0 && row < gameplay::ctxdown::Count()) ? gameplay::ctxdown::At(row).name : "?";
            TO1_LOG("mseq: pair %s on us by slot %u refused: %s", name, attackerSlot, no);
            g.nRefused++;
            return false;
        }
        // the flinch the hit message started: the pair's victim half replaces it
        melee_hit_react::EndReactionEarly("the synced pair takes the body");
        // Accept: mirror local state (psync already owns the actual pair). The row
        // / uid come from the active psync/paired state.
        g.on = true;
        g.role = 2;
        g.slot = attackerSlot;
        g.row = row;
        g.blow = RowBlow(row);
        g.uid = net::anim::psync::Uid();
        g.usedUid = 0; // victim doesn't own the exchange uid; cooldown is keyed by attacker
        g.endS = endS;
        g.t0Ms = nowMs;
        // ext: left = S60(end_s) - skipf (the receiver starts advanced), finpos for left + 60
        const uint64_t totalMs = static_cast<uint64_t>(endS * 1000.0f);
        const uint64_t skipMs = skipFrames > 0 ? static_cast<uint64_t>(skipFrames) * 1000ull / 60ull : 0ull;
        const uint64_t leftMs = totalMs > skipMs + 50ull ? totalMs - skipMs : 50ull;
        g.endMs = nowMs + leftMs;
        melee_duel_parry::FinposBegin(2, static_cast<int>(attackerSlot), 0,
            melee_duel_parry::S60(static_cast<int>(leftMs)) + 60, "melee sequence on us");
        g.finalBlow = false;
        g.bufAt = 0;
        g.nPairs++;
        const char* name = (row >= 0 && row < gameplay::ctxdown::Count()) ? gameplay::ctxdown::At(row).name : "?";
        TO1_LOG("mseq: u%04x pair %s (blow %d) on us by slot %u accepted: hand-off in %.2f s (skip %d ticks); no damage in the pair, the next blow gets its dodge window",
            static_cast<unsigned>(g.uid), name, g.blow, attackerSlot,
            static_cast<double>(leftMs) / 1000.0, skipFrames);
        return true;
    }

    bool Aborted(int role, uint32_t fromSlot, uint8_t reason, bool refused)
    {
        if (!g.on) return false;
        TO1_LOG("mseq: u%04x pair aborted by slot %u (role %d, reason %u %s) - both back to neutral, the exchange goes on",
            static_cast<unsigned>(g.usedUid), fromSlot, role, static_cast<unsigned>(reason),
            net::anim::psync::AbortName(reason));
        // refused: no sequence happened, the normal 1.2 s cooldown applies (not the anti-chain)
        if (role == 1 && refused) g.usedUid = 0;
        Finish("aborted", NowMs());
        return true;
    }

    void NoteThirdPartyHit(int slot)
    {
        if (!g.on) return;
        char why[64];
        std::snprintf(why, sizeof why, "third-party hit from slot %d", slot);
        Break(why, false);
    }

    void Reset()
    {
        g = State{};
    }

    bool Active() noexcept { return g.on; }

    int LeftMs(uint64_t nowMs) noexcept
    {
        if (!g.on) return -1;
        if (g.endMs <= nowMs) return 0;
        const uint64_t d = g.endMs - nowMs;
        return d > 0x7fffffffULL ? 0x7fffffff : static_cast<int>(d);
    }

    int Row() noexcept { return g.row; }
    uint32_t Uid() noexcept { return g.uid; }

} // namespace gameplay::melee_seq
