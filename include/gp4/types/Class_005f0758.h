// Class_005f0758: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0758.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 20).
// A time value shown as text: slot 0 stores a raw count at +0x2c and calls slot 3, which splits it into parts
// (+0x10 = value / 3,600,000; +0x0c = the rest / 60,000; +0x08 = the rest / 6,000; the derived class also keeps
// the last rest at +0x04); slot 2 formats the parts with the CRT sprintf 0x005db088.
//   constructor          0x0046bba0 accepted: stores the vtable, returns this
//   destructor body      0x0046bbb0 accepted: stores the vtable (also the derived class's destructor body: its
//                        owners' destructors call it on both embedded objects)
// No deleting destructor and no allocation: the objects are always embedded in a larger one.
// One derived class, vtable 0x005f0818, adds no field (size 0x30, the same as the base), so this header covers it
// too (tools/laptop_vtable_coverage.py NEED_NONE). Its three constructors are inlined in owners' constructors
// (0x004798b0, 0x0047f430, 0x004820d0, all todo): each runs 0x0046bba0, then stores 0x005f0818. It shares slots 0
// and 1; its slot 2 0x0046bd40 (accepted) prints "%01d:%02d.%03d" (0x006408a4) from +0x0c, +0x08 and +0x04, or
// "-:--.---" (0x006408b4) when +0x2c is 0 or above 600,000; its slot 3 0x0046bca0 (todo) is the split above
// with the rest kept at +0x04.
// Name: none. No string names either class (AGENTS.md rule 8); the name is the vtable address. The owner built by
// 0x004798b0 looks up "LCD" (0x006418bc); that is not a name for this class.
// Evidence: tools/laptop_class_scan.py V0x005f0758 --vtable 0x005f0758 and V0x005f0818 --vtable 0x005f0818
// (build/types/classes/).
//
// Size 0x30: 0x004798b0 builds a base object at owner +0x130 (`lea ecx, [esi+0x130]; call 0x0046bba0`) and a
// derived one at owner +0x160 (`lea edi, [esi+0x160]; ...; mov [edi], 0x5f0818`), 0x30 apart; the destructor of
// that owner, 0x0047a840, runs 0x0046bbb0 on +0x160 and +0x130. The farthest field is the dword at +0x2c.
//
// VTABLE: GP4 0x005f0758 (4 slots). 0 0x0046bbe0 (accepted, shared: stores the argument at +0x2c, then calls
//   slot 3); 1 0x0046bbc0 (accepted, shared: copies the ten dwords +0x04..+0x2b from the argument object, returns
//   this; +0x00 and +0x2c are not copied); 2 0x0046bc80 (accepted: "%02d:%02d" (0x00640898) from +0x0c and +0x08;
//   0x0046bd40 in 0x005f0818); 3 0x0046bbf0 (todo: the split, without +0x04; 0x0046bca0 todo in 0x005f0818).
// Units (owner answer 2026-12-10 (11.2)): the fields keep neutral names, with no time-unit interpretation. Note
// for whoever names them: the code divides the rest after +0x0c by 6,000 (not 1,000), while the derived class prints
// the parts as "m:ss.mmm" ("%01d:%02d.%03d"). Name the fields only when a caller shows the unit of +0x2c.
// SIZE 0x30
#ifndef GP4_TYPES_CLASS_005F0758_H
#define GP4_TYPES_CLASS_005F0758_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f0758 {
    const void* vtable;     // 0x000 confirmed: 0x0046bba0 (w), 0x0046bbe0 (r) | vtable 0x005f0758 (0x005f0818 in the derived class)
    union {
        struct {
            int32_t rest_004;       // 0x004 confirmed: 0x0046bd40 (r); also another width: 0x0046bbc0 (w) | what is left after the 6,000 division; written only by the derived slot 3 0x0046bca0 (todo); first dword of the slot-1 copy
            int32_t part_008;       // 0x008 confirmed: 0x0046bc80 (r), 0x0046bd40 (r) | (rest after +0x0c) / 6,000, written by slot 3
            int32_t part_00c;       // 0x00c confirmed: 0x0046bc80 (r), 0x0046bd40 (r) | (rest after +0x10) / 60,000, written by slot 3
            int32_t part_010;       // 0x010 provisional: written only by slot 3 (0x0046bbf0, 0x0046bca0, both todo) | value / 3,600,000, or 0 below that
            uint32_t words_014[6];  // 0x014 provisional: copied (with +0x04..+0x13) by slot 1 0x0046bbc0; no other use seen
        };
        uint32_t unk_004[10];  // dword-block view of rest_004..words_014 copied by slot 1 0x0046bbc0
    };
    uint32_t value;         // 0x02c confirmed: 0x0046bbe0 (w), 0x0046bd40 (r) | the raw count; slot 3 compares it unsigned (jb); the derived slot 2 treats 0 and values above 600,000 as no time
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0758, vtable) == 0x0, "Class_005f0758::vtable");
static_assert(offsetof(Class_005f0758, rest_004) == 0x4, "Class_005f0758::rest_004");
static_assert(offsetof(Class_005f0758, part_008) == 0x8, "Class_005f0758::part_008");
static_assert(offsetof(Class_005f0758, part_00c) == 0xc, "Class_005f0758::part_00c");
static_assert(offsetof(Class_005f0758, part_010) == 0x10, "Class_005f0758::part_010");
static_assert(offsetof(Class_005f0758, words_014) == 0x14, "Class_005f0758::words_014");
static_assert(offsetof(Class_005f0758, value) == 0x2c, "Class_005f0758::value");
static_assert(sizeof(Class_005f0758) == 0x30, "sizeof Class_005f0758");

#endif  // GP4_TYPES_CLASS_005F0758_H
