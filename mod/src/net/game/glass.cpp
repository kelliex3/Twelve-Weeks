// ported from tools/ext/glass.c

#include <winsock2.h>
#include <windows.h>

#include "net/protocol/glass.hpp"

#include "log.hpp"          // TO1_LOG must precede engine/script.hpp (it uses it in a template)
#include "engine/core/config/flag.hpp"
#include "engine/core/exec/addresses.hpp"
#include "engine/core/exec/exe.hpp"
#include "engine/core/exec/patterns.hpp"
#include "engine/core/exec/scan.hpp"
#include "engine/core/memory/ptr.hpp"
#include "engine/core/time/frame.hpp"
#include "engine/script/script.hpp"
#include "engine/types/breakable.hpp"
#include "net/game/session/peertrust.hpp"
#include "net-common.hpp"
#include "net-gui2.hpp"
#include "net/match/player/net-player.hpp"
#include "net-protocol.hpp"
#include "net/online/session/net-session.hpp"

#include <cstdint>
#include <cstring>

namespace net::glass {

    namespace {

        using engine::types::BreakableEvent;
        using engine::types::BreakablePane;
        using engine::types::EventArg;
        using engine::types::EventSlot;
        using engine::types::EventTarget;

        // ---- wire (ext MSG_GLASS) ----------------------------------------------
        constexpr uint8_t   kMsgGlass = static_cast<uint8_t>(NEVT_GLASS); // pinned to the ext's byte
        constexpr uint64_t  kBreak    = engine::types::kBreakableBreakEvent;

        // ---- registry (ext GL_REG_MAX / GL_HASH / g_gl_fast) -------------------
        constexpr int kRegMax   = 2048;   // panes the hook has seen
        constexpr int kHashSize = 8192;   // open-addressing index over g_reg (by object address)
        constexpr int kFastN    = 64;     // direct-mapped cache: the hot path of the hook
        constexpr int kJoinMax  = 20;     // panes per joiner message (ext: 20 entries a message)

        // The pieces 0..255 whose break event was handled here (ext `done[4]`).
        struct PieceMask {
            uint64_t words[4] = {};

            bool Has(uint32_t piece) const
            {
                return piece < 256
                    && ((words[piece >> 6] >> (piece & 63)) & 1ULL) != 0;
            }
            void Set(uint32_t piece)
            {
                if (piece < 256)
                    words[piece >> 6] |= 1ULL << (piece & 63);
            }
            void Clear()
            {
                words[0] = words[1] = words[2] = words[3] = 0;
            }
        };

        // A pane the hook has seen. `done` is a bit mask of pieces 0..255 that got their
        // break event here; `piece` is the last one (the joiner fallback when no bit is set).
        struct Reg {
            BreakablePane* obj = nullptr;
            uint64_t       id = 0;
            uint64_t       vt = 0;
            PieceMask      done;
            uint32_t       piece = 0xffffffffu;
        };
        Reg      g_reg[kRegMax];
        int16_t  g_hash[kHashSize] = {};   // index + 1 into g_reg, 0 = empty
        int      g_nreg = 0;

        struct Fast {
            BreakablePane* obj = nullptr;
            uint64_t       id = 0;
            uint64_t       vt = 0;
        };
        Fast g_fast[kFastN];

        // Per-slot "active at the last check" bits (ext `was[]`).
        struct SlotSeen {
            uint32_t bits = 0;

            bool Has(uint32_t slot) const
            {
                return slot < 32 && ((bits >> slot) & 1u) != 0;
            }
            void Set(uint32_t slot, bool on)
            {
                if (slot >= 32)
                    return;
                if (on)
                    bits |= 1u << slot;
                else
                    bits &= ~(1u << slot);
            }
        };
        SlotSeen g_was;

        int      g_replay = 0;                 // delivering a peer's break: the hook must not echo it
        bool     g_on = false;                 // hook installed and not opted out
        bool     g_tried = false;              // install attempted (never re-checked)

        using FindFn   = BreakablePane* (__fastcall*)(uint64_t id);
        using SendEvFn = void (__fastcall*)(uint8_t* out, uint8_t* sender, uint64_t sid,
                                           EventTarget* target, EventArg* a0, EventArg* a1,
                                           EventArg* a2, EventArg* a3);

