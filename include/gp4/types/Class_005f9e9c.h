// Class_005f9e9c: shared type, adopted 2026-12-17 by the desktop (production-5, laptop session 26 re-adoption) by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005f9e9c.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 19).
// A sound-engine object that owns a target at +0x1c (an object with a counted table: word at its +0x4, entries
// read through its vtable +0x8; played through its vtable +0x10; released through its vtable +0x2c).
// Base chain (both roots are 1-slot tables, outside the family rule; named here only):
//   0x005ac6b0 (accepted)  root, vtable 0x005f9c48 (1 slot): stores the vtable, the low word of `id` at +0x4 and
//                          `value` at +0x8; destructor body 0x005ac6f0 (accepted) restores the vtable
//   0x005ab660 (accepted)  vtable 0x005f9c18 (1 slot), with a secondary base at +0xc (vtable 0x005f9c1c over the
//                          2-slot utility 0x005f9a04, constructor 0x005a7360, destructor 0x005a7390); clears +0x10;
//                          destructor body 0x005ab6f0 (accepted). Class 0x005f9c08 (0xb0, deferred, cluster #2)
//                          derives from it too.
// This class:
//   constructor          0x005b2210 accepted: runs 0x005ab660 (id, value), stores 0x005f9e9c (+0x0) and 0x005f9e94
//                        (+0xc), the low word of the first argument (+0x18) and `source` (+0x20); +0x24 gets
//                        source->+0x8, or 0 for a null source
//   deleting destructor  0x005b2260 accepted (slot 0): runs 0x005b2280, then operator delete 0x00446a60 on bit 0
//   destructor body      0x005b2280 accepted: stores 0x005f9e9c / 0x005f9e94, then tail-jumps to 0x005ab6f0
// One derived class, vtable 0x005f9c2c (secondary 0x005f9c24), adds no field (size 0x28, the same as this class),
// so this header covers it too (tools/laptop_vtable_coverage.py NEED_NONE). Its constructor 0x005ab7b0 (accepted)
// runs 0x005b2210, stores 0x005f9c2c / 0x005f9c24 and clears +0x14 and +0x1c; its deleting destructor is 0x005ab7f0
// (accepted, slot 0) and its destructor body 0x005ab810 (todo). Slot 5 is shared.
// Name: none. No string names either class (AGENTS.md rule 8); the name is the vtable address.
// Evidence: tools/laptop_class_scan.py V0x005f9e9c --vtable 0x005f9e9c and V0x005f9c2c --vtable 0x005f9c2c
// (build/types/classes/).
//
// Size 0x28: this constructor's farthest store is +0x24..+0x27, and the derived class is allocated with 0x28 bytes
// (GetProcessHeap/HeapAlloc before `call 0x005ab7b0`, tools/laptop_vtable_coverage.py).
//
// VTABLE: GP4 0x005f9e9c (7 slots). 0 0x005b2260 (accepted, deleting destructor; 0x005ab7f0 in 0x005f9c2c);
//   1 0x005b2b40 (accepted: releases +0x1c through its slot +0x2c with 1, clears it; 0x005ac520 excluded in
//   0x005f9c2c); 2 0x005b2320 (todo; 0x005abe20 todo); 3 0x005b2470 (accepted: for each entry of the +0x1c table,
//   passes the entry's dword to 0x005a77a0 on +0x24, then clears +0x1a; 0x005ac000 accepted, the same with 16-bit
//   counters); 4 0x005b24d0 (todo; 0x005ac050 todo); 5 0x005b22a0 (accepted, shared: slot +0x10 of +0x1c with
//   (0xffff, second, first)); 6 0x005b2740 (todo; 0x005ab8d0 todo).
// SIZE 0x28
#ifndef GP4_TYPES_CLASS_005F9E9C_H
#define GP4_TYPES_CLASS_005F9E9C_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005f9e9c {
    const void* vtable;     // 0x000 confirmed: 0x005ab7b0 (w), 0x005ab810 (w), 0x005b2210 (w), 0x005b2280 (w) | vtable 0x005f9e9c (0x005f9c2c in the derived class); root 0x005f9c48, then 0x005f9c18
    uint16_t id;            // 0x004 provisional: stored by the root constructor 0x005ac6b0 (accepted, class 0x005f9c48, not tied here) | low word of the constructor's `id`
    uint8_t pad_006[0x2];
    uint32_t value;         // 0x008 provisional: stored by the root constructor 0x005ac6b0 (accepted, class 0x005f9c48, not tied here)
    const void* vtable_00c; // 0x00c confirmed: 0x005ab7b0 (w), 0x005ab810 (w), 0x005b2210 (w), 0x005b2280 (w) | secondary base: 0x005f9e94 (0x005f9c24 in the derived class); the utility 0x005f9a04 before 0x005ab660 stores 0x005f9c1c
    uint32_t field_010;     // 0x010 provisional: cleared by 0x005ab660 (accepted, class 0x005f9c18, not tied here)
    uint32_t field_014;     // 0x014 confirmed: 0x005ab7b0 (w), 0x005ab810 (rw) | cleared by the derived constructor
    uint16_t field_018;     // 0x018 confirmed: 0x005b2210 (w) | low word of the constructor's first argument
    uint8_t flag_01a;       // 0x01a confirmed: 0x005ac000 (w), 0x005b2470 (w) | cleared after the entry loop of slot 3
    uint8_t field_01b;      // 0x01b declared: decl in 0x005ac000, 0x005b2470
    void* target;           // 0x01c confirmed: 0x005ab7b0 (w), 0x005ab810 (r), 0x005ac000 (r), 0x005b22a0 (r) +2 | the owned object: counted table (word at +0x4, entries through its slot +0x8), played through its slot +0x10, released through its slot +0x2c
    void* source;           // 0x020 confirmed: 0x005b2210 (w) | the constructor's last argument (may be null)
    void* object_024;       // 0x024 confirmed: 0x005ac000 (r), 0x005b2210 (w), 0x005b2470 (r) | source->+0x8, or 0; slot 3 passes each entry's dword to 0x005a77a0 on it
};
#pragma pack(pop)

static_assert(offsetof(Class_005f9e9c, vtable) == 0x0, "Class_005f9e9c::vtable");
static_assert(offsetof(Class_005f9e9c, id) == 0x4, "Class_005f9e9c::id");
static_assert(offsetof(Class_005f9e9c, value) == 0x8, "Class_005f9e9c::value");
static_assert(offsetof(Class_005f9e9c, vtable_00c) == 0xc, "Class_005f9e9c::vtable_00c");
static_assert(offsetof(Class_005f9e9c, field_010) == 0x10, "Class_005f9e9c::field_010");
static_assert(offsetof(Class_005f9e9c, field_014) == 0x14, "Class_005f9e9c::field_014");
static_assert(offsetof(Class_005f9e9c, field_018) == 0x18, "Class_005f9e9c::field_018");
static_assert(offsetof(Class_005f9e9c, flag_01a) == 0x1a, "Class_005f9e9c::flag_01a");
static_assert(offsetof(Class_005f9e9c, field_01b) == 0x1b, "Class_005f9e9c::field_01b");
static_assert(offsetof(Class_005f9e9c, target) == 0x1c, "Class_005f9e9c::target");
static_assert(offsetof(Class_005f9e9c, source) == 0x20, "Class_005f9e9c::source");
static_assert(offsetof(Class_005f9e9c, object_024) == 0x24, "Class_005f9e9c::object_024");
static_assert(sizeof(Class_005f9e9c) == 0x28, "sizeof Class_005f9e9c");

#endif  // GP4_TYPES_CLASS_005F9E9C_H
