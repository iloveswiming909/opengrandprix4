// Class_005fa850: proposed shared type (laptop draft, not yet compiled; see docs/types/README.md).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by tools/laptop_gen_class31.py.
// One of the eleven classes derived from the 31-slot base Class_005fa6b0 (laptop sessions 10 and 12).
//   constructor          0x005d40b0 todo: runs the base constructor 0x005ce0c0, then the member constructors,
//                        and stores the vtable 0x005fa850
//   destructor           0x005d4150 accepted: stores the vtable, then runs the base destructor body 0x005ce1a0
// Name: none. No string names this class; the name is the vtable address (AGENTS.md rule 8).
// Evidence: tools/laptop_class_scan.py V0x005fa850 --vtable 0x005fa850 (build/types/classes/).
//
// Size 0x2c4: `push 0x2c4; call 0x00446a40` before `call 0x005d40b0` in the factory 0x005c0540.
//
// VTABLE: GP4 0x005fa850 (31 slots). Overrides of the base's slots:
//   0 0x005d4130 (accepted); 1 0x005d4360 (accepted); 2 0x005d4240 (todo); 3 0x005d43a0 (accepted);
//   5 0x005d42c0 (accepted-runtime); 6 0x005d42f0 (todo); 7 0x005d42b0 (accepted); 8 0x005d4200 (todo);
//   12 0x005d43e0 (excluded); 17 0x005d41b0 (todo)
#ifndef GP4_TYPES_PROPOSED_CLASS_005FA850_H
#define GP4_TYPES_PROPOSED_CLASS_005FA850_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa6b0.h"
#include "Class_005fa6b0_members.h"

#pragma pack(push, 1)
// SIZE 0x2c4
struct Class_005fa850 : Class_005fa6b0 {
    Member_005d9fe0 member_0e0;         // 0x0e0 confirmed: 0x005d40b0 (a), 0x005d4150 (a), 0x005d4360 (a), 0x005d43a0 (a) | embedded member, constructor 0x005d9fe0 (accepted) called with ecx = this + 0xe0
    uint8_t pad_231[0x8b];
    void* field_2bc;                    // 0x2bc confirmed: 0x005d40b0 (w), 0x005d42c0 (r) | pointer; the accepted code types it as uint8_t*
    uint8_t pad_2c0[0x4];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa850, member_0e0) == 0xe0, "Class_005fa850::member_0e0");
static_assert(offsetof(Class_005fa850, field_2bc) == 0x2bc, "Class_005fa850::field_2bc");
static_assert(sizeof(Class_005fa850) == 0x2c4, "sizeof Class_005fa850");

#endif  // GP4_TYPES_PROPOSED_CLASS_005FA850_H
