// Class_005fa62c: shared type, adopted 2026-12-11 by the desktop (production-1, laptop re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005fa62c.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt @ c4c3b27. Extents, callers, allocation
// sites and vtable slots: frozen ledger, 2026-12-08.
// One of the seven 29-slot vtables 0x005fa374 .. 0x005fa62c (laptop session 9). 0x005fa374 is the base:
// its constructor 0x005cad60 is called first by each of the six derived constructors, and every slot a
// derived table does not override holds the base's function. The six derived classes are built by the
// factory 0x005bcd20, which reads a type index (0..5, `jmp [eax*4 + 0x5bcee8]`) and allocates each through
// operator new 0x00446a40, then calls slot 13 (+0x34) on the new object.
// Name: none. No string names these classes; the name is the vtable address (AGENTS.md rule 8). Probable
// role (behaviour only): one typed value per class; the base's slots 18-28 return false
// (`xor al, al; ret 4`, 0x005cae40) and the derived classes override them.
//   constructor          0x005cbd10 accepted: runs the base constructor 0x005cad60, stores the vtable 0x005fa62c
//   destructor           0x005cbd30 excluded: stores the vtable, then runs the base destructor 0x005cad80
//   (no deleting-destructor slot: the six derived destructors are called only by 0x005bcc50 (todo), which
//   switches on the same type index 0..5 (`jmp [eax*4 + 0x5bcce4]`) and then frees through 0x00446a60)
// Evidence: tools/laptop_class_scan.py V0x005fa62c --vtable 0x005fa62c (build/types/classes/).
//
// Size 0x1c: `push 0x1c; call 0x00446a40` before `call 0x005cbd10` in the factory 0x005bcd20.
//
// VTABLE: GP4 0x005fa62c (29 slots). Overrides of the base's slots:
//   4 0x005cbd40 (accepted); 11 0x005cbda0 (accepted); 13 0x005cbe00 (accepted);
//   14 0x005cbe30 (accepted-runtime); 15 0x005cbd80 (accepted); 18 0x005cbe60 (accepted)
#ifndef GP4_TYPES_CLASS_005FA62C_H
#define GP4_TYPES_CLASS_005FA62C_H

#include <stddef.h>
#include <stdint.h>

#include "Class_005fa374.h"

#pragma pack(push, 1)
// SIZE 0x1c
struct Class_005fa62c : Class_005fa374 {
    uint8_t field_18;       // 0x018 confirmed: 0x005cbd40 (aw), 0x005cbd80 (r), 0x005cbda0 (r), 0x005cbe00 (a) +2 | printed as "TRUE"/"FALSE" (0x009ed678 / 0x009ed670) by slot 11 (0x005cbda0)
    uint8_t pad_19[3];
};
#pragma pack(pop)

static_assert(offsetof(Class_005fa62c, field_18) == 0x18, "Class_005fa62c::field_18");
static_assert(sizeof(Class_005fa62c) == 0x1c, "sizeof Class_005fa62c");

#endif  // GP4_TYPES_CLASS_005FA62C_H