        FindFn   g_find = nullptr;
        SendEvFn g_sendEv = nullptr;
        SafetyHookInline g_hkHandleEvent;

        uint32_t g_nsent = 0, g_nrecv = 0, g_npurge = 0;

        bool LogCap(int& c, int n) { return c++ < n; }

        template <typename T>
        bool Readable(const T* p, size_t n = sizeof(T))
        {
            return ::engine::ptr::Readable(reinterpret_cast<uintptr_t>(p), n);
        }

        // ---- registry (ext GlHidx / GlDone* / GlLive) --------------------------
        unsigned Hidx(const BreakablePane* obj)
        {
            return static_cast<unsigned>(
                ((reinterpret_cast<uintptr_t>(obj) >> 4) * 2654435761u >> 7) & (kHashSize - 1));
        }

        bool Live(const BreakablePane* obj, uint64_t id)
        {
            return obj && Readable(obj)
                && obj->paneId == id
                && obj->vtable != 0;
        }

        // The old registry was a 256-entry table that was never cleared; the level has far
        // more breakables than that, so after a few matches it was full and the hook sent
        // NOTHING any more. Now it is hashed by object address, 2048 entries, and when it
        // fills up only the live BROKEN panes (the joiner list needs them) are kept --
        // unbroken ones are re-learned from their next event.
        void RegPurge()
        {
            int k = 0;
            for (int i = 0; i < g_nreg; i++) {
                BreakablePane* o = g_reg[i].obj;
                if (Live(o, g_reg[i].id) && o->vtable == g_reg[i].vt
                    && o->flags.broken) {
                    if (k != i)
                        g_reg[k] = g_reg[i];
                    k++;
                }
            }
            TO1_LOG("glass: registry full (%d panes) - kept the %d live broken ones\n", g_nreg, k);
            g_nreg = k;
            g_npurge++;
            memset(g_hash, 0, sizeof g_hash);
            for (int i = 0; i < k; i++) {
                unsigned h = Hidx(g_reg[i].obj);
                while (g_hash[h])
                    h = (h + 1) & (kHashSize - 1);
                g_hash[h] = static_cast<int16_t>(i + 1);
            }
        }

        // Registry entry of a pane object (created on first sight); a recycled address
        // (other id / vtable) starts fresh.
        int RegGet(BreakablePane* obj, bool create)
        {
            const uint64_t id = obj->paneId;
            const uint64_t vt = obj->vtable;
            unsigned h = Hidx(obj);
            while (g_hash[h]) {
                const int i = g_hash[h] - 1;
                if (g_reg[i].obj == obj) {
                    if (g_reg[i].id != id || g_reg[i].vt != vt) {
                        g_reg[i].id = id;
                        g_reg[i].vt = vt;
                        g_reg[i].done.Clear();
                        g_reg[i].piece = 0xffffffffu;
                    }
                    return i;
                }
                h = (h + 1) & (kHashSize - 1);
            }
            if (!create)
                return -1;
            if (g_nreg >= kRegMax) {
                // Full: purge keeps the live broken panes (the joiner list needs them).
                // If that frees nothing (every slot is a live broken pane) there is no room
                // -- the caller still sends the break, it just cannot track the piece.
                const int before = g_nreg;
                RegPurge();
                if (g_nreg == before)
                    return -1;
                return RegGet(obj, create);
            }
            const int i = g_nreg++;
            g_reg[i].obj = obj;
            g_reg[i].id = id;
            g_reg[i].vt = vt;
            g_reg[i].done.Clear();
            g_reg[i].piece = 0xffffffffu;
            g_hash[h] = static_cast<int16_t>(i + 1);
            return i;
        }

        // ---- event arg tags (ext GlArgInt / GlTagScalar / GlTagInt) ------------
        // An event arg as the engine's own reader reads it: tag 1 bool,
        // 2-5 / 10 u32, 6 float.
        uint32_t ArgInt(const EventArg& a)
        {
            if (a.tag == 1)
                return *reinterpret_cast<const uint8_t*>(&a.value) != 0;
            if (a.tag == 6) {
                float f;
                memcpy(&f, &a.value, sizeof f);
                return static_cast<uint32_t>(static_cast<int32_t>(f));
            }
            return static_cast<uint32_t>(a.value);
        }

