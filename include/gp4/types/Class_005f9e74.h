// Class_005f9e74: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f9e74.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ 302117a (tools/laptop_freshness.py).
// Extents, callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop
// session 36).
// The codec for the HIAS/"samb" sample-bank file: GPAudio's slot-1 method 0x004d77e0 (vtable 0x005f0f4c)
// builds one on its stack, streams a whole file through the GP4 file layer (0x004d4690 open /
// 0x004d4720 seek / 0x004d4770 tell / 0x004d4790 read / 0x004d4710 close) into a heap buffer, then
// calls the non-virtual load 0x005b0f10(buffer, size, GPAudio.object_238). On success it pulls the
// bank out through the getter 0x005b17a0 (returns +0x4) and hands it to object_238's vtbl+0x20.
//   constructor          0x005b0ed0 accepted: stamps vptr 0x005f9e74, clears +0x4, returns this
//   destructor body      0x005b0f00 accepted: stores the vtable only (the caller has already taken
//                        +0x4 through 0x005b17a0, or the load failed and cleaned up itself)
//   deleting destructor  0x005b0ee0 accepted (slot 0): runs 0x005b0f00, then operator delete 0x00446a60
//                        on bit 0
//   load                 0x005b0f10 todo (non-virtual): big-endian chunked format (0x005b14a0 reads a
//                        BE u16). Requires the "HIAS" magic, the "samb" chunk and its "head" section,
//                        version >= 0xa, count > 0; creates the SampleBank into +0x4 (0x005b1a10), then
//                        per entry reads a "samh" header (name string, voice parameters) or a "gsmh"
//                        section (copies an existing voice), a "samd" data block, and news a 0xb0
//                        Class_005f9c08 voice (0x005aa160) per entry. On re-entry it empties the old
//                        bank (0x005b1cb0) and deleting-destructs it
//   save                 0x005b1540 todo (slot 1): sizes the buffer from the entries, writes "HIAS" /
//                        "samb" / "head" (version, 0x100 count, 0x20 header size and the fixed
//                        0x20-byte title "Sample Bank" 0x009ed56c) then one "samh"+"samd" pair per
//                        entry whose +0x7d flag is clear
// Name: none of its own. The file format names itself "Sample Bank" (the fixed title above), which names
// the bank container (SampleBank.h); this object only serialises it, so it keeps the address name (low).
// Evidence: tools/laptop_class_scan.py Class_005f9e74 --vtable 0x005f9e74 (build/types/classes/).
//
// Size 0x8: the only construction site (stack local in 0x004d77e0) and the methods touch +0x0..+0x4
// only; nothing larger is evidenced.
//
// VTABLE: GP4 0x005f9e74 (2 slots). Slot, function, ledger state (frozen laptop ledger, 2026-12-08; goes
// stale as the desktop accepts functions):
//     0 +0x00 0x005b0ee0 accepted scalar deleting destructor (see above)
//     1 +0x04 0x005b1540 todo      the save method (see above)
// SIZE 0x8
#ifndef GP4_TYPES_CLASS_005F9E74_H
#define GP4_TYPES_CLASS_005F9E74_H

#include <stddef.h>
#include <stdint.h>

#include "SampleBank.h"

#pragma pack(push, 1)
struct Class_005f9e74 {
    const void* vtable;     // 0x000 confirmed: 0x005b0ed0 (w), 0x005b0f00 (w) | vtable 0x005f9e74
    SampleBank* bank_004;   // 0x004 confirmed: 0x005b0ed0 (w=0), 0x005b17a0 (r) | owned by the caller once
                            // load returns it; re-load empties and deleting-destructs the old one
};
#pragma pack(pop)

static_assert(offsetof(Class_005f9e74, vtable) == 0x0, "Class_005f9e74::vtable");
static_assert(offsetof(Class_005f9e74, bank_004) == 0x4, "Class_005f9e74::bank_004");
static_assert(sizeof(Class_005f9e74) == 0x8, "sizeof Class_005f9e74");

#endif  // GP4_TYPES_CLASS_005F9E74_H
