// SlotTable: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/SlotTable.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// A fixed-capacity table of (dword value, 16-bit tag) pairs in two parallel heap arrays, with
// a used count. R5 base class: vtable 0x005f9a10, constructor 0x005a7ab0, destructor body
// 0x005a7b40, scalar deleting destructor 0x005a7b20 (slot 11). Derived classes keep the layout
// and replace only the destructor: VoiceSlotTable (vtable 0x005f9c4c, VoiceSlotTable.h) and the
// sound-system member object with vtable 0x005fa094 (ctor 0x005b4480, specs/layouts/oc_005b4480.json).
// 0x005fa094 adds no field (session 18): its only creator 0x005b4200 (the constructor of Class_005fa05c) allocates it
// with `push 0x10; call 0x00446a40` before `call 0x005b4480`; its slot 11 0x005b44a0 (accepted) is the deleting
// destructor, and 0x005b44c0 (excluded) the destructor thunk. tools/laptop_vtable_coverage.py counts it under this
// header (NEED_NONE).
// Evidence: tools/laptop_class_scan.py HandleTable --vtable 0x005f9a10 (build/types/classes/).
// Status words (evidence rule of 2026-12-09, re-derived by tools/laptop_class_status.py):
//   confirmed   = used (r/w/a) with this width by accepted methods whose `this` is this class
//                 (a vtable slot or the constructor/destructor named below)
//   probable    = used, but only through a base the worker named, with no method tie
//   declared    = declared at this offset by a per-file struct, never used (not a use)
//   partial     = used only with another width
//   provisional = inferred (not seen in accepted code)
// The other class headers use the same words.
//
// Size 0x10: the two derived-class allocations `push 0x10; call 0x00446a40` before the
// VoiceSlotTable constructor in 0x005ab8d0 and 0x005b2740, and oc_005b4480's 16-byte member.
//
// VTABLE: GP4 0x005f9a10 (12 slots; slot = function, ledger state (frozen laptop ledger,
// 2026-12-08; goes stale as the desktop accepts functions), role from
// the accepted source's own description)
//   0  +0x00 0x005a7d60 accepted  ClearByTag(key): zero every slot whose tag == key; 0 or 0x3ea
//   1  +0x04 0x005a7d20 accepted  ClearAt(index): zero slot index, --count; 3 when out of range
//   2  +0x08 0x005a7c10 accepted  GetAt(index, &value, &tag); 3 when index > capacity
//   3  +0x0c 0x005a7dc0 deferred  (needs slots +8/+0x20 as real methods; see the ledger)
//   4  +0x10 0x005a7bc0 accepted  SetAt(index, value, tag), then recount (0x005a7cf0); 3 when out of range
//   5  +0x14 0x005a7b60 accepted  Add(value, tag): first free slot (value == 0)
//   6  +0x18 0x005a7ea0 todo
//   7  +0x1c 0x005a7c60 accepted  Pack(): move nonzero slots down, recount
//   8  +0x20 0x005a7e50 accepted  FindTag(id, &index); 0 or 0x3ea
//   9  +0x24 0x005a7e20 accepted  TagAt(index, &tag); 3 when index > capacity
//   10 +0x28 0x005a7f40 accepted  Clear(): zero both arrays, count = 0
//   11 +0x2c 0x005a7b20 accepted  scalar deleting destructor (body 0x005a7b40; frees +8 and +0xc
//                                 with 0x00446a60, then the object when bit 0 is set)
// The method names are descriptive proposals (docs/names/), not ledger names.
#ifndef GP4_TYPES_SLOTTABLE_H
#define GP4_TYPES_SLOTTABLE_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
// SIZE 0x10
struct SlotTable {
    const uint32_t* vtable;  // 0x000 confirmed: 0x005a7ab0 (w), 0x005a7b40 (w) | stored by the constructor 0x005a7ab0 (0x005f9a10)
    uint16_t count;          // 0x004 confirmed: 0x005a7ab0 (w), 0x005a7b60 (rw), 0x005a7bc0 (w), 0x005a7c60 (rw) +2 | used slots; recounted by 0x005a7cf0, cleared by the ctor
    uint16_t capacity;       // 0x006 confirmed: 0x005a7ab0 (rw), 0x005a7b60 (r), 0x005a7bc0 (r), 0x005a7c10 (r) +6 | low word of the ctor argument
    uint32_t* values;        // 0x008 confirmed: 0x005a7ab0 (w), 0x005a7b40 (r), 0x005a7b60 (rw), 0x005a7bc0 (w) +5 | capacity*4 bytes from 0x00446a40; 0 = free slot
    uint16_t* tags;          // 0x00c confirmed: 0x005a7ab0 (w), 0x005a7b40 (r), 0x005a7b60 (w), 0x005a7bc0 (w) +7 | capacity*2 bytes from 0x00446a40
};
#pragma pack(pop)

static_assert(offsetof(SlotTable, vtable) == 0x0, "SlotTable::vtable");
static_assert(offsetof(SlotTable, count) == 0x4, "SlotTable::count");
static_assert(offsetof(SlotTable, capacity) == 0x6, "SlotTable::capacity");
static_assert(offsetof(SlotTable, values) == 0x8, "SlotTable::values");
static_assert(offsetof(SlotTable, tags) == 0xc, "SlotTable::tags");
static_assert(sizeof(SlotTable) == 0x10, "sizeof SlotTable");

#endif  // GP4_TYPES_SLOTTABLE_H