        bool TagScalar(uint16_t t)
        {
            return t == 1 || t == 2 || t == 3 || t == 6 || t == 10;
        }

        bool TagInt(uint16_t t)
        {
            return t == 2 || t == 3 || t == 4 || t == 5 || t == 10;
        }

        // ---- pane lookup -------------------------------------------------------
        BreakablePane* FindPane(uint64_t id, int* viaReg)
        {
            *viaReg = 0;
            BreakablePane* o = g_find ? g_find(id) : nullptr;
            if (Live(o, id))
                return o;
            for (int i = 0; i < g_nreg; i++)
                if (g_reg[i].id == id && Live(g_reg[i].obj, id)
                    && g_reg[i].obj->vtable == g_reg[i].vt) {
                    *viaReg = 1;
                    return g_reg[i].obj;
                }
            return nullptr;
        }

        // Replay a peer's break on the pane through the engine's event sender (target handle
        // = {obj+0x80 slot ptr, obj+0x94 id}, as the coat reboot does).
        bool Replay(BreakablePane* obj, uint32_t piece, const EventArg* args, int nargs)
        {
            if (!g_sendEv || !Readable(&obj->slot) || !Readable(&obj->id))
                return false;
            EventSlot* slot = obj->slot;
            if (!slot || !Readable(slot) || slot->owner != obj)
                return false;

            alignas(32) uint8_t out[0x100] = {};
            alignas(16) uint8_t snd[16] = {};
            EventTarget tgt{ {}, slot, obj->id, 0 };   // {} = the EngineObject base
            EventArg al[4] = {};

            for (int i = 0; i < nargs && i < 3; i++) {
                const EventArg& a = args[i];
                if (i == 2) {           // the piece index: the sender's tag when it is an int kind, else a plain int
                    al[i].tag = TagInt(a.tag) ? a.tag : 2;
                    al[i].value = piece;
                } else if (TagScalar(a.tag)) {
                    al[i] = a;          // scalars travel; anything pointer-like becomes int 0
                } else {
                    al[i].tag = 2;
                }
            }
            for (int i = nargs < 0 ? 0 : nargs; i < 3; i++)
                al[i].tag = 2;              // missing args: int 0 (the piece goes in arg 2 below)
            if (nargs < 3)
                al[2].value = piece;

            g_replay = 1;
            g_sendEv(out, snd, kBreak, &tgt, &al[0], &al[1], &al[2], &al[3]);
            g_replay = 0;
            return true;
        }

        // Apply one peer break / one joiner entry on the pane.
        void Apply(uint8_t slot, uint64_t id, uint32_t piece, const EventArg* args, int nargs,
                   const char* what)
        {
            int via = 0;
            BreakablePane* obj = FindPane(id, &via);
            if (!obj) {
                static int n;
                if (LogCap(n, 30))
                    TO1_LOG("glass: slot %u %s pane %016llx piece %d - NOT FOUND here (level object missing)\n",
                        slot, what, static_cast<unsigned long long>(id), static_cast<int>(static_cast<int32_t>(piece)));
                return;
            }
            const int ri = RegGet(obj, true);
            if (ri >= 0 && !obj->flags.broken)
                g_reg[ri].done.Clear();      // a reset pane (new round): forget old pieces
            if (ri >= 0 && g_reg[ri].done.Has(piece)) {
                static int n;
                if (LogCap(n, 60))
                    TO1_LOG("glass: slot %u %s pane %016llx piece %u - already broken here (skipped)\n",
                        slot, what, static_cast<unsigned long long>(id), piece);
                return;
            }
            if (ri < 0 && obj->flags.broken) {
                TO1_LOG("glass: slot %u %s pane %016llx - already broken here (skipped)\n",
                    slot, what, static_cast<unsigned long long>(id));
                return;
            }

            const bool ok = Replay(obj, piece, args, nargs);
            if (ri >= 0) {
                g_reg[ri].done.Set(piece);
                g_reg[ri].piece = piece;
            }
            g_nrecv++;
            TO1_LOG("glass: slot %u %s pane %016llx piece %d - %s (%p%s) broken flag now %d\n",
                slot, what, static_cast<unsigned long long>(id), static_cast<int>(static_cast<int32_t>(piece)),
                ok ? "replayed through the engine event path" : "REPLAY FAILED",
                static_cast<void*>(obj), via ? ", found via registry" : "", obj->flags.broken);
        }

