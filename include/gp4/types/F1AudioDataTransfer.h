// F1AudioDataTransfer: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/F1AudioDataTransfer.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 18).
// Derived from Class_005f0d3c (vtable 0x005f0d78). It hands three blocks of itself to the F1AudioDataReceiver at
// +0x17d4 (Class_005f0cec.h, derived vtable 0x005f0d14) and forwards five more slots to it.
//   constructor          0x004cb7d0 accepted: runs the base constructor 0x004cad80, stores the vtable, stores its
//                        argument (the receiver) at +0x17d4; ret 4
//   deleting destructor  0x004cb7f0 accepted (slot 2): runs 0x004cb820, then HeapFree when bit 0 of the argument is
//                        set
//   destructor body      0x004cb820 accepted: stores the vtable, runs the base destructor body 0x004cadd0
// Name: F1AudioDataTransfer (medium, docs/names/classes.in.tsv; owner answer 2026-12-10 (8) A4 (b)): its only
// creator 0x00509f00 stores it in 0x00b1d3dc and prints "ERROR - F1 Audio Data Transfer Class not created\n"
// (0x0066d6a4) when the allocation or the constructor fails.
// Evidence: tools/laptop_class_scan.py V0x005f0d78 --vtable 0x005f0d78 (build/types/classes/).
//
// Size 0x17d8: `push 0x17d8; push 0; call esi (GetProcessHeap); push eax; call edi (HeapAlloc)` at 0x00509f49 in
// 0x00509f00, then `call 0x004cb7d0` with ecx = the result and the receiver global 0x00b1d3d8 as argument.
// The block boundaries come from the addresses the slots pass: +0xc (slot 3), +0x16c4 (slot 4), +0x17a4 (slot 5);
// the bytes between them are left as one block each, except the two record arrays that slots 12 and 13 fill.
//
// VTABLE: GP4 0x005f0d78 (14 slots). 0, 1, 12, 13 are the base's; 2 0x004cb7f0 (accepted, deleting destructor);
//   3 0x004cb830 (accepted: receiver slot 1 with this + 0xc); 4 0x004cb850 (accepted: receiver slot 2 with this +
//   0x16c4); 5 0x004cb870 (accepted: receiver slot 3 with this + 0x17a4); 6-11 0x004cb890, 0x004cb8a0, 0x004cb8b0,
//   0x004cb8c0, 0x004cb8d0, 0x004cb8e0 (accepted; 0x004cb890 accepted-runtime): receiver slots 4, 6, 7, 5, 8, 9
//   with no argument, each only when +0x17d4 is not null.
// SIZE 0x17d8
#ifndef GP4_TYPES_F1AUDIODATATRANSFER_H
#define GP4_TYPES_F1AUDIODATATRANSFER_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005f0d3c.h"

#pragma pack(push, 1)
struct F1AudioDataTransfer : Class_005f0d3c {
    uint8_t block_00c[0x156c];      // 0x00c confirmed: 0x004cb830 (a) | first block: slot 3 (0x004cb830) passes this + 0xc to receiver slot 1, which keeps it at receiver +0x8; the block runs to +0x16c4 and includes records_1578
    uint8_t records_1578[0x140];    // 0x1578 provisional: 16 records of 0x14 bytes; base slot 13 (0x004cb050, todo) clears byte +2 of each and fills bytes +0..+3, dwords +4/+8/+0xc and byte +0x10 from the items of +0x8
    uint8_t pad_16b8[0xc];
    uint8_t records_16c4[0xe0];     // 0x16c4 provisional: 8 records of 0x1c bytes; slot 4 (0x004cb850, accepted) passes this + 0x16c4 to receiver slot 2; base slot 12 (0x004caf30, todo) clears word +0 of each, then copies words +0/+2 and six dwords +4..+0x1b from the list nodes behind +0x4
    uint8_t block_17a4[0x30];       // 0x17a4 provisional: slot 5 (0x004cb870, accepted) passes this + 0x17a4 to receiver slot 3
    void* receiver;                 // 0x17d4 confirmed: 0x004cb7d0 (w), 0x004cb830 (r), 0x004cb850 (r), 0x004cb870 (r) +6 | the F1AudioDataReceiver (vtable 0x005f0d14) given to the constructor; every slot 3-11 tests it and calls through its vtable
};
#pragma pack(pop)

static_assert(offsetof(F1AudioDataTransfer, block_00c) == 0xc, "F1AudioDataTransfer::block_00c");
static_assert(offsetof(F1AudioDataTransfer, records_1578) == 0x1578, "F1AudioDataTransfer::records_1578");
static_assert(offsetof(F1AudioDataTransfer, records_16c4) == 0x16c4, "F1AudioDataTransfer::records_16c4");
static_assert(offsetof(F1AudioDataTransfer, block_17a4) == 0x17a4, "F1AudioDataTransfer::block_17a4");
static_assert(offsetof(F1AudioDataTransfer, receiver) == 0x17d4, "F1AudioDataTransfer::receiver");
static_assert(sizeof(F1AudioDataTransfer) == 0x17d8, "sizeof F1AudioDataTransfer");

#endif  // GP4_TYPES_F1AUDIODATATRANSFER_H
