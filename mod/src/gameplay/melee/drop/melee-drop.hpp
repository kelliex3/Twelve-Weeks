#pragma once

#include "net/protocol/net-protocol.hpp"
#include <cstdint>

// melee_drop.c (v5-dis4): every death of a melee carrier drops ITS weapon with
// ITS durability; disarms of a stowed weapon. MSG_MOWN 0xA6. 
//   MSG_MOWN [u8 ver=1][u64 carried melee][i16 durability -1 unknown][u8 seq],
//   sent every 2s / on change, never while dead; receivers keep last-seen while alive.
// Death drop: on every screen but the victim's, 20 frames after death, or once no
//   paired move / execution holds the body (max 200 frames), spawn THAT weapon at
//   its body with ITS durability. Old pool drop (`g_peer_melee`) only for a peer
//   that never sent MSG_MOWN. Disarm: a victim with no melee in hand that carries
//   one gets disarm rows of that class; disarm hand-off forgets the weapon on every
//   screen. Opt-outs `t2r-no-mown-drop.txt`, `t2r-dis-held-only.txt`,
//   `t2r-mown-no-sweep-wait.txt`, `t2r-no-pickup-dur.txt`, `t2r-mown-hand-only.txt`,
//   `t2r-no-pickup-stow.txt`. Log "melee own:"/"melee drop:".
// Native `DC::Call<"spawn-item-pickup">` etc. Transcribed; not runtime-verified.
namespace gameplay::melee_drop {

    inline constexpr uint8_t  kMsgMown = NEVT_MOWN;
    inline constexpr uint64_t kMownFreshMs = 6000; // MOWN_FRESH_MS
    inline constexpr int      kMownDropDelay = 20; // MOWN_DROP_DELAY (frames)
    inline constexpr int      kMownDropMax = 200;  // MOWN_DROP_MAX (frames)
    inline constexpr int      kPdurN = 24;         // PDUR_N pickup durability ledger
    inline constexpr int      kMaxPeers = 8;

    void Tick();            // mdrop_tick
    void SendTick();        // mown_send_tick (every 250ms / on change / 2s heartbeat)
    void Recv(uint32_t slot, const uint8_t* b, uint64_t len); // mown_recv
    void Reset();

    // `mown_forget`: a disarm took it: forget it on every screen + ignore 5s.
    void Forget(int s, uint64_t w);
    uint64_t Peer(int s);   // mown_peer: carried droppable melee last seen alive, 0 if none/stale/dead
    int PeerDur(int s);     // mown_peer_dur
    bool Droppable(uint64_t w, const char** nm); // mown_droppable
    bool DisHeldOnly();     // t2r-dis-held-only.txt
    bool Off();             // t2r-no-mown-drop.txt

    // pickup durability ledger (pdur_*)
    void PdurNote(uint64_t h, uint64_t item, int dur, const float pos[3], const char* why); // pdur_note
    void PdurWant(uint64_t w, int dur, const char* why);                                   // pdur_want
    int PdurPick(uint64_t w, char* why, size_t wl);                                        // pdur_pick

    // native seams
    uint64_t SpawnPickup(const float pos[3], const char* name, int count, const char* why); // drop_melee_named
    void DropPickup(const float pos[3], int style);                                         // drop_melee_pickup
    uint64_t KillBodyLocator(int slot);                                                    // kill_body_locator
    int MeleeDurName(const char* name);                                                    // melee_dur_name
    bool MeleeDurW(uint64_t w);                                                            // melee_dur_w
    // The SP disarm rows' defender weapon mask (mduel_fin.h MDF_META): one bit
    // per weapon family. The drop pool reads it as a style.
    union DisMask {
        uint64_t raw;
        struct {
            uint64_t reserved0   : 10;
            uint64_t oneHBlunt   : 1;    // bit 10 (0x400)
            uint64_t reserved1   : 9;
            uint64_t hatchet     : 1;    // bit 20 (0x100000)
            uint64_t reserved2   : 2;
            uint64_t hatchetVarA : 1;    // bit 23 (0x800000)
            uint64_t hatchetVarB : 1;    // bit 24 (0x1000000)
            uint64_t reserved3   : 3;
            uint64_t twoHBlunt   : 1;    // bit 28 (0x10000000)
            uint64_t reserved4   : 35;
        };
    };
    static_assert(sizeof(DisMask) == 8, "disarm mask");

    DisMask DisClass(uint64_t w, const char** nm);                                          // cd_dis_class
    // cd_dis_drop_style: the MELEE_DROP_POOL style of a disarm mask
    // (0 1h blunt, 1 hatchet, 2 2h blunt, -1 not a droppable melee family).
    int DisDropStyle(DisMask m) noexcept;
    uint64_t BaseWeapon(uint64_t w);                                                       // base_weapon
    bool SendTramp(uint8_t type, const uint8_t* b, uint64_t n, uint8_t target);            // g_send_tramp

    // ext MELEE_TAB rows (shared with the autodraw pickup-stow seam).
    int         MeleeTabCount();                                                          // sizeof MELEE_TAB
    const char* MeleeTabName(int i);                                                       // MELEE_TAB[i].n

} // namespace gameplay::melee_drop