        void Pre(BreakablePane* obj, BreakableEvent* ev);

        void __fastcall HkHandleEvent(BreakablePane* obj, BreakableEvent* ev)
        {
            // perf: this hook sits on the base handler of EVERY event sent to any breakable,
            // so the common case -- a pane we already know, an event that is not the break --
            // must cost a few loads: the 64-entry direct-mapped cache skips the two
            // readability probes and the registry scan.
            const unsigned fi = static_cast<unsigned>((reinterpret_cast<uintptr_t>(obj) >> 5) & (kFastN - 1));
            if (!(g_on && obj && ev && g_fast[fi].obj == obj
                  && ev->hash != kBreak
                  && obj->paneId == g_fast[fi].id
                  && obj->vtable == g_fast[fi].vt))
                Pre(obj, ev);
            g_hkHandleEvent.fastcall<void>(obj, ev);
        }

        // Send one break to every peer: the typed header then n arg slots.
        void SendBreak(const MsgBreakHeader& h, const EventArg* args, int n)
        {
            uint8_t buf[sizeof(MsgBreakHeader) + 16 * 3] = {};
            memcpy(buf, &h, sizeof h);
            for (int i = 0; i < n; i++)
                memcpy(buf + sizeof h + 16 * i, &args[i], 16);
            net::session::SendEventRaw(kMsgGlass, buf,
                static_cast<uint8_t>(sizeof h + 16 * n));
        }

        // Send the joiner list to one slot.
        void SendList(uint8_t target, uint8_t n, const MsgListEntry* entries)
        {
            uint8_t buf[sizeof(MsgListHeader) + sizeof(MsgListEntry) * kJoinMax] = {};
            const MsgListHeader h{ MsgOp::List, n };
            memcpy(buf, &h, sizeof h);
            memcpy(buf + sizeof h, entries, sizeof(MsgListEntry) * n);
            net::session::SendEventRaw(kMsgGlass, buf,
                static_cast<uint8_t>(sizeof h + sizeof(MsgListEntry) * n), target);
        }

        void Pre(BreakablePane* obj, BreakableEvent* ev)
        {
            if (!(g_on && obj && ev && Readable(ev) && Readable(obj)))
                return;

            if (ev->hash == kBreak) {
                const int ri = RegGet(obj, true);
                const uint64_t id = obj->paneId;
                const int16_t nargs = ev->argCount;
                const uint32_t piece = nargs >= 3 ? ArgInt(ev->args[2]) : 0xffffffffu;
                if (ri >= 0 && !obj->flags.broken)
                    g_reg[ri].done.Clear();      // a reset pane (new round): forget old pieces

                if (g_replay) {
                    static int n;
                    if (LogCap(n, 40))
                        TO1_LOG("glass: pane %016llx piece %u - the replayed peer break reached the pane's handler (not echoed)\n",
                            static_cast<unsigned long long>(id), piece);
                } else if (net::gui2::InMatch()) {
                    // The level breaks ~12-25 panes itself while it loads -- the same on every
                    // client, nothing to send. A pane without a registry slot is still sent
                    // (ri < 0 only if the table could not take it).
                    if (ri >= 0 && g_reg[ri].done.Has(piece)) {
                        // this piece's break was already handled here (a repeat of the physics event)
                    } else {
                        if (ri >= 0) {
                            g_reg[ri].done.Set(piece);
                            g_reg[ri].piece = piece;
                        }
                        g_nsent++;
                        static int nlog;
                        if (LogCap(nlog, 300)) {
                            TO1_LOG("glass: our break - pane %016llx %p piece %d args %d tags %u/%u/%u\n",
                                static_cast<unsigned long long>(id), static_cast<void*>(obj),
                                static_cast<int>(static_cast<int32_t>(piece)), static_cast<int>(nargs),
                                ev->args[0].tag,
                                nargs > 1 ? ev->args[1].tag : 0,
                                nargs > 2 ? ev->args[2].tag : 0);
                        }
                        const int n3 = nargs > 3 ? 3 : nargs < 0 ? 0 : nargs;
                        const MsgBreakHeader h{
                            MsgOp::Break, id, piece, static_cast<uint8_t>(n3) };
                        SendBreak(h, ev->args, n3);
                    }
                }
            } else {
                RegGet(obj, true);      // learn the pane from any event it gets (the receiver fallback)
            }

            const int rf = RegGet(obj, false);
            if (rf >= 0) {
                const unsigned fi = static_cast<unsigned>((reinterpret_cast<uintptr_t>(obj) >> 5) & (kFastN - 1));
                g_fast[fi].id = g_reg[rf].id;
                g_fast[fi].vt = g_reg[rf].vt;
                g_fast[fi].obj = obj;
            }
        }

