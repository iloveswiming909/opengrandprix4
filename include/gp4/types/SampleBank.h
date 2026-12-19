// SampleBank: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/SampleBank.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ 302117a (tools/laptop_freshness.py).
// Extents, callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop
// session 36).
// The class behind vtable 0x005f9e88: the in-memory sample bank the HIAS/"samb" file codec
// (Class_005f9e74.h) fills and drains. It owns two SlotTables (SlotTable.h) of the same capacity and a
// count; the +0x8 table maps an index to a voice (Class_005f9c08.h). Entries are voice objects of 0xb0
// bytes built by 0x005aa160 in the codec's load (0x005b0f10).
//   constructor          0x005b1a10 accepted: stamps vptr 0x005f9e88, builds two 0x10-byte SlotTables
//                        (0x005a7ab0, each with capacity `count`; null when its HeapAlloc fails) at +0x8
//                        and +0xc, stores count at +0x4
//   destructor body      0x005b1ad0 deferred: stamps the vtable, then for every entry of the +0x8 table
//                        runs 0x005aa600 / 0x005aaf70 on the voice, deleting-destructs it (vtbl slot 0),
//                        and finally deleting-destructs both tables (vtbl slot +0x2c)
//   deleting destructor  0x005b1ab0 accepted (slot 0): runs 0x005b1ad0, then operator delete 0x00446a60 on
//                        bit 0
// Helpers (non-virtual, ecx = this): 0x005b1b70 accepted looks entry `index` up through the +0x8 table's
// vtbl+0x8 method; 0x005b1b90 accepted inserts; 0x005b1cb0 accepted frees each entry's +0xa8 block when
// the entry's +0x7d flag is zero.
// Name: medium. The file the codec writes carries the fixed 0x20-byte title "Sample Bank" (0x009ed56c,
// written by the save method 0x005b1540); this object is what that file loads into. "samb"/"samh"/"samd"
// are the file's own chunk fourccs.
// Evidence: tools/laptop_class_scan.py Class_005f9e88 --vtable 0x005f9e88 (build/types/classes/).
//
// Size 0x10: `push 0x10; call 0x00446a40` before `call 0x005b1a10` in the codec's load 0x005b0f10.
//
// VTABLE: GP4 0x005f9e88 (1 slot). Slot, function, ledger state (frozen laptop ledger, 2026-12-08; goes
// stale as the desktop accepts functions):
//     0 +0x00 0x005b1ab0 accepted scalar deleting destructor (see above)
// SIZE 0x10
#ifndef GP4_TYPES_SAMPLEBANK_H
#define GP4_TYPES_SAMPLEBANK_H

#include <stddef.h>
#include <stdint.h>

#include "SlotTable.h"

#pragma pack(push, 1)
struct SampleBank {
    const void* vtable;     // 0x000 confirmed: 0x005b1a10 (w), 0x005b1ad0 (w) | vtable 0x005f9e88
    uint16_t count_004;     // 0x004 confirmed: 0x005b1a10 (w), 0x005b1cb0 (r) | capacity = the file's
                            // voice count (ctor argument)
    uint8_t pad_006[0x2];
    SlotTable* index_008;   // 0x008 confirmed: 0x005b1a10 (w), 0x005b1b70 (r), 0x005b1ad0 (r) |
                            // index -> voice (Class_005f9c08); capacity count_004
    SlotTable* aux_00c;     // 0x00c confirmed: 0x005b1a10 (w), 0x005b1ad0 (r) | a second SlotTable of the
                            // same capacity; the accepted methods never read it (the samh name string
                            // is the likely key)
};
#pragma pack(pop)

static_assert(offsetof(SampleBank, vtable) == 0x0, "SampleBank::vtable");
static_assert(offsetof(SampleBank, count_004) == 0x4, "SampleBank::count_004");
static_assert(offsetof(SampleBank, index_008) == 0x8, "SampleBank::index_008");
static_assert(offsetof(SampleBank, aux_00c) == 0xc, "SampleBank::aux_00c");
static_assert(sizeof(SampleBank) == 0x10, "sizeof SampleBank");

#endif  // GP4_TYPES_SAMPLEBANK_H
