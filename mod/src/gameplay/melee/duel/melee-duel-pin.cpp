// melee_duel_pin.c: the PIN sequence of the MP melee DUEL.
// A duel blow that lands with a wall / low cover behind the victim pushes it INTO
// the surface and starts a PIN; the attacker's next melee presses play SP's wall combo.

#include "gameplay/melee/duel/melee-duel-pin.hpp"
#include "gameplay/melee/duel/melee-duel-pin-core.hpp"

#include "gameplay/melee/duel/melee-duel-pin-internal.hpp"

#include "engine/script/anim/anim-prims.hpp"
#include "engine/character/backpack-prop.hpp"
#include "engine/core/config/flag.hpp"
#include "engine/core/math.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/entity/local-player.hpp"
#include "engine/script/world/raycast.hpp"
#include "engine/script/script.hpp"
#include "engine/core/config/window.hpp"
#include "log.hpp"
#include "net/match/player/net-player.hpp"
#include "net/match/downed/downed-state.hpp"
#include "net/game/session/net-engine.hpp"
#include "net/game/hooks/net-hooks.hpp"
#include "net/anim/paired.hpp"
#include "net/protocol/features/psync.hpp"
#include "net/online/session/net-session.hpp"
#include "net/protocol/net-protocol.hpp"
#include "gameplay/melee/take/ctxdown.hpp"
#include "gameplay/melee/dodge/dcounter.hpp"
#include "gameplay/melee/duel/melee-duel-tl.hpp"
#include "gameplay/melee/duel/melee-duel-parry.hpp"
#include "net/protocol/features/melee-hit-react.hpp"
#include "net/ui/prompt/prompt-producer.hpp"
#include "gameplay/melee/env/motion.hpp"
#include "sid/sid.hpp"

#include <cmath>
#include <cstring>

namespace gameplay::melee_duel_pin {