        bool Install()
        {
            if (g_tried)
                return g_on;
            g_tried = true;

            if (!::engine::flag::Absent("t2r-no-glass-sync.txt")) {
                TO1_LOG("glass: sync OFF (t2r-no-glass-sync.txt)\n");
                return false;
            }

            const uintptr_t handleEvent = ::engine::exe::GameModule() + ::engine::addresses::kGlassHandleEvent;
            const uintptr_t eventSender = ::engine::exe::GameModule() + ::engine::addresses::kGlassEventSender;

            if (!::engine::scan::Pinned(Patterns::GlassEventSenderPrologue, eventSender)) {
                TO1_LOG("glass: sync NOT installed - exe 0x%x (event sender) differs in this build\n",
                    static_cast<unsigned>(::engine::addresses::kGlassEventSender));
                return false;
            }
            if (!::engine::scan::Pinned(Patterns::GlassHandleEventPrologue, handleEvent)) {
                TO1_LOG("glass: sync NOT installed - exe 0x%x (HandleEvent) differs in this build\n",
                    static_cast<unsigned>(::engine::addresses::kGlassHandleEvent));
                return false;
            }

            g_sendEv = ::engine::exe::Function<SendEvFn>(::engine::addresses::kGlassEventSender);
            g_find = ::engine::exe::Function<FindFn>(::engine::addresses::kGlassFindPane);
            g_hkHandleEvent = safetyhook::create_inline(
                ::engine::exe::At(::engine::addresses::kGlassHandleEvent),
                reinterpret_cast<void*>(HkHandleEvent));
            g_on = static_cast<bool>(g_hkHandleEvent);
            TO1_LOG("glass: sync %s (break event 0x%llx at exe 0x%x, replay through 0x%x, pane lookup 0x%x by obj+0xc0, MSG_GLASS 0x%02X)\n",
                g_on ? "on" : "NOT installed", static_cast<unsigned long long>(kBreak),
                static_cast<unsigned>(::engine::addresses::kGlassHandleEvent),
                static_cast<unsigned>(::engine::addresses::kGlassEventSender),
                static_cast<unsigned>(::engine::addresses::kGlassFindPane), kMsgGlass);
            return g_on;
        }

    }

