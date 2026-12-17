// Class_005fa7d4: shared type, adopted 2026-12-17 by the desktop (production-5, laptop session 26 re-adoption) by the desktop (phase 3) from the laptop's proposal include/gp4/types/proposed/Class_005fa7d4.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d27f0 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa7d4
//   destructor           0x005d2980 todo: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa7d4 --vtable 0x005fa7d4 (build/types/classes/).
//
// Size 0x81c: `push 0x81c; call 0x00446a40` before `call 0x005d27f0` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa7d4 (31 slots). Overrides of the base's slots:
//   0 0x005d2960 (accepted); 1 0x005d3010 (todo); 2 0x005d3130 (todo); 3 0x005d3210 (todo);
//   5 0x005d3310 (todo); 6 0x005d3420 (todo); 7 0x005d3ce0 (todo); 8 0x005d3da0 (todo); 9 0x005d3e10 (todo);
//   10 0x005d3f10 (todo); 12 0x005d3fc0 (accepted); 14 0x005d32f0 (todo); 17 0x005d2a10 (todo);
//   18 0x005d3b50 (todo); 19 0x005d35c0 (todo); 21 0x005d39d0 (todo); 23 0x005d35a0 (accepted);
//   24 0x005d3ac0 (todo); 25 0x005d2ac0 (todo)
#ifndef GP4_TYPES_CLASS_005FA7D4_H
#define GP4_TYPES_CLASS_005FA7D4_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"
#include "Class_005fa138.h"

#pragma pack(push, 1)
// SIZE 0x81c
struct Class_005fa7d4 : Class_005fa6b0 {
    uint8_t pad_0e0[0x4];
    Member_005cd290 member_0e4;         // 0x0e4 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0xe4
    Member_005cd290 member_124;         // 0x124 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x124
    Member_005cd290 member_164;         // 0x164 provisional: no accepted use or declaration | embedded member, constructor 0x005cd290 (accepted) called with ecx = this + 0x164
    uint8_t pad_1a4[0x4];
    Class_005fa138 member_1a8;          // 0x1a8 provisional: no accepted use or declaration | embedded Class_005fa138 (constructor 0x005bd350 called with ecx = this + 0x1a8)
    uint8_t pad_788[0x3c];
    uint32_t field_7c4;                 // 0x7c4 confirmed: 0x005d2ac0 (r), 0x005d35a0 (r)
    uint8_t pad_7c8[0x54];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa7d4, member_0e4) == 0xe4, "Class_005fa7d4::member_0e4");
static_assert(offsetof(Class_005fa7d4, member_124) == 0x124, "Class_005fa7d4::member_124");
static_assert(offsetof(Class_005fa7d4, member_164) == 0x164, "Class_005fa7d4::member_164");
static_assert(offsetof(Class_005fa7d4, member_1a8) == 0x1a8, "Class_005fa7d4::member_1a8");
static_assert(offsetof(Class_005fa7d4, field_7c4) == 0x7c4, "Class_005fa7d4::field_7c4");
static_assert(sizeof(Class_005fa7d4) == 0x81c, "sizeof Class_005fa7d4");

#endif  // GP4_TYPES_CLASS_005FA7D4_H
