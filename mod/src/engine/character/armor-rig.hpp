#pragma once

#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>

// Ported from tools/ext/t2r-ext.c's skinned-armour section (re/armor-rig.md, re/armor-rattler.md):
// the helmet / vest as LOOK PARTS instead of rigid attachments. Every faction-pool look has an
// armoured twin "<look>-t2r-arm" (the ext's dc_data_patches build adds them: the base look's parts
// + the Rattler helmet slaver-male-helmet-02 + the plate carrier slaver-vest-04-torso, both hidden at
// spawn). The own / puppet spawn swaps the look string for the spawn call only (the wire keeps the
// base name); the two parts -- plus the pushed body / coat copies -- are then shown / hidden with the
// draw-control mesh calls as the armour comes and goes, and the parts the helmet clashes with
// (Seraphite hood up, WLF hats) are hidden while it shows.
//
// This module is the tables + the engine access + the per-body apply. The skinned-armour part of
// the per-frame DRIVER (ext feature_armor_visual) is gameplay::armor::VisualTick, which feeds the
// helmet/vest mask from the armour state; the ext driver's coat, pistol and rigid-attach halves are
// still unported. g_bpPupOff has its producer in backpack-puppet.cpp and g_hoodUp (mpsnow.c) in
// gameplay::armor::HoodTick.
//
// Bodies: 0..kSlots-1 puppet slots, kUs = us (ext T2R_US).

namespace engine::armor_rig {

#ifdef TO1_SLOTS4
    inline constexpr int kSlots = 4;
#else
    inline constexpr int kSlots = 8;
#endif
    inline constexpr int kUs     = kSlots;         // ext T2R_US
    inline constexpr int kBodies = kSlots + 1;

    inline constexpr int kRigN     = 16;           // ext ARMOR_RIG_N
    inline constexpr int kRigMaleN = 12;           // ext ARMOR_RIG_N_MALE (rows >= this are female)
    inline constexpr int kBodyN    = 4;            // ext ARMOR_RIG_BODY_N
    inline constexpr int kFlN      = 8;            // ext FL_N (look slots per faction)

    inline constexpr const char* kSuffix = "-t2r-arm";   // ext ARMOR_RIG_SUFFIX
    inline constexpr std::size_t kLookFieldCap = 0x28;   // engine look-name field width

    // ext ArmorBodyT: the original body part and its pushed / pulled copy, shown / hidden per `mask`
    // (bit 0 helmet, bit 1 vest). copy on (original off) iff the armour piece over it shows.
    struct BodyPair { const char* orig; const char* copy; int mask; };

    // ---- look data -----------------------------------------------------------------------
    const char*  Base(int i);                            // ext ARMOR_RIG_BASES[i] (kRigN rows)
    const char*  FactionLook(int pool, int idx);         // ext FACTION_LOOKS[pool][idx]
    const char*  FactionWinter(int pool, int idx);       // ext FACTION_LOOKS_WINTER[pool][idx]
    const BodyPair* BodyAt(int idx, int look_i, int k);  // ext ArmorBodyAt (winter override applied)

    // ---- decision / twins -----------------------------------------------------------------
    bool On();                                           // ext ArmorRigOn (decides once, then cached)
    // ext cz_rec(): the typed look2 record behind a name. nullptr when the
    // resolver prologue moved or the record is not loaded. Callers must still
    // bound-check every array they read from it.
    uint8_t* LookRecord(const char* name);
    int  LookExists(const char* name);                   // ext DcLookExists: 1 yes, 0 no, -1 cannot tell
    int  TwinIdx(uint64_t look);                         // ext ArmorRigTwinIdx (-1 none)
    int  TwinName(const char* look, char* out);          // ext ArmorRigTwinName (out cap 0x28)
    int  SwapField(char* fld, char saved[0x28], const char* who, uint32_t slot);  // ext ArmorRigSwapField
    // ext PistRole: 0 own thigh holster, 1 coat / back holster, 2 added holster.
    int  PistolRole(int look) noexcept;
    // ext PistLookRow: the look's row - the armoured twin first, then the base
    // look or a winter look's pool row. -1 unknown.
    int  PistolRow(uint64_t look) noexcept;
    // The second sidearm's holster attach point / look part for a row
    // (second_holster.h; 0 = none).
    uint64_t SecondHolsterPoint(int look);
    uint64_t SecondHolsterPart(int look);
    // Their generated names (nullptr when the row has none).
    const char* SecondHolsterPointName(int look);
    const char* SecondHolsterPartName(int look);
    // Is this weapon one of the sidearms (a pistol holster point exists)?
    bool PistolIsSidearm(StringId64 weaponSid);
    // Register a body's attach table + look (ext PistNote's registration half).
    // The table-patch / resolver half is still unported.
    void PistolNote(int idx, StringId64 who, int look);
    // The look registered for an attach table (-1 unknown).
    int  PistolLookOf(const void* attachTable);
    // The registered table / look / second-sidearm flag of one body
    // (-1 / null / false unknown).
    const void* PistolAttachOf(int idx);
    int  PistolLookAt(int idx);
    bool PistolSecond(int idx);