    void OnEvent(uint8_t senderSlot, const uint8_t* data, uint8_t size)
    {
        if (!g_on || senderSlot >= kMaxNetPlayers || !data || size < sizeof(MsgListHeader))
            return;

        switch (static_cast<MsgOp>(data[0])) {
        case MsgOp::Break: {
            MsgBreakHeader h{};
            if (size < sizeof h)
                return;
            memcpy(&h, data, sizeof h);
            const int n = h.nargs > 3 ? 3 : h.nargs;
            if (size < sizeof h + 16 * n)
                return;
            if (!(h.piece < 4096u || h.piece == 0xffffffffu)) {
                // peertrust glass_piece (LOG by default): log-only "would drop", accept;
                // t2r-peertrust.txt "glass_piece=drop" enforces the drop. Matches ext.
                const uint64_t ms = ::engine::frame::Ms();
                if (net::peertrust::Deny(net::peertrust::core::kGlassPiece, senderSlot, ms)) {
                    TO1_LOG("glass: slot %u piece %u out of range - dropped (peertrust glass_piece)\n",
                        senderSlot, h.piece);
                    return;
                }
                // log-only/off/master-off: Deny logged the rate-limited "would drop"
                // when due; accept, as the ext does.
            }
            EventArg args[3] = {};
            for (int i = 0; i < n; i++)
                memcpy(&args[i], data + sizeof h + 16 * i, 16);
            Apply(senderSlot, h.paneId, h.piece, args, n, "break");
            break;
        }
        case MsgOp::List: {
            MsgListHeader h{};
            memcpy(&h, data, sizeof h);
            for (int k = 0; k < h.n && size >= sizeof h + sizeof(MsgListEntry) * (k + 1); k++) {
                MsgListEntry e{};
                memcpy(&e, data + sizeof h + sizeof(MsgListEntry) * k, sizeof e);
                if (!(e.piece < 4096u || e.piece == 0xffffffffu)) {
                    const uint64_t ms = ::engine::frame::Ms();
                    if (net::peertrust::Deny(net::peertrust::core::kGlassPiece, senderSlot, ms)) {
                        TO1_LOG("glass: slot %u piece %u out of range - dropped (peertrust glass_piece)\n",
                            senderSlot, e.piece);
                        continue;
                    }
                    // log-only/off/master-off: accept, as the ext does.
                }
                Apply(senderSlot, e.paneId, e.piece, nullptr, 0, "list");
            }
            break;
        }
        default:
            break;
        }
    }

    void Tick()
    {
        if (!Install())
            return;

        static uint64_t nextStats = 0;
        const uint64_t frame = ::engine::frame::Count();
        if (frame >= nextStats) {
            nextStats = frame + 3600;
            if (g_nsent || g_nrecv || g_npurge)
                TO1_LOG("glass: stats - sent %u breaks, replayed %u from peers, registry %d panes, %u purges\n",
                    g_nsent, g_nrecv, g_nreg, g_npurge);
        }

        if (frame % 30 != 0)
            return;

        // A joiner (slot turned active) gets the list of the panes broken on our screen.
        for (uint32_t s = 0; s < kMaxNetPlayers; s++) {
            const bool act = NetPlayers::BySlot(static_cast<int>(s)).IsActiveRemote();
            if (act && !g_was.Has(s)) {
                MsgListEntry entries[kJoinMax];
                int n = 0, total = 0;
                for (int i = 0; i < g_nreg; i++) {
                    if (!Live(g_reg[i].obj, g_reg[i].id)
                        || g_reg[i].obj->vtable != g_reg[i].vt
                        || !g_reg[i].obj->flags.broken)
                        continue;
                    uint32_t pcs[257];
                    int np = 0;
                    for (uint32_t pc = 0; pc < 256; pc++)
                        if (g_reg[i].done.Has(pc))
                            pcs[np++] = pc;
                    if (!np)
                        pcs[np++] = g_reg[i].piece;
                    for (int k = 0; k < np; k++) {
                        entries[n] = MsgListEntry{ g_reg[i].id, pcs[k] };
                        n++;
                        total++;
                        if (n == kJoinMax) {
                            SendList(static_cast<uint8_t>(s), kJoinMax, entries);
                            n = 0;
                        }
                    }
                }
                if (n)
                    SendList(static_cast<uint8_t>(s), static_cast<uint8_t>(n), entries);
                TO1_LOG("glass: slot %u is here - sent %d broken pane(s)\n", s, total);
            }
            g_was.Set(s, act);
        }
    }

    void Reset()
    {
        memset(g_hash, 0, sizeof g_hash);
        g_nreg = 0;
        memset(g_reg, 0, sizeof g_reg);
        memset(g_fast, 0, sizeof g_fast);
        g_was = SlotSeen{};
        g_nsent = g_nrecv = g_npurge = 0;
    }

}
