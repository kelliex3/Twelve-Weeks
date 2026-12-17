// melee_qte.c - melee QTE: turn-based beats (attacker COMBO / defender DODGE or
// STRIKE on the shared clock), initiative flips, melee camera, beat contacts.
// Opt-out t2r-no-melee-qte.txt (re-read every 2 s).
// Log prefix "mqte:".
#include "gameplay/melee/dodge/melee-qte.hpp"

#include "engine/core/config/flag.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "log.hpp"
#include "net/match/player/net-player.hpp"
#include "sid/sid.hpp"

#include "gameplay/world-prompt.hpp"

#include <cmath>

namespace gameplay::melee_qte {

    namespace {

        inline bool OffFlag() { return engine::flag::Present("t2r-no-melee-qte.txt"); }

        uint64_t ClockMs()
        {
            const double m = engine::frame::NowMs();
            return m > 0.0 ? static_cast<uint64_t>(m) : 0ull;
        }

        static constexpr int kCoolMs = 1500;

        struct Qte {
            bool   active = false;
            Kind   kind = Kind::kNone;
            uint32_t slot = 0;
            uint64_t startMs = 0, endMs = 0;
            bool   pressed = false;
        };
        Qte g_qtes[kMaxPeers];

        const char* KindText(Kind k)
        {
            switch (k) {
            case Kind::kCombo: return "combo";
            case Kind::kDodge: return "dodge";
            case Kind::kStrike: return "strike";
            default: return "none";
            }
        }

    } // namespace

    bool On() noexcept { return !OffFlag(); }

    bool Begin(uint32_t slot, Kind kind)
    {
        if (!On() || slot >= kMaxPeers)
            return false;
        if (g_qtes[slot].active)
            return false;
        const uint64_t now = ClockMs();
        g_qtes[slot] = Qte{};
        g_qtes[slot].active = true;
        g_qtes[slot].kind = kind;
        g_qtes[slot].slot = slot;
        g_qtes[slot].startMs = now;
        g_qtes[slot].endMs = now + static_cast<uint64_t>(kWindowMs);
        ShowPrompt(slot, KindText(kind));
        QteCamera(slot, true);
        TO1_LOG("mqte: slot%d begin %s", slot, KindText(kind));
        return true;
    }

    bool Press(uint32_t slot, uint64_t nowMs)
    {
        if (!On() || slot >= kMaxPeers)
            return false;
        Qte& q = g_qtes[slot];
        if (!q.active)
            return false;
        if (nowMs > q.endMs)
            return false;   // window closed
        q.pressed = true;
        HidePrompt(slot);
        QteCamera(slot, false);
        q.active = false;
        TO1_LOG("mqte: slot%d press %s taken", slot, KindText(q.kind));
        return true;
    }

    void Tick(uint64_t nowMs)
    {
        if (!On())
            return;
        for (int i = 0; i < kMaxPeers; ++i) {
            Qte& q = g_qtes[i];
            if (!q.active)
                continue;
            if (nowMs >= q.endMs) {
                HidePrompt(i);
                QteCamera(i, false);
                q.active = false;
                TO1_LOG("mqte: slot%d %s timed out", i, KindText(q.kind));
            }
        }
    }

    void Reset()
    {
        if (!On())
            return;
        for (int i = 0; i < kMaxPeers; ++i) {
            if (g_qtes[i].active) {
                HidePrompt(i);
                QteCamera(i, false);
            }
            g_qtes[i] = Qte{};
        }
    }

    bool BarState(float* frac, float* alpha) noexcept
    {
        if (frac) *frac = 0.0f;
        if (alpha) *alpha = 0.0f;
        const Qte* q = nullptr;
        for (const Qte& e : g_qtes)
            if (e.active && (!q || e.endMs > q->endMs)) q = &e;
        if (!q || !q->startMs)
            return false;
        const uint64_t now = ClockMs();
        if (now >= q->endMs || now < q->startMs || q->endMs <= q->startMs)
            return false;
        const uint64_t left = q->endMs - now, len = q->endMs - q->startMs, in = now - q->startMs;
        if (frac) *frac = static_cast<float>(left) / static_cast<float>(len);
        float a = left < 90 ? static_cast<float>(left) / 90.0f : 1.0f;
        if (in < 60) { const float i = static_cast<float>(in) / 60.0f; if (i < a) a = i; }
        if (alpha) *alpha = a;
        return true;
    }

    bool Active(uint32_t slot) noexcept
    {
        return slot < kMaxPeers && g_qtes[slot].active;
    }

    Kind CurrentKind(uint32_t slot) noexcept
    {
        return (slot < kMaxPeers) ? g_qtes[slot].kind : Kind::kNone;
    }

    // ---- native seams (engine / widget / camera) -----------------------
    void ShowPrompt(uint32_t slot, const char* text) noexcept
    {
        // QTE prompt widget: show the beat prompt as a world prompt on the target puppet.
        if (!text) return;
        uint64_t h = SID("player");
        if (slot < kMaxPeers) h = NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        gameplay::world_prompt::Prompt(h, text, -1.0f);
    }
    void HidePrompt(uint32_t slot) noexcept
    {
        uint64_t h = SID("player");
        if (slot < kMaxPeers) h = NetPlayers::BySlot(static_cast<int>(slot)).npcSid;
        gameplay::world_prompt::Withdraw(h);
    }
    void QteCamera(uint32_t slot, bool on) noexcept
    {
        // melee camera during QTE: narrow the FOV for dramatic framing.
        (void)slot;
        if (on)
            CAMERA::OVERRIDE_FOV(45.0f);
        else
            CAMERA::OVERRIDE_FOV(60.0f);
    }

} // namespace gameplay::melee_qte