    // Does this body own a second sidearm? Walks the live inventory of our
    // body or of the puppet in slot idx (the ext read its received stow list).
    int  PistolHasSecond(int idx);
    int  WinterWlfK(uint64_t look);                      // ext ArmorWinterWlfK
    int  WinterTwinRow(uint64_t look);                   // ext ArmorWinterTwinRow
    bool FactionLooksOn();                               // ext !FactionLooksOff (t2r-faction-looks.txt)

    // ---- per-body apply -------------------------------------------------------------------
    bool Failed(int idx, uint64_t key);                  // ext ArmorRigFailed
    // want = piece mask: bit 0 helmet, bit 1 vest. key = a per-character identity (a re-key clears
    // the cached probe / shown state). look_i = the twin row (TwinIdx), -1 = no row.
    void Apply(int idx, uint64_t chr, uint64_t key, int want, int look_i);   // ext ArmorRigApply
    // The pushed / original pair of every body part of look_i (ext ArmorRigBody); `ok` = the cached
    // per-pair presence probe (kBodyN entries).
    void BodyApply(int idx, uint64_t chr, int look_i, int want, const int* ok);

    // ---- rigid-attach fallback (ext ArmorWear / ArmorStrip / ArmorRigidMask) --------------
    // Used when the body has no armoured twin (rig off / look not found): the two rigid
    // meshes attached to the head / chest. mask = bit 0 helmet, bit 1 vest. Returns 1
    // when the pair was (re)made.
    int  RigidMask(int idx, StringId64 chr, bool hero, int mask);
    void RigidReset();

    // ---- own-side state (feature_backpack_prop reads these) --------------------------------
    int  OwnLook();                                      // ext g_rig_own_look
    int  OwnWant();                                      // ext g_rigOwnWant
    bool OwnProbed();                                    // ext g_rig[kUs].probed
    int  OwnFail();                                      // ext g_rig[kUs].fail
    bool OwnBodyOk(int k);                               // ext g_rig[kUs].body_ok[k]
    const int* OwnBodyOkArr();

    // ---- coat props (ext ARMOR_COAT / coat_set_disp / coat_find / coat_mesh_state) --------
    // The torso IS a separate coat process; when it disappears the body meshes above never
    // saw it. The pushed armour copy of the coat is named from the original.
    struct CoatProp { uint8_t* proc = nullptr; uint8_t* dc = nullptr; uint32_t id = 0; uint64_t sid = 0; };
    const char* CoatName(int look_i);                     // ARMOR_COAT[look_i], nullptr = none
    bool CoatCopyName(const char* orig, char* out, size_t cap);
    int  CoatSetDisp(uintptr_t chr);                      // prop-set field displacement, -1 unknown
    int  CoatFind(uintptr_t chr, int disp, const char* name, CoatProp* out);  // 1 live, -1 listed/no process, 0 none
    int  CoatMeshState(const uint8_t* dc, uint64_t sid, int* nvis);          // instances, *nvis visible
    // ext CoatMeshSet: show / hide every mesh of one coat prop (by sid, else
    // every instance of its draw control).
    void CoatMeshSet(const CoatProp& p, bool visible);
    // visdiag vd_coat: visible meshes of both coat props and the nearest coat-prop distance
    // from the body (-1 = not applicable / unknown).
    void CoatDiag(uint64_t handle, uintptr_t proc, const float body[3], int* vis, float* dist);

    // ---- producers from the ext's other owners ---------------------------------------------
    void SetPupBagOff(int idx, bool off);                // ext g_bpPupOff (backpack.c puppet bag-off)
    bool PupBagOff(int idx);
    void SetHoodUp(int idx, bool up);                    // ext g_hoodUp (mpsnow.c winter hood tick)
    bool HoodUp(int idx);

    void Reset();
}
