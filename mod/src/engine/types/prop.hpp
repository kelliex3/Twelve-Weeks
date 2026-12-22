#pragma once

#include "engine/types/process.hpp"
#include "sid/sid.hpp"

#include <cstddef>
#include <cstdint>

// Binary views of a character's prop-set table (the coat props of the armour
// rig hang off it). Modelled prefixes only: sizeof is what the mod reads, not
// the engine's real object size. Validate every pointer before dereferencing.
namespace engine::types {

    // The look2 record prefix the prop names live in.
    struct PropRecord : EngineObject {
        StringId64   sid;          // +0x00  the record's own look SID (DC lookup key)
        const char*  lookName;     // +0x08  the look name (ext DcLookExists checks it)
        std::uint8_t reserved10[0x10];
        const char*  name;         // +0x20  art-group / prop name
        std::uint8_t reserved28[8];
        const char*  skeleton;     // +0x30
    };
    static_assert(sizeof(PropRecord) == 0x38);
    static_assert(offsetof(PropRecord, sid) == 0x00);
    static_assert(offsetof(PropRecord, lookName) == 0x08);
    static_assert(offsetof(PropRecord, name) == 0x20);
    static_assert(offsetof(PropRecord, skeleton) == 0x30);

    // One prop-set entry (stride 0x28).
    struct PropEntry : EngineObject {
        std::uint8_t  reserved00[8];
        std::uint8_t* slot;        // +0x08  handle slot, +8 = the process
        std::uint32_t id;          // +0x10
        std::uint8_t  reserved14[0x20 - 0x14];
        std::uint8_t* record;      // +0x20
    };
    static_assert(sizeof(PropEntry) == 0x28);
    static_assert(offsetof(PropEntry, slot) == 0x08);
    static_assert(offsetof(PropEntry, id) == 0x10);
    static_assert(offsetof(PropEntry, record) == 0x20);

    // The prop-set object: a bounded entry array (ext t2r-ext.c: entries = set+0xa8,
    // count u32 set+0xa0, entries 0x28 bytes with slot+8 = the process).
    struct PropSet : EngineObject {
        std::uint8_t  reserved000[0xa0];
        std::uint32_t count;       // +0xa0
        std::uint32_t reserved0A4;
        std::uint8_t* entries;     // +0xa8
    };
    static_assert(offsetof(PropSet, count) == 0xa0);
    static_assert(offsetof(PropSet, entries) == 0xa8);

    // ---- the look2 record customize-compose edits ---------------------------
    // Modelled prefix only: the fields the mod reads / writes are named at their
    // engine offsets. +0xa0 / +0xb0 / +0xe0 are pointer arrays followed by their
    // u32 counts, matching the ext's offsets exactly.
    struct Look2Record : PropRecord {   // the same prefix PropRecord names: +0x20 / +0x30
        std::uint8_t   reserved38[0xa0 - sizeof(PropRecord)];
        std::uint64_t* items;         // +0xa0  part mesh handles
        std::uint32_t  itemCount;     // +0xa8
        std::uint32_t  reserved0AC;
        std::uint64_t* props;         // +0xb0  prop mesh handles
        std::uint32_t  propCount;     // +0xb8
        std::uint32_t  reserved0BC;
        std::uint8_t   reserved0C0[0xe0 - 0xc0];
        std::uint64_t* palette;       // +0xe0  palette entry handles
        std::uint32_t  paletteCount;  // +0xe8
    };
    static_assert(offsetof(Look2Record, items) == 0xa0);
    static_assert(offsetof(Look2Record, itemCount) == 0xa8);
    static_assert(offsetof(Look2Record, props) == 0xb0);
    static_assert(offsetof(Look2Record, propCount) == 0xb8);
    static_assert(offsetof(Look2Record, palette) == 0xe0);
    static_assert(offsetof(Look2Record, paletteCount) == 0xe8);

    // A look2 palette: entry handles followed by their count.
    struct Look2Palette : EngineObject {
        std::uint64_t* entries;      // +0x00
        std::uint32_t  count;        // +0x08
    };
    static_assert(offsetof(Look2Palette, entries) == 0x00);
    static_assert(offsetof(Look2Palette, count) == 0x08);

    // One palette entry: its look SID and the tint bytes copied between entries.
    struct Look2PaletteEntry : EngineObject {
        StringId64    sid;           // +0x00
        std::uint8_t  tint[0x10];     // +0x08
        std::uint8_t  reserved18[8];
    };
    static_assert(offsetof(Look2PaletteEntry, sid) == 0x00);
    static_assert(offsetof(Look2PaletteEntry, tint) == 0x08);

    // A look2 mesh handle: its name string and the hidden byte.
    struct Look2Mesh : EngineObject {
        std::uint8_t reserved00[0x10];
        const char*  name;           // +0x10
        std::uint8_t reserved18[0x48 - 0x18];
        std::uint8_t hidden;         // +0x48
    };
    static_assert(offsetof(Look2Mesh, name) == 0x10);
    static_assert(offsetof(Look2Mesh, hidden) == 0x48);

    // A {table pointer, process id} reference; the process lives at table+8.
    struct ProcessRef : EngineObject {
        std::uint8_t* table;       // +0x00
        std::uint32_t id;          // +0x08
    };
    static_assert(sizeof(ProcessRef) == 0x10);   // 0xc modelled + ABI padding to 8
    static_assert(offsetof(ProcessRef, id) == 0x08);

    // One attach point of a prop (stride 0x40).
    struct AttachEntry : EngineObject {
        float         local[8];    // +0x00  {position xyz + pad, quaternion xyzw}
        StringId64    sid;        // +0x20
        std::uint32_t tail[4];    // +0x28
        std::uint8_t  reserved38[8];
    };
    static_assert(sizeof(AttachEntry) == 0x40);
    static_assert(offsetof(AttachEntry, sid) == 0x20);

    // The attach system hanging off a prop: a bounded entry array (ext: the attach
    // table at proc+0x1f0, count +4, entries +8, 0x40-byte entries with the point
    // sid at +0x20).
    struct AttachSystem : EngineObject {
        std::uint32_t reserved0;
        std::uint32_t count;       // +0x04
        AttachEntry*  entries;     // +0x08
    };
    static_assert(offsetof(AttachSystem, count) == 0x04);
    static_assert(offsetof(AttachSystem, entries) == 0x08);

    // A held item process: the item's own id sits at +0x840 (ext pst_sid_of).
    // Its draw control is the Process prefix's (+0x1b0).
    struct ItemProcess : Process {      // Process inherited at +0
        std::uint8_t  reserved1B8[0x840 - sizeof(Process)];
        StringId64    sid;              // +0x840 the held item id
    };
    static_assert(offsetof(ItemProcess, sid) == 0x840);

    // A prop process prefix with its attach system appended.
    struct PropProcess : Process {      // Process inherited at +0
        std::uint8_t  reserved1B8[0x1f0 - sizeof(Process)];
        AttachSystem* attach;     // +0x1f0
    };
    static_assert(offsetof(PropProcess, attach) == 0x1f0);

} // namespace engine::types
