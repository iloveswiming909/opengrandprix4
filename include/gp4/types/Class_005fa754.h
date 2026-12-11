// Class_005fa754: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa754.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d2130 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa754
//   destructor           0x005d2240 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa754 --vtable 0x005fa754 (build/types/classes/).
//
// Size 0x3c4: `push 0x3c4; call 0x00446a40` before `call 0x005d2130` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa754 (31 slots). Overrides of the base's slots:
//   0 0x005d2220 (accepted); 1 0x005d2360 (accepted); 2 0x005d22a0 (todo); 3 0x005d2390 (accepted);
//   5 0x005d2520 (todo); 6 0x005d25b0 (todo); 12 0x005d2630 (todo); 17 0x005d2320 (todo)
#ifndef GP4_TYPES_CLASS_005FA754_H
#define GP4_TYPES_CLASS_005FA754_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x3c4
struct Class_005fa754 : Class_005fa6b0 {
    Member_005d92b0 member_0e0;         // 0x0e0 confirmed: 0x005d2240 (a) | embedded member, constructor 0x005d92b0 (todo) called with ecx = this + 0xe0
    uint8_t pad_19c[0x228];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa754, member_0e0) == 0xe0, "Class_005fa754::member_0e0");
static_assert(sizeof(Class_005fa754) == 0x3c4, "sizeof Class_005fa754");

#endif  // GP4_TYPES_CLASS_005FA754_H