    void Tick()
    {
        const uint64_t now = ClockMs();
        const bool pe = PressEdge();   // this frame's press edge (tracked outside the window too)
        if (pe) { g.prevPressMs = g.lastPressMs; g.lastPressMs = now; }
        AttOutDeferTick();   // ps39: let go of the last pair's attacker half under the replica
        // the wall probe behind the victim: read the answer of an earlier frame
        if (g.wallJob) {
            const float t = engine::raycast::RayT(g.wallJob);
            g.wallJob = 0;
            const bool wall = t >= 0.0f && t < 1.0f;
            if (wall && !g.active) {
                // a wall / low cover behind the victim: the pin starts
                g.active = true;
                g.slot = g.wallSlot;
                g.startMs = now;
                g.lastBlowMs = now;
                g.blows = 1;
                g.set = g.wallSet;
                g.surf = MPN_WALL;
                g.qteOpen = true;
                g.qteOpenMs = now;
                g.qteEndMs = now + static_cast<uint64_t>(core::WinMs(false));
                g.pinRecentUntil = now + 2000;
                TO1_LOG("mpn: pin started slot%u set=%d (wall behind: ray t %.2f, %llu ms after the blow)", g.slot, g.set, static_cast<double>(t),
                    static_cast<unsigned long long>(now - g.wallAt));
                // the push into the surface: the first loaded ENTER row of the set, on
                // the wall frame (the hit point, facing out toward the victim).
                int en[8];
                const int n = Rows(g.set, g.surf, MPN_ENTER, 0, en, 8);
                if (n > 0) {
                    const float hx = g.wallFrom[0] + (g.wallTo[0] - g.wallFrom[0]) * t;
                    const float hz = g.wallFrom[2] + (g.wallTo[2] - g.wallFrom[2]) * t;
                    const float dx = g.wallTo[0] - g.wallFrom[0], dz = g.wallTo[2] - g.wallFrom[2];
                    const float dl = ::engine::math::Len2(dx, dz);
                    const float yaw = dl > 0.01f ? std::atan2(-dx / dl, -dz / dl) : 0.0f;
                    float ap[7] = { hx, g.wallFrom[1], hz, 0.0f,
                                    std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f) };
                    const uint64_t h = NetPlayers::BySlot(static_cast<int>(g.slot)).npcSid;
                    // the ext's push row pick: every ENTER row is solved on the wall frame and
                    // the one whose authored spots fit both bodies best wins (the hint row first).
                    float vl8[8], me8[8];
                    if (!melee_duel_parry::PuppetLocator(h, vl8))
                        vl8[0] = g.wallFrom[0], vl8[1] = g.wallFrom[1], vl8[2] = g.wallFrom[2], vl8[3] = 1.0f,
                        vl8[4] = vl8[5] = vl8[6] = 0.0f, vl8[7] = 1.0f;
                    int best = en[0];
                    float bestScore = 1e9f;
                    if (MyLoc8(me8)) {
                        const float vd = ::engine::math::HDistance(vl8, me8);
                        for (int i = 0; i < n; ++i) {
                            float tryAp[7], da = 0.0f, sa[3];
                            if (!melee_duel_parry::CdAnchorAt(en[i], h, vl8, me8, 0.0f, tryAp, &da, sa)) continue;
                            if (da > core::kAttMax) continue;
                            const float auth = melee_duel_parry::MduAuthDist(en[i], h);
                            const float score = da + ::engine::math::Abs(auth - vd);
                            if (score < bestScore) {
                                bestScore = score; best = en[i];
                                for (int k = 0; k < 7; ++k) ap[k] = tryAp[k];
                            }
                        }
                        TO1_LOG("mpn: push row %s (best of %d ENTER rows, score %.2f)", MPN_ROWS[best].name, n, static_cast<double>(bestScore));
                    }
                    if (!Play(best, static_cast<int>(g.slot), h, ap, "PUSH"))
                        End("the push pair was refused", 1);
                } else {
                    End("no push rows for this set", 1);
                }
            } else if (!wall) {
                TO1_LOG("mpn: no pin - no wall behind slot %u (ray t %.2f)", g.wallSlot, static_cast<double>(t));
            }
        }
        if (!g.active) return;
        // QTE window expires
        if (g.qteOpen && now >= g.qteEndMs) {
            g.qteOpen = false;
            g.qteOpenMs = 0;
            g.qteEndMs = 0;
        }
        // the prompt: WAIT from the blow's START, PRESS at the window start
        if (g.qteOpen) {
            const int want = now < RingAt() ? 0 : 1;
            if (want != g.qteShown) {
                g.qteShown = want;
                TO1_LOG("mpn: QTE %d %s (ring at %llu ms, window ends %llu ms)", g.qteId,
                    want ? "PRESS - Escape!" : "WAIT - the ring fills toward the press",
                    static_cast<unsigned long long>(RingAt()), static_cast<unsigned long long>(g.qteEndMs));
                // the prompt's own cues: select when PRESS appears, error on a failed press
                if (want == 1)
                    melee_duel_parry::EsfxPlay("sfx-select", SID("player"), nullptr);
            }
        }
        // a press during the QTE: inside the window = escape, before it = FAILED for this blow
        if (g.qteOpen && pe) {
            if (g.prevPressMs && now - g.prevPressMs < 250) {   // MPN_LOCK_MS: mash
                TO1_LOG("mpn: QTE press %llu ms after the previous one (< 250) ignored - mash, one more press escapes",
                    static_cast<unsigned long long>(now - g.prevPressMs));
            } else if (core::PressValid(now, g.qteOpenMs, g.qteEndMs)) { g.qteOk = true; QtePress(now); }
            else {
                g.qteShown = 2;   // Too early: the prompt stays failed for the rest of the blow
                melee_duel_parry::EsfxPlay("sfx-menu-error", SID("player"), nullptr);
                EarlyPress(now);
            }
        }
        // cooldowns expire
        if (now >= g.escCoolUntil) g.escCoolUntil = 0;
        if (now >= g.holdAttUntil) g.holdAttUntil = 0;
        if (now >= g.pinRecentUntil) g.pinRecentUntil = 0;
        if (now >= g.swingGuardUntil) g.swingGuardUntil = 0;
        // the prompt owner: the real pin QTE state (overrides the exchange-window feed)
        if (g.qteOpen || g.qteEndMs)
            net::ui::prompt_producer::NotePin(g.qteSlot, g.qteOpen, g.qteOpenMs, g.qteEndMs,
                                              RingAt(), pe, false);
        // pin ends after a bounded window
        if (now - g.startMs > 10000) {
            g.active = false;
            g.slot = 0;
        }
    }

    void Reset()
    {
        g = PinState{};
    }

    bool Contact(uint64_t now, int set, int slot, uint64_t h,
                 const float* vl, const float* me)
    {
        if (Off() || slot >= kMaxPeers || !h)
            return false;
        if (g.active)
            return g.slot == static_cast<uint32_t>(slot);
        if (!vl || !me)
            return false;
        if (now < g.escCoolUntil)
            return false;   // escaped a pin recently: no re-pin
        if (gameplay::melee_hit_react::ReactionActive())
            return false;   // our own hit reaction runs (a simultaneous trade): plain blow
        // The victim must be in front of us and within reach.
        const float dx = vl[0] - me[0], dz = vl[2] - me[2];
        const float d = ::engine::math::Len2(dx, dz);
        if (d > core::kAttMax + 1.4f || ::engine::math::Abs(vl[1] - me[1]) > 1.3f)
            return false;
        // Kick the wall probe behind the victim (away from us) - read on a later frame.
        const float ux = d > 0.01f ? dx / d : 0.0f, uz = d > 0.01f ? dz / d : 1.0f;
        const Vector3 from{ vl[0], vl[1] + 0.9f, vl[2] };
        const Vector3 to  { vl[0] + ux * 1.1f, vl[1] + 0.9f, vl[2] + uz * 1.1f };
        g.wallFrom[0] = from.x; g.wallFrom[1] = from.y; g.wallFrom[2] = from.z;
        g.wallTo[0] = to.x; g.wallTo[1] = to.y; g.wallTo[2] = to.z;
        g.wallJob = engine::raycast::KickWorldRay(from, to, engine::raycast::kMaskStaticWorld, h);
        g.wallSlot = static_cast<uint32_t>(slot);
        g.wallH = h;
        g.wallSet = set;
        g.wallAt = now;
        if (!g.wallJob)
            TO1_LOG("mpn: pin wall probe not kicked for slot %d", slot);
        return false;   // the pin starts when the ray answers
    }

    int Predict(int set, int slot, uint64_t h, float swD)
    {
        // ext mpn_predict: hint row for this swing's contact - the ctxdown pin row of the
        // weapon set whose authored wall distance fits the victim's distance best.
        (void)slot; (void)h;
        int best = -1;
        float bd = 1e9f;
        for (int i = 0; i < ctxdown::Count(); ++i) {
            const auto& p = ctxdown::At(i);
            if (!core::PairIsPinName(p.name)) continue;
            const float err = ::engine::math::Abs(p.dmax - swD) + (p.style == set - 1 ? 0.0f : 0.5f);
            if (err < bd) { bd = err; best = i; }
        }
        return best;
    }

    int HintCd(int row1)
    {
        // ext mpn_hint_cd: the -hit pair of the ENTER row the SWING hinted (row1 = MPN row + 1)
        Init();
        const int r = row1 - 1;
        return r >= 0 && r < static_cast<int>(MPN_ROWS_N) && MPN_ROWS[r].kind == MPN_ENTER ? g_rowCd[r] : -1;
    }

    void BlowContact(uint64_t now)
    {
        if (!g.active) return;
        g.lastBlowMs = now;
        g.blows++;
        Deliver(static_cast<int>(g.slot), g.blows - 1, "QTE missed");
        if (g.blows > core::kMaxBlows) {
            End("max blows", 1);
        }
    }

    int FinisherRestore(int slot)
    {
        // ext mpn_fin_restore: for 3 s after a pin on this slot ends, the pin's saved
        // frame stands in for the takedown scan (which drops its plans while a pair runs).
        if (!g_fin.ok || g_fin.slot != slot || !g_fin.endMs || ClockMs() - g_fin.endMs > 3000) return 0;
        const uint64_t vh = NetPlayers::BySlot(slot).npcSid;
        if (!vh) return 0;
        float ap[7];
        const int row = PickTakedown(slot, vh, 0, ap, g.surf);
        return row >= 0 ? 1 : 0;
    }

    int DownTakeover(int slot)
    {
        // ext mpn_down_takeover: a down hit on the pinned victim while our pin pair
        // still plays - the pin gives way to its surface takedown.
        if (!g.active || static_cast<int>(g.slot) != slot) return 0;
        const uint64_t vh = NetPlayers::BySlot(slot).npcSid;
        FinisherHook(slot, vh, "a down hit landed during the pin");
        End("lethal blow", 1);
        return 1;
    }

    bool ContactWindow(uint32_t slot)
    {
        return g.active && g.slot == slot;
    }

    void HoldAtt()
    {
        g.holdAttUntil = ClockMs() + 1000;
    }

    bool HoldAttOn() noexcept
    {
        return g.holdAttUntil != 0 && ClockMs() < g.holdAttUntil;
    }

    bool PinRecent() noexcept
    {
        return g.pinRecentUntil != 0 && ClockMs() < g.pinRecentUntil;
    }

    void Recv(uint32_t slot, const uint8_t* buf, uint64_t len)
    {
        if (!buf || len < 2 || slot >= kMaxPeers)
            return;
        // MSG_MEX family 5: MDPO_BLOW(8), MDPO_ESC(9), MDPO_END(10), MDPO_BYST(7)
        const uint8_t op = buf[1];
        switch (op) {
        case core::kOpBlow: {   // attacker -> victim: {id, win lo, win hi}
            const uint64_t now = ClockMs();
            if (g.active && g.slot == slot) { BlowContact(now); break; }   // we are the pinner
            if (len < 7) break;
            const int win = buf[5] | (buf[6] << 8);
            g.qteOpen = true;
            g.qteOpenMs = now;
            g.qteEndMs = now + static_cast<uint64_t>(win) + static_cast<uint64_t>(core::kGraceMs);
            g.qteId = buf[4];
            g.qteSlot = static_cast<int>(slot);
            g.qteOk = false;
            g.qteShown = -1;   // no QTE starts burnt (v5-pinfix3)
            TO1_LOG("mpn: pin blow %d on us by slot %u: QTE open, window %d ms (+grace)", g.qteId, slot, win);
            break;
        }
        case core::kOpEsc:    // victim -> attacker: escape press
            if (g.qteOpen) {
                g.qteOpen = false;
                g.escCoolUntil = ClockMs() + static_cast<uint64_t>(core::kEscCoolMs);
            }
            break;
        case core::kOpEnd:    // pin ended
            g.active = false;
            g.qteOpen = false;
            g.qteOpenMs = 0;
            g.qteEndMs = 0;
            g.qteOk = false;
            g.dropUntil = 0;
            break;
        case core::kOpByst: {   // MDPO_BYST: slot's pin blow windup as a bystander sees it
            // {5, 7, uid lo, uid hi} + [win lo, win hi, row, ?] + [u64 clip]
            if (len < 8 || Off() || BystOff() || slot == static_cast<uint32_t>(net::session::MySlot())) break;
            const uint64_t now = ClockMs();
            if ((g.active && g.slot == slot)
                || (net::anim::paired::Active() && net::anim::paired::Get().role == 2
                    && net::anim::paired::Get().att == static_cast<int>(slot))
                || (g.active && slot == g.slot && g.qteEndMs && now <= g.qteEndMs + 400)) break;   // we are its pin's victim / pinner
            const int win = buf[5] | (buf[6] << 8);
            if (buf[7] >= static_cast<int>(MPN_ROWS_N) || win < 100 || win > 1500) break;
            uint64_t sc = 0;
            if (len >= 16) std::memcpy(&sc, buf + 8, 8);
            g_bystCall = true;
            VicSwing(slot, &MPN_ROWS[buf[7]], win, sc);
            g_bystCall = false;
            g_bystRep[slot] = { now, win, buf[7] };
            TO1_LOG("mpn: PIN windup of slot %u seen as a bystander: %s swing on its puppet, crossfade 0.30 s over the held pair half (MDPO_BYST)", slot, MPN_ROWS[buf[7]].move);
            break;
        }
        default:
            break;
        }
    }

    int VicGate(uint32_t slot, int pr)
    {
        // ext mpn_vic_gate: victim-side gate for accepting a pin blow.
        if (slot >= kMaxPeers) return 0;
        if (pr < 0 || pr >= ctxdown::Count()) return 0;
        if (!core::PairIsPinName(ctxdown::At(pr).name)) return 0;   // a pin row, not a parry
        if (Off()) return 0;
        return 1;
    }

    int NoteHit(uint32_t slot, uint64_t w, float dmg)
    {
        (void)w;   // logged only
        // ext mpn_note_hit: 1 = drop the blow (the pin takes it).
        const uint64_t now = ClockMs();
        // we escaped this blow: its pair is refused for 900 ms (ext vq_drop_until)
        if (g.qteOk && g.dropUntil && now < g.dropUntil && static_cast<int>(slot) == g.qteSlot)
            return 1;
        if (!g.active || g.slot != slot || !(dmg > 0.0f)) return 0;
        TO1_LOG("mpn: pin blow took the hit (weapon %llx, dmg %.0f)",
            static_cast<unsigned long long>(w), static_cast<double>(dmg));
        BlowContact(now);
        return 1;
    }

    int CamRole(int* slot)
    {
        if (!g.active) return 0;
        if (slot) *slot = g.slot;
        return 1; // pin camera role
    }

    bool VicHeld() { return g.active; }

    bool QteOpen() noexcept { return g.qteOpen; }

    bool PinnedAt(uint64_t& at) noexcept
    {
        if (!g.active) return false;
        at = g.startMs;
        return true;
    }

    bool BystPair(uint64_t move) noexcept
    {
        // ext mpn_byst_pair: a wall / low-cover pin blow pair (mp-*-wall-attack-* /
        // mp-*-cover-attack-*) that a bystander watches
        if (BystOff()) return false;
        const int cd = melee_duel_parry::CdPairOfMove(move);
        if (cd < 0) return false;
        const char* n = melee_duel_parry::CdName(cd);
        if (!n || std::strncmp(n, "mp-", 3) != 0) return false;
        return std::strstr(n, "wall-attack") != nullptr || std::strstr(n, "cover-attack") != nullptr;
    }

    bool BystReplica(int slot) noexcept
    {
        // ext mpn_byst_replica: the windup replica runs on that attacker's puppet
        // from the arrival to about the window's end + 0.5 s
        if (slot < 0 || slot >= kMaxPeers || BystOff() || !g_bystRep[slot].t) return false;
        const uint64_t now = ClockMs();
        return now >= g_bystRep[slot].t
            && now - g_bystRep[slot].t <= static_cast<uint64_t>(g_bystRep[slot].win) + 500;
    }

    void EarlyPress(uint64_t now)
    {
        // A press before the ring prompt opens burns that QTE (anti-mash, ext v5-pinfix3 5).
        if (g.qteOpen && core::PressBurns(now, RingAt())) {
            g.qteOpen = false;
            TO1_LOG("mpn: press too early - QTE burnt");
        }
    }

    void QtePress(uint64_t now)
    {
        // Victim's escape press during the QTE window.
        if (!g.qteOpen) return;
        if (!core::PressValid(now, g.qteOpenMs, g.qteEndMs)) return;
        // Valid escape: cut the pair, tell the attacker (kOpEsc), drop damage.
        const uint64_t rel = now > g.qteOpenMs ? now - g.qteOpenMs : 0;
        uint8_t body[8] = { 5, core::kOpEsc, 0, 0, 0, 0, 0, 0 };
        core::PackEsc(body + 4, 0, static_cast<uint16_t>(rel > 0xffff ? 0xffff : rel));
        net::session::SendEventRaw(static_cast<uint8_t>(NEVT_MEX), body, 8,
                                   static_cast<uint8_t>(g.slot));
        g.qteOpen = false;
        g.qteOpenMs = 0;
        g.qteEndMs = 0;   // a valid escape: no "Too late" linger
        g.dropUntil = now + 900;   // the escaped blow's pair is refused (ext vq_drop_until)
        g.escCoolUntil = now + static_cast<uint64_t>(core::kEscCoolMs);
        // the counter that follows a pin escape is a pin escape (its own damage)
        gameplay::dcounter::NotePinEscape(static_cast<int>(g.slot), now);
        TO1_LOG("mpn: victim escape press slot%u (%llu ms into the window)", g.slot,
            static_cast<unsigned long long>(rel));
    }

    bool SwingGuardOn() noexcept
    {
        return g.swingGuardUntil != 0 && ClockMs() < g.swingGuardUntil;
    }

} // namespace gameplay::melee_duel_pin
