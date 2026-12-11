// Class_005fa05c: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa05c.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 18).
// Owner of an audio driver, a forwarding wrapper and a slot table.
//   constructor          0x005b4200 todo: stores the vtable, clears +0x4, allocates a 0x10-byte SlotTable-derived
//                        object (vtable 0x005fa094, constructor 0x005b4480 with the capacity argument) into +0xc,
//                        clears +0x8; ret 4
//   deleting destructor  0x005b4270 accepted (slot 0): runs 0x005b4290, then operator delete 0x00446a60 when bit 0 of
//                        the argument is set
//   destructor body      0x005b4290 accepted: stores the vtable, deletes +0xc through its slot +0x2c with flag 1 and
//                        clears it
// One derived class, vtable 0x005f9e7c, adds no field (size 0x10, the same as the base), so this header covers it
// too (tools/laptop_vtable_coverage.py NEED_NONE). Its constructor 0x005b18c0 (todo) runs 0x005b4200, stores
// 0x005f9e7c, then `new(0x290)` a CAAudioDriverDX8EAX (constructor 0x005ac7a0) into +0x4 and `new(0xc)` a
// Class_005fa068 into +0x8, and stores that wrapper at the driver's +0xc (`link_00c`). Its deleting destructor is
// 0x005b1970 (accepted, slot 0) and its destructor body 0x005b1990 (todo). Slots 1 and 2 are shared.
// Name: none. No string names either class (AGENTS.md rule 8); the name is the vtable address. The derived object is
// created by 0x004d8840 (todo; HeapAlloc(0x10)), a method of the 0x274-byte object of family 0x005f0f4c.
// Evidence: tools/laptop_class_scan.py V0x005fa05c --vtable 0x005fa05c and V0x005f9e7c --vtable 0x005f9e7c
// (build/types/classes/).
//
// Size 0x10: the base constructor's farthest store is +0xc; the derived class is allocated with
// `push 0x10; push 0; call [GetProcessHeap]; push eax; call [HeapAlloc]` at 0x004d885e before `call 0x005b18c0`.
//
// VTABLE: GP4 0x005fa05c (3 slots). 0 0x005b4270 (accepted, deleting destructor; 0x005b1970 in 0x005f9e7c);
//   1 0x005b42b0 (accepted: slot +0x7c of +0x4, 4 when it is null); 2 0x005b42d0 (accepted: slot +0x74 of +0x4).
// SIZE 0x10
#ifndef GP4_TYPES_CLASS_005FA05C_H
#define GP4_TYPES_CLASS_005FA05C_H

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Class_005fa05c {
    const void* vtable;  // 0x000 confirmed: 0x005b4290 (w) | vtable 0x005fa05c (0x005f9e7c in the derived class)
    void* driver;        // 0x004 confirmed: 0x005b42b0 (r), 0x005b42d0 (r) | the CAAudioDriverDX8EAX the derived constructor creates (0x290 bytes); slots 1 and 2 call its slots +0x7c / +0x74
    void* field_008;     // 0x008 provisional: cleared by 0x005b4200; the derived constructor 0x005b18c0 stores the Class_005fa068 wrapper here (todo, disassembly)
    void* table;         // 0x00c confirmed: 0x005b4290 (rw) | the 0x10-byte SlotTable-derived object (vtable 0x005fa094, SlotTable.h) created by 0x005b4200; deleted by 0x005b4290
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa05c, vtable) == 0x0, "Class_005fa05c::vtable");
static_assert(offsetof(Class_005fa05c, driver) == 0x4, "Class_005fa05c::driver");
static_assert(offsetof(Class_005fa05c, field_008) == 0x8, "Class_005fa05c::field_008");
static_assert(offsetof(Class_005fa05c, table) == 0xc, "Class_005fa05c::table");
static_assert(sizeof(Class_005fa05c) == 0x10, "sizeof Class_005fa05c");

#endif  // GP4_TYPES_CLASS_005FA05C_H
